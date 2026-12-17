#pragma once
#include "core/types.hpp"

namespace systems
{

template <typename T>
using State = core::Vector<T>; // x

template <typename T>
using Input = core::Vector<T>; // u

template <typename T>
using Output = core::Vector<T>; // y

template <typename T>
using Observation = core::Vector<T>; // z

template <typename T>
struct Response
{
    State<T> x;
    Output<T> y;
};

} // namespace systems
