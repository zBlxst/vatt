#ifndef _POLYNOMCALC_HPP_
#error "Please include 'PolynomCalc.hpp' instead."
#endif
#include "calc/PolynomCalc.hpp"

template<int Lx, int Tx, int Ly, int Ty>
class Polynomial1 : public WithRoots<1, Lx, Tx, Ly, Ty> {

    private:
    using parent = WithRoots<1, Lx, Tx, Ly, Ty>;
   
    public:
    using parent::WithRoots;
    Polynomial1(const parent &p) : parent(p) {}

    const Quantity<Ly - Lx, Ty - Tx> &coeffA() const {
        return parent::template coeff<1>();
    }
    const Quantity<Ly, Ty> &coeffB() const {
        return parent::template coeff<0>();
    }
   
    std::vector<Quantity<Lx, Tx>> roots() const override {
        std::vector<Quantity<Lx, Tx>> solutions;
        if(!coeffA().isNull()){           
            solutions.push_back(-coeffB() / coeffA());
        }
        return solutions;
    }

    const Polynomial1<Lx, Tx, Ly, Ty> operator-() const {
        return Polynomial1<Lx, Tx, Ly, Ty>(parent::operator-());
    }
    const Polynomial1<Lx, Tx, Ly, Ty> operator+(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial1<Lx, Tx, Ly, Ty>(parent::operator+(rhs));
    }
    const Polynomial1<Lx, Tx, Ly, Ty> operator-(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial1<Lx, Tx, Ly, Ty>(parent::operator-(rhs));
    }
    const Polynomial1<Lx, Tx, Ly, Ty> operator*(const Scalar &rhs) const {
        return Polynomial1<Lx, Tx, Ly, Ty>(parent::operator*(rhs));
    }
    const Polynomial1<Lx, Tx, Ly, Ty> operator/(const Scalar &rhs) const {
        return Polynomial1<Lx, Tx, Ly, Ty>(parent::operator/(rhs));
    }

};

template<int Lx, int Tx, int Ly, int Ty>
const Polynomial1<Lx, Tx, Ly, Ty> operator*(const Scalar &lhs, const Polynomial1<Lx, Tx, Ly, Ty> &rhs){
    return Polynomial1(lhs * (Polynomial<1, Lx, Tx, Ly, Ty>) rhs);
}