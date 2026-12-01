/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 8
//
/*
    Programa que calcula y muestra los valores de la función de densidad 
    y de la función de distribución acumulada (CDF) de una distribución 
    normal o gaussiana.

    La distribución se define mediante dos parámetros:
      - media (mu)
      - desviación típica (s)

    El programa permite al usuario introducir diferentes gaussianas 
    y calcula para cada una los valores g(x), CDF_1(x) y CDF_2(x) en 
    un rango de +-3s alrededor de la media.

    Entradas:
        - Media (número real)
        - Desviación típica positiva (número real)
        - Confirmación del usuario para continuar

    Salidas:
        - Tabla de valores x, g(x), CDF_1(x) y CDF_2(x)
*/
/***************************************************************************/

#include <iostream>   
#include <cmath>      // Inclusión de los recursos matemáticos 
#include <iomanip>     

using namespace std;

/***************************************************************************/
// Estructura que gaussiana
//
// Campos:
//   media,       valor de la esperanza o media aritmética de la distribución.
//   desviacion,  valor de la desviación típica que indica la dispersión.
/***************************************************************************/
struct Gaussiana {
    double media;        // Esperanza o media 
    double desviacion;   // Desviación típica
};

/***************************************************************************/
// Función que calcula el valor de la función de densidad de probabilidad 
// de una distribución gaussiana en un punto x.
//
// Fórmula:
//   g(x) = (1 / (s * sqrt(2p))) * exp( -0.5 * ((x - mu)/s)^2 )
//
// Parámetros:
//   x, punto en el que se evalúa la función.
//   g, estructura Gaussiana con los valores de media y desviación.
//
// Devuelve:
//   El valor real de g(x) en el punto indicado.
/***************************************************************************/
double CalcularGaussiana(double x, Gaussiana g);

/***************************************************************************/
// Función que aproxima la función de distribución acumulada (CDF) mediante
// integración numérica (suma de rectángulos).
//
// Parámetros:
//   x, punto límite de integración.
//   g, estructura Gaussiana (media y desviación).
//
// Devuelve:
//   Valor aproximado de la probabilidad acumulada desde mu - 3s hasta x.
/***************************************************************************/
double CalcularCDF_1(double x, Gaussiana g);

/***************************************************************************/
// Función que calcula la función de distribución acumulada (CDF) usando
// una aproximación polinómica clásica.
//
// Parámetros:
//   x, punto de evaluación.
//   g, estructura Gaussiana (media y desviación).
//
// Devuelve:
//   Valor de la probabilidad acumulada hasta x.
/***************************************************************************/
double CalcularCDF_2(double x, Gaussiana g);

/***************************************************************************/
// Función que solicita al usuario una respuesta de tipo sí/no, 
// garantizando una respuesta válida.
//
// Parámetros:
//   pregunta, cadena de texto que se muestra al usuario.
//
// Devuelve:
//   true  si el usuario responde 'S' o 's'.
//   false si responde 'N' o 'n'.
/***************************************************************************/
bool LeeOpcion2Alternativas(string pregunta);

/***************************************************************************/
/***************************************************************************/

int main() {
	
	cout.setf(ios::fixed);       // Mostrar los números en notación fija
    cout.setf(ios::showpoint);   // Mostrar siempre el punto decimal
    
	const double SALTO_X  = 0.25;			// Paso entre valores de x
	const int RANGO_DESVIACIONES = 3;   	// número de desv. a cada lado
	
	bool seguir_leyendo = true;
	
	while (seguir_leyendo) {
		
		Gaussiana g;
	
	    cout << "Introduzca la media: ";
	    cin >> g.media; 			// La media puede ser negativa
	
	    do {
	        cout << "Introduzca la desviacion tipica (positiva): ";
	        cin >> g.desviacion;
	    } while (g.desviacion <= 0); // La desviación típica debe ser positiva
	    
	    cout << endl;
	    
	    // Cálculo de los límites de x
		double x_ini = g.media - RANGO_DESVIACIONES * g.desviacion;
	    double x_fin = g.media + RANGO_DESVIACIONES * g.desviacion;
	    
	    // ---------------------------------------------------------------------
	    // Cálculos
	    // ---------------------------------------------------------------------
	    
	    for (double x = x_ini; x <= x_fin; x += SALTO_X) {
	        
			double gx = CalcularGaussiana(x, g);
	        double cdf1 = CalcularCDF_1(x, g);
	        double cdf2 = CalcularCDF_2(x, g);
			
	    	// Presentación de resultados
	    	cout << "x = " << setw(8) << setprecision(4) << x
				 << " | g(x) = " << setw(10) << setprecision(7) << gx
	 			 << " | CDF_1(x) = " << setw(10) << setprecision(7) << cdf1
				 << " | CDF_2(x) = " << setw(10) << setprecision(7) << cdf2 
				 << endl;
	    }
			
		cout << endl;
		
		seguir_leyendo = 
		LeeOpcion2Alternativas("Desea introducir otra gaussiana? (s/n): ");
		
	} 
		
	return 0;
}

/***************************************************************************/
// Función que calcula el valor de la función de densidad de probabilidad 
// de una distribución gaussiana en un punto x.
//
// Fórmula:
//   g(x) = (1 / (s * sqrt(2p))) * exp( -0.5 * ((x - mu)/s)^2 )
//
// Parámetros:
//   x, punto en el que se evalúa la función.
//   g, estructura Gaussiana con los valores de media y desviación.
//
// Devuelve:
//   El valor real de g(x) en el punto indicado.
/***************************************************************************/
double CalcularGaussiana(double x, Gaussiana g) {

    const double PI = 6 * asin(0.5);   
    double z = (x - g.media) / g.desviacion;
    double coef = 1.0 / (g.desviacion * sqrt(2 * PI));
    double expn = exp(-0.5 * z * z);

    return coef * expn;
}

/***************************************************************************/
// Función que aproxima la función de distribución acumulada (CDF) 
// mediante integración numérica (suma de rectángulos).
//
// Parámetros:
//   x, punto límite de integración.
//   g, estructura Gaussiana (media y desviación).
//
// Devuelve:
//   Valor aproximado de la probabilidad acumulada desde mu - 3s hasta x.
//
/***************************************************************************/
double CalcularCDF_1(double x, Gaussiana g) {
    
	const int RANGO_DESVIACIONES = 3;  // Número de desviaciones estándar
    const double SALTO = 0.001;        // Incremento de integración

    double x_inicial = g.media - RANGO_DESVIACIONES * g.desviacion;
    double suma = 0.0;
    double xi;

    // Cálculo de áreas bajo la curva (suma de rectángulos)
    for (xi = x_inicial; xi + SALTO < x; xi += SALTO) {
        suma += CalcularGaussiana(xi, g) * SALTO;
    }

    // Último tramo si no coincide exactamente
    double resto = x - (x - fmod(x - x_inicial, SALTO));
    if (resto > 0) {
    	suma += CalcularGaussiana(x, g) * resto;
	}
        
    return suma;
}

/***************************************************************************/
// Función que calcula la función de distribución acumulada (CDF) 
// usando una aproximación polinómica estándar (Abramowitz y Stegun).
//
// Parámetros:
//   x, punto de evaluación.
//   g, estructura Gaussiana (media y desviación).
//
// Devuelve:
//   Valor de la probabilidad acumulada hasta x.
/***************************************************************************/
double CalcularCDF_2(double x, Gaussiana g) {
    
    const double B0 = 0.231641900;
    const double B1 = 0.319381530;
    const double B2 = -0.356563782;
    const double B3 = 1.781477937;
    const double B4 = -1.821255978;
    const double B5 = 1.330274429;
    
    double z = (x - g.media) / g.desviacion;
    double abs_z = fabs(z);
    
    double t = 1.0 / (1 + B0 * abs_z);
    
    double t2 = t * t;
    double t3 = t2 * t;
    double t4 = t3 * t;
    double t5 = t4 * t;
    
    Gaussiana n;
    n.media = 0;
    n.desviacion = 1;
    
    // Valor de la densidad gaussiana estándar
    double g_absz = CalcularGaussiana(abs_z, n);
    
    // Aproximación polinómica de la CDF estándar
    double w = 1.0 - g_absz * (B1*t + B2*t2 + B3*t3 + B4*t4 + B5*t5);
    
    // Ajuste según el signo de z
    double resultado;
    if (z >= 0)
		resultado = w;
    else
		resultado = 1.0 - w;
	
    return resultado;
}

/***************************************************************************/
// Función que solicita al usuario una respuesta de tipo sí/no,
// garantizando que solo se introduzcan caracteres válidos.
//
// Parámetros:
//   pregunta, cadena de texto que se muestra al usuario.
//
// Devuelve:
//   true  si el usuario responde 'S' o 's'.
//   false si responde 'N' o 'n'.
//
// Notas:
//   - Convierte la respuesta a mayúscula para facilitar la comparación.
//   - Se repite la lectura hasta que la respuesta sea válida.
/***************************************************************************/
bool LeeOpcion2Alternativas(string pregunta) {
	char respuesta;
	do {
		cout << pregunta;
		cin >> respuesta;
		respuesta = toupper(respuesta);
	} while (respuesta != 'S' && respuesta != 'N');
	return (respuesta == 'S');
}

/***************************************************************************/
/***************************************************************************/
