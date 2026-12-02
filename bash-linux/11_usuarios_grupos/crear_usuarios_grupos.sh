#!/usr/bin/env bash
set -e

GRUPOS=("dev" "design" "IA")
USUARIOS=("roberto" "jose9" "maria12" "juanx" "arkan1" "hopeX" "julia20" "s4m" "gricia")

for g in "${GRUPOS[@]}"; do
    if ! getent group "$g" >/dev/null; then
        sudo groupadd "$g"
        echo "Grupo creado: $g"
    else
        echo "Grupo ya existe: $g"
    fi
done

for u in "${USUARIOS[@]}"; do
    if ! id "$u" >/dev/null 2>&1; then
        sudo useradd -m -s /bin/bash "$u"
        echo "Usuario creado: $u"
    else
        echo "Usuario ya existe: $u"
    fi
done

sudo usermod -aG dev juanx,maria12
sudo usermod -aG design roberto,jose9,arkan1,hopeX
sudo usermod -aG IA hopeX,julia20,s4m,gricia,roberto

echo "Verificacion:"
getent group dev design IA
