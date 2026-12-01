/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
	Programa que valida una cadena que representa una hora en formato 
	de 12 horas (HH:MMAM / HH:MMam / HH:MMPM / HH:MMpm). 
	
	Formato esperado:
	- Cadena de 7 caracteres.
	- Los dos primeros caracteres son dígitos (horas).
	- Debe haber un ':' en la tercera posición.
	- Los dos siguientes caracteres son dígitos (minutos).
	- Los dos últimos deben ser "AM", "PM", "am" o "pm".
	- Horas válidas: 1–12 (en este código).
	- Minutos válidos: 00–59.

*/
/***************************************************************************/

#include <iostream>
#include <cctype>   // para isdigit()

using namespace std;

int main() {
    
    string cad_hora;  // Cadena que contendrá la hora a validar
	
    // ---------------------------------------------------------------------
    // Constantes 
    // ---------------------------------------------------------------------
    
	const int LONG_HORAS      = 2;   	// "HH"
    const int LONG_DELIMITADOR= 1;   	// ":"
    const int LONG_MINUTOS   = 2;   	// "MM"
    const int LONG_SUFIJO    = 2;   	// "AM" o "PM"

    // Posiciones dentro de la cadena
    const int POS_HORAS     	= 0;                              
    const int POS_DELIMITADOR 	= POS_HORAS + LONG_HORAS;         
    const int POS_MINUTOS   	= POS_DELIMITADOR + LONG_DELIMITADOR;  
    const int POS_SUFIJO    	= POS_MINUTOS + LONG_MINUTOS;       

    // Longitud total de la cadena esperada
    const int LONG_CADENA = LONG_HORAS + LONG_DELIMITADOR + 
						    LONG_MINUTOS + LONG_SUFIJO; 
    
    const char DELIMITADOR = ':';  // Carácter separador

    // ---------------------------------------------------------------------
    // Rangos válidos para horas y minutos
    // ---------------------------------------------------------------------
    
	const int MINIMO_HORA   	= 1;   // NO TIENE SENTIDO LAS 00:MM(AM/PM)
    const int MAX_HORA      	= 12;  
    const int MINIMO_MINUTO 	= 0;
    const int MAX_MINUTO    	= 60;  // válido 0–59
    
    // ---------------------------------------------------------------------
    // Variables booleanas para validación
    // ---------------------------------------------------------------------
    
	bool digitos_ok 			= false;  // Si horas y minutos son dígitos
    bool horas_y_minutos_ok 	= false;  // Si horas y minutos están en rango
    bool delimitador_ok 		= false;  // Si existe ':' en la pos correcta
    bool sufijo_ok      	 	= false;  // Si el sufijo es válido (AM/PM)
    
    bool horas_digitos_ok = false;     	// dígitos de las horas válidos
    bool minutos_digitos_ok = false;   	// dígitos de los minutos válidos
	
	bool horas_ok = false;   	// valor numérico de horas dentro del rango
	bool minutos_ok = false; 	// valor numérico de minutos dentro del rango
    
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introducir una hora (formato 12 horas, ej: 07:45AM): ";
    cin >> cad_hora;
	
	// ---------------------------------------------------------------------
    // Comprobación de longitud
    // ---------------------------------------------------------------------
    
    int longitud_cadena = cad_hora.length();
    bool longitud_ok = (longitud_cadena == LONG_CADENA);
    
    // ---------------------------------------------------------------------
    // Validación sólo si longitud es correcta
    // ---------------------------------------------------------------------
    
	if (longitud_ok) { 
    
    	// Comprobar si los caracteres de horas y minutos son dígitos
    	horas_digitos_ok 	= isdigit(cad_hora.at(POS_HORAS)) 
							  && isdigit(cad_hora.at(POS_HORAS + 1));
		
		minutos_digitos_ok 	= isdigit(cad_hora.at(POS_MINUTOS)) 
							  && isdigit(cad_hora.at(POS_MINUTOS + 1));
    	
    	digitos_ok = (horas_digitos_ok && minutos_digitos_ok);
    	
    	// Si los dígitos son válidos comprobar rangos
    	if (digitos_ok) {
    		
			int horas 	= stoi(cad_hora.substr(POS_HORAS, LONG_HORAS)); 
    		int minutos = stoi(cad_hora.substr(POS_MINUTOS, LONG_MINUTOS));
    		
    		horas_ok 	= (horas >= MINIMO_HORA && horas <= MAX_HORA);
    		minutos_ok 	= (minutos >= MINIMO_MINUTO && minutos < MAX_MINUTO);
    		
			horas_y_minutos_ok = (horas_ok && minutos_ok);
    		
			// Comprobar el delimitador ':' sólo si horas/minutos OK
			if (horas_y_minutos_ok) { 
    			
				char delimitador = cad_hora.at(POS_DELIMITADOR);
    			delimitador_ok = (delimitador == DELIMITADOR);
    			
				// Comprobar sufijo si todo lo anterior es correcto
				if (delimitador_ok) {
    				string sufijo = cad_hora.substr(POS_SUFIJO, LONG_SUFIJO);
					sufijo_ok = (sufijo == "AM" || sufijo == "am" 
							  || sufijo == "PM" || sufijo == "pm");
				}
			}	
		}	
	}
	
	// ---------------------------------------------------------------------
    // Validación global 
    // ---------------------------------------------------------------------
	
	bool hora_correcta = longitud_ok && digitos_ok 
						 && horas_y_minutos_ok && delimitador_ok && sufijo_ok;
    
    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
    cout << endl;
    
    if (hora_correcta) {
    	cout << "OK! La hora introducida es correcta!";
	}
	else {
		
		cout << "La hora introducida NO es correcta!" << endl;
		cout << "Detalles del error:" << endl;
		
		if (!longitud_ok) {
			cout << "- La longitud introducida no fue correcta." << endl;
		}
		else if (!digitos_ok) {
			cout << "- Error con los dígitos de las horas y/o minutos:" 
				 << endl;
			
			if (!horas_digitos_ok) {
				cout << "  * Los dígitos de las horas no son válidos." 
					 << endl;
			}
			if (!minutos_digitos_ok) {
				cout << "  * Los dígitos de los minutos no son válidos." 
					 << endl;
			}
			
		}
		else if (!horas_y_minutos_ok) {
			cout << "- Error con el rango de las horas y/o minutos:" << endl;
			
			if (!horas_ok) {
				cout << "  * Horas fuera de rango." << endl;
			}
			if (!minutos_ok) {
				cout << "  * Minutos fuera de rango." << endl;
			}
			
		}
		else if (!delimitador_ok) {
			cout << "- Error con el delimitador. Debería ser: '" 
                 << DELIMITADOR << "'" << endl;
		}
		else {
			cout << "- Error con el sufijo. Debe ser 'AM', 'PM', 'am' o 'pm'." 
				 << endl;
		}
	}
    
    return 0;
}
