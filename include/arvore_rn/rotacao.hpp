#ifndef ROTACAO_HPP
#define ROTACAO_HPP

#include "./arvore_rn.hpp"

// Contador global para registrar o numero de rotacoes nos experimentos
extern long long total_rotacoes;

void rotacionar_esquerda(ArvoreRN *arvore, NoFLA *x);
void rotacionar_direita(ArvoreRN *arvore, NoFLA *y);

#endif