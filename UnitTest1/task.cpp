#include "pch.h"
#include "task.h"

bool compareSums(int A[], int n)
{
    int sumEven = 0, sumOdd = 0;

    for (int i = 0; i < n; i++)
    {
        if (i % 2 == 0)
            sumEven += A[i];
        else
            sumOdd += A[i];
    }
    return sumEven > sumOdd;
}
