/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa pedira una matriz, un vector de referencia y las filas a 
comparar y decidira cual de ella es la mas similar al vector de referencia 
mediante la distancia euclidea entre ambos:

dist(x, y) = sqrt((x1-y1)^2 + ... + (xp-yp)^2)

*/
/******************************************************************************/

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

////////////////////////////////////////////////////////////////////////////////

class Lector {
	
	private:
		
		string titulo;
	
	public:
		
		// Constructor sin argumentos
		Lector (void) : titulo (""){}
		
		// Constructor con argumentos
		Lector (string cad) : titulo (cad){}
		
		// Método Set para fijar el campo "titulo"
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
		bool EsEntero (string cadena){
			
			int posicion = 0;
			int longitud = cadena.length();
			char caracter;
			bool entero_bien = true;
			
			if ((cadena.at(posicion) == '-') || (cadena.at(posicion) == '+'))
				posicion++;
				
			while (entero_bien && (posicion < longitud)){
				
				caracter = cadena.at(posicion);
				entero_bien = ((caracter >= '0') && (caracter <= '9'));
				posicion++;
			}
		
			return(entero_bien);
		}
		
		/**********************************************************************/
		// Lee un dato int.
		// La lectura está etiquetada con "titulo"
		// La lectura se efectúa repetidamente hasta que se introduce un valor
		// int correcto.
		/**********************************************************************/
		int LeeEntero (void){
			
			string cadena;
			
			do{
				
				cout << titulo;
				getline(cin, cadena);
				
			} while (!EsEntero(cadena));
			
			return (stoi(cadena));
		}
		
		/**********************************************************************/
		// Lee un dato int.
		// La lectura está etiquetada con "titulo"
		// PRE: menor <= mayor
		// POST: menor <= valor devuelto <= mayor
		/**********************************************************************/
		int LeeEnteroEnRango (int menor, int mayor){
			
			int numero;
			
			do{
				
				numero = LeeEntero ();
				
			} while ((numero<menor) || (numero>mayor));
			
			return (numero);
		}
		
		/**********************************************************************/
		// Lee un dato int que debe ser mayor o igual que "menor" y lo devuelve.
		// La lectura está etiquetada con "titulo"
		/**********************************************************************/
		int LeeEnteroMayorOIgual (int menor){
			
			int numero;
			
			do{
				
				numero = LeeEntero ();
				
			} while (numero < menor);
			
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
		bool EsReal (string cadena) {
				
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
		// Lee un dato double.
		// La lectura está etiquetada con "titulo"
		// La lectura se efectúa repetidamente hasta que se introduce un valor
		// double correcto.
		/**********************************************************************/
		double LeeReal (void){
			
			string cadena;
			
			do{
				
				cout << titulo;
				getline(cin, cadena);
				
			} while (!EsReal(cadena));
			
			return (stod(cadena));
		}
		
		/**********************************************************************/
		// Lee un dato double.
		// La lectura está etiquetada con "titulo"
		// PRE: menor <= mayor
		// POST: menor <= valor devuelto <= mayor
		/**********************************************************************/
		double LeeRealEnRango (int menor, int mayor) {
			
			double numero;
			
			do{
				
				numero = LeeReal ();
				
			} while ((numero<menor) || (numero>mayor));
			
			return (numero);
		}

		/*********************************************************************/
		// Lee un dato double que debe ser mayor o igual que "menor" y lo 
		// devuelve. 
		// La lectura está etiquetada con "titulo"
		/**********************************************************************/
		double LeeRealMayorOIgual (int menor) {
			
			double numero;
			
			do{
				
				numero = LeeReal ();
				
			} while (numero < menor);
			
			return (numero);
		}
};

////////////////////////////////////////////////////////////////////////////////

class SecuenciaEnteros{

	private:

    	static const int TAMANIO = 50; 			// Núm.casillas disponibles
    	int vector_privado[TAMANIO];

    	// PRE: 0<=total_utilizados<TAMANIO
    	int total_utilizados; 					// Núm.casillas ocupadas

	public:

    	// Constructor sin argumentos
    	SecuenciaEnteros (void) : total_utilizados (0) {}

    	// Devuelve el número de casillas ocupadas
    	int TotalUtilizados (void){
    		
        	return (total_utilizados);
    	}

    	// Devuelve el número de casillas disponibles
    	int Capacidad (void){
    		
        	return (TAMANIO);
    	}

    	// "Vacía" completamente la secuencia
		void EliminaTodos(){
			
			total_utilizados = 0;
		}

    	/*******************************************************************/
    	//
		// Añade un elemento ("nuevo") al vector.
		//
    	// PRE: total_utilizados < TAMANIO
    	// 		La adición se realiza si hay alguna casilla disponible.
    	// 		El nuevo elemento se coloca al final del vector.
    	// 		Si no hay espacio, no se hace nada.
		/*******************************************************************/
		//
    	void Aniade (int nuevo){
    		
        	if (total_utilizados < TAMANIO){
            	vector_privado[total_utilizados] = nuevo;
            	total_utilizados++;
        	}	
    	}

    	/*******************************************************************/
    	//
		// Devuelve el elemento de la casilla "indice"
    	//
		// PRE: 0 <= indice < total_utilizados
    	//
		/*******************************************************************/
    	int Elemento (int indice){
    		
        	return (vector_privado[indice]);
    	}

    	/*******************************************************************/
    	//
		// Cambia el contenido de la casilla "indice" por el valor "nuevo"
    	//
		// PRE: 0 <= indice < total_utilizados
    	//
		/*******************************************************************/
		void Modifica (int indice, int nuevo){
			
			if ((indice >= 0) && (indice < total_utilizados))
				vector_privado[indice] = nuevo;
   		}

    	/*******************************************************************/
    	//
		// Eliminar el real de la posición dada por "indice".
    	//
		// Realiza un borrado físico (desplazamiento y sustitución).
    	//
		// PRE: 0 <= indice < total_utilizados.
    	//
		/*******************************************************************/
    	void Elimina (int indice){
    		
        	if ((indice >= 0) && (indice < total_utilizados)) {

            	int tope = total_utilizados-1; // posic. del último

            	for (int i = indice ; i < tope ; i++)
                	vector_privado[i] = vector_privado[i+1];

            	total_utilizados--;
        	}
    	}
    
    	/*******************************************************************/
    	//
		// Inserta el real "nuevo" en la posición dada por "indice".
    	// Desplaza todos los reales una posición a la derecha antes de 
		// copiar en "indice" en valor "nuevo".
		//
		// PRE: 0 <= pos_insercion < total_utilizados
    	//
		// PRE: total_utilizados < TAMANIO
    	// 		La inserción se realiza si hay alguna casilla disponible.
    	// 		Si no hay espacio, no se hace nada.
    	//
    	/*******************************************************************/
		void Inserta (int pos_insercion, int valor_nuevo){
			
        	if ((pos_insercion >= 0) && (pos_insercion < total_utilizados) 
		   		 && (total_utilizados < TAMANIO)) {
		
				for (int i = total_utilizados; i > pos_insercion; i--)
					vector_privado[i] = vector_privado[i-1];
			
				vector_privado[pos_insercion] = valor_nuevo;
				total_utilizados++;		
			}
		}
		
		/*******************************************************************/
		//
		// Devuelve la posición del mínimo valor de la secuencia
		//
		// PRE: 0 <= izda <= dcha < total_utilizados
		//
		/*******************************************************************/
		int PosicionMinimo (int izda, int dcha){
			
			int posicion_minimo;
			int minimo;
	
			minimo = vector_privado[izda];
			posicion_minimo = izda;
	
			for (int i = izda; i <= dcha ; i++) {
	
				if (vector_privado[i] < minimo){
					minimo = vector_privado[i];
					posicion_minimo = i;
				}
			}
	
			return (posicion_minimo);
		}
	
		/*******************************************************************/
		//
		// Devuelve la posición del máximo valor de la secuencia
		//
		// PRE: 0 <= izda <= dcha < total_utilizados
		//
		/*******************************************************************/
		int PosicionMaximo (int izda, int dcha){
			
			int posicion_maximo;
			int maximo;
	
			maximo = vector_privado[izda];
			posicion_maximo = izda;
	
			for (int i = izda; i <= dcha ; i++) {
	
				if (vector_privado[i] > maximo){
					maximo = vector_privado[i];
					posicion_maximo = i;
				}
			}
	
			return (posicion_maximo);
		}
	
		/*******************************************************************/
		//
		// Devuelve el mínimo de la secuencia.
		//
		// PRE: 0 <= izda <= dcha < total_utilizados
		//
		/*******************************************************************/
		int Minimo (int izda, int dcha){
			
			return (vector_privado[PosicionMinimo(izda, dcha)]);
		}
	
		/*******************************************************************/
		//
		// Devuelve el máximo de la secuencia.
		//
		// PRE: 0 <= izda <= dcha < total_utilizados
		//
		/*******************************************************************/
		int Maximo (int izda, int dcha){
			
			return (vector_privado[PosicionMaximo(izda, dcha)]);
		}
	
		/*******************************************************************/
		// Representa mediante un dato string el estado del objeto. En este 
		// caso, muestra los elementos del vector dato miembro del objeto
		// dispuestos en una fila
		/*******************************************************************/
		string ToString (void){
			
			string cad;
			
			for (int i = 0; i < total_utilizados; i++){
				
				cad+= to_string(vector_privado[i]) + " ";
			}
			
			return(cad);
		}
};

////////////////////////////////////////////////////////////////////////////////

class TablaRectangularEnteros {

	private:

	    static const int NUM_FILS = 50; // Filas disponibles
	    static const int NUM_COLS = 40; // Columnas disponibles
	    
	    int matriz_privada[NUM_FILS][NUM_COLS];
	
	    // PRE: 0 < filas_utilizadas <= NUM_FILS
	    // PRE: 0 < col_utilizadas <= NUM_COLS
	    int filas_utilizadas;
	    int cols_utilizadas;

	public:

		// Constructor sin argumentos (Matriz nula)
		TablaRectangularEnteros(void): 
			filas_utilizadas(0), cols_utilizadas(0) {}
		
		/*******************************************************************/
		//
		// Constructor con argumentos
		//
		// Recibe "numero_de_columnas" que indica el número de 
		// columnas que deben tener TODAS las filas. 
		//
		// PRE: numero_de_columnas <= NUM_COLS
		//
		/*******************************************************************/
		TablaRectangularEnteros (int numero_de_columnas) : filas_utilizadas(0), 
			  cols_utilizadas(numero_de_columnas) {}
	
		/*******************************************************************/
		//
		// Constructor con argumentos 
		//
		// Recibe una secuencia de enteros. El número de elementos
		// de la secuencia es el valor que se usa como "col_utilizadas"
		//
		// PRE: primera_fila.TotalUtilizados() <= NUM_COLS
		//
		/*******************************************************************/
		TablaRectangularEnteros (SecuenciaEnteros primera_fila): 
			filas_utilizadas(0), 
			cols_utilizadas (primera_fila.TotalUtilizados()){
				
			Aniade(primera_fila); // Actualiza "filas_utilizadas"
		}
	
		// Método de lectura: número máximo de filas
		int CapacidadFilas (void){
			
			return (NUM_FILS);
		}
	
		// Método de lectura: número máximo de columnas
		int CapacidadColumnas (void){
			
			return (NUM_COLS);
		}
	
		// Método de lectura: número real de filas usadas
		int FilasUtilizadas (void){
			
			return (filas_utilizadas);
		}
	
		// Método de lectura: número real de columnas usadas
		int ColumnasUtilizadas (void){
			
			return (cols_utilizadas);
		}
	
		/*******************************************************************/
		//
		// Método de lectura: devuelve el dato que ocupa la casilla 
		// de coordenadas (fila, columna)
		//
		// PRE: 0 <= fila < filas_utilizadas
		//
		// PRE: 0 <= columna < cols_utilizadas	
		//
		/*******************************************************************/
		int Elemento (int fila, int columna){
			
			return (matriz_privada[fila][columna]);
		}
	
		// Devuelve true si la tabla está vacía
		bool EstaVacia (void){
			
			return (filas_utilizadas == 0);
		}
		
		/*******************************************************************/
		//
		// Devuelve una fila completa (un objeto "SecuenciaEnteros")
		//
		// PRE: 0 <= indice_fila < filas_utilizadas
		//
		/*******************************************************************/
		SecuenciaEnteros Fila (int indice_fila){
			
			SecuenciaEnteros fila;
	
			for (int col=0; col<cols_utilizadas; col++)
				fila.Aniade(matriz_privada[indice_fila][col]);
	
			return (fila);
		}
	
		/*******************************************************************/
		//
		// Devuelve una columna completa (un objeto "SecuenciaEnteros")
		//
		// PRE: 0 <= indice_columna < cols_utilizadas
		//
		/*******************************************************************/
		SecuenciaEnteros Columna (int indice_columna){
			
			SecuenciaEnteros columna;
	
			for (int fil=0; fil<filas_utilizadas; fil++)
				columna.Aniade (matriz_privada[fil][indice_columna]);
	
			return (columna);
		}
	
		/*******************************************************************/
		//
		// Añade una fila completa (un objeto "SecuenciaEnteros")
		//
		// PRE:  fila_nueva.TotalUtilizados() = cols_utilizadas
		//
		// PRE:  filas_utilizadas < NUM_FILS
		//
		/*******************************************************************/
		void Aniade (SecuenciaEnteros fila_nueva){
			
			int numero_columnas_fila_nueva = fila_nueva.TotalUtilizados();
						
			if ((filas_utilizadas < NUM_FILS) &&
				(numero_columnas_fila_nueva == cols_utilizadas)) {
	
				for (int col = 0; col < numero_columnas_fila_nueva; col++)
					matriz_privada[filas_utilizadas][col] = 
					fila_nueva.Elemento(col);
	
				filas_utilizadas++;
			}
		}
	
		// "Vacía" una tabla
		void EliminaTodos (void){
			filas_utilizadas = 0;
		}
	
		/*******************************************************************/
		//
		// Elimina una fila completa, dada una posición. 
		// 
		// Recibe: num_fila, la posición de la fila a eliminar.
		//
		// PRE:  0 <= num_fila < TotalUtilizados()
		//
		/*******************************************************************/
		void Elimina (int num_fila){	
			
			// Precondiciones
			if ((0<=num_fila) && (num_fila <=filas_utilizadas)) {
	
				// "Desplazar" las filas hacia posiciones bajas. 
				// En la posición "num_fila" se copia la que está en la posición
				// siguiente ("num_fila"+1), en su lugar se copia que está en 
				// "num_fila"+2, ... y en la posición "total_utilizados"-2 se 
				// copia la de "total_utilizados"-1. 
				for (int fil=num_fila; fil<filas_utilizadas-1; fil++) {
				
					int num_columnas = cols_utilizadas;
						
					for (int c=0; c<num_columnas; c++) 
						matriz_privada[fil][c]=matriz_privada[fil+1][c];
				}
				
				filas_utilizadas--; // Actualización del tamaño de la tabla.
			}
		}
		
		/*******************************************************************/
		//
		// Calcula si dos matrices rectangulares son iguales
		// Compara la tabla implícita con "otra" (tabla explícita) 
		//
		/*******************************************************************/
		bool EsIgual (TablaRectangularEnteros otra_tabla){
			bool son_iguales = true; 
			
			if ((filas_utilizadas != otra_tabla.FilasUtilizadas()) ||  
				 (cols_utilizadas != otra_tabla.ColumnasUtilizadas()))		
				
				son_iguales = false;
			
			else {
				
				int f=0; 
				
				while (f<filas_utilizadas && son_iguales) {
					
					int c=0; 
					
					while (c<cols_utilizadas && son_iguales) {
				
						if (matriz_privada[f][c] != otra_tabla.Elemento(f,c)) 
							son_iguales = false;
							
						c++;
						
					} // while c
		
					f++;
						
				} // while f
						
			} // else 
		
			return (son_iguales);
		}
		
		/*******************************************************************/
		//
		// Devuelve la traspuesta de la matriz (si es posible calcularse)
		//
		// PRE: filas_utilizadas <= MAX_COL
		//
		// PRE: cols_utilizadas  <= MAX_FIL
		//
		// Si no se puede calcular la traspuesta se devuelve una matriz nula. 
		/*******************************************************************/
		TablaRectangularEnteros Traspuesta (void){	
			
		    TablaRectangularEnteros traspuesta; 	// Inicialmente vacía
			
			if ((filas_utilizadas <= NUM_COLS) && 
			(cols_utilizadas  <= NUM_FILS)) {
			
				// La traspuesta tiene tantas filas como columnas tiene la
				// matriz original
				TablaRectangularEnteros solucion (filas_utilizadas);
		
		
				SecuenciaEnteros columna; 
		
				for (int col = 0; col < cols_utilizadas; col++){
		
					columna = Columna(col);
					solucion.Aniade(columna);
				}
				
				traspuesta = solucion;
			} 
	
			return (traspuesta);
		}			
		
	
		/*******************************************************************/
		//
		// Calcula si una matriz es simétrica.
		//
		// CONDICIÓN NECESARIA: debe ser cuadrada. 
		//
		// Este método comprueba directamente si cada componente es igual a
		// su simétrica, parando el recorrido cuando encuentre una componente
		// que no lo verifique.
		//
		// Evita el cálculo de la traspuesta, y el problema que puede surgir
		// si no se puede calcular la traspuesta de la matriz por problemas de
		// capacidad.
		/*******************************************************************/
		bool EsSimetrica (void){
			
			bool es_simetrica = true;
	
			// Si el número de filas y columnas no coinciden, no hay que seguir
			// porque la matriz no es simétrica.
	
			es_simetrica = (filas_utilizadas == cols_utilizadas);
	
			if (es_simetrica) {
	
				int f=0;
	
				while (f<filas_utilizadas && es_simetrica) {
	
					int c=0;
	
					while (c<cols_utilizadas && es_simetrica) {
	
						if (matriz_privada[f][c] != matriz_privada[c][f])
							es_simetrica = false;
	
						c++;
	
					} // while c
	
					f++;
	
				} // while f
	
			} // if (es_simetrica)
	
			return (es_simetrica);
		}
						
		/*******************************************************************/
		//
		// Método que busca en la matriz dato miembro del objeto la fila más 
		// parecida a un vector de referencia entre unas filas determinadas
		// de la matriz.
		
		// PRE: referencia.TotalUtilizados() = cols_utilizadas
		// PRE: 0 < filas_a_comparar.TotalUtilizados <= filas_utilizadas
		// PRE: filas_a_comparar.Elemento(i) 
		// con i = 0, 1,..., filas_a_comparar.TotalUtilizados() - 1 sea >= 0 y
		// <= filas_utilizadas - 1
		
		// Recibe: SecuenciaEnteros referencia, SecuenciaEnteros 
		// filas_a_comparar
		//
		// Devuelve: SecuenciaEnteros resultado
		//
		/*******************************************************************/
		SecuenciaEnteros VectorSimilar (SecuenciaEnteros referencia, 
		SecuenciaEnteros filas_a_comparar){
			
			double distancia = 0;
			double distancia_min = 0;
			
			SecuenciaEnteros resultado;
			
			// En caso de que solo hubiese una fila con la que comparar, se 
			// establece la distancia mínima calculando la distancia euclídea
			// con respecto a la primera fila y se inicializa la secuencia
			// resultado con los valores de la primera fila
			for (int i = 0; i < cols_utilizadas; i++){
				
				distancia_min += 
				pow((referencia.Elemento(i)-
				Elemento(filas_a_comparar.Elemento(0), i)), 2);
			}
			
			distancia_min = sqrt(distancia_min);
			
			for (int i = 0; i < cols_utilizadas; i++)
				resultado.Aniade(Elemento(filas_a_comparar.Elemento(0), i));
			
			// En caso de que haya más de una fila con la que comparar, 
			// se repite el proceso anterior a partir de la segunda fila.
			for (int i = 1; i < filas_a_comparar.TotalUtilizados(); i++){
				
				for (int j = 0; j < cols_utilizadas; j++){
					
					distancia += 
					pow ((referencia.Elemento(j)
					-Elemento(filas_a_comparar.Elemento(i), j)), 2);
				}
				
				distancia = sqrt(distancia);
				
				// En caso de que la distancia que se calcule sea menor que la 
				// la distancia mínima, esta se actualiza, se borra lo que 
				// había en 
				// la secuencia resultado y se le introducen los valores de la 
				// última fila estudiada.
				if (distancia < distancia_min){
					
					distancia_min = distancia;
					resultado.EliminaTodos();
					
					for (int k = 0; k < cols_utilizadas; k++){
						
						resultado.Aniade
						(Elemento(filas_a_comparar.Elemento(i), k));
					}
				}
				
				// Tras todo este proceso, se borra la distancia calculada para
				// la siguiente iteración
				distancia = 0;
			}
			
			return (resultado);
		}
			
		/*******************************************************************/
		// Representa mediante un dato string el estado del objeto. En este 
		//caso, muestra los elementos de la matriz dato miembro del objeto 
		// dispuestos por filas y columnas
		/*******************************************************************/
		string ToString (void){
			
			string cad;
			
			for (int i = 0; i < filas_utilizadas; i++){
				
				for (int j = 0; j < cols_utilizadas; j++)
					cad += to_string(matriz_privada[i][j]) + " ";
				
				cad += "\n";
			}
			
			return(cad);
		}
};

////////////////////////////////////////////////////////////////////////////////

// Programa principal
int main(){ 

	// Declaración de datos
	int filas_utilizadas;
	int columnas_utilizadas;
	
	int tamanio_posiciones;
	
	const int MAX_FIL = 50;
	const int MAX_COL = 40;
	
	Lector lector;
	
	// Entrada de datos
	lector.SetTitulo("Introduzca el nº de filas de su matriz: ");
	filas_utilizadas = lector.LeeEnteroEnRango(1, MAX_FIL);
	
	lector.SetTitulo("Introduzca el nº de columnas de su matriz: ");
	columnas_utilizadas = lector.LeeEnteroEnRango(1, MAX_COL);
	
	// Creamos la matriz
	TablaRectangularEnteros tabla (columnas_utilizadas);
	
	lector.SetTitulo("Introduzca un numero real: ");
	SecuenciaEnteros a_aniadir;
	
	// Añadimos los valores que se introducen a la matriz
	for (int i = 0; i < filas_utilizadas; i++){
		
		cout << endl;
		cout << "Introduzca los valores de la fila " + to_string(i) + ": ";
		cout << endl;
		
		for (int j = 0; j < columnas_utilizadas; j++)
			a_aniadir.Aniade(lector.LeeEntero());
		
		tabla.Aniade(a_aniadir);
		
		a_aniadir.EliminaTodos();
	}
	
	// Mostramos la matriz
	cout << endl;
	cout << "Matriz resultante:";
	cout << endl;
	cout << tabla.ToString() << endl;
	
	// Vector a comparar
	cout << "Introduzca el vector a comparar: " << endl;
	lector.SetTitulo("Introduzca un numero entero: ");
	
	SecuenciaEnteros referencia;
	
	for (int i = 0; i < columnas_utilizadas; i++)
		referencia.Aniade(lector.LeeEntero());
	
	cout << endl;
	
	// Filas a comparar
	cout << "Introduzca el nº de filas entre las que se va a buscar: " << endl;
	lector.SetTitulo
	("Introduzca la cantidad de filas con las que se desea comparar: ");
	
	tamanio_posiciones = lector.LeeEnteroEnRango(1, filas_utilizadas);
	lector.SetTitulo("Introduzca la posicion de la fila: ");
	
	SecuenciaEnteros posiciones;
	
	for (int i = 0; i < tamanio_posiciones; i++)
		posiciones.Aniade(lector.LeeEnteroEnRango(0, filas_utilizadas-1));
	
	// Cálculos
	SecuenciaEnteros fila_similar = tabla.VectorSimilar(referencia, posiciones);
	
	// Salida de datos
	cout << endl << endl;
	cout << "La fila más similar al vector introducido es: " << 
	fila_similar.ToString() << endl << endl;
	
	return 0;
}
