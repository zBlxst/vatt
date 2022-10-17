#ifndef _QUANTITY_HPP_
#define _QUANTITY_HPP_

#include <cmath>
#include <math.h>
#include <complex.h>

#ifdef _DEBUG
#include <iostream>
#endif

#undef I //Conflicts with SFML (key I)

template<int LengthDim, int TimeDim> 
class Quantity 
{
    private:
    std::complex<double> m_value;
    
    public:
   // Quantity() : m_value(0) {};
    explicit Quantity(const std::complex<double> val) : m_value(val) { };
    explicit Quantity(double val) : m_value(std::complex<double>(val, 0)) { };
    Quantity(const Quantity<LengthDim, TimeDim> &other)  : m_value(other.m_value) { };

    const std::complex<double> getValue() const {
        return m_value;
    }
    double requireRealValue() const {
        if(m_value.imag() != 0) {
#ifdef _DEBUG
            std::cout << "Called requireRealValue but the object contains a non-real value!";
#endif
            throw 1;
        }
        return m_value.real();
    }
    bool isNull() const{
        return m_value == 0.0;
    }
    bool isPositive() const {
        return isReal() && m_value.real() >= 0;
    }
    bool isStrictlyPositive() const {
        return !isNull() && isPositive();
    }
    bool isReal() const {
        return m_value.imag() == 0;
    }

    template <int K>
    const Quantity<K * LengthDim, K * TimeDim> pow() const {
        return Quantity<K * LengthDim, K * TimeDim>(std::pow(m_value, K));
    }
    const Quantity<2 * LengthDim, 2 * TimeDim> square() const {
        return this->template pow<2>();
    }
    const Quantity<3 * LengthDim, 3 * TimeDim> cube() const {
        return this->template pow<3>();
    }

    template <unsigned int K>
    typename std::enable_if<K != 0 && K != 1 && LengthDim % K == 0 && TimeDim % K == 0, const Quantity<LengthDim / (int) K, TimeDim / (int) K>>::type root() const {
    
        if(K == 2){
            return Quantity<LengthDim / (int) K, TimeDim / (int) K>(std::sqrt(m_value));
        }else{
            return Quantity<LengthDim / (int) K, TimeDim / (int) K>(std::pow(m_value, 1.0 / K));
        }
        
    }

    template <int L = LengthDim / 2, int T = TimeDim / 2>
    typename std::enable_if<LengthDim == 2 * L && TimeDim == 2 * T, const Quantity<L, T>>::type sqrt() const {
        return this->root<2>();
    }

    template <int L = LengthDim / 3, int T = TimeDim / 3>
    typename std::enable_if<LengthDim == 3 * L && TimeDim == 3 * T, const Quantity<L, T>>::type cbrt() const {
        return this->root<3>();
    }

};

class Scalar : public Quantity<0, 0> {
    public:
    Scalar(int value) : Quantity((double)value) {};
    Scalar(double value) : Quantity(value) {};
    Scalar(const std::complex<double> value) : Quantity(value) {};
    Scalar(const Quantity<0, 0> value) : Quantity(value) {};
};

typedef Quantity<1, 0> Length;
typedef Quantity<0, 1> Time;
typedef Quantity<1, -1> Speed;
typedef Quantity<1, -2> Acceleration;

template <int L, int T>
const Quantity<L, T> operator+(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs){
    return Quantity<L, T>(lhs.getValue() + rhs.getValue());
}
template <int L, int T>
const Quantity<L, T> operator-(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return Quantity<L, T>(lhs.getValue() - rhs.getValue());
}
template <int L, int T>
const Quantity<L, T> operator-(const Quantity<L, T> &lhs){
    return Quantity<L, T>(-lhs.getValue());
}
template <int L1, int T1, int L2, int T2>
const Quantity<L1+L2, T1+T2> operator*(const Quantity<L1, T1> &lhs, const Quantity<L2, T2> &rhs)
{
    return Quantity<L1+L2, T1+T2>(lhs.getValue() * rhs.getValue());
}
template <int L1, int T1, int L2, int T2>
const Quantity<L1-L2, T1-T2> operator/(const Quantity<L1, T1> &lhs, const Quantity<L2, T2> &rhs)
{
    return Quantity<L1-L2, T1-T2>(lhs.getValue() / rhs.getValue());
}

template <int L, int T>
bool operator==(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return lhs.getValue() == rhs.getValue();
}
template <int L, int T>
bool operator>(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return lhs.isReal() && rhs.isReal() && lhs.requireRealValue() > rhs.requireRealValue();
}
template <int L, int T>
bool operator<(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return lhs.isReal() && rhs.isReal() && lhs.requireRealValue() < rhs.requireRealValue();
}
template <int L, int T>
bool operator>=(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return lhs.isReal() && rhs.isReal() && lhs.requireRealValue() >= rhs.requireRealValue();
}
template <int L, int T>
bool operator<=(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs)
{
    return lhs.isReal() && rhs.isReal() && lhs.requireRealValue() <= rhs.requireRealValue();
}
template <int L, int T>
bool operator!=(const Quantity<L, T> &lhs, const Quantity<L, T> &rhs) 
{
    return lhs.getValue() != rhs.getValue();
}

template <int L, int T>
const Quantity<L, T> operator*(const std::complex<double> lhs, const Quantity<L, T> &rhs)
{
    return Quantity<L, T>(lhs * rhs.getValue());
}
template <int L, int T>
const Quantity<L, T> operator*(const Quantity<L, T> &lhs, const std::complex<double> rhs)
{
    return rhs * lhs;
}
template <int L, int T>
const Quantity<L, T> operator/(const Quantity<L, T> &lhs, const std::complex<double> rhs)
{
    return Quantity<L, T>(lhs.getValue() / rhs);
}
template <int L, int T>
const Quantity<-L, -T> operator/(const std::complex<double> lhs, const Quantity<L, T> &rhs)
{
    return Quantity<-L, -T>(lhs / rhs.getValue());
}

template <int L, int T>
const Quantity<L, T> operator*(double lhs, const Quantity<L, T> &rhs)
{
    return Quantity<L, T>(lhs * rhs.getValue());
}
template <int L, int T>
const Quantity<L, T> operator*(const Quantity<L, T> &lhs, double rhs)
{
    return rhs * lhs;
}
template <int L, int T>
const Quantity<L, T> operator/(const Quantity<L, T> &lhs, double rhs)
{
    return Quantity<L, T>(lhs.getValue() / rhs);
}
template <int L, int T>
const Quantity<-L, -T> operator/(double lhs, const Quantity<L, T> &rhs)

{
    return Quantity<-L, -T>(lhs / rhs.getValue());
}

template <int L, int T>
std::ostream& operator<<(std::ostream &os, const Quantity<L, T> &rhs) {
    const std::complex<double> value = rhs.getValue();
    os << "(" << value.real() << " + " << value.imag() << "i)";
    return os;
}


#endif