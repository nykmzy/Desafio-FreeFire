#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 20

//===================== STRUCT PRINCIPAL =====================//
typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

//===================== FUNÇÕES DE APOIO =====================//

void listarComponentes(Componente v[], int n){
    printf("\n=========== LISTA DE COMPONENTES ===========\n");
    for(int i=0;i<n;i++){
        printf("%d) Nome: %s | Tipo: %s | Prioridade: %d\n",
               i+1, v[i].nome, v[i].tipo, v[i].prioridade);
    }
    printf("============================================\n");
}

//===================== ORDENAÇÕES =====================//

//1) Bubble Sort (por nome) – permite busca binária depois
int bubbleSortNome(Componente v[], int n){
    int comp=0;
    Componente temp;
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            comp++;
            if(strcmp(v[j].nome, v[j+1].nome) > 0){
                temp=v[j];
                v[j]=v[j+1];
                v[j+1]=temp;
            }
        }
    }
    return comp;
}

//2) Insertion Sort (por tipo)
int insertionSortTipo(Componente v[], int n){
    int comp=0;
    for(int i=1;i<n;i++){
        Componente chave=v[i];
        int j=i-1;
        while(j>=0 && (comp++, strcmp(v[j].tipo, chave.tipo)>0)){
            v[j+1]=v[j];
            j--;
        }
        v[j+1]=chave;
    }
    return comp;
}

//3) Selection Sort (por prioridade)
int selectionSortPrioridade(Componente v[], int n){
    int comp=0;
    for(int i=0;i<n-1;i++){
        int menor=i;
        for(int j=i+1;j<n;j++){
            comp++;
            if(v[j].prioridade < v[menor].prioridade)
                menor=j;
        }
        if(menor!=i){
            Componente temp=v[i];
            v[i]=v[menor];
            v[menor]=temp;
        }
    }
    return comp;
}

//===================== BUSCA BINÁRIA =====================//
// Somente após ordenar por NOME

int buscaBinaria(Componente v[], int n, char chave[]){
    int inicio=0, fim=n-1, meio, comp=0;

    while(inicio<=fim){
