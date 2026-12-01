/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* Este programa lleva a cabo tres cálculos a partir de tres funciones:

	1. Calcula todos los valores de x que toma la función en el intervalo 
	
	2. Calcula la distribución acumulada CDF basada en la integral de menos
	infinito hasta x.
	
	3. Calcula distribución acumulada CDF mediante un método de aproximación.
*/
/******************************************************************************/

#include <iostream> // Inclusión de los recursos de E/S
#include <cmath> 	// Inclusión de los recursos matemáticos
#include <iomanip>

using namespace std;

/******************************************************************************/
/********************************CONSTANTES************************************/
/******************************************************************************/

const double PI = 3.1415926;	
	
/******************************************************************************/
/******************************************************************************/

class ClaseGaussiana {

	private:
		
		double media;
		double desv_tipica;
	
	public:
		
		// Inicializamos el objeto mediante un constructor
		ClaseGaussiana (double media, double desv_tipica):
			media (media), desv_tipica (desv_tipica) {}
		
		// Creación de los métodos Get, para acceder a los metodos privados
		double GetEsperanza (void) {
			return(media);
		}
		
		double GetDesviacion (void){
			return(desv_tipica);
		}
		
		/**********************************************************************/
		//
		// Devuelve un string con la distribucion normal que sigue la funcion.
		//
		/**********************************************************************/
		string ToString (){
			string cad;
			
			cad = "N(" + to_string(media) + ", " + to_string(desv_tipica) 
			+ ")";
			
			return(cad);
		}
		
		////////////////////////////////////////////////////////////////////////
		///////////////////////////CÁLCULO DE g(x)//////////////////////////////
		////////////////////////////////////////////////////////////////////////
		
		double Gaussiana (double x) {
		
			return (exp (-0.5 * pow ((x - media)/desv_tipica, 2)) / 
		    (desv_tipica * sqrt(2*PI)));
		}
		
		////////////////////////////////////////////////////////////////////////
		///////////////////////////CÁLCULO DE CDF(x)////////////////////////////
		////////////////////////////////////////////////////////////////////////
		double CDF_B (double x) {
	        const double SALTO_CDF = 0.001;	

	        // Cálculos
	        double abscisa_inic = media-(3*desv_tipica); 
	        double abscisa_fin  = x;
	        
			// Denominador 
	        double d = desv_tipica*sqrt(2*PI);

	        // Hacemos la integral como una suma:
	        double suma_g_abs = 0.0; 
	
	        for (double abs=abscisa_inic; abs<abscisa_fin; abs+=SALTO_CDF) {
	
		       double g_abs = exp (-0.5*pow((abs-media)/desv_tipica, 2)) / d;
		       suma_g_abs += g_abs;
		    }
		    
			// Devovolvemos el resultado (integral)
	        return (suma_g_abs * SALTO_CDF);
	    }
	    
	    ////////////////////////////////////////////////////////////////////////
		//////////////////////////APROXIMACIÓN DE CDF(x)////////////////////////
		////////////////////////////////////////////////////////////////////////
	    
	    double CDF_C (double x) {
	    	
			// Se resuelve mediante una formula, donde son constantes:
	    	const double B0 =  0.231641900;
	        const double B1 =  0.319381530;
	        const double B2 = -0.356563782;
	        const double B3 =  1.781477937;
	        const double B4 = -1.821255978;
	        const double B5 =  1.330274429;

	        // Estandarizar la distribución gaussiana  
	        // Si x -> N(m,s) y z = (x-m)/s entonces z -> N(0,1)    
	        double z = (x-media)/desv_tipica; 	// variable aleatoria N(0,1)  
	
	        double t = 1.0 / (1 + B0*fabs(z));
	        double t2 = t*t;
	        double t3 = t2*t; 					// t*t*t
	        double t4 = t3*t; 					// t*t*t*t
	        double t5 = t4*t; 					// t*t*t*t*t

	        ClaseGaussiana g_estandarizada (0,1);
			
			// Cálculos
	        double g_std_x = g_estandarizada.Gaussiana(fabs(z));
	        double w = 1.0 - g_std_x * (B1*t + B2*t2 + B3*t3 + B4*t4 + B5*t5);

	        return (x>=0.0 ? w : 1.0-w);
	    }
};

/******************************************************************************/
/*****************************PROGRAMA PRINCIPAL*******************************/
/******************************************************************************/

int main(){ // Programa principal 
	
	cout.setf(ios::fixed);			// Notación de punto fijo para los reales
	cout.setf(ios::showpoint);		// Mostrar siempre decimales

	double media;
	double desv_tipica;
	
	// Entrada de datos	
	cout << "Introduzca la esperanza: ";
	cin >> media;
	
	do{
		cout << "Introduzca la desviacion tipica: ";
		cin >> desv_tipica;
	}
	while (desv_tipica <= 0);
	
	// Creación del objeto g
	ClaseGaussiana g (media, desv_tipica);
	
	// Distribucion normal
	cout << endl;
	cout << "Esta gaussiana sigue una distribución normal de " << g.ToString();
	cout << endl;
	cout << endl;
	
	// Constantes
	const double SALTOABS = 3.0;
	const double SALTO  = 0.25;
	
	// Cálculos y salida de datos
	double x_inicial = g.GetEsperanza() - SALTOABS*g.GetDesviacion();
	double x_final 	 = g.GetEsperanza() + SALTOABS*g.GetDesviacion();
	
	for (double x = x_inicial; x <= x_final; x += SALTO) {
		
		double g_x 		= g.Gaussiana(x);	    // g(x)
		double cdf_1_x	= g.CDF_B(x); 			// CDF_B(x) 
		double cdf_2_x	= g.CDF_C(x); 			// CDF_C(x) 
	
		// Presentación de resultados
		cout << "g (" << setw(11) << setprecision(7) << x << ") = " 
			 << setw(10) << setprecision(7) << g_x << "       ";
		cout << "CDF_B (" << setw(11) << setprecision(7) << x << ") = " 
			 << setw(10) << setprecision(7) << cdf_1_x << "       ";
		cout << "CDF_C (" << setw(11) << setprecision(7) << x << ") = " 
			 << setw(10) << setprecision(7) << cdf_2_x;			
		
		cout << endl;
	}
	
	return 0;
}
