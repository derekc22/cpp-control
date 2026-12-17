#pragma once
#include <Eigen/Dense>
#include <cppad/cppad.hpp>

namespace core
{

using Scalar = double;

using ADScalar = CppAD::AD<Scalar>;

template <typename T>
using Vector = Eigen::VectorX<T>;

template <typename T>
using Matrix = Eigen::MatrixX<T>;

} // namespace core
