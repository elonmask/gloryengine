cd src
gcc -g main.c camera.c directional_light.c static_mesh.c object.c editor.c tinyfiledialogs.c outliner.c -L lib/ -lraylib -lopengl32 -lgdi32 -lwinmm -lole32 -lcomdlg32 -o build/main.exe