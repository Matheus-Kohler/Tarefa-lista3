#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdbool.h>

#define MAX_ALUNOS 50
#define MAX_DISCIPLINAS 5
#define INV -1

typedef struct {
    char nome[50];
    int matricula;
    char disciplinas[MAX_DISCIPLINAS][30];
    int qtd_disciplinas;
} Aluno;

typedef struct {
    Aluno dados;
    int proximo;
} Elemento;

typedef struct {
    Elemento V[MAX_ALUNOS];
    int inicio;
    int disponivel;
} ListaAlunos;

void Iniciar_Lista(ListaAlunos *L) {
    int i;
    for(i=0; i < MAX_ALUNOS - 1; i++)
        L->V[i].proximo = i + 1;
    L->V[MAX_ALUNOS - 1].proximo = INV;
    L->inicio = INV;
    L->disponivel = 0;
}

int Obtencao_do_NO(ListaAlunos *L) {
    int resultado = L->disponivel;
    if(L->disponivel != INV)
        L->disponivel = L->V[L->disponivel].proximo;
    return resultado;
}

bool Inserir_Aluno_Ordenado(ListaAlunos *L, Aluno alu) {
    if(L->disponivel == INV) return false;

    int i = L->inicio;
    int anterior = INV;

    while(i != INV && L->V[i].dados.matricula < alu.matricula) {
        anterior = i;
        i = L->V[i].proximo;
    }

    if(i != INV && L->V[i].dados.matricula == alu.matricula) return false;

    int novo = Obtencao_do_NO(L);
    L->V[novo].dados = alu;

    if (anterior == INV) {
        L->V[novo].proximo = L->inicio;
        L->inicio = novo;
    } else {
        L->V[novo].proximo = L->V[anterior].proximo;
        L->V[anterior].proximo = novo;
    }
    return true;
}

void Imprimir_Todos_Matricula(ListaAlunos *L) {
    int i = L->inicio;
    printf("\n    Todos os Alunos    \n");
    while(i != INV) {
        printf("Matricula: %d | Nome: %s\n", L->V[i].dados.matricula, L->V[i].dados.nome);
        i = L->V[i].proximo;
    }
}

void Imprimir_Por_Disciplina(ListaAlunos *L, char *nome_disc) {
    int i = L->inicio;
    printf("\n    Alunos matriculados em: %s    \n", nome_disc);
    bool encontrou = false;
    while(i != INV) {
        for(int j=0; j < L->V[i].dados.qtd_disciplinas; j++) {
            if(strcasecmp(L->V[i].dados.disciplinas[j], nome_disc) == 0) {
                printf("Matricula: %d | Nome: %s\n", L->V[i].dados.matricula, L->V[i].dados.nome);
                encontrou = true;
                break;
            }
        }
        i = L->V[i].proximo;
    }
    if(!encontrou) printf("Nenhum aluno encontrado nesta disciplina.\n");
}

void Imprimir_Detalhes_Aluno(ListaAlunos *L, int mat) {
    int i = L->inicio;
    while(i != INV && L->V[i].dados.matricula < mat) i = L->V[i].proximo;

    if(i != INV && L->V[i].dados.matricula == mat) {
        printf("\nAluno: %s\nMatricula: %d\nDisciplinas:\n", L->V[i].dados.nome, L->V[i].dados.matricula);
        for(int j=0; j < L->V[i].dados.qtd_disciplinas; j++) {
            printf("- %s\n", L->V[i].dados.disciplinas[j]);
        }
    } else {
        printf("\nAluno com matricula %d nao encontrado.\n", mat);
    }
}

int main() {
    setlocale(LC_ALL, "Portuguese");
    ListaAlunos turma;
    Iniciar_Lista(&turma);

    Aluno a1 = {"Alice Silva", 101, {"Calculo", "Fisica"}, 2};
    Aluno a2 = {"Bruno Souza", 105, {"Calculo", "Algoritmos"}, 2};
    Aluno a3 = {"Carla Dias", 102, {"Quimica", "Calculo"}, 2};

    Inserir_Aluno_Ordenado(&turma, a1);
    Inserir_Aluno_Ordenado(&turma, a2);
    Inserir_Aluno_Ordenado(&turma, a3);

    Imprimir_Todos_Matricula(&turma);
    Imprimir_Por_Disciplina(&turma, "Calculo");
    Imprimir_Detalhes_Aluno(&turma, 102);

    return 0;
}
