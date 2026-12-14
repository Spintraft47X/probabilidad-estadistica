//
//  regression.hpp
//  Hands-on 3: SLR with C++ (Caso Benetton)
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#ifndef regression_hpp
#define regression_hpp

#include <iostream>
#include <ostream>
#include <string>
#include <vector>

using namespace std;

class regression {

    vector<double> x;
    vector<double> y;
    int n;

    double sumx;
    double sumy;
    double sumx2;
    double sumxy;

    double delta;
    double delta0;
    double delta1;

    double b0;
    double b1;

    void sums();
    void solve();

public:

    regression();
    regression(const vector<double> &, const vector<double> &);
    regression(const regression &);

    double predict(double) const;

    // Imprime la ecuación con los nombres de variable que se pidan
    void print(ostream &, const string &, const string &) const;

    const vector<double> &getx() const;
    const vector<double> &gety() const;
    int getn() const;

    double getsumx() const;
    double getsumy() const;
    double getsumx2() const;
    double getsumxy() const;

    double getdelta() const;
    double getdelta0() const;
    double getdelta1() const;

    double getb0() const;
    double getb1() const;
};

ostream &operator << (ostream &, const regression &);

#endif
