/******************************************************************************/
// DAVID SEGURA SANCHEZ - FUNDAMENTOS DE PROGRAMACION

/* El programa lee las coordenadas que definen un rectángulo y calcula y
muestra todas centrada en en el punto de corte de las diagonales del rectángulo.

Las circunferencias en las que estamos interesadas serán todas las
circunferencias inscritas en el rectángulo. Para ello, se empieza con una
circunferencia de radio radio = 0.5 que incrementa su valor 0.25
en cada iteración.*/

/******************************************************************************/

#include <iostream>
#include <cmath>
#include <iomanip>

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

////////////////////////////////////////////////////////////////////////////////

class Circunferencia {
	
	private:
	
		Punto2D medio; 	// Centro
		double radio;   // Radio
		
		static const double PI;	

	public: 
	
		// Constructores
		Circunferencia (void) {}
		
		Circunferencia (double el_radio, Punto2D el_medio) {			
			radio = el_radio;
			medio = el_medio;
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
		string ToString (Punto2D p){	
			
			string cad;
			cad = 
			"[" + to_string (p.GetX()) + ", " + to_string (p.GetY()) + "]";	
			return (cad);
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

class Rectangulo {
	
	private:
	
		Punto2D punto_sup_izq;	// Punto superior izquierda
		Punto2D punto_inf_drch;	// Punto inferior derecha
		
		double base;
		double altura;
		
	public:
		
		// Constructor
		Rectangulo (void) {}
		
		/**********************************************************************/
		// Devuelve un string con la expresión textual de un punto.
		//
		// Parámetros: p, el punto que se va a a usar para calcular su valor
		// textual.
		//
		// Devuelve: la representacion textual de "p".
		/**********************************************************************/
		string ToString (Punto2D p){	
			
			string cad;
			cad = 
			"[" + to_string (p.GetX()) + ", " + to_string (p.GetY()) + "]";	
			
			return (cad);
		}

		/**********************************************************************/
		// Leer y devolver el valor de un punto.  
		//
		// Parametros: mensaje, una cadena que etiqueta la lectura.
		//
		// Devuelve: un punto (Punto2D) con las coordenadas leidas del punto.			
		/**********************************************************************/
		Punto2D LeePunto (string mensaje){
			
			Punto2D centro;
			
			LectorPunto2D lector (mensaje);
			
			double x = 
			lector.LeeDouble("Coordenada X del punto " + mensaje + ": ");
			
			centro.SetX(x); 
		
			double y = 
			lector.LeeDouble("Coordenada Y del punto " + mensaje + ": ");
			
			centro.SetY(y); 
			
			return (centro);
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
			(((punto_sup_izq.GetX() + punto_inf_drch.GetX()) / 2));
		
			// Punto medio de la abscisa
			punto_medio.SetY
			(((punto_sup_izq.GetY() + punto_inf_drch.GetY()) / 2));
			
			
			return (punto_medio);
		}
				
		/**********************************************************************/
		// Funcion que devuelve el ancho de un rectángulo.
		//
		// Devuelve: el ancho del rectángulo.
		/**********************************************************************/
		double AnchoRectangulo (){	
			
			return (abs(punto_sup_izq.GetX() - punto_inf_drch.GetX()));  
		}
		
		/**********************************************************************/
		// Funcion que devuelve el alto de un rectángulo.
		//
		// Devuelve: el alto del rectángulo.
		/**********************************************************************/
		double AltoRectangulo (){	
			
			return (abs(punto_sup_izq.GetY() - punto_inf_drch.GetY()));  
		}
		
		/********************************************************************/
		//
		// Metodo que calcula el perimetro de un objeto de la clase Rectangulo
		//
		// Devuelve: perimetro del rectángulo
		//
		/********************************************************************/
		double Perimetro (void) {
			
			return(2 * base + 2 * altura);
		}
		
		/********************************************************************/
		// Metodo que calcula el área de un objeto de la clase Rectangulo
		//
		// Devuelve: double ---> area del rectángulo
		//
		/********************************************************************/
		double Area (void) {
			
			return(base*altura);
		}
		
		/********************************************************************/
		//
		// Metodo que determina si un objeto de la clase Rectangulo contiene
		// a un punto determinado
		//
		// Devuelve: verdadero/falso.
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
			
			return(contiene);
		}
		
		// Creacion de los métodos Set
		void SetPunto_inf_drch(Punto2D punto){
			punto_inf_drch = punto;	
		}
		
		void SetPunto_sup_izq(Punto2D punto){
			punto_sup_izq = punto;
		}
		
		// Creacion de los métodos Get, para acceder a los metodos privados
		Punto2D GetPunto_inf_drch(){
			return punto_inf_drch;
		}	
		
		Punto2D GetPunto_sup_izq(){
			return punto_sup_izq;
		}
};

////////////////////////////////////////////////////////////////////////////////

/******************************************************************************/
/*****************************PROGRAMA PRINCIPAL*******************************/
/******************************************************************************/
	
int main(){
	
	cout.setf(ios::fixed);				// Notacion de punto fijo
	cout.setf(ios::showpoint);			// Mostrar siempre decimales 
	
	// Num. maximo de circunferencias en el array de circunferencias inscritas 
	const int MAX_CIRCUNFERENCIAS = 50;

	const double RADIO_INIC = 0.5;  	// Valor del radio inicial
	const double INCR_RADIO = 0.25;		// Incremento del valor del radio
	
	Punto2D medio;
	
	// Definimos nuestro rectangulo
	Rectangulo rectangulo; 		  

	// Lectura de datos
	rectangulo.SetPunto_sup_izq(rectangulo.LeePunto("Esquina sup. izda.")); 
	rectangulo.SetPunto_inf_drch(rectangulo.LeePunto("Esquina inf. dcha.")); 
	
	// Mostrar las coordenadas de los dos puntos leidos
	cout << endl;		
	cout << "Punto sup.izda. del rectangulo = " 
	     << rectangulo.ToString(rectangulo.GetPunto_sup_izq())<< endl;
	     
	cout << "Punto inf.dcha. del rectangulo = " 
		 << rectangulo.ToString(rectangulo.GetPunto_inf_drch())<< endl;	
	cout << endl;		

	// Calcular el punto medio entre las dos esquinas.  
	// Será el centro del rectángulo y de las circunferencias. 
	cout << endl;		
	cout << "Punto central del rectangulo = "
		 << rectangulo.ToString (rectangulo.PuntoMedio())<< endl;	
	cout << endl;		

	// Todas las circunferencias inscritas tendrán un radio menor o igual que 
	// la mitad de la longitud de la dimensión menor entre el alto y el ancho 
	// del rectángulo.
	double ancho_r = rectangulo.AltoRectangulo();
	double alto_r  = rectangulo.AnchoRectangulo();
	
	double min_dimension = ((ancho_r < alto_r) ? ancho_r : alto_r);
	double max_radio = min_dimension / 2;	


	// Creamos una circunferencia centrada en "centro", el centro del 
	// rectángulo. Las sucesivas circunferencias mantendrán el centro.
	Circunferencia circunferencias[MAX_CIRCUNFERENCIAS];
	Circunferencia c;
	c.SetMedio(rectangulo.PuntoMedio().GetX(),rectangulo.PuntoMedio().GetY());
	
	// Num. de casillas usadas de "circunferencias"
	int num_circ_insc = 0; 

	// El radio irá cambiando. El primer radio vale 0.5
	c.SetRadio(RADIO_INIC);	
	double radio = RADIO_INIC ;	
	
	// Salida de datos
	while (radio <= max_radio) {
	
		cout << "Guardando circunferencia centrada en "
			 << c.ToString(c.GetMedio());
		cout << ". Radio = " << setw(5) << setprecision(2) << radio;		
		cout << endl;
		
		circunferencias[num_circ_insc] = c;		
		circunferencias[num_circ_insc].SetRadio(radio);
		
		// Actualizar el contador
		num_circ_insc++; 
		
		// Incrementamos su valor 
		radio += INCR_RADIO;
	} 
	
	// Mostrar datos de las circunferencias inscritas  
	cout << endl;
	cout << "Circunferencias inscritas = " << setw(3) << num_circ_insc << endl;
	cout << endl;
	
	for (int i = 0; i < num_circ_insc; i++) {
		
		cout << "Circunferencia " << setw(3) << i+1 << " --> ";
		cout << "Centro = " 
			 << circunferencias[i].ToString(circunferencias[i].GetMedio());
		cout << ". Radio = "
			 << setw(5) << setprecision(2) << circunferencias[i].GetRadio();		
		cout << endl;	
	}

	return 0;
}
