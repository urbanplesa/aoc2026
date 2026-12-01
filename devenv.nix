{ pkgs, ... }:

{
  languages.cplusplus.enable = true;   # gcc, g++, make + ccls language server

  packages = [ pkgs.cmake pkgs.gdb pkgs.clang-tools ];

  env.BUILD_DIR = "build";

  scripts = {
    build.exec = "cmake -B $BUILD_DIR -DCMAKE_BUILD_TYPE=Release && cmake --build $BUILD_DIR";
    run.exec = ''
      [ -n "$1" ] || { echo "usage: run <day>, e.g. run 01"; exit 1; }
      cmake --build "$BUILD_DIR"
      "$BUILD_DIR/src/day$1" "input/$1.txt"
    '';
  };
}
