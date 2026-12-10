#!/usr/bin/env bash
set -euo pipefail

APP="$(realpath "$1")"
TEMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TEMP_DIR"' EXIT
cd "$TEMP_DIR"
mkdir -p data

OUTPUT="$(
  printf '1\n1001\nAna Silva\nana@example.com\n8\n9\n2\n3\n1001\n4\n1001\n2\n0\n' |
    "$APP"
)"
grep -q "Aluno cadastrado" <<<"$OUTPUT"
grep -q "APROVADO" <<<"$OUTPUT"
grep -q "Aluno encontrado" <<<"$OUTPUT"
grep -q "Aluno removido com sucesso" <<<"$OUTPUT"
grep -q "ALUNOS CADASTRADOS: 0" <<<"$OUTPUT"
test -f data/alunos.dat

printf '1\n2002\nBruno Lima\nbruno@example.com\n5\n6\n0\n' | "$APP" >/dev/null
OUTPUT="$(printf '2\n0\n' | "$APP")"
grep -q "1 aluno(s) carregado(s)" <<<"$OUTPUT"
grep -q "Bruno Lima" <<<"$OUTPUT"

OUTPUT="$(printf '1\n-1\nNome Invalido\ninvalido@example.com\n8\n8\n0\n' | "$APP")"
grep -q "Cadastro nao realizado" <<<"$OUTPUT"

OUTPUT="$(printf '1\n2002\nDuplicado\nduplicado@example.com\n8\n8\n0\n' | "$APP")"
grep -q "Ja existe um aluno com essa matricula" <<<"$OUTPUT"

OUTPUT="$(printf '9\nabc\n0\n' | "$APP")"
grep -q "Opcao invalida" <<<"$OUTPUT"
grep -q "Digite um numero inteiro valido" <<<"$OUTPUT"

MAX_NAME="$(printf '%59s' '' | tr ' ' 'A')"
MAX_EMAIL="$(printf '%87s' '' | tr ' ' 'a')@example.com"
[[ ${#MAX_NAME} -eq 59 ]]
[[ ${#MAX_EMAIL} -eq 99 ]]
OUTPUT="$(printf '1\n3003\n%s\n%s\n10\n10\n0\n' "$MAX_NAME" "$MAX_EMAIL" | "$APP")"
grep -q "Aluno cadastrado" <<<"$OUTPUT"

LONG_NAME="$(printf '%60s' '' | tr ' ' 'B')"
OUTPUT="$(printf '1\n3004\n%s\n0\n' "$LONG_NAME" | "$APP")"
grep -q "Entrada muito longa" <<<"$OUTPUT"
if grep -q "Aluno cadastrado" <<<"$OUTPUT"; then
  echo "Campo acima do limite foi aceito indevidamente."
  exit 1
fi

OUTPUT="$(printf '1\n3005\nAluno Nan\nnan@example.com\nnan\n0\n' | "$APP")"
grep -q "Digite uma nota valida" <<<"$OUTPUT"

echo "Testes end-to-end da aplicacao passaram."
