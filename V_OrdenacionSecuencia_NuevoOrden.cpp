/******************************************************************************/
// DAVID SEGURA SANCHEZ - FUNDAMENTOS DE PROGRAMACION

// Este programa pide el número de elementos de la secuencia 
// (cuántas casillas se van a ocupar), rellena esa secuencia con números
// aleatorios entre 0 y 999, la ordena con los métodos implementados 
// y muestra el resultado:

//		1. Por selección
//		2. Por inserción
//		3. Por intercambio 
//		4. Por intercambio mejorado	
	
/******************************************************************************/

#include <iostream>
#include <string>
#include <random>  // Para la generación de números pseudoaleatorios
#include <chrono>  // Para la semilla

using namespace std;

////////////////////////////////////////////////////////////////////////////////

class SecuenciaEnteros {

private:

    static const int TAMANIO = 10000; 			// Núm.casillas disponibles
    int vector_privado[TAMANIO];

    // PRE: 0 <=total_utilizados <= TAMANIO
    int total_utilizados; 						// Núm.casillas ocupadas
    
	// Método que intercambia el contenido de dos posiciones dadas de un
	// vector
	void IntercambiaComponentes_en_Posiciones(int pos_izda, int pos_dcha) {
		
		int intercambia;
		
		intercambia = vector_privado[pos_izda];
		vector_privado[pos_izda] = vector_privado[pos_dcha];
		vector_privado[pos_dcha] = intercambia;
	}
	
public:

    /***********************************************************************/
    //
	// Constructor sin argumentos
	//
	/***********************************************************************/
    SecuenciaEnteros (void) : total_utilizados (0)
    {}

    /***********************************************************************/
    //
	// Devuelve el número de casillas ocupadas
	//
	/***********************************************************************/
    int TotalUtilizados (void) {
    	
        return (total_utilizados);
    }

    /***********************************************************************/
    //
	// Devuelve el número de casillas disponibles
    //
	/***********************************************************************/
    int Capacidad (void) {
    	
        return (TAMANIO);
    }

    /***********************************************************************/
    //
	// "Vacía" completamente la secuencia
    //
	/***********************************************************************/
	void EliminaTodos() {
		total_utilizados = 0;
	}
	
	/***********************************************************************/
	//
	// Método que busca la posición del mínimo entre dos posiciones del vector
	//
	// PRE: 0 <= izda <= dcha < total_utilizados
	//
	/***********************************************************************/
	int PosicionMinimoEntre (int izda, int dcha) {
		
		int posicion_minimo = -1;
		int minimo;
		
		minimo = vector_privado[izda]; 	// Se comienza asignando el mínimo
		posicion_minimo = izda;        	// a la posición izda
		
	
		for (int i = izda+1 ; i <= dcha ; i++){
			if (vector_privado[i] < minimo){
				minimo = vector_privado[i];
				posicion_minimo = i;
			}
		}
		
		return posicion_minimo;
	}

    /***********************************************************************/
    // Añade un elemento ("nuevo") al vector.
    //
    // PRE: total_utilizados < TAMANIO
    // 		La adición se realiza si hay alguna casilla disponible.
    // 		El nuevo elemento se coloca al final del vector.
    // 		Si no hay espacio, no se hace nada.
	/***********************************************************************/
    void Aniade (int nuevo)
    {
        if (total_utilizados < TAMANIO){
            vector_privado[total_utilizados] = nuevo;
            total_utilizados++;
        }
    }

    /***********************************************************************/
    //
	// Devuelve el elemento de la casilla "indice"
    //
	// PRE: 0 <= indice < total_utilizados
    //
	/***********************************************************************/
    int Elemento (int indice)
    {
        return (vector_privado[indice]);
    }

    /***********************************************************************/
    // Cambia el contenido de la casilla "indice" por el valor "nuevo"
    // PRE: 0 <= indice < total_utilizados
	/***********************************************************************/
   	void Modifica (int indice, int nuevo) {
   		
		if ((indice >= 0) && (indice < total_utilizados))
			vector_privado[indice] = nuevo;
   	}
   	
    /***********************************************************************/
    // Eliminar el carácter de la posición dada por "indice".
    // Realiza un borrado físico (desplazamiento y sustitución).
    // PRE: 0 <= indice < total_utilizados
    /***********************************************************************/
    void Elimina (int indice) {
    	
        if ((indice >= 0) && (indice < total_utilizados)) {

            int tope = total_utilizados-1; // posic. del último

            for (int i = indice ; i < tope ; i++)
                vector_privado[i] = vector_privado[i+1];

            total_utilizados--;
        }
    }
 
    /***********************************************************************/
    // Inserta el carácter "nuevo" en la posición dada por "indice".
    // Desplaza todos los caracteres una posición a la derecha antes de 
	// copiar en "indice" en valor "nuevo".
	// PRE: 0 <= indice < total_utilizados
    // PRE: total_utilizados < TAMANIO
    // 		La inseerción se realiza si hay alguna casilla disponible.
    // 		Si no hay espacio, no se hace nada.
    /***********************************************************************/
	void Inserta (int indice, int valor_nuevo) {
        if ((indice >= 0) && (indice < total_utilizados) 
		    && (total_utilizados < TAMANIO)) {
		
			for (int i = total_utilizados ; i > indice ; i--)
				vector_privado[i] = vector_privado[i-1];
			
			vector_privado[indice] = valor_nuevo;
			total_utilizados++;		
		}
	}
   
    /***********************************************************************/
    // Compone un string con todos los caracteres que están
    // almacenados en la secuencia y lo devuelve.
	/***********************************************************************/
    string ToString()
    {
        string cadena;

        for (int i=0; i<total_utilizados; i++)
            cadena = cadena + to_string(vector_privado[i]);

        return (cadena);
    }

	// 1. ORDENACIÓN POR SELECCIÓN
	
    void OrdenaSeleccion_NuevoOrden() {
    	
		int pos_min;
		
		for (int izda = 0 ; izda < total_utilizados ; izda++){
			
			pos_min = PosicionMinimoEntre (izda, total_utilizados-1);
			IntercambiaComponentes_en_Posiciones (izda, pos_min);
		}
	}
	
	// 2. ORDENACIÓN POR INSERCIÓN
	
	void OrdenaInsercion_NuevoOrden(){
		
		int izda, i;
		int a_desplazar;
		
		for (izda = 1; izda < total_utilizados; izda++){
			a_desplazar = vector_privado[izda];
			
			for (i = izda; i > 0 && a_desplazar < vector_privado[i-1]; i--)
				vector_privado[i] = vector_privado[i-1];
				
			vector_privado[i] = a_desplazar;
		}
	}
	
	// 3. ORDENACIÓN POR INTERCAMBIO
	 	
	void OrdenaIntercambio_NuevoOrden(){
	
		int izda, i;
		
		for (izda = 0; izda < total_utilizados; izda++){
			
			for (i = total_utilizados-1 ; i > izda ; i--){
				
				if (vector_privado[i] < vector_privado[i-1]){
					
					IntercambiaComponentes_en_Posiciones(i, i-1);
				}
			}
		}
	}
	
	// 4. ORDENACIÓN POR INTERCAMBIO MEJORADO
	
	void OrdenaIntercambioMejorado_NuevoOrden(){
		
		int izda, i;
		bool cambio;
		
		cambio = true;
		
		for (izda = 0; izda < total_utilizados && cambio; izda++){
			
			cambio = false;
			
			for (i = total_utilizados-1; i > izda; i--){
				
				if (vector_privado[i] < vector_privado[i-1]){
					
					IntercambiaComponentes_en_Posiciones(i, i-1);
					cambio = true;
				}
			}
		}
	}
};

////////////////////////////////////////////////////////////////////////////////

class Cronometro {
	
	private:
	
	   typedef std::chrono::time_point<std::chrono::steady_clock>
	           Punto_en_el_Tiempo;
	   typedef chrono::duration <double, nano> IntervaloTiempo;
	
	   Punto_en_el_Tiempo inicio;
	   Punto_en_el_Tiempo final;

	public:
	
		void Reset() { 
			inicio = chrono::steady_clock::now();
		}
	

		double NanoSegundosTranscurridos() {
			final = chrono::steady_clock::now();		
			IntervaloTiempo diferencia = final - inicio;
			return (diferencia.count());
		}
		
		
		double MiliSegundosTranscurridos() {
			final = chrono::steady_clock::now();		
			IntervaloTiempo diferencia = final - inicio;
			return (diferencia.count()/1e6);
		}
};

////////////////////////////////////////////////////////////////////////////////

class GeneradorAleatorioEnteros {  

	private:
	
		mt19937 generador_mersenne;    // Mersenne twister
		uniform_int_distribution<int>  distribucion_uniforme;
		
		long long Nanosec(){
			return 
			(chrono::high_resolution_clock::now().time_since_epoch().count());
		}

	public:
		
		GeneradorAleatorioEnteros() : GeneradorAleatorioEnteros(0, 1) {}
		
		GeneradorAleatorioEnteros(int min, int max) {
	
			const int A_DESCARTAR = 70000;
			
			// ACM TOMS Volume 32 Issue 1, March 2006
			auto semilla = Nanosec();
			generador_mersenne.seed(semilla);
			generador_mersenne.discard(A_DESCARTAR);
			distribucion_uniforme = uniform_int_distribution<int> (min, max);
		}
	
		int Siguiente(){
			
	  		return (distribucion_uniforme(generador_mersenne));
		}
};

////////////////////////////////////////////////////////////////////////////////

int main() // Programa principal
{
	// Creación de objetos
	Cronometro cronometro;
	GeneradorAleatorioEnteros generador (0, 999);
	SecuenciaEnteros secuencia;
	
	int elementos;
	
	// Entrada de datos
	cout << "Introduzca el numero de elementos: ";
	cin >> elementos;
	cout << endl;
	
	for (int i = 0; i < elementos; i++)
		secuencia.Aniade(generador.Siguiente());
		
	// Secuencias
	SecuenciaEnteros secuencia1(secuencia);
	SecuenciaEnteros secuencia2(secuencia);
	SecuenciaEnteros secuencia3(secuencia);
	
	// 1. ORDENACIÓN POR SELECCIÓN
	cout << "1. ORDENACIÓN POR SELECCIÓN";
	cout << endl;
	
	cronometro.Reset();
	secuencia.OrdenaSeleccion_NuevoOrden();
	cout << "Milisegundos transcurridos: " << 
	cronometro.MiliSegundosTranscurridos();
	cout << endl;
	
	for (int i = 0; i < elementos; i++)
		cout << secuencia.Elemento(i) << " ";
	cout << endl << endl;

	// 2. ORDENACIÓN POR INSERCIÓN
	cout << "2. ORDENACIÓN POR INSERCIÓN";
	cout << endl;
	
	cronometro.Reset();
	secuencia1.OrdenaInsercion_NuevoOrden();
	cout << "Milisegundos transcurridos: " << 
	cronometro.MiliSegundosTranscurridos();
	cout << endl;
	
	for(int i = 0; i < elementos; i++)
		cout << secuencia1.Elemento(i) << " ";
	cout << endl << endl;
	
	// 3. ORDENACIÓN POR INTERCAMBIO
	cout << "3. ORDENACIÓN POR INTERCAMBIO";
	cout << endl;
	
	cronometro.Reset();
	secuencia2.OrdenaIntercambio_NuevoOrden();
	cout << "Milisegundos transcurridos: " << 
	cronometro.MiliSegundosTranscurridos();
	cout << endl;
	
	for(int i = 0; i < elementos; i++)
		cout << secuencia2.Elemento(i) << " ";
	cout << endl << endl;
	
	// 4. ORDENACIÓN POR INTERCAMBIO MEJORADO
	cout << "4. ORDENACIÓN POR INTERCAMBIO MEJORADO";
	cout << endl;
	
	cronometro.Reset();
	secuencia3.OrdenaIntercambioMejorado_NuevoOrden();
	cout << "Milisegundos transcurridos: " << 
	cronometro.MiliSegundosTranscurridos();
	cout << endl;
	
	for(int i = 0; i < elementos; i++)
		cout << secuencia3.Elemento(i) << " ";
	
	cout << endl;
		
	return 0;
}
