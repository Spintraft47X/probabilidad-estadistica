//
//  regression.cpp
//  Hands-on 3: SLR with C++ (Caso Benetton)
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#include <cassert>
#include <iomanip>
#include "regression.hpp"

regression::regression() {

    n = 0;

    sumx = 0;
    sumy = 0;
    sumx2 = 0;
    sumxy = 0;

    delta = 0;
    delta0 = 0;
    delta1 = 0;

    b0 = 0;
    b1 = 0;
}

regression::regression(const vector<double> &vx, const vector<double> &vy) {

    assert(vx.size() == vy.size());
    assert(vx.size() >= 2);

    x = vx;
    y = vy;
    n = (int)x.size();

    sums();

    assert(delta != 0);

    solve();
}

regression::regression(const regression &r) {

    x = r.x;
    y = r.y;
    n = r.n;

    sumx = r.sumx;
    sumy = r.sumy;
    sumx2 = r.sumx2;
    sumxy = r.sumxy;

    delta = r.delta;
    delta0 = r.delta0;
    delta1 = r.delta1;

    b0 = r.b0;
    b1 = r.b1;
}

// Calcula las sumatorias y el determinante principal
void regression::sums() {

    sumx = 0;
    sumy = 0;
    sumx2 = 0;
    sumxy = 0;

    for (int i = 0; i < n; i++) {

        sumx += x[i];
        sumy += y[i];
        sumx2 += x[i] * x[i];
        sumxy += x[i] * y[i];
    }

    delta = n * sumx2 - sumx * sumx;
}

// Regla de Cramer: resuelve el sistema de dos ecuaciones
void regression::solve() {

    delta0 = sumy * sumx2 - sumx * sumxy;
    delta1 = n * sumxy - sumx * sumy;

    b0 = delta0 / delta;
    b1 = delta1 / delta;
}

double regression::predict(double v) const {

    return b0 + b1 * v;
}

void regression::print(ostream &os, const string &yname, const string &xname) const {

    // Se guarda el formato para dejarlo como estaba
    ios::fmtflags f = os.flags();
    streamsize p = os.precision();

    os << fixed << setprecision(4);
    os << yname << " = " << b0 << " + " << b1 << " * " << xname;

    os.flags(f);
    os.precision(p);
}

const vector<double> &regression::getx() const {

    return x;
}

const vector<double> &regression::gety() const {

    return y;
}

int regression::getn() const {

    return n;
}

double regression::getsumx() const {

    return sumx;
}

double regression::getsumy() const {

    return sumy;
}

double regression::getsumx2() const {

    return sumx2;
}

double regression::getsumxy() const {

    return sumxy;
}

double regression::getdelta() const {

    return delta;
}

double regression::getdelta0() const {

    return delta0;
}

double regression::getdelta1() const {

    return delta1;
}

double regression::getb0() const {

    return b0;
}

double regression::getb1() const {

    return b1;
}

ostream &operator << (ostream &os, const regression &r) {

    r.print(os, "y", "x");

    return os;
}
