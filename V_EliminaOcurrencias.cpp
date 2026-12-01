/******************************************************************************/
// DAVID SEGURA SANCHEZ - FUNDAMENTOS DE PROGRAMACION

//	Este programa consiste en la creación del método EliminaOcurrencias 
//  que se añade a la clase SecuenciaCaracteres.

/******************************************************************************/

#include <iostream>
#include <string>

using namespace std;

////////////////////////////////////////////////////////////////////////////////

class SecuenciaCaracteres {

	private:

    	static const int TAMANIO = 50; 			// Núm.casillas disponibles
    	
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
    	SecuenciaCaracteres (string cadena) : total_utilizados (0) {
    		
    		StringACaracteres (cadena);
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
    	void Aniade (char nuevo)
    	{
        	if (total_utilizados < TAMANIO){
            	vector_privado[total_utilizados] = nuevo;
            	total_utilizados++;
        	}
    	}

    	/*********************************************************************/	
    	// Devuelve el elemento de la casilla "indice"
    	// PRE: 0 <= indice < total_utilizados
		/*********************************************************************/		
    	char Elemento (int indice)
    	{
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

// Programa principal
int main() {
	
	// Declaración de datos
	string cadena;
	
	// Caracter a elimianr
	char char_eliminar;  

	// Entrada de datos
	cout << "Introduzca una secuencia de caracteres: ";
	getline(cin, cadena);
	cout << "Introduzca la letra a eliminar: ";
	cin >> char_eliminar;
	
	// Creacion del objeto secuencia
	SecuenciaCaracteres secuencia(cadena);
	
	// Operaciones
	secuencia.EliminaOcurrencias(char_eliminar);
	
	// Salida de datos
	cout << endl;
	cout << "La secuencia final es: " << secuencia.ToString();
	
	return 0;
}







