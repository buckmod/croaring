load("//tests:sources.bzl", "TEST_FILES")

http_archive(
    name = "source",
    urls = ["https://codeload.github.com/RoaringBitmap/CRoaring/tar.gz/refs/tags/v5.8.3"],
    sha256 = "5b1b18f7612cd7ee51b4c0e61f834b2135020fb5b23e8854e4a983411166554b",
    strip_prefix = "CRoaring-5.8.3",
    type = "tar.gz",
    sub_targets = {
        "include": ["include"],
        "cpp": ["cpp"],
        "private": ["src"],
        "library": [
            "src/isadetection.c",
            "src/array_util.c",
            "src/bitset_util.c",
            "src/art/art.c",
            "src/bitset.c",
            "src/containers/array.c",
            "src/containers/bitset.c",
            "src/containers/containers.c",
            "src/containers/convert.c",
            "src/containers/mixed_intersection.c",
            "src/containers/mixed_union.c",
            "src/containers/mixed_equal.c",
            "src/containers/mixed_subset.c",
            "src/containers/mixed_negation.c",
            "src/containers/mixed_xor.c",
            "src/containers/mixed_andnot.c",
            "src/containers/run.c",
            "src/memory.c",
            "src/roaring.c",
            "src/roaring64.c",
            "src/roaring_priority_queue.c",
            "src/roaring_array.c",
        ],
    } | TEST_FILES,
    visibility = ["//tests:"],
)

prebuilt_cxx_library(
    name = "headers",
    header_only = True,
    header_dirs = [":source[include]", ":source[cpp]"],
)

prebuilt_cxx_library(
    name = "internal_headers",
    header_only = True,
    header_dirs = [":source[private]"],
)

cxx_library(
    name = "roaring",
    srcs = [":source[library]"],
    deps = [":internal_headers"],
    exported_deps = [":headers"],
    linker_flags = ["-Wl,--as-needed"],
    soname = "libroaring.so.34",
    visibility = ["PUBLIC"],
)
