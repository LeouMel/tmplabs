#include <limits>
#include "ArrayLib.h"

int array_sum(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return 0;
    int sum = 0;
    for (int i = 0; i < size; ++i)
        sum += data[i];
    return sum;
    }
int array_min(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return 0;

    int result = data[0];

    for (int i = 1; i < size; ++i)
    {
        if (data[i] < result)
            result = data[i];
    }

    return result;
}

int array_max(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return 0;

    int result = data[0];

    for (int i = 1; i < size; ++i)
    {
        if (data[i] > result)
            result = data[i];
    }

    return result;
}
double array_average(const int* data, int size)
{
    if (data == nullptr || size <= 0)
        return std::numeric_limits<double>::quiet_NaN();

    double sum = 0.0;

    for (int i = 0; i < size; ++i)
        sum += data[i];

    return sum / size;
}
