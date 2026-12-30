// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "core.hpp"

namespace calendar {
inline constexpr Day low = -97559412, high = 102440587;
constexpr bool valid(Day j) { return j>=low && j<=high; }
// Serial lunations count from Tishri of year 1. Year boundaries use
// the traditional molad, measured in 1080 parts per hour, and postponements.
constexpr Day serial(Day y) { return quotient(235*y-234,19); }
constexpr bool embolismic(Day y) { return wrap(12*y+17,19)>=12; }
constexpr Day tishri(Day y) {
    const Day parts=serial(y)*765433+12084;
    const Day n=quotient(parts,25920);
    const int time=wrap(parts,25920);
    int delay=0;
    switch (wrap(n,7)) {
        case 0: delay=time>=23269 && embolismic(y-1); break;
        case 1: delay=2*(time>=16404 && !embolismic(y)); break;
        case 2: case 4: case 6: delay=1; break;
    }
    return 347998+n+delay;
}
struct Year {
    Day y, start;
    int length;
    constexpr explicit Year(Day year): y(year), start(tishri(y)),
        length(static_cast<int>(tishri(y+1)-start)) {}
    // The public numbering always reserves month 6 for Adar I.
    constexpr int size(int m) const {
        if (m==2) return 29+(length%10==5);
        if (m==3) return 30-(length%10==3);
        if (m==6) return length>360 ? 30 : 0;
        return 29+(m<=5 ? m%2 : 1-m%2);
    }
};
inline bool readDate(Day j, Date& d) {
    const Day months=quotient((j-347998)*25920,765433);
    Day y=quotient(19*months+252,235);
    if (tishri(y)>j) --y;
    else if (tishri(y+1)<=j) ++y;
    const Year a(y);
    int n=static_cast<int>(j-a.start),m=1;
    while (m<13 && n>=a.size(m)) { n-=a.size(m); ++m; }
    d={y,m,n+1,0,false};
    return true;
}
inline bool move(Day j, Day amount, bool years, Day& out) {
    Date d{};
    readDate(j,d);
    if (years) {
        d.year+=amount;
        if (d.month==6 && !embolismic(d.year)) ++d.month;
    } else {
        const Day target=serial(d.year)+d.month-1-(d.month>6 && !embolismic(d.year))+amount;
        d.year=quotient(target*19+252,235);
        d.month=1+static_cast<int>(target-serial(d.year));
        if (d.month>=6 && !embolismic(d.year)) ++d.month;
    }
    const Year a(d.year);
    out=a.start+lesser(a.size(d.month),d.day)-1;
    for (int m=1;m<d.month;++m) out+=a.size(m);
    return true;
}
static_assert(serial(20)-serial(1)==235 && tishri(5785)==2460587);

inline bool first(Day j, Day& out) {
    Date d{};
    if (!readDate(j,d)) return false;
    out = j - (d.day-1);
    return true;
}
} // namespace calendar
