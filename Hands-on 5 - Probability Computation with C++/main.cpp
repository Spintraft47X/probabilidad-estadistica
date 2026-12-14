//
//  main.cpp
//  Hands-on 5: Probability Computation with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//
//  Compilar: g++ -std=c++17 *.cpp -o programa
//

#include <iostream>
#include <iomanip>
#include <string>
#include "contingency.hpp"

using namespace std;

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
