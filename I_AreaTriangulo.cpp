/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
    Programa que calcula el área de un triángulo a partir de dos lados
    y el ángulo que éstos forman entre sí (en grados).

    Fórmula usada:
        A = (1/2) * a * b * sin(alfa)
    donde "alfa" es el ángulo entre a y b, y debe pasarse a radianes.

    Entradas:
      - Lado a (cm)
      - Lado b (cm)
      - Ángulo entre ellos (grados)

    Salidas:
      - Área del triángulo (cm2)
*/
/***************************************************************************/

#include <iostream>  // Inclusión de recursos de E/S
#include <cmath>     // Inclusión de funciones matemáticas (sin, M_PI)

using namespace std;

int main() {

	// ---------------------------------------------------------------------
    // Declaración de constantes
    // ---------------------------------------------------------------------
    
	const double PI = 6 * asin(0.5);     
    const double GRADOS_A_RADIANES = PI / 180.0;  // Conversión fija
    
    // ---------------------------------------------------------------------
    // Declaración de variables
    // ---------------------------------------------------------------------
    
	double a, b;            // Lados del triángulo (en cm)
    double anguloGrados;    // Ángulo entre los lados (en grados)
    double anguloRadianes;  // Ángulo convertido a radianes
    double area;            // Resultado

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Ingrese el valor del lado a (cm): ";
    cin >> a;

    cout << "Ingrese el valor del lado b (cm): ";
    cin >> b;

    cout << "Ingrese el valor del angulo entre a y b (en grados): ";
    cin >> anguloGrados;

    // Conversión de grados a radianes
    anguloRadianes = anguloGrados * GRADOS_A_RADIANES;

    // Cálculo del área usando la fórmula
    area = 0.5 * a * b * sin(anguloRadianes);

    // ---------------------------------------------------------------------
    // Salida de resultados
    // ---------------------------------------------------------------------
    
    cout << endl;
	cout << "El area del triangulo es: " << area << " cm2";

    return 0;
}
