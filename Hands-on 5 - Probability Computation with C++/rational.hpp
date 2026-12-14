//
//  rational.hpp
//  Hands-on 5: Probability Computation with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#ifndef rational_hpp
#define rational_hpp

#include <iostream>
#include <ostream>

using namespace std;

class rational {

    int num;
    int denom;

    void simplify();

public:

    rational();
    rational(int, int = 1);
    rational(const rational &);

    int getnum() const;
    int getdenom() const;

    explicit operator double() const;
};

rational operator / (rational, rational);

ostream &operator << (ostream &, const rational &);

#endif
