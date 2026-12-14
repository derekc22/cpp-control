#include <Eigen/Core>
#include <cppad/cppad.hpp>
#include <gtest/gtest.h>
#include <vector>

TEST(Dependencies, EigenVectorSum)
{
    const Eigen::Vector2i values{1, 2};
    EXPECT_EQ(values.sum(), 3);
}

TEST(Dependencies, CppADSquareDerivative)
{
    using AD = CppAD::AD<double>;
    std::vector<AD> x{1.0};
    CppAD::Independent(x);
    const std::vector<AD> y{x[0] * x[0]};
    CppAD::ADFun<double> square(x, y);

    const auto derivative = square.Jacobian(std::vector<double>{3.0});
    EXPECT_DOUBLE_EQ(derivative[0], 6.0);
}
