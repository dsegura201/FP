/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 5
//
/*
   Programa que calcula la subida de salario en función de la edad y salario.

   Reglas:
   - Se sube un 4% si la persona es mayor de 65 años o menor de 35 años.
   - Si además de cumplir la condición anterior:
       * y el salario < 300 €, se sube un 3% adicional.
       * y el salario está entre 300 € y 900 € 
	   * (sin incluir 900), se sube 1.5% adicional.
   - Se indica en pantalla qué bonificaciones se aplican y el salario final.

*/
/***************************************************************************/

#include <iostream>
#include <cmath>

using namespace std;

int main () {
	
    // ---------------------------------------------------------------------
    // Declaración de variables
    // ---------------------------------------------------------------------
	
	int edad;					// Edad de la persona
	double salario;				// Salario inicial
	double salario_resultado;	// Salario tras aplicar bonificaciones
	
	bool edad_valida = false;
	bool salario_valido = false;
	bool datos_ok = false;
	
    // ---------------------------------------------------------------------
    // Constantes
    // ---------------------------------------------------------------------
	
	// Edad límite superior para bonificación por edad
	const int EDAD_MAX = 65;
				
	// Edad límite inferior para bonificación por edad
	const int EDAD_MEDIA = 35;			
	
	// Salario límite superior para bonificación adicional
	const double SALARIO_MAX = 900;	
	
	// Salario límite inferior para bonificación adicional	
	const double SALARIO_MIN = 300;		
	
	const double BONIFICACION_EDAD = 0.04;				 		// 4%
	const double BONIFICACION_EDAD_Y_SALARIO_BAJO = 0.03; 		// 3%
	const double BONIFICACION_EDAD_Y_SALARIO_MEDIO = 0.015; 	// 1.5%

    // ---------------------------------------------------------------------
    // Tipos enumerados para clasificar edad y salario
    // ---------------------------------------------------------------------
	
	enum class CategoriaEdad {Joven, Adulto, Mayor};
	enum class CategoriaSalario {Bajo, Normal, Superior};

	CategoriaEdad categoriaEdad;
	CategoriaSalario categoriaSalario;
	
    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
	
	cout << "Introduce una edad: ";
	cin >> edad;
	edad_valida = (edad > 0); // Edad válida si es positiva
	
	if (edad_valida) {
		cout << "Introduce un salario: ";
		cin >> salario;
		salario_valido = (salario > 0);	// Salario válido si es positivo
	}
	
	datos_ok = (edad_valida && salario_valido);
	
	cout << endl;
	
    // ---------------------------------------------------------------------
    // Clasificación y cálculo de bonificaciones
    // ---------------------------------------------------------------------
	
	if (datos_ok) {
		
        // Clasificar la edad 
		if (edad > EDAD_MAX) {
			categoriaEdad = CategoriaEdad::Mayor;
		}
		else if (edad < EDAD_MEDIA) {
			categoriaEdad = CategoriaEdad::Joven;
		}
		else {
			categoriaEdad = CategoriaEdad::Adulto;
		}
		
        // Clasificar el salario 
		if (salario > SALARIO_MAX) {
			categoriaSalario = CategoriaSalario::Superior;
		}
		else if (salario < SALARIO_MIN) {
			categoriaSalario = CategoriaSalario::Bajo;
		}
		else {
			categoriaSalario = CategoriaSalario::Normal;
		}
		
        // Inicializar salario de salida
		salario_resultado = salario;
		
		bool bonif_edad = false;
		bool bonif_bajo = false;
		bool bonif_medio = false;
		
        // Bonificación por edad 
		if (categoriaEdad == CategoriaEdad::Mayor 
		|| categoriaEdad == CategoriaEdad::Joven) {
			
			salario_resultado += (salario_resultado * BONIFICACION_EDAD);
			bonif_edad = true;
		}
		
        // Bonificación adicional por salario 
		if (bonif_edad) {
			if (categoriaSalario == CategoriaSalario::Bajo) {
				salario_resultado += salario_resultado 
								  * BONIFICACION_EDAD_Y_SALARIO_BAJO;
				bonif_bajo = true;
			}
			else if (categoriaSalario == CategoriaSalario::Normal) {
				salario_resultado += salario_resultado 
								  * BONIFICACION_EDAD_Y_SALARIO_MEDIO;
				bonif_medio = true;
			}
		}

        // -----------------------------------------------------------------
        // Salida de resultados
        // -----------------------------------------------------------------
		
		if (bonif_edad) {
			
			cout << "Se aplica bonificación del " << BONIFICACION_EDAD * 100 
				 << "%" << " por edad." << endl;
			
			if (bonif_bajo) {
				cout << "Ademas, se aplica bonificación adicional del " 
					 << BONIFICACION_EDAD_Y_SALARIO_BAJO * 100 << "%" 
					 << " por salario bajo." << endl;
			}
			if (bonif_medio) {
				cout << "Ademas, se aplica bonificación adicional del " 
					 << BONIFICACION_EDAD_Y_SALARIO_MEDIO * 100 << "%" 
					 << " por salario medio." << endl;
			}
		}
		else {
			cout << "No hubo ningun incremento de salario." << endl;
		}
		
		cout << endl;
		
		// Truncar a 2 decimales:
		salario_resultado = trunc(salario_resultado * 100) / 100.0;

		cout << "Salario inicial: " << salario << " euros." << endl;
		cout << "Salario final: " 	<< salario_resultado << " euros.";
	
	}
	else {
		if (!edad_valida) {
			cout << "La edad introducida no es correcta.";
		}
		else {
			cout << "El salario introducido no es correcto.";
		}
	}

	return 0;
}
