// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "model.hpp"
#include "host.hpp"
#include "language.hpp"

namespace calendar {
inline void render(Text& t,Day j,const Date& d,Part part) {
    const bool local=language([](unsigned tag) {
        return tag==code('h','e') ? 1 : tag==code('e','n') ? 0 : -1;
    });
    if (part==dayPart) { t.number(d.day); return; }
    auto year=[&] {

        t.number(d.year);
    };
    if (part==yearPart) { year(); return; }
    static constexpr const char* months[] = {
        "Tishri", "Heshvan", "Kislev", "Tevet",
        "Shevat", "Adar I", "Adar", "Nisan",
        "Iyar", "Sivan", "Tamuz", "Av",
        "Elul"
    };
    static constexpr const char* weekdays[] = {
        "Monday", "Tuesday", "Wednesday", "Thursday",
        "Friday", "Saturday", "Sunday"
    };
    static constexpr const char* translated[] = {
        "תשרי", "חשוון", "כסלו", "טבת",
        "שבט", "אדר א׳", "אדר", "ניסן",
        "אייר", "סיוון", "תמוז", "אב",
        "אלול"
    };
    static constexpr const char* names[] = {
        "יום שני", "יום שלישי", "יום רביעי", "יום חמישי",
        "יום שישי", "שבת", "יום ראשון"
    };
    const char* month=local ? translated[d.month-1] : months[d.month-1];
    if (d.month==7 && embolismic(d.year)) month=local ? "אדר ב׳" : "Adar II";
    if (part==monthPart) { t.write(month); return; }
    auto weekday=[&] {
        const int w=wrap(j,7);
        t.write(local ? names[w] : label(DAY_1+(w+1)%7,weekdays[w]));
    };
    if (part==fullPart) { weekday(); t.write(", "); }
    t.number(d.day); t.put(' '); t.write(month); t.put(' '); year();
    t.write(local ? " לבריאת העולם" : " AM");
}
} // namespace calendar
