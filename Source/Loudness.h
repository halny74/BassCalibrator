#pragma once
#include <cmath>

// Filtr K wg ITU-R BS.1770 (dowolna czestotliwosc probkowania)
struct Biquad
{
    double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
    double process (double x) noexcept
    {
        const double y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;
        return y;
    }
};

struct KFilter
{
    Biquad shelf, hp;
    void prepare (double fs) noexcept
    {
        const double pi = 3.14159265358979323846;
        double K = std::tan (pi * 1681.974450955533 / fs), Q = 0.7071752369554196;
        const double Vh = std::pow (10.0, 3.999843853973347 / 20.0);
        const double Vb = std::pow (Vh, 0.4996667741545416);
        double a0 = 1 + K / Q + K * K;
        shelf = { (Vh + Vb * K / Q + K * K) / a0, 2 * (K * K - Vh) / a0,
                  (Vh - Vb * K / Q + K * K) / a0, 2 * (K * K - 1) / a0, (1 - K / Q + K * K) / a0 };
        K = std::tan (pi * 38.13547087602444 / fs);
        Q = 0.5003270373238773;
        a0 = 1 + K / Q + K * K;
        hp = { 1, -2, 1, 2 * (K * K - 1) / a0, (1 - K / Q + K * K) / a0 };
    }
    double process (double x) noexcept { return hp.process (shelf.process (x)); }
};

inline double toDb (double power, double offset) noexcept
{
    return power > 1e-12 ? offset + 10.0 * std::log10 (power) : -120.0;
}

// Srednia z bramkowaniem. e = energie odcinkow 100 ms, okno 400 ms.
// relativeDb = -10 (bramka wzgledna LUFS)
inline double gated (const float* e, int n, double offset, double relativeDb) noexcept
{
    double threshold = -70.0, result = -120.0;
    for (int pass = 0; pass < 2; ++pass)
    {
        double sum = 0; int count = 0;
        for (int i = 0; i + 4 <= n; ++i)
        {
            const double p = (e[i] + e[i + 1] + e[i + 2] + e[i + 3]) / 4.0;
            if (toDb (p, offset) > threshold) { sum += p; ++count; }
        }
        if (count == 0) return -120.0;
        result = toDb (sum / count, offset);
        threshold = std::fmax (-70.0, result + relativeDb);
    }
    return result;
}
