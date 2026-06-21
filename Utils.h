#pragma once
#include "MutableArraySequence.h"

template <class T>
Sequence<T> *Range(T start, T end)
{
    if (start > end)
        throw std::invalid_argument("start must be <= end");

    Sequence<T> *seq = new MutableArraySequence<T>();
    for (T i = start; i <= end; i++)
    {
        seq = seq->Append(i);
    }
    return seq;
}

inline bool IsPrime(int x)
{
    if (x < 2)
    {
        return false;
    }
    for (int i = 2; i * i <= x; i++)
    {
        if (x % i == 0)
        {
            return false;
        }
    }
    return true;
}

inline Sequence<int> *Primes(Sequence<int> *seq)
{
    return seq->Where(IsPrime);
}