# Linux Printer Manager

GTK4 + CUPS Linux printer-management prototype.

## Architecture

GTK4 UI -> Application Core -> Managers -> Infrastructure
                                   -> CUPS / IPP / SNMP / USB / Package Manager

Privileged operations:
UI -> Privilege Client -> D-Bus -> Polkit -> Privileged Service

## Build

Ubuntu 24.04:
```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build pkg-config libgtk-4-dev libcups2-dev
cmake --preset debug
cmake --build --preset debug
./build/debug/src/printer-manager
```

This package is a source-code skeleton following the project "整体目录结构".
Core printer discovery through CUPS is implemented; other modules are structured
and ready for incremental implementation.
