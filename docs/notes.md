# Bitácora de Desarrollo - Wire-Hawk

## Sprint 1: Inicialización de Raw Sockets en Windows
- **Diferencias de plataforma:** A diferencia de Linux (donde los sockets se gestionan como descriptores de archivo estándar con librerías POSIX), en Windows es obligatorio inicializar el subsistema mediante `WSAStartup` y enlazar la biblioteca `ws2_32.lib`.
- **Modo Promiscuo (`SIO_RCVALL`):** 
  - Requiere privilegios de Administrador.
  - Windows no permite asociar `SIO_RCVALL` a `INADDR_ANY`. Es indispensable resolver la IP local de la interfaz activa antes de ejecutar `bind()`.
- **Captura:** Se capturan paquetes crudos directamente en un búfer contiguo de memoria (`char buffer[65536]`).