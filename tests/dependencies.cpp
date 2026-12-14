#include <Eigen/Core>
#include <gtest/gtest.h>

TEST(Dependencies, EigenVectorSum) {
    const Eigen::Vector2i values{1, 2};
    EXPECT_EQ(values.sum(), 3);
}
