//
//  main.cpp
//  Hands-on 4: Frecuency Table with C++
//
//  Probabilidad y Estadística
//  Palacios Bustamante Julio Emiliano
//
//  Compilar: g++ -std=c++17 *.cpp -o programa
//
//  Nota: 25/32 = 0.78125 es un empate exacto; se imprime 0.7812 en OneCompiler
//  (Linux) y podría salir 0.7813 con compiladores antiguos de Windows.
//
//  Fuente de los datos (dataset real):
//  Henderson, H. y Velleman, P. (1981). "Building multiple regression
//  models interactively". Biometrics, 37, 391-411. Datos de la revista
//  Motor Trend US, 1974. Incluido en R como datasets::mtcars, columna mpg.
//  CSV: https://vincentarelbundock.github.io/Rdatasets/csv/datasets/mtcars.csv
//

#include <iostream>
#include <iomanip>
#include <vector>
#include "frequency.hpp"

using namespace std;

void printdata(const vector<double> &data) {

    cout << fixed << setprecision(1);

    for (int i = 0; i < (int)data.size(); i++) {

        cout << setw(7) << data[i];

        if ((i + 1) % 10 == 0 or i + 1 == (int)data.size()) cout << "\n";
    }
}

void printsummary(const frequency &q) {

    cout << fixed << setprecision(1);
    cout << "n = " << q.getn() << "\n";
    cout << "Minimo = " << q.getmin() << "\n";
    cout << "Maximo = " << q.getmax() << "\n";
    cout << "Rango = " << q.getrange() << "\n";

    cout << setprecision(4);
    cout << "Sturges: k = ceil(1 + 3.322 * log10(" << q.getn() << ")) = " << q.getk()
         << "  (1 + 3.322 * log10(n) = " << q.getsturges() << ")\n";

    cout << setprecision(1);
    cout << "Amplitud = ceil(rango / k) = " << q.getwidth() << "\n";
}

int main() {

    // mtcars$mpg: millas por galón de 32 automóviles (Motor Trend, 1974),
    // en el orden original del dataset
    vector<double> data = {
        21.0, 21.0, 22.8, 21.4, 18.7, 18.1, 14.3, 24.4, 22.8, 19.2,
        17.8, 16.4, 17.3, 15.2, 10.4, 10.4, 14.7, 32.4, 30.4, 33.9,
        21.5, 15.5, 15.2, 13.3, 19.2, 27.3, 26.0, 30.4, 15.8, 19.7,
        15.0, 21.4};

    cout << "Hands-on 4: Frecuency Table with C++ (Tabla de Frecuencia Extendida)\n";
    cout << "Alumno: Palacios Bustamante Julio Emiliano\n\n";

    cout << "Datos: rendimiento de combustible (mpg) de 32 autos, dataset mtcars\n";
    cout << "Fuente: Motor Trend US (1974); Henderson y Velleman (1981)\n";

    printdata(data);

    frequency table(data);

    cout << "\n== Resumen ==\n";
    printsummary(table);

    cout << "\n== Tabla de frecuencias ==\n";
    cout << table << endl;

    return 0;
}
