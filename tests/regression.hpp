// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, true, 5643, 2, 29, 0, false},
        {2408762, true, 5643, 3, 1, 0, false},
        {2440588, true, 5730, 4, 23, 0, false},
        {2451545, true, 5760, 4, 23, 0, false},
        {2460311, true, 5784, 4, 20, 0, false},
        {2518000, true, 5942, 4, 6, 0, false},
        {2518001, true, 5942, 4, 7, 0, false},
        {260090, true, -240, 5, 4, 0, false},
        {594571, true, 676, 2, 22, 0, false},
        {1244983, true, 2456, 12, 23, 0, false},
        {1721269, true, 3760, 12, 10, 0, false},
        {2073154, true, 4724, 4, 8, 0, false},
        {2337169, true, 5447, 2, 19, 0, false},
        {2415084, true, 5660, 7, 4, 0, false},
        {2416293, true, 5663, 11, 2, 0, false},
        {2417556, true, 5667, 3, 24, 0, false},
        {2418189, true, 5668, 13, 8, 0, false},
        {2419449, true, 5672, 5, 28, 0, false},
        {2420712, true, 5675, 12, 22, 0, false},
        {2421975, true, 5679, 5, 15, 0, false},
        {2422608, true, 5681, 1, 28, 0, false},
        {2423871, true, 5684, 7, 20, 0, false},
        {2425131, true, 5687, 13, 10, 0, false},
        {2426391, true, 5691, 7, 1, 0, false},
        {2427021, true, 5693, 2, 10, 0, false},
        {2428278, true, 5696, 8, 27, 0, false},
        {2429541, true, 5700, 1, 21, 0, false},
        {2430801, true, 5703, 7, 10, 0, false},
        {2431431, true, 5705, 3, 20, 0, false},
        {2432694, true, 5708, 9, 13, 0, false},
        {2433957, true, 5712, 2, 7, 0, false},
        {2435220, true, 5715, 8, 30, 0, false},
        {2435853, true, 5717, 5, 12, 0, false},
        {2437116, true, 5720, 11, 5, 0, false},
        {2438373, true, 5724, 3, 23, 0, false},
        {2439636, true, 5727, 9, 15, 0, false},
        {2440896, true, 5731, 2, 6, 0, false},
        {2441526, true, 5732, 12, 16, 0, false},
        {2442789, true, 5736, 5, 9, 0, false},
        {2444049, true, 5739, 10, 29, 0, false},
        {2445309, true, 5743, 3, 19, 0, false},
        {2445939, true, 5744, 12, 28, 0, false},
        {2447202, true, 5748, 5, 22, 0, false},
        {2448465, true, 5751, 12, 16, 0, false},
        {2449725, true, 5755, 5, 6, 0, false},
        {2450349, true, 5757, 1, 9, 0, false},
        {2451323, true, 5759, 10, 9, 0, false},
        {2451744, true, 5760, 11, 15, 0, false},
        {2452165, true, 5761, 13, 24, 0, false},
        {2452578, true, 5763, 2, 24, 0, false},
        {2453838, true, 5766, 8, 14, 0, false},
        {2455101, true, 5770, 1, 8, 0, false},
        {2456361, true, 5773, 7, 27, 0, false},
        {2456994, true, 5775, 3, 10, 0, false},
        {2458257, true, 5778, 10, 4, 0, false},
        {2459517, true, 5782, 2, 23, 0, false},
        {2460780, true, 5785, 8, 16, 0, false},
        {2461410, true, 5787, 4, 25, 0, false},
        {2462670, true, 5790, 10, 16, 0, false},
        {2463933, true, 5794, 3, 9, 0, false},
        {2465193, true, 5797, 9, 29, 0, false},
        {2466456, true, 5801, 2, 21, 0, false},
        {2467083, true, 5802, 11, 29, 0, false},
        {2468343, true, 5806, 4, 19, 0, false},
        {2469603, true, 5809, 10, 10, 0, false},
        {2470863, true, 5813, 2, 29, 0, false},
        {2471496, true, 5814, 12, 12, 0, false},
        {2472759, true, 5818, 5, 5, 0, false},
        {2474007, true, 5821, 11, 13, 0, false},
        {2475267, true, 5825, 4, 3, 0, false},
        {2475900, true, 5826, 13, 16, 0, false},
        {2477160, true, 5830, 7, 6, 0, false},
        {2478423, true, 5833, 11, 29, 0, false},
        {2479686, true, 5837, 4, 22, 0, false},
        {2480313, true, 5839, 1, 29, 0, false},
        {2481576, true, 5842, 7, 21, 0, false},
        {2482839, true, 5845, 13, 15, 0, false},
        {2484102, true, 5849, 7, 9, 0, false},
        {2484732, true, 5851, 2, 18, 0, false},
        {2485992, true, 5854, 9, 8, 0, false},
        {2487255, true, 5858, 2, 2, 0, false},
        {2494723, true, 5878, 7, 27, 0, false},
        {2742006, true, 6555, 7, 21, 0, false},
        {3236475, true, 7909, 5, 2, 0, false},
        {3949153, true, 9860, 8, 17, 0, false},
        {4678466, true, 11857, 4, 13, 0, false},
        {5373481, true, 13760, 2, 25, 0, false},
        {INT64_MIN, false, 12345, 12, 23, 4, true},
        {INT64_MAX, false, 12345, 12, 23, 4, true},
        {-97559413, false, 12345, 12, 23, 4, true},
        {102440588, false, 12345, 12, 23, 4, true},
        {0, true, -952, 4, 20, 0, false},
        {2415080, true, 5660, 6, 30, 0, false},
        {2451604, true, 5760, 6, 23, 0, false},
        {2460676, true, 5785, 3, 30, 0, false},
        {2460375, true, 5784, 6, 25, 0, false},
        {2460404, true, 5784, 7, 24, 0, false},
        {2460587, true, 5785, 1, 1, 0, false},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, true, 2408733},
        {2408761, 1, -25, true, 2408023},
        {2408761, 1, -1, true, 2408731},
        {2408761, 1, 0, true, 2408761},
        {2408761, 1, 1, true, 2408790},
        {2408761, 1, 25, true, 2409498},
        {2408761, 2, -25, true, 2399635},
        {2408761, 2, -1, true, 2408406},
        {2408761, 2, 0, true, 2408761},
        {2408761, 2, 1, true, 2409144},
        {2408761, 2, 25, true, 2417886},
        {2408762, 0, 0, true, 2408762},
        {2408762, 1, -25, true, 2408024},
        {2408762, 1, -1, true, 2408733},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408791},
        {2408762, 1, 25, true, 2409500},
        {2408762, 2, -25, true, 2399637},
        {2408762, 2, -1, true, 2408408},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409145},
        {2408762, 2, 25, true, 2417887},
        {2440588, 0, 0, true, 2440566},
        {2440588, 1, -25, true, 2439850},
        {2440588, 1, -1, true, 2440559},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440617},
        {2440588, 1, 25, true, 2441327},
        {2440588, 2, -25, true, 2431464},
        {2440588, 2, -1, true, 2440235},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440972},
        {2440588, 2, 25, true, 2449713},
        {2451545, 0, 0, true, 2451523},
        {2451545, 1, -25, true, 2450805},
        {2451545, 1, -1, true, 2451515},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451574},
        {2451545, 1, 25, true, 2452282},
        {2451545, 2, -25, true, 2442419},
        {2451545, 2, -1, true, 2451190},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451928},
        {2451545, 2, 25, true, 2460699},
        {2460311, 0, 0, true, 2460292},
        {2460311, 1, -25, true, 2459573},
        {2460311, 1, -1, true, 2460282},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460340},
        {2460311, 1, 25, true, 2461050},
        {2460311, 2, -25, true, 2451187},
        {2460311, 2, -1, true, 2459958},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460696},
        {2460311, 2, 25, true, 2469436},
        {2518000, 0, 0, true, 2517995},
        {2518000, 1, -25, true, 2517263},
        {2518000, 1, -1, true, 2517971},
        {2518000, 1, 0, true, 2518000},
        {2518000, 1, 1, true, 2518029},
        {2518000, 1, 25, true, 2518739},
        {2518000, 2, -25, true, 2508875},
        {2518000, 2, -1, true, 2517647},
        {2518000, 2, 0, true, 2518000},
        {2518000, 2, 1, true, 2518385},
        {2518000, 2, 25, true, 2527156},
        {2518001, 0, 0, true, 2517995},
        {2518001, 1, -25, true, 2517264},
        {2518001, 1, -1, true, 2517972},
        {2518001, 1, 0, true, 2518001},
        {2518001, 1, 1, true, 2518030},
        {2518001, 1, 25, true, 2518740},
        {2518001, 2, -25, true, 2508876},
        {2518001, 2, -1, true, 2517648},
        {2518001, 2, 0, true, 2518001},
        {2518001, 2, 1, true, 2518386},
        {2518001, 2, 25, true, 2527157},
        {2460311, 1, -1, true, 2460282},
        {2460345, 0, 0, true, 2460321},
        {2460379, 2, 1, true, 2460764},
        {2460430, 1, 1, true, 2460460},
        {2460464, 2, 1, true, 2460819},
        {2460515, 1, 1, true, 2460544},
        {2460549, 2, -1, true, 2460166},
        {2460600, 1, -1, true, 2460571},
        {2460634, 2, -1, true, 2460251},
        {2460685, 1, -1, true, 2460655},
        {2460719, 0, 0, true, 2460706},
        {2460753, 2, 1, true, 2461107},
        {2460804, 0, 0, true, 2460795},
        {2460838, 2, 1, true, 2461192},
        {2460889, 1, 1, true, 2460919},
        {2460923, 2, -1, true, 2460568},
        {2460974, 1, 1, true, 2461003},
        {2461008, 2, -1, true, 2460654},
        {2461059, 1, -1, true, 2461029},
        {2461093, 0, 0, true, 2461090},
        {2461144, 1, -1, true, 2461115},
        {2461178, 0, 0, true, 2461178},
        {2461212, 2, 1, true, 2461597},
        {2461263, 1, 1, true, 2461293},
        {2461297, 2, 1, true, 2461682},
        {2461348, 1, 1, true, 2461378},
        {2461382, 2, -1, true, 2461027},
        {2461433, 1, -1, true, 2461404},
        {2461467, 2, -1, true, 2461112},
        {2461518, 1, -1, true, 2461489},
        {2461552, 0, 0, true, 2461534},
        {2461586, 2, 1, true, 2461941},
        {2461637, 0, 0, true, 2461622},
        {2461671, 2, 1, true, 2462026},
        {2461722, 1, 1, true, 2461752},
        {2461756, 2, 1, true, 2462110},
        {-97559412, 0, 0, false, 1234567890},
    };
    for (const auto &r : dates) {
        context=r.j;
        F f{12345,12,23,4,true};
        REQUIRE(p->fields_from_jdn(p,r.j,&f)==r.ok);
        REQUIRE(f.year==r.year && f.month==r.month && f.day==r.day);
        REQUIRE(f.auxiliary==r.aux && f.special==r.special);
    }
    for (const auto &r : moves) {
        context=r.j;
        I target=1234567890;
        bool ok = r.action==0 ? p->period_start(p,r.j,&target)
            : (r.action==1 ? p->add_periods : p->add_years)(p,r.j,r.amount,&target);
        REQUIRE(ok==r.ok && target==r.target);
    }
    static constexpr Label texts[] = {
        {"en", 2460311, 5, "Monday, 20 Tevet 5784 AM"},
        {"en_AU", 0, 5, "Monday, 20 Tevet -952 AM"},
        {"en_AU", 2415080, 5, "Thursday, 30 Adar I 5660 AM"},
        {"en_AU", 2451604, 5, "Tuesday, 23 Adar I 5760 AM"},
        {"en_AU", 2460676, 5, "Tuesday, 30 Kislev 5785 AM"},
        {"en_AU", 2460375, 5, "Tuesday, 25 Adar I 5784 AM"},
        {"en_AU", 2460404, 5, "Wednesday, 24 Adar II 5784 AM"},
        {"en_AU", 2460587, 5, "Thursday, 1 Tishri 5785 AM"},
        {"he", 2460375, 5, "יום שלישי, 25 אדר א׳ 5784 לבריאת העולם"},
    };
    for (const auto &r : texts) {
        REQUIRE(setenv("LANGUAGE",r.language,1)==0);
        REQUIRE(label(p,r.j,r.part)==r.expected);
    }
    REQUIRE(setenv("LANGUAGE","en",1)==0);
    for (auto move : {p->add_periods,p->add_years}) {
        I answer=882;
        REQUIRE(!move(p,low,INT32_MIN,&answer) && answer==882);
        REQUIRE(!move(p,high,INT32_MAX,&answer) && answer==882);
        REQUIRE(!move(p,2451545,1,nullptr));
    }
    char mark='?';
    size_t bytes=97;
    REQUIRE(!p->format(p,2451545,Part(0),&mark,1,&bytes));
    REQUIRE(!p->format(p,2451545,Part(2),&mark,0,&bytes));
    REQUIRE(!p->format(p,2451545,Part(1),nullptr,512,&bytes));
    REQUIRE(!p->format(p,2451545,Part(6),&mark,1,&bytes));
    REQUIRE(bytes==97 && mark=='?');
    // Walk the post-epoch years even where the independent almanac ends earlier.
    I first=0;
    REQUIRE(p->period_start(p,2440588,&first));
    while (first<2473826) {
        context=first;
        I after=0,back=0;
        REQUIRE(p->add_periods(p,first,1,&after) && after>first && after-first<=31);
        REQUIRE(p->add_periods(p,after,-1,&back) && back==first);
        for (I j=first; j<after; ++j) {
            context=j;
            F f{};
            REQUIRE(p->fields_from_jdn(p,j,&f) && f.day==j-first+base);
            REQUIRE(p->period_start(p,j,&back) && back==first);
            REQUIRE(p->add_years(p,j,0,&back) && back==j);
        }
        for(int part=1;part<=5;++part) label(p,after-1,part);
        first=after;
    }
    std::puts("Matched 206 fixed cases and calendar boundary checks");
}
