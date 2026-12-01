/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 8
//
/*
    Programa que calcula la  menor circunferencia centrada en un rectángulo
    cuya área es mayor que la del propio rectángulo.

    Entradas:
        - Coordenadas del vértice superior izquierdo (x, y)
        - Coordenadas del vértice inferior derecho (x, y)

    Salidas:
        - Descripción del rectángulo (vértices y área)
        - Descripción de la circunferencia centrada mínima (centro, radio, área)
*/
/***************************************************************************/

#include <iostream>
#include <cmath>   
#include <string>

using namespace std;

/***************************************************************************/
// Estructura que representa un punto en el plano 2D
//
// Campos:
//   x, coordenada horizontal del punto.
//   y, coordenada vertical del punto.
/***************************************************************************/
struct Punto2D {
	double x;
	double y;
};

/***************************************************************************/
// Estructura que representa un rectángulo mediante dos vértices opuestos.
//
// Campos:
//   superiorizq,  vértice superior izquierdo del rectángulo.
//   inferiorcha,  vértice inferior derecho del rectángulo.
/***************************************************************************/
struct Rectangulo {
	Punto2D superiorizq;   // Vértice superior izquierdo
	Punto2D inferiorcha;   // Vértice inferior derecho
};

/***************************************************************************/
// Estructura que representa una circunferencia en el plano.
//
// Campos:
//   radio,  radio de la circunferencia.
//   centro, posición del centro de la circunferencia.
/***************************************************************************/
struct Circunferencia {
	double radio;
	Punto2D centro;
};

/***************************************************************************/
// Función que calcula el punto central de una circunferencia centrada 
// en un rectángulo.
//
// Parámetros:
//   r, estructura Rectangulo con las coordenadas de los vértices.
//
// Devuelve:
//   Un Punto2D con las coordenadas (x, y) del centro geométrico.
/***************************************************************************/
Punto2D CalcularCentroCircunferencia(Rectangulo r);

/***************************************************************************/
// Función que calcula el área de una circunferencia a partir de su radio.
//
// Parámetros:
//   radio, valor del radio de la circunferencia.
//
// Devuelve:
//   El área correspondiente usando la fórmula A = PI * r * r.
/***************************************************************************/
double AreaCircunferencia(double radio);

/***************************************************************************/
// Función que calcula el área de un rectángulo a partir de sus vértices.
//
// Parámetros:
//   r, estructura Rectangulo con sus dos vértices opuestos.
//
// Devuelve:
//   El área del rectángulo (base × altura).
/***************************************************************************/
double AreaRectangulo(Rectangulo r);

/***************************************************************************/
// Función que calcula la circunferencia centrada en el rectángulo 
// cuya área es mayor que la del rectángulo, usando incrementos sucesivos.
//
// Parámetros:
//   r, estructura Rectangulo sobre la cual se basa el cálculo.
//
// Devuelve:
//   Una estructura Circunferencia con el centro y el radio calculados.
/***************************************************************************/
Circunferencia CalcularCircunferenciaCentrada(Rectangulo r);

/***************************************************************************/
// Función que genera una cadena descriptiva con los datos de una 
// circunferencia (centro y radio).
//
// Parámetros:
//   c, estructura Circunferencia.
//
// Devuelve:
//   Una cadena de texto con la información formateada.
/***************************************************************************/
string ToStringCircunferencia(Circunferencia c);

/***************************************************************************/
// Función que genera una cadena descriptiva con los datos de un 
// rectángulo (vértices).
//
// Parámetros:
//   r, estructura Rectangulo.
//
// Devuelve:
//   Una cadena de texto con las coordenadas formateadas.
/***************************************************************************/
string ToStringRectangulo(Rectangulo r);

/***************************************************************************/
/***************************************************************************/

int main() {
	
	Rectangulo r;
	
	cout << "Introducir coordenada x superior izquierda: ";
	cin >> r.superiorizq.x;
	
	cout << "Introducir coordenada y superior izquierda: ";
	cin >> r.superiorizq.y;
	cout << endl;
	
	do {
		cout << "Introducir coordenada x inferior derecha: ";
		cin >> r.inferiorcha.x;
	} while (r.inferiorcha.x <= r.superiorizq.x);

	do {
		cout << "Introducir coordenada y inferior derecha: ";
		cin >> r.inferiorcha.y;		
	} while (r.inferiorcha.y >= r.superiorizq.y);

	cout << endl;
	
	Circunferencia c = CalcularCircunferenciaCentrada(r);
	
	// Resultados
	string rectangulo_string = ToStringRectangulo(r);
	string circunferencia_string = ToStringCircunferencia(c);
	
	cout << rectangulo_string;
	cout << "Area del rectangulo: " << AreaRectangulo(r) << endl;
	cout << endl;

	cout << "Menor circunf. con area mayor que la del rectangulo:" << endl;
	cout << endl;
	cout << circunferencia_string;
	cout << "Area de la circunferencia: " << AreaCircunferencia(c.radio);

	return 0;
}

/***************************************************************************/
/***************************************************************************/

/***************************************************************************/
// Función que calcula el punto central de una circunferencia centrada 
// en un rectángulo.
//
// Parámetros:
//   r, estructura Rectangulo con las coordenadas de los vértices.
//
// Devuelve:
//   Un Punto2D con las coordenadas (x, y) del centro geométrico.
/***************************************************************************/
Punto2D CalcularCentroCircunferencia(Rectangulo r) {
	Punto2D centro;
	centro.x = (r.superiorizq.x + r.inferiorcha.x) / 2;
	centro.y = (r.superiorizq.y + r.inferiorcha.y) / 2;
	return centro;
}

/***************************************************************************/
// Función que calcula el área de una circunferencia a partir de su radio.
//
// Parámetros:
//   radio, valor del radio de la circunferencia.
//
// Devuelve:
//   El área correspondiente usando la fórmula A = PI * r * r.
/***************************************************************************/
double AreaCircunferencia(double radio) {
	const double PI = 6 * asin(0.5);  // p = 3.141592...
	return PI * radio * radio;
}

/***************************************************************************/
// Función que calcula la circunferencia centrada en el rectángulo 
// cuya área es mayor que la del rectángulo, usando incrementos sucesivos.
//
// Parámetros:
//   r, estructura Rectangulo sobre la cual se basa el cálculo.
//
// Devuelve:
//   Una estructura Circunferencia con el centro y el radio calculados.
/***************************************************************************/
double AreaRectangulo(Rectangulo r) {
	double base = fabs(r.inferiorcha.x - r.superiorizq.x);
	double altura = fabs(r.superiorizq.y - r.inferiorcha.y);
	return base * altura;	
}

/***************************************************************************/
// Determina la circunferencia centrada más pequeña cuya área supera 
// la del rectángulo, incrementando el radio de forma progresiva.
/***************************************************************************/
Circunferencia CalcularCircunferenciaCentrada(Rectangulo r) {
	
	const double RADIO_INICIAL = 0.5;   // Valor inicial del radio
	const double INCREMENTO = 0.25;      
	
	double radio_actual = RADIO_INICIAL;
	
	// Cálculo del área del rectángulo y de la circunferencia inicial
	double area_rectangulo = AreaRectangulo(r);
	double area_circunferencia = AreaCircunferencia(radio_actual);
	
	// Incrementar el radio hasta que el área de la circunferencia
	// sea estrictamente mayor que la del rectángulo
	while (area_circunferencia <= area_rectangulo) {
		radio_actual += INCREMENTO;
		area_circunferencia = AreaCircunferencia(radio_actual);
	}
	
	Circunferencia c;
	c.radio = radio_actual;
	c.centro = CalcularCentroCircunferencia(r);
	
	return c;
}

/***************************************************************************/
// Función que genera una cadena descriptiva con los datos de una 
// circunferencia (centro y radio).
//
// Parámetros:
//   c, estructura Circunferencia.
//
// Devuelve:
//   Una cadena de texto con la información formateada.
/***************************************************************************/
string ToStringCircunferencia(Circunferencia c) {
    string resultado = "Circunferencia:\n";
    resultado += "  Centro -> (" + to_string(c.centro.x) + ", "; 
	resultado += to_string(c.centro.y) + ")\n";
    resultado += "  Radio  -> " + to_string(c.radio) + "\n";
    return resultado;
}

/***************************************************************************/
// Función que genera una cadena descriptiva con los datos de un 
// rectángulo (vértices).
//
// Parámetros:
//   r, estructura Rectangulo.
//
// Devuelve:
//   Una cadena de texto con las coordenadas formateadas.
/***************************************************************************/
string ToStringRectangulo(Rectangulo r) {
    string resultado = "Rectangulo:\n";
    resultado += "  Superior Izquierda -> (" + to_string(r.superiorizq.x); 
	resultado += ", " + to_string(r.superiorizq.y) + ")\n";
    resultado += "  Inferior Derecha   -> (" + to_string(r.inferiorcha.x); 
	resultado += ", " + to_string(r.inferiorcha.y) + ")\n";
    return resultado;
}

/***************************************************************************/
/***************************************************************************/
