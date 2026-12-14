//
//  rational.cpp
//  Hands-on 5: Probability Computation with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#include <cassert>
#include "rational.hpp"

rational::rational() {

    num = 0;
    denom = 1;
}

rational::rational(int n, int d) {

    assert(d != 0);

    num = n;
    denom = d;

    simplify();
}

rational::rational(const rational &r) {

    num = r.num;
    denom = r.denom;
}

void rational::simplify() {

    if (num == 0) {

        denom = 1;
        return;
    }

    if (denom < 0) {

        num = -num;
        denom = -denom;
    }

    int a = num < 0 ? -num : num;
    int b = denom;

    while (b != 0) {

        int r = a % b;
        a = b;
        b = r;
    }

    num /= a;
    denom /= a;
}

int rational::getnum() const {

    return num;
}

int rational::getdenom() const {

    return denom;
}

// Conversión explícita a decimal
rational::operator double() const {

    return (double)num / denom;
}

// División: (a/b) / (c/d) = (a*d) / (b*c)
rational operator / (rational p, rational q) {

    assert(q.getnum() != 0);

    return rational(p.getnum() * q.getdenom(), p.getdenom() * q.getnum());
}

ostream &operator << (ostream &os, const rational &r) {

    return os << r.getnum() << ":" << r.getdenom();
}
