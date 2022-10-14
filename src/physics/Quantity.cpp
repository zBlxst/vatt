#include "Quantity.hpp"

typedef Quantity<

template <int L, int T>
Quantity<L, T> operator+(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return Quantity<L, T>(lhs.value + rhs.value);
}

template <int L, int T>
Quantity<L, T> operator-(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return Quantity<L, T>(lhs.value - rhs.value);
}

template <int L1, int T1, int L2, int T2>
Quantity<L1+L2, T1+T2> operator*(const Quantity<L1, T1> &lhs, const Quantity<L2, T2> &rhs)
{
    return Quantity<L1+L2, T1+T2>(lhs.value * rhs.value);
}

template <int L1, int T1, int L2, int T2>
Quantity<L1-L2, T1-T2> operator/(const Quantity<L1, T1> &lhs, const Quantity<L2, T2> &rhs)
{
    return Quantity<L1-L2, T1-T2>(lhs.value / rhs.value);
}