#!/usr/bin/env bash
# Compila todos los programas y compara la salida con los casos de prueba N.in / N.ans.
# Uso: bash tests/run-tests.sh   (desde la raíz del repositorio)
set -u
shopt -s nullglob

CXX="${CXX:-g++}"
CXXFLAGS="${CXXFLAGS:--std=c++17 -O2}"
BUILD="$(mktemp -d)"
compilados=0; pruebas=0; fallos=0

normaliza() { tr -d '\r' < "$1" | sed -e 's/[[:space:]]*$//' -e '/./,$!d' | sed -e :a -e '/^\n*$/{$d;N;ba' -e '}'; }

while IFS= read -r dir; do
  mains=(); resto=()
  for f in "$dir"/*.cpp; do
    if grep -qE '^[[:space:]]*int[[:space:]]+main[[:space:]]*\(' "$f"; then mains+=("$f"); else resto+=("$f"); fi
  done
  [ ${#mains[@]} -eq 0 ] && continue

  for m in "${mains[@]}"; do
    bin="$BUILD/$(echo "${m%.cpp}" | tr '/ ' '__')"
    if "$CXX" $CXXFLAGS "$m" "${resto[@]}" -I "$dir" -o "$bin" 2> "$bin.log"; then
      compilados=$((compilados + 1)); echo "OK      compila  $m"
    else
      fallos=$((fallos + 1)); echo "ERROR   compila  $m"; cat "$bin.log"; continue
    fi
    # Los casos N.in / N.ans solo se usan en carpetas con un único programa
    [ ${#mains[@]} -ne 1 ] && continue
    for ans in "$dir"/*.ans; do
      in="${ans%.ans}.in"; [ -f "$in" ] || continue
      pruebas=$((pruebas + 1))
      if diff <(timeout 20 "$bin" < "$in" 2>/dev/null | normaliza /dev/stdin) <(normaliza "$ans") > "$bin.diff"; then
        echo "OK      prueba   $in"
      else
        fallos=$((fallos + 1)); echo "ERROR   prueba   $in"; head -20 "$bin.diff"
      fi
    done
  done
done < <(find . -name '*.cpp' -not -path './.git/*' -exec dirname {} \; | sort -u)

rm -rf "$BUILD"
echo
echo "Programas compilados: $compilados · Pruebas: $pruebas · Fallos: $fallos"
[ "$fallos" -eq 0 ]
