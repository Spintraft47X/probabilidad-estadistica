//
//  frequency.cpp
//  Hands-on 4: Frecuency Table with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//

#include <cassert>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include "frequency.hpp"

// Los datos tienen 1 decimal: se trabaja en décimas
const long long SCALE = 10;

// ---------------------------------------------------------------- interval

interval::interval() {

    number = 0;
    lowt = 0;
    hight = 0;
    closedhigh = false;

    f = 0;
    cumf = 0;
    fr = 0;
    cumfr = 0;
    pct = 0;
}

interval::interval(int num, long long low, long long high, bool closed) {

    assert(high > low);

    number = num;
    lowt = low;
    hight = high;
    closedhigh = closed;

    f = 0;
    cumf = 0;
    fr = 0;
    cumfr = 0;
    pct = 0;
}

interval::interval(const interval &c) {

    number = c.number;
    lowt = c.lowt;
    hight = c.hight;
    closedhigh = c.closedhigh;

    f = c.f;
    cumf = c.cumf;
    fr = c.fr;
    cumfr = c.cumfr;
    pct = c.pct;
}

// El límite inferior se incluye; el superior solo en la última clase
bool interval::contains(long long v) const {

    if (v < lowt) return false;

    if (closedhigh) return v <= hight;

    return v < hight;
}

void interval::add() {

    f++;
}

// Calcula las frecuencias relativas con el acumulado anterior y el total n
void interval::setstats(int before, int total) {

    assert(total > 0);

    cumf = before + f;
    fr = double(f) / total;
    cumfr = double(cumf) / total;
    pct = fr * 100.0;
}

int interval::getnumber() const {

    return number;
}

double interval::getlow() const {

    return lowt / double(SCALE);
}

double interval::gethigh() const {

    return hight / double(SCALE);
}

bool interval::getclosedhigh() const {

    return closedhigh;
}

double interval::getmark() const {

    return (getlow() + gethigh()) / 2.0;
}

int interval::getf() const {

    return f;
}

double interval::getfr() const {

    return fr;
}

int interval::getcumf() const {

    return cumf;
}

double interval::getcumfr() const {

    return cumfr;
}

double interval::getpct() const {

    return pct;
}

// Imprime una fila de la tabla
ostream &operator << (ostream &os, const interval &c) {

    ios::fmtflags fl = os.flags();
    streamsize p = os.precision();

    // Los límites se arman primero como texto
    ostringstream lim;
    lim << fixed << setprecision(1);
    lim << "[" << c.getlow() << ", " << c.gethigh() << (c.getclosedhigh() ? "]" : ")");

    os << left << setw(7) << c.getnumber()
       << setw(18) << lim.str()
       << right << setw(12) << c.getf()
       << fixed << setprecision(2) << setw(10) << c.getmark()
       << setprecision(4) << setw(11) << c.getfr()
       << setw(12) << c.getcumf()
       << setw(14) << c.getcumfr()
       << setprecision(2) << setw(11) << c.getpct() << "%";

    os.flags(fl);
    os.precision(p);

    return os;
}

// --------------------------------------------------------------- frequency

frequency::frequency() {

    n = 0;
    mint = 0;
    maxt = 0;
    ranget = 0;
    widtht = 0;
    k = 0;
}

frequency::frequency(const vector<double> &data) {

    assert(!data.empty());

    n = (int)data.size();

    // Datos en décimas (enteros)
    for (int i = 0; i < n; i++)
        t.push_back(llround(data[i] * SCALE));

    mint = t[0];
    maxt = t[0];

    for (int i = 1; i < n; i++) {

        if (t[i] < mint) mint = t[i];
        if (t[i] > maxt) maxt = t[i];
    }

    ranget = maxt - mint;

    assert(ranget > 0);

    sturges();
    build();
}

frequency::frequency(const frequency &o) {

    t = o.t;
    n = o.n;
    mint = o.mint;
    maxt = o.maxt;
    ranget = o.ranget;
    widtht = o.widtht;
    k = o.k;

    for (int i = 0; i < k; i++)
        classes.push_back(o.classes[i]);
}

// Regla de Sturges y amplitud (rango / k redondeado hacia arriba)
void frequency::sturges() {

    k = (int)ceil(getsturges());
    widtht = (ranget + k - 1) / k;
}

// Crea las clases, cuenta los datos y calcula las frecuencias
void frequency::build() {

    int before = 0;

    classes.clear();

    for (int i = 0; i < k; i++) {

        long long low = mint + i * widtht;
        interval c(i + 1, low, low + widtht, i == k - 1);

        for (int j = 0; j < n; j++)
            if (c.contains(t[j])) c.add();

        c.setstats(before, n);
        before = c.getcumf();

        classes.push_back(c);
    }
}

int frequency::getn() const {

    return n;
}

int frequency::getk() const {

    return k;
}

double frequency::getmin() const {

    return mint / double(SCALE);
}

double frequency::getmax() const {

    return maxt / double(SCALE);
}

double frequency::getrange() const {

    return ranget / double(SCALE);
}

double frequency::getwidth() const {

    return widtht / double(SCALE);
}

// Valor sin redondear de 1 + 3.322 * log10(n)
double frequency::getsturges() const {

    assert(n > 0);

    return 1.0 + 3.322 * log10(double(n));
}

const interval &frequency::getclass(int i) const {

    assert(i >= 0 and i < k);

    return classes[i];
}

// Imprime la tabla completa con encabezado y fila de total
ostream &operator << (ostream &os, const frequency &q) {

    ios::fmtflags fl = os.flags();
    streamsize p = os.precision();

    int sumf = 0;
    double sumfr = 0;
    double sumpct = 0;

    os << left << setw(7) << "Clase"
       << setw(18) << "Limites"
       << right << setw(12) << "Frec.abs"
       << setw(10) << "Marca"
       << setw(11) << "Frec.rel"
       << setw(12) << "Frec.acum"
       << setw(14) << "Frec.rel.ac"
       << setw(12) << "Porcentaje" << "\n";
    os << string(96, '-') << "\n";

    for (int i = 0; i < q.getk(); i++) {

        os << q.getclass(i) << "\n";

        sumf += q.getclass(i).getf();
        sumfr += q.getclass(i).getfr();
        sumpct += q.getclass(i).getpct();
    }

    os << string(96, '-') << "\n";

    os << left << setw(7) << "Total"
       << setw(18) << ""
       << right << setw(12) << sumf
       << setw(10) << ""
       << fixed << setprecision(4) << setw(11) << sumfr
       << setw(12) << ""
       << setw(14) << ""
       << setprecision(2) << setw(11) << sumpct << "%";

    os.flags(fl);
    os.precision(p);

    return os;
}
