# Architecture

Linux LLM Manager is a single C++17/Qt Quick executable. `Backend` owns I/O and exposes state to QML. `Main.qml` owns layout and confirmation. The shared Omarchy scaffold supplies theme and translation support. CMake builds the executable and a Qt Test target. There is no privileged helper or background service.

Current external boundary: Ollama running on 127.0.0.1:11434; optional nvidia-smi. UI actions call only documented local commands or loopback APIs. See SECURITY.md before expanding this boundary.
