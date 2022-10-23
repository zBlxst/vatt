#ifndef _POLYNOMCALC_HPP_
#error "Please include 'PolynomCalc.hpp' instead."
#endif
#include "calc/PolynomCalc.hpp"

template<int Lx, int Tx, int Ly, int Ty>
class Polynomial<2, Lx, Tx, Ly, Ty> : public WithRoots<Lx, Tx> {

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

    const Quantity<Ly, Ty> eval(const Quantity<Lx, Tx> &point) const {
        return m_a * point.square() + m_b * point + m_c;
    }

    std::vector<Quantity<Lx, Tx>> roots() const override {
        const auto delta = (m_b.square() - 4 * m_a * m_c);
        const auto delta_sqrt = delta.sqrt();
        
        std::vector<Quantity<Lx, Tx>> solutions;
        solutions.push_back((-m_b - delta_sqrt) / (2 * m_a));
        solutions.push_back((-m_b + delta_sqrt) / (2 * m_a));

        return solutions;
        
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