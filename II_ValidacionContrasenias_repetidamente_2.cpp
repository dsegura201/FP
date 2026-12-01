/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025–2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
    Programa que valida una contraseña introducida por el usuario con un 
    número máximo de intentos.

    La contraseña se considera válida si cumple los siguientes requisitos:
        1. Tiene al menos 12 caracteres.
        2. Contiene al menos 2 letras mayúsculas.
        3. Incluye al menos un carácter especial de una lista.
        4. No contiene caracteres consecutivos repetidos.

    El usuario dispone de un máximo de 3 intentos para introducir una 
    contraseña válida. En cada intento, el programa muestra los motivos de 
    invalidez (si los hubiera). 
	Si se consigue una contraseña válida, el programa finaliza 
	indicando el éxito del registro.

    Entradas:
        - Cadenas de texto introducidas por el usuario (contraseñas).
    Salidas:
        - Mensajes indicando si la contraseña es válida o los errores cometidos.
        - Resultado final del registro (éxito o fracaso tras 3 intentos).
*/
/***************************************************************************/

#include <iostream>
#include <cctype> 		// Para isupper()

using namespace std;

int main () {
	
    string password;

    const int LONGITUD = 12;                // Longitud mínima requerida
    const int MAX_MAYUSCULAS = 2;           // Mínimo de letras mayúsculas
    const string LISTAESPECIAL = "@-*!¿¡?"; // Lista de caracteres especiales  
    const int MAX_INTENTOS = 3;             // Máximo de intentos permitidos

    int intento = 0;						// Contador de intentos realizados
    bool todo_ok = false;					// Si cumple todos los requisitos

    while (intento < MAX_INTENTOS && !todo_ok) {
    	
        cout << "Introducir una contrasenia: ";
        
        // Se lee la contraseña completa (admite espacios)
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
            if (isupper(actual)) 
                contador_mayus++;
            if (contador_mayus == MAX_MAYUSCULAS) 
                sigue_leyendo_mayus = false;    
        }

        bool tiene_dos_mayus = !sigue_leyendo_mayus;

        // Comprobar caracteres especiales
        bool sigue_leyendo = true;

        for (int i = 0; i < longitud_passw && sigue_leyendo; i++) {
            char actual = password.at(i);
            for (int j = 0; j < longitud_lista_especial && sigue_leyendo; j++) {
                char actual_especial = LISTAESPECIAL.at(j);
                if (actual == actual_especial) 
                    sigue_leyendo = false;
            }
        }

        bool tiene_caracter_especial = !sigue_leyendo;

        // Comprobar caracteres consecutivos
        bool sigue_leyendo_consec = true;

        for (int i = 0; i < longitud_passw - 1 && sigue_leyendo_consec; i++) {
            char actual = password.at(i);
            char siguiente = password.at(i + 1);
            if (actual == siguiente) 
                sigue_leyendo_consec = false;
        }

        bool tiene_caracteres_consecutivos = !sigue_leyendo_consec;
            
        // Validacion global
        todo_ok = (longitud_ok && tiene_dos_mayus && tiene_caracter_especial 
			      && !tiene_caracteres_consecutivos);

        // -----------------------------------------------------------------
        // Salida de resultados del intento actual
        // -----------------------------------------------------------------
        
		cout << endl;
        if (todo_ok) {
            cout << "Contrasenia valida." << endl;
        } 
        else {
            cout << "Contrasenia invalida. Motivos:" << endl;
            if (!longitud_ok)
                cout << "- Debe tener al menos " << LONGITUD 
					 << " caracteres." << endl;
            if (!tiene_dos_mayus)
                cout << "- Debe tener al menos " << MAX_MAYUSCULAS 
					 << " letras mayusculas." << endl;
            if (!tiene_caracter_especial)
                cout << "- Debe incluir al menos un caracter especial (" 
					 << LISTAESPECIAL << ")." << endl;
            if (tiene_caracteres_consecutivos)
                cout << "- No puede contener caracteres repetidos " 
					 << "consecutivamente." << endl;
        }
        intento++;
        cout << endl;
    }

	// ---------------------------------------------------------------------
    // Resultado final  
    // ---------------------------------------------------------------------
    
    if (todo_ok) {
        cout << "Registro exitoso. Contrasenia aceptada: " << password << endl;
        cout << "Se produjeron un total de: " << (intento) << " intentos.";
    } 
    else {
        cout << "Registro sin exito tras " << MAX_INTENTOS << " intentos.";
    }
    return 0;
}
