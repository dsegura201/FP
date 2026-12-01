/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
	Programa que convierte un número binario de 4 bits a su valor decimal.
   
	Funcionamiento:
		- Se lee una cadena binaria de longitud fija (4 bits).
		- Se comprueba que la longitud sea correcta.
		- Se verifica que cada carácter sea '0' o '1'.
		- Si la cadena es válida, se convierte el binario a decimal
		 multiplicando cada bit por su potencia de 2 correspondiente.
   
	Ejemplo:
		Entrada:  1011
		Salida:   11
*/
/***************************************************************************/

#include <iostream>   // Recursos de entrada/salida  

using namespace std;

int main() {

    // ---------------------------------------------------------------------
    // Declaración de variables
    // ---------------------------------------------------------------------
	
	string binario;                   // Cadena que almacenará el número binario
    
    const int LONGITUD = 4;           // Número fijo de bits que debe tener 
		
	int potencia = 1;                 		// Potencia inicial = 2^0
	int decimal = 0;                 		// Resultado final 
	int posicion_actual = LONGITUD - 1;		// (bit menos significativo)

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------

	cout << "Ingrese un numero binario de " << LONGITUD << " bits: ";
    cin >> binario;
    
    // Comprobar que la longitud de la cadena es la esperada
    int longitud_binario = binario.length();
    bool longitud_correcta = (longitud_binario == LONGITUD);
    
    bool binario_correcto = true;
    
    // Variables para almacenar cada bit convertido a entero
    int c0, c1, c2, c3;
    
    // ---------------------------------------------------------------------
    // Validación de caracteres y conversión a enteros
    // ---------------------------------------------------------------------
    
    if (longitud_correcta) { 
    
        // Solo se validan los bits si la longitud es correcta
        // Extraemos cada carácter de derecha a izquierda
        
		c0 = binario.at(posicion_actual) - '0';
        posicion_actual--;
		
		c1 = binario.at(posicion_actual) - '0';
		posicion_actual--;
		
		c2 = binario.at(posicion_actual) - '0';
		posicion_actual--;
				
		c3 = binario.at(posicion_actual) - '0';
		posicion_actual--;

        // Comprobamos si cada valor es 0 o 1 (válido)
        if ((c0 != 0 && c0 != 1) || 
            (c1 != 0 && c1 != 1) ||
            (c2 != 0 && c2 != 1) || 
            (c3 != 0 && c3 != 1)) {
            binario_correcto = false;
        }
    }
	
    // Validación global 
	bool todo_ok = (longitud_correcta && binario_correcto);
    
    // ---------------------------------------------------------------------
    // Cálculo del valor decimal
    // ---------------------------------------------------------------------
    
	cout << endl;
    
	if (todo_ok) {
    	
    	// De derecha a izquierda 
    	
		// Cualquier generalización implica copiar y pegar codigo al no 
		// usar un bucle
    	
    	decimal += c0 * potencia;   // Bit 0 (2^0)
    	potencia *= 2;
    	
    	decimal += c1 * potencia;   // Bit 1 (2^1)
    	potencia *= 2;
    	
    	decimal += c2 * potencia;   // Bit 2 (2^2)
    	potencia *= 2;
    	
    	decimal += c3 * potencia;   // Bit 3 (2^3)
    	potencia *= 2;
    	
    	// Mostrar el resultado final
    	cout << "El numero decimal es: " << decimal;
    }	
	else {
        
		if (!longitud_correcta) {
			cout << "Error: el valor binario no tiene longitud " << LONGITUD;
		}
		else {
			cout << "Error: la entrada introducida no se" 
			<< " corresponde con un valor binario";
		}
	}

    return 0;
}
