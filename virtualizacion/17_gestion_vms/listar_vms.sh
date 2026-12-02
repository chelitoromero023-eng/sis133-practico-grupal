#!/usr/bin/env bash

echo "=== Gestion de Maquinas Virtuales ==="

if command -v virsh >/dev/null 2>&1; then
    echo "--- libvirt / KVM (virsh) ---"
    virsh list --all 2>/dev/null || echo "Ejecuta con sudo o inicia libvirtd si el servicio esta detenido."
elif command -v VBoxManage >/dev/null 2>&1; then
    echo "--- VirtualBox (VBoxManage) ---"
    VBoxManage list vms
    echo "VMs encendidas:"
    VBoxManage list runningvms
else
    echo "No se encontro virsh ni VBoxManage instalados."
    echo "Para instalar KVM/libvirt en Fedora: sudo dnf install -y @virtualization"
fi
