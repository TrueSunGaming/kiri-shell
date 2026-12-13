qsb_flags := '--glsl "100 es,120,150" --hlsl 50 --msl 12'

export QML_IMPORT_PATH := justfile_directory() / "plugin/build" / "KiriPlugin"

default: build

build: shaders plugin

shaders:
    #!/usr/bin/env sh

    for src in {{ justfile_directory() }}/shaders/*.frag; do 
    	[ -f "$src" ] || continue
    	out="$src.qsb"
    	[ ! -f "$out" ] || [ "$src" -nt "$out" ] || continue
    	echo "Compiling $src..."
    	(qsb {{ qsb_flags }} -o "$out" "$src" && echo "Compiled $src") &
    done
    wait

plugin:
    cmake -S plugin -B plugin/build -G Ninja
    cmake --build plugin/build

run_built:
    #!/usr/bin/env sh

    qs -p {{ justfile_directory() }} &
    echo $! > /tmp/kiri-shell.pid

run: build run_built

kill:
    -killall quickshell
    -killall qs

restart: build kill run_built

cloc:
    cloc {{ justfile_directory() }} --exclude-dir=build,.cache,.vscode --exclude-lang=YAML,Markdown

reset_config: kill
    rm -rf ~/.config/kiri-shell
    just run_no_build

format:
    #!/usr/bin/env sh

    find . -type f -name "*.qml" -exec qmlformat -i {} + &
    find ./plugin -type f \( -name "*.cpp" -o -name "*.hpp" \) -exec clang-format -i {} + &
    wait