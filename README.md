# CRoaring for Buckmod

Use [CRoaring v5.8.3](https://github.com/RoaringBitmap/CRoaring/tree/v5.8.3) in a Linux Buck2
project. Buck2 verifies the upstream source archive by SHA-256 and builds
the target with the consuming project's toolchain.

## Use the library

From a [Buck2 C++ Starter](https://github.com/buckmod/buck2-cpp-starter)
workspace with this checkout in `vendor/croaring`, run

```sh
./buckmod add buckmod/croaring --path vendor/croaring --yes
./buck2 mod check
./buck2 mod inspect croaring --targets
```

The Registry package ID for this revision is `buckmod/croaring@5.8.3.1`.
Include `<roaring/roaring.h>` and add the dependency in your BUCK file.

```python
cxx_binary(
    name = "example",
    srcs = ["main.cc"],
    deps = ["croaring//:roaring"],
)
```

The same target exposes the C API and the C++ wrappers
`<roaring/roaring.hh>`, `<roaring/roaring64.hh>` and
`<roaring/roaring64map.hh>`. Use portable serialization for on-disk data
and pass a length to the checked deserializer. The library retains the
upstream runtime SIMD dispatch.

## Verify the port

Run from this repository with DotSlash, Python 3, binutils and the
selected compiler installed. Clang uses libc++ and GCC uses libstdc++.

```sh
./buck2 mod check
for compiler in clang gcc; do
    ./buck2 test //tests: -c cxx.compiler="$compiler" -j 6
    tests/consumer.sh "$compiler"
done
```

Install cmocka 2.x development files (`libcmocka-devel` on Fedora) for
the upstream C and C++ tests. The corpus comes from the pinned source
archive. The downstream test checks intersection, serialization and 64-bit
keys. Applications do not link cmocka.

[The consumer test](tests/consumer.cc) runs in a separate workspace that
imports this package via a local dependency. It tests static and shared linkage and
checks the dynamic loader's library paths.
