# Sistema de Cadastro de Alunos

Aplicação de terminal em C para cadastrar e gerenciar alunos, calcular médias e persistir registros em arquivo local. Projeto acadêmico que demonstra fundamentos de C, structs, vetores, modularização, validação de entradas, manipulação de arquivos e testes automatizados.

## Funcionalidades

- Cadastro de alunos com matrícula, nome, e-mail e duas notas.
- Listagem tabular com média e situação (aprovado a partir de 6,0).
- Busca por matrícula.
- Remoção com reorganização do vetor.
- Persistência automática ao sair e recuperação ao iniciar.
- Limite explícito de 100 registros.
- Validação de matrícula positiva e única, nome, e-mail e notas entre 0 e 10.
- Proteção contra entradas numéricas inválidas, valores não finitos e linhas maiores que os campos.
- Gravação em arquivo temporário e substituição do arquivo final para reduzir o risco de perda de dados durante a escrita.
- Detecção de arquivo ausente, incompleto, corrompido, de versão desconhecida ou com registros inválidos.

## Tecnologias e conceitos

- C11 e GCC
- `struct`, vetores, ponteiros e funções
- Separação entre interface de terminal (`main.c`) e regras/persistência (`aluno.c`)
- Arquivos binários (`fread` e `fwrite`) com assinatura e versão
- GNU Make
- Testes unitários e end-to-end
- GitHub Actions, AddressSanitizer e UndefinedBehaviorSanitizer

## Requisitos

- GCC compatível com C11
- GNU Make

No Windows, instale uma distribuição MinGW-w64 que inclua GCC e Make. No Ubuntu/Debian:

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

Execute:

```bash
./sistema-cadastro
```

No Windows com MinGW, o executável gerado será `sistema-cadastro.exe`; execute-o pelo terminal:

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

Para executar ambos:

```bash
make test-all
```

A suíte unitária cobre cálculo de média; matrícula positiva e duplicidade; nomes vazios; formato básico de e-mail; notas fora do intervalo e valores não finitos; busca, remoção e limites da lista; gravação, leitura, arquivo inexistente e detecção de arquivo corrompido.

Os testes end-to-end percorrem cadastro, listagem, busca, remoção, persistência entre execuções, entradas inválidas, valores não finitos e campos preenchidos exatamente até o limite permitido, além de rejeitar campos maiores que o limite.

A integração contínua compila com avisos tratados como erros, executa os testes unitários, repete a suíte com AddressSanitizer e UndefinedBehaviorSanitizer e executa os testes end-to-end.

## Persistência dos dados

Os registros são armazenados em `data/alunos.dat`, criado automaticamente. O arquivo binário possui assinatura e número de versão para detectar formatos desconhecidos ou corrompidos. Os dados são escritos primeiro em um arquivo temporário e depois substituem o arquivo anterior.

O formato binário é destinado à execução local com a mesma compilação e arquitetura; não é um formato de intercâmbio entre sistemas diferentes. O arquivo de dados fica fora do Git por meio do `.gitignore`.

Para iniciar com uma base vazia, feche a aplicação e apague `data/alunos.dat`.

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

## Regras de negócio

- Matrícula deve ser positiva e não pode se repetir.
- Nome e e-mail são obrigatórios; o e-mail passa por uma validação básica de formato.
- Cada nota deve ser um número finito entre 0 e 10.
- A média aritmética é calculada com duas notas.
- Média maior ou igual a 6,0 significa aprovado; abaixo disso, reprovado.
- O sistema aceita até 100 alunos.

## Escopo

Este é um projeto educacional de terminal. Não possui banco de dados, interface gráfica, autenticação, múltiplos usuários ou edição de cadastro. A persistência binária atende ao escopo local e não substitui um banco de dados para uso concorrente ou distribuído.

## Autor

**Luis Fillipe Backer Faria**  
Estudante de Sistemas de Informação — UniLaSalle RJ  
[GitHub](https://github.com/lfillipebf-ai) · [LinkedIn](https://www.linkedin.com/in/luis-fillipe-backer-faria-bb8101303/)
