/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa calcula el precio final de un producto a partir de su precio
inicial, de un incremento fijo mensual y de un número de meses. El programa irá
mostrando, mes a mes, el precio del producto. */

/******************************************************************************/

#include <iostream> 
#include <string>

using namespace std;

/******************************************************************************/
/***********************************CLASES*************************************/
/******************************************************************************/

class ClaseDinero {
	
	private:
		
		int euros;
		int centimos;
	
		// Método que se encarga de ajustar el dinero
		void Ajustar (int euros_introducidos, int centimos_introducidos) {
			
			centimos = centimos_introducidos%100;
			euros = euros_introducidos + centimos_introducidos/100;
		}

	public: 
	
		// Creamos un constructor para inicializar los euros y los centimos
		ClaseDinero (int euros_inic, int centimos_inic):
			
				euros (euros_inic), centimos (centimos_inic) {
					
				Ajustar (euros, centimos);
			}
			
		/**********************************************************************/
		// Funcion que incrementa el valor inicial introducido.
		//
		// Parámetros: incremento.
		//
		// Devuelve: valor incrementado en su rango.

		/**********************************************************************/
		void Incremento (double incremento) {
			
			centimos = centimos + (incremento - int(incremento))*100;
			euros = euros + int(incremento);
			
			Ajustar (euros, centimos);
		}
		
		/**********************************************************************/
		// Funcion que devuelve la cadena siguiente:
		//
		// Devuelve: la cadena.
		/**********************************************************************/
		string ToString () {
			string cad;
			
			cad = to_string(euros) + " euros y " + to_string(centimos) + 
			" céntimos";
			
			return(cad);
		}		
};

/******************************************************************************/
/********************************FUNCIONES*************************************/

/******************************************************************************/
/******************************************************************************/
//
// Funcion que calcula si un numero es entero o no
//
// Parámetros: la cadena a leer
//
// Devuelve: verdadero / falso
//
/******************************************************************************/
/******************************************************************************/
bool EsEntero (string cadena) {
	
	int posicion = 0;
	char caracter;
	bool entero_bien = true;
	
	// Admitimos el signo +
	if ((cadena.at(posicion) == '+'))
		posicion++;
		
	// Comprobamos si lo introducido son digitos	
	while (entero_bien && (posicion < cadena.length())){
		
		caracter = cadena.at(posicion);
		entero_bien = ((caracter >= '0') && (caracter <= '9'));
		posicion++;
	}
	
	return(entero_bien);
}

/******************************************************************************/
/******************************************************************************/
//
// Funcion que calcula si un numero es entero o no
//
// Parámetros: el titulo/cadena a leer
//
// Devuelve: el numero
//
/**********************************************************************/
/**********************************************************************/	
int LeeEntero (string titulo) {
			
	string numero; // Usamos string, ya que el numero puede tener signo	
	
	do {

		cout << titulo;
		getline (cin, numero);
			
	} while (!EsEntero(numero));
	
	return(stoi(numero));
}

/******************************************************************************/
/*****************************PROGRAMA PRINCIPAL*******************************/
/******************************************************************************/
int main() {

	int euros = LeeEntero(("Introduzca los euros: "));
	int centimos = LeeEntero(("Introduzca los centimos: "));
	int meses = LeeEntero(("Introduzca los meses: "));
	
	// Declaracion de datos
	double incremento;
	
	// Filtro para el incremento
	do {
		
		cout << "Introduzca el incremento fijo a aplicar: ";
		cin >> incremento;
		
	} while (incremento <= 0);

	// Creación del objeto dinero
	ClaseDinero dinero (euros, centimos);
	
	// Enseñamos los datos introducidos
	cout << endl;
	cout << "El dinero introducido es: " << dinero.ToString() << endl;
	cout << endl;
	
	// Vamos aplicando el incremento
	for (int i = 0; i < meses; i++){
		
		dinero.Incremento(incremento);
		cout << "El incremento es de "
			 << dinero.ToString() << " en el mes " << i + 1;
		cout << endl;
	}
	
	return 0;
}	
