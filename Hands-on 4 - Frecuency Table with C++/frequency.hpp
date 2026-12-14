//
//  frequency.hpp
//  Hands-on 4: Frecuency Table with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#ifndef frequency_hpp
#define frequency_hpp

#include <iostream>
#include <ostream>
#include <vector>

using namespace std;

// Una clase (intervalo) de la tabla. Los límites van en décimas (enteros).
class interval {

    int number;
    long long lowt;
    long long hight;
    bool closedhigh;

    int f;
    int cumf;
    double fr;
    double cumfr;
    double pct;

public:

    interval();
    interval(int, long long, long long, bool);
    interval(const interval &);

    bool contains(long long) const;
    void add();
    void setstats(int, int);

    int getnumber() const;
    double getlow() const;
    double gethigh() const;
    bool getclosedhigh() const;
    double getmark() const;

    int getf() const;
    double getfr() const;
    int getcumf() const;
    double getcumfr() const;
    double getpct() const;
};

// La tabla de frecuencias completa
class frequency {

    vector<long long> t;
    int n;
    long long mint;
    long long maxt;
    long long ranget;
    long long widtht;
    int k;
    vector<interval> classes;

    void sturges();
    void build();

public:

    frequency();
    frequency(const vector<double> &);
    frequency(const frequency &);

    int getn() const;
    int getk() const;
    double getmin() const;
    double getmax() const;
    double getrange() const;
    double getwidth() const;
    double getsturges() const;
    const interval &getclass(int) const;
};

ostream &operator << (ostream &, const interval &);
ostream &operator << (ostream &, const frequency &);

#endif
