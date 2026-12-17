#include "estimation/linear/kf.hpp"
#include "core/types.hpp"
#include "systems/types.hpp"
#include <utility>

namespace estimation
{

Estimate<core::Scalar> KalmanFilter::predict(const systems::Input<core::Scalar>& ut_1)
{
    const core::Matrix<core::Scalar>& A = sys.ss.Ad;
    const core::Matrix<core::Scalar>& B = sys.ss.Bd;

    const auto& [xt_1_hat, Pt_1] = prev;

    // δx̃t = A @ δx̂t_1 + B @ δut_1
    const systems::State<core::Scalar> xt_pred = A * xt_1_hat + B * ut_1;

    // P̃t = A @ Pt_1 @ A.T + Q
    const core::Matrix<core::Scalar> Pt_pred = A * Pt_1 * A.transpose() + params.Q;

    return {xt_pred, Pt_pred};
}

Estimate<core::Scalar> KalmanFilter::correct(const systems::Observation<core::Scalar>& zt,
                                             const Estimate<core::Scalar>& pred, const systems::Input<core::Scalar>& ut)
{
    const core::Matrix<core::Scalar>& C = sys.ss.Cd;
    const core::Matrix<core::Scalar>& D = sys.ss.Dd;

    const auto& [xt_pred, Pt_pred] = pred;

    // Kt = P̃t @ C.T @ (C @ P̃t @ C.T + R)⁻¹
    const core::Matrix<core::Scalar> Kt = Pt_pred * C.transpose() * (C * Pt_pred * C.transpose() + params.R).inverse();

    // Lt = δzt - (C @ δx̃t + D @ δut)
    const core::Vector<core::Scalar> Lt = zt - (C * xt_pred + D * ut);

    // δx̂t = δx̃t + Kt @ Lt
    const systems::State<core::Scalar> xt_hat = xt_pred + Kt * Lt;

    // Pt = (I - Kt @ C) * P̃t
    const core::Matrix<core::Scalar> Pt = (core::Matrix<core::Scalar>::Identity(sys.n, sys.n) - Kt * C) * Pt_pred;

    return {xt_hat, Pt};
}

KalmanFilter::KalmanFilter(const systems::System<core::Scalar>& sys, const Parameters& params)
    : sys(sys), params(params)
{
    prev = Estimate<core::Scalar>{params.init.x - sys.xt_bar, params.init.P};
};

systems::State<core::Scalar> KalmanFilter::step(const systems::Observation<core::Scalar>& zt,
                                                const systems::Input<core::Scalar>& ut_1,
                                                const systems::Input<core::Scalar>& ut)
{
    const core::Matrix<core::Scalar>& C = sys.ss.Cd;
    const core::Matrix<core::Scalar>& D = sys.ss.Dd;

    // δzt = zt - C @ x̄t - D @ ūt
    const systems::Observation<core::Scalar> zt_dev = zt - (C * sys.xt_bar + D * sys.ut_bar);

    // δut_1 = ut_1 - ūt
    const systems::Input<core::Scalar> ut_1_dev = ut_1 - sys.ut_bar;

    // δut = ut - ūt
    const systems::Input<core::Scalar> ut_dev = ut - sys.ut_bar;

    const Estimate<core::Scalar> pred = predict(ut_1_dev);
    Estimate<core::Scalar> corr = correct(zt_dev, pred, ut_dev);

    // x̂t = δx̂t + x̄t
    const systems::State<core::Scalar> xt_hat = corr.x + sys.xt_bar;

    prev = std::move(corr);

    return xt_hat;
}

} // namespace estimation
