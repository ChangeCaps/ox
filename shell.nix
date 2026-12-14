{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  nativeBuildInputs = with pkgs; [
    pkg-config
    vulkan-headers
    vulkan-validation-layers
    vulkan-utility-libraries
    clang-tools
    clang
    gnumake
    bear
  ];

  buildInputs = with pkgs; [
    glfw
    vulkan-loader
  ];
}
