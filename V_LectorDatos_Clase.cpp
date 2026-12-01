/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa realiza los siguientes procesos:

	1. Lectura de un entero
	2. Lectura de enteros acotados superior e inferiormente
	3. Lectura de un entero acotado inferiormente

Todo ello mediante el uso de clases y de distintas funciones que pueden verse 
a continuacion:

	1. int LeeEntero (string titulo)

	2. int LeeEnteroEnRango (string titulo, int menor, int mayor)

	3. int LeeEnteroMayorOIgual (string titulo, int referencia)

	4. double LeeReal (string titulo)
	
*/

/******************************************************************************/

#include <iostream>
#include <string>

using namespace std;


/******************************************************************************/
/**********************************CLASES**************************************/
/******************************************************************************/

class ClaseLector {
	
	private:
		
		string titulo;
		
	public:
		
		/**********************************************************************/
		/*******************************FUNCIONES******************************/
		/**********************************************************************/
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Funcion que calcula si un numero es entero o no
		//
		// Parámetros: la cadena a leer
		//
		// Devuelve: verdadero / falso
		//
		/**********************************************************************/
		/**********************************************************************/
		bool EsEntero (string cadena) {
			
			int posicion = 0;
			char caracter;
			bool entero_bien = true;
			
			// Admitimos el signo - y +
			if ((cadena.at(posicion) == '-') || (cadena.at(posicion) == '+'))
				posicion++;
				
			// Comprobamos si lo introducido son digitos	
			while (entero_bien && (posicion < cadena.length())){
				
				caracter = cadena.at(posicion);
				entero_bien = ((caracter >= '0') && (caracter <= '9'));
				posicion++;
			}
			
			return(entero_bien);
		}
		
		/**********************************************************************/
		/**********************************************************************/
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
			
		/**********************************************************************/
		/**********************************************************************/
		//
		// Funcion que calcula si un numero esta dentro de un intervalo
		//
		// Parámetros: la cadena a leer, maximo y minimo del intervalo
		//
		// Devuelve: el numero
		//
		/**********************************************************************/
		/**********************************************************************/
		int LeeEnteroEnRango (string titulo, int menor, int mayor) {
			
			int numero;
			
			do {
				
				numero = LeeEntero (titulo);
				
			} while ((numero < menor) || (numero > mayor));
			
			return (numero);
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Funcion que calcula si un numero es mayor o igual que otro
		//
		// Parámetros: la cadena a leer y el numero con el que se compara
		//
		// Devuelve: el numero
		//
		/**********************************************************************/
		/**********************************************************************/
		int LeeEnteroMayorOIgual (string titulo, int referencia) {
			
				int numero;
				
				do {
					
					numero = LeeEntero(titulo);
					
				} while (numero < referencia);
				
				return(numero);
		}	
		/**********************************************************************/
		/**********************************************************************/
		//
		// Funcion que devuelve la hora expresada de una forma mejor.
		//
		// Parámetros: horas, minutos y segundos.
		//
		// Devuelve: la hora.
		//
		/**********************************************************************/
		/**********************************************************************/
		string FormateaHora (string h, string m, string s){
			
			string separador = ":";
			string cero = "0";
			string diez = "10";
			
			if (h < diez)
				h = cero + h;
			
			if (m < diez)
				m = "0" + m;
			
			if (s < diez)
				s = "0" + s;
			
			// Resultado
			string hora = h+separador+m+separador+s;
			
			return hora;
		}	
};

int main (){

	cout.setf(ios::fixed);        // Notación de punto fijo
	cout.setf(ios::showpoint);    // Mostrar siempre decimales
	
	// Lectura de un entero	
	ClaseLector lector_temp;
	
	int temp = lector_temp.LeeEntero(("Introduzca la temperatura: "));
	
	cout << "Temperatura leida = " << temp << endl;
	cout << endl;
	

	// Lectura de enteros acotados superior e inferiormente
	ClaseLector lector_hora;
	
	string h = to_string (lector_hora.LeeEnteroEnRango
	(("Introduce las horas: "), 0, 23));
	string m = to_string (lector_hora.LeeEnteroEnRango
	(("Introduce los minutos: "), 0, 59));
	string s = to_string (lector_hora.LeeEnteroEnRango
	(("Introduce los segundos: "), 0, 59));
	
	string hora = lector_temp.FormateaHora(h, m, s);
	cout << "La hora introducida es: " << hora;
	cout << endl;
	
	// Lectura de un entero acotado inferiormente
	ClaseLector lector_ingreso;
	
	cout << endl;
	int ingreso = lector_ingreso.LeeEnteroMayorOIgual
	(("Cantidad a ingresar (>0): "), 0);
	
	cout << "Valor del ingreso = " << ingreso << "E"<< endl;

	return 0;
}
