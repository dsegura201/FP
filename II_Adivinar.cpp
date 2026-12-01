/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    El programa genera un número aleatorio comprendido entre los valores 
    MIN y MAX (ambos incluidos). El usuario debe intentar adivinarlo 
    introduciendo números en ese rango.

    Tras cada intento, el programa informa si el número introducido es 
    mayor o menor que el número secreto. 

    El juego finaliza cuando se cumple una de las siguientes condiciones:
    
        1. El usuario acierta el número.
        2. El usuario decide abandonar, introduciendo un valor especial 
           denominado TERMINADOR.

    Entradas:
		- Números enteros introducidos por el usuario.
    Salidas:
        - Información sobre el progreso del juego y el resultado 
          final (acierto o salida voluntaria).
*/
/***************************************************************************/

#include <iostream>
#include <ctime> 
#include <cstdlib>

using namespace std;

int main() {
	
	// ---------------------------------------------------------------------
    // Declaración de constantes
    // ---------------------------------------------------------------------
    
    const int MIN = 1;           // Límite inferior del rango
    const int MAX = 10;          // Límite superior del rango
    const int NUM_VALORES = MAX - MIN + 1; // Cantidad de posibles valores
    const int TERMINADOR = -1;   // Valor especial para salir del juego
		
    // ---------------------------------------------------------------------
    // Inicialización del generador de números aleatorios
    // ---------------------------------------------------------------------
    
    time_t t; 
    srand(time(&t)); // Inicializa la semilla con la hora actual del sistema

    int incognita = (rand() % NUM_VALORES) + MIN; // Número secreto aleatorio
    
	int entrada;                  // Valor introducido por el usuario
    bool entrada_en_rango;        // Controla si el valor está dentro del rango

    cout << "*** ADIVINAR EL NUMERO ***" << endl;
    cout << "El numero esta entre " << MIN << " y " << MAX << "." << endl;
    cout << "Introduce " << TERMINADOR << " si deseas salir." << endl;
    cout << "**************************" << endl;
    cout << endl;
    
    // Lectura anticipada
    do {
        cout << "Introducir un numero entre " << MIN 
			 << " y " << MAX << ": ";
        cin >> entrada;

        entrada_en_rango = (entrada >= MIN && entrada <= MAX);

    } while (!entrada_en_rango && entrada != TERMINADOR);
    
    // Bucle principal
    while (entrada != TERMINADOR && entrada != incognita) {
    	
		if (entrada < incognita) {
        	cout << endl;
            cout << "El numero secreto es MAYOR que " 
				 << entrada << "." << endl;
            cout << endl;
        } 
        else {
        	cout << endl;
            cout << "El numero secreto es MENOR que " 
				 << entrada << "." << endl;
            cout << endl;
        }
        
        // Leer el siguiente
	    do {
	        cout << "Introducir un numero entre " << MIN 
				 << " y " << MAX << ": ";
	        cin >> entrada;
	
	        entrada_en_rango = (entrada >= MIN && entrada <= MAX);
	
	    } while (!entrada_en_rango && entrada != TERMINADOR); 
    }

    // Resultado final
    cout << endl;

    if (entrada == TERMINADOR)
        cout << "Has decidido salir. El numero era " 
			 << incognita << "." << endl;
    else
        cout << "Has acertado el número!!" << endl;

    cout << endl;
    cout << "Fin del juego. Gracias por jugar!";

    return 0;
}
