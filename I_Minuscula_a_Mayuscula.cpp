/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4 
//
/*
   Programa que lee un carácter (en minúscula), lo convierte en mayúscula
   y lo muestra en pantalla.

   Para la conversión se aprovecha la equivalencia entre tipos enteros 
   y de carácter: la diferencia entre los códigos ASCII de 'a' y 'A' es 32.
   Por tanto, restando esta diferencia a cualquier minúscula se obtiene 
   la mayúscula correspondiente.

   Entradas: un carácter en minúscula.
   Salidas:  el mismo carácter convertido a mayúscula.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S

using namespace std;

int main() {
	
    char caracter;             		 // carácter en minúscula  
    const int LONGITUD = 'a' - 'A';  // diferencia en código ASCII  
    char resultado;            		 // carácter convertido a mayúscula

    // Entrada de datos
    
	cout << "Introducir un caracter en minuscula para pasarlo a MAYUSCULA: ";
    cin >> caracter;

    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    
	resultado = caracter - LONGITUD;   // conversión restando la diferencia

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
	cout << "Caracter en MAYUSCULA: " << resultado;

    return 0;
}
