/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4 
//
/*
   Programa que aplica el cifrado César (rotación de caracteres) a una letra 
   mayúscula. El usuario introduce una letra en mayúscula y una clave (entero). 
   El programa desplaza la letra tantas posiciones como indique la clave dentro 
   del alfabeto inglés, considerando que después de 'Z' vuelve a 'A'. 
   
   Por ejemplo, con clave=4:
       'A' -> 'E'
       'Z' -> 'D'
   Con clave=0 se obtiene la misma letra.

   Entradas:
      - Una letra mayúscula (A–Z).
      - Una clave entera (número de desplazamientos).

   Salidas:
      - La letra resultante tras aplicar el desplazamiento circular.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S

using namespace std;

int main() {
	
    int clave;                          	// número de posiciones a desplazar
    char caracter;                      	// letra original 
    
    const char MIN = 'A';               	// primer carácter válido
    const char MAX = 'Z';               	// último carácter válido
    const int LONGITUD = (MAX - MIN) + 1;  	// total de letras 
    
    char resultado;                     	// letra resultante tras el cifrado

    // ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    cout << "Introducir una mayuscula: ";
    cin >> caracter;
    
    cout << "Introducir la clave: ";
    cin >> clave;
    
    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
	
	// Posición de la letra respecto a MIN  
	int posicionOriginal = caracter - MIN;      
	
	// Desplazamiento circular con la clave      
    int posicionCifrada = (posicionOriginal + clave) % LONGITUD; 
    
    resultado = static_cast<char>(posicionCifrada + MIN);  // conversión a char
    
    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
	cout << "RESULTADO: " << resultado;
    
    return 0;
}
