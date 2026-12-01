/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 8
//
/*
    Programa que valida y analiza cadenas de texto que representan horas
    en formato de 24 horas ("HH:MM"), comprobando su validez y comparando
    diferentes horas introducidas por el usuario.

    Requisitos de formato:
      - Debe tener longitud 5.
      - Debe seguir el patrón "HH:MM".
      - Las horas deben estar entre 00 y 23.
      - Los minutos deben estar entre 00 y 59.

    Entradas:
        - Cadenas de texto introducidas por teclado (horas).
    
    Salidas:
        - Mensajes de validación detallados.
        - Estadísticas finales del número de horas válidas, inválidas y
          cuántas caen dentro de la franja horaria establecida.
*/
/***************************************************************************/

#include <iostream>
#include <iomanip>
#include <cctype>   

using namespace std;

/***************************************************************************/
// Estructura que representa una hora del día en formato 24 horas.
//
// Campos:
//   hora,     número que indica la hora.
//   minutos,  número que indica los minutos.
/***************************************************************************/
struct TipoHora {
	short hora;      // PRE: 0 <= hora <= 23
	short minutos;   // PRE: 0 <= minutos <= 59
};

/***************************************************************************/
// Función que comprueba si la longitud de una cadena de texto que representa
// una hora en formato "HH:MM" es la correcta (5 caracteres).
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si la longitud es exactamente la esperada.
//   false, si es distinta (demasiado corta o larga).
/***************************************************************************/
bool CompruebaLongitudHora(string la_hora);

/***************************************************************************/
// Función que comprueba que los dos primeros caracteres de una cadena 
// representan dígitos numéricos válidos (las horas).
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si ambos primeros caracteres son dígitos.
//   false, si alguno no lo es.
/***************************************************************************/
bool CompruebaDigitosHoras(string la_hora);

/***************************************************************************/
// Función que comprueba que los dos últimos caracteres de una cadena 
// representan dígitos numéricos válidos (los minutos).
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si ambos últimos caracteres son dígitos.
//   false, si alguno no lo es.
/***************************************************************************/
bool CompruebaDigitosMinutos(string la_hora);

/***************************************************************************/
// Función que comprueba que tanto las horas como los minutos están formados 
// por dígitos numéricos.
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si todos los caracteres de horas y minutos son dígitos.
//   false, en caso contrario.
/***************************************************************************/
bool CompruebaDigitosHorasyMinutos(string la_hora);

/***************************************************************************/
// Función que comprueba si el valor numérico de las horas está dentro del 
// rango válido [0, 23].
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// PRE: se ha comprobado que son digitos
//
// Devuelve:
//   true,  si las horas están dentro del rango válido.
//   false, si no.
/***************************************************************************/
bool HorasRango(string la_hora);

/***************************************************************************/
// Función que comprueba si el valor numérico de los minutos está dentro del 
// rango válido [0, 59].
//
// PRE: se ha comprobado que son digitos
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si los minutos están dentro del rango válido.
//   false, si no.
/***************************************************************************/
bool MinutosRango(string la_hora);

/***************************************************************************/
// Función que comprueba que tanto las horas como los minutos están dentro de 
// sus respectivos rangos válidos.
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si horas pertenecen [0,23] y minutos pertenecen [0,59].
//   false, si alguno no cumple.
/***************************************************************************/
bool HorasMinutosAmbosRango(string la_hora);

/***************************************************************************/
// Función que comprueba si el carácter separador entre horas y minutos 
// es el correcto (':').
//
// Parámetros:
//   cadena, texto introducido por el usuario.
//
// Devuelve:
//   true, si el carácter separador es ':'
//   false, en caso contrario.
/***************************************************************************/
bool SeparadorCorrecto(string cadena);

/***************************************************************************/
// Función que comprueba si una hora cumple con todas las condiciones del 
// formato 24 horas y además genera un mensaje detallado con los errores.
//
// Parámetros:
//   la_hora, cadena de texto con la hora ("HH:MM").
//   mensaje, cadena donde se almacenarán los mensajes de error.
//
// Devuelve:
//   true, si la hora es válida.
//   false, si no lo es, detallando el motivo en 'mensaje'.
/***************************************************************************/
bool Hora24Correcta(string la_hora, string &mensaje);

/***************************************************************************/
// Versión simplificada de Hora24Correcta() que no devuelve mensajes de error.
//
// Parámetros:
//   la_hora, cadena de texto con la hora.
//
// Devuelve:
//   true, si la hora es válida.
//   false, si no lo es.
/***************************************************************************/
bool Hora24Correcta(string la_hora);

/***************************************************************************/
// Función que crea un objeto TipoHora a partir de una cadena válida "HH:MM".
//
// Parámetros:
//   la_hora24_str, cadena con formato de hora válida.
//
// Devuelve:
//   Una estructura TipoHora con los valores de horas y minutos.
 /***************************************************************************/
TipoHora EstableceHora(string la_hora24_str);

/***************************************************************************/
// Función que crea un objeto TipoHora a partir de valores enteros.
//
// Parámetros:
//   la_hora, valor entero entre 0 y 23.
//   el_minuto, valor entero entre 0 y 59.
//
// Devuelve:
//   Una estructura TipoHora con los valores asignados.
 /***************************************************************************/
TipoHora EstableceHora(short la_hora, short el_minuto);

/***************************************************************************/
// Función que comprueba si dos horas son exactamente iguales.
//
// Parámetros:
//   la_hora, estructura TipoHora que representa la primera hora.
//   referencia, estructura TipoHora que representa la segunda hora.
//
// Devuelve:
//   true  si ambas horas y minutos son idénticos.
//   false en caso contrario.
/***************************************************************************/
bool EsIgual(TipoHora la_hora, TipoHora referencia);

/***************************************************************************/
// Función que comprueba si una hora es estrictamente mayor que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre después de referencia (hora posterior).
//   false si la_hora es igual o anterior a referencia.
//
// Nota:
//   Se comparan primero las horas y, si son iguales, los minutos.
/***************************************************************************/
bool EsMayor(TipoHora la_hora, TipoHora referencia);

/***************************************************************************/
// Función que comprueba si una hora es estrictamente menor que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre antes que referencia (hora anterior).
//   false si la_hora es igual o posterior a referencia.
/***************************************************************************/
bool EsMenor(TipoHora la_hora, TipoHora referencia);

/***************************************************************************/
// Función que comprueba si dos horas son distintas.
//
// Parámetros:
//   la_hora, estructura TipoHora que representa la primera hora.
//   referencia, estructura TipoHora que representa la segunda hora.
//
// Devuelve:
//   true  si las horas o los minutos no coinciden.
//   false si ambas horas son exactamente iguales.
/***************************************************************************/
bool EsDistinta(TipoHora la_hora, TipoHora referencia);

/***************************************************************************/
// Función que comprueba si una hora es mayor o igual que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre después o exactamente igual que referencia.
//   false si ocurre antes.
/***************************************************************************/
bool EsMayorOIgual(TipoHora la_hora, TipoHora referencia);

/***************************************************************************/
// Función que comprueba si una hora es menor o igual que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre antes o exactamente igual que referencia.
//   false si ocurre después.
/***************************************************************************/
bool EsMenorOIgual(TipoHora la_hora, TipoHora referencia);

/***************************************************************************/
// Función que convierte una hora almacenada en una estructura TipoHora 
// a una cadena de texto con formato "HH:MM". 
// 
// Esta función añade un cero a la izquierda tanto a las horas como a los 
// minutos en caso de que sean menores que 10, de forma que siempre se 
// muestren con dos cifras. 
//
// Parámetros:
//   la_hora, estructura TipoHora que contiene los valores de hora y minutos.
//
// Devuelve:
//   Una cadena de texto en formato "HH:MM" con ceros a la izquierda 
//   si es necesario.
/***************************************************************************/
string ToString(TipoHora la_hora);

/******************************************************************************/
/******************************************************************************/

int main() {
	
	const string TERMINADOR = "FIN";
	
	string cadena;
	
	int total_leidas = 0;      		// Contador total de horas introducidas
    int total_validas = 0;     		// Contador de horas válidas
	int total_invalidas = 0;   		// Contador de horas no válidas
    int total_horas_en_franja_horaria = 0;    
    
    bool inicio_fijado = false;
    bool final_fijado = false;
    
    TipoHora inicio, fin;
    
    string acumular_salidas;  // Aquí se almacenan todos los mensajes de salida
    
    // Lectura anticipada
    getline(cin, cadena);
	
	while(cadena != TERMINADOR) {
		
		// Eliminar espacios al principio y al final
		while (!cadena.empty() && isspace(cadena.front()))
		    cadena.erase(0, 1);
		while (!cadena.empty() && isspace(cadena.back()))
		    cadena.pop_back();
		
		string mensaje;
		bool hora_valida = Hora24Correcta(cadena, mensaje);
		
		if (hora_valida) {
			
			total_validas++;
			TipoHora h = EstableceHora(cadena);
			
			acumular_salidas += "Hora leida: " + ToString(h) + "\n";
			acumular_salidas += "OK! La hora introducida es correcta.\n";
			
			if (!inicio_fijado) {
				inicio = h;
				inicio_fijado = true;
			}
			else if (!final_fijado) {
				fin = h;
				final_fijado = true;
				
				// Si fin < inicio, los intercambiamos
                if (EsMenor(fin, inicio)) {
                    TipoHora aux = inicio;
                    inicio = fin;
                    fin = aux;
                    acumular_salidas += 
					"(Intercambio: el fin era anterior al inicio)\n";
                }
                
                acumular_salidas += "Franja horaria ESTABLECIDA: " + 
									ToString(inicio) + " - " + ToString(fin) 
									+ "\n";
			} 
			else { // El resto
				if (EsMayorOIgual(h, inicio) && EsMenorOIgual(h, fin)) {
					total_horas_en_franja_horaria++;
					acumular_salidas += ToString(h) + " esta en la franja!!.\n";
				}	
			}
			
			acumular_salidas += "\n";
		} 
		else {
			acumular_salidas += "Hora leida: " + cadena + "\n";
			acumular_salidas += "La hora introducida NO es correcta.\n";
			acumular_salidas += mensaje;
			acumular_salidas += "\n";
		}
		
		total_leidas++;
		
		// Lectura anticipada
    	getline(cin, cadena);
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
	// Salida de resultados:
	// ---------------------------------------------------------------------
	
	cout << endl;
	cout << "-------------------- RESULTADOS --------------------" 
		 << endl;
	cout << acumular_salidas;   
	cout << "----------------------------------------------------" 
		 << endl;
	cout << "El programa ha finalizado." 
		 << endl;
	cout << "Se han leido un total de " << total_leidas << " horas." 
		 << endl;
	cout << "  - Validas:          " << setprecision(4) << total_validas 
		 << " (" << porcentaje_ok << "%)" 
		 << endl;
    cout << "  - Invalidas:        " << setprecision(4) << total_invalidas 
		 << " (" << porcentaje_invalidas << "%)" 
		 << endl;
	
	if (inicio_fijado && final_fijado) {
		cout << "Franja horaria: " << ToString(inicio) << " - " << ToString(fin) 
			 << endl;
		cout << "Total de horas dentro de la franja: " 
			 << total_horas_en_franja_horaria << endl;
	} 
	else {
		cout << "No se han introducido al menos dos horas validas ";
		cout << "para definir una franja." << endl;
	}
    
    return 0;
}

/******************************************************************************/
/******************************************************************************/

// ESTAS CTES LAS DEFINIMOS AQUI YA QUE SERÁN USADAS POR MAS DE UNA FUNCION

const int LONG_HORAS     = 2;   // "HH"
const int LONG_SEPARADOR = 1;   // ":"
const int LONG_MINUTOS   = 2;   // "MM"
const int LONG_TOTAL     = LONG_HORAS + LONG_SEPARADOR + LONG_MINUTOS; 

// Posiciones
const int POS_HORAS      = 0;
const int POS_SEPARADOR  = POS_HORAS + LONG_HORAS;         
const int POS_MINUTOS    = POS_SEPARADOR + LONG_SEPARADOR;  

const char SEPARADOR = ':';  // carácter separador

/***************************************************************************/
// Función que comprueba si la longitud de una cadena de texto que representa
// una hora en formato "HH:MM" es la correcta (5 caracteres).
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si la longitud es exactamente la esperada.
//   false, si es distinta (demasiado corta o larga).
/***************************************************************************/
bool CompruebaLongitudHora(string la_hora) {
	
	int longitud = la_hora.length();
	
	return (longitud == LONG_TOTAL);
}

/***************************************************************************/
// Función que comprueba que los dos primeros caracteres de una cadena 
// representan dígitos numéricos válidos (las horas).
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si ambos primeros caracteres son dígitos.
//   false, si alguno no lo es.
/***************************************************************************/
bool CompruebaDigitosHoras(string la_hora) {
    
	bool primera_ok = isdigit(la_hora.at(POS_HORAS));
    bool segunda_ok = isdigit(la_hora.at(POS_HORAS + 1));
    
	return primera_ok && segunda_ok;
}

/***************************************************************************/
// Función que comprueba que los dos últimos caracteres de una cadena 
// representan dígitos numéricos válidos (los minutos).
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si ambos últimos caracteres son dígitos.
//   false, si alguno no lo es.
/***************************************************************************/
bool CompruebaDigitosMinutos(string la_hora) {
    
	bool primera_ok = isdigit(la_hora.at(POS_MINUTOS));
    bool segunda_ok = isdigit(la_hora.at(POS_MINUTOS + 1));
    
	return primera_ok && segunda_ok;
}

/***************************************************************************/
// Función que comprueba que tanto las horas como los minutos están formados 
// por dígitos numéricos.
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si todos los caracteres de horas y minutos son dígitos.
//   false, en caso contrario.
/***************************************************************************/
bool CompruebaDigitosHorasyMinutos(string la_hora) {
    return (CompruebaDigitosHoras(la_hora) && CompruebaDigitosMinutos(la_hora));
}

/***************************************************************************/
// Función que comprueba si el valor numérico de las horas está dentro del 
// rango válido [0, 23].
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// PRE: se ha comprobado que son digitos
//
// Devuelve:
//   true,  si las horas están dentro del rango válido.
//   false, si no.
/***************************************************************************/
bool HorasRango(string la_hora) {
	
	const int HORA_MIN    = 0;
	const int HORA_MAX    = 23;   // 00–23
    
	int horas_int = stoi(la_hora.substr(POS_HORAS, LONG_HORAS));
    
	return (horas_int >= HORA_MIN && horas_int <= HORA_MAX);
}

/***************************************************************************/
// Función que comprueba si el valor numérico de los minutos está dentro del 
// rango válido [0, 59].
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// PRE: se ha comprobado que son digitos
//
// Devuelve:
//   true, si los minutos están dentro del rango válido.
//   false, si no.
/***************************************************************************/
bool MinutosRango(string la_hora) {
	
	const int MINUTO_MIN  = 0;
	const int MINUTO_MAX  = 59;   // 00–59
    
	int minutos_int = stoi(la_hora.substr(POS_MINUTOS, LONG_MINUTOS));
	
	return (minutos_int >= MINUTO_MIN && minutos_int <= MINUTO_MAX);
}

/***************************************************************************/
// Función que comprueba que tanto las horas como los minutos están dentro de 
// sus respectivos rangos válidos.
//
// Parámetros:
//   la_hora, cadena de texto introducida por el usuario.
//
// Devuelve:
//   true, si horas pertenecen [0,23] y minutos pertenecen [0,59].
//   false, si alguno no cumple.
/***************************************************************************/
bool HorasMinutosAmbosRango(string la_hora) {
    return (HorasRango(la_hora) && MinutosRango(la_hora));
}

/***************************************************************************/
// Función que comprueba si el carácter separador entre horas y minutos 
// es el correcto (':').
//
// Parámetros:
//   cadena, texto introducido por el usuario.
//
// Devuelve:
//   true, si el carácter separador es ':'
//   false, en caso contrario.
/***************************************************************************/
bool SeparadorCorrecto(string cadena) {
    return (cadena.at(POS_SEPARADOR) == SEPARADOR);
}

/***************************************************************************/
// Función que comprueba si una hora cumple con todas las condiciones del 
// formato 24 horas y además genera un mensaje detallado con los errores.
//
// Parámetros:
//   la_hora, cadena de texto con la hora ("HH:MM").
//   mensaje, cadena donde se almacenarán los mensajes de error.
//
// Devuelve:
//   true, si la hora es válida.
//   false, si no lo es, detallando el motivo en 'mensaje'.
/***************************************************************************/
bool Hora24Correcta(string la_hora, string &mensaje) {
    
	mensaje.clear();

    bool longitud_ok   = CompruebaLongitudHora(la_hora);
    
	bool separador_ok  = false;
    bool digitos_ok    = false;
    bool rango_ok      = false;

    if (longitud_ok) {
        separador_ok = SeparadorCorrecto(la_hora);
        if (separador_ok) {
            digitos_ok = CompruebaDigitosHorasyMinutos(la_hora);
            if (digitos_ok) {
                rango_ok = HorasMinutosAmbosRango(la_hora);
            }
        }
    }

    bool todo_ok = (longitud_ok && separador_ok && digitos_ok && rango_ok);

    if (!todo_ok) {
        if (!longitud_ok) {
            mensaje += "- Error: la longitud no es correcta.\n";
        }
        else if (!separador_ok) {
            mensaje += "- Error: el separador debe ser: '";
            mensaje += SEPARADOR;
            mensaje += "'\n";
        }
        else if (!digitos_ok) {
            if (!CompruebaDigitosHoras(la_hora))
                mensaje += "- Error: las horas no son digitos numericos.\n";
            if (!CompruebaDigitosMinutos(la_hora))
                mensaje += "- Error: los minutos no son digitos numericos.\n";
        }
        else {
            if (!HorasRango(la_hora))
                mensaje += "- Error: las horas estan fuera de rango.\n";
            if (!MinutosRango(la_hora))
                mensaje += "- Error: los minutos estan fuera de rango.\n";
        }
    }

    return todo_ok;
}

/***************************************************************************/
// Versión simplificada de Hora24Correcta() que no devuelve mensajes de error.
//
// Parámetros:
//   la_hora, cadena de texto con la hora.
//
// Devuelve:
//   true, si la hora es válida.
//   false, si no lo es.
/***************************************************************************/
bool Hora24Correcta(string la_hora) {
    
	string mensaje;
    
	return Hora24Correcta(la_hora, mensaje);
}

/***************************************************************************/
// Función que crea un objeto TipoHora a partir de una cadena válida "HH:MM".
//
// Parámetros:
//   la_hora24_str, cadena con formato de hora válida.
//
// PRE: la hora es válida
//
// Devuelve:
//   Una estructura TipoHora con los valores de horas y minutos.
 /***************************************************************************/
TipoHora EstableceHora (string la_hora24_str) {

	short hora = 
	static_cast<short>(stoi(la_hora24_str.substr(POS_HORAS, LONG_HORAS)));
    
	short minuto = 
	static_cast<short>(stoi(la_hora24_str.substr(POS_MINUTOS, LONG_MINUTOS)));

	TipoHora resultado = EstableceHora(hora, minuto);
	
	return resultado;
}

/***************************************************************************/
// Función que crea un objeto TipoHora a partir de valores enteros.
//
// Parámetros:
//   la_hora, valor entero entre 0 y 23.
//   el_minuto, valor entero entre 0 y 59.
//
// PRE: la hora es válida
//
// Devuelve:
//   Una estructura TipoHora con los valores asignados.
/***************************************************************************/
TipoHora EstableceHora (short la_hora, short el_minuto) {
	
	TipoHora resultado;
	
	resultado.hora = la_hora;
	resultado.minutos = el_minuto;
	
	return resultado;
}

/***************************************************************************/
// Función que comprueba si dos horas son exactamente iguales.
//
// Parámetros:
//   la_hora, estructura TipoHora que representa la primera hora.
//   referencia, estructura TipoHora que representa la segunda hora.
//
// Devuelve:
//   true  si ambas horas y minutos son idénticos.
//   false en caso contrario.
/***************************************************************************/
bool EsIgual(TipoHora la_hora, TipoHora referencia) {
	return 
	(la_hora.hora == referencia.hora && la_hora.minutos == referencia.minutos);
}

/***************************************************************************/
// Función que comprueba si una hora es estrictamente mayor que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre después de referencia (hora posterior).
//   false si la_hora es igual o anterior a referencia.
//
// Nota:
//   Se comparan primero las horas y, si son iguales, los minutos.
/***************************************************************************/
bool EsMayor(TipoHora la_hora, TipoHora referencia) {
    
	bool es_mayor;
    
    if (la_hora.hora > referencia.hora)
        es_mayor = true;
    else if 
	  (la_hora.hora == referencia.hora && la_hora.minutos > referencia.minutos)
        es_mayor = true;
    else
        es_mayor = false;
        
    // Otra forma:
    // return (la_hora.hora > referencia.hora) ||
    // (la_hora.hora == referencia.hora && la_hora.minutos > referencia.minutos) 

    return es_mayor;
}

/***************************************************************************/
// Función que comprueba si una hora es estrictamente menor que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre antes que referencia (hora anterior).
//   false si la_hora es igual o posterior a referencia.
/***************************************************************************/
bool EsMenor(TipoHora la_hora, TipoHora referencia) {
    return (!EsIgual(la_hora, referencia) && !EsMayor(la_hora, referencia));
}

/***************************************************************************/
// Función que comprueba si dos horas son distintas.
//
// Parámetros:
//   la_hora, estructura TipoHora que representa la primera hora.
//   referencia, estructura TipoHora que representa la segunda hora.
//
// Devuelve:
//   true  si las horas o los minutos no coinciden.
//   false si ambas horas son exactamente iguales.
/***************************************************************************/
bool EsDistinta(TipoHora la_hora, TipoHora referencia) {
    return (!EsIgual(la_hora, referencia));
}

/***************************************************************************/
// Función que comprueba si una hora es mayor o igual que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre después o exactamente igual que referencia.
//   false si ocurre antes.
/***************************************************************************/
bool EsMayorOIgual (TipoHora la_hora, TipoHora referencia) {
	return (EsMayor(la_hora, referencia) || EsIgual(la_hora, referencia));
}

/***************************************************************************/
// Función que comprueba si una hora es menor o igual que otra.
//
// Parámetros:
//   la_hora, estructura TipoHora que se quiere comparar.
//   referencia, estructura TipoHora que actúa como referencia.
//
// Devuelve:
//   true  si la_hora ocurre antes o exactamente igual que referencia.
//   false si ocurre después.
/***************************************************************************/
bool EsMenorOIgual (TipoHora la_hora, TipoHora referencia) {
	return (EsMenor(la_hora, referencia) || EsIgual(la_hora, referencia));
}

/***************************************************************************/
// Función que convierte una hora almacenada en una estructura TipoHora 
// a una cadena de texto con formato "HH:MM". 
// 
// Esta función añade un cero a la izquierda tanto a las horas como a los 
// minutos en caso de que sean menores que 10, de forma que siempre se 
// muestren con dos cifras. 
//
// Parámetros:
//   la_hora, estructura TipoHora que contiene los valores de hora y minutos.
//
// Devuelve:
//   Una cadena de texto en formato "HH:MM" con ceros a la izquierda 
//   si es necesario.
/***************************************************************************/
string ToString(TipoHora la_hora) {  
	
    string resultado;

    // Añadimos las horas con formato de dos dígitos
    if (la_hora.hora < 10)
        resultado += "0";
    resultado += to_string(la_hora.hora);

    resultado += SEPARADOR;   

    // Añadimos los minutos con formato de dos dígitos
    if (la_hora.minutos < 10)
        resultado += "0";
    resultado += to_string(la_hora.minutos);

    return resultado;
}

/******************************************************************************/
/******************************************************************************/
