#ifndef MEDICAO_TEMPO_HPP
#define MEDICAO_TEMPO_HPP

#include <chrono>

using namespace std;

using Relogio = chrono::high_resolution_clock;

// Calcula o tempo decorrido em milissegundos (ms)
double calcular_tempo_ms(Relogio::time_point inicio, Relogio::time_point fim);

// Calcula o tempo decorrido em microssegundos (us)
double calcular_tempo_us(Relogio::time_point inicio, Relogio::time_point fim);

#endif