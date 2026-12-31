load(":sources.bzl", "TEST_FILES")

def register_tests():
    for name in TEST_FILES:
        native.cxx_test(
            name = name,
            srcs = ["//:source[{}]".format(name)],
            headers = {"config.h": "config.h"},
            header_namespace = "",
            preprocessor_flags = ['-DCROARING_ROOT="$(location //:source)"'] + (
                ["-DCROARING_ATOMIC_IMPL=CROARING_ATOMIC_IMPL_NONE"] if name == "refcount_unit" else []
            ),
            linker_flags = ["-lcmocka", "-lm", "-pthread"],
            resources = ["//:source"],
            deps = ["//:roaring"],
        )
