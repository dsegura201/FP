/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 8
//
/*
    Programa que solicita y valida la introducción de números enteros 
    desde teclado, garantizando que los valores cumplen ciertas condiciones.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype> // para isdigit

using namespace std;

/***************************************************************************/
// Función que determina si una cadena representa un número entero válido.
//
// Parámetros:
//   cadena, texto introducido por el usuario.
//
// Devuelve:
//   true  si la cadena representa correctamente un número entero 
//         (puede incluir signo '+' o '-')
//   false si no lo representa.
/***************************************************************************/
bool EsEntero(string cadena);

/***************************************************************************/
// Función que solicita la introducción de un número entero, asegurando 
// que la entrada es válida.
//
// Parámetros:
//   titulo, texto que se muestra al usuario como mensaje.
//
// Devuelve:
//   Un número entero leído correctamente del teclado.
/***************************************************************************/
int LeeEntero(string titulo);

/***************************************************************************/
// Función que solicita un número entero dentro de un rango [menor, mayor].
//
// Parámetros:
//   titulo, mensaje mostrado al usuario
//   menor,  valor mínimo permitido
//   mayor,  valor máximo permitido
//
// Devuelve:
//   Un número entero que está dentro del rango especificado.
/***************************************************************************/
int LeeEnteroEnRango(string titulo, int menor, int mayor);

/***************************************************************************/
// Función que solicita un número entero mayor o igual que una referencia.
//
// Parámetros:
//   titulo, mensaje mostrado al usuario
//   referencia, valor mínimo permitido
//
// Devuelve:
//   Un número entero mayor o igual al valor de referencia.
/***************************************************************************/
int LeeEnteroMayorOIgual(string titulo, int referencia);

/***************************************************************************/
/***************************************************************************/

int main() {
	
	// Constantes para los ejemplos de validación
    const int RANGO_MIN = 10;
    const int RANGO_MAX = 50;
    const int REFERENCIA = 100;
	
    // Leer un número entero cualquiera
    int n1 = LeeEntero("Introduzca un numero entero: ");
    cout << "Numero introducido: " << n1 << endl << endl;

    // Leer un número entero dentro de un rango
    int n2 = LeeEnteroEnRango("Introduzca un numero entre 10 y 50: ",
                               RANGO_MIN, RANGO_MAX);
    cout << "Numero dentro del rango: " << n2 << endl << endl;

    // Leer un número mayor o igual a una referencia
    int n3 = LeeEnteroMayorOIgual("Introduzca un numero >= que 100: ",
                                  REFERENCIA);
    cout << "Numero valido (>=100): " << n3;

    return 0;
}

/***************************************************************************/
// Función que determina si una cadena representa un número entero válido.
//
// Parámetros:
//   cadena, texto introducido por el usuario.
//
// Devuelve:
//   true  si la cadena representa correctamente un número entero 
//         (puede incluir signo '+' o '-')
//   false si no lo representa.
/***************************************************************************/
bool EsEntero(string cadena) {
    
	bool es_entero = true;
    int posicion = 0;
    int longitud = cadena.length();

    // Si la cadena esta vacia, no es entero
    if (longitud == 0) {
        es_entero = false;
    }
    else {
        
		// Comprobar si el primer caracter es signo
        if (cadena.at(posicion) == '+' || cadena.at(posicion) == '-') {
            if (longitud == 1) {
                es_entero = false; // Solo signo no es valido
            } 
			else {
                posicion = 1; // Comenzamos despues del signo
            }
        }

        // Comprobar el resto de caracteres solo si hasta ahora es valido
        while (es_entero && (posicion < longitud)) {
            if (!isdigit(cadena.at(posicion))) {
                es_entero = false;
            } 
			else {
                posicion++;
            }
        }
    }

    return es_entero;
}

/***************************************************************************/
// Función que solicita la introducción de un número entero, asegurando 
// que la entrada es válida.
//
// Parámetros:
//   titulo, texto que se muestra al usuario como mensaje.
//
// Devuelve:
//   Un número entero leído correctamente del teclado.
/***************************************************************************/
int LeeEntero (string titulo) {
	
	string cadena;
	int resultado;
	
	do {
		cout << titulo;
		getline(cin, cadena);		// Leemos la línea completa
	} while (!EsEntero(cadena));	// Repetimos hasta que sea un entero válido
	
	resultado = stoi(cadena);
	
	return resultado;
}

/***************************************************************************/
// Función que solicita un número entero dentro de un rango [menor, mayor].
//
// Parámetros:
//   titulo, mensaje mostrado al usuario
//   menor,  valor mínimo permitido
//   mayor,  valor máximo permitido
//
// Devuelve:
//   Un número entero que está dentro del rango especificado.
/***************************************************************************/
int LeeEnteroEnRango (string titulo, int menor, int mayor) {

	int leido;
	bool en_rango;
	
	do {
		
		leido = LeeEntero(titulo);
		en_rango = (leido >= menor) && (leido <= mayor);
		
	} while (!en_rango);
	
	return leido;
}

/***************************************************************************/
// Función que solicita un número entero mayor o igual que una referencia.
//
// Parámetros:
//   titulo, mensaje mostrado al usuario
//   referencia, valor mínimo permitido
//
// Devuelve:
//   Un número entero mayor o igual al valor de referencia.
/***************************************************************************/
int LeeEnteroMayorOIgual (string titulo, int referencia) {
	
	int leido;
	bool valido;
	
	do {
		
		leido = LeeEntero(titulo);
		valido = (leido >= referencia);
		
	} while (!valido);
	
	return leido;
}

/***************************************************************************/
/***************************************************************************/
