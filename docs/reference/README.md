# Hebrew Calendar · reference edition

[Overview](../../README.md) · [Reconstruction and conformance](REBUILD.md) · [Coverage register](COVERAGE.md)

## Origins and interpretation

The fixed Hebrew calendar places months on a lunisolar cycle. Traditional civil years begin at Tishri. Religious month numbering can begin at Nisan, so a bare month number is ambiguous. A molad is a mean conjunction. The deḥiyyot are postponements of the New Year.

## Construction and inverse conversion

Use 1080 parts per hour and 25920 per day. Treat Sunday as 0. Years 3, 6, 8, 11, 14, 17 and 19 of a 19-year cycle have an extra month. Count 235 lunations per complete cycle before Y, then twelve or thirteen for each remaining year. The first molad is Monday, 5 hours 204 parts from the conventional evening origin. Add 29 days 12 hours 793 parts per lunation. Reduce to integer day d, with Monday of the first week numbered 1, and parts p.

Advance d once if p≥19440, or Tuesday with p≥9924 in an ordinary year, or Monday with p≥16789 after a leap year. Then advance once if Sunday, Wednesday or Friday. The resulting Tishri start is 347997+d. Subtract successive starts to obtain L. Ordinary years have 353–355 days, leap years 383–385.

Use lengths 30, 29, 30, 29, 30, leap-dependent 30 or absent, 29, 30, 29, 30, 29, 30, 29. Increase month 2 by one if L ends in 5. Shorten month 3 by one if L ends in 3. An absent month occupies no days. Preserve slot 6 for Adar I and slot 7 for Adar or Adar II. Year moves from slot 6 to a common year select 7.

## Worked example

1 Tishri 5785 is Thursday 3 October 2024, day 2460587. The preceding year 5784 has Adar I and Adar II. Advancing one period from Shevat of 5784 selects slot 6. The same operation in 5785 skips to 7.

## Scope and uncertainty

A civil JDN identifies the daylight label. A user wanting the evening boundary must determine sunset externally before selecting the proper day. This table does not reconstruct an ancient court’s observation.

## Display conventions

Use AM after the compound year. In Hebrew use לבריאת העולם. Resolve the Adar name using the leap rule even though the numeric slot is always 7.

### Ordered vocabulary and tables

| Set | Values in calendar order |
| --- | --- |
| Months | Tishri, Heshvan, Kislev, Tevet, Shevat, Adar I, Adar, Nisan, Iyar, Sivan, Tamuz, Av, Elul |
| Weekdays | Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday |
| Local month names | תשרי, חשוון, כסלו, טבת, שבט, אדר א׳, אדר, ניסן, אייר, סיוון, תמוז, אב, אלול |
| Local weekdays | יום שני, יום שלישי, יום רביעי, יום חמישי, יום שישי, שבת, יום ראשון |

Language tags recognised by the embedded selector include he, en.

## Day numbers and arithmetic

Use J for the integral Julian day number of the local civil date. Astronomical JD changes its integer at noon. On an already selected civil time axis J=floor(JD+0.5). At UTC midnight on 1 January 1970 JD=2440587.5, so J=2440588. A different civil offset can select a neighbouring date. The provider receives J after this choice. It never changes the underlying event instant.

For positive divisor b define div(a,b)=floor(a/b) and mod(a,b)=a−b×div(a,b). Thus div(−1,7)=−1 and mod(−1,7)=6. Correct a negative machine remainder before using it as an array index. The seven-day civil weekday index is J mod 7, where Monday is zero. Check the alignment at J=2451545, Saturday 1 January 2000. A proposal with days outside the week needs its own weekday rule.

### Gregorian and Julian coordinates

For astronomical year Y, count t=Y−1 complete years from the start of year 1. Year 0 means 1 BCE. Define the two January starts below.

```text
Gregorian = 1721426 + 365t + div(t,4) − div(t,100) + div(t,400)
Julian    = 1721424 + 365t + div(t,4)
```

Gregorian intercalation keeps multiples of four except centuries indivisible by 400. Julian keeps every multiple of four. A common year uses month lengths 31,28,31,30,31,30,31,31,30,31,30,31. Its month offsets are 0,31,59,90,120,151,181,212,243,273,304,334. Add one after February in a long year, then add day minus one. Validate month and day before doing the addition. The same formulas work on either side of the era with floor division.

### Inverting a monotone sequence

For a start function A, find y with A(y)≤J<A(y+1). Bracket the solution by doubling a signed interval about a known epoch or use whole cycles. Bisect until adjacent. Then subtract the selected start and walk the lengths in chronological order. If the remainder equals a period length, move to the next period. For nonuniform year labels, solve in the underlying coordinate and apply the era or cyclical transformation last.

```text
while upper − lower > 1
    middle ← lower + floor((upper − lower) / 2)
    if A(middle) ≤ J then lower ← middle else upper ← middle
remainder ← J − A(lower)
for each existing period in chronological order
    if remainder < length then return period, remainder + first_day
    remainder ← remainder − length
reject inconsistent evidence
```

Compute in checked arithmetic. On wide year domains avoid forming a product before range checks. In particular guard subtraction from the minimum signed day and shifting past the last representable period. Results outside the stated domain do not wrap.

### Navigation

For a fixed number N of chronological periods, let k be the zero-based chronological position. For a move of a periods compute z=k+a, carry div(z,N) years and select mod(z,N). For variable calendars step a serial month index or look up the adjoining year. Keep the source ordinal day, capped at the target length. A zero displacement preserves the original J exactly. A year move preserves the named period except where the profile specifies a missing period. A clamped move can lose information, so a round trip is guaranteed only if no day was clipped and no leap identity was lost.

Public fields are year, month, day, auxiliary and special in that order. Unless the chapter overrides them, months and days start at one, auxiliary is zero and special is false. Find the period start by subtracting day minus its origin. A week, festival or unnumbered interval can change the interpretation. The ABI directly exposes J to fields, formatting, period start, period movement and year movement. The inverse algorithm above is also useful for constructing test evidence.

## Provider interface

The module is `Hebrew Calendar.so`. Its stable identifier is `hebrew`. The precise C declarations are included in [the interface snapshot](../../interface/infiltratr/temporal_calendar.h) and the [resource metadata header](../../interface/infiltratr/temporal_resource.h), taken from Common commit `40229eeab44333eb49039826aca43e6e70e5259b`. Common supplies declarations. The published temporal provider ABI is version 1. Common’s filesystem version number is independent of this contract.

Export exactly `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_calendar_provider_v1` with C linkage. Both functions take no arguments and return pointers to immutable, process-lifetime tables. Use the native structure sizes including padding and ABI number 1. The metadata kind is 1. Set ID, exact display name `Hebrew Calendar` and the flags below. Use the same ID in the callback table. Keep the calendar symbols unversioned.

The inclusive input interval is **-97559412 to 102440587 JDN**. Representability and historical evidence have different limits. The three clock capability flags are false. The table stores size, version, calendar ID, fields_from_jdn, format, period_start, add_periods and add_years. Every callback starts with self and signed 64-bit JDN. Return fields through a pointer to signed 64-bit year, three signed 32-bit fields month, day, auxiliary, and a boolean special, in order. The last three operations output a signed 64-bit JDN. The two movement calls take a signed 32-bit delta before that pointer.

Format takes a date part after JDN, then destination, capacity and optional length. The public codes are 1 day, 2 month, 3 year, 4 short and 5 full. Reject code zero and unsupported parts. Use the part’s label alone for a component. For the ordinary English form write day, month, year separated by spaces. Full prepends the weekday, comma and space.

Read a language list in the order LANGUAGE, LC_ALL, LC_MESSAGES, LANG where supported. Scan complete tokens with region or encoding suffixes. Prefer the explicit local vocabulary when matched. Use the English fallback if no supported selection exists. For a host-supplied name accept only a nonempty, bounded and valid UTF-8 string. In the C locale use the English names. The optional weak host hooks are getenv and nl_langinfo where applicable. A missing hook must leave the fallback usable.

### Buffer and failure contract

A successful text return writes UTF-8, one NUL terminator and, if requested, the byte count excluding that terminator. Compute the entire length before writing. For a label requiring n bytes, n bytes of storage must fail and n+1 must succeed. Leave all outputs, lengths and guard bytes untouched on failure. Use caller-owned storage and avoid exceptions across the C boundary. Reject missing mandatory output pointers and guard arithmetic before committing results.

## Evidence and reproducibility

The independent [period generator](../../tests/rules.hpp) constructs a forward sequence from the declared epoch, month rules or dated almanac. The extended suite checks **146,442 consecutive days**, JDN 2356492 through 2502933, in 4,959 represented periods. It checks every field and period start, walks both directions by one and seven periods and checks neighbouring years where the target is within the evidence. Boundary months can contribute partial data. A separate endpoint test exercises the public range and the invalid values immediately outside it.

For one independent presentation check, take JDN 2460587. The full English face must be `Thursday, 1 Tishri 5785 AM`. For each selected display boundary the harness checks all five part codes, exact-fit and short buffers and preservation of sentinel bytes. The extended run also repeats field comparisons across eight threads.

## Sources and editions

The historical references record conventions and provide checks on interpretation. The exact epoch, boundaries, vocabulary and representation above define this software edition. A published observation, an extended calculation and a product display decision have distinct evidentiary value. External links supply provenance. The reconstruction procedure uses local files.

- [Traditional molad and postponement rules](<https://www.rabbinicalassembly.org/sites/default/files/public/resources-ideas/cj/classics/11-29-11-calendar/behold-a-moon-is-born.pdf#page=8>)
- [Traditional molad and postponement rules · further reading](<https://www.jewfaq.org/jewish_calendar_calculation>)
- [Dershowitz and Reingold · Calendrical Calculations, research catalogue](<https://reingold.co/calendars.shtml>)
- [US Naval Observatory · absolute day conversion](<https://aa.usno.navy.mil/faq/JD_formula.html>)
