// SPDX-License-Identifier: GPL-3.0-or-later
// Independent forward enumeration. See docs/reference for epochs and sources.
bool embolismic(int y){return (7*y+1)%19 < 7;}
I new_year(int y) {
    // Molad tohu, Sunday zero. Retain hours from 18:00, before postponement.
    I months=235*((y-1)/19);
    for(int n=1;n<=(y-1)%19;++n) months+=12+embolismic(n);
    I parts=204+793*months;
    I hours=5+12*months+parts/1080;
    I day=1+29*months+hours/24;
    I clock=(hours%24)*1080+parts%1080;
    if (clock>=19440 || (day%7==2 && clock>=9924 && !embolismic(y)) ||
        (day%7==1 && clock>=16789 && embolismic(y-1))) ++day;
    if (day%7==0 || day%7==3 || day%7==5) ++day;
    return 347997+day;
}
template<class Append> void construct(Append add) {
    for(int y=5500;y<=5900;++y) {
        I j=new_year(y), duration=new_year(y+1)-j;
        REQUIRE((duration>=353 && duration<=355) || (duration>=383 && duration<=385));
        int sizes[]={30,29+(duration%10==5),30-(duration%10==3),29,30,
                     embolismic(y)?30:0,29,30,29,30,29,30,29};
        for(int m=1;m<=13;++m) if(sizes[m-1]){
            add(j,y,m,sizes[m-1]);
            j+=sizes[m-1];
        }
    }
}
F fields(Period a,int d) {
    F f{a.year,a.month,d+base,a.aux,a.special};

    return f;
}
I year_target([[maybe_unused]] const std::vector<Period>& v,I i,int delta) {
    int wanted=v[i].month;
    if(wanted==6 && !embolismic(int(v[i].year)+delta)) wanted=7;
    for(I k=i+delta;k>=0 && k<I(v.size());k+=delta)
        if(v[k].year==v[i].year+delta && v[k].month==wanted) return k;
    return -1;
}
