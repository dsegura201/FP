/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3
//
/*
    Programa que calcula tres expresiones matemáticas (a, b y c) a partir de 
    los valores introducidos de x, y y h.

    Expresiones:
    - a = (1 + x^2 / y) / (x^3 / (1 + y))
    - b = (1 + (1/3)·sin(h) - (1/7)·cos(h)) / (2·h)
    - c = sqrt(1 + (exp(x)/x^2)^2)

    Entradas: x, y, h (reales).
    Salidas:  valores de a, b y c.
*/
/***************************************************************************/

#include <iostream>
#include <cmath> // para pow, sin, cos, exp, sqrt
using namespace std;

int main() {
	
	// ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    
    double x, y, h;

    // ------------------------------
    // Entrada de datos
    // ------------------------------
    cout << "Introduzca el valor de las" 
		 << " 3 variables para realizar varias operaciones:";
    cout << endl;
	cout << "Introduce x: ";
    cin >> x;
    cout << "Introduce y: ";
    cin >> y;
    cout << "Introduce h: ";
    cin >> h;
    cout << endl;

    // ------------------------------
    // Cálculo de las expresiones
    // ------------------------------

    // a) 
    double a = (1 + pow(x, 2) / y) / (pow(x, 3) / (1 + y));

    // b) 
    double b = (1 + (1.0/3.0) * sin(h) - (1.0/7.0) * cos(h)) / (2 * h);

    // c) 
    double c = sqrt(1 + pow(exp(x) / pow(x, 2), 2));

    // ------------------------------
    // Resultados
    // ------------------------------
    cout << "a) (1 + x^2 / y) / (x^3 / (1 + y)) = " << a << endl;
    cout << "b) (1 + (1 / 3) * sin(h) - (1 / 7) * cos(h)) / (2 * h) = " 
		 << b << endl;
    cout << "c) sqrt(1 + (exp(x) / x^2)^2) = " << c << endl;

    return 0;
}
