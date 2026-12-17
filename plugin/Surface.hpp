#pragma once
#include "DistrhoUI.hpp"
#include "Fonts.hpp"
#include "Layout.hpp"
#include "Parameters.hpp"
#include <vector>

namespace awakth {
using C = DGL_NAMESPACE::Color;
inline C fade(C c, float a) {
    c.alpha = a;
    return c;
}
inline const C blackInk(6, 6, 6), white(243, 236, 216), silver(177, 172, 159), warning(235, 71, 48);
struct Finish {
    C top{26, 26, 26}, bottom{22, 22, 22}, edge{64, 63, 60}, ink{233, 227, 211}, sub{188, 182, 168},
        light{244, 218, 196}, secondary{244, 200, 182}, accent{195, 207, 87}, pointer{114, 118, 39},
        litTop{202, 212, 105}, litBottom{160, 170, 71}, selectedWave{76, 68, 61};
};
constexpr float pi = 3.14159265f;
class Surface : public DISTRHO_NAMESPACE::UI {
  protected:
    Patch p = initial();
    Finish f;
    std::vector<Hit> hits;
    float mx = -1, my = -1;
    int held = -1;
    bool popup = false;
    Surface() : UI(W, H) {
        setGeometryConstraints(900, 558, true, false);
        createFontFromMemory("reg", Fonts::ui_regularData, Fonts::ui_regularDataSize, false);
        createFontFromMemory("bold", Fonts::ui_boldData, Fonts::ui_boldDataSize, false);
        createFontFromMemory("logo", Fonts::wordmarkData, Fonts::wordmarkDataSize, false);
        hits.reserve(200);
    }
    void add(Rect r, Kind kind, int id = -1, int option = 0) {
        hits.push_back({r, kind, id, option});
    }
    bool over(Rect r) const { return !popup && r.has(mx, my); }
    void line(float x, float y, float u, float v, C color, float w = 1) {
        beginPath();
        moveTo(x, y);
        lineTo(u, v);
        strokeColor(color);
        strokeWidth(w);
        stroke();
    }
    void box(Rect r, C color, float radius = 3) {
        beginPath();
        roundedRect(r.x, r.y, r.w, r.h, radius);
        fillColor(color);
        fill();
    }
    void grad(Rect r, C a, C b, float radius = 3) {
        beginPath();
        roundedRect(r.x, r.y, r.w, r.h, radius);
        fillPaint(linearGradient(r.x, r.y, r.x, r.y + r.h, a, b));
        fill();
    }
    void edge(Rect r, C c, float radius = 3, float w = 1) {
        beginPath();
        roundedRect(r.x, r.y, r.w, r.h, radius);
        strokeColor(c);
        strokeWidth(w);
        stroke();
    }
    void label(float x, float y, const std::string &t, float size, C c, int align = ALIGN_CENTER,
               bool bold = true, float tracking = 0) {
        fontFace(bold ? "bold" : "reg");
        fontSize(size * 1.105f);
        textLetterSpacing(tracking + .04f);
        textAlign(align | ALIGN_MIDDLE);
        fillColor(c);
        text(x, y, t.c_str(), nullptr);
    }
    void panel(Rect r, const std::string &title = "") {
        grad(r, C(24, 24, 24), C(19, 19, 19), 3);
        edge(r, blackInk, 3);
        if (!title.empty()) {
            line(r.x + 10, r.y + 34, r.x + r.w - 10, r.y + 34, f.edge);
            label(r.x + 15, r.y + 18, title, 13, f.ink, ALIGN_LEFT, true, .85f);
        }
    }
    void glass(Rect r) {
        edge(r.inset(-1), C(68, 67, 63), 3);
        grad(r, C(8, 8, 8), C(15, 15, 14), 2);
        edge(r, blackInk, 2, 1.5f);
    }
    void button(Rect r, const std::string &t, bool lit = false, float size = 12) {
        box({r.x - 1, r.y - 1, r.w + 2, r.h + 4}, blackInk, 3);
        grad({r.x, r.y, r.w, r.h + 2}, C(80, 79, 76), C(35, 34, 33), 3);
        grad(r,
             lit       ? f.litTop
             : over(r) ? C(96, 93, 89)
                       : C(51, 51, 50),
             lit ? f.litBottom : C(38, 38, 37), 3);
        line(r.x + 3, r.y + .5f, r.x + r.w - 3, r.y + .5f, fade(white, .33f));
        if (!t.empty())
            label(r.cx(), r.cy() + .4f, t, size, lit ? blackInk : white);
    }
    void led(float x, float y, bool on) {
        box({x - 5, y - 5, 10, 10}, blackInk, 2);
        box({x - 3.5f, y - 3.5f, 7, 7}, on ? f.accent : C(66, 62, 58), 1);
        if (on) {
            beginPath();
            circle(x, y, 10);
            fillPaint(radialGradient(x, y, 0, 10, fade(f.accent, .45f), fade(f.accent, 0)));
            fill();
        }
    }
    void select(Rect r, int id) {
        glass(r);
        if (over(r) || held == id)
            edge(r, f.light, 4);
        label(r.cx() - 6, r.cy(), display(id, p[id]), 12, f.light);
        {
            float x = r.x + r.w - 12;
            line(x - 3, r.cy() - 1, x, r.cy() + 2, silver, 1.5f);
            line(x, r.cy() + 2, x + 3, r.cy() - 1, silver, 1.5f);
        }
        add(r, Kind::Choice, id);
    }
    void dial(float x, float y, float r, int id, const std::string &title, bool values = true,
              bool dark = false, float live = -1) {
        Rect hit{x - r - 8, y - r - 8, 2 * r + 16, 2 * r + 16};
        if (values)
            hit.h += 14;
        add(hit, Kind::Knob, id);
        bool active = over(hit) || held == id;
        float v = specs[id].norm(p[id]);
        float a = .75f * pi, b = 1.5f * pi, t = a + b * v;
        auto tick = [&](float k, float start, float end, C c, float w) {
            float dx = std::cos(k), dy = std::sin(k);
            line(x + start * dx, y + start * dy, x + end * dx, y + end * dy, c, w);
        };
        if (r >= 17)
            for (int i = 0; i <= 20; ++i)
                tick(a + i * b / 20, r + 5, r + (i % 5 ? 8 : 12), fade(f.ink, i % 5 ? .55f : .98f),
                     i % 5 ? 1 : 1.65f);
        else {
            for (int i = 0; i <= 24; ++i)
                tick(a + i * b / 24, r + 3, r + 5, i <= 24 * v ? f.sub : f.edge, 1.6f);
        }
        if (live >= 0 && std::abs(live - v) > .005f) {
            const float lt = a + b * std::clamp(live, 0.f, 1.f);
            beginPath();
            arc(x, y, r + 3.5f, std::min(t, lt), std::max(t, lt), CW);
            strokeColor(fade(f.accent, .85f));
            strokeWidth(2.2f);
            stroke();
        }
        beginPath();
        circle(x + 1, y + 5, r + 9);
        fillPaint(
            radialGradient(x + 1, y + 5, r - 3, r + 9, fade(blackInk, .84f), fade(blackInk, 0)));
        fill();
        auto cap = [&](float off, float radius, C c1, C c2) {
            beginPath();
            for (int i = 0; i < 144; ++i) {
                float k = 2 * pi * i / 144.f;
                float rr = radius - (i % 6 == 0                 ? r * .04f
                                     : i % 6 == 1 || i % 6 == 5 ? r * .012f
                                                                : 0);
                float X = x + std::cos(k) * rr, Y = y + off + std::sin(k) * rr;
                if (i)
                    lineTo(X, Y);
                else
                    moveTo(X, Y);
            }
            closePath();
            fillPaint(linearGradient(x - r * .42f, y - r, x + .3f * r, y + r, c1, c2));
            fill();
        };
        cap(3, r + .5f, dark ? C(51, 49, 46) : C(170, 159, 136), dark ? C(6, 6, 6) : C(91, 83, 71));
        cap(0, r, dark ? C(72, 71, 68) : C(255, 249, 231), dark ? C(23, 23, 22) : C(191, 179, 156));
        beginPath();
        circle(x, y, r * .91f);
        fillPaint(linearGradient(x, y - r, x, y + r, dark ? C(54, 53, 51) : C(244, 236, 215),
                                 dark ? C(36, 36, 35) : C(223, 212, 191)));
        fill();
        if (active) {
            beginPath();
            circle(x, y, r + 2);
            strokeWidth(1.4f);
            strokeColor(white);
            stroke();
        }
        tick(t, r * .34f, r, dark ? f.accent : f.pointer, r > 40 ? 5 : r > 24 ? 3 : 2.2f);
        if (!title.empty())
            label(x, y - r - (r < 17 ? 13 : 20), title, r >= 26 ? 13 : 11.5f, f.ink, ALIGN_CENTER,
                  true, r < 17 ? .2f : .6f);
        if (values)
            label(x, y + r + (r < 17 ? 12 : 14), display(id, p[id]), r >= 26 ? 13 : 11.5f,
                  active ? f.light : f.sub, ALIGN_CENTER, true);
    }
    void grid(Rect r, int nx = 10, int ny = 4) {
        for (int i = 1; i < nx; ++i)
            line(r.x + r.w * i / nx, r.y, r.x + r.w * i / nx, r.y + r.h, fade(silver, .13f));
        for (int i = 1; i < ny; ++i)
            line(r.x, r.y + r.h * i / ny, r.x + r.w, r.y + r.h * i / ny, fade(silver, .13f));
    }
};
} // namespace awakth
