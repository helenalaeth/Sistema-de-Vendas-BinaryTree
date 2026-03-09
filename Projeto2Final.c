#include <stdio.h>
#include "ARVOREPRO.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <locale.h>
#include <stdio.h>
#include <windows.h>


int main ()
{

    srand(time(NULL));
    system("color f1");

    system("chcp 65001");


    Arv* A=CriaArv();
    int id, x, aux,j,y;
    float z;
    char idV[6];
    char nomevend[50];
    while(1)
    {
        system("cls");
printf("\n\n\n\n\t\t\t\t+------------------------------------------------+\n");
printf("\t\t\t\t|      Organização e Análise de Dados de Vendas  |\n");
printf("\t\t\t\t+------------------------------------------------+\n");
printf("\t\t\t\t| Digite a opção desejada:                       |\n");
printf("\t\t\t\t|   1 - Inserir Nova Venda                       |\n");
printf("\t\t\t\t|   2 - Listar Todas as Vendas                   |\n");
printf("\t\t\t\t|   3 - Buscar Vendas de um Determinado Vendedor |\n");
printf("\t\t\t\t|   4 - Listar Vendas pelo Valor da Venda        |\n");
printf("\t\t\t\t|   5 - Exibir Estatísticas                      |\n");
printf("\t\t\t\t|   6 - Remoção de uma Venda                     |\n");
printf("\t\t\t\t|   7 - Finalizar Sistema                        |\n");
printf("\t\t\t\t+------------------------------------------------+\n");
printf("\t\t\t\t    ");
        scanf("%d",&x);
        switch (x)
        {
            case 1:
                id=CodigoID(A);
                printf("ID da venda %d\n",id);
                printf("Digite o nome do Vendedor: ");
                scanf("%s",nomevend);
                y=ComparaNomVend(A->raiz,nomevend);
                if(y==1)
                {
                    ComparaIDV2(A->raiz, idV, nomevend);
                    printf("ID do vendedor %s\n",idV);
                }
                else
                {
                    CodigoIDVendedor(A->raiz, idV);
                    printf("ID do vendedor %s\n",idV);
                }
                Inserir1(A,id,idV,nomevend);
                printf("Informações da Venda Adicionadas: ");
                impri3(A->raiz,id);
                printf("\n\n");
                system("pause");

                break;

            case 2: //Listas Vendas Totais
                printf("Deseja fazer a impressão das vendas de forma crescente ou decrescente? (0 ->CRESCENTE / 1->DECRESCENTE): ");
                scanf("%d",&y);
                if (y==0)
                {
                Imprimir(A->raiz);
                system("pause");
                }
                else
                {
                Imprimir2(A->raiz);
                system("pause");
                }
                break;

            case 3:
                printf("\nDeseja procurar as vendas por ID ou pelo nome do vendedor: (0->NOME / 1-MATRÍCULA): ");
                scanf("%d",&y);
                if (y==0)
                {
                printf("Digite o nome do Vendedor: ");
                scanf("%s",nomevend);
                z=ComparaNomVend(A->raiz,nomevend);
                    if (z==1)
                    {
                        impriVendasNome(A->raiz,nomevend);
                        system("pause");
                    }
                    else
                    {
                        printf("\nNome de vendedor não existe");
                        system("pause");
                    }
                }
                else
                {
                printf("Digite o ID do Vendedor: ");
                scanf("%s",idV);
                z=ProcuraIDVend(A->raiz,idV);
                    if (z==1)
                    {
                        impriVendasID(A->raiz,idV);
                        system("pause");
                    }
                    else
                    {
                        printf("\nID de vendedor não existe");
                        system("pause");
                    }
                }
                break;

            case 4:
                printf("Qual o valor de preço que deseja procurar? : ");
                scanf("%f",&y);
                printf("\nDigite 1 para valores acima do desejado e 0 para abaixo: ");
                scanf("%d",&z);
                if (z==1)
                {
                    printf("Valores de venda encontrados: ");
                    impriValoAcima(A->raiz,y);
                    system("pause");
                }
                else
                {
                    printf("Valores de venda encontrados: ");
                    impriValoAbaixo(A->raiz,y);
                    system("pause");
                }
                break;

            case 5:
                j=SomaQTD(A->raiz);
                printf("\nQuantidade Total de Vendas: %d",j);
                z=SomaNo(A->raiz);
                printf("\nSoma dos valores de preço totais (FATURAMENTO): %.2f\n",z);
                system("pause");

                break;

            case 6:
                Imprimir(A->raiz);
                printf("\nQual o ID da venda que deseja apagar? : ");
                scanf("%d",&id);
                y=id;
                remover(A,id);
                z=Compara(A->raiz,y);
                if(z==0)
                {
                printf("\nValor Apagado ou Inexistente, seguem as informações das vendas atualizadas: ");
                Imprimir(A->raiz);
                }
                else
                {
                printf("\nFalha ao Apagar");
                }
                system("pause");
            break;

            case 7:
                Liber(A->raiz);
                exit(1);
                break;


            default:
                printf("\n\t\t\t\t\tOpção inválida, tente novamente! \n");
                system("pause");
                break;
        }

    }
return 0;
}
