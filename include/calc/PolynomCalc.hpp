#ifndef _POLYNOMCALC_HPP_
#define _POLYNOMCALC_HPP_

#include <tuple>
#include <vector>
#include "calc/Quantity.hpp"
#ifdef _DEBUG
#include <iostream>
#endif

template<unsigned int D, int Lx, int Tx, int Ly, int Ty>
class Polynomial {

    public:
    virtual Quantity<Ly, Ty> eval(Quantity<Lx, Tx> point) const = 0;

};

template<int Lx, int Tx, int Ly, int Ty>
class Polynomial<2, Lx, Tx, Ly, Ty> {

    private:
    Quantity<Ly - 2 * Lx, Ty - 2 * Tx> m_a;
    Quantity<Ly - Lx, Ty - Tx> m_b;
    Quantity<Ly, Ty> m_c;

    public:
    Polynomial( const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &a,
                const Quantity<Ly - Lx, Ty - Tx> &b,
                const Quantity<Ly, Ty> &c) : m_a(a), m_b(b), m_c(c) {
        if(a.isNull()){
            throw "Illegal main coefficient";
        }
    };

    const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &coeffA() const {
        return m_a;
    }
    const Quantity<Ly - Lx, Ty - Tx> &coeffB() const{
        return m_b;
    }
    const Quantity<Ly, Ty> &coeffC() const{
        return m_c;
    }

    Quantity<Ly, Ty> eval(const Quantity<Lx, Tx> &point) const {
        return m_a * point.square() + m_b * point + m_c;
    }

    std::tuple<Quantity<Lx, Tx>, Quantity<Lx, Tx>> roots() const {
        const auto delta = (m_b.square() - 4 * m_a * m_c);
        const auto delta_sqrt = delta.sqrt();
        return {(-m_b - delta_sqrt) / (2 * m_a), (-m_b + delta_sqrt) / (2 * m_a)};
    }

    std::vector<Quantity<Lx, Tx>> positiveRoots() const {   
        auto [x1, x2] = roots();
        std::vector<Quantity<Lx, Tx>> copy;

        if(x1.isStrictlyPositive()) {
            copy.push_back(x1);
        }
        if(x2.isStrictlyPositive()) {
            copy.push_back(x2);
        }
        sort(copy.begin(), copy.end());
        return copy;
    }

    const Polynomial<2, Lx, Tx, Ly, Ty> operator-() const {
        return Polynomial<2, Lx, Tx, Ly, Ty>(-m_a, -m_b, -m_c);
    }
    const Polynomial<2, Lx, Tx, Ly, Ty> operator+(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial<2, Lx, Tx, Ly, Ty>(m_a, m_b, m_c + rhs);
    }  
    const Polynomial<2, Lx, Tx, Ly, Ty> operator-(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial<2, Lx, Tx, Ly, Ty>(m_a, m_b, m_c - rhs);
    }
    const Polynomial<2, Lx, Tx, Ly, Ty> operator*(const Scalar &rhs) const {
        return Polynomial<2, Lx, Tx, Ly, Ty>(m_a * rhs, m_b * rhs, m_c * rhs);
    }
    const Polynomial<2, Lx, Tx, Ly, Ty> operator/(const Scalar &rhs) const {
        return Polynomial<2, Lx, Tx, Ly, Ty>(m_a / rhs, m_b / rhs, m_c / rhs);
    }


};

template<int Lx, int Tx, int Ly, int Ty>
const Polynomial<2, Lx, Tx, Ly, Ty> operator*(const Scalar &lhs, const Polynomial<2, Lx, Tx, Ly, Ty> &rhs){
    return Polynomial<2, Lx, Tx, Ly, Ty>(lhs * rhs.coeffA(), lhs * rhs.coeffB(), lhs * rhs.coeffC());
}

#ifdef _DEBUG
template<int Lx, int Tx, int Ly, int Ty>
std::ostream &operator<<(std::ostream &os, const Polynomial<2, Lx, Tx, Ly, Ty> &rhs){
    os << rhs.coeffA() << "x^2 + " << rhs.coeffB() << "x + " << rhs.coeffC();
    return os;
}
#endif

template<int Lx, int Tx, int Ly, int Ty>
class Polynomial<3, Lx, Tx, Ly, Ty> {

    private:
    Quantity<Ly - 3 * Lx, Ty - 3 * Tx> m_a;
    Quantity<Ly - 2 * Lx, Ty - 2 * Tx> m_b;
    Quantity<Ly - Lx, Ty - Tx> m_c;
    Quantity<Ly, Ty> m_d;


    public:
    Polynomial( const Quantity<Ly - 3 * Lx, Ty - 3 * Tx> &a, 
                const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &b, 
                const Quantity<Ly - Lx, Ty - Tx> &c,
                const Quantity<Ly, Ty> &d) : m_a(a), m_b(b), m_c(c), m_d(d) {
        if(a.isNull()){
            throw "Illegal main coefficient";
        }
    };
   
    const Quantity<Ly - 3 * Lx, Ty - 3 * Tx> &coeffA() const {
        return m_a;
    }
    const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &coeffB() const{
        return m_b;
    }
    const Quantity<Ly - Lx, Ty - Tx> &coeffC() const{
        return m_c;
    } 
    const Quantity<Ly, Ty> &coeffD() const{
        return m_d;
    }

    const Polynomial<2, Lx, Tx, Ly - Lx, Ty - Tx> derivative() const {
        return  Polynomial<2, Lx, Tx, Ly - Lx, Ty - Tx>(3 * m_a, 2 * m_b, m_c);
    }

    Quantity<Ly, Ty> eval(const Quantity<Lx, Tx> &point) const {
        return m_a * point.cube() + m_b * point.square() + m_c * point + m_d;
    }

    std::vector<Quantity<Lx, Tx>> roots() const {

        const auto asquare = m_a.square();
        const auto p = (3 * m_a * m_c - m_b.square()) / (3 * asquare);
        const auto q = (2 * m_b.cube() - 9 * m_a * m_b * m_c + 27 * asquare * m_d) / (27 * m_a.cube());

        const auto delta1 = q.square() + 4 * p.cube() / 27;
        const auto delta1sqrt = delta1.sqrt();

        const auto x1 = ((-q - delta1sqrt) / 2).cbrt() + ((-q + delta1sqrt) / 2).cbrt() - m_b / (3 * m_a);

        const Polynomial<2, Lx, Tx, Ly - Lx, Ty - Tx> subpolynomial(m_a, m_b + m_a * x1, m_c + (m_b + m_a * x1) * x1);
        const auto [x2, x3] = subpolynomial.roots();

        std::vector<Quantity<Lx, Tx>> solutions;
        solutions.push_back(x1);
        solutions.push_back(x2);
        solutions.push_back(x3);

        return solutions;

    }

    std::vector<Quantity<Lx, Tx>> positiveRoots() const {
        
        std::vector<Quantity<Lx, Tx>> lst = roots();
        std::vector<Quantity<Lx, Tx>> copy;

        for(const Quantity<Lx, Tx> &q : lst){
            if(q.isStrictlyPositive()) {
                copy.push_back(q);
            }
        }
        sort(copy.begin(), copy.end());
        return copy;
    }

    const Polynomial<3, Lx, Tx, Ly, Ty> operator-() const {
        return Polynomial<3, Lx, Tx, Ly, Ty>(-m_a, -m_b, -m_c, -m_d);
    }
    const Polynomial<3, Lx, Tx, Ly, Ty> operator+(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial<3, Lx, Tx, Ly, Ty>(m_a, m_b, m_c, m_d + rhs);
    }  
    const Polynomial<3, Lx, Tx, Ly, Ty> operator-(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial<3, Lx, Tx, Ly, Ty>(m_a, m_b, m_c, m_d - rhs);
    }
    const Polynomial<3, Lx, Tx, Ly, Ty> operator*(const Scalar &rhs) const {
        return Polynomial<3, Lx, Tx, Ly, Ty>(m_a * rhs, m_b * rhs, m_c * rhs, m_d * rhs);
    }
    const Polynomial<3, Lx, Tx, Ly, Ty> operator/(const Scalar &rhs) const {
        return Polynomial<3, Lx, Tx, Ly, Ty>(m_a / rhs, m_b / rhs, m_c / rhs, m_d / rhs);
    }

};

template<int Lx, int Tx, int Ly, int Ty>
const Polynomial<3, Lx, Tx, Ly, Ty> operator*(const Scalar &lhs, const Polynomial<3, Lx, Tx, Ly, Ty> &rhs){
    return Polynomial<3, Lx, Tx, Ly, Ty>(lhs * rhs.coeffA(), lhs * rhs.coeffB(), lhs * rhs.coeffC(), lhs * rhs.coeffD());
}

#ifdef _DEBUG
template<int Lx, int Tx, int Ly, int Ty>
std::ostream &operator<<(std::ostream &os, const Polynomial<3, Lx, Tx, Ly, Ty> &rhs){
    os << rhs.coeffA() << "x^3 + " << rhs.coeffB() << "x^2 + " << rhs.coeffC() << "x + " << rhs.coeffD();
    return os;
}
#endif


#endif