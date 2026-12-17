#pragma once
#include "core/types.hpp"
#include "estimation/types.hpp"
#include "systems/sys.hpp"
#include "systems/types.hpp"

namespace estimation
{

class KalmanFilter
{
public:
    struct Parameters
    {
        Estimate<core::Scalar> init;  // initial state estimate and covariance
        core::Matrix<core::Scalar> Q; // discrete process noise covariance
        core::Matrix<core::Scalar> R; // measurement noise covariance
    };

    KalmanFilter(const systems::System<core::Scalar>& sys, const Parameters& params);

    /**
     * @brief Advances the filter by one sample using absolute measurements and inputs.
     *
     * @param[in] zt Measurement at sample t.
     * @param[in] ut_1 Input at sample t-1 used to predict the state at t.
     * @param[in] ut Input at sample t used for direct feedthrough in the measurement.
     * @return Corrected state estimate at sample t with the nominal state restored.
     */
    systems::State<core::Scalar> step(const systems::Observation<core::Scalar>& zt,
                                      const systems::Input<core::Scalar>& ut_1, const systems::Input<core::Scalar>& ut);

private:
    Estimate<core::Scalar> prev;

    systems::System<core::Scalar> sys;

    /**
     * @brief Propagates the previous estimate through the discrete state equation.
     *
     * @param[in] ut_1 Previous input deviation from the nominal input.
     * @return Predicted state deviation and error covariance.
     */
    Estimate<core::Scalar> predict(const systems::Input<core::Scalar>& ut_1);

    /**
     * @brief Updates the prediction using the measurement residual.
     *
     * @param[in] zt Measurement deviation from the nominal output.
     * @param[in] pred Predicted state deviation and error covariance.
     * @param[in] ut Current input deviation from the nominal input.
     * @return Corrected state deviation and error covariance.
     */
    Estimate<core::Scalar> correct(const systems::Observation<core::Scalar>& zt, const Estimate<core::Scalar>& pred,
                                   const systems::Input<core::Scalar>& ut);
    Parameters params;
};

} // namespace estimation
