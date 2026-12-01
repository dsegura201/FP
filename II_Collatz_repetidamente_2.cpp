/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que calcula la secuencia de Collatz para números introducidos 
    por el usuario hasta que se escriba la palabra "FIN".

    La secuencia de Collatz se genera aplicando las siguientes reglas:
        - Si el número es par se divide entre 2.
        - Si el número es impar se multiplica por 3 y se le suma 1.
        - El proceso se repite hasta alcanzar el valor 1.

    El programa:
        1. Pide al usuario una base positiva (en forma de cadena de texto).
        2. Comprueba que la cadena representa un número entero positivo.
        3. Calcula la secuencia de Collatz y su longitud.
        4. Permite repetir el proceso hasta introducir la palabra "FIN".

    Entradas:
        - Cadenas de texto (números enteros positivos o "FIN").
    Salidas:
        - La secuencia completa y su longitud para cada número válido.
        - Ignora entradas no válidas o el valor 0.
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

int main() {
	
    const string TERMINADOR = "FIN";  // Palabra que indica el fin del programa
    string entrada;
    int entrada_entera;

	// Lectura anticipada: primer valor antes del bucle
    cout << "Introduzca base (" << TERMINADOR << " para finalizar): ";
    getline(cin, entrada);
	
	bool sigue_leyendo = (entrada != TERMINADOR); // Control de finalización

    // Comprobamos si no es FIN antes de convertir
    while (sigue_leyendo) {
    	
    	int longitud = entrada.length();
    	bool es_entero_positivo = true;
    	
    	// Verificar que todos los caracteres sean dígitos y que 
		// el número no sea cero.
    	for (int i = 0; i < longitud && es_entero_positivo; i++) {
    		char c = entrada.at(i);
    		
			// Si algún carácter no es dígito o el número es 0, no es válido
    		if (!isdigit(c) || (longitud == 1 && c == '0')) {
                es_entero_positivo = false;
            }
		}
		
		// Si la entrada es válida (entero positivo), procesar la secuencia
		if (es_entero_positivo) {
			
			entrada_entera = stoi(entrada); 	// convertir a entero
			
			int base = entrada_entera;			// Valor inicial de la secuencia
            string cadena = to_string(base);
            int longitud = 1;					// Contador de términos

            // Calcular secuencia de Collatz
            while (base != 1) {
                if (base % 2 == 0)
                    base /= 2;
                else {
                	base *= 3;
                    base++;
				}
                cadena += ", " + to_string(base);
                longitud++;
            }

            // Mostrar resultados
            cout << endl;
            cout << "Calculando secuencia de Collatz con base " 
				 << entrada_entera << endl;
            cout << "Collatz(" << entrada_entera << ") = { " 
				 << cadena << " }." << endl;
            cout << "Longitud = " << longitud << endl << endl;
        }

        // Pedir siguiente número o FIN
        cout << "Introduzca base (" << TERMINADOR << " para finalizar): ";
        getline(cin, entrada);
        
        // Actualizar condición 
        sigue_leyendo = (entrada != TERMINADOR);
    }

    return 0;
}
