//
//  contingency.cpp
//  Hands-on 5: Probability Computation with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#include <cassert>
#include <iomanip>
#include "contingency.hpp"

contingency::contingency() {

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            datos[i][j] = 0;
}

// Orden: lectura-exito, lectura-fallo, escritura-exito, escritura-fallo
contingency::contingency(int lx, int lf, int ex, int ef) {

    assert(lx >= 0 and lf >= 0 and ex >= 0 and ef >= 0);
    assert(lx + lf + ex + ef > 0);

    datos[lectura][exito] = lx;
    datos[lectura][fallo] = lf;
    datos[escritura][exito] = ex;
    datos[escritura][fallo] = ef;
}

contingency::contingency(const contingency &c) {

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            datos[i][j] = c.datos[i][j];
}

int contingency::getcell(fila f, columna c) const {

    return datos[f][c];
}

int contingency::getrowtotal(fila f) const {

    return datos[f][exito] + datos[f][fallo];
}

int contingency::getcoltotal(columna c) const {

    return datos[lectura][c] + datos[escritura][c];
}

int contingency::gettotal() const {

    return getrowtotal(lectura) + getrowtotal(escritura);
}

rational contingency::marginal(fila f) const {

    return rational(getrowtotal(f), gettotal());
}

rational contingency::marginal(columna c) const {

    return rational(getcoltotal(c), gettotal());
}

rational contingency::conjunta(fila f, columna c) const {

    return rational(datos[f][c], gettotal());
}

// P(c | f) = P(f y c) / P(f)
rational contingency::condicional(columna c, fila f) const {

    return conjunta(f, c) / marginal(f);
}

// P(f | c) = P(f y c) / P(c)
rational contingency::condicional(fila f, columna c) const {

    return conjunta(f, c) / marginal(c);
}

ostream &operator << (ostream &os, const contingency &t) {

    ios::fmtflags fl = os.flags();

    os << "Tabla de contingencia (N = " << t.gettotal() << ")\n";

    os << "  " << left << setw(16) << "" << right
       << setw(10) << "Exito(X)" << setw(10) << "Fallo(F)" << setw(8) << "Total" << "\n";

    os << "  " << left << setw(16) << "Lectura (L)" << right
       << setw(10) << t.getcell(contingency::lectura, contingency::exito)
       << setw(10) << t.getcell(contingency::lectura, contingency::fallo)
       << setw(8) << t.getrowtotal(contingency::lectura) << "\n";

    os << "  " << left << setw(16) << "Escritura (E)" << right
       << setw(10) << t.getcell(contingency::escritura, contingency::exito)
       << setw(10) << t.getcell(contingency::escritura, contingency::fallo)
       << setw(8) << t.getrowtotal(contingency::escritura) << "\n";

    os << "  " << left << setw(16) << "Total" << right
       << setw(10) << t.getcoltotal(contingency::exito)
       << setw(10) << t.getcoltotal(contingency::fallo)
       << setw(8) << t.gettotal();

    os.flags(fl);

    return os;
}
