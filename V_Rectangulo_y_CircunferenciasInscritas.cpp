/******************************************************************************/
// DAVID SEGURA SANCHEZ - FUNDAMENTOS DE PROGRAMACION

/* El programa lee las coordenadas que definen un rectángulo y calcula y
muestra todas centrada en en el punto de corte de las diagonales del rectángulo.

Las circunferencias en las que estamos interesadas serán todas las
circunferencias inscritas en el rectángulo. Para ello, se empieza con una
circunferencia de radio radio = 0.5 que incrementa su valor 0.25
en cada iteración.*/

/******************************************************************************/

#include <iostream>			// Inclusion de los recursos E/S
#include <cmath>			// Inclusion de los recursos matematicos
#include <iomanip>

using namespace std;

	
/******************************************************************************/
/********************************CONSTANTES************************************/
/******************************************************************************/

const double PI = 3.1415926;	
	
/******************************************************************************/
/**********************************CLASES**************************************/
/******************************************************************************/	
		
class Class_Rectangulo {
	
	private:
	
		// Creacion del struct Punto2D
		struct Punto2D {
			double x;
			double y;
		};
	
		// Creacion del struct Rectangulo
		struct Def_rectangulo {
			Punto2D punto_sup_izq;	// Punto superior izquierda
			Punto2D punto_inf_drch;	// Punto inferior derecha
		};
		
		Def_rectangulo def_rectangulo;
	
	public:
		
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
			cad = "[" + to_string (p.x) + ", " + to_string (p.y) + "]";	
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
		
			cout << "Coordenada X del punto " + mensaje + ": ";
			cin >> centro.x; 
		
			cout << "Coordenada Y del punto " + mensaje + ": ";
			cin >> centro.y; 
			
			return (centro);
		}
		
		/**********************************************************************/
		// Funcion que devuelve el punto medio (Punto2D) entre dos puntos dados.
		//
		// Devuelve: el punto medio
		/**********************************************************************/
		Punto2D PuntoMedio (){
		
			Punto2D punto_medio;
			
			// Punto medio de la ordenada
			punto_medio.x = (def_rectangulo.punto_sup_izq.x +
			def_rectangulo.punto_inf_drch.x)/2;
			
			// Punto medio de la abscisa
			punto_medio.y = (def_rectangulo.punto_sup_izq.y +
			def_rectangulo.punto_inf_drch.y)/2;
		
			return (punto_medio);
		}	
				
		/**********************************************************************/
		// Funcion que devuelve el ancho de un rectángulo.
		//
		// Devuelve: el ancho del rectángulo.
		/**********************************************************************/
		double AnchoRectangulo (){	
			
			return (abs(def_rectangulo.punto_sup_izq.x -
			def_rectangulo.punto_inf_drch.x));  
		}
		
		/**********************************************************************/
		// Funcion que devuelve el alto de un rectángulo.
		//
		// Devuelve: el alto del rectángulo.
		/**********************************************************************/
		double AltoRectangulo (){	
			
			return (abs(def_rectangulo.punto_sup_izq.y -
			def_rectangulo.punto_inf_drch.y));  
		}
		
		// Creacion de los métodos Set
		void SetPunto_inf_drch(Punto2D punto){
			def_rectangulo.punto_inf_drch = punto;	
		}
		
		void SetPunto_sup_izq(Punto2D punto){
			def_rectangulo.punto_sup_izq = punto;
		}
		
		// Creacion de los métodos Get, para acceder a los metodos privados
		Punto2D GetPunto_inf_drch(){
			return def_rectangulo.punto_inf_drch;
		}	
		
		Punto2D GetPunto_sup_izq(){
			return def_rectangulo.punto_sup_izq;
		}
};

/******************************************************************************/
/******************************************************************************/

	class Class_Circunferencia {
	
	private:
		
		// Creacion del struct Punto2D
		struct Punto2D {
			
			double x;
			double y;
		};
			
		// Creacion del struct circnferencia
		struct Def_Circunferencia {
			
			Punto2D medio; 	// Centro
			double radio;   // Radio
			
		};
		
		Def_Circunferencia def_Circunferencia;
	
	public: 
			
		/**********************************************************************/
		// Devuelve el centro (Punto2D) de una circunferencia.
		//
		// Parametros: la circunferencia que se va a a usar para calcular
		// su centro.	
		//
		// Devuelve: el centro de la circunferencia.
		/**********************************************************************/
		
		Punto2D CentroCircunferencia (Def_Circunferencia def_Circunferencia){
			
			return (def_Circunferencia.medio);
		}
		
		/**********************************************************************/
		// Devuelve el radio de una circunferencia.
		//
		// Parametros: la circunferencia.
		//
		// Devuelve: el radio.
		/**********************************************************************/
		double RadioCircunferencia (Def_Circunferencia def_Circunferencia){
			
			return (def_Circunferencia.radio);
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
			cad = "[" + to_string (p.x) + ", " + to_string (p.y) + "]";	
			return (cad);
		}
	
		// Creacion de los metodos Set
		void SetMedio(double x, double y){
		
			def_Circunferencia.medio.x = x;
			def_Circunferencia.medio.y = y;
		}
		
		void SetRadio(double radio) {
			def_Circunferencia.radio = radio;
		}
		
		// Creacion de los métodos Get, para acceder a los metodos privados
		Punto2D GetMedio(){
			return def_Circunferencia.medio;
		}
		
		double GetRadio(){
			return def_Circunferencia.radio;
		}			
};	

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
	
	// Definimos nuestro rectangulo
	Class_Rectangulo rectangulo; 		  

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
	Class_Circunferencia circunferencias[MAX_CIRCUNFERENCIAS];
	Class_Circunferencia c;
	c.SetMedio(rectangulo.PuntoMedio().x,rectangulo.PuntoMedio().y);
	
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
