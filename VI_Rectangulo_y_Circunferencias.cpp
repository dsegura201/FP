/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa lee las coordenadas que definen un rectángulo y calculA la
circunferencia centrada en el punto de corte de las diagonales del rectángulo
tal que su superficie sea la menor entre todas las circunferencias de
área mayor que la del rectángulo.

En este ejercicio se emplean datos de tipo Rectangulo, Circunferencia y Punto2D
y se considera un radio inicial de 0.5 cuyo valor se irá
incrementando en un 0.25 en cada iteración. */

/******************************************************************************/

#include <iostream>
#include <cmath>

using namespace std;

////////////////////////////////////////////////////////////////////////////////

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

////////////////////////////////////////////////////////////////////////////////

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
			x= abscisa;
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

////////////////////////////////////////////////////////////////////////////////

class Circunferencia {
	
	private:

		// La constante "PI" es común a todos los objetos de la clase.
		static const double PI;		
		
		// Centro de la circunferencia
		Punto2D centro;	
		
		// Longitud del radio
		// PRE: radio >= 0
		double radio;	

	public:

		/**********************************************************************/
		//
		// Constructor con argumentos
		//
		// Recibe:
		//		el_centro, el punto central de la circunferencia. 
		//		radio, el valor del radio.
		//
		// PRE: radio >= 0
		/**********************************************************************/
		Circunferencia (Punto2D centro, double radio): centro (centro){
			
			radio = radio; 
		}
		
		// METODOS GET
		// Devuelve el punto central de la circunferencia
		Punto2D GetCentro (void) {
			
			return (centro);
		}
	
		// Devuelve el radio de la circunferencia
		double GetRadio (void) {
			
			return (radio);
		}
	
		// Devuelve el diámetro de la circunferencia
		double GetDiametro (void) {
			
			return (radio*2);
		}
	
		/**********************************************************************/
		//
		// Calcula la longitud de la circunferencia.
		//
		/**********************************************************************/
		double Longitud (void)
		{
			return (2.0 * PI * radio);
		}
	
		/**********************************************************************/
		// Calcula el área del círculo
		
		double AreaCircunferencia () {
			
			return (3.14 * radio * radio);
		}
	
		/**********************************************************************/
		// Calcular si la circunferencia contiene a un punto dado.
		//
		// Recibe: un_punto, el punto del que se quiere evaluar su pertenencia. 
		
		//	Un punto (x, y) está dentro de una circunferencia con 
		//	centro (x_0, y_0) y radio r si se verifica que:
		//		(x-0 - x)^2 + (y_0 - y)^2 <= r^2
		
		/**********************************************************************/
		bool Contiene (Punto2D un_punto) {
			
			Punto2D el_centro = GetCentro();
			double distancia = el_centro.DistanciaEuclidea (un_punto);
			return (distancia <= radio);
		}
		
		/**********************************************************************/
		string ToString () {
			
			string cadena;
			
			cadena = "Centro: " + centro.ToString() + " Radio = " 
			+ to_string(radio);
			
			return(cadena);
		}
		
		/**********************************************************************/
		// Creacion de los métodos Set
		void SetCentro(double x, double y){
			centro.SetX(x);
			centro.SetY(y);
		}
		
		void SetRadio(double elradio) {
			radio = elradio;
		}	
	};
	
	const double Circunferencia :: PI = 3.1415926;

////////////////////////////////////////////////////////////////////////////////

class Rectangulo {	
	
	private:
	
		Punto2D punto_inf_drch;		// Punto inferior derecha
		Punto2D punto_sup_izq;		// Punto superior izquierda
		
		double base;
		double altura;
		
	public:
		
		// Constructor
		Rectangulo (void) {}
		
		/********************************************************************/
		//
		// Método que calcula el perímetro de un objeto de la clase Rectangulo
		// Devuelve: double ---> perímetro del rectángulo.
		//
		/********************************************************************/
		double Perimetro (void) {
			
			return(2 * base + 2 * altura);
		}
		
		/********************************************************************/
		//
		// Método que determina si un objeto de la clase Rectangulo contiene
		// a un punto determinado
		// Devuelve: bool contiene (será true solo cuando el rectángulo 
		// contenga al punto)
		//
		/********************************************************************/
		bool Contiene (Punto2D punto) {
			
			// Un punto cualquiera estará contenido en un rectángulo si está
			// entre el vértice superior izquierdo y derecho 
			// y entre los vértices superior izquierdo e inferior izquierdo
			bool contiene = 
			(((punto.GetX() >= punto_sup_izq.GetX()) && 
			(punto.GetX() <= (punto_sup_izq.GetX() + base))) &&
			((punto.GetY() <= punto_sup_izq.GetY()) &&
			(punto.GetY() >= (punto_sup_izq.GetY() - altura))));
			
			return (contiene);
		}
	
		/**********************************************************************/
		/**********************************************************************/
		//
		// Funcion que calcula el punto medio de la diagonal de un rectangulo
		//
		// Devuelve: el punto medio.
		//
		/**********************************************************************/
		/**********************************************************************/
		Punto2D PuntoMedio (){
		
			Punto2D punto_medio;
			
			// Punto medio de la ordenada
			punto_medio.SetX
			(((punto_sup_izq.GetX() + punto_sup_izq.GetY()) / 2));
			
			// Punto medio de la abscisa
			punto_medio.SetY
			(((punto_sup_izq.GetY() + punto_sup_izq.GetY()) / 2));
			
			return (punto_medio);
		}
		
		/**********************************************************************/
		/**********************************************************************/
		//
		// Funcion que calcula el area de un rectángulo
		//
		// Devuelve: el area del rectángulo.
		//
		/**********************************************************************/
		/**********************************************************************/
		double AreaRectangulo (){
			
			double b, h;		// Base y altura
			double resultado; 	// Área del rectángulo
			
			b = punto_inf_drch.GetX() - punto_sup_izq.GetX();
			h = punto_sup_izq.GetY() - punto_inf_drch.GetY();
			
			resultado = b * h;
			
			return (resultado);
		} 
		
		/**********************************************************************/
		
		// Creación de los métodos Set
		void SetPunto_inf_drch_x(double x){
			punto_inf_drch.SetX(x);	
		}
		
		void SetPunto_inf_drch_y(double y){
			punto_inf_drch.SetY(y);
		}
		
		void SetPunto_sup_izq_x(double x){
			
			punto_sup_izq.SetX(x);
		}
		
		void SetPunto_sup_izq_y(double y){
			punto_sup_izq.SetY(y);
		}
		
		// Creación de los métodos Get, para acceder a los metodos privados
		double GetPunto_inf_drch_x(){
			return punto_inf_drch.GetX();
		}
			
		double GetPunto_inf_drch_y(){
			return punto_inf_drch.GetY();
		}
	
		double GetPunto_sup_izq_x(){
			return punto_sup_izq.GetX();
		}
		
		double GetPunto_sup_izq_y(){
			return punto_sup_izq.GetY();
		}
};

////////////////////////////////////////////////////////////////////////////////

int main(){
	
	string titulo;
	
	const double RADIO_INICIO = 0.5;	// Radio inicial
	const double SALTO = 0.25;			// Aplicaremos un incremento de 0.25
	
	Rectangulo rectangulo; 		  		// Definimos nuestro rectangulo
	
	Punto2D centro;
	double radio = RADIO_INICIO;
	
	// Definimos nuestra circunferencia
	Circunferencia circunferencia (centro, radio); 	
	
	// Coordenadas x e y
	double x, y;						
				
	double area_rectangulo;
	double area_circunferencia;
	
	LectorPunto2D lector (titulo);
	
	x = lector.LeeDouble
	("Introduce la coordenada (x) superior izquierda del rectangulo: ");
	rectangulo.SetPunto_sup_izq_x(x);
	
	y = lector.LeeDouble
	("Introduce la coordenada (y) superior izquierda del rectangulo: ");
	rectangulo.SetPunto_sup_izq_y(y);

	/* Las coordenadas x e y inferiores y derechas del rectángulo tienen que
	ser en el primer caso menor o igual que la coordenada del punto
	superior izquierda (y)
	y, en el segundo caso, mayor o igual que la coordenada del punto
	superior inquierda (y) */
	do {
		
		x = lector.LeeDouble
		("Introduce la coordenada (x) inferior derecha del rectangulo: ");
		rectangulo.SetPunto_inf_drch_x(x);
		
	} while 
	(rectangulo.GetPunto_inf_drch_x() <= rectangulo.GetPunto_sup_izq_x());

	do {
		
		y = lector.LeeDouble
		("Introduce la coordenada (y) inferior derecha del rectangulo: ");
		rectangulo.SetPunto_inf_drch_y(y);
		
	} while 
	(rectangulo.GetPunto_inf_drch_y() >= rectangulo.GetPunto_sup_izq_y());

	// Calculamos el área del rectangulo y de la circunferencia:
	area_rectangulo 	= rectangulo.AreaRectangulo();
	area_circunferencia = circunferencia.AreaCircunferencia();

	// Hallamos el punto medio de la circunferencia
	circunferencia.SetCentro
	(rectangulo.PuntoMedio().GetX(), rectangulo.PuntoMedio().GetY());

	/* Calcularemos pues la circunferencia cuyo centro es ese punto medio,
	mediante un ciclo while, y saldremos cuando ese área sea mayor que la 
	del rectángulo */
	while (area_circunferencia <= area_rectangulo){
		
		circunferencia.SetRadio(radio);								// radio
		area_circunferencia = circunferencia.AreaCircunferencia();	// área
		
		// Actualizamos su valor de 0.25 en 0.25
		radio = radio + SALTO; 	
	}

	// Salida de datos
	cout << endl;
	cout << "El area del rectangulo es: " << area_rectangulo << endl;
	cout << endl;
	
	cout << "La circunferencia buscada es: " << endl;
	
	cout << "Radio: " << circunferencia.GetRadio() << endl;

	cout << "Centro: (" << circunferencia.GetCentro().GetX() << ", " 
		 << circunferencia.GetCentro().GetY() << ")" << endl;
	
	cout << "Y su area es: " << area_circunferencia << endl;

	return 0;
}
