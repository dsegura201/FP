/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 8
//
/*
    Programa que gestiona sanciones de tráfico en función de la velocidad
    detectada por radares fijos o móviles.

    El sistema calcula la velocidad imputada según el tipo de radar
    (corrigiendo el error de medición), determina si hay sanción, 
    y en caso afirmativo, aplica la multa y resta los puntos correspondientes.

    Entradas:
        - Matrícula del vehículo (cadena de texto, "FIN" para terminar)
        - Tipo de radar ('F' fijo, 'M' móvil)
        - Velocidad captada (número real positivo)

    Salidas:
        - Velocidad imputada corregida
        - Posible sanción (puntos y multa)
        - Estadísticas finales (totales, medias y vehículo más rápido)
*/
/***************************************************************************/

#include <iostream>
#include <cctype>  // para toupper()
#include <string>
#include <cmath>    

using namespace std;

/***************************************************************************/
// Estructura que representa una sanción de tráfico
//
// Campos:
//   puntos, número de puntos que se restan del carnet.
//   multa,  cantidad económica en euros de la sanción.
/***************************************************************************/
struct Sancion {
    int puntos;
    double multa;
};

/***************************************************************************/
// Función que calcula la velocidad imputada aplicando la corrección según
// el tipo de radar y la velocidad captada.
//
// Parámetros:
//   velocidad_captada, valor leído por el radar (en km/h).
//   tipo_radar, carácter que indica el tipo ('F' para fijo, 'M' para móvil).
//
// Devuelve:
//   Velocidad imputada tras aplicar los márgenes de error oficiales.
double CalcularVelocidadImputada(double velocidad_captada, char tipo_radar);

/***************************************************************************/
// Función que determina la sanción correspondiente según la velocidad
// imputada. Supone que esta supera el límite permitido.
//
// Parámetros:
//   velocidad_imputada, velocidad corregida tras aplicar los márgenes.
//
// PRE: velocidad_imputada > LIMITE_VELOCIDAD
//
// Devuelve:
//   Una estructura Sancion con los puntos retirados y la multa asociada.
/***************************************************************************/
Sancion CalcularSancion(double velocidad_imputada);

/***************************************************************************/
// Función que convierte un número real en una cadena de texto con 
// longitud fija, rellenando por la izquierda con un carácter dado.
//
// Parámetros:
//   real: número real que se desea convertir a texto.
//   num_casillas: número total de posiciones deseadas en la cadena final.
//   decimales: número de cifras que se mostrarán tras el punto decimal.
//   rll: carácter que se utilizará para completar las posiciones vacías.
//
// PRE: num_casillas, decimales >= 0
//
// Devuelve:
//   La cadena de texto con el formato indicado.
/***************************************************************************/
string ToStringDouble (double real, int num_casillas, int decimales, char rll);

/***************************************************************************/
// Función que convierte un número entero en una cadena de texto con 
// longitud fija, rellenando por la izquierda con un carácter dado.
//
// Parámetros:
//   entero, número entero que se desea convertir a texto.
//   num_casillas, número total de posiciones deseadas en la cadena final.
//   relleno, carácter que se utilizará para completar las posiciones vacías.
//
// PRE: num_casillas >= 0
//
// Devuelve:
//   La cadena de texto con el formato.
/***************************************************************************/
string ToStringInt (int entero, int num_casillas, char relleno);
	
/***************************************************************************/
/***************************************************************************/

int main() {
	
    const string TERMINADOR = "FIN";
    const double LIMITE_MINIMO_VELOCIDAD = 10;
    const double LIMITE_VELOCIDAD = 120;

    string matricula, matricula_max;
    char tipo_radar;
    double velocidad_captada, velocidad_imputada;
    double velocidad_max = 0;

    int total_sanciones = 0;
    int total_puntos = 0;
    double total_dinero = 0.0;  
    
    const int TOTAL_DECIMALES = 2;
    
    const int NUM_IGNORE = 256; // para cin.ignore
	
	string salida;

    // ---------------------------------------------------------------------
    // Entrada de datos
    // ---------------------------------------------------------------------
    
    // cout << "Introduce la matricula (FIN para terminar): ";
    
	/************************************************/
    // Ejemplo de entrada: 
	//		9024HHH -> matricula
	//		F
	//		100
	//		FIN
	/************************************************/
    getline(cin, matricula);
    
    while (matricula != TERMINADOR) {
    	
    	// Leer tipo de radar
        do {
            // cout << "Introduce el tipo de radar (F = fijo, M = movil): ";
            cin >> tipo_radar;
            tipo_radar = toupper(tipo_radar);
        } while (tipo_radar != 'F' && tipo_radar != 'M');

		// Leer velocidad captada
        do {
            // cout << "Introduce la velocidad captada (km/h): ";
            cin >> velocidad_captada; // podriamos tener leeReal para leerla!
        } while (velocidad_captada < LIMITE_MINIMO_VELOCIDAD);
 
		//
		// Limpiar el buffer antes de usar getline otra vez!
		//
        cin.ignore(NUM_IGNORE, '\n');

        // Calcular velocidad imputada
        velocidad_imputada = 
		CalcularVelocidadImputada(velocidad_captada, tipo_radar);
        
		salida += "\nVelocidad imputada: " + 
		ToStringDouble(velocidad_imputada, 0, TOTAL_DECIMALES, ' ') + " km/h\n";
        
		// Actualizar maximo
        if (velocidad_imputada > velocidad_max) {
            velocidad_max = velocidad_imputada;
            matricula_max = matricula;
        }
        
        // Si hay sancion
    	if (velocidad_imputada > LIMITE_VELOCIDAD) {
		    Sancion s = CalcularSancion(velocidad_imputada);
		
		    salida += "Sancion: " + to_string(s.puntos) + " puntos, multa de " +
		              ToStringDouble(s.multa, 0, TOTAL_DECIMALES, ' ') + 
					  " euros.\n";
		
		    total_sanciones++;
		    total_puntos += s.puntos;
		    total_dinero += s.multa;
		}
		else {
			salida += "No hay sancion (velocidad dentro del limite).\n";
		}
	
        getline(cin, matricula);	
	}
    
	// ---------------------------------------------------------------------
    // Salida final
    // ---------------------------------------------------------------------
    
    salida += "\n-Vehiculo con mayor velocidad imputada: " + matricula_max +
              " (" + ToStringDouble(velocidad_max, 0, TOTAL_DECIMALES, ' ') 
			  + " km/h)\n";

    salida += "-Numero de sanciones tramitadas: " +
              ToStringInt(total_sanciones, 0, ' ') + "\n";
    
    if (total_sanciones > 0) {

        double media_puntos = 
						static_cast<double>(total_puntos) / total_sanciones;
        
		double media_dinero = 
						static_cast<double>(total_dinero) / total_sanciones;

        salida += "-Total de puntos: " + ToStringInt(total_puntos, 0, ' ') 
				  + "\n";
        salida += "-Media de puntos por sancion: " +
                  ToStringDouble(media_puntos, 0, TOTAL_DECIMALES, ' ') + "\n";
		salida += "-Total de dinero reclamado: " +
				  ToStringDouble(total_dinero, 0, TOTAL_DECIMALES, ' ') + 
				  " euros\n";
        salida += "-Media de dinero por sancion: " +
                  ToStringDouble(media_dinero, 0, TOTAL_DECIMALES, ' ') + 
				  " euros\n";
    } 
	else {
        salida += "No se ha tramitado ninguna sancion.\n";
    }
    
    cout << salida;

    return 0;
}

/***************************************************************************/
// Función que calcula la velocidad imputada aplicando la corrección según
// el tipo de radar y la velocidad captada.
//
// Parámetros:
//   velocidad_captada, valor leído por el radar (en km/h).
//   tipo_radar, carácter que indica el tipo ('F' para fijo, 'M' para móvil).
//
// Devuelve:
//   Velocidad imputada tras aplicar los márgenes de error oficiales.
/***************************************************************************/
double CalcularVelocidadImputada(double velocidad_captada, char tipo_radar) {
    
	const double ERROR_FIJO_BAJA  = 5;  	 
	const double ERROR_MOVIL_BAJA = 7;  	 	 
	const double ERROR_FIJO_ALTA  = 0.05; 	
	const double ERROR_MOVIL_ALTA = 0.07; 
    const double UMBRAL_VELOCIDAD = 100;
    
	double imputada;
    tipo_radar = toupper(tipo_radar);

    if (tipo_radar == 'F') {
        if (velocidad_captada <= UMBRAL_VELOCIDAD)
            imputada = velocidad_captada - ERROR_FIJO_BAJA;
        else
            imputada = velocidad_captada - velocidad_captada * ERROR_FIJO_ALTA;
    } 
	else { // tipo_radar == 'M'
        if (velocidad_captada <= UMBRAL_VELOCIDAD)
            imputada = velocidad_captada - ERROR_MOVIL_BAJA;
        else
            imputada = velocidad_captada - velocidad_captada * ERROR_MOVIL_ALTA;
    }
    
    return imputada;
}

/***************************************************************************/
// Función que determina la sanción correspondiente según la velocidad
// imputada. Supone que esta supera el límite permitido.
//
// Parámetros:
//   velocidad_imputada, velocidad corregida tras aplicar los márgenes.
//
// PRE: velocidad_imputada > LIMITE_VELOCIDAD
//
// Devuelve:
//   Una estructura Sancion con los puntos retirados y la multa asociada.
/***************************************************************************/
Sancion CalcularSancion(double velocidad_imputada) {
    
	Sancion s;
    
	const double LIMITE_1 = 150;
    const double LIMITE_2 = 170;
    const double LIMITE_3 = 180;
    const double LIMITE_4 = 190;

    const int PUNTOS_1 = 0;
    const int PUNTOS_2 = 2;
    const int PUNTOS_3 = 4;
    const int PUNTOS_4 = 6;
    const int PUNTOS_5 = 6;
	
    const double MULTA_1 = 100; // voy a considerarlas como reales
    const double MULTA_2 = 350;	// por si en un futuro se modificaran a tales
    const double MULTA_3 = 475;
    const double MULTA_4 = 600;
    const double MULTA_5 = 750;

    // Comenzamos por el límite medio 
    if (velocidad_imputada <= LIMITE_2) {
		// Buscar en la primera mitad 
        if (velocidad_imputada <= LIMITE_1) {
            s.puntos = PUNTOS_1;
            s.multa  = MULTA_1;
        } 
		else {
            s.puntos = PUNTOS_2;
            s.multa  = MULTA_2;
        }
    } 
    else {
        // Buscar en la otra mitad
        if (velocidad_imputada <= LIMITE_3) {
            s.puntos = PUNTOS_3;
            s.multa  = MULTA_3;
        } 
        else if (velocidad_imputada <= LIMITE_4) {
            s.puntos = PUNTOS_4;
            s.multa  = MULTA_4;
        } 
        else {
            s.puntos = PUNTOS_5;
            s.multa  = MULTA_5;
        }
    }

    return s;
}

/***************************************************************************/
// Función que convierte un número real en una cadena de texto con 
// longitud fija, rellenando por la izquierda con un carácter dado.
//
// Parámetros:
//   real: número real que se desea convertir a texto.
//   num_casillas: número total de posiciones deseadas en la cadena final.
//   decimales: número de cifras que se mostrarán tras el punto decimal.
//   rll: carácter que se utilizará para completar las posiciones vacías.
//
// PRE: num_casillas, decimales >= 0
//
// Devuelve:
//   La cadena de texto con el formato indicado.
/***************************************************************************/
string ToStringDouble (double real, int num_casillas, int decimales, char rll) {
	
	string resultado;

    // Redondear el número a los decimales indicados
    double factor = pow(10, decimales);
    real = round(real * factor) / factor;

    // Separar parte entera y decimal
    int parte_entera = real;
    double parte_decimal = fabs(real - parte_entera);
    
    string texto_entero = to_string(parte_entera);
    
	if (decimales == 0) {
        resultado = texto_entero;
    } 
	else {
		
        // Construir parte decimal manualmente
        string texto_decimal;

        // Sacar cada cifra decimal
        for (int i = 0; i < decimales; i++) {
            parte_decimal *= 10;
            int digito = parte_decimal;
            char caracter = '0' + digito;   // convertir a char
			texto_decimal += caracter;		// se añade al final del string
            parte_decimal -= digito;
        }

        resultado = texto_entero + "." + texto_decimal;
    }
    
    int long_resultado = resultado.length();
	int diferencia = num_casillas - long_resultado;

	if (diferencia > 0) {
	    string relleno_izquierda;
	    for (int i = 0; i < diferencia; i++) {
	        relleno_izquierda += rll;  // añadimos el carácter de relleno
	    }
	    resultado = relleno_izquierda + resultado; // unimos 
	}
	
	return resultado;
	
}

/***************************************************************************/
// Función que convierte un número entero en una cadena de texto con 
// longitud fija, rellenando por la izquierda con un carácter dado.
//
// Parámetros:
//   entero, número entero que se desea convertir a texto.
//   num_casillas, número total de posiciones deseadas en la cadena final.
//   relleno, carácter que se utilizará para completar las posiciones vacías.
//
// PRE: num_casillas >= 0
//
// Devuelve:
//   La cadena de texto con el formato.
/***************************************************************************/
string ToStringInt (int entero, int num_casillas, char relleno) {
	
	string resultado;
	
	string entero_string = to_string(entero);
	int longitud_entero_string = entero_string.length();
	
	int diferencia_casillas = num_casillas - longitud_entero_string;
	
	// Si el entero tiene menos dígitos que las casillas deseadas,
	// añadimos el carácter de relleno por la izquierda
	if (diferencia_casillas > 0) {
		for (int i = 0; i < diferencia_casillas; i++) {
            resultado += relleno;
        }
	}
	
	resultado += entero_string;
	
	return resultado;
}

/***************************************************************************/
/***************************************************************************/
