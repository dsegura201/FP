/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
   Programa que lee un número entero positivo y genera otro número 
   intercambiando la primera y la última cifra. 
   
   Ejemplo:
       original = 12345
       nuevo    = 52341

   Después, se comparan los dos números (original y nuevo) para indicar 
   si el primero es menor, igual o mayor que el segundo.

   Entradas:
      - Un número entero positivo.

   Salidas:
      - El número original.
      - El número resultante tras intercambiar la primera y última cifra.
      - Comparación entre ambos (menor, igual o mayor).
*/
/***************************************************************************/

#include <iostream>

using namespace std;

int main() {
	
    // ---------------------------------------------------------------------
    // Constantes para posiciones y longitudes de extracción
    // ---------------------------------------------------------------------
    
	const int POS_PRIMERA = 0;   // posición de la primera cifra en el string
    const int LONG_PRIMERA = 1;  // longitud de la primera cifra
    const int LONG_ULTIMA  = 1;  // longitud de la última cifra
    const int POS_SEGUNDA  = POS_PRIMERA + 1;  // posición de la segunda cifra 
    
    // ---------------------------------------------------------------------
    // Variables
    // ---------------------------------------------------------------------
    
	int original;  // número introducido por el usuario
    int nuevo;     // número resultante tras el intercambio
	
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introducir un numero entero positivo: ";
    cin >> original;
	
    // ---------------------------------------------------------------------
    // Cálculos:  
    // ---------------------------------------------------------------------
    
	string aux = to_string(original);   // convertir el número en string
    int longitud = aux.length();        // longitud del número (en dígitos)
	
    // Extraer primera y última cifra como strings
    string primera_cifra = aux.substr(POS_PRIMERA, LONG_PRIMERA);
    string ultima_cifra  = aux.substr(longitud - LONG_ULTIMA, LONG_ULTIMA);
	
    // Extraer la parte central del número (sin la primera ni la última cifra)
    string medio = aux.substr(POS_SEGUNDA, longitud - 2);

    // Reconstrucción del nuevo número con primera <=> última intercambiadas
    string nuevo_string = ultima_cifra + medio + primera_cifra;
    nuevo = stoi(nuevo_string);   
	
    // ---------------------------------------------------------------------
    // Resultados: 
    // ---------------------------------------------------------------------
    
	cout << endl;
    cout << "Numero original: " << original << endl;
    cout << "Numero nuevo intercambiando la primera y ultima cifra: " 
         << nuevo << endl;
	
    // ---------------------------------------------------------------------
    // Comparaciones lógicas
    // ---------------------------------------------------------------------
    
	bool es_menor    = ((original - nuevo) < 0);
    bool son_iguales = ((original - nuevo) == 0);
    bool es_mayor    = ((original - nuevo) > 0);
	
    cout << endl;
    
	cout << "La primera cifra de ORIGINAL es menor que su ultima: " 
         << boolalpha << es_menor << endl;
    cout << "La primera cifra de ORIGINAL es igual a su ultima: " 
         << boolalpha << son_iguales << endl;
    cout << "La primera cifra de ORIGINAL es mayor que su ultima: " 
         << boolalpha << es_mayor;

    return 0;
}
