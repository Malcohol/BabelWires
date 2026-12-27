#include <BaseLib/Hash/hash.hpp>

#include <Tests/TestUtils/testStrings.hpp>

#include <gtest/gtest.h>

TEST(Hash, mixInto) {
    // In theory, a tests might fail due to a hash collisions, but it's very unlikely.

    std::string_view foo = "Foo";
    std::string_view bar = "Bar";
    std::string_view foobar = "FooBar";

    std::size_t h0 = 0xABCD;
    babelwires::hash::mixInto(h0, foo);
    EXPECT_NE(h0, 0xABCD);
    babelwires::hash::mixInto(h0, bar);
    babelwires::hash::mixInto(h0, 18);

    std::size_t h1 = 0xABCD;
    babelwires::hash::mixInto(h1, foo, bar, 18);
    EXPECT_EQ(h0, h1);
}

TEST(Hash, mixtureOf) {
    // In theory, a tests might fail due to a hash collisions, but it's very unlikely.

    std::string_view foo = "Foo";
    std::string_view bar = "Bar";
    std::string_view foobar = "FooBar";

    EXPECT_NE(babelwires::hash::mixtureOf(foo, bar), babelwires::hash::mixtureOf(foobar));
    EXPECT_NE(babelwires::hash::mixtureOf(foo, bar), babelwires::hash::mixtureOf(bar, foo));

    EXPECT_NE(babelwires::hash::mixtureOf(0, 0), babelwires::hash::mixtureOf(0));
    EXPECT_NE(babelwires::hash::mixtureOf(0, 0, 0), babelwires::hash::mixtureOf(0, 0));
    EXPECT_NE(babelwires::hash::mixtureOf(0, 0, 0, 0), babelwires::hash::mixtureOf(0, 0, 0));

    EXPECT_NE(babelwires::hash::mixtureOf(foo, bar), babelwires::hash::mixtureOf(bar, foo));
    EXPECT_NE(babelwires::hash::mixtureOf(foo, 0), babelwires::hash::mixtureOf(0, foo));
}

TEST(Hash, stableStringHash) {
    constexpr std::string_view fixedText = testUtils::c_testString;
    constexpr std::uint64_t expectedHash = 0xD94D32CC2E5C3409ull;

    static_assert(babelwires::hash::stableStringHash(fixedText) == expectedHash,
                  "stableStringHash must remain stable for fixed inputs");

    const std::string_view dynamicText = testUtils::getTestStringOutOfLine();
    EXPECT_EQ(babelwires::hash::stableStringHash(fixedText), expectedHash);
    EXPECT_EQ(babelwires::hash::stableStringHash(dynamicText), expectedHash);
}

TEST(Hash, hashOfOptional) {
    std::optional<int> empty;
    std::optional<int> zero = 0;
    std::optional<int> one = 1;

    EXPECT_NE(babelwires::hash::hashOf(empty), babelwires::hash::hashOf(zero));
    EXPECT_NE(babelwires::hash::hashOf(empty), babelwires::hash::hashOf(one));
    EXPECT_NE(babelwires::hash::hashOf(zero), babelwires::hash::hashOf(one));
}