/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* Programa que genera un robot que se ubica en la posición pos,
donde 1 = f = 10 y 1 = c = 10. Luego, el robot ejecuta una serie de órdenes,
indicadas mediante un array ord de tipo char, con longitud lon.

Cada orden es una letra 'I', 'D', 'A' o 'B' indicando si el robot se mueve a la
izquierda, derecha, arriba o abajo.

Las posiciones válidas del robot cumplen que para cada posición pos sus
coordenadas (f, c) son correctas. Se dice que una serie de órdenes es correcta
si el robot nunca se sale de las posiciones válidas.

El programa pide la posición inicial pos (fila y columna, por separado) y la
secuencia de órdenes a ejecutar. 

*/
/******************************************************************************/

#include <iostream>
#include <iomanip>

using namespace std;

int main() { // Programa principal

	// Tablero
	const int NUMERO_FILAS = 10;
	const int NUMERO_COLUMNAS = 10;
	int tablero[NUMERO_FILAS+1][NUMERO_COLUMNAS+1];
	
	// Posición inicial del robot
	int pos_fila = 0;
	int pos_columna = 0;
	
	// Longitud de las órdenes
	int longitud = 6;
	char ord[longitud];
	
	string instruccion;
	string posiciones_visitadas;
	
	bool repeticion = true;
	bool incorrecto = false;
	
	// Contador de instrucciones válidas
	int contador = 0;
	
	// Ponemos el tablero a 0
	for (int i = 1;i <= NUMERO_FILAS; i++)
		for (int j = 1; j <= NUMERO_COLUMNAS; j++) 
			tablero[i][j] = 0;		
			
	tablero[pos_fila][pos_columna] = 1;
	
	// Filtro para que la posicion (x) no se salga del tablero
	do {
		
		cout << "Introduzca la posicion inicial (coordenada x <= 10): ";
		cin >> pos_fila;	
		
	} while (pos_fila > NUMERO_FILAS);
	
	// Filtro para que la posicion (y) no se salga del tablero
	do {
		
		cout << "Introduzca la posicion inicial (coordenada y <= 10): ";
		cin >> pos_columna;
		
	} while (pos_columna > NUMERO_COLUMNAS);	
		
	// Entramos por primera vez
	while (repeticion) {
		
		cout << "Introduzca las ordenes a ejecutar (A, B, I, D) (=6): ";
		cin >> instruccion;
		
		// Nos aseguramos que la instrucción recibida sea correcta
		if (instruccion.length() == longitud ) {
						
			for (int i = 0; i <= instruccion.length() - 1; i++){
				
				// Posibles instrucciones
				if (instruccion.at(i) == 'A' || instruccion.at(i) == 'B' || 
				instruccion.at(i) == 'I' ||instruccion.at(i) == 'D' ) {
					
					contador++;						// Actualizamos el contador
					ord[i] = instruccion.at(i);		// Guardamos la orden	
				}
				
				// Vuelve a pedirnos la instrucción
				if (contador == longitud)
					repeticion = false;		
			}				
		}
	}
	
	int pos_fila_comprobacion = pos_fila;			
	int pos_columna_comprobacion = pos_columna;		
	
	contador = 0;	// Reiniciamos el contador
	
	for (int i = 0; i < longitud; i++) {
		
		if (ord[i]=='B') pos_fila_comprobacion--;	 // Movemos hacia abajo
		if (ord[i]=='A') pos_fila_comprobacion++;	 // Movemos hacia arriba
		if (ord[i]=='I') pos_columna_comprobacion--; // Movemos hacia la izqda
		if (ord[i]=='D') pos_columna_comprobacion++; // Movemos hacia la drcha
		
		// Nos salimos del tablero
		if (pos_fila_comprobacion <= 0 || pos_fila_comprobacion > NUMERO_FILAS 
		|| pos_columna_comprobacion <= 0 
		|| pos_columna_comprobacion > NUMERO_COLUMNAS) 
		
			incorrecto = true;
				
		else {
			
			// Actualiamos el número de filas y el contador
			tablero[pos_fila_comprobacion][pos_columna_comprobacion]++;
			contador++;	
		}	
	}
	
	// Salida de datos
	cout << endl;
	cout << "Posicion inicial (x, y):" << setw(7)<<"(" << pos_fila <<", "
		 << pos_columna << ")" << endl;
		 
	cout << "Longitud de la instruccion: " << setw(3) << longitud << endl;
	
	cout << "Ordenes a ejecutar: " << setw(16) << instruccion;
	cout << endl;
	
	// Instrucciones correctas
	if  (!incorrecto) {
		
		cout << endl;
		cout << "La serie de ordenes es: " << setw(14) << "correcta"<< endl;
		cout << "Se ejecutaron: " << setw(16) << contador  << " ordenes"<<endl;
		cout << endl;
		cout << endl;
		
		// Figura
		cout << "\t: 1 2 3 4 5 6 7 8 9 10" << endl;
		
		for (int i = NUMERO_FILAS; i > 0; i--) {
			
			cout << i << "\t: ";
			
			for (int j=1; j <= NUMERO_COLUMNAS ; j++){
				// .
				if (tablero[i][j] == 0)
					cout << ". ";
				else
					cout << tablero[i][j] << " ";
			}
			cout <<endl;
		}	
	}
	
	// Instrucciones incorrectas (nos salimos del tablero)	
	else {
		cout << endl;
		cout << "La serie de ordenes es: " << setw(16) << "incorrecta"<< endl;
		cout << "Se ejecutaron: " << setw(16) << contador << " ordenes"<<endl;
	}		
	
	return 0;
}
