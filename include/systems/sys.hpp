#pragma once
#include "systems/linear/ss/ss.hpp"
#include "systems/linear/tf.hpp"
#include "systems/linear/zpk.hpp"
#include "systems/nonlinear/nlsys.hpp"
#include "systems/types.hpp"

namespace systems
{

template <typename T>
class System
{
public:
    StateSpace<T> ss;
    State<T> xt_bar; // nominal state
    Input<T> ut_bar; // nominal input
    int n;
    int k;
    int m;
};

} // namespace systems
