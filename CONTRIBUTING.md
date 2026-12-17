# Contributing to BattleTanx

## Build

You need GNU Make, curl, tar, sha256sum, Python 3.12 or later, cpp, the MIPS binutils (`mips-linux-gnu-as`, `-ld`, `-objcopy`)
and splat:

```sh
python3 -m pip install -r requirements.txt
```

Put your own big-endian cartridge dumps at these paths:

- `roms/baserom.us.z64`

```sh
make
```

`make` (the same as `make check`) splits each dump into `asm/<version>/` with splat the first time (`make extract`
does it again), then builds every version and verifies each ROM's SHA-1. The compilers and n64link are downloaded
into `tools/` and checked against their pinned SHA-256 hashes. Tool commands default to conventional names; put
other paths in `local.mk`.

## CakeUnbake

The matching Makefile uses the helpers from CakeUnbake64 at
`ecdaff1f2d67ae081b6ca980b9b18c5bff3ecb55`. Set these variables in
the ignored `local.mk` with the path to that checkout. Install the pinned
Python requirements in the active environment.

```make
MKTOOLS := /path/to/CakeUnbake64/src/unbake/resources/make
CCPY := python3 -I $(MKTOOLS)/../cc_cache.py
PPUNIT := $(CCPY) --unit ''
```

The [build notes](docs/phase0-dig.md#reproduction) explain the AbuMasN64
archive mismatch. To use the source build from tag v0.5.0, run Make in
that checkout and add the two lines below to `local.mk`.

```make
ABUMAS := /path/to/AbuMasN64/build/abumas
STAMPS := $(ABUMAS) $(filter-out tools/abumas/.stamp,$(STAMPS))
```

Run the adapter from the repository root.

```sh
python3 -IB -m unittest discover -s ci
python3 -I ci/cake.py
```

The adapter runs the mixed compiler link and calls `cakeunbake verify`
and `cakeunbake dig`. It compiles the guarded objects, checks the ledger
against linked addresses and writes the US maps. It runs `cakeunbake recipe
status`, `cakeunbake report`, `cakeunbake phase` and `cakeunbake lint`.
The final exit status preserves lint failures. See the
[baseline and counting rules](docs/phase1-wave1.md).

## Pull requests

Run `make` before opening a pull request; every version must still match.
