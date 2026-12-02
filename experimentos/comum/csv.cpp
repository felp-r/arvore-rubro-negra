#include <iostream>
#include <fstream>

#include "csv.hpp"

using namespace std;

// Salva uma linha de dados em um arquivo CSV
void salvar_csv(string caminho, string cabecalho, vector<string> dados){
    // Verifica se o arquivo ja existe
    ifstream teste(caminho);
    bool existe = teste.good();
    teste.close();

    // Abre o arquivo para adicionar dados
    ofstream arquivo(caminho, ios::app);

    if(!arquivo.is_open()){
        cout << "Erro ao abrir o arquivo " << caminho << "\n";
        return;
    }

    // Escreve o cabecalho caso o arquivo seja novo
    if(!existe){
        arquivo << cabecalho << "\n";
    }

    // Escreve os dados separados por virgula
    for(size_t i = 0; i < dados.size(); i++){
        arquivo << dados[i];

        if(i < dados.size() - 1){
            arquivo << ",";
        }
    }

    arquivo << "\n";

    arquivo.close();
}