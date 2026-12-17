#pragma once
#include "core/types.hpp"
#include "systems/types.hpp"

namespace systems
{

template <typename T>
class StateSpace
{
private:
    void discretize();

public:
    core::Matrix<T> A;
    core::Matrix<T> B;
    core::Matrix<T> C;
    core::Matrix<T> D;

    core::Matrix<T> Ad;
    core::Matrix<T> Bd;
    core::Matrix<T> Cd;
    core::Matrix<T> Dd;

    Response<T> step(const State<T>& x, const Input<T>& u);
};

} // namespace systems

#include "systems/linear/ss/ss.tpp"
