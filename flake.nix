{
  description = "C++ recreation of Minecraft";

  inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }: let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
    in {
      packages.x86_64-linux.default = pkgs.stdenv.mkDerivation {
        pname = "Opencraft";
        version = "1.0.0";
  
        src = ./.;
  
        nativeBuildInputs = with pkgs; [
          cmake
          gcc
          gdb
          valgrind
        ];
  
        buildInputs = with pkgs; [
          glfw
          libGL
          glm
          xorg.libX11
          libnoise
          libGLU
          lz4
        ];
  
        buildPhase = ''
          cmake .
          make
        '';
  
        installPhase = ''
          mkdir -p $out/bin
          cp Opencraft $out/bin
          ls
        '';
      };
    };
}
