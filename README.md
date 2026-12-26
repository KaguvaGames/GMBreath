# GMBreath

Play with nothing but the microphone. For GameMaker 2024.14: blowing, clapping, singing vowels, and a hand that moves in front of
the device become states to read and events to react to. Functions start with **`breath_`**.

| Input | What the game gets |
|---|---|
| **Blowing** | start, end, strength 0 to 1; told apart from speech, "shh", steady wind, fans and music |
| **Claps** | each clap, how many in a row, tempo, and your own patterns (`"xx"`, `"x.x.xxx"`) |
| **Voice** | which vowel (a, e, i, o, u), pitch and loudness, as events and as smooth axes to steer with |
| **Sonar** | a hand comes near or goes away. The speakers play a very high, quiet tone for it. **Off by default, and proven only in simulation** |

**Nothing is recorded or sent.** The sound is worked out in memory on the device and thrown away at once. No file, no network, no
speech recognition, no model download. `breath_calibration_save` gives a few numbers as text, never sound.

> **Read this first.** Most tests use made-up sounds, recordings fed as files, and virtual microphones. **Only one person has tried it
> with real microphones, on an iPhone 13 and a Pixel 9;** never on a computer. [Tested](#tested) says exactly what was.

Windows x64, macOS 11 and later (Apple silicon and Intel), Linux x64, Android (arm64-v8a, armeabi-v7a, x86_64), iOS 15 and later,
HTML5.

## When to use it

**A good choice for:**

- Small games controlled by blowing, clapping or singing, with nothing recorded and nothing sent.
- Party or toy games where a missed clap or a false blow is part of the fun.

**Better with something else:**

- Understanding spoken words: use GMWhisper, because this one only knows blows, claps, vowels and pitch.
- Only the loudness of the microphone: GameMaker's own audio_start_recording is enough.
- Exact or noisy play: use buttons. Crowds sound like blowing, and only one person tried it on two real phones.

## Start

```gml
// Create event of one persistent object. Asks the player for the microphone if needed
breath_clap_pattern_add("secret", "x.x.xxx");
breath_start({}, function(_e)                                   // _e: a BreathEvent
{
    switch (_e.type)
    {
        case BreathEventType.BlowStart:   show_debug_message($"blow, {_e.value}"); break;
        case BreathEventType.Clap:        show_debug_message($"clap {_e.count}"); break;
        case BreathEventType.ClapPattern: show_debug_message($"pattern {_e.name}"); break;
        case BreathEventType.Vowel:       show_debug_message($"vowel {breath_vowel_name(_e.vowel)}"); break;
        case BreathEventType.Failed:      show_debug_message($"no microphone: {_e.name}"); break; // offer another control
    }
});

// Step event
balloon_y -= breath_axis(BreathAxis.Blow) * 6;
fish_x += breath_axis(BreathAxis.VowelX) * 5;                   // "ee" to the right, "oo" to the left
fish_y -= breath_axis(BreathAxis.Pitch) * 5;                    // high up, low down
```

Copy the extension `GMBreath` and the scripts `GMBreath_API`, `GMBreath_Tools` and `ExtensionCore_api` (with the extension
`ExtensionCore`, if the project doesn't have it yet) into your project.

- Events come through the callback by themselves. There is nothing to poll.
- Functions that can fail return a `BreathError`, 0 if it worked. `breath_last_error()` says what went wrong.
- Always have another control. The player may say no, or have no microphone.
- Switch off what the game doesn't use: `breath_start({ claps: false, voice: false })`. It saves work and false events.

Every function is described in [spec.gmidl](source/GMBreath_gml/extensions/GMBreath/source/spec.gmidl).

## The four inputs

**Blowing.** `breath_axis(BreathAxis.Blow)`, or `breath_get_blow()`. `BlowStart` comes after 0.15 s of blowing
(`BreathOption.BlowMinTime`). `breath_calibrate_blow(2)` learns how hard the player blows. `wind` in `breath_get_blow()` says when
wind on the microphone makes blows hard to tell.

**Claps.** In a pattern `x` is a clap and `.` (or `-`) a step without one; only the rhythm counts, not the speed. `"xx"` is a double
clap. `ClapsEnd` comes after 0.6 s without a clap (`ClapGap`) with the number of claps and the tempo. For rhythm games use
`_e.time` and `_e.age`: they say when the clap was, not when the event arrived.

**Voice.** `VowelX` goes from "o, u" (-1) to "e, i" (1), `VowelY` from a closed mouth (-1) to an open one (1), `Pitch` from the
player's low to high. The middle of the pitch is learnt while they sing. Vowels differ from person to person and from language to
language: let the player sing each one once, `breath_calibrate_vowel(BreathVowel.A, 1.5)`, if the game depends on them. For
steering, pitch is the surest, then "ee" against "oo".

**Sonar.** `breath_enable(BreathDetector.Sonar, true)`, then wait for `SonarReady` or `SonarUnavailable`.
`breath_axis(BreathAxis.Hand)` is a slider that a hand pushes up by coming near and pulls down by going away; it drifts back to 0.
It measures **movement, not distance**: a hand that keeps still can't be seen. See [Sonar](#sonar-where-it-can-work).

## The room, and the game's own sound

- `breath_calibrate(2)` learns the room's noise. Do it with the game's music on and the player quiet. Without it the extension
  learns by itself, slower. Keep the result with `breath_calibration_save_file` and `breath_calibration_load_file`.
- `BreathOption.SensitivityBlow`, `SensitivityClap`, `SensitivityVoice`, `SensitivitySonar`: 0 to 1, default 0.5.
- **The game's own sound must not play the game.** How that is done depends on the platform:

| | How |
|---|---|
| Windows, Linux (PulseAudio, PipeWire) | it listens to what the speakers play and leaves that out. `breath_get_info().game_sound` is true when it can |
| HTML5 | the browser's echo cancellation. It is switched off while the sonar is on |
| macOS, Android, iOS | **nothing by itself.** Calibrate with the music on, call `breath_ignore(seconds)` around loud effects, or ask for headphones |

## Permissions

| | |
|---|---|
| iOS | the extension adds `NSMicrophoneUsageDescription` (Extension > iOS > Code Injection, `<YYIosPlist>`). **Change the sentence to fit your game**: the player reads it |
| macOS | GameMaker's Mac app already carries a sentence (runtime 2024.14). A sandboxed or notarized build also needs the entitlement `com.apple.security.device.audio-input` |
| Android | the extension adds `RECORD_AUDIO` to the manifest and asks |
| HTML5 | only on https or localhost, after a tap, and in a frame of another site only with `allow="microphone"`. **Many game portals don't give that** |
| Windows, Linux | no question. Windows can block the microphone for all desktop apps (Settings > Privacy) |

`breath_request_permission(callback)` asks at a moment you choose: first tell the player why. On iOS the game's sound session
changes to "play and record" while the microphone is open and goes back when it stops.

## Sonar: where it can work

The speakers play 18,400, 19,200 and 20,000 Hz. What a moving hand sends back is a little higher or lower. It needs a speaker and a
microphone that both work up there, close to the player.

- **Can't work:** headphones, Bluetooth speakers and microphones (most cut everything above 8 or 16 kHz), TVs, microphones with
  noise cancelling that can't be switched off, devices that run at 44.1 kHz or less with a steep filter. Then
  `SonarUnavailable` comes after about 1.2 s, or 2.5 s after the tone is lost.
- **Probably works:** phones, tablets and laptops with their own speaker and microphone. **Not proven: no real device was tried.**
- In simulation a hand from 30 to 8 cm in 0.4 to 0.7 s is found with a clear echo. With a weak echo or in a loud room about half
  of the movements are missed, slow ones (1.2 s) most of all, and the speed reads too low. Use it for a wave, not for precision.
- **Volume:** 0.2 of full by default, and 0.3 is the most the extension allows. It fades in and out. How loud that really is
  depends on the device and its volume; it was not measured.
- **Who hears it:** most adults don't hear 18 kHz. Children, teenagers, dogs and cats can, and may find it unpleasant. Tell the
  player, make it a choice, and switch it off when the game doesn't need it.

## What it gets wrong

- A microphone that gives nothing but zeros is opened again, up to four times in 8 s (with PipeWire on Linux that happened in
  about 1 of 7 starts of a virtual microphone; in 60 starts all were heard in the end). **Not handled:** a microphone that worked
  and then gives only zeros, seen once in those 60. If `breath_get_info().level` stays at -120, it is muted or blocked: tell the player.
- Loud consonants right at the microphone ("p", "f", "s") can count as a short blow or a clap. In 472 s of recorded game voices
  and effects it counted about 16 blows and 4 to 8 claps that were none; six synthetic voices reading text gave 1 blow, no claps.
- Cheering of a crowd sounds like blowing. Music from another device can trigger claps and vowels.
- A clap right on a loud drum beat can be lost. So can a clap so near and loud that it overdrives the microphone in a bare, ringing room.
- A knock on the table sounds much like a clap, and clicks can come close. A clap right beside a phone is nearly as short as a key
  click; what tells them apart is the room ringing after it. A real keyboard in a real room was never tried.
- Vowels: about 82% right on voices it doesn't know, without calibration. Very high singing is less sure. "e" and "i", "o" and
  "u" are the pairs that get mixed up.

## With GMMicrophone in the same game

GMBreath opens the microphone by itself and needs no other extension. GMMicrophone can run beside it: tested on Linux only, both
ways (each with its own capture, and with the code below). Windows and macOS let two open one microphone too, not tested here. Where
the system gives it to one only (some Android phones), let GMMicrophone have it and pass its sound on:

```gml
// once
mic_set_option(MIC_OPTION.PCM_TAP, 1);
mic_set_option(MIC_OPTION.NOISE_SUPPRESSION, 0);               // it would take blows and claps away
breath_start({ source: BreathSource.Feed }, on_breath);
pcm = buffer_create(1920, buffer_fixed, 1);
// every step
repeat (50)
{
    var _bytes = mic_pcm_next(pcm, 0);
    if (_bytes <= 0) break;
    breath_feed(pcm, 0, _bytes div 2, 48000, BreathFormat.Int16);
}
```

`breath_feed` takes samples from anywhere. The sonar doesn't work this way: it needs the microphone untouched.

## Making a game without making noise

`breath_start({ source: BreathSource.Simulation })` gives a made-up room. `breath_simulate({ sound: BreathSound.Blow, seconds: 1 })`
blows in it, and so on for claps, songs, talk, wind, music and hands. Everything else works as with a real microphone.

## The demo

`source/GMBreath_gml`: four tiny games on the keys F1 to F4, and the autotest on F5. A balloon that rises when you blow, a frog that jumps to claps, a fish steered by
vowel and pitch, and a bat moved by a hand. They start in the made-up room with buttons for the sounds. **The microphone opens
only with its own button.**

## Tested

On 2026-12-13, with runtime 2024.14.4.268. The autotest runs in the game and feeds made-up sounds, with false alarms: speech,
"shh", steady wind, fans, music, knocks, clicks, applause, and the game's own sound.

| | Autotest | Microphone |
|---|---|---|
| Windows x64 | 734 of 734 | **never opened in a test** |
| macOS (Apple silicon) | 734 of 734 | **never opened in a test** (this Mac has none) |
| Linux x64 (Ubuntu 24.04) | 734 of 734 | a virtual PipeWire microphone that plays a file: 748 of 748 |
| HTML5 (headless Edge) | 734 of 734 | the browser's fake microphone that plays a file: 748 of 748 |
| Android (emulator, Android 15, arm64) | 734 of 734 | opens, and gives sound as fast as the time: 740 of 740. The emulator hears only silence |
| iOS (simulator) | 734 of 734 | never opened in a test |
| **iPhone 13**, 2026-12-22/23 | 734 of 734 | **a person, the real microphone:** blow, claps and "aaaa" heard (claps after a fix, see below) |
| **Pixel 9**, 2026-12-22 | 734 of 734 | **a person, the real microphone: 741 of 741.** See below |

After the clap fix (2026-12-23) the autotest ran again on Windows, macOS and HTML5: 734 of 734 each. The Linux, Android and iOS
libraries were rebuilt with it but their autotests not run again (the recogniser is the same C++ everywhere).

The higher numbers are the same autotest plus the microphone's part. The file has a blow, two claps and a sung "a" every 6 s. The
sonar answered `SonarUnavailable` on both virtual microphones, as it should: they can't hear the speakers.

**By a person on a real phone** (2026-12-22, the demo's `-Hand` autotest, `tools/windows/br_apk.ps1 -Autotest -Hand`). The app asked
for the microphone and a person tapped Allow. The words on the screen then asked them to be quiet for 2 s, blow, clap twice and say "aaaa":

| | Pixel 9 | iPhone 13 |
|---|---|---|
| Room | noise -63 dB, calibrated | noise -67 dB, calibrated |
| Blow | heard 10 s after the words, 1.0 s long, strength 0.36 | heard 4 s after the words, 2.3 s long, strength 0.50 |
| Two claps | heard as one row of 2, at 182 a minute | before the fix: one clap of each pair. After it: every clap, about 75, and the pairs in rows |
| "aaaa" | heard as a voice at 109 Hz and as the vowel a | heard as a voice at 101 Hz and as the vowel a |
| 5 quiet seconds | nothing heard | 2 claps heard |

**iOS needs the audio session's Measurement mode**, which turns off the system's gain control and noise reduction. In the first iPhone
run, in Default mode, the quiet room read -48 dB and no blow was heard; GMBreath now sets Measurement mode when it opens the session.
The game's own sound may be a little quieter on an iPhone while the microphone is open. **Claps beside an iPhone are very short**: 1 to 6 dB of
energy over 30 ms, and the recogniser took anything under 5 for a key click, so most claps were lost (one per pair got through). They
are not clicks: 60 ms later the room still rang 28 to 40 dB down, where a key leaves nothing (over 44) and a "p" in speech goes on (under 25).
Since 2026-12-23 a short bang is a clap when its room rings so. With the fix, a person clapped quick pairs for a minute on the iPhone 13:
every clap was heard (one quiet one was refused as dull), and the pairs made rows. The tests now have a made-up clap beside a phone, shaped
like the real ones.

Only numbers were kept: no sound was saved, nothing was sent, nothing played. One try each, by one person in one room. The sonar was
**not tried** (it plays sound). A "Don't allow" was checked in a browser only: the game gets a `Failed` event and goes on.

Also:

- With GMMicrophone in the same game on Linux: 754 of 754, twice, with the final code. An earlier run failed: GMMicrophone's sound came at about
  half speed, also while GMBreath had no microphone open. The cause was not found; several test microphones were left over then.
- The recogniser alone: 371 of 371 checks (`tools/mac/core_test.sh`).
- 5 music tracks and 2 crowd sounds, as if from the game's own speakers, with the speakers' sound known: no blow, clap or voice.
- Cost: about 1% of one core of an Apple M1 with everything on, 11 to 12% in a browser on the test laptop.

**Not tested:**

- **More than one person, room and phone.** The levels are set for sounds that were made up from how such sounds are described; one person's blow, claps and "a" passed on a Pixel 9.
- **The sonar on any real device.**
- Other phones, and other people and rooms than one try each. The Pixel 9 was not tried again after the clap fix.
- Unplugging the microphone, a phone call, or going to the background while it listens.
- Other browsers than Edge, and any browser on a phone.

## Build

`tools/` has one script per platform. The C++ is in `source/GMBreath_gml/extensions/GMBreath/source/src`: `core` (the recogniser, no
system calls), `host` (microphone, speakers, thread), `native` (extgen's functions). After a change in `spec.gmidl` run
`tools/mac/extgen.sh`: it runs extgen and puts the patches back. HTML5 is the same C++ as WebAssembly (88 KB gzipped).

## Support

GMBreath is free, also in games that you sell (see the licence). If it helps your game, you can support Kaguva Games
on Ko-fi: https://ko-fi.com/kaguva. Tips pay for new extensions and test devices. They are never required.

## Licence

GMBreath: free to use, also in games you sell. Your game's credits must say "Uses GMBreath by Kaguva Games". See [LICENSE](LICENSE).

[miniaudio](https://miniaud.io) opens the microphone: see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
