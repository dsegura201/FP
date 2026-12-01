/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4 
//
/*
   Programa que lee un carácter (en mayúscula), lo convierte en minúscula
   y lo muestra en pantalla.

   Para la conversión se aprovecha la equivalencia entre tipos enteros 
   y de carácter: la diferencia entre los códigos ASCII de 'a' y 'A' es 32.
   Por tanto, sumando esta diferencia a cualquier mayúscula se obtiene 
   la minúscula correspondiente.

   Entradas: un carácter en mayúscula.
   Salidas:  el mismo carácter convertido a minúscula.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S

using namespace std;

int main() {
	
    char caracter;             		 // carácter en mayúscula introducido  
    const int LONGITUD = 'a' - 'A';  // diferencia en código ASCII 
    char resultado;            		 // carácter convertido a minúscula

    // ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    
    cout << "Introducir un caracter en MAYUSCULA para pasarlo a MINUSCULA: ";
    cin >> caracter;

    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    
    resultado = caracter + LONGITUD;   // conversión sumando la diferencia

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
    cout << "Caracter en MINUSCULA: " << resultado;

    return 0;
}
