# BattleTanx decompilation

A matching decompilation of *BattleTanx* for the Nintendo 64.

> **This repository contains no game content.** You must supply a legally acquired cartridge dump. Builds are verified against its SHA-1.

## Progress

<!-- progress -->
<pre><code>all  [███░░░░░░░░░░░░░░░░░]  18.92%  162,784 of 860,224 bytes exact</code><br><code>us   [███░░░░░░░░░░░░░░░░░]  18.92%  162,784 of 860,224 bytes exact</code></pre>

us (Nintendo 64) rebuilds to SHA-1 `535860d941738ac1210c20a9b80114fea0e0ff17`
<pre><code>exact      [██████████░░░░░░░░░░]  51.73%  898 of 1,736 functions</code><br><code>fuzzy      [██░░░░░░░░░░░░░░░░░░]  12.56%  218 of 1,736 functions</code><br><code>unmatched  [███████░░░░░░░░░░░░░]  35.71%  620 of 1,736 functions</code><br><code>code       [████░░░░░░░░░░░░░░░░]  22.67%  162,784 of 718,160 bytes exact</code><br><code>data       [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 142,064 bytes exact</code></pre>

<img src="docs/overview-us.svg" width="720" alt="byte map of us">
<!-- /progress -->

## Development & Contributions

Contributions and corrections are welcome. Run `make check` before opening a pull request.

For detailed instructions please see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [GCC 2.7.2](https://github.com/decompals/mips-gcc-2.7.2)
- [abumas](https://github.com/MoAttic/AbuMasN64)
<!-- /dependencies -->
