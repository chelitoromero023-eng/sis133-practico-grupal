#!/usr/bin/env bash

echo "=== Red y Almacenamiento de Virtualizacion ==="

if command -v virsh >/dev/null 2>&1; then
    echo "--- Redes virtuales (libvirt) ---"
    virsh net-list --all 2>/dev/null || echo "Sin acceso a red libvirt o servicio inactivo."
    echo ""
    echo "--- Pools de almacenamiento (libvirt) ---"
    virsh pool-list --all 2>/dev/null || echo "Sin acceso a pools libvirt o servicio inactivo."
else
    echo "--- Interfaces de red actuales ---"
    ip -br addr
    echo ""
    echo "--- Espacio en disco disponible ---"
    df -h / /var/lib/libvirt/images 2>/dev/null || df -h /
fi
