#ifndef REMOCAO_HPP
#define REMOCAO_HPP

#include "./arvore_rn.hpp"

void remover(ArvoreRN *arvore, NoFLA *z);
void corrigir_remocao(ArvoreRN *arvore, NoFLA *x);
void rn_transplante(ArvoreRN *arvore, NoFLA *u, NoFLA *v);

#endif