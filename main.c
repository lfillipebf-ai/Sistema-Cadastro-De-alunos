#include "aluno.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define criar_diretorio(caminho) _mkdir(caminho)
#else
#include <sys/stat.h>
#define criar_diretorio(caminho) mkdir(caminho, 0775)
#endif

#define CAMINHO_DADOS "data/alunos.dat"
#define TAM_LINHA 256

static int ler_linha(const char *prompt, char *destino, size_t capacidade) {
    size_t tamanho;
    int caractere;

    printf("%s", prompt);
    if (fgets(destino, (int)capacidade, stdin) == NULL) {
        return 0;
    }
    tamanho = strlen(destino);
    if (tamanho > 0 && destino[tamanho - 1] == '\n') {
        destino[tamanho - 1] = '\0';
    } else {
        caractere = getchar();
        if (caractere != '\n' && caractere != EOF) {
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            printf("Entrada muito longa. Tente novamente.\n");
            return -1;
        }
    }
    tamanho = strlen(destino);
    while (tamanho > 0 && isspace((unsigned char)destino[tamanho - 1])) {
        destino[--tamanho] = '\0';
    }
    while (*destino != '\0' && isspace((unsigned char)*destino)) {
        memmove(destino, destino + 1, strlen(destino));
    }
    return 1;
}

static int ler_inteiro(const char *prompt, int *valor) {
    char linha[TAM_LINHA];
    char *fim;
    long numero;
    int resultado = ler_linha(prompt, linha, sizeof(linha));

    if (resultado <= 0) {
        return resultado;
    }
    errno = 0;
    numero = strtol(linha, &fim, 10);
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    if (linha[0] == '\0' || *fim != '\0' || errno == ERANGE ||
        numero < INT_MIN || numero > INT_MAX) {
        printf("Digite um numero inteiro valido.\n");
        return -1;
    }
    *valor = (int)numero;
    return 1;
}

static int ler_nota(const char *prompt, double *valor) {
    char linha[TAM_LINHA];
    char *fim;
    double numero;
    int resultado = ler_linha(prompt, linha, sizeof(linha));

    if (resultado <= 0) {
        return resultado;
    }
    errno = 0;
    numero = strtod(linha, &fim);
    while (isspace((unsigned char)*fim)) {
        fim++;
    }
    if (linha[0] == '\0' || *fim != '\0' || errno == ERANGE ||
        !isfinite(numero) || numero < 0.0 || numero > 10.0) {
        printf("Digite uma nota valida entre 0 e 10 (use ponto decimal).\n");
        return -1;
    }
    *valor = numero;
    return 1;
}

static void exibir_aluno(const Aluno *aluno) {
    double media = calcular_media(aluno->nota1, aluno->nota2);

    printf("\nMatricula : %d\n", aluno->matricula);
    printf("Nome      : %s\n", aluno->nome);
    printf("Email     : %s\n", aluno->email);
    printf("Nota 1    : %.2f\n", aluno->nota1);
    printf("Nota 2    : %.2f\n", aluno->nota2);
    printf("Media     : %.2f\n", media);
    printf("Situacao  : %s\n", media >= 6.0 ? "APROVADO" : "REPROVADO");
}

static void listar_alunos(const Aluno alunos[], size_t total) {
    size_t i;

    printf("\n--- ALUNOS CADASTRADOS: %zu ---\n", total);
    if (total == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }
    printf("%-10s %-28s %-32s %7s %7s %7s %s\n",
           "Matricula", "Nome", "Email", "Nota 1", "Nota 2", "Media", "Situacao");
    for (i = 0; i < total; i++) {
        double media = calcular_media(alunos[i].nota1, alunos[i].nota2);
        printf("%-10d %-28.28s %-32.32s %7.2f %7.2f %7.2f %s\n",
               alunos[i].matricula, alunos[i].nome, alunos[i].email,
               alunos[i].nota1, alunos[i].nota2, media,
               media >= 6.0 ? "APROVADO" : "REPROVADO");
    }
}

static void cadastrar_aluno(Aluno alunos[], size_t *total) {
    Aluno novo = {0};
    char erro[160];
    int resultado;

    if (*total >= MAX_ALUNOS) {
        printf("\nLimite de %d alunos atingido.\n", MAX_ALUNOS);
        return;
    }
    printf("\n--- CADASTRAR ALUNO ---\n");
    resultado = ler_inteiro("Matricula: ", &novo.matricula);
    if (resultado <= 0) return;
    resultado = ler_linha("Nome: ", novo.nome, sizeof(novo.nome));
    if (resultado <= 0) return;
    resultado = ler_linha("Email: ", novo.email, sizeof(novo.email));
    if (resultado <= 0) return;
    resultado = ler_nota("Nota 1 (0-10): ", &novo.nota1);
    if (resultado <= 0) return;
    resultado = ler_nota("Nota 2 (0-10): ", &novo.nota2);
    if (resultado <= 0) return;

    if (!aluno_validar(&novo, alunos, *total, erro, sizeof(erro))) {
        printf("Cadastro nao realizado: %s\n", erro);
        return;
    }
    alunos[*total] = novo;
    (*total)++;
    printf("Aluno cadastrado. Media: %.2f | Situacao: %s\n",
           calcular_media(novo.nota1, novo.nota2),
           calcular_media(novo.nota1, novo.nota2) >= 6.0 ? "APROVADO" : "REPROVADO");
}

static void buscar_aluno(const Aluno alunos[], size_t total) {
    int matricula;
    int resultado = ler_inteiro("\nMatricula para busca: ", &matricula);
    int indice;

    if (resultado <= 0) return;
    indice = aluno_buscar_indice(alunos, total, matricula);
    if (indice < 0) {
        printf("Aluno nao encontrado.\n");
        return;
    }
    puts("Aluno encontrado:");
    exibir_aluno(&alunos[indice]);
}

static void remover_aluno(Aluno alunos[], size_t *total) {
    int matricula;
    int resultado = ler_inteiro("\nMatricula para remocao: ", &matricula);

    if (resultado <= 0) return;
    if (aluno_remover(alunos, total, matricula)) {
        printf("Aluno removido com sucesso.\n");
    } else {
        printf("Aluno nao encontrado.\n");
    }
}

static void exibir_menu(void) {
    puts("\n==============================================");
    puts("          SISTEMA DE CADASTRO DE ALUNOS");
    puts("==============================================");
    puts(" 1. Cadastrar aluno");
    puts(" 2. Listar alunos");
    puts(" 3. Buscar por matricula");
    puts(" 4. Remover aluno");
    puts(" 0. Salvar e sair");
    puts("==============================================");
}

int main(void) {
    Aluno alunos[MAX_ALUNOS] = {0};
    size_t total = 0;
    char erro[160];
    int opcao;
    int resultado;

    if (criar_diretorio("data") != 0) {
        /* O diretorio pode ja existir; a abertura do arquivo confirma o uso. */
    }
    if (!carregar_alunos(CAMINHO_DADOS, alunos, &total, erro, sizeof(erro))) {
        fprintf(stderr, "Nao foi possivel carregar os dados: %s\n", erro);
        return EXIT_FAILURE;
    }
    if (total > 0) {
        printf("%zu aluno(s) carregado(s).\n", total);
    }

    for (;;) {
        exibir_menu();
        resultado = ler_inteiro("Escolha uma opcao: ", &opcao);
        if (resultado == 0) {
            puts("\nEntrada encerrada. Salvando os dados...");
            opcao = 0;
        } else if (resultado < 0) {
            continue;
        }

        switch (opcao) {
            case 1: cadastrar_aluno(alunos, &total); break;
            case 2: listar_alunos(alunos, total); break;
            case 3: buscar_aluno(alunos, total); break;
            case 4: remover_aluno(alunos, &total); break;
            case 0:
                if (!salvar_alunos(CAMINHO_DADOS, alunos, total, erro, sizeof(erro))) {
                    fprintf(stderr, "Erro ao salvar: %s\n", erro);
                    return EXIT_FAILURE;
                }
                puts("Dados salvos com sucesso. Ate logo!");
                return EXIT_SUCCESS;
            default:
                puts("Opcao invalida. Escolha uma opcao do menu.");
        }
    }
}
