//
//  hands_on_5.cpp
//  Hands-on 5: Probability Computation with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//
//  Compilar: g++ -std=c++17 hands_on_5.cpp -o programa
//

#include <cassert>
#include <iomanip>
#include <iostream>
#include <ostream>
#include <string>

using namespace std;

// ======== rational.hpp ========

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

// ======== contingency.hpp ========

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

// ======== rational.cpp ========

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

// ======== contingency.cpp ========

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

// ======== main.cpp ========

// Imprime la fracción exacta y el porcentaje con 2 decimales
void printpct(const rational &p) {

    ios::fmtflags f = cout.flags();
    streamsize pr = cout.precision();

    cout << p << " = " << fixed << setprecision(2) << double(p) * 100 << " %";

    cout.flags(f);
    cout.precision(pr);
}

void show(int num, const string &name, const rational &p, const string &text) {

    cout << "  " << num << ". " << name << " = ";
    printpct(p);
    cout << "\n     -> " << text << "\n\n";
}

int main() {

    // Servidor de pruebas, N = 200 peticiones
    // Orden: lectura-exito, lectura-fallo, escritura-exito, escritura-fallo
    contingency t(110, 10, 60, 20);

    cout << "Hands-on 5: Probability Computation with C++\n";
    cout << "Alumno: Palacios Bustamante Julio Emiliano\n\n";

    cout << "Probabilidades en el Servidor de Pruebas (N = 200 peticiones)\n\n";
    cout << t << "\n\n";

    cout << "PROBABILIDAD MARGINAL\n";
    show(1, "P(L)", t.marginal(contingency::lectura),
        "El 60% de las peticiones al servidor son de Lectura.");
    show(2, "P(E)", t.marginal(contingency::escritura),
        "El 40% de las peticiones al servidor son de Escritura.");
    show(3, "P(X)", t.marginal(contingency::exito),
        "El 85% de todas las peticiones terminan con Exito.");

    cout << "PROBABILIDAD CONJUNTA\n";
    show(4, "P(L n X)", t.conjunta(contingency::lectura, contingency::exito),
        "El 55% de las peticiones son de Lectura Y tienen Exito.");
    show(5, "P(E n F)", t.conjunta(contingency::escritura, contingency::fallo),
        "El 10% de las peticiones son de Escritura Y fallan.");
    show(6, "P(L n F)", t.conjunta(contingency::lectura, contingency::fallo),
        "Solo el 5% de las peticiones son de Lectura Y fallan.");

    cout << "PROBABILIDAD CONDICIONAL\n";
    show(7, "P(X | L)", t.condicional(contingency::exito, contingency::lectura),
        "Sabiendo que es Lectura (120 casos), 91.67% tiene Exito: leer es muy confiable.");
    show(8, "P(F | E)", t.condicional(contingency::fallo, contingency::escritura),
        "Sabiendo que es Escritura (80 casos), 1 de cada 4 falla (25%).");
    show(9, "P(E | F)", t.condicional(contingency::escritura, contingency::fallo),
        "De los 30 fallos, 66.67% son Escrituras: 2 de cada 3 fallos ocurren en Escritura.");

    cout << "Conclusion: aunque la escritura es solo el 40% del trafico, concentra"
         << " la mayoria de los fallos.\n";
    cout << "P(F | E) = ";
    printpct(t.condicional(contingency::fallo, contingency::escritura));
    cout << " contra P(F | L) = ";
    printpct(t.condicional(contingency::fallo, contingency::lectura));
    cout << ".\nConviene revisar las operaciones de escritura del servidor.\n";

    return 0;
}
