#include <limits>
#include "MathLib.h"
int add(int a, int b)
{
    return a + b;
}
int subtract(int a, int b)
{
    return a - b;
}
int multiply(int a, int b)
{
    return a * b;
}
double divide(double a, double b)
{
    if (b == 0.0)
        {
            return std::numeric_limits<double>::quiet_NaN();
            }
    return a / b;
}