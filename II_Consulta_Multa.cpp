/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
	Programa que calcula la velocidad imputada a un vehículo a partir de la
	velocidad captada por un radar fijo o móvil.
	
	A partir de la velocidad imputada, determina la sanción correspondiente
	en una autovía (límite 120 km/h), según la tabla de sanciones DGT.
	
	Entradas:
	- Velocidad captada (real)
	- Tipo de radar: F (fijo) o M (móvil)
	
	Salidas:
	- Velocidad imputada
	- Número de puntos detraídos y multa en euros, si procede
*/
/***************************************************************************/

#include <iostream>
#include <cctype>  // para toupper()

using namespace std;

int main() {

    const double UMBRAL_VELOCIDAD = 100.0;

    const double ERROR_FIJO_BAJA  = 5.0;  	 
    const double ERROR_MOVIL_BAJA = 7.0;  	 

    const double ERROR_FIJO_ALTA  = 0.05; 	// 5%
    const double ERROR_MOVIL_ALTA = 0.07; 	// 7%

    const double LIMITE_MINIMO_VELOCIDAD = 10.0;  

    // ---------------------------------------------------------------------
    // Constantes para las sanciones
    // ---------------------------------------------------------------------
    
	const double LIMITE_VELOCIDAD = 120.0;    
    const double LIMITE_1 = 150.0;
    const double LIMITE_2 = 170.0;
    const double LIMITE_3 = 180.0;
    const double LIMITE_4 = 190.0;
    
    // Multas  
	const int MULTA_1 = 100;
	const int MULTA_2 = 350;
	const int MULTA_3 = 475;
	const int MULTA_4 = 600;
	const int MULTA_5 = 750;
	
	// Puntos
	const int PUNTOS_1 = 0;
	const int PUNTOS_2 = 2;
	const int PUNTOS_3 = 4;
	const int PUNTOS_4 = 6;
	const int PUNTOS_5 = 6;

    double velocidad_captada;
    char tipo_radar;
    double velocidad_imputada;
    int puntos = 0;
    int multa = 0;

    bool velocidad_captada_ok = false;
    bool tipo_radar_ok = false;

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introduce la velocidad captada (km/h): ";
    cin >> velocidad_captada;

    velocidad_captada_ok = (velocidad_captada >= LIMITE_MINIMO_VELOCIDAD);

    if (velocidad_captada_ok) {
        
		cout << "Introduce el tipo de radar (F = fijo, M = movil): ";
        cin >> tipo_radar;
        tipo_radar = toupper(tipo_radar);

        if (tipo_radar == 'F' || tipo_radar == 'M') {
            tipo_radar_ok = true;
        }
    }

    bool todo_ok = (velocidad_captada_ok && tipo_radar_ok);
    
    cout << endl;

    // ---------------------------------------------------------------------
    // Cálculos: 
    // ---------------------------------------------------------------------
    
	if (todo_ok) {
        if (tipo_radar == 'F') {
            if (velocidad_captada <= UMBRAL_VELOCIDAD) {
                velocidad_imputada = velocidad_captada - ERROR_FIJO_BAJA;
            } 
			else {
                velocidad_imputada = velocidad_captada - 
                                     (velocidad_captada * ERROR_FIJO_ALTA);
            }
        } 
        else { // tipo_radar == 'M'
            if (velocidad_captada <= UMBRAL_VELOCIDAD) {
                velocidad_imputada = velocidad_captada - ERROR_MOVIL_BAJA;
            } 
			else {
                velocidad_imputada = velocidad_captada - 
                                     (velocidad_captada * ERROR_MOVIL_ALTA);
            }
        }

        cout << "Velocidad imputada: " << velocidad_imputada << " km/h" << endl;

        // Determinar sanción  
		if (velocidad_imputada > LIMITE_VELOCIDAD 
			&& velocidad_imputada <= LIMITE_1) {
            puntos = PUNTOS_1;
            multa = MULTA_1;
        }
        else if (velocidad_imputada > LIMITE_1 
			&& velocidad_imputada <= LIMITE_2) {
            puntos = PUNTOS_2;
            multa = MULTA_2;
        }
        else if (velocidad_imputada > LIMITE_2 
			&& velocidad_imputada <= LIMITE_3) {
            puntos = PUNTOS_3;
            multa = MULTA_3;
        }
        else if (velocidad_imputada > LIMITE_3 
			&& velocidad_imputada <= LIMITE_4) {
            puntos = PUNTOS_4;
            multa = MULTA_4;
        }
        else if (velocidad_imputada > LIMITE_4) {
            puntos = PUNTOS_5;
            multa = MULTA_5;
        }

        // -----------------------------------------------------------------
        // Salida 
        // -----------------------------------------------------------------
        
		if (puntos == 0 && multa == 0) {
            cout << "No hay sancion (velocidad dentro del limite).";
        } 
		else {
            cout << "Sancion: -" << puntos << " puntos, multa de " 
                 << multa << " euros.";
        }
    }
    else if (!velocidad_captada_ok) {
        cout << "Error: velocidad captada inferior a " 
             << LIMITE_MINIMO_VELOCIDAD << " km/h.";
    }
    else {
        cout << "Error: tipo de radar no valido.";
    }

    return 0;
}
