/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO EN INGENIERÍA INFORMÁTICA Y MATEMÁTICAS
// Curso 2025-2026
//
// RELACIÓN DE PROBLEMAS 8
//
/*
    Programa que convierte números (enteros) a cadenas de texto 
    (string), siguiendo un formato específico.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

/***************************************************************************/
// Función que convierte un número entero en una cadena de texto con 
// longitud fija, rellenando por la izquierda con un carácter dado.
//
// Parámetros:
//   entero, número entero que se desea convertir a texto.
//   num_casillas, número total de posiciones deseadas en la cadena final.
//   relleno, carácter que se utilizará para completar las posiciones vacías.
//
// PRE: num_casillas >= 0
//
// Devuelve:
//   La cadena de texto con el formato.
/***************************************************************************/
string ToStringInt (int entero, int num_casillas, char relleno);

/***************************************************************************/
/***************************************************************************/

int main () {
	
	// Pruebas:
	
	cout << "|" << ToStringInt (15, 6, ' ') << "|" << endl;    // |    15|
	cout << "|" << ToStringInt (15, 6, '#') << "|" << endl;    // |####15|
	cout << "|" << ToStringInt (155, 2, ' ') << "|" << endl;   // |155|
																
	return 0;
}

/***************************************************************************/
// Función que convierte un número entero en una cadena de texto con 
// longitud fija, rellenando por la izquierda con un carácter dado.
//
// Parámetros:
//   entero, número entero que se desea convertir a texto.
//   num_casillas, número total de posiciones deseadas en la cadena final.
//   relleno, carácter que se utilizará para completar las posiciones vacías.
//
// PRE: num_casillas >= 0
//
// Devuelve:
//   La cadena de texto con el formato.
/***************************************************************************/
string ToStringInt (int entero, int num_casillas, char relleno) {
	
	string resultado;
	
	string entero_string = to_string(entero);
	int longitud_entero_string = entero_string.length();
	
	int diferencia_casillas = num_casillas - longitud_entero_string;
	
	// Si el entero tiene menos dígitos que las casillas deseadas,
	// añadimos el carácter de relleno por la izquierda
	if (diferencia_casillas > 0) {
		for (int i = 0; i < diferencia_casillas; i++) {
            resultado += relleno;
        }
	}
	
	resultado += entero_string;
	
	return resultado;
}

/***************************************************************************/
/***************************************************************************/
