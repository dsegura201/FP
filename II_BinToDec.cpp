/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que solicita al usuario la introducción de un número binario 
    de NUM_BITS bits, valida su formato y calcula su valor equivalente en 
    base decimal.

    La entrada se realiza como una cadena de texto, que puede contener 
    espacios. El programa comprueba:
    
        1. Que solo contiene los caracteres '0', '1' y espacios.
        2. Que el número total de bits válidos coincide con NUM_BITS.

    Si la entrada no cumple estas condiciones, se vuelve a pedir hasta que 
    sea correcta.

    Finalmente, convierte el número binario a decimal aplicando las 
    potencias de 2 correspondientes.

    Entradas:
        - Cadena de texto que representa un número binario de NUM_BITS bits.
    Salidas:
        - Valor decimal equivalente del número binario introducido.
*/
/***************************************************************************/

#include <iostream>
#include <string>
#include <cctype>  // Para isspace()

using namespace std;

int main () {
	
    const int NUM_BITS = 4;          // Número de bits esperados
    string valor_binario;            // Cadena introducida por el usuario

    bool longitud_ok;                // Si tiene el número correcto de bits
    bool es_binario;                  

    int longitud_valor_binario;       
    int num_bits;                    // Contador de bits válidos ('0' o '1')
	
	
	do {
		
		cout << "Introduce un numero en binario de " << NUM_BITS << " bits: ";
		getline(cin, valor_binario);
		
		num_bits = 0;
		es_binario = true;
		
		longitud_valor_binario = valor_binario.length();
	
		for (int i = 0; i < longitud_valor_binario && es_binario; i++) {
			char c = valor_binario.at(i);
			
			if (c != '0' && c != '1' && !isspace(c)) {
				es_binario = false;
			}
			
			// Contar solo los bits válidos (ignorando espacios)
			if (c == '0' || c == '1') {
                num_bits++;
            }
		}
		
		longitud_ok = (num_bits == NUM_BITS);
		
	} while (!longitud_ok || !es_binario);
	
    int potencia = 1;
    int decimal = 0;   // Resultado acumulado
    
    // Se recorre la cadena desde el final (bit menos significativo)
	for (int i = valor_binario.length() - 1; i >= 0; i--) {
		
		char c = valor_binario.at(i);
		
		// Ignorar espacios
		if(!isspace(c)) {
			int cifra = c - '0';
			decimal += cifra * potencia;
			potencia *= 2;	
		}
	}
	
	// ---------------------------------------------------------------------
    // Mostrar el resultado final
    // ---------------------------------------------------------------------
    
	cout << endl;
	cout << "Numero en decimal: "<< decimal;
	
	return 0;
}
