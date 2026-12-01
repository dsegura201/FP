#include <iostream>
#include <iomanip>
#include <cstdlib>

using namespace std;

int main() {
	
	
	
	// RECORDAR LAS RECOMENDACIONES DEL CORTIJO QUE ESTAN EN EL WORD + 
	// EN EL TXT-> HAY INDICACIONES (METERLAS AL WORD) 
	// Y HAY EJS RESULETOS TAMBIEN (UTILES ESTUDIAR)
	
	
	// antes se seguir con el resto de programas (el jueves seguire)
	// ver videos + tema2 entero y hacer los apuntes!!!!!!
	
	
	
	
	
	
    // Constantes de control
    const int FACTOR_MULTIPLICANDO = 2; // Se usa para dividir

    const int PARADA = 1;

    int iteracion = 1;
    int resultado = 0;
    
    int multiplicando, multiplicador;
    
    cout << "Introduzca un numero: ";
    cin >> multiplicando;
    
    cout << "Introducir otro: ";
    cin >> multiplicador;
    
    // Copias de trabajo (no modificar los originales)
    int multiplicando_copia = multiplicando;
    int multiplicador_copia = multiplicador;

    // Determinar signos
    bool multiplicando_negativo = (multiplicando_copia < 0);
    bool multiplicador_negativo = (multiplicador_copia < 0);

    bool hay_negativo = (multiplicando_negativo || multiplicador_negativo);
    bool ambos_negativos = (multiplicando_negativo && multiplicador_negativo);

    // Trabajar con valores absolutos
    if (multiplicando_negativo) multiplicando_copia = abs(multiplicando_copia);
    if (multiplicador_negativo) multiplicador_copia = abs(multiplicador_copia);

    // Mostrar encabezado
    cout << endl;
    cout << endl;
    cout << left
         << setw(12) << "Iteracion"
         << setw(18) << "Multiplicando"
         << setw(18) << "Multiplicador"
         << endl;

    // Bucle principal del algoritmo ruso
    while (multiplicando_copia >= PARADA) {
        cout << left
             << setw(12) << iteracion
             << setw(18) << multiplicando_copia
             << setw(18) << multiplicador_copia;

        if (multiplicando_copia % 2 != 0) {
            resultado += multiplicador_copia;
            cout << "<-- se suma";
        }

        // Dividir y duplicar según sus factores
        multiplicando_copia /= FACTOR_MULTIPLICANDO;
        multiplicador_copia += multiplicador_copia; // duplicar sin usar '*'
        iteracion++;

        cout << endl;
    }

    // Ajustar signo final
    if (hay_negativo && !ambos_negativos) {
        resultado = 0 - resultado; // invertir signo sin usar '*'
    }

    cout << endl;
    cout << endl;
    cout << "Resultado de multiplicar: "
         << multiplicando << " * " << multiplicador
         << " = " << resultado;

    return 0;
}
