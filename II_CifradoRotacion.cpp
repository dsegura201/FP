/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
   Programa que cifra una letra mayúscula utilizando el algoritmo
   de cifrado César con desplazamiento circular.

   Funcionamiento:
   - Se lee una letra mayúscula (A–Z) y un número entero (clave).
   - Se calcula la posición de la letra en el alfabeto.
   - Se le suma la clave para desplazarla.
   - Si se sobrepasa 'Z', se vuelve a empezar desde 'A'.
   - Se muestra la letra cifrada resultante.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de entrada/salida 
#include <cctype>

using namespace std;

int main() {
	
    // ---------------------------------------------------------------------
    // Declaración de variables
    // ---------------------------------------------------------------------
	
    int clave;                          	// número de posiciones a desplazar
    char caracter;                      	// letra original 
    
    const char MIN = 'A';               	// primer carácter válido 
    const char MAX = 'Z';               	// último carácter válido 
    const int LONGITUD = (MAX - MIN) + 1;  	// total de letras   
    
    char resultado;                     	// letra resultante tras el cifrado

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
    cout << "Introducir una mayuscula para su cifrado: ";
    cin >> caracter;
    
    // Comprobaciones
    bool mayus_ok = (caracter >= MIN && caracter <= MAX);
    bool clave_ok = false;
    
    if (mayus_ok) {
    	cout << "Introducir la clave (>= 0): ";
    	cin >> clave;
    	
    	// Comprobamos que sea >=0, no sabemos todavia como ver si es entera
    	clave_ok = (clave >= 0); 
	}
    
	bool todo_ok = (mayus_ok && clave_ok);
    
    cout << endl;
    
    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
	
	if (todo_ok) {
		
		// Calcular posición original de la letra respecto a MIN
		int posicionOriginal = caracter - MIN; 
		
		// Aplicar desplazamiento sumando la clave
	    int posicionCifrada = (posicionOriginal + clave); 
		
		// Calcular cuántas "vueltas" completas se han dado  
		int vueltas = posicionCifrada / LONGITUD;
		
		// Si se ha superado la última letra, ajustar posición restando
		// múltiplos de la longitud total 
		if (posicionCifrada >= LONGITUD) {
			posicionCifrada = posicionCifrada - (vueltas * LONGITUD);
		}
		
	    // Convertir de nuevo la posición numérica a carácter
	    resultado = static_cast<char>(posicionCifrada + MIN);
	    
	    // ---------------------------------------------------------------------
	    // Salida de resultados
	    // ---------------------------------------------------------------------
	    
		cout << "RESULTADO: " << resultado;
	}
	else {
		if (!mayus_ok) {
			cout << "ERROR al leer el caracter! ";
		}
		else {
			cout << "ERROR: La clave debe ser un número entero positivo.";
		}
	}
	
    return 0;
}
