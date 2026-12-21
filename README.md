# Linux LLM Manager

Early development build of a native Qt Quick application for Linux and Wayland.

## Current capabilities

List Ollama models, pull and remove models, test a prompt with context, GPU layer and temperature controls, estimate installed model disk size, and show NVIDIA GPU and RAM information. All requests target 127.0.0.1.

## Requirements

Ollama running on 127.0.0.1:11434; optional nvidia-smi. Build dependencies: CMake, C++17, Qt 6 Core, Gui, Network, Qml, Quick, QuickControls2, DBus and Test, plus qt6-svg for the icon.

## Build and run

```sh
bin/test
./build/linux-llm-manager
cmake --install build --prefix "$HOME/.local"
```

Uninstall the local install by removing only paths listed in `build/install_manifest.txt` after reviewing them. The application can run from its build directory without installation.

## Keyboard

Ctrl+R refreshes; Ctrl+Q quits. Tab and Shift+Tab navigate controls.

## Troubleshooting

If the window does not open, check that Qt 6 Quick and a Wayland compositor are installed. Run `QT_QPA_PLATFORM=offscreen bin/test` to test without a display. The status line shows backend errors. For Omarchy actions, run `omarchy plugin --help`; for Ollama, check `ollama list`; for gaming, check the relevant tool directly.

## Current limits

AMD and Intel GPU details, GGUF import, llama.cpp server control, secure credentials, pull progress, endpoint configuration and coding-agent config export are pending.

## Security

The endpoint is fixed to loopback. No credentials are stored. Model pulls can consume substantial disk space.

## Development

See [Research](docs/RESEARCH.md), [Architecture](docs/ARCHITECTURE.md), [Roadmap](ROADMAP.md), [Progress](PROGRESS.md), [Bugs](BUGS.md), [Contributing](CONTRIBUTING.md) and [Security policy](SECURITY.md). License: MIT; Omarchy scaffold attribution is in LICENSE.
