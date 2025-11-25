#include <cmath>

int findLargerSum(const int* arr, int size)
{
    int oddSum = 0;
    int evenSum = 0;

    for (int i = 0; i < size; i++)
    {
        if (i % 2 == 0)
            oddSum += arr[i];
        else
            evenSum += arr[i];
    }


    if (abs(oddSum) > abs(evenSum))
        return oddSum;
    else
        return evenSum;
}