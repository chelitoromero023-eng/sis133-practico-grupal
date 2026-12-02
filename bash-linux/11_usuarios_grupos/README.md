# Ejercicio 11: Administración de Usuarios y Grupos en Linux

## Conceptos clave
* **Grupo (`groupadd` / `getent group`):** agrupa cuentas para gestionar permisos compartidos.
* **Usuario (`useradd` / `usermod` / `id`):** cuenta del sistema con su UID, GID principal y grupos secundarios.

## Uso y limpieza
1. Ejecutar `./gestion_usuarios.sh` para crear y verificar el grupo `sis133_devs` y los usuarios `dev_alpha` y `dev_beta`.
2. Para limpiar usuarios y grupo de prueba después de la captura:
   ```bash
   sudo userdel -r dev_alpha dev_beta
   sudo groupdel sis133_devs
cd ~/sis133-practico-grupal

cat << 'EOF' > bash-linux/11_usuarios_grupos/README.md
# Ejercicio 11: Administracion de Usuarios y Grupos en Linux

## Conceptos clave
- Grupo (groupadd / getent group): agrupa cuentas para gestionar permisos compartidos.
- Usuario (useradd / usermod / id): cuenta del sistema con su UID, GID principal y grupos secundarios.

## Uso y limpieza
1. Ejecutar ./gestion_usuarios.sh para crear y verificar el grupo sis133_devs y los usuarios dev_alpha y dev_beta.
2. Para limpiar usuarios y grupo de prueba despues de la captura:
   sudo userdel -r dev_alpha dev_beta
   sudo groupdel sis133_devs
