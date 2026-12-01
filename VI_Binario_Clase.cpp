/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa hace una serie de cuentas usando la clase binario cuyo esquema 
es el siguiente: 
	
	Bin
	
	- unsigned int valor_bin; // PRE: 0 <= valor_bin < 2^{32}-1
	
	+ Bin (void);
	+ Bin (unsigned int el_valor_inicial);
	+ Bin (string el_valor_inicial);
	
	+ void SetValor (unsigned int el_valor);
	+ void SetValor (string int el_valor);
	
	+ int MinNumBits (void);
	+ unsigned int GetValorDecimal (void);
	+ string ToString (int num_casillas);
	
	+ Bin Suma (Bin otro);
	+ Bin Resta (Bin otro);
	+ Bin AND (Bin otro);
	+ Bin OR (Bin otro);
	+ Bin DespDcha (int veces);
	+ Bin DespIzda (int veces);
	
	- string DecToBin (unsigned int num_decimal, int num_casillas);
	- unsigned int BinToDec (string cad);
*/
/******************************************************************************/

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

////////////////////////////////////////////////////////////////////////////////

class Lector {
	
	private:
		
		string titulo;
	
	public:
		
		// Creamos el constructor de nuestra clase
		Lector (string cad) :
			titulo (cad) {}
		
		// El método SetTitulo nos servirá para cambiar el dato miembro titulo
		// de un lector que necesite pedir varios datos
		void SetTitulo (string cad){
			
			titulo = cad;
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que calcula si un numero es entero o no.
		//
		// Parámetros: la cadena a leer.
		//
		// Devuelve: verdadero / falso.
		//
		/**********************************************************************/
		/**********************************************************************/
		bool EsEntero (string cadena) {
			
			int posicion = 0;
			char caracter;
			bool entero_bien = true;
			int longitud = cadena.length();
			
			// Admitimos el signo +
			if (cadena.at(posicion) == '+')
				posicion++;
				
			// Comprobamos si lo introducido son digitos	
			while (entero_bien && (posicion < longitud)){
				
				caracter = cadena.at(posicion);
				entero_bien = ((caracter >= '0') && (caracter <= '9'));
				posicion++;
			}
			
			return(entero_bien);
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que calcula si un numero es entero o no.
		//
		// Parámetros: el titulo/cadena a leer.
		//
		// Devuelve: el numero.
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
		// Metodo que calcula si un entero es menor o igual que otro.
		//
		// Parámetros: el titulo/cadena a leer y el numero de referencia.
		//
		// Devuelve: el numero.
		//
		/**********************************************************************/
		/**********************************************************************/	
		int LeeEnteroMenorOIgual (string titulo, int referencia){
		
			int numero;
			
			do{
				
				numero = LeeEntero(titulo);
				
			// Debemos de eliminar el cero y el uno, puesto que 2 <= n <= 5	
			} while (numero > referencia || numero == 0 || numero == 1);
			
			return (numero);
		}
		
		/**********************************************************************/
		//
		// Metodo que calcula si un entero esta comprendido en un rango.
		//
		// Parámetros: el titulo/cadena a leer y los numeros a comparar.
		//
		// Devuelve: el numero.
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
};

////////////////////////////////////////////////////////////////////////////////

class Bin {
	
	private:
		
		// PRE: 0 <= valor_bin < 2^{32}-1
		unsigned int valor_bin; 

	public:

		// Constructores
		Bin (void): valor_bin (0) {}
		
		Bin (unsigned int el_valor_inicial) {
			
			valor_bin = el_valor_inicial;
		};
		
		Bin (string el_valor_inicial) {
			
			valor_bin = stoi(el_valor_inicial);
		};

		// Metodos set
		void SetValor (unsigned int el_valor){
			valor_bin = stoi(DecToBin(el_valor,32));
		};
		
		void SetValor (string el_valor){
			valor_bin = stoi(el_valor);
		};
		
		string GetValor() {			
			return to_string(valor_bin);
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que devuelve el minimo numero de bits para representar 
		// un numero.
		//
		// Parámetros: el numero a estudiar.
		//
		// Devuelve: minino numero de bits.
		//
		/**********************************************************************/
		/**********************************************************************/
		int MinNumBits (void) {
			
			int minimo_numero_bits = 1;
				
			for (int i = 1; i < 32; i++) {
				if ((valor_bin >= pow (2, i)))
					minimo_numero_bits++;
			}
			
			return minimo_numero_bits;
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que devuelve el valor decimal del dato binario
		//
		/**********************************************************************/
		/**********************************************************************/
		unsigned int GetValorDecimal (void){
			
			return BinToDec(to_string(valor_bin));
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que devuelve el valor binario del dato decimal.
		//
		/**********************************************************************/
		/**********************************************************************/
		string GetValorBinario (int n){
			
			return DecToBin(n, MinNumBits());
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que suma dos numeros y devuelve el resultado.
		//
		/**********************************************************************/
		/**********************************************************************/
		Bin Suma (Bin otro){
			
			unsigned int operacion;
			cout << "Sumando " 
			<< GetValorDecimal() << " + " << (otro.GetValorDecimal()) << " = ";
			operacion = GetValorDecimal() + otro.GetValorDecimal();
			Bin nuevo_bin;
			
			nuevo_bin.SetValor(nuevo_bin.DecToBin(operacion, 100));
			
			return nuevo_bin;		
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que resta dos numeros y devuelve el resultado.
		//
		/**********************************************************************/
		/**********************************************************************/
		Bin Resta (Bin otro){
			
			Bin nuevo_bin;
			unsigned int operacion;
			cout << "Restando " 
			<< GetValorDecimal() << " - " << (otro.GetValorDecimal()) << " = ";
			
			if (GetValorDecimal() >= otro.GetValorDecimal()) {
				
				operacion = GetValorDecimal() - otro.GetValorDecimal();
				nuevo_bin.SetValor(nuevo_bin.DecToBin(operacion, 100));
			}			
			
			else {
				
				cout << "No se puede"<<endl;
				nuevo_bin.SetValor(0);
				
			}
				
			return nuevo_bin;		
		}
	
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que calcula la AND del primer numero.
		//
		/**********************************************************************/
		/**********************************************************************/
		Bin AND (Bin otro){
			
			string cad1, cad2;
			cad1 = to_string(valor_bin);
			cad2 = to_string(otro.valor_bin);
			int longitud_1 = cad1.length();
			int longitud_2 = cad2.length();
			
			// Igualamos los caracteres
			string ceros;
			
			if (cad1.length() > cad2.length()) {
							
				for (int i=0; i < longitud_1 - longitud_2; i++) {
				
					ceros += "0";
					}
				cad2 = ceros + cad2;
			}
			
			if (cad1.length() < cad2.length()) {	
						
				for (int i=0; i< longitud_2 - longitud_1; i++) 
					ceros += "0";
				cad1 = ceros + cad1;
			}			
			Bin nuevo_bin;
			string cadena_nuevo_bin;
			
			for (int i=0;i <= longitud_1-1; i++) {
				
				if ( cad1.at(i) == '1' && cad2.at(i)== '1' )					
					cadena_nuevo_bin += "1";				
				else cadena_nuevo_bin += "0";
			}	

			return cadena_nuevo_bin;
			
		}
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que calcula la OR del primer numero.
		//
		/**********************************************************************/
		/**********************************************************************/
		Bin OR (Bin otro){
			
			string cad1, cad2;
			cad1 = to_string(valor_bin);
			cad2 = to_string(otro.valor_bin);
			
			int longitud_1 = cad1.length();
			int longitud_2 = cad2.length();
			
			// Igualamos los caracteres
			string ceros;
			
			if (longitud_1 > longitud_2) {	
						
				for (int i=0; i< longitud_1 - longitud_2; i++) 
					ceros += "0";
				
				cad2 = ceros + cad2;
			}
			
			if (cad1.length() < cad2.length()) {
							
				for (int i=0; i< longitud_2 - longitud_1; i++) {
				
					ceros += "0";
					}
				cad1 = ceros + cad1;
			}			

			Bin nuevo_bin;
			string cadena_nuevo_bin;
			
			for (int i=0;i <= longitud_1-1; i++) {
				
				if ( cad1.at(i) == '1' || cad2.at(i)== '1' )				
					cadena_nuevo_bin += "1";				
				else cadena_nuevo_bin += "0";
			}	

			return cadena_nuevo_bin;
		}

		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que desplaza el bit n veces a la derecha.
		//
		/**********************************************************************/
		/**********************************************************************/

		Bin DespDcha (int veces){
			
			string ceros = "";
			
			for (int i=0;i <veces; i++)
				ceros += "0";
			
			ceros = to_string(valor_bin) + ceros;			
			SetValor(ceros);			
	
			return ceros;		
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que desplaza el bit n veces a la izquierda.
		//
		/**********************************************************************/
		/**********************************************************************/
		Bin DespIzda (int veces){
			
			string ceros = "";
			
			for (int i=0;i <veces; i++)
				ceros += "0";
			
			ceros = ceros + to_string(valor_bin) ;			
			SetValor(ceros);
			
			return ceros;	
		}

	private:
		
		/**********************************************************************/
		//
		// Método de cálculo: Convierte un numero decimal a binario.
		// 
		// PRE: numero >= 0.
		//
		/**********************************************************************/
		string DecToBin (unsigned int num_decimal, int num_casillas){
		
			string n_binario;
			int cifras;
		
			int n = num_decimal;	// Se trabaja con una copia de "n_decimal" 
		
			while (n != 0) { 
	
				// Se compara el bit menos significativo con 1  
				if (n & 1) 
					n_binario = "1" + n_binario;  	// Es 1
				else 
					n_binario = "0" + n_binario;	// No es 1 (es 0)
				
				n >>= 1; // Desplazar a la derecha n (n /= 2)
			}
		
			cifras = n_binario.length();
			
			for (int i = cifras; i < num_casillas; i++)
				n_binario = "0" + n_binario;

			return n_binario;
		}
		
		/**********************************************************************/
		//
		// Método de cálculo: Convierte un numero binario a decimal.
		// 
		// PRE: cifras == 0 || 1.
		//
		/**********************************************************************/
		unsigned int BinToDec (string n_binario){
			
			int bits = n_binario.length();
			
			int num_decimal = 0;
			int potencia = 1;
			
			for (int i = (bits - 1); i >= 0; i--){
				
				char num_cadena = n_binario.at(i);
			
				if (num_cadena == '1')
					num_decimal = num_decimal + 1 * potencia;
				
				/* Multiplicamos la potencia para obetener un número por el 
				que multiplicar el siguiente 1 del string */
				potencia = potencia * 2;
			}
			
			return num_decimal;
		}	
};

////////////////////////////////////////////////////////////////////////////////

int main(){ 

	string titulo;
	
	// Objeto lector
	Lector lector (titulo);
	
	// Entrada de datos
	int numero_1 = lector.LeeEntero("Introduzca un numero entero positivo: ");
	int numero_2 = lector.LeeEntero("Introduzca otro: ");
	cout << endl;
	
	// Primer numero
	Bin binario; 
	string numero_1_bin = binario.GetValorBinario(numero_1);
	string numero_2_bin = binario.GetValorBinario(numero_2);
	
	// Mostramos los datos introducidos en binario
	cout << "Primer numero en binario   " << numero_1_bin << endl;
	cout << "Segundo numero en binario : " << numero_2_bin << endl;
	
	binario.SetValor(numero_1_bin);
	
	// Segundo numero
	Bin otro;
	otro.SetValor(numero_2_bin);	
	
	// Suma de los dos numeros
	cout << endl;
	int suma_bin = stoi(binario.Suma(otro).GetValor());
	cout << suma_bin<< "(bin)"<< endl;
	
	// Resta de los dos numeros
	binario.SetValor(numero_1_bin);
	int resta_bin = stoi(binario.Resta(otro).GetValor());
	if (resta_bin != 0 )	
	cout << resta_bin << "(bin)"<<  endl;

	// Funciones AND/OR
	binario.SetValor(numero_1_bin);
	cout << endl;
	cout << "AND: " <<binario.AND(otro).GetValor() << endl;
	cout << "OR: " <<binario.OR(otro).GetValor();

	return 0;
}
