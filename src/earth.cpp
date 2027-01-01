#include "../include/earth.hpp"
#include "../include/conversions.hpp"

namespace common
{
    namespace
    {
        constexpr double pi = 3.14159265358979323846;
        constexpr double degToRad = pi / 180.0;
        constexpr double radToDeg = 180.0 / pi;

    }

    CMN::matrix Earth::accelerationDueToGravity(CMN::matrix ecef)
    {
        CMN::matrix g_E_fps2{};
        g_E_fps2.rows = 3;
        g_E_fps2.cols = 1;

        const double distance_ft =
            cmn.norm(ecef.m[0][0], ecef.m[1][0], ecef.m[2][0]);
        if (distance_ft == 0.0)
        {
            return g_E_fps2;
        }

        const double distance_m = Conversions::ft2m(distance_ft);
        const double gravity_mps2 =
            GRAVITATIONAL_CONSTANT_M3_PER_KG_S2 * EARTH_MASS_KG /
            (distance_m * distance_m);
        const double gravity_fps2 = Conversions::mps2fps(gravity_mps2);

        for (int axis = 0; axis < 3; ++axis)
        {
            g_E_fps2.m[axis][0] =
                -gravity_fps2 * ecef.m[axis][0] / distance_ft;
        }
        return g_E_fps2;
    }

    double Earth::primeVerticalRadiusOfCurvature(double latG_d)
    {
        const double sinLat = cmn.sin(degToRad * latG_d);
        return WGS84_r_ft / cmn.sqrt(1.0 - WGS84_e2 * sinLat * sinLat);
    }

    double Earth::meridionalRadiusOfCurvature(double latG_d)
    {
        const double sinLat = cmn.sin(degToRad * latG_d);
        const double denominator = 1.0 - WGS84_e2 * sinLat * sinLat;
        return WGS84_r_ft * (1.0 - WGS84_e2) /
               (denominator * cmn.sqrt(denominator));
    }

    CMN::matrix Earth::lla2ecef(CMN::matrix lla)
    {
        const double latitude = lla.m[0][0] * degToRad;
        const double longitude = lla.m[1][0] * degToRad;
        const double altitude = lla.m[2][0];
        const double sinLat = cmn.sin(latitude);
        const double cosLat = cmn.cos(latitude);
        const double primeVerticalRadius =
            WGS84_r_ft / cmn.sqrt(1.0 - WGS84_e2 * sinLat * sinLat);

        CMN::matrix ecef{};
        ecef.rows = 3;
        ecef.cols = 1;
        ecef.m[0][0] = (primeVerticalRadius + altitude) * cosLat * cmn.cos(longitude);
        ecef.m[1][0] = (primeVerticalRadius + altitude) * cosLat * cmn.sin(longitude);
        ecef.m[2][0] =
            ((1.0 - WGS84_e2) * primeVerticalRadius + altitude) * sinLat;
        return ecef;
    }

    CMN::matrix Earth::ecef2lla(CMN::matrix ecef)
    {
        const double x = ecef.m[0][0];
        const double y = ecef.m[1][0];
        const double z = ecef.m[2][0];
        const double p = cmn.hypot(x, y);

        const double semiMinorAxis = WGS84_r_ft * cmn.sqrt(1.0 - WGS84_e2);
        const double secondEccentricitySquared =
            (WGS84_r_ft * WGS84_r_ft - semiMinorAxis * semiMinorAxis) /
            (semiMinorAxis * semiMinorAxis);
        const double theta = cmn.atan2(z * WGS84_r_ft, p * semiMinorAxis);
        const double sinTheta = cmn.sin(theta);
        const double cosTheta = cmn.cos(theta);
        const double latitude = cmn.atan2(
            z + secondEccentricitySquared * semiMinorAxis * sinTheta * sinTheta * sinTheta,
            p - WGS84_e2 * WGS84_r_ft * cosTheta * cosTheta * cosTheta);
        const double longitude = cmn.atan2(y, x);
        const double sinLat = cmn.sin(latitude);
        const double cosLat = cmn.cos(latitude);
        const double primeVerticalRadius =
            WGS84_r_ft / cmn.sqrt(1.0 - WGS84_e2 * sinLat * sinLat);
        const double altitude = cmn.abs(cosLat) > 1e-12
                                    ? p / cosLat - primeVerticalRadius
                                    : cmn.abs(z) - semiMinorAxis;

        CMN::matrix lla{};
        lla.rows = 3;
        lla.cols = 1;
        lla.m[0][0] = latitude * radToDeg;
        lla.m[1][0] = longitude * radToDeg;
        lla.m[2][0] = altitude;
        return lla;
    }

} // namespace common
