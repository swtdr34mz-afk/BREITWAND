#include "fxtest.h"
static double clicks(const Buf &b, size_t from = 4800) { fx::Biquad h1, h2; h1.hp(6000, 0.7, 48000); h2.hp(6000, 0.7, 48000); double m = 0; for (size_t i = 0; i < b.size(); i++) { const float y = h2(h1(b[i])); if (i > from) m = std::max(m, (double)std::fabs(y)); } return m; }
enum { W1, W2, W3, W4, SP1, SP2, SP3, OUTPUT };
void pluginTests()
{
    const auto side = [](const Take &t) { Buf s; for (size_t i = 0; i < t.L.size(); i++) s.push_back(0.5f * (t.L[i] - t.R[i])); return rms(s, 24000); }; const auto mid = [](const Take &t) { Buf s; for (size_t i = 0; i < t.L.size(); i++) s.push_back(0.5f * (t.L[i] + t.R[i])); return rms(s, 24000); };
    auto v = values(); double fs[] = {60, 400, 2200, 9000};
    for (int b = 0; b < 4; b++) { for (int k = 0; k < 4; k++) v[(size_t)k] = 0; auto in = sine(48000, 1, fs[b], -12); for (auto &x : in.R) x *= 0.3f; auto a = run(v, in, 48000); v[(size_t)b] = 2; auto c = run(v, in, 48000); std::printf("  %.0f Hz: sides %.0f dB at 0 %%, %.0f dB at 200 %%, mono %+.2f dB\n", fs[b], side(a), side(c), mid(c) - mid(in)); CHECK(side(a) < -60 && side(c) > side(in) + 4, "band %d", b); CHECK(std::fabs(mid(c) - mid(in)) < 0.1, "mono loses something"); }
    { auto w = values(); w[W1] = w[W2] = w[W3] = w[W4] = 1; auto in = drums(48000, 2), o = run(w, in, 48000); CHECK(std::fabs(rms(o.L, 24000) - rms(in.L, 24000)) < 0.1, "100 %% is not neutral"); }
}
