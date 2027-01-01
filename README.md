# Hebrew Calendar

The fixed Hebrew calendar places months on a lunisolar cycle. Traditional civil years begin at Tishri. Religious month numbering can begin at Nisan, so a bare month number is ambiguous. A molad is a mean conjunction. The deḥiyyot are postponements of the New Year.

The InfiltratorOS calendar resource `hebrew` implements the rules in the [Hebrew Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, Karaite calendars and regional festivals](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=14) from page 14
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Hebrew Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

A civil JDN identifies the daylight label. A user wanting the evening boundary must determine sunset externally before selecting the proper day. This table does not reconstruct an ancient court’s observation.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/Hebrew.so` and `/System/Resources/Manuals/Calendars/Hebrew.pdf`. The package identifier remains `calendar-hebrew`.
