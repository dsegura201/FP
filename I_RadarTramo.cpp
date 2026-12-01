/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3
//
/*
    Programa que calcula el tiempo total empleado en recorrer tres tramos 
    de una ruta, conociendo las distancias y velocidades de cada tramo.

    Entradas: (no hay entrada por teclado, los valores están fijos).
    Salidas:  tiempo total en segundos y tiempo total en minutos + segundos.
*/
/***************************************************************************/

#include <iostream>
#include <cmath>     // para fmod
#include <iomanip>   // para setprecision

using namespace std;

int main() {
	
    cout.setf(ios::fixed);       // notación fija  
    cout.setf(ios::showpoint);   // mostrar punto decimal
    
    // Constantes de conversión
    const int HOUR_TO_SECONDS = 3600;
    const int MINUTE_TO_SECONDS = 60;
    
    // Distancias en km
    const double DIST1 = 5.3, DIST2 = 8.1, DIST3 = 6.4;
    
    // Velocidades en km/h
    const double V1 = 80, V2 = 100, V3 = 80;
    
    // Cálculo de tiempos parciales
    double tiempo_1 = (DIST1 / V1) * HOUR_TO_SECONDS;
    double tiempo_2 = (DIST2 / V2) * HOUR_TO_SECONDS;
    double tiempo_3 = (DIST3 / V3) * HOUR_TO_SECONDS;
    
    // Tiempo total en segundos
    double tiempo_total = tiempo_1 + tiempo_2 + tiempo_3;
    
    // Conversión a minutos + segundos (con decimales)
    int minutos = static_cast<int>(tiempo_total / MINUTE_TO_SECONDS);
    double segundos = 
				    fmod(tiempo_total, static_cast<double>(MINUTE_TO_SECONDS));
    
    // Mostrar resultados
    cout << "Tiempo umbral en segundos: " << setprecision(3) 
		 << tiempo_total << " s" << endl;
    cout << "Tiempo umbral en minutos y segundos: "
         << minutos << " min " << setprecision(3) << segundos << " s" << endl;
    
    return 0;
}
