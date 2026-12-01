/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 7
//
/*
    Programa que muestra un menú con tres opciones:

        [F] -> Calcular factorial de un número entero
        [P] -> Calcular una potencia de base real y exponente entero
        [X] -> Salir del programa

    El programa repite el menú hasta que el usuario decide salir. 

    Entradas:
        - Opción del menú: F, P o X
        - En caso de factorial: número entero  
        - En caso de potencia: base (real), exponente (entero)

    Salidas:
        - Resultado de la operación seleccionada
        - Mensajes informativos para el usuario
*/
/***************************************************************************/

#include <iostream>
#include <cmath>
#include <cctype>
#include <iomanip>

using namespace std;

/***************************************************************************/
// Función que calcula el factorial de un número natural n
//
// Parámetros:
//   n, número entero no negativo
//
// Devuelve:
//   El valor n!  
//
// PRE: 0 <= n <= TOPE
//
// NOTA: Para valores grandes (n > 20) se puede producir desbordamiento.
//
/***************************************************************************/	
long long Factorial (int n) {
    long long fact = 1; // solución para n == 0 y n == 1
    if (n > 1) {
        for (int i = 2; i <= n; i++)
            fact = fact * i;
    }
    return fact;
}

/***************************************************************************/
// Función que calcula la potencia de un número real elevado
// a un exponente entero:
//
//		base^exponente = base * base * ... * base  (exponente veces)
//
// Parámetros:
//   base       -> número real
//   exponente  -> número entero
//
// Devuelve:
//   Valor de base elevado a exponente (double)
//
// PRE: (base != 0 o exponente != 0)
/***************************************************************************/
double Potencia(double base, int exponente) {
	
	double resultado = 1;
	bool exponente_negativo = (exponente < 0);
	exponente = abs(exponente);
	
	for (int i = 0; i < exponente; i++) 
		resultado *= base;
	
	if (exponente_negativo) 
		resultado = 1.0 / resultado;
	
	return resultado;
}

/***************************************************************************/
// Función que muestra una pregunta de tipo sí/no y 
// devuelve la respuesta como valor lógico.
//
// Parámetros:
//   pregunta -> cadena con la pregunta a mostrar
//
// Devuelve:
//   true  si la respuesta es 'S' o 's'
//   false si la respuesta es 'N' o 'n'
/***************************************************************************/
bool LeeOpcion2Alternativas(string pregunta) {
	char respuesta;
	do {
		cout << pregunta;
		cin >> respuesta;
		respuesta = toupper(respuesta);
	} while (respuesta != 'S' && respuesta != 'N');
	return (respuesta == 'S');
}

/***************************************************************************/
/***************************************************************************/

int main () {

	char entrada;           		// Opción del menú
	bool entrada_ok;        	
	bool salir_menu = false; 		
	
    cout << "=========================================" << endl;
    cout << "     **  BIENVENIDO AL MENÚ   **" 			<< endl;
    cout << "=========================================" << endl;
    cout << " [F] -> Calcular factorial" << endl;
    cout << " [P] -> Calcular potencia" << endl;
    cout << " [X] -> Salir del programa" << endl;
    cout << "-----------------------------------------" << endl;
	
	while (!salir_menu) { 
		
		// Leer y validar la opción del menú
		do {
			cout << endl;
			cout << "Tu entrada: ";
			cin >> entrada;
			
			entrada = toupper(entrada);
			entrada_ok = (entrada == 'F' || entrada == 'P' || entrada == 'X');
		
		} while (!entrada_ok);
		
		switch(entrada) {
			
			//--------------------------------------------------------
			// Opción X -> Salir del programa  
			//--------------------------------------------------------
			
			case 'X':
				
				salir_menu = 
				LeeOpcion2Alternativas("Seguro que deseas salir? (S/N): ");
				
				break;
				
			//--------------------------------------------------------
			// Opción F -> Calcular factorial
			//--------------------------------------------------------
				
			case 'F': {
				
				const int TOPE = 20;	// Límite superior permitido
				int n;
				bool en_rango;
				
                cout << "Has elegido calcular un factorial." << endl;
                cout << endl;
                
                // Lectura validada de n
                do {
                	
                	cout << "Introducir un numero entero: (no mayor a " 
						 << TOPE << "): ";
                	cin >> n;
                	en_rango = (n >= 0 && n <= TOPE);
				} while (!en_rango);
				
				// Cálculo y salida
				long long factorial = Factorial(n);
				
				cout << endl;
				cout << "Resultado: " << n << "! = " << factorial << endl;
				
				break;
			}
			
			//--------------------------------------------------------
			// Opción P -> Calcular potencia
			//--------------------------------------------------------
			
			case 'P': {
				
				double x;  	// Base
				int n;     	// Exponente
				
				cout << endl;
                cout << "Has elegido calcular una potencia." << endl;
                cout << endl;
				
				bool indeterminado;
				
				// Lectura anticipada
				cout << "Introduce la base (valor real): ";
				cin >> x;
				cout << "Introduce el exponente (valor entero): ";
				cin >> n;
				
				indeterminado = (x == 0 && n == 0);
				
				while (indeterminado) {
					cout << endl;
				    cout << "AVISO: La operación 0^0 es indeterminada." << endl;
				    cout << "Por favor, introduce otros valores." << endl;
				    cout << endl;
					cout << "Introduce la base (valor real): ";
				    cin >> x;
				    cout << "Introduce el exponente (valor entero): ";
				    cin >> n;
				    indeterminado = (x == 0 && n == 0);
				}

				// Cálculo y salida
				double resultado = Potencia(x, n);
				
				cout << endl;
			    cout << "Resultado: " << x << "^" << n << " = " 
					 << resultado << endl;
			    cout << endl;
				
				break;
			}
		}	
	}
	
	cout << endl;
	cout << "Has salido del menú. ¡Hasta pronto!";	

	return 0;
}
