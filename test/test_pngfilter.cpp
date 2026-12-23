#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "PngFilter.hpp"

TEST(PngFilterTest, AppliesSubFilter) {
    std::vector<uint8_t> data = {1, 10, 20};

    PngFilter::unfilter(data, 1, 2, 1);

    EXPECT_EQ(data, (std::vector<uint8_t>{1, 10, 30}));
}

TEST(PngFilterTest, AppliesUpFilter) {
    std::vector<uint8_t> data = {
        0, 10, 20,
        2, 5, 5
    };

    PngFilter::unfilter(data, 2, 2, 1);

    EXPECT_EQ(data, (std::vector<uint8_t>{
        0, 10, 20,
        2, 15, 25
    }));
}

TEST(PngFilterTest, AppliesAverageFilterOnSecondRow) {
    std::vector<uint8_t> data = {
        0, 10, 20,
        3, 5, 10
    };

    PngFilter::unfilter(data, 2, 2, 1);

    EXPECT_EQ(data, (std::vector<uint8_t>{
        0, 10, 20,
        3, 10, 25
    }));
}

TEST(PngFilterTest, AppliesPaethFilterOnSecondRow) {
    std::vector<uint8_t> data = {
        0, 10, 20,
        4, 5, 5
    };

    PngFilter::unfilter(data, 2, 2, 1);

    EXPECT_EQ(data, (std::vector<uint8_t>{
        0, 10, 20,
        4, 15, 25
    }));
}

TEST(PngFilterTest, RejectsUnknownFilter) {
    std::vector<uint8_t> data = {5, 10, 20};

    EXPECT_THROW(PngFilter::unfilter(data, 1, 2, 1), std::runtime_error);
}

TEST(PngFilterTest, RejectsDataWithMissingScanline) {
    std::vector<uint8_t> data = {0, 10};

    EXPECT_THROW(PngFilter::unfilter(data, 1, 2, 1), std::out_of_range);
}
