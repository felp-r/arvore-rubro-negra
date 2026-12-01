#ifndef PERSISTENCIA_HPP
#define PERSISTENCIA_HPP

#include "./arvore_rn.hpp"
#include <string>

using namespace std;

void salvar_arvore(ArvoreRN *arvore, string nome_arquivo);
void serializar(NoFLA *no, NoFLA *NIL, ofstream &arquivo);

void carregar_arvore(ArvoreRN *arvore, string nome_arquivo);
NoFLA* desserializar(ifstream &arquivo, NoFLA *pai, NoFLA *NIL);

#endif