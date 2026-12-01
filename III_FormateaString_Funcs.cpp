/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 7
//
/*
    Programa que muestra cómo formatear una cadena de texto dentro de un número 
    determinado de casillas, ajustándola a la izquierda, derecha o centrada, 
    y rellenando el resto con un carácter especificado.

    Entradas:
        - cad: cadena a formatear
        - num_casillas: número total de caracteres del resultado
        - ajuste: tipo de alineación (izquierda, centro o derecha)
        - relleno: carácter usado para completar los espacios vacíos

    Salida:
        - Una cadena formateada según las especificaciones.

    Ejemplo:
        FormateaString("Maria", 10, TipoAjuste::centro, '*')
        	--> "***Maria**"
*/
/***************************************************************************/

#include <iostream>
#include <string>

using namespace std;

// Tipo enumerado para definir el tipo de alineación.
enum class TipoAjuste {izquierda, centro, derecha};

/***************************************************************************/
// Formatea una cadena según el número de casillas, el tipo de ajuste y el 
// carácter de relleno especificados.
//
// Parámetros:
//  cad          -> cadena original a formatear
//  num_casillas -> número total de caracteres deseado para el resultado
//  ajuste       -> tipo de ajuste (izquierda, centro o derecha)
//  relleno      -> carácter con el que se completan las posiciones vacías
//
// Devuelve:
//  Un string con la cadena ajustada y rellenada.
//
// PRE: num_casillas > 0
//
// POST: La longitud de la cadena resultante es >= longitud de "cad"
/***************************************************************************/
string FormateaString (string cad, int num_casillas, TipoAjuste ajuste, 
					   char relleno) {
					 		 
	string resultado;
	int longitud_cad = cad.length();
	
	// Si ya ocupa igual o más espacio que el solicitado, no se modifica
	if (num_casillas <= longitud_cad) {
		resultado = cad;
	}
	
	else {  
	
		int diferencia = num_casillas - longitud_cad; // Cuántos faltan
		
		switch(ajuste) {
			
			//-----------------------------------------------------------------
			// AJUSTE A LA DERECHA:
			// Se añaden caracteres de relleno ANTES del texto.
			//-----------------------------------------------------------------
			
			case TipoAjuste::derecha:
				for (int i = 0; i < diferencia; i++) 
					resultado += relleno;
				resultado += cad;
				break;
				
			//-----------------------------------------------------------------
			// AJUSTE A LA IZQUIERDA:
			// Se añaden caracteres de relleno DESPUÉS del texto.
			//-----------------------------------------------------------------	
			
			case TipoAjuste::izquierda:
				resultado += cad;
				for (int i = 0; i < diferencia; i++) 
					resultado += relleno;
				break;
				
			//-----------------------------------------------------------------
			// AJUSTE CENTRADO:
			// Se reparten los caracteres de relleno antes y después del texto.
			//-----------------------------------------------------------------	
			
			case TipoAjuste::centro: {
			    
				int primera_mitad, segunda_mitad;
			
			    if (diferencia % 2 == 0) {
			        primera_mitad = diferencia / 2;
			        segunda_mitad = primera_mitad;
			    } 
				else {
			        primera_mitad = diferencia / 2;
			        segunda_mitad = primera_mitad + 1;
			    }
			
			    for (int i = 0; i < primera_mitad; i++) 
			        resultado += relleno;
			
			    resultado += cad;
			
			    for (int i = 0; i < segunda_mitad; i++) 
			        resultado += relleno;
			
			    break;
			}
		}	
	}				 	
	return resultado;	
}

/***************************************************************************/
/***************************************************************************/

int main() {
	
	string texto;       // Cadena original introducida por el usuario
	int ancho;          // Número total de casillas
	char opcion;        // Letra para seleccionar el tipo de ajuste
	char relleno;       // Carácter usado para rellenar
	TipoAjuste ajuste;  // Almacenar el tipo de ajuste elegido
	
	// ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
	cout << "Introduce el texto: ";
	getline(cin, texto);
	
	do {
		cout << "Introduce el numero total de casillas (mayor que 0): ";
		cin >> ancho;
	} while (ancho <= 0);
	
	do {
		cout << "Tipo de ajuste (I=izquierda, C=centro, D=derecha): ";
		cin >> opcion;
		opcion = toupper(opcion);
	} while (opcion != 'I' && opcion != 'C' && opcion != 'D');
	
	switch (opcion) {
		case 'I': ajuste = TipoAjuste::izquierda; break;
		case 'C': ajuste = TipoAjuste::centro; break;
		case 'D': ajuste = TipoAjuste::derecha; break;
	}
	
	cout << "Caracter de relleno: ";
	cin >> relleno;
	
	string resultado = FormateaString(texto, ancho, ajuste, relleno);
	
	cout << endl;
	cout << "Resultado formateado:" << endl;
	cout << "|" << resultado << "|";  // delimitadores visuales
	
	return 0;
}

/***************************************************************************/
/***************************************************************************/
