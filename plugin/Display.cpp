/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (BREITWAND) */
/* A cinema: the four bands on the screen, as wide as they are heard; the curtain opens as far as the widest of them. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float w[4] = {}, l[4] = {}, cur = 0.5f, corr = 1, t = 0, shown = -1; int still = 0; float noise[121]; bool head[70];
    Pic() { juce::Random r(3); for (auto &n : noise) n = 0.45f + 0.55f * r.nextFloat(); for (int i = 0; i < 70; i++) head[i] = r.nextFloat() < 0.24f; }
    bool advance(const fx::View &v) override
    {
        float s = 0, most = 0, any = 0; for (int i = 0; i < 4; i++) { w[i] += (v.value(i) - w[i]) * 0.25f; const float x = juce::jlimit(0.0f, 1.0f, (fx::lin2db(v.meter(i)) + 54) / 46); l[i] += (x - l[i]) * (x > l[i] ? 0.6f : 0.16f); s += w[i] * 9 + l[i] * 10; most = juce::jmax(most, w[i]); any += l[i]; }
        cur += ((0.35f + 0.65f * juce::jmin(1.0f, most / 1.6f)) - cur) * 0.12f; corr += (v.meter(8) - corr) * 0.2f; t += v.dt * juce::jmin(1.0f, any); s += cur * 30 + t; still = std::abs(s - shown) < 0.004f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        const float y0 = 9, y1 = 73;
        layer([](fx::Canvas &c) { c.rect(0, 0, c.A, 100, Colour(0xff050304)); }, 0);
        layer([&](fx::Canvas &c) { const float x0 = c.A * 0.13f, x1 = c.A * 0.87f; juce::Path p; p.startNewSubPath(x0, y0); p.cubicTo(c.A * 0.35f, y0 + 4, c.A * 0.65f, y0 + 4, x1, y0); p.lineTo(x1, y1); p.cubicTo(c.A * 0.65f, y1 - 4, c.A * 0.35f, y1 - 4, x0, y1); p.closeSubPath(); const float b = 0.75f + 0.10f * (l[0] + l[1] + l[2]) / 3 + 0.02f * std::sin(t * 31); juce::ColourGradient g(c.a.interpolatedWith(juce::Colours::white, 0.38f).withMultipliedBrightness(b), c.A / 2, 42, c.a.withMultipliedBrightness(0.38f * b), x1, 42, true); g.addColour(0.6, c.a.withMultipliedBrightness(0.78f * b)); c.g.setGradientFill(g); c.g.fillPath(p); }, 0.5f);
        layer([&](fx::Canvas &c) {
            const float x0 = c.A * 0.13f, x1 = c.A * 0.87f; const Colour ink(0xff2a0818); const char *nm[] = {"LOW", "LOW MID", "HIGH MID", "HIGH"};
            for (int k = 0; k < 4; k++) { const float y = 62 - (float)k * 13.4f, W = (x1 - x0) * 0.35f * w[k] * 0.5f + 3, h = 2 + 9.0f * l[k];
                for (int j = -60; j <= 60; j++) { const float q = (float)j / 60, e = (1 - std::pow(std::abs(q), 2.4f)) * noise[(j + 60 + (int)(t * 24) * 7) % 121]; c.rect(c.A / 2 + q * W - juce::jmax(0.18f, W / 150), y - h * 0.5f * e, juce::jmax(0.36f, W / 75), juce::jmax(0.5f, h * e), ink.withAlpha(0.92f)); }
                const float lx = c.A * (0.5f - 0.345f * cur) ; c.text(nm[k], lx + 5, y + 2.2f, 6.0f, ink, 0, true); c.text(juce::String(juce::roundToInt(w[k] * 100)) + " %", c.A - lx - 5, y + 2.2f, 6.0f, ink, 1, true); }
        }, 0);
        layer([&](fx::Canvas &c) {
            const auto fold = [&c](float x, float f, float y, float h, float b) { juce::ColourGradient g(c.a.withMultipliedBrightness(0.12f * b), x, 0, c.a.withMultipliedBrightness(0.10f * b), x + f, 0, false); g.addColour(0.45, c.a.withMultipliedBrightness(0.52f * b)); c.g.setGradientFill(g); c.g.fillRect(juce::Rectangle<float>(x, y, f + 0.15f, h)); };
            const float ww = c.A * (0.5f - 0.36f * cur); const int n = 13; for (int i = 0; i < n; i++) { const float f = ww / (float)n, b = 1 - 0.35f * (float)i / (float)n, sway = 0.25f * std::sin(t * 0.8f + (float)i); fold((float)i * f + sway, f, 0, 86, b); fold(c.A - (float)(i + 1) * f - sway, f, 0, 86, b); } for (int i = 0; i < 46; i++) fold((float)i * c.A / 46, c.A / 46, 0, 9.4f, 0.85f);
        }, 0);
        layer([&](fx::Canvas &c) { juce::ColourGradient g(c.a.withAlpha(0.0f), 0, 72, juce::Colours::black.withAlpha(0.5f), 0, 92, false); g.addColour(0.4, c.a.withAlpha(0.16f)); c.g.setGradientFill(g); c.g.fillRect(juce::Rectangle<float>(0, 72, c.A, 28)); int id = 0; for (int r = 0; r < 2; r++) { const int n = r ? 29 : 34; const float w_ = c.A / (float)n, y = r ? 95.0f : 86.0f, s = r ? 1.18f : 1.0f; for (int i = 0; i < n; i++) { const float x = (float)i * w_; c.g.setColour(r ? Colour(0xff09030a) : Colour(0xff120610)); c.g.fillRoundedRectangle(x + w_ * 0.1f, y, w_ * 0.8f, 20, 2.4f * s); if (head[id++ % 70]) c.dot(x + w_ / 2, y - 1.6f, 2.5f * s, Colour(0xff060208)); } } }, 0);
        layer([&](fx::Canvas &c) { const float x = c.A / 2; c.text("MONO", x - 24, 83.5f, 5.2f, c.hi.withAlpha(0.8f), 1); c.line(x - 20, 81.7f, x + 20, 81.7f, 0.5f, c.a.withAlpha(0.6f)); c.dot(x + 20 * (1 - juce::jlimit(-1.0f, 1.0f, corr)) - 20 * 1.0f, 81.7f, 1.7f, c.hi); c.text("WIDE", x + 24, 83.5f, 5.2f, c.hi.withAlpha(0.8f)); }, 0.5f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
