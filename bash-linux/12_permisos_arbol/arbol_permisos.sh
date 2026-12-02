#!/usr/bin/env bash
set -e

BASE="/tmp/arbol_permisos_sis133"
rm -rf "$BASE"

echo "=== 1. Creando arbol de directorios y archivos ==="
mkdir -p "$BASE/proyecto/src" "$BASE/proyecto/docs" "$BASE/proyecto/scripts"
echo "int main() { return 0; }" > "$BASE/proyecto/src/main.cpp"
echo "# Documentacion" > "$BASE/proyecto/docs/guia.md"
echo "#!/usr/bin/env bash" > "$BASE/proyecto/scripts/run.sh"
echo "dato secreto" > "$BASE/proyecto/docs/privado.txt"

echo ""
echo "=== 2. Aplicando permisos (chmod) ==="
# Carpetas: rwxr-xr-x (755)
chmod 755 "$BASE/proyecto" "$BASE/proyecto/src" "$BASE/proyecto/docs" "$BASE/proyecto/scripts"
# Archivos normales: rw-r--r-- (644)
chmod 644 "$BASE/proyecto/src/main.cpp" "$BASE/proyecto/docs/guia.md"
# Script ejecutable: rwxr-xr-x (755)
chmod 755 "$BASE/proyecto/scripts/run.sh"
# Archivo restringido al dueno: rw------- (600)
chmod 600 "$BASE/proyecto/docs/privado.txt"

echo ""
echo "=== 3. Mostrando estructura y permisos ==="
ls -laR "$BASE/proyecto"

rm -rf "$BASE"
