/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
	Programa que valida una cadena que representa una hora en formato 24 horas.

	Formato esperado:
		- Cadena de 5 caracteres.
		- Los dos primeros: horas (00–23).
		- El tercero: carácter ':'.
		- Los dos últimos: minutos (00–59).
*/
/***************************************************************************/

#include <iostream>
#include <cctype>   // para isdigit()

using namespace std;

int main() {
	
    string cadena;  // Cadena que contendrá la hora introducida
	
    // ---------------------------------------------------------------------
    // Constantes 
    // ---------------------------------------------------------------------
	
	const int LONG_HORAS     = 2;   // "HH"
	const int LONG_SEPARADOR = 1;   // ":"
	const int LONG_MINUTOS   = 2;   // "MM"
	const int LONG_TOTAL     = LONG_HORAS + LONG_SEPARADOR + LONG_MINUTOS; 
	
	// Posiciones
	const int POS_HORAS      = 0;
	const int POS_SEPARADOR  = POS_HORAS + LONG_HORAS;         
	const int POS_MINUTOS    = POS_SEPARADOR + LONG_SEPARADOR;  
	
	const char SEPARADOR = ':';  // carácter separador 
	
    // ---------------------------------------------------------------------
    // Rango válido para horas y minutos
    // ---------------------------------------------------------------------
	
	const int HORA_MIN    = 0;
	const int HORA_MAX    = 23;   // 00–23
	const int MINUTO_MIN  = 0;
	const int MINUTO_MAX  = 59;   // 00–59
	
    // ---------------------------------------------------------------------
    // Variables auxiliares para la validación
    // ---------------------------------------------------------------------
	
	bool longitud_ok       = false;
	bool digitos_ok        = false;
	bool horas_ok          = false;
	bool minutos_ok        = false;
	bool separador_ok      = false;
	bool hora_valida       = false;

	bool horas_digitos_ok   = false;
	bool minutos_digitos_ok = false;

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
	
	cout << "Introducir una hora (formato 24 horas, ej: 07:12): ";
	cin >> cadena;

    // Validar la longitud
	longitud_ok = (cadena.length() == LONG_TOTAL);
	
    // Validar dígitos solo si la longitud es correcta
	if (longitud_ok) {
		
		// Comprobar si las posiciones de horas y minutos son dígitos
		horas_digitos_ok 	= isdigit(cadena.at(POS_HORAS)) 
						   	&& isdigit(cadena.at(POS_HORAS + 1));
		
		minutos_digitos_ok 	= isdigit(cadena.at(POS_MINUTOS)) 
						   	&& isdigit(cadena.at(POS_MINUTOS + 1));
		
		digitos_ok = horas_digitos_ok && minutos_digitos_ok;
		
        // Comprobar rangos 
		if (digitos_ok) {
			
			int horas_int 	= stoi(cadena.substr(POS_HORAS, LONG_HORAS));
			int minutos_int = stoi(cadena.substr(POS_MINUTOS, LONG_MINUTOS));
			
			horas_ok 	= (horas_int >= HORA_MIN && horas_int <= HORA_MAX);
			minutos_ok 	= (minutos_int >= MINUTO_MIN 
						  && minutos_int <= MINUTO_MAX);
			
            // Validar el separador
			if (horas_ok && minutos_ok) {
				separador_ok = (cadena.at(POS_SEPARADOR) == SEPARADOR);
			}
		}
	}
	
    // Validación global
	hora_valida = longitud_ok && digitos_ok && horas_ok 
		 		  && minutos_ok && separador_ok;
	
    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
	
	cout << endl;
	if (hora_valida) {
		cout << "OK! La hora introducida es correcta.";
	} 
	else {
		
		cout << "La hora introducida NO es correcta." << endl;
		if (!longitud_ok) {
			cout << "- Error: la longitud no es correcta." << endl;
		} 
		else if (!digitos_ok) {
			cout << "- Error: horas/minutos no son dígitos." 
				 << endl;
		} 
		else if (!horas_ok) {
			cout << "- Error: las horas están fuera de rango." << endl;
		} 
		else if (!minutos_ok) {
			cout << "- Error: los minutos están fuera de rango." 
				 << endl;
		} 
		else if (!separador_ok) {
			cout << "- Error: el separador debe ser: " << "'"
				 << SEPARADOR << "'" << endl;
		}
	}
	
	return 0;
}
