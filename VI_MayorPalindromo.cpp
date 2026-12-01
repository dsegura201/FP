/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* El programa lee una secuencia de caracteres y devuelve el palíndromo de 
mayor longitud contenido en ella. 

Por ejemplo, el mayor palíndromo contenido en CABBADE es la subsecuencia ABBA,
mientras que el mayor palíndromo contenido en ABCDEF es cualquiera de
las subsecuencias de tamaño 1, por ejemplo A. El mayor palíndromo contenido 
en ABBA es la subsecuencia ABBA, y el mayor palíndromo 
en gAAtySHHSvvABCCBAfh es la subsecuencia ABCCBA. */

/******************************************************************************/

#include <iostream>

using namespace std;

////////////////////////////////////////////////////////////////////////////////

class SecuenciaCaracteres {

	private:

    	int TAMANIO = 50; 			// Núm.casillas disponibles
    	
		char vector_privado[TAMANIO];

    	// PRE: 0<=total_utilizados<=TAMANIO
    	int total_utilizados; 					// Núm.casillas ocupadas
    	
		// Método que rellena el vector privado del objeto a partir de un
		// dato string
		void StringACaracteres (string cadena) {
		
			int longitud = cadena.length();	
			
			for (int i = 0; i < longitud; i++)
				Aniade(cadena.at(i));
		}

	public:

    	/*********************************************************************/
    	//
		// Constructor sin argumentos
		//
    	/*********************************************************************/
    	SecuenciaCaracteres (void) : total_utilizados (0)
    	{}
    	
    	/*********************************************************************/
    	//
		// Constructor con argumentos
    	//
    	/*********************************************************************/
    	SecuenciaCaracteres (string cadena): 
		
			total_utilizados (0) {
				
    			StringACaracteres (cadena);
    		}
	
	    /*********************************************************************/
	    //
		// Constructor con char e int.
		//
	    // Rellena la secuencia con "n" caracteres "c".
	    //
		/*********************************************************************/
		SecuenciaCaracteres (char c, int n){
			
			int num_caracteres;
	
			if (n > TAMANIO)
				num_caracteres = TAMANIO;
				
			else
				num_caracteres = n;
				
			for (int pos = 0; pos<num_caracteres; pos++) 
				vector_privado[pos] = c;		
	
			total_utilizados = num_caracteres;		
		}
		
    	/*********************************************************************/
    	//
		// Devuelve el número de casillas ocupadas
		//
		/*********************************************************************/	
    	int TotalUtilizados () {
    		
        	return (total_utilizados);
    	}

    	/*********************************************************************/
    	//
		// Devuelve el número de casillas disponibles
    	//
		/*********************************************************************/
    	int Capacidad () {
    		
        	return (TAMANIO);
    	}

    	/*********************************************************************/
    	//
		// "Vacía" completamente la secuencia
    	//
		/*********************************************************************/
		void EliminaTodos() {
			
			total_utilizados = 0;
		}

    	/*********************************************************************/
    	// Añade un elemento ("nuevo") al vector.
    	// PRE: total_utilizados < TAMANIO
    	// 		La adición se realiza si hay alguna casilla disponible.
    	// 		El nuevo elemento se coloca al final del vector.
    	// 		Si no hay espacio, no se hace nada.
		/*********************************************************************/
    	void Aniade (char nuevo){
    		
        	if (total_utilizados < TAMANIO){
            	vector_privado[total_utilizados] = nuevo;
            	total_utilizados++;
        	}
    	}

    	/*********************************************************************/	
    	// Devuelve el elemento de la casilla "indice"
    	// PRE: 0 <= indice < total_utilizados
		/*********************************************************************/		
    	char Elemento (int indice) {
    		
        	return (vector_privado[indice]);
    	}

    	/*********************************************************************/
    	//
		// Cambia el contenido de la casilla "indice" por el valor "nuevo"
    	//
		// PRE: 0 <= indice < total_utilizados
    	//
		/*********************************************************************/
		void Modifica (int indice, char nuevo) {
			
			if ((indice >= 0) && (indice < total_utilizados))
				vector_privado[indice] = nuevo;
   		}
   		
    	/*********************************************************************/
    	//
		// Eliminar el carácter de la posición dada por "indice".
    	//
    	// Realiza un borrado físico (desplazamiento y sustitución).
    	//
    	// PRE: 0 <= indice < total_utilizados
    	//
		/*********************************************************************/
    	void Elimina (int indice) {
    		
        	if ((indice >= 0) && (indice < total_utilizados)) {

            	int tope = total_utilizados-1; // posic. del último

            	for (int i = indice ; i < tope ; i++)
                	vector_privado[i] = vector_privado[i+1];

            	total_utilizados--;
        	}
    	}
    	
    	/*********************************************************************/
    	//
		// Inserta el carácter "nuevo" en la posición dada por "indice".
    	// Desplaza todos los caracteres una posición a la derecha antes de 
		// copiar en "indice" en valor "nuevo".
		//
		// PRE: 0 <= indice < total_utilizados
    	//
		// PRE: total_utilizados < TAMANIO
    	// 		La inserción se realiza si hay alguna casilla disponible.
    	// 		Si no hay espacio, no se hace nada.
    	//
    	/*********************************************************************/
		void Inserta (int indice, char valor_nuevo) {
			
        	if ((indice >= 0) && (indice < total_utilizados) 
		    && (total_utilizados < TAMANIO)) {
		
				for (int i = total_utilizados ; i > indice ; i--)
					vector_privado[i] = vector_privado[i-1];
			
				vector_privado[indice] = valor_nuevo;
				total_utilizados++;		
			}
		}
		
   		// Metodo que elimina exceso de blancos
		void EliminaExcesoBlancos(){
			
			int posicion_escritura = 1;
			int posicion_lectura = 1; 
	
			int total = total_utilizados;
			
			bool es_igual = false;		// Si es un espacio
			bool es_primero = true;		// Si fue el primer espacio del grupo		
		
			// Recorremos el vector desde el principio hasta su última casilla
    		// ocupada
			while (posicion_lectura < total){
	
				es_igual = vector_privado[posicion_lectura]== ' ';
	
				vector_privado[posicion_escritura] = 
				vector_privado[posicion_lectura];
				
				// Comprobamos si fue el primer espacio 
				if (es_igual){
					
					if (es_primero){
							
						es_primero=false;
						posicion_escritura++;
						posicion_lectura++;					
					}
						
					// Si no es el primero solo avanza la lectura y eliminamos
					// uno del total
					else{
							
						posicion_lectura++;	
						total_utilizados--;					
					}
				}
				
				// Si no era igual
				else {
					
					es_primero = true;
					posicion_escritura++;
					posicion_lectura++;
				}
			}
   		}
   		
		// Método que elimina todos los elementos iguales a uno dado
   		void EliminaOcurrencias (char a_borrar){
	   		
			// Apuntadores
			int posicion_escritura = 0;
			int posicion_lectura = 0; 
			
			int total = total_utilizados;
			
			bool es_igual = false;	
			
			while (posicion_lectura < total) {
			es_igual = vector_privado[posicion_lectura] == a_borrar;
			
				vector_privado[posicion_escritura] = 
				vector_privado[posicion_lectura];
				
				// Si se ha encontrado el caracter 
				if (es_igual){
					
					posicion_lectura++;	
					total_utilizados--;				
				}
				
				// Caso contrario, avanzamos
				else{
					
					posicion_escritura++;
					posicion_lectura++;
				}
			}
		}
		
		// Devuelve true si el vector es un palíndromo. 
		bool EsPalindromo (){
			
			bool es_palindromo;
			int izda, dcha; // Para recorrer el vector por los dos extremos 
	
			es_palindromo = true; 
			
			izda = 0;	// Para recorrer de izqierda a derecha
			dcha = total_utilizados - 1; // Para recorrer de derecha a izquierda
	
			while ((izda < dcha) && es_palindromo) {
	
				if (vector_privado[izda] != vector_privado[dcha])
	
					es_palindromo = false; // terminar
	
				else {	// seguir buscando
	
					izda++; // posición siguiente
					dcha--;	// posición anterior
				}
	
			} // while ((izda < dcha) && es_palindromo)
	
			return (es_palindromo);
		}

		/*********************************************************************/
    	//
		// Devuelve el mayor palindromo de una cadena
		//
    	/*********************************************************************/
		SecuenciaCaracteres MayorPalindromoContenido (){
			
			int maximo = 0;
			string mayor_palindromo;
			
			// Recorremos toda la secuencia
			for (int inicio = 0; inicio < total_utilizados; inicio++) {
				for (int i = inicio + 1; i <= total_utilizados; i++) {
			
					SecuenciaCaracteres subcadena(ToString().substr(inicio, i)); 
					
					if (subcadena.EsPalindromo()) {
						if (subcadena.TotalUtilizados() > maximo) {
							
							// Actualizamos el maximo
							maximo = subcadena.TotalUtilizados();
							// Actualizamos el palindromo
							mayor_palindromo = subcadena.ToString();
						}
					}
				}
			}
			
			return SecuenciaCaracteres(mayor_palindromo);	
		}
		
		// Compone un string con todos los caracteres que están
    	// almacenados en la secuencia y lo devuelve.
    	string ToString()
    	{
        	string cadena;

        	for (int i=0; i<total_utilizados; i++)
            	cadena = cadena + vector_privado[i];

        	return (cadena);
    	}	
};

////////////////////////////////////////////////////////////////////////////////

int main () {
	
	string cadena;
	
	// Entrada de datos
	cout << "Introduce una cadena: ";
	cin >> cadena;
	
	// Hacemos uso del segundo constructor
	SecuenciaCaracteres sec(cadena);
	cadena = sec.ToString();
	
	// Mostramos la cadena
	cout << endl;
	cout << "La cadena introducida es: " << cadena << endl;
	
	// Buscamos el mayor palindromo
	sec.MayorPalindromoContenido();
	SecuenciaCaracteres mayorpalindromo = sec.MayorPalindromoContenido();
	
	// Salida de datos
	cout << "Mayor palindromo contenido: " << mayorpalindromo.ToString() 
		 << endl;
	
	return 0;
}
