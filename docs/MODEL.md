# Hebrew Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The fixed Hebrew calendar places months on a lunisolar cycle. Traditional civil years begin at Tishri. Religious month numbering can begin at Nisan, so a bare month number is ambiguous. A molad is a mean conjunction. The deḥiyyot are postponements of the New Year.

Use 1080 parts per hour and 25920 per day. Treat Sunday as 0. Years 3, 6, 8, 11, 14, 17 and 19 of a 19-year cycle have an extra month. Count 235 lunations per complete cycle before Y, then twelve or thirteen for each remaining year. The first molad is Monday, 5 hours 204 parts from the conventional evening origin. Add 29 days 12 hours 793 parts per lunation. Reduce to integer day d, with Monday of the first week numbered 1, and parts p.

Advance d once if p≥19440, or Tuesday with p≥9924 in an ordinary year, or Monday with p≥16789 after a leap year. Then advance once if Sunday, Wednesday or Friday. The resulting Tishri start is 347997+d. Subtract successive starts to obtain L. Ordinary years have 353–355 days, leap years 383–385.

Use lengths 30, 29, 30, 29, 30, leap-dependent 30 or absent, 29, 30, 29, 30, 29, 30, 29. Increase month 2 by one if L ends in 5. Shorten month 3 by one if L ends in 3. An absent month occupies no days. Preserve slot 6 for Adar I and slot 7 for Adar or Adar II. Year moves from slot 6 to a common year select 7.
