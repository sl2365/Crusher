#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

// Additive spectral texture. The input excites independent band envelopes;
// the resulting noise is shaped in the same bands and mixed into the dry
// signal. No quantisation, clipping stage, delay line or FFT is required.
namespace crusher::noise
{
inline constexpr double attackMinMs = 0.2;
inline constexpr double attackMaxMs = 100.0;
inline constexpr double releaseMinMs = 5.0;
inline constexpr double releaseMaxMs = 800.0;

inline double timeMs(double position, double low, double high) noexcept
{
    return low * std::pow(high / low, std::clamp(position, 0.0, 1.0));
}
inline double timePosition(double ms, double low, double high) noexcept
{
    return std::log(std::clamp(ms, low, high) / low) / std::log(high / low);
}

struct Controls
{
    float attack = 0.40f;
    float release = 0.45f;
    float dynamics = 0.50f;
    float tone = 0.50f;
    float width = 0.75f;
};

class Processor
{
    static constexpr std::size_t bandCount = 8;
    static constexpr std::size_t tableSize = 1001;
    struct Band
    {
        float b = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float noiseScale = 1.0f;
        float tilt = 0.0f;
    };
    struct FilterState
    {
        float z1 = 0.0f, z2 = 0.0f;
        float process(float x, const Band& band) noexcept
        {
            // Constant-peak bandpass, transposed direct form II.
            const float v = band.b * x + z1;
            z1 = z2 - band.a1 * v;
            z2 = -band.b * x - band.a2 * v;
            if (std::abs(z1) < 1.0e-20f) z1 = 0.0f;
            if (std::abs(z2) < 1.0e-20f) z2 = 0.0f;
            return v;
        }
    };
    struct Channel
    {
        std::array<FilterState, bandCount> input {}, noise {};
        std::array<float, bandCount> envelope {};
        std::uint32_t random = 1u;
        bool active = false;
    };

public:
    void prepare(double sr) noexcept
    {
        const double fs = std::isfinite(sr) ? std::max(1000.0, sr) : 48000.0;
        constexpr double pi = 3.14159265358979323846;
        constexpr double nominalCentres[bandCount] =
            { 70.0, 150.0, 320.0, 680.0, 1450.0, 3100.0, 6600.0, 14000.0 };
        // At unusual low sample rates shift the upper edge down, avoiding
        // duplicate Nyquist-clamped bands. At normal rates centres stay fixed.
        const double scale = std::min(1.0, fs * 0.42 / nominalCentres[bandCount - 1]);
        for (std::size_t i = 0; i < bandCount; ++i)
        {
            const double f = nominalCentres[i] * scale;
            const double w = 2.0 * pi * f / fs;
            const double alpha = std::sin(w) / (2.0 * 1.10);
            const double den = 1.0 + alpha;
            auto& band = bands[i];
            band.b = static_cast<float>(alpha / den);
            band.a1 = static_cast<float>(-2.0 * std::cos(w) / den);
            band.a2 = static_cast<float>((1.0 - alpha) / den);
            // White noise has variance 1/3. The energy of this constant-peak
            // bandpass impulse response is b0; compensate for bandwidth so
            // a bass tone does not produce much less noise than a treble tone.
            band.noiseScale = static_cast<float>(std::sqrt(3.0 / (alpha / den)));
            band.tilt = -0.90f + 1.80f * static_cast<float>(i)
                                        / static_cast<float>(bandCount - 1);
        }
        for (std::size_t i = 0; i < tableSize; ++i)
        {
            const double p = static_cast<double>(i) / static_cast<double>(tableSize - 1);
            attackTable[i] = static_cast<float>(-std::expm1(-1000.0 /
                (fs * timeMs(p, attackMinMs, attackMaxMs))));
            releaseTable[i] = static_cast<float>(-std::expm1(-1000.0 /
                (fs * timeMs(p, releaseMinMs, releaseMaxMs))));
        }
        validControls = false;
        setControls(Controls {});
        reset();
    }

    void reset() noexcept
    {
        channels = {};
        channels[0].random = 0x9e3779b9u;
        channels[1].random = 0x8a5cd789u;
    }

    // Call once per inactive block. No filter or envelope processing when
    // the model is unselected, and no frozen noise tail on reselection.
    void deactivate() noexcept
    {
        if (channels[0].active || channels[1].active) reset();
    }

    void setControls(const Controls& next) noexcept
    {
        if (validControls && next.attack == controls.attack && next.release == controls.release
            && next.dynamics == controls.dynamics && next.tone == controls.tone
            && next.width == controls.width)
            return;
        attackCoefficient = lookup(attackTable, next.attack);
        releaseCoefficient = lookup(releaseTable, next.release);
        dynamics = 2.0f * unit(next.dynamics) - 1.0f;
        tone = 2.0f * unit(next.tone) - 1.0f;
        width = unit(next.width);
        controls = next;
        validControls = true;
    }

    float process(float sample, float amount, int channel) noexcept
    {
        const auto index = static_cast<std::size_t>(std::clamp(channel, 0, 1));
        auto& state = channels[index];
        const float drive = unit(amount);
        const float dry = std::isfinite(sample) ? sample : 0.0f;
        if (drive == 0.0f)
        {
            if (state.active)
            {
                const auto seed = state.random;
                state = {};
                state.random = seed;
            }
            return dry;
        }

        state.active = true;
        const float x = std::clamp(dry, -8.0f, 8.0f);
        const float white = randomBipolar(state.random);
        float noiseSum = 0.0f;
        for (std::size_t i = 0; i < bandCount; ++i)
        {
            const auto& band = bands[i];
            const float level = std::abs(state.input[i].process(x, band));
            auto& e = state.envelope[i];
            e += (level > e ? attackCoefficient : releaseCoefficient) * (level - e);
            if (e < 1.0e-6f && level < 1.0e-6f) e = 0.0f;
            const float padding = state.noise[i].process(white, band) * band.noiseScale;

            // Continuous compress/expand response with a true neutral centre.
            // Unlike a hard transient gate it still follows sustained sounds,
            // while expansion emphasises rhythmic peaks over quiet decays.
            const float relative = e / (e + 0.10f);
            const float shapedEnvelope = e * (1.0f + 0.85f * dynamics * (2.0f * relative - 1.0f));
            noiseSum += padding * shapedEnvelope * (1.0f + tone * band.tilt);
        }

        // An additive layer: DRIVE zero is transparent, and the dry waveform
        // remains present at DRIVE 100. No static hiss after envelopes decay.
        const float result = dry + std::clamp(noiseSum * (0.60f * drive), -8.0f, 8.0f);
        return std::isfinite(result) ? result : dry;
    }

    void applyWidth(float dryL, float dryR, float& wetL, float& wetR) const noexcept
    {
        // Mid/side width affects only generated noise, never the dry input.
        if (width >= 1.0f) return;
        if (!std::isfinite(dryL)) dryL = 0.0f;
        if (!std::isfinite(dryR)) dryR = 0.0f;
        const float nL = wetL - dryL, nR = wetR - dryR;
        const float mid = 0.5f * (nL + nR);
        const float side = 0.5f * (nL - nR) * width;
        wetL = dryL + mid + side;
        wetR = dryR + mid - side;
    }

private:
    static float unit(float x) noexcept
    { return std::isfinite(x) ? std::clamp(x, 0.0f, 1.0f) : 0.0f; }

    static float lookup(const std::array<float, tableSize>& table, float value) noexcept
    {
        const float position = unit(value) * static_cast<float>(tableSize - 1);
        const auto a = static_cast<std::size_t>(position);
        const auto b = std::min(a + 1, tableSize - 1);
        return table[a] + (table[b] - table[a]) * (position - static_cast<float>(a));
    }

    static float randomBipolar(std::uint32_t& s) noexcept
    {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return static_cast<float>(s >> 8) * (2.0f / 16777215.0f) - 1.0f;
    }

    std::array<Band, bandCount> bands {};
    std::array<Channel, 2> channels {};
    std::array<float, tableSize> attackTable {}, releaseTable {};
    Controls controls {};
    bool validControls = false;
    float attackCoefficient = 0.01f, releaseCoefficient = 0.001f;
    float dynamics = 0.0f, tone = 0.0f, width = 0.75f;
};
} // namespace crusher::noise
