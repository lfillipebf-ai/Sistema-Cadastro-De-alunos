#ifndef ALUNO_H
#define ALUNO_H

#include <stddef.h>

#define MAX_ALUNOS 100
#define TAM_NOME 60
#define TAM_EMAIL 100

typedef struct {
    int matricula;
    char nome[TAM_NOME];
    char email[TAM_EMAIL];
    double nota1;
    double nota2;
} Aluno;

int aluno_validar(const Aluno *aluno, const Aluno alunos[], size_t total,
                  char *erro, size_t tamanho_erro);
int aluno_buscar_indice(const Aluno alunos[], size_t total, int matricula);
int aluno_remover(Aluno alunos[], size_t *total, int matricula);
double calcular_media(double nota1, double nota2);
int salvar_alunos(const char *caminho, const Aluno alunos[], size_t total,
                  char *erro, size_t tamanho_erro);
int carregar_alunos(const char *caminho, Aluno alunos[], size_t *total,
                    char *erro, size_t tamanho_erro);

#endif
