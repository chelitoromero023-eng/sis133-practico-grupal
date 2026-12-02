#!/usr/bin/env bash

echo "=== 1. Soporte de virtualizacion en CPU (vmx Intel / svm AMD) ==="
if grep -Eqi 'vmx|svm' /proc/cpuinfo; then
    echo "CPU soporta virtualizacion por hardware."
else
    echo "No se detecto soporte vmx/svm en /proc/cpuinfo."
fi

echo ""
echo "=== 2. Modulos KVM cargados ==="
lsmod | grep -i kvm || echo "Modulos KVM no cargados actualmente."

echo ""
echo "=== 3. Herramientas de virtualizacion disponibles ==="
for cmd in virsh qemu-system-x86_64 VBoxManage podman docker; do
    if command -v "$cmd" >/dev/null 2>&1; then
        echo "  [OK] $cmd disponible"
    else
        echo "  [--] $cmd no instalado"
    fi
done
