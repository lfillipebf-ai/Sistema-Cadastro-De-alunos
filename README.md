# Sistema de Cadastro de Alunos

Aplicacao de terminal em C para cadastrar e gerenciar alunos, calcular medias e persistir os registros em arquivo local. Projeto academico desenvolvido para demonstrar fundamentos de C, structs, vetores, modularizacao, validacao de entrada, manipulacao de arquivos e testes automatizados.

## Funcionalidades

- Cadastro de alunos com matricula, nome, email e duas notas.
- Listagem tabular com media e situacao (aprovado a partir de 6,0).
- Busca por matricula.
- Remocao com reorganizacao do vetor.
- Persistencia automatica ao sair e recuperacao ao iniciar.
- Limite explicito de 100 registros.
- Validacao de matricula positiva e unica, nome, email e notas entre 0 e 10.
- Protecao contra entradas numericas invalidas, valores nao finitos e linhas maiores que os campos.
- Gravacao em arquivo temporario e substituicao do arquivo final para reduzir o risco de perder dados durante a escrita.
- Deteccao de arquivo ausente, incompleto, corrompido, de versao desconhecida ou com registros invalidos.

## Tecnologias e conceitos

- C11 e GCC
- `struct`, vetores, ponteiros e funcoes
- Separacao entre interface de terminal (`main.c`) e regras/persistencia (`aluno.c`)
- Arquivos binarios (`fread` e `fwrite`) com assinatura e versao
- Makefile
- Testes automatizados com assert
- GitHub Actions, AddressSanitizer e UndefinedBehaviorSanitizer

## Requisitos

- GCC compativel com C11
- GNU Make

No Windows, instale uma distribuicao MinGW-w64 que inclua GCC e Make. No Ubuntu/Debian:

~~~bash
sudo apt update
sudo apt install build-essential
~~~

## Compilar e executar

Clone o repositorio:

~~~bash
git clone https://github.com/lfillipebf-ai/Sistema-Cadastro-De-alunos.git
cd Sistema-Cadastro-De-alunos
~~~

Compile:

~~~bash
make
~~~

Execute:

~~~bash
./sistema-cadastro
~~~

No Windows com MinGW, o executavel gerado sera `sistema-cadastro.exe`; execute-o pelo terminal com:

~~~powershell
.\sistema-cadastro.exe
~~~

Tambem e possivel compilar sem Make:

~~~bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 main.c aluno.c -o sistema-cadastro
~~~

## Testes

Execute todos os testes de unidade:

~~~bash
make test
~~~

Os testes cobrem calculo de media; matricula positiva e duplicidade; nome composto apenas por espacos; formato basico de email; notas fora do intervalo e valores nao finitos; busca e remocao; gravacao, leitura, arquivo inexistente e deteccao de arquivo corrompido.

A integracao continua compila com avisos tratados como erros, executa a suite de unidade e repete os testes com AddressSanitizer e UndefinedBehaviorSanitizer. Os testes end-to-end percorrem cadastro, listagem, busca, remocao, persistencia entre execucoes, entradas invalidas, notas nao finitas e campos preenchidos exatamente ate o limite permitido.

## Persistencia dos dados

Os registros sao armazenados em `data/alunos.dat`, criado automaticamente. O arquivo e binario e possui assinatura e numero de versao para detectar formatos desconhecidos ou corrompidos. Os dados sao escritos primeiro em um arquivo temporario e depois substituem o arquivo anterior.

O formato binario e destinado a execucao local com a mesma compilacao/arquitetura; nao e um formato de intercambio entre sistemas diferentes. O arquivo de dados fica fora do Git por meio do `.gitignore`.

Para iniciar com uma base vazia, feche a aplicacao e apague `data/alunos.dat`.

## Estrutura do projeto

~~~text
Sistema-Cadastro-De-alunos/
├── .github/workflows/ci.yml
├── data/
│   └── .gitkeep
├── tests/
│   └── test_aluno.c
├── aluno.c
├── aluno.h
├── main.c
├── Makefile
├── .gitignore
└── README.md
~~~

## Regras de negocio

- Matricula deve ser positiva e nao pode se repetir.
- Nome e email sao obrigatorios; o email passa por uma validacao basica de formato.
- Cada nota deve ser um numero finito entre 0 e 10.
- A media aritmetica e calculada com duas notas.
- Media maior ou igual a 6,0 significa aprovado; abaixo disso, reprovado.
- O sistema aceita ate 100 alunos.

## Escopo

Este e um projeto educacional de terminal. Nao possui banco de dados, interface grafica, autenticacao, multiplos usuarios ou edicao de cadastro. A persistencia binaria atende ao escopo local e nao substitui um banco de dados para uso concorrente ou distribuido.

## Autor

**Luis Fillipe Backer Faria**  
Estudante de Sistemas de Informacao — UniLaSalle RJ  
[GitHub](https://github.com/lfillipebf-ai) · [LinkedIn](https://www.linkedin.com/in/luis-fillipe-backer-faria-bb8101303/)