#!/usr/bin/env bash
set -u

SRC_DIR="$(pwd)"
TMPDIR="$(mktemp -d)"
trap 'rm -rf "$TMPDIR"' EXIT

BIN="$TMPDIR/mainSubst"
FAILS=0

echo "Compilando mainSubst..."
if ! gcc -ansi -pedantic -Wall -Wextra "$SRC_DIR/mainSubst.c" "$SRC_DIR/enrere.c" -o "$BIN"; then
    echo "[FAIL] Error de compilacion"
    exit 1
fi

run_ok_case() {
    local name="$1"
    local input="$2"
    local expected="$3"
    local work="$TMPDIR/case_$RANDOM"
    mkdir -p "$work"
    printf '%s\n' "$input" > "$work/dim.dad"

    (cd "$work" && "$BIN" > "$work/stdout.txt" 2>&1)
    local rc=$?

    if [ "$rc" -ne 0 ]; then
        echo "[FAIL] $name (exit=$rc)"
        cat "$work/stdout.txt"
        FAILS=$((FAILS + 1))
        return
    fi

    if [ ! -f "$work/dim.out" ]; then
        echo "[FAIL] $name (no se genero dim.out)"
        FAILS=$((FAILS + 1))
        return
    fi

    local got
    got="$(cat "$work/dim.out")"
    if [ "$got" = "$expected" ]; then
        echo "[PASS] $name"
    else
        echo "[FAIL] $name"
        echo "  esperado: $(printf '%q' "$expected")"
        echo "  obtenido: $(printf '%q' "$got")"
        FAILS=$((FAILS + 1))
    fi
}

run_err_case() {
    local name="$1"
    local input="$2"
    local create_file="$3"
    local expected_substr="$4"
    local work="$TMPDIR/err_$RANDOM"
    mkdir -p "$work"

    if [ "$create_file" = "yes" ]; then
        printf '%s\n' "$input" > "$work/dim.dad"
    fi

    (cd "$work" && "$BIN" > "$work/stdout.txt" 2>&1)
    local rc=$?

    if [ "$rc" -ge 128 ]; then
        echo "[FAIL] $name (crash/senal, exit=$rc)"
        FAILS=$((FAILS + 1))
    elif [ "$rc" -eq 0 ]; then
        echo "[FAIL] $name (se esperaba error, pero exit=0)"
        FAILS=$((FAILS + 1))
    elif [ -n "$expected_substr" ] && ! grep -qF "$expected_substr" "$work/stdout.txt"; then
        echo "[FAIL] $name (exit=$rc, falta mensaje '$expected_substr')"
        cat "$work/stdout.txt"
        FAILS=$((FAILS + 1))
    else
        echo "[PASS] $name"
    fi
}

# 1. Caso original dim.dad (solucion real del sistema)
DIM_DAD_IN='6
9 8 4.3 3 -5 7
0 5 -9 8 2.4 3.5556
0 0 7 5 1 1
0 0 0 -49.8 7 9
0 0 0 0 6.5 8
0 0 0 0 0 -2

-4 5 9 8 0 1'
DIM_DAD_EXP="$(printf 'Vector solució:\nx = -3.716505, 3.819503, 1.386734, -0.164504, 0.615385, -0.500000')"
run_ok_case "dim.dad original (n=6)" "$DIM_DAD_IN" "$DIM_DAD_EXP"

# 2. Caso n=1
run_ok_case "n=1" $'1\n4\n\n10' "$(printf 'Vector solució:\nx = 2.500000')"

# 3. Caso n=2
run_ok_case "n=2" $'2\n2 3\n0 4\n\n13 8' "$(printf 'Vector solució:\nx = 3.500000, 2.000000')"

# 4. Caso n=3
run_ok_case "n=3" $'3\n2 -1 3\n0 4 -2\n0 0 5\n\n13 -14 15' "$(printf 'Vector solució:\nx = 1.000000, -2.000000, 3.000000')"

# 5. Matriz no triangular superior
run_err_case "matriz no triangular superior" $'2\n2 3\n0.001 4\n\n13 8' "yes" "La matriu no és triangular superior"

# 6. Fichero truncado / incompleto
run_err_case "dim.dad incompleto" $'3\n1 2' "yes" ""

# 7. Dimension invalida n=0 (fallara si no se valida n <= 0)
run_err_case "dimension n=0" $'0' "yes" ""

# 8. Fichero dim.dad inexistente (fallara con SIGSEGV si falta comprobar NULL)
run_err_case "dim.dad inexistente" "" "no" ""

echo ""
echo "Total fallos: $FAILS"
exit $((FAILS > 0 ? 1 : 0))