#ifndef CMN_HPP
#define CMN_HPP

class CMN
{
public:
    CMN() = default;

    struct matrix
    {
        static constexpr int maxDimension = 10;
        int rows = 0;
        int cols = 0;
        double m[maxDimension][maxDimension]{};
    };

    double norm(double x, double y, double z);
    double hypot(double x, double y);
    double abs(double x);
    double clamp(double value, double lowerBound, double upperBound);
    double sqrt(double value);
    double sin(double angle);
    double cos(double angle);
    double tan(double angle);
    double asin(double value);
    double atan(double value);
    double atan2(double y, double x);
    double pwr(double base, double exponent);
    double exp(double exponent);
    int sign(double x);
    double protectedDivide(double numerator, double denominator, double threshold = 1e-6);
    double proportionalControl(double k_p, double cvc, double cv);
    double proportionalIntegralControl(double k_p, double k_i, double cvc, double cv, double dt_s, double &xi, bool reset_b);
    double proportionalIntegralAntiwindupControl(double k_p, double k_i, double k_aw, double cvc, double cv, double dt_s, double uPrevRealized, double &uPrevCmd, double &xi, bool reset_b);
    double tustinIntegral(double input, double previousInput, double previousOutput, double dt_s);
    double interpolate(matrix xArray, matrix yArray, double x, int rowIndex = 0);
    bool persist(bool condition_b, int &counter, int threshold = 5);

    matrix matrixMultiply(matrix A, matrix B);
    matrix matrixAdd(matrix A, matrix B, bool negate_b = false);
    matrix matrixTranspose(matrix A);
    matrix matrixInverse(matrix A);
    double matrixDotProduct(matrix A, matrix B);
    matrix matrixSymmetricSkew(matrix A);
    matrix matrixUnitVector(matrix A);
    matrix matrixCrossProduct(matrix A, matrix B);

    double _error = 0.0;
    double _error_aw = 0.0;
};
#endif // CMN_HPP
