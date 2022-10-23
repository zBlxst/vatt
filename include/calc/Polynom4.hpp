#ifndef _POLYNOMCALC_HPP_
#error "Please include 'PolynomCalc.hpp' instead."
#endif
#include "calc/PolynomCalc.hpp"

template<int Lx, int Tx, int Ly, int Ty>
class Polynomial<4, Lx, Tx, Ly, Ty> : public WithRoots<Lx, Tx> {

    private:
    Quantity<Ly - 4 * Lx, Ty - 4 * Tx> m_a;
    Quantity<Ly - 3 * Lx, Ty - 3 * Tx> m_b;
    Quantity<Ly - 2 * Lx, Ty - 2 * Tx> m_c;
    Quantity<Ly - Lx, Ty - Tx> m_d;
    Quantity<Ly, Ty> m_e;

    template<int L, int T>
    const Quantity<L, T> greatest_real(const std::vector<Quantity<L, T>> &lst) const {
        auto t = lst.end();
        for(auto i = lst.begin(); i != lst.end(); ++i){
            if(i->isReal() && (t == lst.end() || *i > *t)){
                t = i;
            }            
        }
        return *t;
    }

    public:
    Polynomial( const Quantity<Ly - 4 * Lx, Ty - 4 * Tx> &a, 
                const Quantity<Ly - 3 * Lx, Ty - 3 * Tx> &b, 
                const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &c, 
                const Quantity<Ly - Lx, Ty - Tx> &d,
                const Quantity<Ly, Ty> &e) : m_a(a), m_b(b), m_c(c), m_d(d), m_e(e) {
        if(a.isNull()){
            throw "Illegal main coefficient";
        }
    };

    const Quantity<Ly - 4 * Lx, Ty - 4 * Tx> &coeffA() const {
        return m_a;
    }
    const Quantity<Ly - 3 * Lx, Ty - 3 * Tx> &coeffB() const{
        return m_b;
    }
    const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &coeffC() const{
        return m_c;
    } 
    const Quantity<Ly - Lx, Ty - Tx> &coeffD() const{
        return m_d;
    } 
    const Quantity<Ly, Ty> &coeffE() const{
        return m_e;
    }

    const Polynomial<3, Lx, Tx, Ly - Lx, Ty - Tx> derivative() const {
        return  Polynomial<3, Lx, Tx, Ly - Lx, Ty - Tx>(4 * m_a, 3 * m_b, 2 * m_c, m_d);
    }

    const Quantity<Ly, Ty> eval(const Quantity<Lx, Tx> &point) const {
        return m_a * point.template pow<4>() + m_b * point.cube() + m_c * point.square() + m_d * point + m_e;
    }

    std::vector<Quantity<Lx, Tx>> roots() const override {

        const auto asquare = m_a.square();
        const Quantity<2 * Lx, 2 * Tx> p = -(3 * m_b.square()) / (8 * asquare) + m_c / m_a;
        const Quantity<3 * Lx, 3 * Tx> q = (m_b / (2 * m_a)).cube() - m_b * m_c / (2 * asquare) + m_d / m_a;
        const Quantity<4 * Lx, 4 * Tx> r = -3 * (m_b / (4 * m_a)).template pow<4>() + m_c * (m_b / 4).square() / m_a.cube() - m_b * m_d / (4 * asquare) + m_e / m_a;

        if(q.isNull()){

		    std::vector<Quantity<2 * Lx, 2 * Tx>> sol2 = Polynomial<2, 2 * Lx, 2 * Tx, 4 * Lx, 4 * Tx>(Scalar(1), p, r).roots();
            
            std::vector<Quantity<Lx, Tx>> solutions;

            for(int i = 0; i < 2; i++){
                const Quantity<Lx, Tx> root = sol2[i].sqrt();
                solutions.push_back(root);
                solutions.push_back(-root);                
            }

            return solutions;            

        }else{
            
            std::vector<Quantity<2 * Lx, 2 * Tx>> sol3 = 
                    Polynomial<3, 2 * Lx, 2 * Tx, 6 * Lx, 6 * Tx>(Scalar(1), -p, -4 * r, 4 * p * r - q.square()).roots();

            Quantity<2 * Lx, 2 * Tx> u = greatest_real(sol3);

            const Quantity<Lx, Tx> z = q / (2 * (u - p));

            std::vector<Quantity<Lx, Tx>> solutions;

            std::vector<Quantity<Lx, Tx>> sol2 = Polynomial<2, Lx, Tx, 2 * Lx, 2 * Tx>(Scalar(1), -(u - p).sqrt(), u / 2 + z * (u - p).sqrt()).roots();
            solutions.insert(solutions.begin(), sol2.begin(), sol2.end());
            
            sol2 = Polynomial<2, Lx, Tx, 2 * Lx, 2 * Tx>(Scalar(1), (u - p).sqrt(), u / 2 - z * (u - p).sqrt()).roots();
            solutions.insert(solutions.begin() + 2, sol2.begin(), sol2.end());

            for (int i=0; i < 4; i++) {
                solutions[i] = solutions[i] - m_b / (4 * m_a);
            }
                
            return solutions;

        }

    }

    const Polynomial<4, Lx, Tx, Ly, Ty> operator-() const {
        return Polynomial<4, Lx, Tx, Ly, Ty>(-m_a, -m_b, -m_c, -m_d, -m_e);
    }
    const Polynomial<4, Lx, Tx, Ly, Ty> operator+(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial<4, Lx, Tx, Ly, Ty>(m_a, m_b, m_c, m_d, m_e + rhs);
    }  
    const Polynomial<4, Lx, Tx, Ly, Ty> operator-(const Quantity<Ly, Ty> &rhs) const {
        return Polynomial<4, Lx, Tx, Ly, Ty>(m_a, m_b, m_c, m_d, m_e - rhs);
    }
    const Polynomial<4, Lx, Tx, Ly, Ty> operator*(const Scalar &rhs) const {
        return Polynomial<4, Lx, Tx, Ly, Ty>(m_a * rhs, m_b * rhs, m_c * rhs, m_d * rhs, m_e * rhs);
    }
    const Polynomial<4, Lx, Tx, Ly, Ty> operator/(const Scalar &rhs) const {
        return Polynomial<4, Lx, Tx, Ly, Ty>(m_a / rhs, m_b / rhs, m_c / rhs, m_d / rhs, m_e / rhs);
    }

};

template<int Lx, int Tx, int Ly, int Ty>
const Polynomial<4, Lx, Tx, Ly, Ty> operator*(const Scalar &lhs, const Polynomial<4, Lx, Tx, Ly, Ty> &rhs){
    return Polynomial<3, Lx, Tx, Ly, Ty>(lhs * rhs.coeffA(), lhs * rhs.coeffB(), lhs * rhs.coeffC(), lhs * rhs.coeffD());
}

#ifdef _DEBUG
template<int Lx, int Tx, int Ly, int Ty>
std::ostream &operator<<(std::ostream &os, const Polynomial<4, Lx, Tx, Ly, Ty> &rhs){
    os << rhs.coeffA() << "x^4 + " << rhs.coeffB() << "x^3 + " << rhs.coeffC() << "x^2 + "
         << rhs.coeffD() << "x + " << rhs.coeffE();
    return os;
}
#endif

