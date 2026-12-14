# EDG 3.0 (2002 tag) — the C++ front end for BSD45

This directory holds the Edison Design Group C/C++ front end, tag `3.0`
(2002-05-09, commit `cafd8bd`), staged so the **guest** can compile it with the
guest's own gcc 2.3.3. Nothing here is built on the host.

## Why this tag and not the 2026 open-source release

Same company, same product line, 24 years apart, and the dialect flipped:

| | tag `3.0` (2002) | 2026 release |
|---|---|---|
| `src/*.c` | 59 files, 277,587 lines | 75 files, 81.7 MB |
| `namespace` in code | 0 | 75 / 75 files |
| `class` / `template<` | 0 / 0 | 0 / 40 |
| `try` / `catch` / `throw` | 0 | present |
| `typeid` / `dynamic_cast` / `static_cast` family | 0 | present |
| `bool` / `inline` / `new` / `::` | 0 | present |
| needs | any C89 compiler | g++ >= 5.2.0 (C++14) |

The counts are after stripping comments and strings (`util/`-side analysis
script kept out of the repo). Raw text has 219 `delete` hits; every one of them
is inside a comment ("deletes the temporary file"). `//` shows up in 26 files
and in code it is 0 — also comments and string literals.

So tag `3.0` is C, and a 1993 C compiler can build it. That is the whole reason
the port's C++ stage exists at all.

## Proof it is C89-clean

Host gcc 16.2.0 used purely as a stand-in checker, `-std=c89 -pedantic-errors`
judges every C99 feature an error, one `-fsyntax-only` run per file:

```
59 files, 0 errors
gcc -std=c89 -pedantic-errors -DEDG_WIN32=0 -fsyntax-only -I. <file>.c
```

`-DEDG_WIN32=0` is only needed because the host is MinGW: `basics.h` derives
`EDG_WIN32` from `_WIN32`, and with `__GNUC__` also set the front end trips its
"MSVC and GCC cannot both be the generated-code target" guard. On BSD45
`EDG_WIN32` is 0 by itself, so the guest never sees that `#error`.

## What was changed for BSD45

`src/defines.h` is the shipped `defines_linux.h` preset with four edits, all
because 4.4BSD/i386 + gcc 2.3.3 cannot honour the Linux assumptions:

| Change | Reason |
|---|---|
| `TYPE_FOR_AN_INTEGER_VALUE` `unsigned long long` -> `unsigned long` (and the signed one, plus `MAX_/MIN_` and the `%lld` formats -> `%ld`) | C89 and gcc 2.3.3 have no `long long`; the target has no 64-bit integer type at all |
| `LONG_LONG_ALLOWED` 1 -> 0 | the C the back end emits goes straight to gcc 2.3.3 |
| `TARG_JMP_BUF_NUM_ELEMENTS` 39 -> 10 | `_JBLEN` for i386 in `libc/include/setjmp.h` |
| dropped `IGNORE_CARRIAGE_RETURN_IN_SOURCE` | `host_envir.h` already defines it; the duplicate is a hard error under `-Werror` |

Untouched on purpose: the gcc bit-field allocation model
(`TARG_BIT_FIELD_CONTAINER_SIZE -1`), `C_GEN_BE_GENERATES_ANSI_C 1`,
`TARG_ALIGNOF_DOUBLE 4`, `TARG_SIZEOF_LONG_DOUBLE 12` — those are what make the
generated C agree with the guest's gcc layout.

The original internal `defines.h` is kept as `src/defines_internal.h.orig`, and
the other presets (`defines_linux.h`, `defines_solaris.h`, `defines_win32.h`)
are untouched.

## Building it in the guest

```
# on the host, once:
& .\tools\mk_sscli_jlfs.ps1 -Out build\sscli.jlfs `
    -ExtraTree @("/sscli/pal-c89=$PWD\build\pal-c89",
                 "/sscli/hdr=$PWD\libc\include",
                 "/edg30=$PWD\rootfs_overlay\usr\edg30")

# in the guest:
cd /mnt/edg30
/bin/sh build_edg.sh
```

`build_edg.sh` spells out all 59 file names on one `gcc -c` line. That is
deliberate: the 4.4BSD shell in this root is minimal and our own make is
serial, so a single explicit invocation is the least surprising thing that can
work. It then links `../cfe`.

## Still unverified (do not assume)

* whether `lib_src` (the front end's own C++ runtime bits) and `util`
  (prelinker, `eccp.sh` driver, `edg_decode`) are needed on 4.4BSD, and whether
  they compile there;
* whether the C the back end emits is ANSI C or K&R in practice — the switch
  exists (`C_GEN_BE_GENERATES_ANSI_C`), the output has not been eyeballed yet;
* what the link line needs beyond the 59 objects (`cfe.c` does define
  `EDG_MAIN`, defaulting to `main`, so a standalone binary is expected);
* `BUILTIN_VA_LIST_OVERRIDE_TYPE "__gnuc_va_list"` — gcc 2.3.3's `stdarg.h` may
  not use that name.

## Licence

EDG front end, proprietary Edison Design Group source. Kept in this repository
only as the porting target for BSD45; it is not covered by the repository's own
licence and must not be redistributed as part of a BSD45 release image.