#include "aluno.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static Aluno criar_aluno(int matricula, const char *nome, const char *email,
                         double nota1, double nota2) {
    Aluno aluno = {0};
    aluno.matricula = matricula;
    snprintf(aluno.nome, sizeof(aluno.nome), "%s", nome);
    snprintf(aluno.email, sizeof(aluno.email), "%s", email);
    aluno.nota1 = nota1;
    aluno.nota2 = nota2;
    return aluno;
}

static void testar_media(void) {
    assert(fabs(calcular_media(8.0, 6.0) - 7.0) < 0.000001);
    assert(fabs(calcular_media(0.0, 10.0) - 5.0) < 0.000001);
}

static void testar_validacao(void) {
    Aluno alunos[MAX_ALUNOS] = {0};
    Aluno aluno = criar_aluno(101, "Maria Silva", "maria@example.com", 8.5, 7.0);
    char erro[160];

    assert(aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    alunos[0] = aluno;
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));

    aluno = criar_aluno(0, "Maria Silva", "maria@example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));
    aluno = criar_aluno(102, "   ", "maria@example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria @example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "email-invalido", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example.com", 10.1, 7.0);
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example.com", NAN, 7.0);
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));
}

static void testar_limites_da_lista(void) {
    Aluno alunos[MAX_ALUNOS] = {0};
    Aluno aluno = criar_aluno(1, "Ana Silva", "ana@example.com", 8.0, 9.0);
    char erro[160];
    size_t total = MAX_ALUNOS + 1;

    assert(!aluno_validar(&aluno, alunos, MAX_ALUNOS + 1, erro, sizeof(erro)));
    assert(aluno_buscar_indice(alunos, MAX_ALUNOS + 1, 1) == -1);
    assert(!aluno_remover(alunos, &total, 1));
    assert(total == MAX_ALUNOS + 1);
}

static void testar_busca_e_remocao(void) {
    Aluno alunos[3] = {
        {1, "Ana", "ana@example.com", 8.0, 9.0},
        {2, "Bia", "bia@example.com", 7.0, 8.0},
        {3, "Caio", "caio@example.com", 6.0, 7.0}
    };
    size_t total = 3;

    assert(aluno_buscar_indice(alunos, total, 2) == 1);
    assert(aluno_buscar_indice(alunos, total, 99) == -1);
    assert(aluno_remover(alunos, &total, 2));
    assert(total == 2);
    assert(alunos[1].matricula == 3);
    assert(!aluno_remover(alunos, &total, 2));
}

static void testar_persistencia(void) {
    const char *caminho = "alunos_teste.dat";
    Aluno originais[2] = {
        {10, "Ana Souza", "ana@example.com", 8.0, 9.0},
        {20, "Bruno Lima", "bruno@example.com", 5.0, 6.0}
    };
    Aluno carregados[MAX_ALUNOS] = {0};
    size_t total = 0;
    char erro[160];
    FILE *arquivo;

    remove(caminho);
    remove("alunos_teste.dat.tmp");
    assert(salvar_alunos(caminho, originais, 2, erro, sizeof(erro)));
    assert(carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));
    assert(total == 2);
    assert(carregados[0].matricula == 10);
    assert(strcmp(carregados[1].nome, "Bruno Lima") == 0);
    assert(fabs(carregados[0].nota2 - 9.0) < 0.000001);

    arquivo = fopen(caminho, "wb");
    assert(arquivo != NULL);
    fputs("arquivo corrompido", arquivo);
    fclose(arquivo);
    total = 77;
    assert(!carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));
    assert(total == 77);

    remove(caminho);
    assert(carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));
    assert(total == 0);
}

int main(void) {
    testar_media();
    testar_validacao();
    testar_limites_da_lista();
    testar_busca_e_remocao();
    testar_persistencia();
    puts("Todos os testes de unidade passaram.");
    return 0;
}
