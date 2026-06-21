#pragma once
#include <stdexcept>

template <class T>
class MutableArraySequence;

template <class T>
class Sequence
{
public:
    virtual ~Sequence() {}

    // основные методы
    virtual T Get(int index) const = 0;
    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual int GetLength() const = 0;

    virtual Sequence<T> *Append(T item) = 0;
    virtual Sequence<T> *Prepend(T item) = 0;
    virtual Sequence<T> *InsertAt(T item, int index) = 0;

    virtual Sequence<T> *Concat(const Sequence<T> *list) = 0;
    virtual Sequence<T> *GetSubSequence(int start, int end) const = 0;
    virtual Sequence<T> *Clone() const = 0;

    virtual Sequence<T> *Instance() = 0;

    virtual Sequence<T> *GetEmpty() const = 0;

    // перегрузки операторов
    T operator[](int index)
    {
        return Get(index);
    }

    Sequence<T> *operator+(Sequence<T> &other)
    {
        return Concat(&other);
    }

    template <class T2>
    Sequence<T2> *Map(T2 (*func)(T));

    Sequence<T> *Where(bool (*predicate)(T));

    template <class T2>
    T2 Reduce(T2 (*func)(T2, T), T2 start)
    {
        T2 result = start;

        for (int i = 0; i < GetLength(); i++)
        {
            result = func(result, Get(i));
        }
        return result;
    }
};

#include "MutableArraySequence.h"

template <class T>
template <class T2>
Sequence<T2> *Sequence<T>::Map(T2 (*func)(T))
{
    Sequence<T2> *result = new MutableArraySequence<T2>();

    for (int i = 0; i < GetLength(); i++)
    {
        result = result->Append(func(Get(i)));
    }
    return result;
}

template <class T>
Sequence<T> *Sequence<T>::Where(bool (*predicate)(T))
{
    Sequence<T> *result = new MutableArraySequence<T>();

    for (int i = 0; i < GetLength(); i++)
    {
        T value = Get(i);

        if (predicate(value))
        {
            result = result->Append(value);
        }
    }
    return result;
}