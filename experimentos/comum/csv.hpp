#ifndef CSV_HPP
#define CSV_HPP

#include <string>
#include <vector>

using namespace std;

// Salva uma linha de dados em um arquivo CSV.
// Cria o cabecalho caso o arquivo ainda nao exista.
void salvar_csv(string caminho, string cabecalho, vector<string> dados);

#endif