#include <iostream>

#include "../../include/arvore_rn/menu.hpp"
#include "../../include/arvore_rn/insercao.hpp"
#include "../../include/arvore_rn/remocao.hpp"
#include "../../include/arvore_rn/busca.hpp"
#include "../../include/arvore_rn/verificacao.hpp"
#include "../../include/arvore_rn/persistencia.hpp"

using namespace std;

void menu(ArvoreRN *arvore){
    int opcao, valor;

    do{
        cout << "\n===== ARVORE RUBRO-NEGRA =====\n";
        cout << "1. Inserir chave\n";
        cout << "2. Buscar chave\n";
        cout << "3. Remover chave\n";
        cout << "4. Exibir em-ordem\n";
        cout << "5. Exibir arvore (indentada)\n";
        cout << "6. Minimo e Maximo\n";
        cout << "7. Altura e numero de nos\n";
        cout << "8. Verificar propriedades\n";
        cout << "9. Salvar em arquivo binario\n";
        cout << "10. Carregar de arquivo binario\n";
        cout << "0. Sair\n";
        cout << "==============================\n";
        cout << "Escolha uma opcao: ";

        cin >> opcao;

        switch(opcao){
            case 1:{
                cout << "Digite um valor: ";
                cin >> valor;

                inserir(arvore, valor);
                
                break;
            }
                
            case 2:{
                cout << "Digite um valor: ";
                cin >> valor;
                
                NoFLA *busca = buscar(arvore, valor);
                
                if(busca != arvore->NIL)
                    cout << "A chave " << valor << " foi encontrada.\n";
                else
                    cout << "A chave " << valor << " nao foi encontrada.\n";
                
                break;
            }

            case 3:{
                cout << "Digite um valor: ";
                cin >> valor;

                NoFLA *busca = buscar(arvore, valor);
                
                if(busca != arvore->NIL){
                    remover(arvore, busca);
                    cout << "A chave " << valor << " foi removida.\n";
                }
                else
                    cout << "A chave " << valor << " nao existe.\n";

                break;
            }

            case 4:{
                cout << "Impressao das chaves em ordem crescente:\n";
                exibir_em_ordem(arvore);
                cout << "\n";
                break;
            }

            case 5:{
                cout << "Impressao da arvore indentada:\n";
                exibir_arvore_indentada(arvore);
                break;
            }

            case 6:{
                NoFLA *min = minimo(arvore);
                NoFLA *max = maximo(arvore);

                if(min == arvore->NIL || max == arvore->NIL){
                    cout << "Arvore vazia.\n";
                }
                else{
                    cout << "Valor minimo: " << min->chave << "\n";
                    cout << "Valor maximo: " << max->chave << "\n"; 
                }

                break;
            }

            case 7:{
                int alt = altura(arvore);
                int nroNos = nro_nos(arvore);

                cout << "Altura: ";
                if(alt == -1)
                    cout << "Arvore vazia.\n";
                else
                    cout << alt << "\n";

                cout << "Numero de nos: " << nroNos << "\n";

                break;
            }
            
            case 8:{
                if(verificar_arvore(arvore))
                    cout << "Arvore Rubro-Negra valida!\n";
                else
                    cout << "Arvore Rubro-Negra invalida!\n";

                break;
            }

            case 9:{
                string nome_arquivo;
                cout << "Digite o nome do arquivo: ";
                cin >> nome_arquivo;
                salvar_arvore(arvore, nome_arquivo);
                break;
            }

            case 10:{
                string nome_arquivo;
                cout << "Digite o nome do arquivo: ";
                cin >> nome_arquivo;
                carregar_arvore(arvore, nome_arquivo);
                break;
            }

            case 0:{
                cout << "Encerrando o programa..." << endl;
                break;
            }

            default:{
                cout << "Opcao invalida!\n";
                break;
            }
        }
    } while(opcao != 0);
}