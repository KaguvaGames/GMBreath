#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>

namespace breath
{

constexpr float kTiny = 1e-12f;
inline float db(float power) { return 10.0f * std::log10(power + kTiny); }
inline float clamp01(float v) { return std::min(1.0f, std::max(0.0f, v)); }
inline std::size_t at(long long i) { return static_cast<std::size_t>(i); }

} // namespace breath
