/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
   Programa que valida una cadena que representa una hora en formato HH:MM.

   El formato esperado es:
      - Dos caracteres para las horas (00–23)
      - Un carácter separador ':'
      - Dos caracteres para los minutos (00–59)
      
   Entradas:
      - Una cadena con el formato de hora.

   Salidas:
      - true, si la cadena representa una hora válida.
      - false, en otro caso.
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

int main() {
	
    string cadena;					// Cadena a leer
	
    // ---------------------------------------------------------------------
    // Constantes 
    // ---------------------------------------------------------------------
	
	const int LONG_HORAS     = 2;   // "HH"
	const int LONG_MINUTOS   = 2;   // "MM"
	const int LONG_SEPARADOR = 1;   // ":"
	
    // Posiciones 
	const int POS_HORAS     = 0;                               // empieza en 0
	const int POS_SEPARADOR = POS_HORAS + LONG_HORAS;          // después de HH
	const int POS_MINUTOS   = POS_SEPARADOR + LONG_SEPARADOR;  // después de ':'
	
    // Longitud total de la cadena 
	const int LONG_CADENA = LONG_HORAS + LONG_SEPARADOR + LONG_MINUTOS; 
	
	const char SEPARADOR = ':';  // carácter separador 
	
    // ---------------------------------------------------------------------
    // Rango válido para horas y minutos
    // ---------------------------------------------------------------------
	
	const int HORA_MIN    = 0;
	const int HORA_MAX    = 24;  // válidas: 0–23
	
	const int MINUTO_MIN  = 0;
	const int MINUTO_MAX  = 60;  // válidos: 0–59
	
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
	
	cout << "Introducir una hora para su validacion **Ejemplo: 07:12**: ";
	cin >> cadena;

    // ---------------------------------------------------------------------
    // Variables de para la validación
    // ---------------------------------------------------------------------
	
	bool longitud_correcta   = false;
	bool hora_correcta       = false;
	bool minutos_correctos   = false;
	bool separador_correcto  = false;
	
    // ---------------------------------------------------------------------
    // Cálculos: extraer todo
    // ---------------------------------------------------------------------
	
	int horas 			= stoi(cadena.substr(POS_HORAS, LONG_HORAS));       
	int minutos 		= stoi(cadena.substr(POS_MINUTOS, LONG_MINUTOS));  
	char separador 		= cadena.at(POS_SEPARADOR);                    

    // Validaciones
	longitud_correcta 	= (cadena.length() == LONG_CADENA); 
	hora_correcta      	= (horas >= HORA_MIN && horas < HORA_MAX);
	minutos_correctos  	= (minutos >= MINUTO_MIN && minutos < MINUTO_MAX);
	separador_correcto 	= (separador == SEPARADOR);

    // Validación global: todas las condiciones deben cumplirse
    // aunque si LONG_CADENA no fuera la correcta no habría que comprobar nada
	bool todo_ok = longitud_correcta && hora_correcta 
		         && minutos_correctos && separador_correcto;
					   
    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
	
	cout << "Correcta? " << boolalpha << todo_ok << endl;
	
	return 0;
}
