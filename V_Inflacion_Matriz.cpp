/******************************************************************************/

// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa solictia un número n de años (2 = n = 5) y muestra que pais
(España, Inglaterra, USA o Zona Euro) es el que

	1) Tiene el mayor IPC medio en n años y
	2) Tiene el menor IPC medio en n años. 

Se repite hasta introducir un valor de n negativo.

*/
/******************************************************************************/

#include <iostream>
#include <iomanip>

using namespace std;

// Creacion del struct InfoIPC
struct InfoIPC {
	
	int indice_pais; 			// 0 <= indice_pais <= NUM_PAISES
	double valor_medio_IPC; 	// Máximo ó mínimo IPC medio (valor)
	int anio_inicio; 			// Primer año del periodo
	int num_anios; 				// Número de años del periodo
	
};

// Creacion de la clase Lector
class ClaseLector {
	
	private:
	
		string titulo;
		
	public:
		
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
			int longitud = cadena.length();
			
			// Admitimos el signo - y +
			if ((cadena.at(posicion) == '-') || (cadena.at(posicion) == '+'))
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
		// Funcion que calcula si un numero es menor o igual que otro.
		//
		// Parámetros: el titulo/cadena a leer y el numero de referencia.
		//
		// Devuelve: el numero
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
};


// Creacion de la clase Gestor IPC
class ClaseGestorIPC {
	
	private:
	
		static const int PRIMER_ANIO = 2001;
		static const int ULTIMO_ANIO = 2021;

		static const int NUM_PAISES = 4;					// Total paises	
			
		static const int MAX_FILS = 21;						// Filas	
		static const int MAX_COLS = 4;						// Columnas	

	public:	
	
		static const double matriz[MAX_FILS][MAX_COLS];		// Matriz de datos
		static const string cabecera[MAX_COLS];				// Paises
	
		/**********************************************************************/
		/**********************************************************************/
		//
		// PRE: 0 <= indice <= NUM_PAISES.
		//
		// Funcion que devuelve un pais en funcion de su indice.
		//
		// Devuelve: el punto medio.
		//
		/**********************************************************************/
		/**********************************************************************/
		string NombrePais (int pais){
			
			string cadena;
			
			switch (pais) {		
				
				case 0: return cadena = "Espania";
				break;
				
				case 1: return cadena = "Inglaterra";
				break;
				
				case 2: return cadena = "Estados Unidos";
				break;
				
				case 3: return cadena = "Zona Euro";
				break;				
			}
			
			return cadena;
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// PRE: PRIMER_ANIO <= años_introducidos <= ULTIMO_ANIO
		//
		// PRE: 0 <= indice_pais <= NUM_PAISES.
		//
		// Funcion que calcula el valor del IPC.
		//
		// Parametros: años e indice del pais.
		//
		// Devuelve: el valor del IPC del pais en ese año.
		//
		/**********************************************************************/
		/**********************************************************************/
		double ValorIPC (int anio, int pais){
			
			anio = (2021 - anio);
			return ClaseGestorIPC::matriz[anio][pais];
		}
		
		/**********************************************************************/
		//
		// PRE: 0 <= indice_pais <= NUM_PAISES.
		//
		// PRE: PRIMER_ANIO <= el_primer_anio <= ULTIMO_ANIO.
		// 
		// PRE: 2 <= los_anios <= 5.
		//
		// Funcion que calcula el valor del IPC medio en un periodo.
		//
		// Parametros: indice del pais, primer año, años.
		//
		// Devuelve: el valor del IPC medio del pais en esos años.
		//
		/**********************************************************************/
		/**********************************************************************/
		double IPC_Medio_PaisPeriodo (int el_pais, int el_primer_anio, 
		int los_anios) {
			
			double media = 0;
			
			// Calculo de la media
			for (int i = el_primer_anio; i > el_primer_anio - los_anios; i--) 
				
				media += ValorIPC(i, el_pais) / los_anios;	
			
			return media;
		}
		
		/**********************************************************************/
		// 
		// PRE: 2 <= num_anios <= 5.
		//
		// Funcion que calcula el valor minimo IPC medio en un periodo de
		// todos los paises.
		//
		// Parametros: numero de años.
		//
		// Devuelve: el valor minimo IPC medio en un periodo de
		// todos los paises.
		//
		/**********************************************************************/
		/**********************************************************************/
		InfoIPC Info_IPC_MinMedio_Periodo (int num_anios){
			
			InfoIPC minimo[NUM_PAISES];
			double minimo_del_pais[NUM_PAISES];
			
			// Recorremos los paises (filas)			
			for (int pais = 0; pais < NUM_PAISES; pais++) {
			
				// Establecemos un minimo imposible	
				minimo_del_pais[pais]= 999;			
				
				// Recorremos años (columnas)
				for (int anios = ULTIMO_ANIO;
				anios >= PRIMER_ANIO + num_anios - 1; anios--){
					
					// Si el IPC medio en un periodo < que el minimo del pais
					if (IPC_Medio_PaisPeriodo (pais, anios, num_anios) 
					< minimo_del_pais[pais]) {
						
						minimo_del_pais[pais] = 
						IPC_Medio_PaisPeriodo(pais,anios,num_anios);						
						
						minimo[pais].valor_medio_IPC = 
						IPC_Medio_PaisPeriodo(pais,anios,num_anios);
							
					// Establecemos el indice, el año de inicio y el numero
					// de años transcurridos	
					minimo[pais].indice_pais = pais;	  // Indice
					minimo[pais].anio_inicio = anios;	  // Año de inicio
					minimo[pais].num_anios = num_anios;	  // Años transcurridos					
					}		
				}
			}
			
			// Indice imposible
			double indice_pais_menor = 999;
			
			int minimo_ipc;
			
			// Recorremos los paises
			for (int pais = 0; pais < NUM_PAISES; pais++){
				
				// Buscamos el minimo
				if (minimo_del_pais[pais] < indice_pais_menor) {
					
					indice_pais_menor = minimo_del_pais[pais];
					minimo_ipc = pais;
				}	
			}
			
			return minimo[minimo_ipc]; 
		}
		
		/**********************************************************************/
		// 
		// PRE: 2 <= num_anios <= 5.
		//
		// Funcion que calcula el valor maximo IPC medio en un periodo de
		// todos los paises.
		//
		// Parametros: numero de años.
		//
		// Devuelve: el valor maximo IPC medio en un periodo de 
		// todos los paises.
		//
		/**********************************************************************/
		/**********************************************************************/
		InfoIPC Info_IPC_MaxMedio_Periodo (int num_anios){
			
			InfoIPC maximo[NUM_PAISES];
			double maximo_del_pais[NUM_PAISES];
			
			// Recorremos los paises (filas)		
			for (int pais = 0; pais < NUM_PAISES; pais++) {
			
				// Establecemos un maximo imposible	
				maximo_del_pais[pais]= 0;	
				
				// Recorremos años (columnas)			
				for (int anios=ULTIMO_ANIO;
				anios >= PRIMER_ANIO + num_anios - 1; anios--){
					
					// Si el IPC medio en un periodo > que el maximo del pais
					if (IPC_Medio_PaisPeriodo (pais, anios, num_anios) >
					maximo_del_pais[pais] ) {
						
						maximo_del_pais[pais] =
						IPC_Medio_PaisPeriodo(pais,anios,num_anios);						
						
						maximo[pais].valor_medio_IPC =
						IPC_Medio_PaisPeriodo(pais,anios,num_anios);	
						
						// Establecemos el indice, el año de inicio y el numero
						// de años transcurridos
						maximo[pais].indice_pais = pais;      // Indice
						maximo[pais].anio_inicio = anios;     // Año de inicio
						maximo[pais].num_anios = num_anios;   // Años transc. 											
					}		
				}
			}
			
			// Indice imposible
			double indice_pais_mayor = 0;
			
			int maximo_ipc;
			
			// Recorremos los paises
			for (int pais = 0; pais < NUM_PAISES; pais++){
				
				// Buscamos el maximo
				if (maximo_del_pais[pais] > indice_pais_mayor) {
					
				indice_pais_mayor = maximo_del_pais[pais];
				maximo_ipc = pais;
				
				}	
			}
			
			return maximo[maximo_ipc]; 
		}
		/**********************************************************************/
		//
		// Funcion que devuelve todos los datos requeridos segun el struct.
		// todos los paises.
		//
		// Parametros: pais
		//
		// Devuelve: nombre del pais, valor del IPC, años transcurridos.
		//
		/**********************************************************************/
		/**********************************************************************/
		void Imprime (InfoIPC pais) {
	
			cout << NombrePais(pais.indice_pais) << endl;
			
			cout << "Su valor es:         " 
			<< setprecision(2) << pais.valor_medio_IPC << "%" << endl;
			
			cout << "Entre anios:         " 
			<< pais.anio_inicio-pais.num_anios+1 
			<< "-" << pais.anio_inicio<<endl;
		}
};

/******************************************************************************/
// Constante estáticas NO enteras
const double ClaseGestorIPC::matriz[MAX_FILS][MAX_COLS] = {
			{6.5,		5.4, 		7.0, 		5.0}, 		// 2021
			{-0.5, 		0.6, 		1.4, 		-0.3}, 		// 2020
			{0.8, 		1.3, 		2.3, 		1.3}, 		// 2019
			{1.2, 		2.1, 		1.9, 		1.5}, 		// 2018
			{1.1, 		2.9, 		2.1, 		1.3}, 		// 2017
			{1.6, 		1.6, 		2.1, 		1.1}, 		// 2016
			{0.0, 		0.23, 		0.7, 		0.2}, 		// 2015
			{-1.0, 		0.55, 		0.8, 		-0.2}, 		// 2014
			{0.3, 		2.0, 		1.5, 		0.8}, 		// 2013
			{2.9, 		2.71, 		1.7, 		2.2}, 		// 2012
			{2.4, 		4.2, 		3.0, 		2.8}, 		// 2011
			{3.0, 		3.73, 		1.5, 		2.2}, 		// 2010
			{0.8, 		2.83, 		2.7, 		0.9}, 		// 2009
			{1.4, 		3.11, 		0.1, 		1.6}, 		// 2008
			{4.2, 		2.12, 		4.1, 		3.1}, 		// 2007
			{2.7, 		2.97, 		2.5, 		1.9}, 		// 2006
			{3.7, 		1.92, 		3.4, 		2.2}, 		// 2005
			{3.2, 		1.64, 		3.3, 		2.4}, 		// 2004
			{2.6, 		1.25, 		1.9, 		2.0}, 		// 2003
			{4.0, 		1.69, 		2.4, 		2.3}, 		// 2002
			{2.7, 		1.07, 		0.6, 		2.1}}; 		// 2001
			
/******************************************************************************/
// Programa principal
int main () {
	
	// Creacion del objeto gestor
	ClaseGestorIPC gestor;
	ClaseLector lector;
	
	int anios;
	int anio_tope = 5;
	
	// Entrada de datos
	anios =
	lector.LeeEnteroMenorOIgual
	(("Introduce un numero de anios entre 2 <= n <= 5 "
	"(< 0 para terminar): "), anio_tope);
	
	// Repetir hasta introducir un año negativo
	while (anios >= 2) {
		
		// Salida de datos
		cout << endl;
		cout << "Pais con menor IPC:  ";
		InfoIPC minimo = gestor.Info_IPC_MinMedio_Periodo(anios);
		gestor.Imprime(minimo);
		
		cout << endl;
		cout << "Pais con mayor IPC:  ";
		InfoIPC mayor = gestor.Info_IPC_MaxMedio_Periodo(anios);
		gestor.Imprime(mayor);
		
		cout 
		<< "------------------------------------------------------------------"
		<< "---";
		cout << endl;
		
		anios =
		lector.LeeEnteroMenorOIgual
		(("Introduce un numero de anios entre 2 <= n <= 5 "
		"(< 0 para terminar): "), anio_tope);  
	};
	
	cout << endl;
	cout << "El programa ha terminado.";
	
	return 0;
}
