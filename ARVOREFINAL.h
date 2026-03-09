#ifndef ARVOREPRO_H_INCLUDED
#define ARVOREPRO_H_INCLUDED
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <locale.h>
#define MAX_NOME 50
#define MAX_VEND 50
#define MAX_MATR 10


typedef struct DATAVenda
{
    int dia,mes,ano;
}data;

typedef struct NoArvore
{
    int id;
    char cliente[MAX_NOME];
    char vendedor[MAX_VEND];
    char idV[MAX_MATR];
    float preco;
    data* transacao;
    struct NoArvore *esq;
    struct NoArvore *dir;
}NoArv;


typedef struct Arvore
{
    NoArv *raiz;
}Arv;


Arv* CriaArv()
{
    Arv* A = (Arv*) malloc(sizeof(Arv));
    A->raiz=NULL;
    return A;
}

NoArv* aux_inserir(NoArv* A, int id1, char cliente1[],char vendedor1[], char idv1[], float preco1, int dia1, int mes1, int ano1)
{
    int flag;
    NoArv *Pai;
    NoArv *novo = (NoArv*) malloc(sizeof(NoArv));
    novo->transacao = (data*) malloc(sizeof(data));

    novo->id = id1;
    strcpy(novo->cliente, cliente1);
    strcpy(novo->vendedor, vendedor1);
    strcpy(novo->idV, idv1);
    novo->preco = preco1;
    novo->transacao->dia = dia1;
    novo->transacao->mes = mes1;
    novo->transacao->ano = ano1;
    novo->esq = NULL;
    novo->dir = NULL;

    if (A == NULL)
    {
        return novo;
    }
    else
    {
        Pai = A;
        flag = 0;

        while (flag == 0)
        {
            if (Pai->id < id1)
            {
                if (Pai->dir == NULL)
                {
                    Pai->dir = novo;
                    flag = 1;
                }
                else
                {
                    Pai = Pai->dir;
                }
            }
            else
            {
                if (Pai->id > id1)
                {
                    if (Pai->esq == NULL)
                    {
                        Pai->esq = novo;
                        flag = 1;
                    }
                    else
                    {
                        Pai = Pai->esq;
                    }
                }
                else
                {
                    printf("Ja existe\n");
                    flag=1;
                }
            }
        }
    }
    return A;
}


void Inserir1(Arv* A, int id, char idv[], char nomeVend[])
{
    char cliente1[MAX_NOME];
    char vendedor1[MAX_VEND];
    int dia1, mes1, ano1;
    float preco1;
    printf("Digite o nome de Cliente: ");
    scanf("%s", cliente1);
    printf("Digite o valor da venda (para centavos use PONTO ex: 50.99) : ");
    scanf("%f", &preco1);
    printf("Digite o dia da venda: ");
    scanf("%d", &dia1);
    printf("Digite o mes da venda: ");
    scanf("%d", &mes1);
    printf("Digite o ano da venda: ");
    scanf("%d", &ano1);

    A->raiz = aux_inserir(A->raiz, id, cliente1, nomeVend, idv,preco1, dia1, mes1, ano1);
}


  void Imprimir(NoArv* B)
  {
      if (B == NULL)
      {
        return;
      }
      if(B->esq!=NULL)
      {
       Imprimir(B->esq);
      }
      printf("\n\tID:%d",B->id);
      printf("\tVendedor:%s",B->vendedor);
      printf("\tMatrícula:%s",B->idV);
      printf("\tCliente:%s",B->cliente);
      printf("\tDia:%d",B->transacao->dia);
      printf("\tMês:%d",B->transacao->mes);
      printf("\tAno:%d",B->transacao->ano);
      printf("\tPreço:%.2f\n",B->preco);
       if(B->dir!=NULL)
      {
       Imprimir(B->dir);
      }
  }

  void Imprimir2(NoArv* B)
  {
      if (B == NULL)
      {
        return;
      }
      if(B->dir!=NULL)
      {
       Imprimir(B->dir);
      }
      printf("\n\tID:%d",B->id);
      printf("\tVendedor:%s",B->vendedor);
      printf("\tMatrícula:%s",B->idV);
      printf("\tCliente:%s",B->cliente);
      printf("\tDia:%d",B->transacao->dia);
      printf("\tMês:%d",B->transacao->mes);
      printf("\tAno:%d",B->transacao->ano);
      printf("\tPreço:%.2f\n",B->preco);
       if(B->esq!=NULL)
      {
       Imprimir(B->esq);
      }
  }

  int VaziaArv(Arv* A)
  {
      if(A->raiz==NULL)
      {
          return 1;
      }
      return 0;
  }

  int SomaQTD(NoArv*A)
  {
      if (A==NULL)
      {
          return 0;
      }
      int s=1;

      s=s+SomaQTD(A->dir);
      s=s+SomaQTD(A->esq);

      return s;
  }


float SomaNo(NoArv*A)
  {
      if (A==NULL)
      {
          return 0;
      }
      float s=0;
      s=s+A->preco;

      s=s+SomaNo(A->dir);
      s=s+SomaNo(A->esq);

      return s;
  }


void Liber(NoArv* A)
  {
      if(A->dir!=NULL)
      {
       Liber(A->dir);
      }
       if(A->esq!=NULL)
      {
       Liber(A->esq);
      }
      free(A);
  }


NoArv *remover_aux(NoArv *pai, int num)
{
    if (pai == NULL)
    {
        printf("\n\nNão encontrado na árvore! ");
    }
    else
    {
        if (num > pai->id)
        {
            pai->dir = remover_aux(pai->dir, num);
        }
        else
        {
            if (num < pai->id)
            {
                pai->esq = remover_aux(pai->esq, num);
            }
            else
            {
                if (pai->dir == NULL && pai->esq == NULL)
                {
                    free(pai);
                    pai = NULL;
                }
                else
                {
                    if (pai->esq == NULL)
                    {
                        NoArv *aux = pai;
                        pai = pai->dir;
                        free(aux);
                    }
                    else
                    {
                        if (pai->dir == NULL)
                        {
                            NoArv *aux = pai;
                            pai = pai->esq;
                            free(aux);
                        }
                        else
                        {
                            NoArv *aux;
                            aux = pai->esq;
                            while (aux->dir != NULL)
                            {
                                aux = aux->dir;
                            }
                            pai->id = aux->id;
                            aux->id = num;
                            pai->esq = remover_aux(pai->esq, num);
                        }
                    }
                }
            }
        }
    }
    return pai;
}

Arv* remover(Arv *RAIZ, int num)
{
    NoArv *aux = RAIZ->raiz;
    if (aux->id == num && aux->dir == NULL && aux->esq == NULL)
    {
        free(aux);
        free(RAIZ);
        return NULL;
    }
    RAIZ->raiz = remover_aux(RAIZ->raiz, num);
    return RAIZ;
}

void impriValoAbaixo (NoArv *A, float x)
{
    if (A == NULL)
    {
        printf("Nenhum valor abaixo! \n");
        return;
    }

    if(A->dir == NULL && A->esq == NULL){

        printf("\n Existe apenas o valor %.2f na árvore...",A->preco);
        return;
    }


    if (A->preco<x)
    {
      printf("\n\tID:%d",A->id);
      printf("\tVendedor:%s",A->vendedor);
      printf("\tMatrícula:%s",A->idV);
      printf("\tCliente:%s",A->cliente);
      printf("\tDia:%d",A->transacao->dia);
      printf("\tMês:%d",A->transacao->mes);
      printf("\tAno:%d",A->transacao->ano);
      printf("\tPreço:%.2f\n",A->preco);
    }
    if(A->dir != NULL)
    {
    return impriValoAbaixo(A->dir, x);
    }
    if (A->esq != NULL)
    {
    return impriValoAbaixo(A->esq, x);
    }
}

void impriValoAcima (NoArv *A, float x)
{
    if (A == NULL)
    {
        printf("Nenhum valor Acima!\n");
        return;
    }

        if(A->dir == NULL && A->esq == NULL){

        printf("\n Existe apenas o valor %.2f na árvore...",A->preco);
        return;
    }




    if (A->preco>x)
    {
      printf("\n\tID:%d",A->id);
      printf("\tVendedor:%s",A->vendedor);
      printf("\tMatrícula:%s",A->idV);
      printf("\tCliente:%s",A->cliente);
      printf("\tDia:%d",A->transacao->dia);
      printf("\tMês:%d",A->transacao->mes);
      printf("\tAno:%d",A->transacao->ano);
      printf("\tPreço:%.2f\n",A->preco);
    }
    if(A->dir != NULL)
    {
    return impriValoAcima(A->dir, x);
    }
    if (A->esq != NULL)
    {
    return impriValoAcima(A->esq, x);
    }
}

void impriVendasNome (NoArv *A, char nomeV[])
{
    if (A == NULL)
    {
        return;
    }

    if (strcmp(A->vendedor, nomeV) == 0)
    {
      printf("\n\tID:%d",A->id);
      printf("\tCliente:%s",A->cliente);
      printf("\tDia:%d",A->transacao->dia);
      printf("\tMês:%d",A->transacao->mes);
      printf("\tAno:%d",A->transacao->ano);
      printf("\tPreço:%.2f\n",A->preco);
    }
    if(A->dir != NULL)
    {
    return impriVendasNome(A->dir, nomeV);
    }
    if (A->esq != NULL)
    {
    return impriVendasNome(A->esq, nomeV);
    }
}

void impriVendasID (NoArv *A, char numV[])
{
    if (A == NULL)
    {
        return;
    }

    if (strcmp(A->idV, numV) == 0)
    {
      printf("\n\tID:%d",A->id);
      printf("\tCliente:%s",A->cliente);
      printf("\tDia:%d",A->transacao->dia);
      printf("\tMês:%d",A->transacao->mes);
      printf("\tAno:%d",A->transacao->ano);
      printf("\tPreço:%.2f\n",A->preco);
    }

    if(A->dir != NULL)
    {
    return impriVendasID(A->dir, numV);
    }
    if(A->esq != NULL)
    {
    return impriVendasID(A->esq, numV);
    }
}

void impri3 (NoArv *A, int id)
{
    if (A == NULL)
    {
        return;
    }

    if (A->id==id)
    {
      printf("\n\tID:%d",A->id);
      printf("\tVendedor:%s",A->vendedor);
      printf("\tMatrícula:%s",A->idV);
      printf("\tCliente:%s",A->cliente);
      printf("\tDia:%d",A->transacao->dia);
      printf("\tMês:%d",A->transacao->mes);
      printf("\tAno:%d",A->transacao->ano);
      printf("\tPreço:%.2f\n",A->preco);
    }

    if(A->dir != NULL)
    {
    return impri3(A->dir, id);
    }
    if(A->esq != NULL)
    {
    return impri3(A->esq, id);
    }
}

int ComparaNomVend(NoArv* A, char nomeV[])
{
      if (A == NULL)
      {
        return 0;
      }

    if (strcmp(A->vendedor, nomeV) == 0)
        return 1;

    return ComparaNomVend(A->dir, nomeV);
    return ComparaNomVend(A->esq, nomeV);
}

int ProcuraIDVend(NoArv* A, char nomeV[])
{
      if (A == NULL)
      {
        return 0;
      }

    if (strcmp(A->idV, nomeV) == 0)
        return 1;

    return ProcuraIDVend(A->dir, nomeV);
    return ProcuraIDVend(A->esq, nomeV);
}

int Compara(NoArv* A, int valor)
{
    if(A==NULL)
    {
        return 0;
    }
   if (A->id==valor)
   {
       return 1;
   }
   if(valor> A->id)
    {
         return Compara(A->dir,valor);
    }
    else
    {
        return Compara(A->esq,valor);
    }
}


int ComparaIDV(NoArv* A, char numV[])
{
    if (A == NULL)
    {
        return 0;
    }

    if (strcmp(A->idV, numV) == 0)
        return 1;

    return ComparaIDV(A->dir, numV);
    return ComparaIDV(A->esq, numV);
}

 int ComparaIDV2(NoArv* A, char numV[], char nomeVe[])
{
    if(A==NULL)
    {
        return 0;
    }
    if (strcmp(A->vendedor, nomeVe) == 0)
    {
        strcpy(numV, A->idV);
        return 0;
    }

    return ComparaIDV2(A->dir, numV,nomeVe);
    return ComparaIDV2(A->esq, numV,nomeVe);
}



//gera id
int CodigoID(Arv *a)
{

    int min = 1000;
    int max = 9999;
    int x,y=1;

    do {
    x=(rand() % (max - min + 1)) + min;
    y=Compara(a->raiz,x);
    } while (y==1);

    return x;
}

void CodigoIDVendedor(NoArv *a, char matricula[6])
{
    int x = 1;
    int numero_aleatorio;
    char letra = 'V';
    int min = 99;
    int max = 1000;

    do {
        numero_aleatorio = (rand() % (max - min + 1)) + min;
        sprintf(matricula, "%c%03d", letra, numero_aleatorio);
        x = ComparaIDV(a,matricula);
    } while (x == 1);
}


#endif
