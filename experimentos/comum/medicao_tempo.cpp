#include "medicao_tempo.hpp"

using namespace std;

// Retorna o tempo decorrido em ms
double calcular_tempo_ms(Relogio::time_point inicio, Relogio::time_point fim){
    return chrono::duration<double, milli>(fim - inicio).count();
}

// Retorna o tempo decorrido em us (microssegundos)
double calcular_tempo_us(Relogio::time_point inicio, Relogio::time_point fim){
    return chrono::duration<double, micro>(fim - inicio).count();
}