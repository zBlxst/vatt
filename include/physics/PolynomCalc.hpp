#ifndef _POLYNOMCALC_HPP_
#define _POLYNOMCALC_HPP_

#include <tuple>
#include <vector>
#include <iostream>
#include "calc/Quantity.hpp"

namespace PolynomCalc {

      /**
     * @brief Solves the equation ax^2 + bx + c = 0,
     * provided b^2 - 4ac >= 0.
     * 
     * @return Returns the two real (not necessarily distinct) solutions.
     * If the equation has no real solution, the result is unspecified.
     */
    template <int Lx, int Tx, int Ly, int Ty>
    std::tuple<Quantity<Lx, Tx>, Quantity<Lx, Tx>> solve2(const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &a, const Quantity<Ly - Lx, Ty - Tx> &b, const Quantity<Ly, Ty> &c){   
        Quantity<2 * (Ly - Lx), 2 * (Ty - Tx)> delta = (b.square() - 4 * a * c);
        Quantity<Ly - Lx, Ty - Tx> delta_sqrt = delta.sqrt();
        if(delta.isPositive()){
            return {(-b - delta_sqrt) / (2 * a), (-b + delta_sqrt) / (2 * a)};
        }
        std::cout << a.getValue() << ";" << b.getValue() << ";" << c.getValue() << "\n";
        throw "This second-degree polynomial has no real solutions!";
    }

    /**
     * @brief Solves the equation ax^3 + bx^2 + cx + d = 0,
     * provided the equation has three (not necessecarily distinct) real
     * solutions.
     */
    template <int Lx, int Tx, int Ly, int Ty>
    std::vector<Quantity<Lx, Tx>> solve3(const Quantity<Ly - 3 * Lx, Ty - 3 * Tx> &a, 
                                        const Quantity<Ly - 2 * Lx, Ty - 2 * Tx> &b, 
                                        const Quantity<Ly - Lx, Ty - Tx> &c,
                                        const Quantity<Ly, Ty> &d) {
          std::cout << a.getValue() << ";" << b.getValue() << ";" << c.getValue() << ";" << d.getValue() << "\n";
        const auto asquare = a.square();
        const auto p = (3 * a * c - b.square()) / (3 * asquare);
        const auto q = (2 * b.cube() - 9 * a * b * c + 27 * asquare * d) / (27 * a.cube());

        const auto delta1 = q.square() + 4 * p.cube() / 27;
        std::cout << delta1.getValue();
        const auto delta1sqrt = delta1.sqrt();

        const auto x1 = ((-q - delta1sqrt) / 2).cbrt() + ((-q + delta1sqrt) / 2).cbrt() - b / (3 * a);

        const std::tuple<Quantity<Lx, Tx>, Quantity<Lx, Tx>> x2x3 = solve2<Lx, Tx, Ly - Lx, Ty - Tx>(a, b + a * x1, c + (b + a * x1) * x1);

        std::vector<Quantity<Lx, Tx>> solutions;
        solutions.push_back(x1);
        solutions.push_back(std::get<0>(x2x3));
        solutions.push_back(std::get<1>(x2x3));
        sort(solutions.begin(), solutions.end());
        return solutions;

    }

}

#endif