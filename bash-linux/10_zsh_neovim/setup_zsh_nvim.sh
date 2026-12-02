#!/usr/bin/env bash
set -e

echo "=== Verificando entorno Zsh y Neovim en Fedora ==="
command -v zsh && zsh --version || echo "Zsh no instalado"
command -v nvim && nvim --version | head -n 2 || echo "Neovim no instalado"

echo ""
echo "=== Instalando paquetes base (si faltan) ==="
sudo dnf install -y zsh neovim git curl unzip

echo ""
echo "=== Verificando Oh My Zsh y Powerlevel10k ==="
if [ ! -d "$HOME/.oh-my-zsh" ]; then
    echo "Puedes instalar Oh My Zsh con:"
    echo '  sh -c "$(curl -fsSL https://raw.githubusercontent.com/ohmyzsh/ohmyzsh/master/tools/install.sh)"'
else
    echo "Oh My Zsh detectado en ~/.oh-my-zsh"
fi

P10K_DIR="${ZSH_CUSTOM:-$HOME/.oh-my-zsh/custom}/themes/powerlevel10k"
if [ ! -d "$P10K_DIR" ]; then
    echo "Puedes instalar Powerlevel10k con:"
    echo "  git clone --depth=1 https://github.com/romkatv/powerlevel10k.git \"$P10K_DIR\""
else
    echo "Powerlevel10k detectado en $P10K_DIR"
fi

echo ""
echo "=== Configuracion basica de Neovim (~/.config/nvim/init.lua) ==="
mkdir -p "$HOME/.config/nvim"
if [ ! -f "$HOME/.config/nvim/init.lua" ]; then
    cat << 'NVIMEOF' > "$HOME/.config/nvim/init.lua"
vim.opt.number = true
vim.opt.relativenumber = true
vim.opt.tabstop = 4
vim.opt.shiftwidth = 4
vim.opt.expandtab = true
vim.opt.termguicolors = true
NVIMEOF
    echo "Creado ~/.config/nvim/init.lua"
else
    echo "~/.config/nvim/init.lua ya existe"
fi

echo ""
echo "Listo. Para cambiar tu shell por defecto a Zsh: chsh -s \$(which zsh)"
