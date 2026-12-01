/******************************************************************************/
// DAVID SEGURA SANCHEZ - FUNDAMENTOS DE PROGRAMACION

/* El programa lee las coordenadas que definen un rectángulo y calcula y
muestra todas centrada en en el punto de corte de las diagonales del rectángulo.

Las circunferencias en las que estamos interesadas serán todas las
circunferencias inscritas en el rectángulo. Para ello, se empieza con una
circunferencia de radio radio = 0.5 que incrementa su valor 0.25
en cada iteración.*/

/******************************************************************************/

#include <iostream>	// Inclusion de los recursos de E/S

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
			Punto2D punto_inf_drch;	// Punto inferior derecha
			Punto2D punto_sup_izq;	// Punto superior izquierda
		};

	Def_rectangulo def_rectangulo;
	
	public:
	
	/**************************************************************************/
	/**************************************************************************/
	//
	// Funcion que calcula el punto medio de la diagonal de un rectangulo
	//
	// Devuelve: el punto medio.
	//
	/**************************************************************************/
	/**************************************************************************/
	Punto2D PuntoMedio (){
		
		Punto2D punto_medio;
		
		// Punto medio de la ordenada
		punto_medio.x = (def_rectangulo.punto_sup_izq.x + 
		def_rectangulo.punto_sup_izq.x) / 2;
		
		// Punto medio de la abscisa
		punto_medio.y = (def_rectangulo.punto_sup_izq.y + 
		def_rectangulo.punto_sup_izq.y) / 2;
		
		return (punto_medio);
	}
		
	/**************************************************************************/
	/**************************************************************************/
	//
	// Funcion que calcula el area de un rectángulo
	//
	// Devuelve: el area del rectángulo.
	//
	/**************************************************************************/
	/**************************************************************************/
	double AreaRectangulo (){
		
		double b, h;		// Base y altura
		double resultado; 	// Área del rectángulo
		
		b = def_rectangulo.punto_inf_drch.x - def_rectangulo.punto_sup_izq.x;
		h = def_rectangulo.punto_sup_izq.y - def_rectangulo.punto_inf_drch.y;
		
		resultado = b * h;
		
		return (resultado);
	} 	
	
	// Creación de los métodos Set
	void SetPunto_inf_drch_x(double x){
		def_rectangulo.punto_inf_drch.x = x;	
	}
	
	void SetPunto_inf_drch_y(double y){
		def_rectangulo.punto_inf_drch.y = y;
	}
	
	void SetPunto_sup_izq_x(double x){
		def_rectangulo.punto_sup_izq.x = x;
	}
	
	void SetPunto_sup_izq_y(double y){
		def_rectangulo.punto_sup_izq.y= y;
	}
	
	// Creación de los métodos Get, para acceder a los metodos privados
	double GetPunto_inf_drch_x(){
		return def_rectangulo.punto_inf_drch.x;
	}
		
	double GetPunto_inf_drch_y(){
		return def_rectangulo.punto_inf_drch.y;
	}

	double GetPunto_sup_izq_x(){
		return def_rectangulo.punto_sup_izq.x;
	}
	
	double GetPunto_sup_izq_y(){
		return def_rectangulo.punto_sup_izq.y;
	}	
};

class Class_Circunferencia {
	
	private:
		
		// Creacion del struct Punto2D
		struct Punto2D {
			double x;
			double y;
		};
		
		// Creacion del struct Circunferencia
		struct Def_Circunferencia {
		
			double radio; 			// Radio de la circunferencia
			Punto2D medio; 			// Punto medio de la diagonal
		};
		
	Def_Circunferencia def_Circunferencia;
	
	public:
		
	/**************************************************************************/
	/**************************************************************************/
	//
	// Funcion que calcula el área de una circunferencia
	//
	// Devuelve: el area.
	//
	/**************************************************************************/
	/**************************************************************************/
	double AreaCircunferencia () {
	
		double resultado = PI*def_Circunferencia.radio*def_Circunferencia.radio;
		return resultado;
	}
	
	// Creacion de los métodos Set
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
	
	const double RADIO_INICIO = 0.5;	  // Radio inicial
	const double SALTO = 0.25;			  // Aplicaremos un incremento de 0.25
	
	Class_Rectangulo rectangulo; 		  // Definimos nuestro rectangulo
	Class_Circunferencia circunferencia;  // Definimos nuestra circunferencia
	
	double x, y;						  // Coordenadas x e y
	
	double radio = RADIO_INICIO;			
	double area_rectangulo;
	double area_circunferencia;

	cout << "Introduce la coordenada (x) superior izquierda del rectangulo: ";
	cin >> x;
	rectangulo.SetPunto_sup_izq_x(x);
	
	cout << "Introduce la coordenada (y) superior izquierda del rectangulo: ";
	cin >> y;
	rectangulo.SetPunto_sup_izq_y(y);

	/* Las coordenadas x e y inferiores y derechas del rectángulo tienen que
	ser en el primer caso menor o igual que la coordenada del punto
	superior izquierda (y)
	y, en el segundo caso, mayor o igual que la coordenada del punto
	superior inquierda (y) */
	do {
		
		cout << "Introduce la coordenada (x) inferior derecha del rectangulo: ";
		cin >> x;
		rectangulo.SetPunto_inf_drch_x(x);
		
	} while (rectangulo.GetPunto_inf_drch_x() <= 
	rectangulo.GetPunto_sup_izq_x());


	do {
		
		cout << "Introduce la coordenada (y) inferior derecha del rectangulo: ";
		cin >> y;
		rectangulo.SetPunto_inf_drch_y(y);
		
	} while (rectangulo.GetPunto_inf_drch_y() >= 
	rectangulo.GetPunto_sup_izq_y());

	// Calculamos el área del rectangulo y de la circunferencia:
	area_rectangulo 	= rectangulo.AreaRectangulo();
	area_circunferencia = circunferencia.AreaCircunferencia();

	// Hallamos el punto medio de la circunferencia
	circunferencia.SetMedio(rectangulo.PuntoMedio().x, 
	rectangulo.PuntoMedio().y);

	/* Calcularemos pues la circunferencia cuyo centro es ese punto medio,
	mediante un ciclo while, y saldremos cuando ese área sea mayor que la 
	del rectángulo */
	while (area_circunferencia <= area_rectangulo){
		
		circunferencia.SetRadio(radio);								// radio
		area_circunferencia = circunferencia.AreaCircunferencia();	// área
		
		radio = radio + SALTO; 	// Actualizamos su valor de 0.25 en 0.25
	}

	// Salida de datos
	cout << endl;
	cout << "El area del rectangulo es: " << area_rectangulo << endl;
	cout << endl;
	
	cout << "La circunferencia buscada es: " << endl;
	
	cout << "Radio: " << circunferencia.GetRadio() << endl;

	cout << "Centro: (" << circunferencia.GetMedio().x << ", " 
		 << circunferencia.GetMedio().y << ")" << endl;
	
	cout << "Y su area es: " << area_circunferencia << endl;
	
	return 0;
}
