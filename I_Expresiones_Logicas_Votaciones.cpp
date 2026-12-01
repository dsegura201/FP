/***************************************************************************/
// FUNDAMENTOS DE PROGRAMACIÓN
//
// (C) DAVID SEGURA SÁNCHEZ
// DOBLE GRADO INFORMÁTICA Y MATEMÁTICAS 2025-2026
//
// RELACIÓN DE PROBLEMAS 4
//
/*
   Programa que gestiona un proceso electoral entre tres opciones: A, B y C. 
   Se parte de datos básicos como votos presenciales y por correo, 
   votos válidos, votos nulos y votos obtenidos por cada opción.

   A partir de estos datos se calculan automáticamente:
     - Votos emitidos (registrados)
     - Votos válidos totales
     - Votos nulos
     - Abstenciones

   Posteriormente, se evalúan una serie de expresiones lógicas (a–r) 
   que comprueban condiciones sobre participación, resultados, 
   empates, mayorías, etc.

   Entradas:
      - Número de votos presenciales y por correo.
      - Votos válidos presenciales y por correo.
      - Votos nulos presenciales y por correo.
      - Votos obtenidos por A, B y C.

   Salidas:
      - Resultados booleanos de las condiciones a–r.
*/
/***************************************************************************/

#include <iostream>
#include <cmath>    // Para fabs() en el empate técnico

using namespace std;

int main() {

    // ---------------------------------------------------------------------
    // 1?? Constantes
    // ---------------------------------------------------------------------

    const int VOTANTES = 1000;  // Censo total de votantes

    // ---------------------------------------------------------------------
    // 2?? Variables
    // ---------------------------------------------------------------------

    int votos_presenciales;           // Número de votos presenciales
    int votos_correo;                 // Número de votos emitidos por correo

    int votos_validos_presenciales;   // Votos válidos presenciales
    int votos_validos_correo;         // Votos válidos por correo

    int votos_nulos_presenciales;     // Votos nulos presenciales
    int votos_nulos_correo;          // Votos nulos por correo

    int votos_A, votos_B, votos_C;     // Votos obtenidos por cada opción

    // Variables derivadas
    int votos_emitidos;               // Total de votos registrados
    int votos_validos;                // Total de votos válidos
    int votos_nulos;                  // Total de votos nulos
    int abstenciones;                 // Número de abstenciones

    // ---------------------------------------------------------------------
    // 3?? Entrada de datos
    // ---------------------------------------------------------------------

    cout << "=== DATOS DE LA ELECCION ===" << endl;

    cout << "Numero de votos presenciales: ";
    cin >> votos_presenciales;

    cout << "Numero de votos por correo: ";
    cin >> votos_correo;

    cout << "Votos validos presenciales: ";
    cin >> votos_validos_presenciales;

    cout << "Votos validos por correo: ";
    cin >> votos_validos_correo;

    cout << "Votos nulos presenciales: ";
    cin >> votos_nulos_presenciales;

    cout << "Votos nulos por correo: ";
    cin >> votos_nulos_correo;

    cout << "Votos obtenidos por A, B y C (separados por espacio): ";
    cin >> votos_A >> votos_B >> votos_C;

    // ---------------------------------------------------------------------
    // 4?? Cálculos automáticos
    // ---------------------------------------------------------------------

    // Total de votos emitidos (registrados) = presenciales + correo
    votos_emitidos = votos_presenciales + votos_correo;

    // Total de votos válidos = A + B + C
    votos_validos = votos_A + votos_B + votos_C;

    // Total de votos nulos = emitidos - válidos
    votos_nulos = votos_emitidos - votos_validos;

    // Abstenciones = censo - votos emitidos
    abstenciones = VOTANTES - votos_emitidos;

    // ---------------------------------------------------------------------
    // 5?? Expresiones lógicas (a–r)
    // ---------------------------------------------------------------------

    bool a_emitidos_mayor_censo = (votos_emitidos > VOTANTES);

    bool b_validos_no_coinciden = (votos_validos != votos_A + votos_B + votos_C);

    bool c_emitidos_igual_validos_nulos = (votos_emitidos == votos_validos + votos_nulos);

    bool d_gana_A = (votos_A > votos_B) && (votos_A > votos_C);
    bool e_gana_B = (votos_B > votos_A) && (votos_B > votos_C);
    bool f_gana_C = (votos_C > votos_A) && (votos_C > votos_B);

    bool g_empate_dos =
        ((votos_A == votos_B) && (votos_A != votos_C)) ||
        ((votos_A == votos_C) && (votos_A != votos_B)) ||
        ((votos_B == votos_C) && (votos_B != votos_A));

    bool h_empate_tecnico_AB =
        (fabs(votos_A - votos_B) < 0.05 * (votos_A + votos_B));

    bool i_A_mayoria_absoluta = (votos_A > 0.5 * votos_validos);

    bool j_AC_mayoria_absoluta = (votos_A + votos_C > 0.5 * votos_validos);

    bool k_coalicion_mayoria =
        (votos_A + votos_B > 0.5 * votos_validos) ||
        (votos_A + votos_C > 0.5 * votos_validos) ||
        (votos_B + votos_C > 0.5 * votos_validos);

    bool l_B_menos_3_por_ciento = (votos_B < 0.03 * votos_validos);

    bool m_participacion_mayor_75 = (votos_emitidos > 0.75 * VOTANTES);

    bool n_A_gobierna =
        i_A_mayoria_absoluta ||
        (votos_A + votos_B > 0.5 * votos_validos) ||
        (votos_A + votos_C > 0.5 * votos_validos);

    bool ny_abst_mayor_validos = (abstenciones > votos_validos);

    bool o_abst_mayor_validos_pero_no_nulos =
        (abstenciones > votos_validos) && (abstenciones <= votos_nulos);

    bool p_correo_mayor_20porc_o_abst =
        (votos_correo > 0.2 * votos_presenciales) || (votos_correo > abstenciones);

    bool q_nulos_correo_mayor_presenciales =
        (votos_nulos_correo > votos_nulos_presenciales);

    bool r_nulos_correo_mayor_validos_correo =
        (votos_nulos_correo > votos_validos_correo);

    // ---------------------------------------------------------------------
    // 6?? Salida de resultados
    // ---------------------------------------------------------------------

    cout << "\n=== RESULTADOS DE LAS CONDICIONES ===" << endl;
    cout << boolalpha;  // para mostrar true/false en lugar de 1/0

    cout << "a) Emitidos > Censo: " << a_emitidos_mayor_censo << endl;
    cout << "b) Válidos != A+B+C: " << b_validos_no_coinciden << endl;
    cout << "c) Emitidos = Válidos + Nulos: " << c_emitidos_igual_validos_nulos << endl;
    cout << "d) Gana A: " << d_gana_A << endl;
    cout << "e) Gana B: " << e_gana_B << endl;
    cout << "f) Gana C: " << f_gana_C << endl;
    cout << "g) Empate entre dos opciones: " << g_empate_dos << endl;
    cout << "h) Empate técnico A-B: " << h_empate_tecnico_AB << endl;
    cout << "i) A mayoría absoluta: " << i_A_mayoria_absoluta << endl;
    cout << "j) Coalición A-C mayoría absoluta: " << j_AC_mayoria_absoluta << endl;
    cout << "k) Alguna coalición mayoría absoluta: " << k_coalicion_mayoria << endl;
    cout << "l) B < 3% válidos: " << l_B_menos_3_por_ciento << endl;
    cout << "m) Participación > 75%: " << m_participacion_mayor_75 << endl;
    cout << "n) A gobierna solo o en coalición: " << n_A_gobierna << endl;
    cout << "ñ) Abstenciones > válidos: " << ny_abst_mayor_validos << endl;
    cout << "o) Abstenciones > válidos pero <= nulos: " << o_abst_mayor_validos_pero_no_nulos << endl;
    cout << "p) Correo > 20% presenciales o > abstenciones: " << p_correo_mayor_20porc_o_abst << endl;
    cout << "q) Nulos correo > nulos presenciales: " << q_nulos_correo_mayor_presenciales << endl;
    cout << "r) Nulos correo > válidos correo: " << r_nulos_correo_mayor_validos_correo << endl;

    return 0;
}
