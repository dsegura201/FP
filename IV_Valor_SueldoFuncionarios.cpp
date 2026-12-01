/******************************************************************************/
// DAVID SEGURA SÁNCHEZ - FUNDAMENTOS DE PROGRAMACIÓN

/* Considerando las tablas de la subida del IPC y de la variación de
los sueldos de los funcionarios en España desde 2010, el programa calcula
la ganancia/pérdida absoluta de poder adquisitivo de un funcionario.

El programa lee el valor de un sueldo y el año de referencia de ese sueldo.

A continuación leerá el un segundo año (debe ser posterior) y calcula
el salario que le correspondería en ese segundo año si se aplicaran las
variaciones del IPC y el salario que le corresponde de acuerdo a las subidas
reales aplicadas. 

Se muestran ambos valor, su diferencia y el porcentaje de ganancia/pérdida
respecto al salario calculado con las variaciones del IPC.

Se repite hasta que se introduzca un valor monetario negativo.

*/
/******************************************************************************/

#include <iostream>	
#include <string>
#include <cmath>

using namespace std;

int main(){ // Programa principal
	
	// Dato a introducir
	double sueldo;
	
	// Primer año introducido
	int anio_referencia;
	
	// Segundo año introducido			
	int anio_nuevo;
	
	// Primer aplico el IPC
	double anio_inicio_ipc;
	
	// Segundo aplico el IPC
	double anio_nuevo_ipc;
	
	double ipc;	
		
	// Subida de salario				
	double subida; 
	
	// Creación del struct para la primera tabla
	struct Tabla {
		
		int anio;
		double ipc;
		
	};
	
	// Creación del struct para la primera tabla
	struct Tabla2 {
		
		int anio;
		double subida;
		
	};
	
	// TABLA IPC
	Tabla mi_tabla[32] = {
		{2021,6.5},{2020,-0.5},{2019,0.8},{2018,1.2},{2017,1.1},
		{2016,1.6},{2015,0},{2014,-1},{2013,0.3},{2012,2.9},{2011,2.4},{2010,3},
		{2009,0.8},{2008,1.4},{2007,4.2},{2006,2.7},{2005,3.7},{2004,3.2},
		{2003,2.6},{2002,4},{2001,2.7},{2000,4},{1999,2.9},{1998,1.4},{1997,2},
		{1996,3.2},{1995,4.3},{1994,4.3},{1993,4.9},{1992,5.3},{1991,5.5},
		{1990,6.5}
	};
	
	// TABLA SUELDOS FUNCIONARIOS
	Tabla2 mi_tabla2[12] = {
		{2021,0.9},{2020,2},{2019,2.5},{2018,1.75},{2017,1.1},
		{2016,0},{2015,0},{2014,0},{2013,0},{2012,0},{2011,0},{2010,-5},
	};
	
	// Se repite hasta introducir un valor negativo	
	do {
		
		cout << "Introduzca un sueldo: ";
		cin >> sueldo;	
		
		// Solo si el suelo introducido es mayor o iguak cero
		if (sueldo >= 0){
			
			// Primer año
			do {
			
				cout << "Introduzca el anio de referencia de ese valor: ";
				cin >> anio_referencia;
				
			} while (anio_referencia > 2021 || anio_referencia < 2010 ) ;
			
			// Segundo año
			do {
			
				cout << "Introduzca otro anio para calcular diferencia "
				     << "con el anterior: ";
				cin >> anio_nuevo;		
				
			} while ((anio_nuevo > 2021 || anio_nuevo < 2010) ||
			  anio_nuevo <= anio_referencia) ;	
		
			/* Según el año de referencia introducido buscamos su IPC 
			correspondiente de la tabla y lo multiplicamos por el valor
			monetario para conocer el valor una vez aplicado el IPC */
			for (int i = 0; i <= 32; i++) {
			
				if (mi_tabla[i].anio == anio_referencia) {	
						
					 ipc = mi_tabla[i].ipc;			
					 anio_inicio_ipc = sueldo + (sueldo*(ipc/100));			
				}
			}
			
			// Lo mismo con el segundo año
			for (int i = 0;i <= 32; i++) {
			
				if (mi_tabla2[i].anio == anio_nuevo) {			
					
					subida = mi_tabla2[i].subida;			
					anio_nuevo_ipc = sueldo + (sueldo*(subida/100));			
				}
			}
			
			// Calculamos la diferencia en valor absoluto
			double diferencia = abs(anio_inicio_ipc - anio_nuevo_ipc);
			
			// Salida de datos
			cout << endl;
			cout << "Salario introducido: " << sueldo << endl;
			cout << "Salario referencia: " << anio_inicio_ipc << endl;
			cout << "Salario segundo anio: " << anio_nuevo_ipc << endl;
			cout << "------------------" << endl;
			cout << "Diferencia: " << diferencia << endl;
			
			cout << "Porcentaje: " << anio_nuevo_ipc / sueldo << "%" << endl;
			cout << endl;	
		} 
		
	} while (sueldo > 0);
	
	cout << endl;
	cout << "El programa ha terminado" << endl;
	
	return 0;
}
