#include "aluno.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#define ARQUIVO_VERSAO 1U

typedef struct {
    char assinatura[8];
    uint32_t versao;
    uint32_t quantidade;
} CabecalhoArquivo;

static void definir_erro(char *erro, size_t tamanho, const char *mensagem) {
    if (erro != NULL && tamanho > 0) {
        snprintf(erro, tamanho, "%s", mensagem);
    }
}

static int texto_valido(const char *texto, size_t capacidade) {
    return texto != NULL && memchr(texto, '\0', capacidade) != NULL;
}

static int texto_nao_vazio(const char *texto) {
    while (*texto != '\0') {
        if (!isspace((unsigned char)*texto)) {
            return 1;
        }
        texto++;
    }
    return 0;
}

static int email_valido(const char *email) {
    const char *arroba;
    const char *ponto;
    const char *cursor;

    if (email == NULL || (arroba = strchr(email, '@')) == NULL) {
        return 0;
    }
    if (arroba == email || strchr(arroba + 1, '@') != NULL) {
        return 0;
    }
    for (cursor = email; *cursor != '\0'; cursor++) {
        if (isspace((unsigned char)*cursor)) {
            return 0;
        }
    }
    ponto = strrchr(arroba + 1, '.');
    return ponto != NULL && ponto > arroba + 1 && ponto[1] != '\0';
}

double calcular_media(double nota1, double nota2) {
    return (nota1 + nota2) / 2.0;
}

int aluno_validar(const Aluno *aluno, const Aluno alunos[], size_t total,
                  char *erro, size_t tamanho_erro) {
    size_t i;

    if (total > MAX_ALUNOS) {
        definir_erro(erro, tamanho_erro, "Quantidade de alunos invalida.");
        return 0;
    }
    if (aluno == NULL) {
        definir_erro(erro, tamanho_erro, "Aluno invalido.");
        return 0;
    }
    if (aluno->matricula <= 0) {
        definir_erro(erro, tamanho_erro, "A matricula deve ser um numero positivo.");
        return 0;
    }
    if (!texto_valido(aluno->nome, sizeof(aluno->nome)) ||
        !texto_nao_vazio(aluno->nome)) {
        definir_erro(erro, tamanho_erro, "O nome e obrigatorio e deve caber no limite permitido.");
        return 0;
    }
    if (!texto_valido(aluno->email, sizeof(aluno->email)) ||
        !email_valido(aluno->email)) {
        definir_erro(erro, tamanho_erro, "Informe um email valido.");
        return 0;
    }
    if (!isfinite(aluno->nota1) || !isfinite(aluno->nota2) ||
        aluno->nota1 < 0.0 || aluno->nota1 > 10.0 ||
        aluno->nota2 < 0.0 || aluno->nota2 > 10.0) {
        definir_erro(erro, tamanho_erro, "As notas devem ser numeros entre 0 e 10.");
        return 0;
    }
    if (total > 0 && alunos == NULL) {
        definir_erro(erro, tamanho_erro, "Lista de alunos invalida.");
        return 0;
    }

    for (i = 0; i < total; i++) {
        if (alunos[i].matricula == aluno->matricula) {
            definir_erro(erro, tamanho_erro, "Ja existe um aluno com essa matricula.");
            return 0;
        }
    }

    definir_erro(erro, tamanho_erro, "");
    return 1;
}

int aluno_buscar_indice(const Aluno alunos[], size_t total, int matricula) {
    size_t i;

    if (alunos == NULL || total > MAX_ALUNOS || matricula <= 0) {
        return -1;
    }
    for (i = 0; i < total; i++) {
        if (alunos[i].matricula == matricula) {
            return (int)i;
        }
    }
    return -1;
}

int aluno_remover(Aluno alunos[], size_t *total, int matricula) {
    int indice;
    size_t i;

    if (alunos == NULL || total == NULL || *total > MAX_ALUNOS) {
        return 0;
    }
    indice = aluno_buscar_indice(alunos, *total, matricula);
    if (indice < 0) {
        return 0;
    }
    for (i = (size_t)indice; i + 1 < *total; i++) {
        alunos[i] = alunos[i + 1];
    }
    (*total)--;
    memset(&alunos[*total], 0, sizeof(alunos[*total]));
    return 1;
}

int salvar_alunos(const char *caminho, const Aluno alunos[], size_t total,
                  char *erro, size_t tamanho_erro) {
    static const char assinatura[8] = {'A','L','U','N','O','S','0','1'};
    CabecalhoArquivo cabecalho;
    char temporario[1024];
    FILE *arquivo;
    size_t i;
    int sucesso = 1;

    if (caminho == NULL || caminho[0] == '\0' || total > MAX_ALUNOS ||
        (total > 0 && alunos == NULL)) {
        definir_erro(erro, tamanho_erro, "Parametros invalidos para salvar os dados.");
        return 0;
    }
    for (i = 0; i < total; i++) {
        if (!aluno_validar(&alunos[i], alunos, i, erro, tamanho_erro)) {
            return 0;
        }
    }
    if (snprintf(temporario, sizeof(temporario), "%s.tmp", caminho) >=
        (int)sizeof(temporario)) {
        definir_erro(erro, tamanho_erro, "Caminho do arquivo muito longo.");
        return 0;
    }

    memcpy(cabecalho.assinatura, assinatura, sizeof(assinatura));
    cabecalho.versao = ARQUIVO_VERSAO;
    cabecalho.quantidade = (uint32_t)total;

    arquivo = fopen(temporario, "wb");
    if (arquivo == NULL) {
        definir_erro(erro, tamanho_erro, "Nao foi possivel abrir o arquivo temporario.");
        return 0;
    }
    if (fwrite(&cabecalho, sizeof(cabecalho), 1, arquivo) != 1 ||
        (total > 0 && fwrite(alunos, sizeof(Aluno), total, arquivo) != total) ||
        fflush(arquivo) != 0) {
        sucesso = 0;
    }
    if (fclose(arquivo) != 0) {
        sucesso = 0;
    }
    if (!sucesso) {
        remove(temporario);
        definir_erro(erro, tamanho_erro, "Falha ao gravar os dados; arquivo anterior preservado.");
        return 0;
    }

#ifdef _WIN32
    if (!MoveFileExA(temporario, caminho,
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        remove(temporario);
        definir_erro(erro, tamanho_erro, "Nao foi possivel substituir o arquivo de dados.");
        return 0;
    }
#else
    if (rename(temporario, caminho) != 0) {
        remove(temporario);
        definir_erro(erro, tamanho_erro, "Nao foi possivel substituir o arquivo de dados.");
        return 0;
    }
#endif

    definir_erro(erro, tamanho_erro, "");
    return 1;
}

int carregar_alunos(const char *caminho, Aluno alunos[], size_t *total,
                    char *erro, size_t tamanho_erro) {
    static const char assinatura_esperada[8] = {'A','L','U','N','O','S','0','1'};
    CabecalhoArquivo cabecalho;
    Aluno temporarios[MAX_ALUNOS];
    FILE *arquivo;
    size_t i;
    int extra;

    if (caminho == NULL || total == NULL || alunos == NULL) {
        definir_erro(erro, tamanho_erro, "Parametros invalidos para carregar os dados.");
        return 0;
    }

    arquivo = fopen(caminho, "rb");
    if (arquivo == NULL) {
        if (errno == ENOENT) {
            *total = 0;
            definir_erro(erro, tamanho_erro, "");
            return 1;
        }
        definir_erro(erro, tamanho_erro, "Nao foi possivel abrir o arquivo de dados.");
        return 0;
    }

    if (fread(&cabecalho, sizeof(cabecalho), 1, arquivo) != 1 ||
        memcmp(cabecalho.assinatura, assinatura_esperada, sizeof(assinatura_esperada)) != 0 ||
        cabecalho.versao != ARQUIVO_VERSAO ||
        cabecalho.quantidade > MAX_ALUNOS) {
        fclose(arquivo);
        definir_erro(erro, tamanho_erro, "Arquivo de dados invalido ou de versao incompatível.");
        return 0;
    }

    if (cabecalho.quantidade > 0 &&
        fread(temporarios, sizeof(Aluno), cabecalho.quantidade, arquivo) != cabecalho.quantidade) {
        fclose(arquivo);
        definir_erro(erro, tamanho_erro, "Arquivo de dados incompleto ou corrompido.");
        return 0;
    }
    extra = fgetc(arquivo);
    if (extra != EOF || ferror(arquivo)) {
        fclose(arquivo);
        definir_erro(erro, tamanho_erro, "Arquivo de dados contem bytes extras ou esta corrompido.");
        return 0;
    }
    if (fclose(arquivo) != 0) {
        definir_erro(erro, tamanho_erro, "Falha ao fechar o arquivo de dados.");
        return 0;
    }

    for (i = 0; i < cabecalho.quantidade; i++) {
        if (!aluno_validar(&temporarios[i], temporarios, i, erro, tamanho_erro)) {
            definir_erro(erro, tamanho_erro, "Arquivo contem registro de aluno invalido.");
            return 0;
        }
    }

    memcpy(alunos, temporarios, cabecalho.quantidade * sizeof(Aluno));
    *total = cabecalho.quantidade;
    definir_erro(erro, tamanho_erro, "");
    return 1;
}
