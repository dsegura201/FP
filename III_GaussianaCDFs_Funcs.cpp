/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 7
//
/*
    Programa que calcula y muestra la función gaussiana (función de densidad 
    normal) y su correspondiente función de distribución acumulada (CDF) para 
    distintos valores de x, dentro de un rango de +-3 desviaciones típicas 
    alrededor de la media.

    Se proporcionan dos métodos para calcular la CDF:
      - Método 1: integración numérica simple (suma de rectángulos).
      - Método 2: aproximación mediante una fórmula racional.

    Entradas:
        - media (mu)
        - desviación típica (s).

    Salidas:
        - Tabla de valores con:
            - x
            - g(x): densidad gaussiana
            - CDF_1(x): valor aproximado de la CDF mediante integración
            - CDF_2(x): valor aproximado de la CDF mediante fórmula cerrada
*/
/***************************************************************************/

#include <iostream>   
#include <cmath>      // Inclusión de los recursos matemáticos 
#include <iomanip>     

using namespace std;

/***************************************************************************/
// Función: CalcularGaussiana
//
// Calcula el valor de la función de densidad gaussiana en un punto x,
// definida como:
//
//                         1
// g(x) = ---------------------------------- * e^(-0.5 * ((x - mu)/s)^2)
//              s * sqrt(2*PI)
//
// Parámetros:
//    x : valor de la variable
//    mu: media o esperanza de la distribución
//    s : desviación típica  
//
// PRE: s > 0
// 
// Devuelve: valor de la función gaussiana en x
/***************************************************************************/
double CalcularGaussiana (double x, double mu, double s) {
	
	const double PI = 6 * asin(0.5);  // Definición de PI
	
	// Estandarización de la variable
	double z = (x - mu) / s;
    
	double coeficiente = 1.0 / (s * sqrt(2*PI));
    double exponente   = exp(-0.5 * z * z);

    double resultado = coeficiente * exponente;

    return resultado;       	
}

/***************************************************************************/
// Función: CalcularCDF_1
//
// Aproxima la función de distribución acumulada (CDF) de una distribución 
// normal N(mu, s) mediante suma de áreas de rectángulos.
//
// Parámetros:
//    x : valor hasta el que se calcula la probabilidad acumulada
//    mu: media
//    s : desviación típica
//
// PRE: s > 0
//
// Devuelve: 
//   Valor aproximado de P(X = x)
//
/***************************************************************************/
double CalcularCDF_1(double x, double mu, double s) {
    
	const int RANGO_DESVIACIONES = 3;  // Número de desviaciones estándar
    const double SALTO = 0.001;        // Incremento de integración

    double x_inicial = mu - RANGO_DESVIACIONES * s;
    double suma = 0.0;

    double xi;  			// Punto actual
    double xi_siguiente;  	// Próximo punto

    // Suma de áreas de los rectángulos
    for (xi = x_inicial; xi + SALTO < x; xi += SALTO) {
        double g_xi = CalcularGaussiana(xi, mu, s);
        suma += g_xi * SALTO;
    }

    // Último tramo hasta x
    double resto = x - xi;
    if (resto > 0) {
        double g_xi = CalcularGaussiana(xi, mu, s);
        suma += g_xi * resto;
    }

    return suma;
}

/***************************************************************************/
// Función: CalcularCDF_2
//
// Calcula la función de distribución acumulada (CDF) mediante una fórmula 
// de aproximación racional.
//
// Parámetros:
//    x : valor hasta el que se calcula la probabilidad acumulada
//    mu: media
//    s : desviación típica
//
// PRE: s > 0
//
// Devuelve: 
//   Valor aproximado de P(X = x)
//
/***************************************************************************/
double CalcularCDF_2(double x, double mu, double s) {
    
    // Coeficientes de la aproximación
    const double B0 = 0.231641900;
    const double B1 = 0.319381530;
    const double B2 = -0.356563782;
    const double B3 = 1.781477937;
    const double B4 = -1.821255978;
    const double B5 = 1.330274429;
    
	// Estandarizamos la variable
    double z = (x - mu) / s;
    double abs_z = fabs(z);
    
    // Cálculo de t
    double t = 1.0 / (1 + B0 * abs_z);
    
    // Potencias de t
    double t2 = t * t;
    double t3 = t2 * t;
    double t4 = t3 * t;
    double t5 = t4 * t;
    
    // Valor de la función gaussiana estándar g(|z|)
    double g_absz = CalcularGaussiana(abs_z, 0, 1);
    
    // Cálculo de w  
    double w = 1.0 - g_absz * (B1*t + B2*t2 + B3*t3 + B4*t4 + B5*t5);
    
    // Ajuste según el signo de z
    double resultado;

    if (z >= 0) {
		resultado = w;
    }   
    else {
		resultado = 1.0 - w;
	}
	
    return resultado;
}

/***************************************************************************/
/***************************************************************************/

int main() {
	
	cout.setf(ios::fixed);       // Mostrar los números en notación fija
    cout.setf(ios::showpoint);   // Mostrar siempre el punto decimal
	
	// ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
	
	double media;		// Entrada: media (u)
	double desviacion;	// Entrada: desviación típica (s)
	 
	const double SALTO_X_CONSEC  = 0.25;	// Paso entre valores de x
	const int RANGO_DESVIACIONES = 3;   	// número de desv. a cada lado
		
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introduzca la media: ";
    cin >> media; // La media puede ser negativa
    
    // La desviación típica debe ser positiva
    do {
        cout << "Introduzca la desviacion tipica: ";
        cin >> desviacion;
    } while (desviacion <= 0);  
    
    cout << endl;
    
    // Cálculo de los límites de x
    double x_inicial = media - RANGO_DESVIACIONES * desviacion;
    double x_final = media + RANGO_DESVIACIONES * desviacion;
    
    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------
    
    for (double i = x_inicial; i <= x_final; i += SALTO_X_CONSEC) {
    	
		// Cálculos para cada x
	    double g = CalcularGaussiana(i, media, desviacion);
	    double cdf_1 = CalcularCDF_1(i, media, desviacion);
	    double cdf_2 = CalcularCDF_2(i, media, desviacion);
		
    	// Presentación de resultados
    	cout << "x = " << setw(8) << setprecision(4) << i
			 << " | g(x) = " << setw(10) << setprecision(7) << g
 			 << " | CDF_1(x) = " << setw(10) << setprecision(7) << cdf_1
			 << " | CDF_2(x) = " << setw(10) << setprecision(7) << cdf_2 
			 << endl;
    }
		
	return 0;
}
