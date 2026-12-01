/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que valida si una cadena introducida por el usuario representa 
    correctamente una hora en formato 24 horas ("HH:MM").

    El programa solicita horas al usuario una por una, hasta que se introduce 
    la palabra "FIN". Cada hora se valida comprobando:
		- Que tenga el formato exacto "HH:MM" (5 caracteres)
        - Que los caracteres de horas y minutos sean dígitos
        - Que el separador sea ':'
        - Que las horas estén en el rango 00–23
        - Que los minutos estén en el rango 00–59

    Por cada hora introducida, se muestra un mensaje indicando si es válida 
    o no, y en caso de error se especifica la causa.

    Finalmente, el programa muestra un resumen con el número total de horas 
    leídas, cuántas fueron válidas e inválidas, y sus porcentajes.

	Entradas:
        - Cadenas con formato "HH:MM" (finaliza con "FIN")
    Salidas:
        - Validación de cada hora introducida y resumen final      
*/
/***************************************************************************/

#include <iostream>   
#include <cctype>     // isdigit() e isspace()
#include <iomanip>    

using namespace std;

int main() {
	
    string cadena;   
    const string TERMINADOR = "FIN";   
    
    int total_leidas = 0;      		// Contador total de horas introducidas
    int total_validas = 0;     		// Contador de horas válidas
	int total_invalidas = 0;   		// Contador de horas no válidas
	
	const int LONG_HORAS     = 2;   		// Longitud de la parte "HH"
	const int LONG_SEPARADOR = 1;   		// Longitud del carácter ':'
	const int LONG_MINUTOS   = 2;   		// Longitud de la parte "MM"
	const int LONG_TOTAL     = LONG_HORAS + LONG_SEPARADOR + LONG_MINUTOS; 
	                                		// Longitud total esperada  
	
	// Posiciones dentro de la cadena  
	const int POS_HORAS      = 0;                                
	const int POS_SEPARADOR  = POS_HORAS + LONG_HORAS;          
	const int POS_MINUTOS    = POS_SEPARADOR + LONG_SEPARADOR;   
	
	const char SEPARADOR = ':';  	// Carácter separador de la hora
	
	const int HORA_MIN    = 0;    	// Valor mínimo de las horas
	const int HORA_MAX    = 23;   	// Valor máximo de las horas
	const int MINUTO_MIN  = 0;    	// Valor mínimo de los minutos
	const int MINUTO_MAX  = 59;   	// Valor máximo de los minutos
	
	bool longitud_ok       = false;  // Indica si la longitud es correcta
	bool digitos_ok        = false;  // Indica si las partes son numéricas
	bool horas_ok          = false;  // Indica si las horas están en rango
	bool minutos_ok        = false;  // Indica si los minutos están en rango
	bool separador_ok      = false;  // Indica si el separador es correcto
	bool hora_valida       = false;  // Indica si la hora completa es válida

	bool horas_digitos_ok   = false; // Indica si los de hora son dígitos
	bool minutos_digitos_ok = false; // Indica si los de minutos son dígitos

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
	
	// Lectura inicial de la cadena (lectura anticipada)
	getline(cin, cadena);
	
	while(cadena != TERMINADOR) {
		
		// Eliminar espacios al principio de la cadena
		while (!cadena.empty() && isspace(cadena.front())) {
		    cadena.erase(0, 1);
		}
		
		// Eliminar espacios al final de la cadena
		while (!cadena.empty() && isspace(cadena.back())) {
		    cadena.pop_back();
		}
		
		// Comprobar si la longitud es la esperada
		longitud_ok = (cadena.length() == LONG_TOTAL);
		
	    // Validar el contenido solo si la longitud es correcta
		if (longitud_ok) {
			
			// Comprobar que las posiciones de horas y minutos sean dígitos
			horas_digitos_ok 	= isdigit(cadena.at(POS_HORAS)) 
							   	&& isdigit(cadena.at(POS_HORAS + 1));
			
			minutos_digitos_ok 	= isdigit(cadena.at(POS_MINUTOS)) 
							   	&& isdigit(cadena.at(POS_MINUTOS + 1));
			
			digitos_ok = horas_digitos_ok && minutos_digitos_ok;
			
	        // Si las partes son numéricas, comprobar sus valores numéricos
			if (digitos_ok) {
				
				int horas_int 	= 
								stoi(cadena.substr(POS_HORAS, LONG_HORAS));
				int minutos_int = 
								stoi(cadena.substr(POS_MINUTOS, LONG_MINUTOS));
				
				// Comprobar rangos válidos
				horas_ok 	= (horas_int >= HORA_MIN && horas_int <= HORA_MAX);
				minutos_ok 	= (minutos_int >= MINUTO_MIN 
							  && minutos_int <= MINUTO_MAX);
				
	            // Validar el separador solo si las partes son correctas
				if (horas_ok && minutos_ok) {
					separador_ok = (cadena.at(POS_SEPARADOR) == SEPARADOR);
				}
			}
		}
		
		// Validación global
		hora_valida = longitud_ok && digitos_ok && horas_ok 
			 		  && minutos_ok && separador_ok;
			 		  
		cout << endl;
		cout << "Hora leida: " << cadena << endl;
		
	    // ---------------------------------------------------------------------
	    // Salida de resultados(1):
	    // ---------------------------------------------------------------------
	    
		if (hora_valida) {
			total_validas++;
			cout << "OK! La hora introducida es correcta." << endl;
		} 
		else {
			cout << "La hora introducida NO es correcta." << endl;
			if (!longitud_ok) {
				cout << "- Error: la longitud no es correcta." << endl;
			} 
			else if (!digitos_ok) {
				cout << "- Error: horas/minutos no son dígitos." << endl;
			} 
			else if (!horas_ok) {
				cout << "- Error: las horas están fuera de rango." << endl;
			} 
			else if (!minutos_ok) {
				cout << "- Error: los minutos están fuera de rango." << endl;
			} 
			else if (!separador_ok) {
				cout << "- Error: el separador debe ser: " << "'"
					 << SEPARADOR << "'" << endl;
			}
		}
		
		total_leidas++;   
		
		// Nueva lectura  
		getline(cin, cadena);
		
		cout << endl;
	}
	
	// Cálculo de porcentajes finales
	double porcentaje_ok = 0.0; 
	double porcentaje_invalidas = 0.0;

	total_invalidas = total_leidas - total_validas;

	if (total_leidas > 0) {
		porcentaje_ok = 
					  (static_cast<double>(total_validas) / total_leidas) * 100;
		porcentaje_invalidas = 100 - porcentaje_ok;
	}
	
	// ---------------------------------------------------------------------
	// Salida de resultados(2):
	// ---------------------------------------------------------------------
	
	cout << endl;
	cout << "El programa ha finalizado." << endl;
	cout << "Se han leido un total de " << total_leidas << " horas." << endl;
	cout << "  - Validas:          " << setprecision(4) << total_validas 
		 << " (" << porcentaje_ok << "%)" << endl;
    cout << "  - Invalidas:        " << setprecision(4) << total_invalidas 
		 << " (" << porcentaje_invalidas << "%)";
	
	return 0;
}
