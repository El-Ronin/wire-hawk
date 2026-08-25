# Wire-Hawk

Herramienta ligera de captura y análisis de paquetes de red en tiempo real construida en C++ (motor de captura a bajo nivel) y Python (análisis y visualización).

## Características Actuales
- Inicialización de **Raw Sockets** sobre Windows (Winsock2).
- Detección dinámica de la interfaz de red local.
- Habilitación de modo promiscuo (`SIO_RCVALL`) para intercepción de tráfico IPv4.
- Captura de tramas crudas en memoria.

## Requisitos
- Windows 10/11
- Compilador GCC / MinGW (`g++`)
- Permisos de Administrador (requeridos para sockets crudos)

## Compilación y Ejecución

Compilar con soporte para la librería de sockets de Windows (`ws2_32`):

```bash
g++ sniffer.cpp -o sniffer.exe -lws2_32