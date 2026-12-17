<p align="center">
  <a href="https://ko-fi.com/moalawi">
    <img src="https://img.shields.io/badge/Support%20me%20on%20Ko--fi-f57873?style=for-the-badge&logo=ko-fi&logoColor=white" alt="Support me on Ko-fi">
  </a>
</p>

# BattleTanx decompilation

A matching decompilation of *BattleTanx* for the Nintendo 64.

> **This repository contains no game content.** You must supply a legally acquired cartridge dump.

## Progress

<!-- progress -->
<pre><code>all  [███░░░░░░░░░░░░░░░░░]  19.33%  166,268 of 860,224 bytes exact</code><br><code>us   [███░░░░░░░░░░░░░░░░░]  19.33%  166,268 of 860,224 bytes exact</code></pre>

<img src="docs/overview-us.svg" width="720" alt="byte map of us">

us (NUS-NBXE-0, North America). NTSC release. SHA1 `535860d941738ac1210c20a9b80114fea0e0ff17`
<pre><code>exact      [██████████░░░░░░░░░░]  53.17%  923 of 1,736 functions</code><br><code>fuzzy      [█████░░░░░░░░░░░░░░░]  27.88%  484 of 1,736 functions</code><br><code>unmatched  [███░░░░░░░░░░░░░░░░░]  18.95%  329 of 1,736 functions</code><br><code>code       [████░░░░░░░░░░░░░░░░]  23.15%  166,268 of 718,160 bytes exact</code><br><code>data       [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 142,064 bytes exact</code></pre>
<!-- /progress -->

## Development & Contributions

Contributions and corrections are welcome. Run `make check` before opening a pull request.

For detailed instructions please see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [CakeUnbakeFramework](https://github.com/MoAttic/CakeUnbakeFramework) with its Nintendo 64 plugin, for every phase from the dig to the guardrails
- [GCC 2.7.2](https://github.com/decompals/mips-gcc-2.7.2)
- [abumas](https://github.com/MoAttic/AbuMasN64)
<!-- /dependencies -->
