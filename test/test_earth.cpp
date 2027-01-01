#include "../include/earth.hpp"
#include "minitest.hpp"

using namespace common;
using namespace minitest;

namespace
{
    CMN::matrix vector3(double first, double second, double third)
    {
        CMN::matrix value{};
        value.rows = 3;
        value.cols = 1;
        value.m[0][0] = first;
        value.m[1][0] = second;
        value.m[2][0] = third;
        return value;
    }
}

int main()
{
    Earth earth;
    CMN cmn;

    assert_near(earth.primeVerticalRadiusOfCurvature(0.0), Earth::WGS84_r_ft,
                1e-9, "prime vertical radius at equator");
    assert_near(earth.primeVerticalRadiusOfCurvature(90.0),
                Earth::WGS84_r_ft / cmn.sqrt(1.0 - Earth::WGS84_e2),
                1e-7, "prime vertical radius at pole");
    assert_near(earth.meridionalRadiusOfCurvature(0.0),
                Earth::WGS84_r_ft * (1.0 - Earth::WGS84_e2), 1e-9,
                "meridional radius at equator");
    assert_near(earth.meridionalRadiusOfCurvature(90.0),
                Earth::WGS84_r_ft / cmn.sqrt(1.0 - Earth::WGS84_e2),
                1e-7, "meridional radius at pole");

    const CMN::matrix equator = earth.lla2ecef(vector3(0.0, 0.0, 0.0));
    assert_near(equator.m[0][0], Earth::WGS84_r_ft, 1e-9,
                "equator ECEF x");
    assert_near(equator.m[1][0], 0.0, 1e-9, "equator ECEF y");
    assert_near(equator.m[2][0], 0.0, 1e-9, "equator ECEF z");

    const CMN::matrix eastEquator = earth.lla2ecef(vector3(0.0, 90.0, 0.0));
    assert_near(eastEquator.m[0][0], 0.0, 1e-8, "90-degree longitude ECEF x");
    assert_near(eastEquator.m[1][0], Earth::WGS84_r_ft, 1e-8,
                "90-degree longitude ECEF y");

    const CMN::matrix northPole = earth.lla2ecef(vector3(90.0, 0.0, 0.0));
    assert_near(northPole.m[0][0], 0.0, 1e-8, "north pole ECEF x");
    assert_near(northPole.m[1][0], 0.0, 1e-8, "north pole ECEF y");
    assert_near(northPole.m[2][0],
                Earth::WGS84_r_ft * cmn.sqrt(1.0 - Earth::WGS84_e2), 1e-8,
                "north pole ECEF z");

    const CMN::matrix gravityAtEquator =
        earth.accelerationDueToGravity(vector3(Earth::WGS84_r_ft, 0.0, 0.0));
    assert_near(gravityAtEquator.m[0][0], -32.15, 0.1,
                "gravity points toward Earth center at equator");
    assert_near(gravityAtEquator.m[1][0], 0.0, 1e-12,
                "equatorial gravity y component");
    assert_near(gravityAtEquator.m[2][0], 0.0, 1e-12,
                "equatorial gravity z component");

    const CMN::matrix gravityAtEast =
        earth.accelerationDueToGravity(vector3(0.0, Earth::WGS84_r_ft, 0.0));
    assert_near(gravityAtEast.m[0][0], 0.0, 1e-12,
                "eastward gravity x component");
    assert_near(gravityAtEast.m[1][0], gravityAtEquator.m[0][0], 1e-10,
                "eastward gravity points toward Earth center");
    assert_near(gravityAtEast.m[2][0], 0.0, 1e-12,
                "eastward gravity z component");

    const CMN::matrix gravityAtDoubleRadius =
        earth.accelerationDueToGravity(
            vector3(2.0 * Earth::WGS84_r_ft, 0.0, 0.0));
    assert_near(gravityAtDoubleRadius.m[0][0],
                gravityAtEquator.m[0][0] / 4.0, 1e-10,
                "gravity follows inverse-square distance");

    const CMN::matrix gravityAtOrigin =
        earth.accelerationDueToGravity(vector3(0.0, 0.0, 0.0));
    assert_near(gravityAtOrigin.m[0][0], 0.0, 1e-12,
                "gravity at ECEF origin is zero");

    const CMN::matrix original = vector3(47.6205, -122.3493, 350.0);
    const CMN::matrix roundTrip = earth.ecef2lla(earth.lla2ecef(original));
    assert_near(roundTrip.m[0][0], original.m[0][0], 1e-10,
                "round-trip latitude");
    assert_near(roundTrip.m[1][0], original.m[1][0], 1e-10,
                "round-trip longitude");
    assert_near(roundTrip.m[2][0], original.m[2][0], 1e-6,
                "round-trip altitude");

    summary();
    return tests_failed;
}
