/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 3 
//
/*
	Programa que ajusta un tiempo dado en horas, minutos y segundos.
	Pide como entrada tres valores correspondientes a horas, minutos y segundos.
	El programa convierte los segundos y minutos en su rango correcto (0–59),
	suma los valores sobrantes a las unidades superiores y, en caso de superar
	las 24 horas, también indica cuántos días completos corresponden.

   Entradas: horas, minutos y segundos (pueden ser valores mayores de su rango).
   Salidas:  tiempo ajustado expresado en días, horas, minutos y segundos.
*/
/***************************************************************************/

#include <iostream>   // Inclusión de los recursos de E/S

using namespace std;

int main() {

    // ---------------------------------------------------------------------
    // Datos de entrada
    // ---------------------------------------------------------------------
    int horas, minutos, segundos;
    
	int dias; // por si tenemos mas de 24h

	// Entrada de datos
    cout << "Introduce las horas: ";
    cin >> horas;

    cout << endl;
    cout << "Introduce los minutos: ";
    cin >> minutos;

    cout << endl;
    cout << "Introduce los segundos: ";
    cin >> segundos;
    
    // ---------------------------------------------------------------------
    // Cálculos
    // ---------------------------------------------------------------------

    // Ajuste de segundos
    int extraMin = segundos / 60;
    segundos = segundos % 60;

    // Sumar los minutos extra a los minutos actuales
    minutos += extraMin;

    // Ajuste de minutos
    int extraHoras = minutos / 60;
    minutos = minutos % 60;

    // Sumar las horas extra a las horas actuales
    horas += extraHoras;

    // Ajustar días a partir de horas
    dias = horas / 24;
    horas = horas % 24;

    // ---------------------------------------------------------------------
    // Resultados
    // ---------------------------------------------------------------------
    cout << endl;
    cout << "Tiempo ajustado: " << dias << " dias, " << horas << " horas, " 
	<< minutos << " minutos, " << segundos << " segundos." << endl;

    return 0;
}
