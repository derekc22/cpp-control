#include "estimation/linear/kf.hpp"
#include "core/types.hpp"
#include <gtest/gtest.h>

namespace
{
class KalmanFilterTest : public ::testing::Test
{
protected:
    systems::System<core::Scalar> sys{};
    estimation::KalmanFilter::Parameters params;

    void SetUp() override
    {
        sys.n = sys.k = sys.m = 1;
        sys.ss.Ad = core::Matrix<core::Scalar>::Identity(1, 1);
        sys.ss.Bd = core::Matrix<core::Scalar>::Zero(1, 1);
        sys.ss.Cd = core::Matrix<core::Scalar>::Identity(1, 1);
        sys.ss.Dd = core::Matrix<core::Scalar>::Zero(1, 1);
        sys.xt_bar = core::Vector<core::Scalar>::Zero(1);
        sys.ut_bar = core::Vector<core::Scalar>::Zero(1);
        params.init.x = core::Vector<core::Scalar>::Zero(1);
        params.init.P = core::Matrix<core::Scalar>::Constant(1, 1, 2);
        params.Q = core::Matrix<core::Scalar>::Identity(1, 1);
        params.R = core::Matrix<core::Scalar>::Constant(1, 1, 3);
    }
};

TEST_F(KalmanFilterTest, CarriesCorrectedStateAndCovarianceAcrossSamples)
{
    estimation::KalmanFilter filter(sys, params);
    const core::Vector<core::Scalar> u = core::Vector<core::Scalar>::Zero(1);

    // The first gain is 3/6. The corrected variance is 1.5, so the next gain is 2.5/5.5.
    const core::Vector<core::Scalar> first = filter.step(core::Vector<core::Scalar>::Constant(1, 6), u, u);
    const core::Vector<core::Scalar> second = filter.step(core::Vector<core::Scalar>::Constant(1, 14), u, u);

    EXPECT_NEAR(first(0), 3, 1e-12);
    EXPECT_NEAR(second(0), 8, 1e-12);
}

TEST_F(KalmanFilterTest, UsesPreviousInputForPredictionAndCurrentInputForFeedthrough)
{
    sys.ss.Ad(0, 0) = 0.5;
    sys.ss.Bd(0, 0) = 1;
    sys.ss.Cd(0, 0) = 2;
    sys.ss.Dd(0, 0) = 3;
    sys.xt_bar(0) = 4;
    sys.ut_bar(0) = 2;
    params.init.x(0) = 6;
    params.init.P(0, 0) = 4;
    params.R(0, 0) = 4;
    estimation::KalmanFilter filter(sys, params);

    // The absolute prediction is 6. The expected measurement is 2*6 + 3*5 = 27.
    const core::Vector<core::Scalar> x =
        filter.step(core::Vector<core::Scalar>::Constant(1, 30), core::Vector<core::Scalar>::Constant(1, 3),
                    core::Vector<core::Scalar>::Constant(1, 5));

    EXPECT_NEAR(x(0), 7, 1e-12);
}

TEST_F(KalmanFilterTest, UpdatesUnmeasuredVelocityFromPositionResidual)
{
    sys.n = 2;
    sys.ss.Ad = core::Matrix<core::Scalar>::Identity(2, 2);
    sys.ss.Bd = core::Matrix<core::Scalar>::Zero(2, 1);
    sys.ss.Cd = core::Matrix<core::Scalar>::Identity(1, 2);
    sys.xt_bar = core::Vector<core::Scalar>::Zero(2);
    params.init.x = core::Vector<core::Scalar>::Zero(2);
    params.init.P.resize(2, 2);
    params.init.P << 2, 1, 1, 1;
    params.Q = core::Matrix<core::Scalar>::Zero(2, 2);
    params.R(0, 0) = 1;
    estimation::KalmanFilter filter(sys, params);

    // The gain is [2/3, 1/3] despite measuring only position.
    const core::Vector<core::Scalar> u = core::Vector<core::Scalar>::Zero(1);
    const core::Vector<core::Scalar> x = filter.step(core::Vector<core::Scalar>::Constant(1, 3), u, u);

    ASSERT_EQ(x.size(), 2);
    EXPECT_NEAR(x(0), 2, 1e-12);
    EXPECT_NEAR(x(1), 1, 1e-12);
}
} // namespace
