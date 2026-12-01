/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que cuenta el número de repeticiones consecutivas de caracteres 
    introducidos por el usuario hasta que aparece un carácter terminador '*'.

    Es decir, si la entrada es:
        a a a b b c c c c *

    El programa imprimirá:
        3 a 2 b 4 c

    Entradas:
        - Secuencia de caracteres (finaliza con '*')
    Salidas:
        - Secuencia de pares "número de repeticiones" y "carácter"
        
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S

using namespace std;

int main () {
	
	char entrada;                   // Carácter leído de la entrada
	const char TERMINADOR = '*';    
	
	// cout << "Entrada: " << endl;
	
	// Lectura anticipada 
	cin >> entrada;
	bool sigue_leyendo = (entrada != TERMINADOR);
	
	bool hay_datos = sigue_leyendo;  

	int contador = 0;        
	char anterior = entrada;  
	
	while(sigue_leyendo) {
		if (entrada == anterior) {
			contador++;
		}
		else {
			
			// Si cambia el carácter, mostramos el grupo anterior
			cout << contador << " " << anterior << " ";
			
			// Se actualizan los valores para el nuevo grupo.
			anterior = entrada;
			contador = 1;		
		}
		
		// Lectura anticipada: leer el siguiente carácter
		cin >> entrada;
		
		sigue_leyendo = (entrada != TERMINADOR);
	}
	
    // Tras salir del bucle, hay que imprimir el último grupo leído
	if (hay_datos) {
		cout << contador << " " << anterior;
	}
	
	return 0;
}
