#ifndef _POLYNOMCALC_HPP_
#define _POLYNOMCALC_HPP_

#include <vector>
#include "calc/Quantity.hpp"
#ifdef _DEBUG
#include <iostream>
#endif

template<int Lx, int Tx>
class WithRoots {

    public:

    virtual std::vector<Quantity<Lx, Tx>> roots() const = 0;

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
};

template<unsigned int D, int Lx, int Tx, int Ly, int Ty>
class Polynomial{

    public:
    virtual const Quantity<Ly, Ty> eval(Quantity<Lx, Tx> point) const = 0;


};

#include "Polynom2.hpp"
#include "Polynom3.hpp"
#include "Polynom4.hpp"

#endif