#pragma once
#include "core/types.hpp"
#include "systems/types.hpp"

namespace estimation
{

template <typename T>
struct Estimate
{
    systems::State<T> x; // state estimate
    core::Matrix<T> P;   // estimation error covariance
};

} // namespace estimation
