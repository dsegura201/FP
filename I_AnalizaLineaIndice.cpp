/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
   Programa que procesa el contenido de una cadena de caracteres extrayendo 
   sus componentes.

   La cadena a analizar tiene una longitud fija de 53 caracteres y un formato:
      - Sección (3 primeros caracteres, máx. 3 dígitos)
      - Subsección (siguientes 3 caracteres, máx. 3 dígitos)
      - Subsubsección (siguientes 3 caracteres, máx. 3 dígitos)
      - Título (40 caracteres)
      - Página (4 caracteres, máx. 4 dígitos)

   Ejemplo de cadena:
     |..1..1..4El.proceso.de.Compilacion.................13|

   El programa extrae cada componente y los muestra de forma estructurada, 
   además de reconstruir una línea procesada con formato:

       <seccion>.<subseccion>.<subsubseccion>. <titulo> <pagina>

   Entradas:
      - Una cadena de 53 caracteres con el formato indicado.

   Salidas:
      - Los componentes separados (sección, subsección, subsubsección, 
        título y página).
      - La línea reconstruida con formato.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de recursos E/S

using namespace std;

int main() {
	
    // ---------------------------------------------------------------------
    // Constantes de posición y longitud de cada parte de la cadena
    // ---------------------------------------------------------------------
	
	string cadena;						// Cadena a leer
	   
    const int LONG_SECCION       = 3;   // longitud de la sección
    const int LONG_SUBSECCION    = 3;   // longitud de la subsección
    const int LONG_S_S_SECCION 	 = 3;   // longitud de la subsubsección
    const int LONG_TITULO        = 40;  // longitud del título
    const int LONG_PAGINA        = 4;   // longitud de la página
    
    // Posiciones de inicio calculadas a partir de las longitudes
	const int POS_SECCION        = 0;
	const int POS_SUBSECCION     = POS_SECCION + LONG_SECCION;
	const int POS_S_S_SECCION  	 = POS_SUBSECCION + LONG_SUBSECCION;
	const int POS_TITULO         = POS_S_S_SECCION + LONG_S_S_SECCION;
	const int POS_PAGINA 		 = POS_TITULO + LONG_TITULO;
	
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
	
	cout << "Introduzca una cadena para su formateo: " << endl;
	getline(cin, cadena);  // leer la línea completa 
	
	// Ejemplos para pruebas:
	// cadena = "  1  1  4El proceso de Compilacion                 13";
	// cadena = "111021210El ordenador, algoritmos y programas       2";

    // ---------------------------------------------------------------------
    // Cálculos: extraer cada elemento
    // ---------------------------------------------------------------------
    
	int seccion       = stoi(cadena.substr(POS_SECCION, LONG_SECCION));          
    int subseccion    = stoi(cadena.substr(POS_SUBSECCION, LONG_SUBSECCION));     
    int subsubseccion = stoi(cadena.substr(POS_S_S_SECCION, LONG_S_S_SECCION));  
    string titulo     = cadena.substr(POS_TITULO, LONG_TITULO);                  
    int pagina        = stoi(cadena.substr(POS_PAGINA, LONG_PAGINA));       
	
    // ---------------------------------------------------------------------
    // Resultados: 
    // ---------------------------------------------------------------------
	cout << endl;
	cout << "Componentes:  " 						<< endl;
	cout << "\tSeccion:       " << seccion 			<< endl;
	cout << "\tSubseccion:    " << subseccion 		<< endl;
	cout << "\tSubsubseccion: " << subsubseccion	<< endl;
	cout << "\tPagina:        " << pagina 			<< endl;
	cout << "\tTitulo:        " << titulo 			<< endl;
	
	cout << endl;
	cout << "Linea procesada:" << endl;
	
	cout << seccion << "." << subseccion << "." 
	     << subsubseccion << ". " << titulo << " " << pagina;
	
	return 0;
}
