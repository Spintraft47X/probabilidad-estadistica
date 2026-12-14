//
//  contingency.hpp
//  Hands-on 5: Probability Computation with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#ifndef contingency_hpp
#define contingency_hpp

#include <iostream>
#include <ostream>
#include "rational.hpp"

using namespace std;

class contingency {

public: typedef enum { lectura, escritura } fila;
public: typedef enum { exito, fallo } columna;

private:

    int datos[2][2];

public:

    contingency();
    contingency(int, int, int, int);
    contingency(const contingency &);

    int getcell(fila, columna) const;
    int getrowtotal(fila) const;
    int getcoltotal(columna) const;
    int gettotal() const;

    rational marginal(fila) const;
    rational marginal(columna) const;
    rational conjunta(fila, columna) const;

    // P(columna | fila) y P(fila | columna), siempre conjunta / marginal
    rational condicional(columna, fila) const;
    rational condicional(fila, columna) const;
};

ostream &operator << (ostream &, const contingency &);

#endif
