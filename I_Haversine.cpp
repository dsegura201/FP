/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3 
//
/*
    Programa que calcula la distancia entre dos puntos en la Tierra 
    a partir de sus coordenadas GPS (latitud, longitud y altura).

    Primero se calcula la distancia sobre el plano (ignorando la altura)
    utilizando la fórmula del Haversine:

    	-> a = 
		sin^2((lat2 - lat1)/2) + cos(lat1) * cos(lat2) * sin^2((lon2 - lon1)/2)
    	-> c = 2 * asin(min(1, sqrt(a)))
    	-> dp = R * c, donde R es el radio medio de la Tierra.

    Después se calcula la distancia real considerando la diferencia
    de alturas entre ambos puntos, aplicando Pitágoras:
	
		-> dr = sqrt(dp^2 + (altura2 - altura1)^2)

    Notas:
    - Las latitudes y longitudes se leen en grados y se convierten a radianes.
    - El resultado final se muestra en kilómetros.

    Entradas: latitud, longitud (en grados) y altura (en metros) de dos puntos.
    Salidas:  distancia sobre el plano (km) y distancia real (km).
*/
/***************************************************************************/

#include <iostream>   	// Inclusión de los recursos de E/S
#include <cmath>      	// Inclusión de los recursos matemáticos
#include <algorithm>  	// Para min
#include <iomanip>   // para setprecision

using namespace std;

int main() {
	
    cout.setf(ios::fixed);       // notación fija  
    cout.setf(ios::showpoint);   // mostrar punto decimal
    
	// ---------------------------------------------------------------------
    // Constantes
    // ---------------------------------------------------------------------
    const double PI = 6 * asin(0.5);
	const double GRADOS_TO_RADIANES = PI / 180.0; 
	
	// Longitud media del radio terrestre en metros
    const double RADIO_TIERRA = 6372797.560856;

    // Factor de conversión
    const double M_TO_KM = 1000.0;

    // ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    double latitud_p1, longitud_p1, latitud_p2, longitud_p2;
	double altura_p1, altura_p2;

	// ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------

	// Entrada del primer punto
    cout << "Ingrese la latitud del primer punto: ";
    cin >> latitud_p1;
    cout << "Ingrese la longitud del primer punto: ";
    cin >> longitud_p1;
    cout << "Ingrese la altura del primer punto (en metros): ";
    cin >> altura_p1;
    cout << endl;
    
    // Entrada del segundo punto
    cout << "Ingrese la latitud del segundo punto: ";
    cin >> latitud_p2;
    cout << "Ingrese la longitud del segundo punto: ";
    cin >> longitud_p2;
    cout << "Ingrese la altura del segundo punto (en metros): ";
    cin >> altura_p2;
    cout << endl;

    // Pasar de grados a radianes
    latitud_p1 *= GRADOS_TO_RADIANES;
    longitud_p1 *= GRADOS_TO_RADIANES;
    latitud_p2 *= GRADOS_TO_RADIANES;
    longitud_p2 *= GRADOS_TO_RADIANES;

    // ---------------------------------------------------------------------
    // Cálculos usando la fórmula de Haversine
    // ---------------------------------------------------------------------
    double a = pow(sin((latitud_p2 - latitud_p1) / 2), 2) +
               cos(latitud_p1) * cos(latitud_p2) *
               pow(sin((longitud_p2 - longitud_p1) / 2), 2);
    double c = 2 * asin(min(1.0, sqrt(a)));
	
	// Distancia en el plano (ignorando altura)
    double distancia_plano = RADIO_TIERRA * c;

    // ---------------------------------------------------------------------
    // Cálculo de la distancia real (considerando alturas)
    // ---------------------------------------------------------------------
    double dif_altura = abs(altura_p2 - altura_p1);
    double distancia_real = sqrt(pow(distancia_plano, 2) + pow(dif_altura, 2));
	
	// Convertir a kilómetros
    distancia_plano /= M_TO_KM; 
    distancia_real /= M_TO_KM;  

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
   
    cout << "Distancia en el plano: " << setprecision(4) 
		 << distancia_plano << " km" << endl;
    cout << "Distancia en el real: " << setprecision(4) 
		 << distancia_real << " km" << endl;

    return 0;
}
