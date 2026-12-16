{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  nativeBuildInputs = with pkgs; [
    pkg-config
    clang-tools
    clang
    gnumake
    shaderc
    bear

    vulkan-headers
    vulkan-validation-layers
    vulkan-utility-libraries
    glm
  ];

  buildInputs = with pkgs; [
    glfw
    vulkan-loader
  ];
}
