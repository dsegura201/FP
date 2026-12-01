/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 7
//
/*
    Programa que determina si dos números naturales son amigos y, 
    posteriormente, busca si existe algún número amigo de un valor dado
    dentro de un intervalo centrado en dicho número.

    Definición:
      - Dos números a y b son amigos si la suma de los divisores propios 
        de a (sin incluir el 1) más 1 es igual a b, y viceversa.
        Ejemplo: (220, 284).

    Entradas:
      - Tres números naturales introducidos por teclado.
    
    Salidas:
      - Mensajes indicando si los números son amigos.
      - Resultado de la búsqueda en el intervalo.
*/
/***************************************************************************/

#include <iostream>

using namespace std;

/***************************************************************************/
// Función que calcula la suma de los divisores propios de un número n,
// excluyendo el 1 y el propio número.
//
// Parámetros:
//   n, número natural.
//
// Devuelve:
//   La suma de los divisores propios de n.
/***************************************************************************/
int SumarDivisoresPropios(int n) {
    int suma = 0;

    for (int i = 2; i < n; i++) {
        if (n % i == 0)
            suma += i;
    }

    return suma;
}

/***************************************************************************/
// Función que determina si dos números son amigos.
//
// Parámetros:
//   a, b, números naturales a comprobar.
//
// Devuelve:
//   true,  si son amigos.  
//   false, en caso contrario.
/***************************************************************************/
bool sonAmigos(int a, int b) {

    int suma_divisores_a = SumarDivisoresPropios(a);
    int suma_divisores_b = SumarDivisoresPropios(b);

    bool son_amigos = 
        (suma_divisores_a + 1 == b) && (suma_divisores_b + 1 == a);

    return son_amigos;
}

/***************************************************************************/
// Función que busca si existe un número amigo de centro en el intervalo
// [centro - radio, centro + radio].
//
// Parámetros:
//   centro, centro del intervalo.
//   radio, radio del intervalo.
//   amigo_encontrado, variable de salida con el número amigo encontrado.
//
// Devuelve:
//   true,  si se encuentra un número amigo de centro.
//   false, si no existe ningún número amigo en el intervalo.
/***************************************************************************/
bool hayAmigoIntervalo(int centro, int radio, int &amigo_encontrado) {
	
	int minimo = centro - radio;
	int maximo = centro + radio;
	
	if (minimo < 1) minimo = 1; // los números naturales comienzan en 1
	
	bool encontrado = false;
    int i = minimo;

    while (i <= maximo && !encontrado) {
        if (i != centro && sonAmigos(centro, i)) {
            encontrado = true;
            amigo_encontrado = i; // guardar el número amigo encontrado
        }
        else {
        	i++;	
		} 
    }
	return encontrado;
}

int main() {
	
    int a, b, n;
    
    // ------------------------------------------------------------
    // PRIMERA PARTE
    // ------------------------------------------------------------
    
    do {
        cout << "Introduce el primer numero natural (mayor que 0): ";
        cin >> a;
    } while (a <= 0);

    do {
        cout << "Introduce el segundo numero natural (mayor que 0): ";
        cin >> b;
    } while (b <= 0);
    
    cout << endl;

    if (sonAmigos(a, b))
        cout << a << " y " << b << " son amigos." << endl;
    else
        cout << a << " y " << b << " NO son amigos." << endl;

	cout << endl;
	
	// ------------------------------------------------------------
    // SEGUNDA PARTE
    // ------------------------------------------------------------
	
    do {
        cout << "Introduce otro numero natural n (mayor que 0): ";
        cin >> n;
    } while (n <= 0);

    int radio = n / 3;
    int amigo; 
	
	int limite_inferior = n - radio;
    int limite_superior = n + radio;

    if (limite_inferior < 1) limite_inferior = 1;  

    if (hayAmigoIntervalo(n, radio, amigo))
        cout << "El numero amigo de " << n
             << " en el intervalo [" << limite_inferior
             << ", " << limite_superior << "] es " << amigo << "." << endl;
    else
        cout << "No existe ningun numero amigo de " << n
             << " en el intervalo [" << limite_inferior
             << ", " << limite_superior << "].";

    return 0;
}
