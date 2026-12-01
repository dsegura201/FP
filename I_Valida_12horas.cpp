/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
   Programa que valida una cadena que representa una hora en formato 
   de 12 horas con sufijo AM/PM.

   El formato esperado es siempre de longitud 7:
      - Dos caracteres para las horas (01–12)
      - Un carácter delimitador ':'
      - Dos caracteres para los minutos (00–59)
      - Dos caracteres para el sufijo 
	    ("AM" o "PM", sin distinción de mayúsculas)

   Ejemplo de entrada válida: 07:45AM
   
   Entradas:
      - Una cadena de 7 caracteres en formato HH:MMAM o HH:MMPM.

   Salidas:
      - true si la cadena representa una hora válida.
      - false si no cumple el formato o los valores están fuera de rango.
*/
/***************************************************************************/

#include <iostream>

using namespace std;

int main() {
    
    string cad_hora;
	
    // ---------------------------------------------------------------------
    // Constantes de formato (longitudes base)
    // ---------------------------------------------------------------------
    
	const int LONG_HORAS    	= 2;   // "HH"
    const int LONG_DELIMITADOR 	= 1;   // ":"
    const int LONG_MINUTOS  	= 2;   // "MM"
    const int LONG_SUFIJO   	= 2;   // "AM" o "PM"

    // Posiciones  
    const int POS_HORAS     	= 0;                              
    const int POS_DELIMITADOR 	= POS_HORAS + LONG_HORAS;         
    const int POS_MINUTOS   	= POS_DELIMITADOR + LONG_DELIMITADOR;  
    const int POS_SUFIJO    	= POS_MINUTOS + LONG_MINUTOS;       

    // Longitud total de la cadena
    const int LONG_CADENA 		= LONG_HORAS + LONG_DELIMITADOR + 
								LONG_MINUTOS + LONG_SUFIJO; 
    
    const char DELIMITADOR 		= ':';  

    // ---------------------------------------------------------------------
    // Rango válido para horas y minutos
    // ---------------------------------------------------------------------
    
	const int MINIMO_HORA   	= 1;   // en reloj de 12h no existe "00"
    const int MAX_HORA      	= 12;  // máximo 12
    const int MINIMO_MINUTO 	= 0;
    const int MAX_MINUTO    	= 60;  // válido 0–59
    
    // ---------------------------------------------------------------------
    // Variables para la validación
    // ---------------------------------------------------------------------
    
	bool correcta        		= false;
    bool longitud_ok     		= false;
    bool horas_ok        		= false;
    bool minutos_ok     		= false;
    bool delimitador_ok 		= false;
    bool sufijo_ok      	 	= false;

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introducir una hora (formato 12 horas, ej: 07:45AM): ";
    cin >> cad_hora;

    // ---------------------------------------------------------------------
    // Cálculos: extracción de componentes
    // ---------------------------------------------------------------------
    
	int horas       = stoi(cad_hora.substr(POS_HORAS, LONG_HORAS)); 
    char delimitador= cad_hora.at(POS_DELIMITADOR);
    int minutos     = stoi(cad_hora.substr(POS_MINUTOS, LONG_MINUTOS));
    string sufijo   = cad_hora.substr(POS_SUFIJO, LONG_SUFIJO);

    // Comprobaciones
	longitud_ok    = (cad_hora.length() == LONG_CADENA);
    horas_ok       = (horas >= MINIMO_HORA && horas <= MAX_HORA);
    minutos_ok     = (minutos >= MINIMO_MINUTO && minutos < MAX_MINUTO);
    delimitador_ok = (delimitador == DELIMITADOR);
    sufijo_ok      = (sufijo == "AM" || sufijo == "am" ||
                      sufijo == "PM" || sufijo == "pm");

    // Validación global
    correcta = longitud_ok && horas_ok && minutos_ok 
             && delimitador_ok && sufijo_ok;

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
	cout << "Hora valida? " << boolalpha << correcta << endl;

    return 0;
}
