#include "ui/icons.h"

#include "ui/svg.h"

namespace vexa::icons
{
namespace
{
constexpr float k_view_box = 24.f;
constexpr float k_stroke = 2.f;
}

void draw(id which, ImDrawList* dl, const ImVec2& top_left, float box, ImU32 col)
{
    const auto shape = [&](const svg::shape& s)
    { svg::stroke(dl, s, top_left, box / k_view_box, col, k_stroke); };
    const auto path = [&](const char* d) { shape(svg::path(d)); };
    const auto circle = [&](float cx, float cy, float r) { shape(svg::circle(cx, cy, r)); };
    const auto rect = [&](float x, float y, float w, float h, float rx)
    { shape(svg::rounded_rect(x, y, w, h, rx)); };

    switch (which)
    {
    case id::chevron_right:
        path("m9 18 6-6-6-6");
        break;

    case id::chevron_down:
        path("m6 9 6 6 6-6");
        break;

    case id::package:
        path("M11 21.73a2 2 0 0 0 2 0l7-4A2 2 0 0 0 21 16V8a2 2 0 0 0-1-1.73l-7-4a2 2 0 0 0-2 0l-7 "
             "4A2 2 0 0 0 3 8v8a2 2 0 0 0 1 1.73z");
        path("M12 22V12");
        path("M3.29 7 12 12 20.71 7");
        path("m7.5 4.27 9 5.15");
        break;

    case id::wrench:
        path("M14.7 6.3a1 1 0 0 0 0 1.4l1.6 1.6a1 1 0 0 0 1.4 0l3.77-3.77a6 6 0 0 1-7.94 "
             "7.94l-6.91 6.91a2.12 2.12 0 0 1-3-3l6.91-6.91a6 6 0 0 1 7.94-7.94l-3.76 3.76z");
        break;

    case id::crosshair:
        circle(12, 12, 10);
        path("M22 12h-4");
        path("M6 12H2");
        path("M12 6V2");
        path("M12 22v-4");
        break;

    case id::eye:
        path("M2.062 12.348a1 1 0 0 1 0-.696 10.75 10.75 0 0 1 19.876 0 1 1 0 0 1 0 .696 10.75 "
             "10.75 0 0 1-19.876 0");
        circle(12, 12, 3);
        break;

    case id::settings:
        path("M9.671 4.136a2.34 2.34 0 0 1 4.659 0 2.34 2.34 0 0 0 3.319 1.915 2.34 2.34 0 0 1 "
             "2.33 4.033 2.34 2.34 0 0 0 0 3.831 2.34 2.34 0 0 1-2.33 4.033 2.34 2.34 0 0 "
             "0-3.319 1.915 2.34 2.34 0 0 1-4.659 0 2.34 2.34 0 0 0-3.32-1.915 2.34 2.34 0 0 "
             "1-2.33-4.033 2.34 2.34 0 0 0 0-3.831A2.34 2.34 0 0 1 6.35 6.051a2.34 2.34 0 0 0 "
             "3.319-1.915");
        circle(12, 12, 3);
        break;

    case id::pen_tool:
        path("M15.707 21.293a1 1 0 0 1-1.414 0l-1.586-1.586a1 1 0 0 1 0-1.414l5.586-5.586a1 1 0 0 "
             "1 1.414 0l1.586 1.586a1 1 0 0 1 0 1.414z");
        path("m18 13-1.375-6.874a1 1 0 0 0-.746-.776L3.235 2.028a1 1 0 0 0-1.207 1.207L5.35 "
             "15.879a1 1 0 0 0 .776.746L13 18");
        path("m2.3 2.3 7.286 7.286");
        circle(11, 11, 2);
        break;

    case id::car:
        path("M19 17h2c.6 0 1-.4 1-1v-3c0-.9-.7-1.7-1.5-1.9C18.7 10.6 16 10 16 "
             "10s-1.3-1.4-2.2-2.3c-.5-.4-1.1-.7-1.8-.7H5c-.6 0-1.1.4-1.4.9l-1.4 2.9A3.7 3.7 0 0 0 "
             "2 12v4c0 .6.4 1 1 1h2");
        circle(7, 17, 2);
        path("M9 17h6");
        circle(17, 17, 2);
        break;

    case id::radar:
        path("M19.07 4.93A10 10 0 0 0 6.99 3.34");
        path("M4 6h.01");
        path("M2.29 9.62A10 10 0 1 0 21.31 8.35");
        path("M16.24 7.76A6 6 0 1 0 8.23 16.67");
        path("M12 18h.01");
        path("M17.99 11.66A6 6 0 0 1 15.77 16.67");
        circle(12, 12, 2);
        path("m13.41 10.59 5.66-5.66");
        break;

    case id::user:
        path("M19 21v-2a4 4 0 0 0-4-4H9a4 4 0 0 0-4 4v2");
        circle(12, 7, 4);
        break;

    case id::activity:
        path("M22 12h-2.48a2 2 0 0 0-1.93 1.46l-2.35 8.36a.25.25 0 0 1-.48 0L9.24 2.18a.25.25 0 0 "
             "0-.48 0l-2.35 8.36A2 2 0 0 1 4.49 12H2");
        break;

    case id::move:
        path("M12 2v20");
        path("m15 19-3 3-3-3");
        path("m19 9 3 3-3 3");
        path("M2 12h20");
        path("m5 9-3 3 3 3");
        path("m9 5 3-3 3 3");
        break;

    case id::camera:
        path("M14.5 4h-5L7 7H4a2 2 0 0 0-2 2v9a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2V9a2 2 0 0 "
             "0-2-2h-3l-2.5-3z");
        circle(12, 13, 3);
        break;

    case id::monitor:
        rect(2, 3, 20, 14, 2);
        path("M8 21h8");
        path("M12 17v4");
        break;

    case id::folder:
        path("M20 20a2 2 0 0 0 2-2V8a2 2 0 0 0-2-2h-7.9a2 2 0 0 1-1.69-.9L9.6 3.9A2 2 0 0 0 7.93 "
             "3H4a2 2 0 0 0-2 2v13a2 2 0 0 0 2 2Z");
        break;

    case id::save:
        path("M15.2 3a2 2 0 0 1 1.4.6l3.8 3.8a2 2 0 0 1 .6 1.4V19a2 2 0 0 1-2 2H5a2 2 0 0 "
             "1-2-2V5a2 2 0 0 1 2-2z");
        path("M17 21v-7a1 1 0 0 0-1-1H8a1 1 0 0 0-1 1v7");
        path("M7 3v4a1 1 0 0 0 1 1h7");
        break;

    case id::download:
        path("M12 15V3");
        path("M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4");
        path("m7 10 5 5 5-5");
        break;

    case id::plus:
        path("M5 12h14");
        path("M12 5v14");
        break;

    case id::trash:
        path("M3 6h18");
        path("M19 6v14c0 1-1 2-2 2H7c-1 0-2-1-2-2V6");
        path("M8 6V4c0-1 1-2 2-2h4c1 0 2 1 2 2v2");
        break;

    case id::mouse:
        rect(5, 2, 14, 20, 7);
        path("M12 6v4");
        break;

    case id::keyboard:
        rect(2, 4, 20, 16, 2);
        path("M10 8h.01");
        path("M12 12h.01");
        path("M14 8h.01");
        path("M16 12h.01");
        path("M18 8h.01");
        path("M6 8h.01");
        path("M7 16h10");
        path("M8 12h.01");
        break;
    }
}
}
