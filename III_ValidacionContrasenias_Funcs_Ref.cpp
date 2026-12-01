/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 8
//
/*
    Programa que valida contraseñas según un conjunto de reglas.

    Requisitos de la contraseña:
      - Longitud mínima: 12 caracteres.
      - Al menos 2 letras mayúsculas.
      - Contener al menos un carácter especial de una lista.
      - No puede tener dos caracteres consecutivos iguales.
      - El usuario dispone de un máximo de 3 intentos.

    Entradas:
        - Cadenas de texto introducidas por teclado (contraseñas).
    
    Salidas:
        - Mensajes que indican si la contraseña es válida o motivos de error.
        - Mensaje final de éxito o fallo tras agotar los intentos.
*/
/***************************************************************************/

#include <iostream>
#include <cctype> 	

using namespace std;

/***************************************************************************/
// Función que comprueba si la longitud de la contraseña es suficiente.
//
// Parámetros:
//   password, cadena introducida por el usuario.
//
// Devuelve:
//   true  si tiene al menos 12 caracteres.
//   false en caso contrario.
/***************************************************************************/
bool VerificarLongitud(string password);

/***************************************************************************/
// Función que comprueba si la contraseña contiene al menos 2 letras mayúsculas.
//
// Parámetros:
//   password, cadena introducida.
//
// Devuelve:
//   true  si contiene al menos 2 letras mayúsculas.
//   false en caso contrario.
/***************************************************************************/
bool VerificarMayuscula(string password);

/***************************************************************************/
// Función que verifica si la contraseña contiene al menos un carácter especial 
// de una lista predefinida.
//
// Parámetros:
//   password, cadena introducida.
//
// Devuelve:
//   true  si hay al menos un carácter especial.
//   false si no hay ninguno.
/***************************************************************************/
bool VerificarEspeciales(string password);

/***************************************************************************/
// Función que comprueba si existen dos caracteres consecutivos 
// idénticos en la contraseña.
//
// Parámetros:
//   password, cadena introducida.
//
// Devuelve:
//   true  si hay al menos dos caracteres consecutivos iguales.
//   false en caso contrario.
/***************************************************************************/
bool VerificarConsecutivos(string password);

/***************************************************************************/
// Función que evalúa la contraseña completa verificando todas las 
// condiciones de seguridad.
//
// Parámetros:
//   password, contraseña a verificar.
//   mensaje_salida, texto con los resultados y errores (por referencia).
//
// Devuelve:
//   true  si la contraseña cumple todos los requisitos.
//   false en caso contrario.
/***************************************************************************/
bool VerificarContrasenia(string password, string& mensaje_salida);

/***************************************************************************/
/***************************************************************************/

int main () {
	
    string password;      			// Contraseña introducida por el usuario
	string mensaje;       			// Texto con el resultado de verificación
	
	const int MAX_INTENTOS = 3;		// Número máximo de intentos
    
    int intento = 0;					
    bool todo_ok = false;				

	while (intento < MAX_INTENTOS && !todo_ok) {
    	
        int longitud_passw;
        
		// Lectura asegurando que no se introduzca una línea vacía
        do {
        	cout << "Introducir una contrasenia: ";
        	getline(cin, password);
        	longitud_passw = password.length();
		} while (longitud_passw == 0);
		
		// Verificar y mostrar resultados			
        todo_ok = VerificarContrasenia(password, mensaje);
		
		cout << endl;
        cout << mensaje;
        cout << endl;
        
		intento++;
    }
    
    // ---------------------------------------------------------------------
    // Resultado final
    // ---------------------------------------------------------------------
    
	if (todo_ok) {
        cout << "Registro exitoso. Contrasenia aceptada: " << password << endl;
        cout << "Se produjeron un total de: " << intento << " intentos.";
    } 
    else {
        cout << "Registro sin exito tras " << MAX_INTENTOS << " intentos.";
    }
    
    return 0;
}

/***************************************************************************/
// Función que comprueba si la longitud de la contraseña es suficiente.
//
// Parámetros:
//   password, cadena introducida por el usuario
//
// Devuelve:
//   true  si tiene al menos LONGITUD_MAX caracteres
//   false en caso contrario
/***************************************************************************/
bool VerificarLongitud(string password) {
	
	const int LONGITUD_MAX = 12;	// Longitud mínima permitida
	
	int longitud = password.length();
	
	// Comprobamos si cumple la longitud mínima exigida
	return (longitud >= LONGITUD_MAX);
}

/***************************************************************************/
// Función que omprueba si la contraseña contiene al menos MAX_MAYUSCULAS letras
// en mayúsculas.
//
// Parámetros:
//   password, cadena introducida
//
// Devuelve:
//   true  si contiene al menos MAX_MAYUSCULAS letras mayúsculas
//   false en caso contrario
/***************************************************************************/
bool VerificarMayuscula(string password) {
	
	const int MAX_MAYUSCULAS = 2;  		// Mínimo de letras mayúsculas
	
	int i = 0;                      	// Índice de recorrido de la cadena
	int longitud = password.length();
	int contador_mayus = 0;         	// Contador de letras mayúsculas
	
	bool acabar = (contador_mayus == MAX_MAYUSCULAS); // Caso en que sea 0
	
	while (i < longitud && !acabar) {
		if (isupper(password.at(i))) {
            contador_mayus++;
            if (contador_mayus == MAX_MAYUSCULAS) {
                // Si ya tenemos el mínimo de mayúsculas, podemos parar
                acabar = true; 	
			}
        }
        if (!acabar)  // solo avanzo si todavía no he terminado
            i++;
	}
	
	return acabar;
}

/***************************************************************************/
// Función que verifica si la contraseña contiene al menos un carácter especial 
// de la lista LISTA_ESPECIAL.
//
// Parámetros:
//   password, cadena introducida
//
// Devuelve:
//   true  si hay al menos un carácter especial
//   false si no hay ninguno
/***************************************************************************/
bool VerificarEspeciales(string password) {
	
	const string LISTA_ESPECIAL = "@-*!¿¡?";	// Caracteres especiales 
	
	int i = 0;
	int longitud = password.length();
	bool tiene_especial = false;
	
	while (i < longitud && !tiene_especial) {
        char actual = password.at(i);
        if (LISTA_ESPECIAL.find(actual) != string::npos)
            tiene_especial = true;  // Se ha encontrado un carácter especial
        else
            i++;
    }
	
	return tiene_especial;
}

/***************************************************************************/
// Función que comprueba si existen dos caracteres consecutivos 
// idénticos en la contraseña.
//
// Parámetros:
//   password, cadena introducida
//
// Devuelve:
//   true  si hay al menos dos caracteres consecutivos iguales
//   false en caso contrario
/***************************************************************************/
bool VerificarConsecutivos(string password) {
	
	int i = 0;
	int longitud = password.length();
	bool tiene_consecutivos = false;
	
	while (i < longitud - 1 && !tiene_consecutivos) {
        char actual = password.at(i);
        char siguiente = password.at(i + 1);
        if (actual == siguiente)
            tiene_consecutivos = true;   
        else
            i++;
    }
	
	return tiene_consecutivos; 
}

/***************************************************************************/
// Función que evalúa la contraseña completa verificando todas las 
// condiciones de seguridad.
//
// Parámetros:
//   password,         contraseña a verificar
//   mensaje_salida,   texto con los resultados y errores
//
// Devuelve:
//   true  si la contraseña cumple todos los requisitos
//   false en caso contrario
//
/***************************************************************************/
/***************************************************************************/
// Función que evalúa la contraseña completa verificando todas las 
// condiciones de seguridad. Devuelve si es válida y genera un mensaje
// detallado con los errores mediante paso por referencia.
//
// Parámetros:
//   password, contraseña a verificar
//   mensaje_salida, texto con los resultados y errores (por referencia)
//
// Devuelve:
//   true  si la contraseña cumple todos los requisitos
//   false en caso contrario
/***************************************************************************/
bool VerificarContrasenia(string password, string& mensaje_salida) {
    
	mensaje_salida.clear();  // Reiniciar mensaje
    
    // Comprobaciones individuales  
    bool ok_longitud      = VerificarLongitud(password);
    bool ok_mayusculas    = VerificarMayuscula(password);
    bool ok_especiales    = VerificarEspeciales(password);
    bool ok_consecutivos  = !VerificarConsecutivos(password); // va negado

    // Resultado global  
    bool es_valida = 
	ok_longitud && ok_mayusculas && ok_especiales && ok_consecutivos;

    // Generar mensaje correspondiente
    if (es_valida) {
        mensaje_salida += "Contrasenia valida.\n";
    } 
	else {
        mensaje_salida += "Contrasenia invalida. Motivos:\n";
        if (!ok_longitud)
            mensaje_salida += "- La longitud no es valida.\n";
        if (!ok_mayusculas)
            mensaje_salida += "- No tiene un minimo de letras mayusculas.\n";
        if (!ok_especiales)
            mensaje_salida += "- Debe incluir al menos un caracter especial.\n";
        if (!ok_consecutivos) {
        	mensaje_salida += "- No puede contener caracteres repetidos ";
			mensaje_salida += "consecutivamente.\n";
		}
    }

    return es_valida;
}

/***************************************************************************/
/***************************************************************************/
