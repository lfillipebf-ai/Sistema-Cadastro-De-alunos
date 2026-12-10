#include "aluno.h"

#include <assert.h>
#include <math.h>
#include <stdint.h>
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

static void escrever_arquivo_bruto(const char *caminho, uint32_t versao,
                                   uint32_t quantidade, const Aluno *alunos,
                                   size_t total, int adicionar_byte) {
    static const char assinatura[8] = {'A', 'L', 'U', 'N', 'O', 'S', '0', '1'};
    FILE *arquivo = fopen(caminho, "wb");

    assert(arquivo != NULL);
    assert(fwrite(assinatura, sizeof(assinatura), 1, arquivo) == 1);
    assert(fwrite(&versao, sizeof(versao), 1, arquivo) == 1);
    assert(fwrite(&quantidade, sizeof(quantidade), 1, arquivo) == 1);
    if (total > 0) {
        assert(fwrite(alunos, sizeof(*alunos), total, arquivo) == total);
    }
    if (adicionar_byte) {
        assert(fputc('X', arquivo) != EOF);
    }
    assert(fclose(arquivo) == 0);
}

static void testar_media(void) {
    assert(fabs(calcular_media(8.0, 6.0) - 7.0) < 0.000001);
    assert(fabs(calcular_media(0.0, 10.0) - 5.0) < 0.000001);
    assert(fabs(calcular_media(0.0, 0.0)) < 0.000001);
    assert(fabs(calcular_media(10.0, 10.0) - 10.0) < 0.000001);
}

static void testar_validacao(void) {
    Aluno alunos[MAX_ALUNOS] = {0};
    Aluno aluno = criar_aluno(101, "Maria Silva", "maria@example.com", 8.5, 7.0);
    char erro[160];

    assert(aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    alunos[0] = aluno;
    assert(!aluno_validar(&aluno, alunos, 1, erro, sizeof(erro)));
    assert(!aluno_validar(NULL, alunos, 0, erro, sizeof(erro)));
    assert(!aluno_validar(&aluno, NULL, 1, erro, sizeof(erro)));

    aluno = criar_aluno(0, "Maria Silva", "maria@example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(-1, "Maria Silva", "maria@example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "   ", "maria@example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria @example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "email-invalido", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@@example.com", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example", 8.5, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example.com", -0.1, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example.com", 10.1, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example.com", NAN, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example.com", INFINITY, 7.0);
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
    aluno = criar_aluno(102, "Maria Silva", "maria@example.com", 0.0, 10.0);
    assert(aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));

    memset(&aluno, 'A', sizeof(aluno));
    aluno.matricula = 103;
    aluno.nota1 = 5.0;
    aluno.nota2 = 5.0;
    assert(!aluno_validar(&aluno, alunos, 0, erro, sizeof(erro)));
}

static void testar_limites_da_lista(void) {
    Aluno alunos[MAX_ALUNOS] = {0};
    Aluno aluno = criar_aluno(1, "Ana Silva", "ana@example.com", 8.0, 9.0);
    char erro[160];
    size_t total = MAX_ALUNOS + 1;

    assert(!aluno_validar(&aluno, alunos, MAX_ALUNOS + 1, erro, sizeof(erro)));
    assert(aluno_buscar_indice(alunos, MAX_ALUNOS + 1, 1) == -1);
    assert(aluno_buscar_indice(NULL, 0, 1) == -1);
    assert(!aluno_remover(alunos, &total, 1));
    assert(!aluno_remover(NULL, &total, 1));
    assert(!aluno_remover(alunos, NULL, 1));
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
    assert(aluno_buscar_indice(alunos, total, 0) == -1);
    assert(aluno_remover(alunos, &total, 2));
    assert(total == 2);
    assert(alunos[1].matricula == 3);
    assert(alunos[2].matricula == 0);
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

    assert(!salvar_alunos(caminho, originais, MAX_ALUNOS + 1, erro, sizeof(erro)));
    {
        Aluno invalido = criar_aluno(30, "Carla", "carla@example.com", NAN, 8.0);
        assert(!salvar_alunos(caminho, &invalido, 1, erro, sizeof(erro)));
    }
    assert(carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));
    assert(total == 2);

    escrever_arquivo_bruto(caminho, 99U, 0U, NULL, 0, 0);
    total = 77;
    assert(!carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));
    assert(total == 77);

    escrever_arquivo_bruto(caminho, 1U, MAX_ALUNOS + 1U, NULL, 0, 0);
    assert(!carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));
    assert(total == 77);

    escrever_arquivo_bruto(caminho, 1U, 1U, originais, 0, 0);
    assert(!carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));

    escrever_arquivo_bruto(caminho, 1U, 1U, originais, 1, 1);
    assert(!carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));

    escrever_arquivo_bruto(caminho, 1U, 2U, originais, 2, 0);
    originais[1].matricula = originais[0].matricula;
    escrever_arquivo_bruto(caminho, 1U, 2U, originais, 2, 0);
    assert(!carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));

    arquivo = fopen(caminho, "wb");
    assert(arquivo != NULL);
    fputs("arquivo corrompido", arquivo);
    assert(fclose(arquivo) == 0);
    assert(!carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));

    remove(caminho);
    assert(carregar_alunos(caminho, carregados, &total, erro, sizeof(erro)));
    assert(total == 0);
    remove("alunos_teste.dat.tmp");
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
