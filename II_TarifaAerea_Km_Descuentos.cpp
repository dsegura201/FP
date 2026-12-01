/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
	Programa que calcula el precio final de un billete aéreo aplicando:

		1. Una tarifa base fija de 150 euros para todos los destinos.
		2. Un suplemento de 0,10 € por kilómetro a partir de los 300 km.
		3. Descuentos acumulables en función de:
			- La distancia total: 2% de descuento si el trayecto es > 1000 km.
			- Los puntos de fidelización:
			· 3% de descuento si los puntos > 200.
			· 4% de descuento si los puntos > 400.
	
	Entradas:
		- Distancia en kilómetros.
		- Puntos de fidelización.
	
	Salidas:
		- Precio final del billete tras aplicar suplementos y descuentos.
		- Mensajes de error si los datos de entrada no son válidos.
*/
/***************************************************************************/

#include <iostream>

using namespace std;

int main() {

    
	const double TARIFA_BASE = 150.0;   // Precio base FIJO 
    const double COSTE_KM = 0.10;       // Coste adicional por km extra  
    
	// Umbral a partir del cual se cobra coste extra
	const double LIMITE_KM = 300.0;     

	// A partir de aquí, 2% de descuento
    const double UMBRAL_DESCUENTO_DISTANCIA = 1000.0;   

    const int MIN_PUNTOS = 200;    
    const int MAX_PUNTOS = 400;    

    const double DESCUENTO_DISTANCIA   = 0.02; 		// 2%
    const double DESCUENTO_PUNTOS_MIN  = 0.03; 		// 3%
    const double DESCUENTO_PUNTOS_MAX  = 0.04; 		// 4%

	double km;               		// Distancia al destino
    int puntos;              		// Puntos de fidelización del cliente
    double precio_final;     		// Precio total tras cálculos
    double descuento_total = 0.0; 	// Porcentaje total de descuento acumulado

    bool distancia_ok;       		// Validez de la distancia
    bool puntos_ok = false;  		// Validez de los puntos
    bool todo_ok;           		// Control global  

    // ---------------------------------------------------------------------
    // Entrada de datos  
    // ---------------------------------------------------------------------
    
	cout << "Introduce la distancia en kilometros: ";
    cin >> km;

	// Comprobaciones
    distancia_ok = (km >= 0); 	// La distancia debe ser no negativa
	if (distancia_ok) {
        cout << "Introduce el numero de puntos de fidelizacion: ";
        cin >> puntos;
        if (puntos >= 0) {
            puntos_ok = true; 
        }
    }
    
    cout << endl;

    // Comprobación global de las entradas
    todo_ok = (distancia_ok && puntos_ok);

    // Cálculos principales 
    if (todo_ok) {

        // Precio base según la distancia 
        if (km < LIMITE_KM) {
            
			// Si está por debajo del umbral, se paga solo la tarifa base
            precio_final = TARIFA_BASE;
        } 
		else {
        	
            // Si está por encima, se suma coste por cada km extra
            precio_final = TARIFA_BASE + (km - LIMITE_KM) * COSTE_KM;
        }

        // Descuento por distancia 
        if (km > UMBRAL_DESCUENTO_DISTANCIA) {
            descuento_total += DESCUENTO_DISTANCIA;
        }

        // Descuento por puntos de fidelización 
        if (puntos > MAX_PUNTOS) {
            descuento_total += DESCUENTO_PUNTOS_MAX;
        } 
		else if (puntos > MIN_PUNTOS) {
            descuento_total += DESCUENTO_PUNTOS_MIN;
        }

        // Aplicar descuentos acumulados 
        precio_final = precio_final * (1 - descuento_total);

        // Salida final si todo es correcto
        cout << "El precio final del billete con descuentos es: "
             << precio_final << " euros.";
    }
    
	else if (!distancia_ok) {
        cout << "La distancia introducida no es valida!";
    } 
	
	else {
        cout << "Los puntos introducidos no son validos!";
    }

    return 0;
}
