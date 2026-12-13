Clay

Experimental OpenGL ES Graphics Backend

🇧🇷 Português

Sobre o projeto

Clay é um backend gráfico experimental desenvolvido em C++ com foco em EGL, OpenGL ES 3.2 e renderização acelerada por GPU em dispositivos Android ARM.

O objetivo é explorar uma implementação própria de infraestrutura gráfica, gerenciamento de recursos e pipeline de renderização.

O projeto também tem como objetivo futuro servir como base para um backend gráfico experimental para o Godot Engine 4.8.

Hardware de desenvolvimento

Componente| Especificação
GPU| PowerVR Rogue GE8322
API gráfica| OpenGL ES 3.2
Interface gráfica| EGL
Arquitetura| ARMv7 (32-bit)
Sistema operacional| Android 10

Compatibilidade: atualmente testado em dispositivos com GPU PowerVR Rogue GE8322. A compatibilidade com outras GPUs ainda não foi verificada.

Recursos implementados

- Inicialização EGL.
- Criação de contexto OpenGL ES.
- Suporte a VBO e EBO.
- Gerenciamento de buffers.
- Gerenciamento de texturas.
- Sistema experimental de shaders.
- Testes de pipeline gráfico.
- Experimentos de renderização 3D.

Tecnologias

- C++17
- CMake
- EGL
- OpenGL ES 3.2

Estrutura do projeto

Clay/
├── build/
├── gpu_backend/
├── include/
│   └── woodmetal/
├── src/
├── tests/
├── CMakeLists.txt
└── README.md

Compilação

Requisitos:

- CMake 3.18 ou superior.
- Compilador C++17.
- Ambiente de compilação compatível.

git clone https://github.com/cathub404-dev/Clay.git

cd Clay

cmake -S . -B build

cmake --build build

O CMake atual gera a biblioteca estática "woodmetal" e o executável de testes "woodmetal_test".

Objetivos futuros

- Expandir o backend gráfico.
- Melhorar o gerenciamento de recursos da GPU.
- Desenvolver mais funcionalidades de renderização.
- Ampliar os testes de compatibilidade.
- Explorar integração com o Godot Engine 4.8.

Status do desenvolvimento

Work in Progress 🚧

Clay ainda está em desenvolvimento experimental. APIs, funcionalidades e arquitetura podem mudar.

Contribuidores

Estamos procurando colaboradores voluntários!

São bem-vindas contribuições em:

- C e C++.
- Desenvolvimento gráfico.
- EGL e OpenGL ES.
- Testes e correção de bugs.
- Documentação.

Para participar, abra uma Issue ou envie um Pull Request.

Licença

Projeto experimental. Licença ainda a definir.

---

🇺🇸 English

About the project

Clay is an experimental graphics backend written in C++, focused on EGL, OpenGL ES 3.2, and GPU-accelerated rendering on Android ARM devices.

The goal is to explore a custom graphics infrastructure, resource management, and rendering pipeline.

The long-term objective is to explore Clay as the foundation for an experimental graphics backend for Godot Engine 4.8.

Development Hardware

Component| Specification
GPU| PowerVR Rogue GE8322
Graphics API| OpenGL ES 3.2
Graphics interface| EGL
Architecture| ARMv7 (32-bit)
Operating System| Android 10

Compatibility: currently tested on devices equipped with the PowerVR Rogue GE8322 GPU. Compatibility with other GPUs has not yet been verified.

Implemented Features

- EGL initialization.
- OpenGL ES context creation.
- VBO and EBO support.
- Buffer management.
- Texture management.
- Experimental shader system.
- Graphics pipeline tests.
- 3D rendering experiments.

Technologies

- C++17
- CMake
- EGL
- OpenGL ES 3.2

Project Structure

Clay/
├── build/
├── gpu_backend/
├── include/
│   └── woodmetal/
├── src/
├── tests/
├── CMakeLists.txt
└── README.md

Building

Requirements:

- CMake 3.18 or newer.
- C++17 compiler.
- Compatible build environment.

git clone https://github.com/cathub404-dev/Clay.git

cd Clay

cmake -S . -B build

cmake --build build

The current CMake configuration generates the "woodmetal" static library and the "woodmetal_test" executable.

Future Goals

- Expand the graphics backend.
- Improve GPU resource management.
- Develop additional rendering features.
- Expand hardware compatibility testing.
- Explore integration with Godot Engine 4.8.

Development Status

Work in Progress 🚧

Clay is still experimental. APIs, features, and architecture may change.

Contributors

We are looking for volunteer contributors!

Contributions are welcome in:

- C and C++.
- Graphics development.
- EGL and OpenGL ES.
- Testing and bug fixing.
- Documentation.

To contribute, open an Issue or submit a Pull Request.

License

Experimental project. License to be defined.

---

Links

- Repository: https://github.com/cathub404-dev/Clay
- Issues: https://github.com/cathub404-dev/Clay/issues
- Pull Requests: https://github.com/cathub404-dev/Clay/pulls

---

Clay — Building experimental graphics technology.

🇧🇷 
Clay — Desenvolvendo tecnologia gráfica experimental.
© 2026 cathub404-dev. All rights reserved.
