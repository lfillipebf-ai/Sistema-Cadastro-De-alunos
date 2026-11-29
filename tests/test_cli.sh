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

echo "Teste de fluxo completo da aplicacao passou."
