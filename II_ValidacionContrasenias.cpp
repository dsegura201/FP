/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que valida una contraseña según varios criterios.

    Una contraseña se considera válida si cumple todos los requisitos:
		1. Tiene al menos 12 caracteres.
        2. Contiene al menos 2 letras mayúsculas.
        3. Incluye al menos un carácter especial una lista.
        4. No contiene caracteres consecutivos repetidos 

    El programa pide una contraseña al usuario y muestra si es válida o no.
    En caso de ser inválida, indica los motivos concretos del fallo.

    Entradas:
        - La contraseña introducida por el usuario.
    Salidas:
        - Mensaje indicando si la contraseña es válida o los errores detectados.
*/
/***************************************************************************/

#include <iostream>   
#include <cctype>     		// Para isupper()

using namespace std;

int main () {
	
	string password;  // Cadena que almacenará la contraseña introducida
	
	const int LONGITUD = 12;               
	const int MAX_MAYUSCULAS = 2;          
	const string LISTAESPECIAL = "@-*!¿¡?";
	
	// ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
	
	cout << "Introducir una contrasenia: ";
	getline(cin, password); 
	
	int longitud_passw = password.length();            
	int longitud_lista_especial = LISTAESPECIAL.length(); 
	
    // Comprobar la longitud mínima	
	bool longitud_ok = (longitud_passw >= LONGITUD);  
	
    // Comprobar si contiene al menos 2 letras mayúsculas
	bool sigue_leyendo_mayus = true; 
	int contador_mayus = 0;          
	
	for (int i = 0; i < longitud_passw && sigue_leyendo_mayus; i++) {
		char actual = password.at(i); 
		if (isupper(actual))           // Si es mayúscula
			contador_mayus++;
		if (contador_mayus == MAX_MAYUSCULAS) 
			sigue_leyendo_mayus = false; 
	}
	
	bool tiene_dos_mayus = !sigue_leyendo_mayus;  
	
    // Comprobar si contiene al menos un carácter especial
	bool sigue_leyendo = true; 
	
	for (int i = 0; i < longitud_passw && sigue_leyendo; i++) {
		char actual = password.at(i);  
		
		// Recorrer la lista de caracteres especiales válidos
		for (int j = 0; j < longitud_lista_especial && sigue_leyendo; j++) {
			char actual_especial = LISTAESPECIAL.at(j);
			if (actual == actual_especial) 
				sigue_leyendo = false; // Se encontró un carácter especial
		}
	}
	
	bool tiene_caracter_especial = !sigue_leyendo;  
	
    // Comprobar que no haya caracteres consecutivos repetidos
	bool sigue_leyendo_consecutivo = true;  
	
	for (int i = 0; i < longitud_passw - 1 && sigue_leyendo_consecutivo; i++) {
		char actual = password.at(i);
		char siguiente = password.at(i + 1);
		if (actual == siguiente) 
			sigue_leyendo_consecutivo = false; 
	}
	
	bool tiene_caracteres_consecutivos = !sigue_leyendo_consecutivo; 

    // Validación global
	bool todo_ok = (longitud_ok && 
					tiene_dos_mayus && 
					tiene_caracter_especial && 
					!tiene_caracteres_consecutivos);
	
	// ---------------------------------------------------------------------
    // Mostrar resultados
    // ---------------------------------------------------------------------
	
	cout << endl;
    if (todo_ok) {
    	cout << "Contrasenia valida.";
    } 
	else {
        cout << "Contrasenia invalida. Motivos:" << endl;
		
        if (!longitud_ok)
            cout << "- Debe tener al menos " 
				 << LONGITUD << " caracteres." << endl;
		
        if (!tiene_dos_mayus)
            cout << "- Debe tener al menos " << MAX_MAYUSCULAS 
				 << " letras mayusculas." << endl;
		
        if (!tiene_caracter_especial)
            cout << "- Debe incluir al menos un caracter especial (" 
				 << LISTAESPECIAL << ")." << endl;
		
        if (tiene_caracteres_consecutivos)
            cout << "- No puede contener caracteres "
				 << "repetidos consecutivamente." << endl;
    }
	
	return 0;
}
