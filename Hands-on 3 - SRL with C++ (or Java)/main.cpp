//
//  main.cpp
//  Hands-on 3: SLR with C++ (Caso Benetton)
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//
//  Compilar: g++ -std=c++17 *.cpp -o programa
//

#include <iostream>
#include <iomanip>
#include <vector>
#include "regression.hpp"

using namespace std;

// Menor valor de un vector
double minof(const vector<double> &v) {

    double m = v[0];

    for (int i = 1; i < (int)v.size(); i++)
        if (v[i] < m) m = v[i];

    return m;
}

// Mayor valor de un vector
double maxof(const vector<double> &v) {

    double m = v[0];

    for (int i = 1; i < (int)v.size(); i++)
        if (v[i] > m) m = v[i];

    return m;
}

void printdata(const regression &r) {

    cout << "== Datos (millones de euros) ==\n";
    cout << setw(4) << "i" << setw(14) << "Advertising" << setw(10) << "Sales" << "\n";

    for (int i = 0; i < r.getn(); i++)
        cout << setw(4) << i + 1 << setw(14) << r.getx()[i] << setw(10) << r.gety()[i] << "\n";
}

void printsums(const regression &r) {

    cout << "== Tabla de sumatorias ==\n";
    cout << setw(4) << "i" << setw(12) << "x" << setw(12) << "y"
         << setw(14) << "x^2" << setw(14) << "xy" << "\n";

    for (int i = 0; i < r.getn(); i++) {

        double xi = r.getx()[i];
        double yi = r.gety()[i];

        cout << setw(4) << i + 1 << setw(12) << xi << setw(12) << yi
             << setw(14) << xi * xi << setw(14) << xi * yi << "\n";
    }

    cout << setw(4) << "Sum" << setw(12) << r.getsumx() << setw(12) << r.getsumy()
         << setw(14) << r.getsumx2() << setw(14) << r.getsumxy() << "\n";
}

void printcramer(const regression &r) {

    cout << "== Regla de Cramer ==\n";
    cout << "n = " << r.getn() << "\n";
    cout << "delta  = n*Sx2 - (Sx)^2 = " << r.getdelta() << "\n";
    cout << "delta0 = Sy*Sx2 - Sx*Sxy = " << r.getdelta0() << "\n";
    cout << "delta1 = n*Sxy - Sx*Sy = " << r.getdelta1() << "\n";
}

void printpredictions(const regression &r) {

    double values[5] = {20, 40, 45, 60, 65};

    double lo = minof(r.getx());
    double hi = maxof(r.getx());

    cout << "== Predicciones ==\n";

    for (int i = 0; i < 5; i++) {

        cout << fixed << setprecision(1);
        cout << "Advertising = " << setw(5) << values[i];

        cout << setprecision(4);
        cout << "  ->  Sales = " << setw(10) << r.predict(values[i]);

        if (values[i] < lo or values[i] > hi) cout << "  (extrapolacion)";

        cout << "\n";
    }
}

int main() {

    // Datos del caso Benetton (millones de euros)
    vector<double> x = {23, 26, 30, 34, 43, 48, 52, 57, 58};
    vector<double> y = {651, 762, 856, 1063, 1190, 1298, 1421, 1440, 1518};

    regression model(x, y);

    cout << "Hands-on 3: SLR with C++ (Caso Benetton)\n";
    cout << "Alumno: Palacios Bustamante Julio Emiliano\n\n";

    cout << fixed << setprecision(1);

    printdata(model);
    cout << "\n";

    printsums(model);
    cout << "\n";

    printcramer(model);
    cout << "\n";

    cout << setprecision(4);
    cout << "== Coeficientes ==\n";
    cout << "B0 = delta0 / delta = " << model.getb0() << "\n";
    cout << "B1 = delta1 / delta = " << model.getb1() << "\n\n";

    cout << "== Ecuacion de regresion ==\n";
    model.print(cout, "Sales", "Advertising");
    cout << "\n\n";

    printpredictions(model);

    return 0;
}
