/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (BREITWAND) */
/* BREITWAND: stereo width for four bands. Below 100 % the sides come in, above it they go out - and a mono sound gets
 * sides of its own, made from the middle by turning its phase. They cancel completely in mono: nothing is ever lost there. */
#include "FxCore.h"
using namespace fx;

enum { W1, W2, W3, W4, SP1, SP2, SP3, OUTPUT };
const Spec &fxSpec()
{
    static const Spec s{
        "BREITWAND", "BREITWAND", "breitwand", "STEREO WIDTH PER BAND", 0xffff3fb4u, 5, Lay::L1,
        {{"low", "Low", 0, 2, 0}, {"lowmid", "Low Mid", 0, 2, 1}, {"highmid", "High Mid", 0, 2, 1.3f}, {"high", "High", 0, 2, 1.5f},
         {"split1", "Split 1", 60, 400, 140, Unit::Hz, 140}, {"split2", "Split 2", 400, 3000, 1000, Unit::Hz, 1000}, {"split3", "Split 3", 3000, 12000, 5000, Unit::Hz, 5500}, {"output", "Output", -12, 12, 0, Unit::Db}},
        -1, "", {W1, W2, W3, W4, OUTPUT}, {W1, W2, W3, W4, SP1, SP2, SP3, OUTPUT},
        {{"INIT", {}},
         {"PREMIERE", {{W1, 0}, {W2, 0.9f}, {W3, 1.2f}, {W4, 1.4f}, {SP1, 160}}},
         {"SYNTH PANORAMA", {{W1, 0.3f}, {W2, 1.4f}, {W3, 1.7f}, {W4, 1.8f}, {SP1, 110}}},
         {"BLACK AND WHITE", {{W1, 0}, {W2, 0}, {W3, 0}, {W4, 0}}}}};
    return s;
}
namespace
{
struct All1 { float a = 0, z = 0; void set(double f, double sr) { const double t = std::tan(3.141592653589793 * std::min(f, sr * 0.45) / sr); a = (float)((t - 1) / (t + 1)); } float operator()(float x) { const float y = a * x + z; z = x - a * y; return y; } };
struct Wall : Engine {
    double sr = 48000; Split mid[2], lo[2], hi[2], cl[2], ch[2]; All1 ap[4][4]; float f[3] = {}; Smooth sW[4], sO; float corr[3] = {};
    void prepare(double r, int) override { sr = r; for (auto &s : sW) s.prepare(sr, 30); sO.prepare(sr); static const double c[4][4] = {{40, 90, 160, 300}, {120, 260, 480, 900}, {700, 1400, 2400, 4200}, {3500, 6000, 9500, 14000}}; for (int b = 0; b < 4; b++) for (int k = 0; k < 4; k++) ap[b][k].set(c[b][k], sr); reset(); }
    void reset() override { for (int c = 0; c < 2; c++) for (auto *s : {&mid[c], &lo[c], &hi[c], &cl[c], &ch[c]}) s->reset(); for (auto &b : ap) for (auto &a : b) a.z = 0; f[0] = f[1] = f[2] = 0; for (auto &s : sW) s.first = true; sO.first = true; corr[0] = corr[1] = corr[2] = 0; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        if (f[0] != p[SP1] || f[1] != p[SP2] || f[2] != p[SP3]) { for (int k = 0; k < 3; k++) f[k] = p[SP1 + k]; for (int c = 0; c < 2; c++) { mid[c].set(f[1], sr); lo[c].set(f[0], sr); ch[c].set(f[0], sr); hi[c].set(f[2], sr); cl[c].set(f[2], sr); } }
        float wide[4] = {}, lev[4] = {}; const float kc = coef(120, sr);
        for (int i = 0; i < n; i++) {
            const float in[2] = {0.5f * (L[i] + R[i]), 0.5f * (L[i] - R[i])}; float x[2][4];
            for (int c = 0; c < 2; c++) { float a, b; mid[c](in[c], a, b); lo[c](cl[c].whole(a), x[c][0], x[c][1]); hi[c](ch[c].whole(b), x[c][2], x[c][3]); }
            float M = 0, S = 0; const float o = db2lin(sO(p[OUTPUT]));
            for (int b = 0; b < 4; b++) {
                const float w = sW[b](p[b]); float d = x[0][b]; for (auto &a : ap[b]) d = a(d);
                const float ex = std::max(0.0f, w - 1), s = x[1][b] * w + d * ex * 0.55f; M += x[0][b]; S += s;
                wide[b] = std::max(wide[b], std::fabs(s)); lev[b] = std::max(lev[b], std::fabs(x[0][b]));
            }
            L[i] = (M + S) * o; R[i] = (M - S) * o;
            corr[0] += (1 - kc) * (L[i] * R[i] - corr[0]); corr[1] += (1 - kc) * (L[i] * L[i] - corr[1]); corr[2] += (1 - kc) * (R[i] * R[i] - corr[2]);
        }
        for (int b = 0; b < 4; b++) { m[(size_t)b] = lev[b]; m[(size_t)b + 4] = wide[b]; } m[8] = corr[0] / std::sqrt(corr[1] * corr[2] + 1e-12f);
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Wall>(); }
