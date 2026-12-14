// GMBreath: what is easier in GML than in C++.

/// @func breath_vowel_name(vowel)
/// @desc "a", "e", "i", "o" or "u", "" for BreathVowel.None
/// @param {Real} _vowel
/// @returns {String}
function breath_vowel_name(_vowel)
{
    return _vowel >= 0 && _vowel <= 4 ? string_char_at("aeiou", _vowel + 1) : "";
}

/// @func breath_calibration_save_file(file)
/// @desc Keeps what breath_calibrate_* learnt in a file of the save area. Returns whether there was something to keep.
/// @param {String} _file
/// @returns {Bool}
function breath_calibration_save_file(_file)
{
    var _text = breath_calibration_save();
    if (_text == "") return false;
    var _f = file_text_open_write(_file);
    if (_f < 0) return false;
    file_text_write_string(_f, _text);
    file_text_close(_f);
    return true;
}

/// @func breath_calibration_load_file(file)
/// @desc Takes it back. Returns whether the file was there and right.
/// @param {String} _file
/// @returns {Bool}
function breath_calibration_load_file(_file)
{
    if (!file_exists(_file)) return false;
    var _f = file_text_open_read(_file);
    if (_f < 0) return false;
    var _text = file_text_read_string(_f);
    file_text_close(_f);
    return breath_calibration_load(_text) == BreathError.Ok;
}
