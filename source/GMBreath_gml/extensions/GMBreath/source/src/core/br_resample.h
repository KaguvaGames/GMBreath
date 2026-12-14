// Any sample rate to 48000 Hz, with everything below 20 kHz kept as it is (the sonar listens there)
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

namespace breath
{

class Resampler
{
public:
    void start(int from, int to)
    {
        from_ = from;
        to_ = to;
        step_ = static_cast<double>(from) / to;
        scale_ = std::min(1.0, 1 / step_);
        half_ = static_cast<int>(std::ceil(kZeros / scale_));
        in_.assign(static_cast<std::size_t>(half_), 0.0f);
        at_ = half_;
        if (!table_.empty())
            return;
        for (int i = 0; i <= kZeros * kFine + 1; ++i)
        {
            const double t = static_cast<double>(i) / kFine, u = std::min(1.0, t / kZeros);
            const double w = 0.42 + 0.5 * std::cos(3.14159265358979 * u) + 0.08 * std::cos(2 * 3.14159265358979 * u);
            table_.push_back(static_cast<float>((i == 0 ? 1.0 : std::sin(3.14159265358979 * t * kPass) / (3.14159265358979 * t * kPass)) * w * kPass));
        }
    }
    int from() const { return from_; }
    void push(const float* x, std::size_t n, std::vector<float>& out)
    {
        if (from_ == to_)
        {
            out.insert(out.end(), x, x + n);
            return;
        }
        in_.insert(in_.end(), x, x + n);
        while (at_ + half_ + 1 < static_cast<double>(in_.size()))
        {
            const int middle = static_cast<int>(at_);
            double v = 0;
            for (int i = middle - half_ + 1; i <= middle + half_; ++i)
            {
                const double t = std::fabs(at_ - i) * scale_ * kFine;
                const std::size_t k = static_cast<std::size_t>(t);
                if (i < 0 || k >= static_cast<std::size_t>(kZeros * kFine))
                    continue;
                v += static_cast<double>(in_[static_cast<std::size_t>(i)]) * (static_cast<double>(table_[k]) + static_cast<double>(table_[k + 1] - table_[k]) * (t - static_cast<double>(k)));
            }
            out.push_back(static_cast<float>(v * scale_));
            at_ += step_;
        }
        const int old = static_cast<int>(at_) - half_ - 1;
        if (old > 4096)
        {
            in_.erase(in_.begin(), in_.begin() + old);
            at_ -= old;
        }
    }

private:
    static constexpr int kZeros = 32, kFine = 256;
    static constexpr double kPass = 0.97;
    int from_ = 48000, to_ = 48000, half_ = kZeros;
    double step_ = 1, scale_ = 1, at_ = 0;
    std::vector<float> in_, table_;
};

} // namespace breath
