// SPDX-License-Identifier: GPL-3.0-or-later
#include "module.hpp"
#include <array>
#include <limits>
#include <string>

namespace {
constexpr int64_t low=-97559412LL, high=102440587LL;
constexpr int firstDay=1;
void labels(const API* p,int64_t j) {
    std::array<char,512> full{}, guard{};
    for (int i=1;i<=5;++i) {
        const auto part=static_cast<Part>(i);
        size_t size=0;
        CHECK(p->format(p,j,part,full.data(),full.size(),&size));
        CHECK(size && size<full.size() && size==std::strlen(full.data()));
        guard.fill('!');
        auto before=guard;
        size_t n=987;
        CHECK(!p->format(p,j,part,guard.data(),size,&n));
        CHECK(n==987 && guard==before);
        CHECK(p->format(p,j,part,guard.data(),size+1,nullptr));
        CHECK(std::memcmp(full.data(),guard.data(),size+1)==0);
        if (size+1<guard.size()) CHECK(guard[size+1]=='!');
    }
}
void limits(const API* p) {
    Fields f{123,4,5,6,true};
    int64_t result=999;
    CHECK(!p->fields_from_jdn(p,low-1,&f) && f.year==123 && f.special);
    CHECK(!p->fields_from_jdn(p,high+1,&f) && f.month==4 && f.day==5);
    CHECK(!p->fields_from_jdn(p,2451545,nullptr));
    CHECK(!p->period_start(p,2451545,nullptr));
    CHECK(!p->format(p,2451545,Part(1),nullptr,512,nullptr));
    char c='!';
    CHECK(!p->format(p,2451545,Part(0),&c,1,nullptr) && c=='!');
    CHECK(!p->format(p,2451545,Part(2),&c,0,nullptr) && c=='!');
    for (auto move:{p->add_periods,p->add_years}) {
        CHECK(!move(p,2451545,1,nullptr));
        CHECK(!move(p,low,-1,&result) && result==999);
        CHECK(!move(p,high,1,&result) && result==999);
        CHECK(!move(p,low,INT32_MIN,&result) && result==999);
        CHECK(!move(p,high,INT32_MAX,&result) && result==999);
        for (auto j:{low,high}) {
            CHECK(p->fields_from_jdn(p,j,&f));
            int64_t x=0;
            CHECK(move(p,j,0,&x) && x==j);
            labels(p,j);
        }
    }
}
void continuity(const API* p) {
    int64_t start=0;
    CHECK(p->period_start(p,2440588,&start));
    while (start<2473826) {
        int64_t next=0, back=0;
        CHECK(p->add_periods(p,start,1,&next) && next>start && next-start<=31);
        CHECK(p->add_periods(p,next,-1,&back) && back==start);
        for (int64_t j=start;j<next;++j) {
            Fields f{};
            int64_t a=0;
            CHECK(p->fields_from_jdn(p,j,&f) && f.day==j-start+firstDay);
            CHECK(p->period_start(p,j,&a) && a==start);
            CHECK(p->add_years(p,j,0,&a) && a==j);
        }
        labels(p,next-1);
        start=next;
    }
}
void regression(const API* p) {
    // Selected dates from the pre-rewrite public ABI, independent of model.hpp.
    struct Row { int64_t j, y; int m, d, era; bool special; const char* full; };
    constexpr Row cases[]={
        {0,-952,4,20,0,false,"Monday, 20 Tevet -952 AM"},
        {2415080,5660,6,30,0,false,"Thursday, 30 Adar I 5660 AM"},
        {2451604,5760,6,23,0,false,"Tuesday, 23 Adar I 5760 AM"},
        {2460676,5785,3,30,0,false,"Tuesday, 30 Kislev 5785 AM"},
        {2460375,5784,6,25,0,false,"Tuesday, 25 Adar I 5784 AM"},
        {2460404,5784,7,24,0,false,"Wednesday, 24 Adar II 5784 AM"},
        {2460587,5785,1,1,0,false,"Thursday, 1 Tishri 5785 AM"},
    };
    for (auto row:cases) {
        Fields d{};
        CHECK(p->fields_from_jdn(p,row.j,&d));
        CHECK(d.year==row.y && d.month==row.m && d.day==row.d);
        CHECK(d.auxiliary==row.era && d.special==row.special);
        char label[512];
        CHECK(p->format(p,row.j,Part(5),label,sizeof label,nullptr));
        CHECK(!std::strcmp(label,row.full));
    }
    {
        CHECK(!setenv("LANGUAGE","he",1));
        char label[512];
        CHECK(p->format(p,2460375,Part(5),label,sizeof label,nullptr));
        CHECK(!std::strcmp(label,"יום שלישי, 25 אדר א׳ 5784 לבריאת העולם"));
        CHECK(!setenv("LANGUAGE","en_AU",1));
    }
}
}
int main(int argc,char** argv) {
    CHECK(argc==2 && setenv("LANGUAGE","en_AU",1)==0);
    Module module(argv[1],"hebrew","Hebrew Calendar");
    limits(module.p);
    continuity(module.p);
    regression(module.p);
    std::cout<<"hebrew passed bounds, continuity, labels and ABI checks\n";
}
