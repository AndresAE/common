#include "../include/filter.hpp"

Filter::Filter(int sampleRate_Hz)
    : sampleRate_Hz(sampleRate_Hz)
{
    dt_s = 1 / static_cast<double>(sampleRate_Hz);
    resetHist(0.0);
    init();
}

void Filter::resetHist(double IC)
{
    for (int i = 0; i < 5; ++i)
    {
        _x_hist[i] = IC;
        _y_hist[i] = IC;
    }
}

void Filter::init()
{
    const double k = 2.0 / dt_s;

    // Temporary polynomial accumulators
    double Nb[5] = {0};
    double Da[5] = {0};

    double c[5][5] = {0};
    int degree = 0;
    for (int i = 4; i >= 0; --i)
    {
        if (num[i] != 0.0 || den[i] != 0.0)
        {
            degree = i;
            break;
        }
    }

    for (int i = 0; i <= degree; ++i)
    {
        for (int r = 0; r <= i; ++r)
        {
            for (int s = 0; s <= degree - i; ++s)
            {
                int j = degree - r - s;
                double term =
                    (((i - r) % 2) ? -1.0 : 1.0) *
                    binom(i, r) *
                    binom(degree - i, s);
                c[i][j] += term;
            }
        }
    }
    // Build discrete numerator and denominator
    for (int j = 0; j <= 4; ++j)
    {
        for (int i = 0; i <= 4; ++i)
        {
            Nb[j] += num[i] * cmn.pwr(k, i) * c[i][j];
            Da[j] += den[i] * cmn.pwr(k, i) * c[i][j];
        }
    }

    // Normalize so A[0] = 1
    double a0 = Da[0];
    for (int i = 0; i < 5; ++i)
    {
        _Bcoef[i] = Nb[i] / a0;
        _Acoef[i] = Da[i] / a0;
    }
}

double Filter::step(double x, bool reset_b)
{
    if (reset_b)
    {
        resetHist(x);
    }

    // Shift histories
    for (int i = 4; i > 0; --i)
    {
        _x_hist[i] = _x_hist[i - 1];
        _y_hist[i] = _y_hist[i - 1];
    }
    _x_hist[0] = x;

    // Compute output
    double y = 0.0;

    // Feedforward
    for (int i = 0; i < 5; ++i)
        y += _Bcoef[i] * _x_hist[i];

    // Feedback (skip A[0] = 1)
    for (int i = 1; i < 5; ++i)
        y -= _Acoef[i] * _y_hist[i];

    _y_hist[0] = y;
    return y;
}

int Filter::binom(int n, int k)
{
    if (k < 0 || k > n)
        return 0;
    int r = 1;
    for (int i = 1; i <= k; ++i)
        r = r * (n - (k - i)) / i;
    return r;
}
