#!/usr/bin/env bash

BASE="/tmp/sis133_ej12"
rm -rf "$BASE"

mkdir -p "$BASE/obj" "$BASE/source" "$BASE/CSS" \
         "$BASE/html" "$BASE/code" "$BASE/resource"

touch "$BASE/obj/program1.000" "$BASE/obj/main.oo"
touch "$BASE/source/main.c" "$BASE/source/generate.c" "$BASE/source/loads.c"
touch "$BASE/CSS/style.css"
touch "$BASE/html/index.html" "$BASE/html/dashboard.html" "$BASE/html/login.html"
touch "$BASE/code/process.cpp" "$BASE/code/bsp.java" "$BASE/code/clear.py"
touch "$BASE/resource/image1.png" "$BASE/resource/image2.jpeg" "$BASE/resource/image3.gif"
touch "$BASE/config.rc"

for grp in programacion desarrollo backend config disenio frontend codificacion configu; do
    getent group "$grp" >/dev/null || sudo groupadd "$grp" 2>/dev/null || true
done

for usr in jos123 kat3 vert4 lucck5 morX luck5 fros1 moxX; do
    id "$usr" >/dev/null 2>&1 || sudo useradd -M -s /sbin/nologin "$usr" 2>/dev/null || true
done

chmod 777 "$BASE/obj"
chmod 775 "$BASE/obj/program1.000"
chmod 764 "$BASE/obj/main.oo"
chmod 744 "$BASE/source"
chmod 772 "$BASE/source/main.c"
chmod 755 "$BASE/source/generate.c"
chmod 665 "$BASE/source/loads.c"
chmod 756 "$BASE/CSS"
chmod 534 "$BASE/CSS/style.css"

chmod 755 "$BASE/html"
chmod 666 "$BASE/html/index.html"
chmod 764 "$BASE/html/dashboard.html"
chmod 645 "$BASE/html/login.html"

chmod 556 "$BASE/code"
chmod 766 "$BASE/code/process.cpp"
chmod 766 "$BASE/code/bsp.java"
chmod 765 "$BASE/code/clear.py"

chmod 732 "$BASE/resource"
chmod 644 "$BASE/resource/image1.png"
chmod 567 "$BASE/resource/image2.jpeg"
chmod 644 "$BASE/resource/image3.gif"
chmod 724 "$BASE/config.rc"

sudo chown jos123:programacion "$BASE/obj" 2>/dev/null || true
sudo chown jos123:desarrollo "$BASE/obj/program1.000" 2>/dev/null || true
sudo chown kat3:backend "$BASE/obj/main.oo" 2>/dev/null || true
sudo chown vert4:backend "$BASE/source" 2>/dev/null || true
sudo chown lucck5:backend "$BASE/source/main.c" 2>/dev/null || true
sudo chown vert4:backend "$BASE/source/generate.c" 2>/dev/null || true
sudo chown morX:programacion "$BASE/source/loads.c" 2>/dev/null || true
sudo chown luck5:disenio "$BASE/CSS" 2>/dev/null || true
sudo chown jos123:disenio "$BASE/CSS/style.css" 2>/dev/null || true

sudo chown kat3:frontend "$BASE/html" "$BASE/html/index.html" 2>/dev/null || true
sudo chown luck5:frontend "$BASE/html/dashboard.html" 2>/dev/null || true
sudo chown vert4:frontend "$BASE/html/login.html" 2>/dev/null || true

sudo chown fros1:codificacion "$BASE/code" 2>/dev/null || true
sudo chown luck5:programacion "$BASE/code/process.cpp" 2>/dev/null || true
sudo chown jos123:programacion "$BASE/code/bsp.java" 2>/dev/null || true
sudo chown fros1:programacion "$BASE/code/clear.py" 2>/dev/null || true

sudo chown morx:disenio "$BASE/resource" 2>/dev/null || true
sudo chown fros1:programacion "$BASE/resource/image1.png" 2>/dev/null || true
sudo chown kat3:disenio "$BASE/resource/image2.jpeg" 2>/dev/null || true
sudo chown moxX:disenio "$BASE/resource/image3.gif" 2>/dev/null || true
sudo chown vert4:configu "$BASE/config.rc" 2>/dev/null || true

ls -laR "$BASE"
