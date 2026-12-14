gcc -shared -fPIC -o libxfce4-mpris-plugin.so src/xfce4-mpris-plugin.c $(pkg-config --cflags --libs libxfce4panel-2.0 gtk+-3.0)
