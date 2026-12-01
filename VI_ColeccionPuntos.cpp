/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa lee un número indeterminado de datos de tipo Punto2D de manera 
que termine la lectura si el usuario escribe FIN cuando el programa le pide la 
abscisa de un nuevo punto.
 
Los puntos leídos los almacena en un objeto ColeccionPuntos2D. 

A continuación pide los datos necesarios, y crea un objeto Circunferencia,
y finalmente muestra cuáles de los puntos almacenados en la colección
ColeccionPuntos2D está en el círculo delimitado por la circunferencia. */

/******************************************************************************/

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

/////////////////////////////////////////////////////////////////////////////

class Punto2D {

	private:
	
		// Coordenadas
		double x;
		double y;
		
	public:
		
		Punto2D ():
			x(0), y(0) {}
			
		/**********************************************************************/
		//
		// Método Set para fijar simultaneamente las coordenadas. 
		//
		// Recibe: abscisaPunto y ordenadaPunto, la abscisa y ordenada, 
		// 		   respectivamente del punto que se está modificando.
		//
		/**********************************************************************/
		void SetCoordenadas (double abscisa, double ordenada) {
			
			x = abscisa;
			y = ordenada;
		}
		
		/**********************************************************************/
		// Constructor con argumentos.
		//
		// Recibe: abscisaPunto y ordenadaPunto, la abscisa y ordenada, 
		//         respectivamente del punto que se está creando.
		//
		/**********************************************************************/
		Punto2D (double abscisa, double ordenada) {
			
			SetCoordenadas (abscisa, ordenada);
		}
		
		void SetX(double abscisa){
			x = abscisa;
		}
		
		void SetY(double ordenada){
			y = ordenada;
		}
		
		
		/**********************************************************************/
		//
		// Métodos Get para leer las coordenadas
		//
		/**********************************************************************/
		
		double GetX (){
			
			return x;
		}
		
		double GetY (){
			
			return y;
		}

		/**********************************************************************/
		// Calcula la distancia Euclídea del punto (objeto implícito) a otro que 
		// se recibe como argumento. 
		//
		// Recibe: otro, el punto respecto al cual que se quiere calcular la 
		// 	       distancia euclídea.
		//
		// Devuelve: la distancia entre los dos puntos. 
		//
		/**********************************************************************/
		double DistanciaEuclidea (Punto2D otro) {
			
			double dif_x = pow (x - otro.x, 2);
			double dif_y = pow (y - otro.y, 2);
	
			return (sqrt(dif_x + dif_y));
		}
	
		/**********************************************************************/
		string ToString (){
			
			return ("["+to_string(x)+", "+to_string(y)+"]");
		}
};

/////////////////////////////////////////////////////////////////////////////

class Circunferencia {
	
	private:
	
		Punto2D medio; 	// Centro
		double radio;   // Radio
		
		static const double PI;	

	public: 
	
		/**********************************************************************/
		// Constructor con argumentos
		//
		// Recibe: centro y radio 
		//
		// PRE: radio >= 0
		//
		/**********************************************************************/
		Circunferencia (Punto2D el_centro, double el_radio) : medio (el_centro){
			
			radio  = el_radio; 
		}
		
		/**********************************************************************/
		//
		// Calcula el área
		//
		/**********************************************************************/
		double Area (void){
			
			return (PI * radio * radio);
		}
		
		/**********************************************************************/
		//
		// Calcula la longitud de la circunferencia
		//
		/**********************************************************************/
		double Longitud (void){
		
			return (2.0 * PI * radio);
		}
		
		/**********************************************************************/
		//
		// Calcular si la circunferencia contiene a un punto dado 
		//
		// Parametros: el punto del que se quiere saber si pertenece
		//
		/**********************************************************************/
		bool Contiene (Punto2D un_punto) {
				
			Punto2D el_centro = GetMedio();
			double distancia = el_centro.DistanciaEuclidea (un_punto);
			
			return (distancia <= radio);
		}

		/**********************************************************************/
		// Devuelve un string con la expresión textual de un punto.
		//
		// Parametros: p, el punto que se va a a usar para calcular su valor
		// textual.
		//
		// Devuelve: la representación textual de "p".
		/**********************************************************************/
		string ToString (void){
		
			string cadena;
			
			cadena = "Centro: " + medio.ToString() + " Radio = " 
			+ to_string(radio);
			
			return(cadena);
		}
	
		// Creacion de los métodos Set
		void SetMedio(double x, double y){
			medio.SetX(x);
			medio.SetY(y);
		}
		
		void SetRadio(double elradio) {
			radio = elradio;
		}	
		
		// Creacion de los métodos Get, para acceder a los metodos privados
		Punto2D GetMedio(){
			return medio;
		}
		
		double GetRadio(){
			return radio;
		}			
};	

const double Circunferencia :: PI = 3.1415926;

////////////////////////////////////////////////////////////////////////////////

class ColeccionPuntos2D{
	
	private:
		
		static const int TAMANIO = 999;
		
		Punto2D puntos[TAMANIO];
		
		// PRE: 0 < total_utilizados < TAMANIO
		int total_utilizados;        
		
	public:
		
		// Constructor sin argumentos
		ColeccionPuntos2D(void): total_utilizados(0) {}
		
		
		/*********************************************************************/
    	//
		// Devuelve el número de casillas ocupadas
		//
		/*********************************************************************/	
    	int TotalUtilizados () {
    		
        	return (total_utilizados);
    	}
		
		/*********************************************************************/
    	//
		// Devuelve el número de casillas disponibles
    	//
		/*********************************************************************/
    	int Capacidad () {
    		
        	return (TAMANIO);
    	}
		
		/*********************************************************************/
    	//
		// "Vacía" completamente la secuencia
    	//
		/*********************************************************************/
		void EliminaTodos() {
			
			total_utilizados = 0;
		}
		
		/*********************************************************************/
    	// Añade un elemento ("nuevo") al vector.
    	// PRE: total_utilizados < TAMANIO
    	// 		La adición se realiza si hay alguna casilla disponible.
    	// 		El nuevo elemento se coloca al final del vector.
    	// 		Si no hay espacio, no se hace nada.
		/*********************************************************************/
		void Aniade (Punto2D nuevo) {
			
			if (total_utilizados < TAMANIO){
				puntos[total_utilizados] = nuevo;
				total_utilizados++;
			}
		}
		
		/*********************************************************************/
		//
		// Devuelve el elemento de la casilla "indice"
		//
		// PRE: 0 <= indice < vector_alumnos
		//
		/*********************************************************************/
		Punto2D Elemento (int indice) {
			
			return(puntos[indice]);
		}
		
		/*********************************************************************/
    	//
		// Cambia el contenido de la casilla "indice" por el valor "nuevo"
    	//
		// PRE: 0 <= indice < total_utilizados
    	//
		/*********************************************************************/
		void Modifica (int indice, Punto2D nuevo) {
			
			if ((indice >= 0) && (indice < total_utilizados)) 
				puntos[indice] = nuevo;
		}
		
		/*********************************************************************/
    	//
		// Eliminar el carácter de la posición dada por "indice".
    	//
    	// Realiza un borrado físico (desplazamiento y sustitución).
    	//
    	// PRE: 0 <= indice < total_utilizados
    	//
		/*********************************************************************/
		void Elimina (int indice){
			
			if ((indice >= 0) && (indice < total_utilizados)) {
				int tope = total_utilizados-1; // posic. del último
				for (int i = indice ; i < tope ; i++)
					puntos[i] = puntos[i+1];
				total_utilizados--;
			}
		}
		
		/*********************************************************************/
    	//
		// Inserta el carácter "nuevo" en la posición dada por "indice".
    	// Desplaza todos los caracteres una posición a la derecha antes de 
		// copiar en "indice" en valor "nuevo".
		//
		// PRE: 0 <= indice < total_utilizados
    	//
		// PRE: total_utilizados < TAMANIO
    	// 		La inserción se realiza si hay alguna casilla disponible.
    	// 		Si no hay espacio, no se hace nada.
    	//
    	/*********************************************************************/
		void Inserta (int indice, Punto2D nuevo){
			
			if ((total_utilizados < TAMANIO) && (indice >= 0)
					&& (indice < total_utilizados)) 
			{
				for (int i = total_utilizados ; i > indice ; i--)
					puntos[i] = puntos[i-1];
				
				puntos[indice] = nuevo;
				total_utilizados++;
			}
		}
		
		/*********************************************************************/
		// Método que compone una cadena que muestra todos los puntos
		// que forman parte del objeto de la clase ColeccionPuntos2D
		// sobre el que se ejecuta el método
		/*********************************************************************/
		string ToString (void){
			
			string cadena;
			
			for(int i = 0; i < total_utilizados; i++){
				
				cadena += "Punto " + to_string(i+1) + ": " 
				+ puntos[i].ToString() + "\n";
			}
			
			return(cadena);
		}
};

//////////////////////////////////////////////////////////////////////////////

class LectorPunto2D {
	
	private:
		
		string titulo;
	
	public:
		
		// Creamos el constructor de nuestra clase
		LectorPunto2D (string cad) :
			titulo (cad)
		
		{}
		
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
	
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que calcula si un numero es real o no.
		//
		// Parámetros: el titulo/cadena a leer.
		//
		// Devuelve: el numero.
		//
		/**********************************************************************/
		/**********************************************************************/	
		bool EsDouble (string cadena) {
				
			int posicion = 0;
			int longitud = cadena.length();
			char caracter;
			bool double_bien = true;
			
			if ((cadena.at(posicion) == '-') || (cadena.at(posicion) == '+'))
				posicion++;
		
			if (cadena.at(0) == '.')
				double_bien = false;
		
			int contador_comas = 0;
				
			while (double_bien && (posicion < longitud)){
				
				caracter = cadena.at(posicion);
				
				double_bien = (((caracter >= '0') && (caracter <= '9')) 
				|| caracter == '.');
					
				if (caracter == '.')
					    contador_comas++;
					
				if (contador_comas >= 2)
					    double_bien = false;
					
				
				posicion++;
			}	
			return (double_bien);
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que calcula si un numero es real o no.
		//
		// Parámetros: el titulo/cadena a leer.
		//
		// Devuelve: el numero.
		//
		/**********************************************************************/
		/**********************************************************************/	
		int LeeDouble (string titulo) {
					
			string cadena;	
			
			do {
		
				cout << titulo;
				getline (cin, cadena);
					
			} while (!EsDouble(cadena));
			
			return(stod(cadena));
		}

		/**********************************************************************/
		//
		// Metodo que calcula si un real esta comprendido en un rango.
		//
		// Parámetros: el titulo/cadena a leer y los numeros a comparar.
		//
		// Devuelve: el numero.
		//
		/**********************************************************************/
		/**********************************************************************/
		double LeeDoubleEnRango (string titulo, double menor, double mayor) {
	
			double numero;
			
			do {
				
			    numero = LeeDouble(titulo);
			    
			} while ((numero < menor) || (numero > mayor));
			
			return(numero);
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Metodo que calcula si un real es menor o igual que otro.
		//
		// Parámetros: el titulo/cadena a leer y el numero de referencia.
		//
		// Devuelve: el numero.
		//
		/**********************************************************************/
		/**********************************************************************/
		double LeeDoubleMayorOIgual (string titulo, double referencia) {
	
			double numero;
				
			do {
				
			    numero = LeeDouble(titulo);
			    
		    } while (numero < referencia);
		
			return(numero);
		}			
};

int main () {
	
	// Terminador
	string TERMINADOR = "FIN";				
	
	// Cadena a leer
	string cadena;							
	
	// (x, y)
	double abscisa;							
	double ordenada;
	
	double radio;
	
	// Objetos
	ColeccionPuntos2D coleccion;
	Punto2D punto;
	LectorPunto2D lector (cadena);
	
	// Entrada de datos
	bool sigo = true;
	
	cout << "--------------------------------------" << endl;
	cout << "INTRODUZCA UNA SERIE DE PUNTOS (x, y):" << endl;
	cout << "--------------------------------------" << endl;
	cout << endl;
	
	while ((coleccion.TotalUtilizados() < coleccion.Capacidad()) && sigo){
		
		cout << "Introduzca la abscisa del punto (FIN PARA TERMINAR): ";
		getline(cin, cadena);
		
		if (cadena != TERMINADOR){
		
			if (lector.EsDouble(cadena))
					abscisa = stod(cadena);
			else
				abscisa = lector.LeeDouble("Vuelva a introducir la abscisa: ");
			
			ordenada = lector.LeeDouble("Introduzca la ordenada del punto: ");
			
			punto.SetCoordenadas(abscisa, ordenada);
			coleccion.Aniade(punto);
			
			cout << endl;
			cout << "Introduzca los datos de otro punto: ";
			cout << endl;
		}
		
		else
			sigo = false;
	}
	
	// Mostramos los puntos
	cout << endl;
	cout << "La colección de puntos introducida es: " << endl;
	cout << endl;
	cout << coleccion.ToString();
	cout << endl;
	
	cout << "---------------------------" << endl;
	cout << "DATOS DE LA CIRCUNFERENCIA:" << endl;
	cout << "---------------------------" << endl;
	cout << endl;
	
	abscisa = lector.LeeDouble("Introduzca la abscisa del centro: ");
	ordenada = lector.LeeDouble("Introduzca la ordenada del centro: ");
	punto.SetCoordenadas(abscisa, ordenada);
	
	cout << endl;
	radio = lector.LeeDoubleMayorOIgual("Introduzca el radio: ", 0.00001);
	Circunferencia c (punto, radio);
	
	// Creación de la colección de puntos contenidos en la circunferencia
	ColeccionPuntos2D contenidos;
	
	for (int i = 0; i < coleccion.TotalUtilizados(); i++){
				
		if (c.Contiene(coleccion.Elemento(i)))
			contenidos.Aniade(coleccion.Elemento(i));
	}
	
	// Salida de datos
	cout << endl;
	cout << "La circunferencia caracterizada por: " << endl;
	cout << c.ToString() << endl;
	cout << "contiene a los siguientes puntos: " << endl;
	cout << endl;
	cout << contenidos.ToString();
	
	return 0;
}
