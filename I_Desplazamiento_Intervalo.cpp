/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3
//
/*
    Programa que desplaza un número dentro de un intervalo [min, max] de 
    forma circular. 

    Funcionamiento:
    - Se pide al usuario un valor mínimo y un valor máximo que definen 
      el intervalo.
    - Se pide un número dentro de ese intervalo y un valor de desplazamiento.
    - El programa calcula la posición relativa del número, aplica el 
      desplazamiento y coloca el valor dentro de los límites.

    Entradas: mínimo, máximo, número inicial y desplazamiento.
    Salidas: intervalo, número inicial, desplazamiento aplicado y resultado.
*/
/***************************************************************************/

#include <iostream>

using namespace std;

int main () {
	
	// ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    int min, max, numero, a_desplazar;

    // Pedimos los datos al usuario
    cout << "Introduce el valor minimo: ";
    cin >> min;

    cout << "Introduce el valor maximo: ";
    cin >> max;

    cout << "Introduce el numero: ";
    cin >> numero;

    cout << "Introduce el desplazamiento: ";
    cin >> a_desplazar;

	// ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    
    // Longitud del intervalo 
    int longitud = max - min + 1;

    // Índice relativo del número dentro del intervalo
    int indice = numero - min;

    // Aplicamos el desplazamiento lo ajustamos con módulo
    // Esto hace que el valor "gire" dentro del intervalo 
    int nuevo_indice = (indice + a_desplazar) % longitud;

    // Calculamos el nuevo número sumando el índice desplazado al mínimo
    int resultado = min + nuevo_indice;

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    
	cout << endl;
    cout << "**** RESULTADOS ****" << endl;
    cout << "Intervalo: [" << min << ", " << max << "]" << endl;
    cout << "Numero: " << numero << endl;
    cout << "Desplazamiento: " << a_desplazar << endl;
    cout << "Resultado: " << resultado << endl;
	cout << "*******************";
    return 0;
}
