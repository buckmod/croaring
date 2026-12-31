#include <roaring/roaring.hh>
#include <roaring/roaring64map.hh>
#include <vector>

int main() {
    roaring::Roaring a{1, 3, 8, 65536};
    roaring::Roaring b{3, 7, 65536};
    const auto common = a & b;
    if (common.cardinality() != 2 || !common.contains(65536))
        return 1;
    std::vector<char> bytes(common.getSizeInBytes());
    common.write(bytes.data());
    if (roaring::Roaring::readSafe(bytes.data(), bytes.size()) != common)
        return 2;
    roaring::Roaring64Map large;
    large.add(uint64_t{1} << 40);
    return !large.contains(uint64_t{1} << 40);
}
