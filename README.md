# Sistema de Cadastro de Alunos

[![C CI](https://github.com/lfillipebf-ai/Sistema-Cadastro-De-alunos/actions/workflows/ci.yml/badge.svg)](https://github.com/lfillipebf-ai/Sistema-Cadastro-De-alunos/actions/workflows/ci.yml)

Aplicação de terminal desenvolvida em **C11** para cadastrar e gerenciar alunos, calcular médias e persistir registros em arquivo local. O projeto demonstra fundamentos importantes da linguagem C em uma aplicação completa: structs, vetores, ponteiros, funções, modularização, validação de entradas, manipulação de arquivos e testes automatizados.

## Funcionalidades

- Cadastro de alunos com matrícula, nome, e-mail e duas notas.
- Listagem tabular com média e situação (aprovado a partir de 6,0).
- Busca por matrícula.
- Remoção com reorganização do vetor.
- Persistência automática ao sair e recuperação ao iniciar.
- Limite explícito de 100 registros.
- Validação de matrícula positiva e única, nome, e-mail e notas entre 0 e 10.
- Proteção contra entradas numéricas inválidas, valores não finitos e campos acima do limite.
- Gravação em arquivo temporário e substituição do arquivo final para reduzir o risco de perda de dados durante a escrita.
- Detecção de arquivo ausente, incompleto, corrompido, de versão desconhecida, com bytes extras ou com registros inválidos.

## Tecnologias e conceitos

- Linguagem C11, GCC e Clang
- structs, vetores, ponteiros e funções
- Separação entre interface de terminal (main.c) e regras de negócio/persistência (aluno.c)
- Arquivos binários com assinatura, versão e validação dos registros
- GNU Make
- Testes unitários e end-to-end
- GitHub Actions, AddressSanitizer e UndefinedBehaviorSanitizer

## Requisitos

- Compilador compatível com C11 (GCC ou Clang)
- GNU Make
- Bash para executar os testes end-to-end

No Windows, instale uma distribuição MinGW-w64 que inclua GCC e Make. Para compilar e executar a aplicação, não é necessário Bash. No Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential
```

## Compilar e executar

Clone o repositório:

```bash
git clone https://github.com/lfillipebf-ai/Sistema-Cadastro-De-alunos.git
cd Sistema-Cadastro-De-alunos
```

Compile:

```bash
make
```

Execute no Linux:

```bash
./sistema-cadastro
```

No Windows com MinGW, o executável gerado será sistema-cadastro.exe:

```powershell
.\sistema-cadastro.exe
```

Também é possível compilar sem Make:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 main.c aluno.c -o sistema-cadastro
```

## Testes

Execute os testes unitários:

```bash
make test
```

Execute os testes end-to-end da interface de terminal:

```bash
make test-e2e
```

Execute a suíte completa:

```bash
make test-all
```

A suíte unitária cobre cálculo de média, validação de dados, limites da coleção, busca, remoção, ponteiros inválidos, persistência, arquivo truncado, versão desconhecida, quantidade inválida, bytes extras e registros duplicados ou inválidos.

Os testes end-to-end percorrem cadastro, listagem, busca, remoção, persistência entre execuções, matrícula duplicada, opções e entradas inválidas, valores não finitos e campos preenchidos até o limite permitido. Também verificam a rejeição de campos maiores que o limite.

A integração contínua compila com avisos tratados como erros usando GCC e Clang, executa os testes unitários e end-to-end e, com GCC, repete os testes unitários usando AddressSanitizer e UndefinedBehaviorSanitizer.

## Estrutura do projeto

```text
Sistema-Cadastro-De-alunos/
├── .github/workflows/ci.yml
├── data/
│   └── .gitkeep
├── tests/
│   ├── test_aluno.c
│   └── test_cli.sh
├── aluno.c
├── aluno.h
├── main.c
├── Makefile
├── .gitignore
└── README.md
```

## Organização do código

- aluno.h: define a estrutura Aluno, constantes e contratos das funções.
- aluno.c: concentra validações, cálculo de média, busca, remoção e persistência.
- main.c: implementa o menu, leitura segura das entradas e interação com o usuário.
- tests/test_aluno.c: testa as regras de negócio e a persistência.
- tests/test_cli.sh: valida os fluxos completos pela interface de terminal.

## Regras de negócio

- Matrícula deve ser positiva e não pode se repetir.
- Nome e e-mail são obrigatórios; o e-mail passa por uma validação básica de formato, sem pretender implementar toda a especificação de e-mail.
- Cada nota deve ser um número finito entre 0 e 10.
- A média aritmética é calculada com duas notas.
- Média maior ou igual a 6,0 significa aprovado; abaixo disso, reprovado.
- O sistema aceita até 100 alunos.

## Persistência e limites conhecidos

Os registros são armazenados em data/alunos.dat, criado automaticamente. O arquivo binário possui assinatura e número de versão para detectar formatos desconhecidos ou corrompidos. Os dados são escritos primeiro em um arquivo temporário e depois substituem o arquivo anterior.

O formato binário grava a representação da estrutura C e, portanto, destina-se à execução local com a mesma compilação, arquitetura e ABI. Não é um formato de intercâmbio entre sistemas diferentes. O arquivo de dados fica fora do Git por meio do .gitignore.

A aplicação é um projeto educacional de terminal. Não possui banco de dados, interface gráfica, autenticação, múltiplos usuários, edição de cadastro ou sincronização concorrente. A persistência local atende ao escopo proposto e não substitui um banco de dados para uso concorrente ou distribuído.

Para iniciar com uma base vazia, feche a aplicação e apague data/alunos.dat.

## Autor

**Luis Fillipe Backer Faria**  
Estudante de Sistemas de Informação — UniLaSalle RJ  
[GitHub](https://github.com/lfillipebf-ai) · [LinkedIn](https://www.linkedin.com/in/luis-fillipe-backer-faria-bb8101303/)


A suíte automatizada é executada em cada atualização da branch principal e em pull requests direcionados a ela.

A leitura de inteiros respeita os limites definidos pela implementação por meio de INT_MIN e INT_MAX, evitando assumir uma largura fixa para o tipo int.
