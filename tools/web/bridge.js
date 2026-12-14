/* GMBreath for HTML5: the C++ of the native platforms compiled to WebAssembly, plus this glue.
 * Made by tools/web/make_web.py: edit tools/web/bridge.js or the C++ sources, not GMBreath.js.
 *
 * The page opens the microphone (getUserMedia) and plays the sonar's tones (Web Audio). The recogniser is the same code as on the
 * other platforms; it runs on the page's thread, a little in each frame. No sound is kept or sent.
 *
 * GameMaker's functions pass numbers, strings, and ArrayBuffers (buffer_get_address). Numbers go straight in. Arguments
 * packed by extgen are copied into WebAssembly's memory, results out of it.
 */
var GMBreath_wasm = (function () {
    'use strict';
    var RET = 1024; // bytes copied back for a returned struct: more than the largest one
    var E = null, u8 = null, dv = null, error = '';
    var events = 0, eventsSize = 0;
    var args = 0, argsSize = 0, ret = 0, texts = [];
    var pool = [], queued = 0; // [address, capacity, ArrayBuffer, size] for each buffer of the coming call
    var enc = new TextEncoder(), dec = new TextDecoder('utf-8');

    function mem() {
        if (u8 === null || u8.buffer !== E.memory.buffer) { u8 = new Uint8Array(E.memory.buffer); dv = new DataView(E.memory.buffer); }
        return u8;
    }
    function string(p) {
        var m = mem(), e = p;
        while (m[e] !== 0) e++;
        return e === p ? '' : dec.decode(m.subarray(p, e));
    }
    // What the module needs from JavaScript
    function runtime(memory, hooks) {
        var dec = new TextDecoder('utf-8');
        function clock() { return typeof performance !== 'undefined' ? performance.now() : Date.now(); }
        var known = {
            emscripten_get_now: clock,
            clock_time_get: function (id, precision, out) { new DataView(memory()).setBigUint64(out, BigInt(Math.round(clock() * 1e6)), true); return 0; },
            fd_write: function (fd, iov, n, out) {
                var m = memory(), dv = new DataView(m), s = '', total = 0;
                for (var i = 0; i < n; i++) { var p = dv.getUint32(iov + i * 8, true), l = dv.getUint32(iov + i * 8 + 4, true); s += dec.decode(new Uint8Array(m, p, l)); total += l; }
                dv.setUint32(out, total, true); if (s.trim() !== '') console.log('GMBreath: ' + s); return 0;
            },
            proc_exit: function (c) { throw new Error('GMBreath: the WebAssembly module stopped with code ' + c); }
        };
        for (var k in hooks) known[k] = hooks[k];
        // Everything else the C library names (files, environment...) is never used: 52 is "not supported"
        return function (module) {
            var o = {};
            WebAssembly.Module.imports(module).forEach(function (i) {
                if (!o[i.module]) o[i.module] = {};
                if (i.kind === 'function') o[i.module][i.name] = known[i.name] || function () { return 52; };
            });
            return o;
        };
    }
    var imports = runtime(function () { return E.memory.buffer; }, {
        emscripten_notify_memory_growth: function () { u8 = null; }
    });
    function start(instance) {
        E = instance.exports;
        if (E._initialize) E._initialize();
        ret = E.malloc(8192);
        permission();
    }
    // ---- the microphone and the tones: src/host/br_web.cpp says what it wants
    var mic = { turn: 0, stream: null, source: null, node: null, cancel: null }, given = null, context = null, asked = false, block = 0, blockSize = 0;
    var tone = { volume: 0, frequency: 0, gain: null, parts: [] };
    function quiet(promise) { if (promise && typeof promise.catch === 'function') promise.catch(function () {}); }
    function audio() {
        if (context) return context;
        var C = window.AudioContext || window.webkitAudioContext;
        context = new C({ latencyHint: 'interactive' });
        var wake = function () { if (context.state !== 'running') quiet(context.resume()); };
        ['pointerdown', 'pointerup', 'touchend', 'keydown'].forEach(function (n) { window.addEventListener(n, wake, true); });
        document.addEventListener('visibilitychange', loudness);
        wake();
        return context;
    }
    function media() { return typeof navigator !== 'undefined' && navigator.mediaDevices && navigator.mediaDevices.getUserMedia ? navigator.mediaDevices : null; }
    function words(e) {
        if (e && (e.name === 'NotAllowedError' || e.name === 'SecurityError')) return 'the player does not allow the microphone';
        if (e && (e.name === 'NotFoundError' || e.name === 'OverconstrainedError')) return 'no microphone';
        return 'the microphone does not open: ' + e;
    }
    function drop(stream) { if (stream) stream.getTracks().forEach(function (t) { t.stop(); }); }
    function names() {
        return media().enumerateDevices().then(function (all) {
            E.br_web_names_clear();
            all.forEach(function (d) { if (d.kind === 'audioinput' && d.label && d.deviceId !== 'communications') E.br_web_name(api.text(d.label, 9)); });
            return all;
        });
    }
    function wish(id) {
        // raw sound: what a browser does for a telephone call would take the blows and the claps out
        var a = { echoCancellation: E.br_web_echo_cancel() !== 0, noiseSuppression: false, autoGainControl: false, channelCount: 1 };
        if (id) a.deviceId = { exact: id };
        return { audio: a, video: false };
    }
    function ask() {
        if (asked) return;
        if (!media()) { E.br_web_permission(2); return; } // no https, or a frame without allow="microphone"
        asked = true;
        media().getUserMedia(wish('')).then(function (s) {
            asked = false;
            drop(given);
            given = s; // breath_start takes it, so that no browser asks twice
            setTimeout(function () { if (given === s) { drop(s); given = null; } }, 20000);
            var tell = function () { E.br_web_permission(1); }; // the names first, so that the game can list them right away
            names().then(tell, tell);
        }, function () { asked = false; E.br_web_permission(2); });
    }
    function heard(x, rate) {
        if (blockSize < x.length) { if (block) E.free(block); blockSize = x.length; block = E.malloc(blockSize * 4); }
        mem();
        new Float32Array(E.memory.buffer, block, x.length).set(x);
        E.br_web_heard(block, x.length, rate);
    }
    function closeMic() {
        if (mic.source) mic.source.disconnect();
        if (mic.node) { mic.node.onaudioprocess = null; if (mic.node.port) mic.node.port.onmessage = null; mic.node.disconnect(); }
        drop(mic.stream);
        mic.stream = mic.source = mic.node = null;
    }
    var WORKLET = 'class B extends AudioWorkletProcessor{constructor(){super();this.x=new Float32Array(512);this.n=0}process(i){var c=i[0][0];if(c){for(var k=0;k<c.length;k++){this.x[this.n++]=c[k];' +
        'if(this.n===512){this.port.postMessage(this.x);this.n=0}}}return true}}registerProcessor("gmbreath",B);';
    var module = null;
    function listener(c) {
        function old() {
            var n = c.createScriptProcessor(1024, 1, 1);
            n.onaudioprocess = function (e) { heard(e.inputBuffer.getChannelData(0), c.sampleRate); };
            n.connect(c.destination); // its output is silence
            return n;
        }
        if (!c.audioWorklet) return Promise.resolve(old());
        if (!module) module = c.audioWorklet.addModule(URL.createObjectURL(new Blob([WORKLET], { type: 'application/javascript' })));
        return module.then(function () {
            var n = new AudioWorkletNode(c, 'gmbreath', { numberOfInputs: 1, numberOfOutputs: 0, channelCount: 1, channelCountMode: 'explicit' });
            n.port.onmessage = function (e) { heard(e.data, c.sampleRate); };
            return n;
        }, old);
    }
    function openMic(turn) {
        var wanted = string(E.br_web_device()), stream = null;
        function still() { if (mic.turn === turn) return true; drop(stream); return false; }
        if (!media()) { E.br_web_refused(api.text('this page may not use a microphone: it needs https, and in a frame allow="microphone"', 9)); return; }
        var id = !wanted ? Promise.resolve('') : names().then(function (all) {
            for (var i = 0; i < all.length; i++) if (all[i].kind === 'audioinput' && all[i].label === wanted) return all[i].deviceId;
            throw new Error('no microphone called ' + wanted);
        });
        id.then(function (d) {
            if (given && !d) { stream = given; given = null; return stream; }
            return media().getUserMedia(wish(d));
        }).then(function (s) {
            stream = s;
            return listener(audio());
        }).then(function (node) {
            if (!still()) return;
            var track = stream.getAudioTracks()[0];
            mic.stream = stream;
            mic.node = node;
            mic.source = audio().createMediaStreamSource(stream);
            mic.source.connect(node);
            mic.cancel = null; // page() makes it what the sonar needs
            track.addEventListener('ended', function () { if (mic.stream === stream) E.br_web_lost(); });
            E.br_web_permission(1);
            quiet(names());
            var set = track.getSettings ? track.getSettings() : {};
            E.br_web_opened(api.text(track.label || 'microphone', 9), audio().sampleRate, set.echoCancellation ? 1 : 0);
        }).catch(function (e) {
            if (!still()) return;
            if (e && e.name === 'NotAllowedError') E.br_web_permission(2);
            E.br_web_refused(api.text(words(e), 9));
        });
    }
    function loudness() {
        if (!tone.gain) return;
        var v = document.visibilityState === 'hidden' ? 0 : tone.volume / 3;
        tone.gain.gain.setTargetAtTime(v, context.currentTime, 0.008);
    }
    function tones(volume, frequency) {
        if (volume === tone.volume && frequency === tone.frequency) return;
        if (tone.gain && (volume <= 0 || frequency !== tone.frequency)) { // fades out, then stops
            tone.volume = 0;
            loudness();
            tone.parts.forEach(function (o) { o.stop(context.currentTime + 0.1); });
            tone.gain = null;
            tone.parts = [];
        }
        tone.volume = volume;
        tone.frequency = frequency;
        if (volume <= 0) return;
        if (!tone.gain) {
            var c = audio();
            tone.gain = c.createGain();
            tone.gain.gain.value = 0;
            tone.gain.connect(c.destination);
            for (var k = 0; k < 3; k++) {
                var o = c.createOscillator();
                o.frequency.value = frequency + 800 * k;
                o.connect(tone.gain);
                o.start();
                tone.parts.push(o);
            }
        }
        loudness();
    }
    function page() {
        if (E.br_web_asks()) ask();
        var turn = E.br_web_mic();
        if (turn !== mic.turn) { closeMic(); mic.turn = turn; if (turn) openMic(turn); }
        else if (mic.stream) {
            var cancel = E.br_web_echo_cancel() !== 0;
            if (cancel !== mic.cancel) {
                mic.cancel = cancel;
                var t = mic.stream.getAudioTracks()[0];
                if (t.applyConstraints) quiet(t.applyConstraints({ echoCancellation: cancel, noiseSuppression: false, autoGainControl: false }));
            }
        }
        tones(E.br_web_volume(), E.br_web_frequency());
        E.br_web_tick();
    }
    function permission() {
        if (typeof navigator === 'undefined' || !navigator.permissions || !navigator.permissions.query) return;
        try {
            navigator.permissions.query({ name: 'microphone' }).then(function (s) {
                var tell = function () { E.br_web_permission(s.state === 'granted' ? 1 : s.state === 'denied' ? 2 : 0); };
                s.onchange = tell;
                tell();
            }, function () {});
        } catch (e) { /* Firefox before 126 doesn't know the word */ }
    }
    function bytes(b64) {
        var s = atob(b64), b = new Uint8Array(s.length);
        for (var i = 0; i < s.length; i++) b[i] = s.charCodeAt(i);
        return b;
    }
    // Raw deflate (RFC 1951). The browser's own DecompressionStream can't be waited for, and the game starts right away
    function inflate(src, size) {
        var out = new Uint8Array(size), o = 0, i = 0, hold = 0, have = 0;
        function bits(n) {
            while (have < n) { hold |= src[i++] << have; have += 8; }
            var v = hold & ((1 << n) - 1);
            hold >>>= n; have -= n;
            return v;
        }
        function tree(lengths) {
            var count = new Uint16Array(16), next = new Uint16Array(16), symbols = new Uint16Array(lengths.length), k;
            for (k = 0; k < lengths.length; k++) count[lengths[k]]++;
            count[0] = 0;
            for (k = 1; k < 16; k++) next[k] = next[k - 1] + count[k - 1];
            for (k = 0; k < lengths.length; k++) if (lengths[k]) symbols[next[lengths[k]]++] = k;
            return { count: count, symbols: symbols };
        }
        function symbol(t) {
            var code = 0, first = 0, index = 0;
            for (var n = 1; n < 16; n++) {
                if (have === 0) { hold = src[i++]; have = 8; }
                code |= hold & 1; hold >>>= 1; have--;
                var c = t.count[n];
                if (code - c < first) return t.symbols[index + code - first];
                index += c; first = (first + c) << 1; code <<= 1;
            }
            throw new Error('damaged data');
        }
        var lenBase = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258];
        var lenBits = [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0];
        var order = [16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15];
        var last, type, lit, dist, k;
        do {
            last = bits(1); type = bits(2);
            if (type === 0) {
                hold = have = 0;
                var n = src[i] | src[i + 1] << 8; i += 4;
                out.set(src.subarray(i, i + n), o); o += n; i += n;
                continue;
            }
            if (type === 1) {
                var f = new Uint8Array(288);
                f.fill(8, 0, 144); f.fill(9, 144, 256); f.fill(7, 256, 280); f.fill(8, 280, 288);
                lit = tree(f); dist = tree(new Uint8Array(30).fill(5));
            } else {
                var nl = bits(5) + 257, nd = bits(5) + 1, nc = bits(4) + 4, cl = new Uint8Array(19), all = new Uint8Array(nl + nd);
                for (k = 0; k < nc; k++) cl[order[k]] = bits(3);
                var ct = tree(cl);
                for (k = 0; k < nl + nd;) {
                    var s = symbol(ct);
                    if (s < 16) all[k++] = s;
                    else { var v = s === 16 ? all[k - 1] : 0, r = s === 16 ? 3 + bits(2) : s === 17 ? 3 + bits(3) : 11 + bits(7); while (r--) all[k++] = v; }
                }
                lit = tree(all.subarray(0, nl)); dist = tree(all.subarray(nl));
            }
            for (;;) {
                var y = symbol(lit);
                if (y < 256) { out[o++] = y; continue; }
                if (y === 256) break;
                var len = lenBase[y - 257] + bits(lenBits[y - 257]), d = symbol(dist);
                var eb = d < 4 ? 0 : (d >> 1) - 1, back = d < 4 ? d + 1 : ((2 + (d & 1)) << eb) + 1 + bits(eb);
                while (len--) { out[o] = out[o - back]; o++; }
            }
        } while (!last);
        if (o !== size) throw new Error('damaged data');
        return out;
    }
    function failed(e) { error = String(e); console.error('GMBreath: WebAssembly did not start (' + error + '). It needs a browser of 2023 or later.'); }
    function load(b64, size) {
        if (typeof WebAssembly === 'undefined') { failed('no WebAssembly'); return; }
        var code;
        try { code = inflate(bytes(b64), size); } catch (e) { failed(e); return; }
        try {
            var m = new WebAssembly.Module(code);
            start(new WebAssembly.Instance(m, imports(m)));
        } catch (e) {
            // Some browsers refuse to compile on the main thread: the functions work a moment later
            WebAssembly.compile(code).then(function (m) { return WebAssembly.instantiate(m, imports(m)).then(start); }).catch(failed);
        }
    }

    var api = {
        load: load,
        stop: function () { closeMic(); mic.turn = 0; if (E) tones(0, 0); },
        // GameMaker's numbers; an instance id or another reference is an object here: { type, value }
        num: function (v) { return typeof v === 'number' ? v : v !== null && typeof v === 'object' && typeof v.value === 'number' ? v.value : Number(v); },
        ready: function () { return E !== null; },
        exports: function () { return E; },
        queue: function (ab, size) {
            if (E === null) return 0;
            size = Math.min(size, ab.byteLength);
            var r = pool[queued];
            if (!r) r = pool[queued] = [0, 0, null, 0];
            if (r[1] < size || r[0] === 0) {
                if (r[0]) E.free(r[0]);
                r[1] = Math.max(size + (size >> 1), 4096);
                r[0] = E.malloc(r[1]);
            }
            r[2] = ab; r[3] = size;
            queued++;
            E.__EXT_NATIVE__GMBreath_queue_buffer(r[0], size);
            return 1;
        },
        // f(args, length[, result, length]): a packed call
        packed: function (f, ab, n, rab, rn) {
            if (argsSize < n || args === 0) { if (args) E.free(args); argsSize = Math.max(n * 2, 4096); args = E.malloc(argsSize); }
            mem();
            for (var q = 0; q < queued; q++) u8.set(new Uint8Array(pool[q][2], 0, pool[q][3]), pool[q][0]); // the game's buffers: only read
            u8.set(new Uint8Array(ab, 0, n), args);
            try {
                var v = rab ? f(args, n, ret, rn) : f(args, n);
                if (rab) this.result(rab, rn);
                return v;
            } finally {
                while (queued > 0) pool[--queued][2] = null;
            }
        },
        // the callbacks that wait: n bytes, or less than 0 when they need a larger buffer
        events: function (ab, size) {
            if (E === null) return 0;
            page();
            if (size > eventsSize) { if (events) E.free(events); eventsSize = size; events = E.malloc(size); }
            var n = E.__EXT_NATIVE__GMBreath_invocation_handler(events, size);
            if (n > 0) new Uint8Array(ab, 0, n).set(mem().subarray(events, events + n));
            return n;
        },
        ret: function () { return ret; },
        result: function (ab, n) { n = Math.min(n, RET, ab.byteLength); new Uint8Array(ab, 0, n).set(mem().subarray(ret, ret + n)); },
        string: string,
        // k: which argument it is. Each has memory of its own, so one call can take several texts
        text: function (s, k) {
            var b = enc.encode(s === undefined || s === null ? '' : String(s)), x = texts[k] || (texts[k] = { p: 0, size: 0 });
            if (x.size <= b.length) { if (x.p) E.free(x.p); x.size = b.length * 2 + 64; x.p = E.malloc(x.size); }
            var m = mem(); m.set(b, x.p); m[x.p + b.length] = 0;
            return x.p;
        }
    };
    return api;
})();

