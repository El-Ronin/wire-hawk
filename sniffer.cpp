#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    //Inicialización del subsistema de red en Windows
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "[-] Error al inicializar Winsock." << endl;
        return 1;
    }

    //Resolución de la interfaz de red local
    char hostname[256];
    if (gethostname(hostname, sizeof(hostname)) == SOCKET_ERROR) {
        cerr << "[-] Error al obtener hostname: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    struct hostent* phe = gethostbyname(hostname);
    if (phe == nullptr || phe->h_addr_list[0] == nullptr) {
        cerr << "[-] Error al resolver la IP local." << endl;
        WSACleanup();
        return 1;
    }

    struct in_addr local_ip;
    memcpy(&local_ip, phe->h_addr_list[0], sizeof(struct in_addr));
    cout << "[*] Interfaz activa detectada: " << inet_ntoa(local_ip) << endl;

    //Creación del Raw Socket para trafico IPv4
    SOCKET sock_raw = socket(AF_INET, SOCK_RAW, IPPROTO_IP);
    if (sock_raw == INVALID_SOCKET) {
        cerr << "[-] Error al crear socket. Requiere permisos de Administrador. Code: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    //Enlace a la interfaz local
    sockaddr_in local;
    local.sin_family = AF_INET;
    local.sin_port = htons(0);
    local.sin_addr = local_ip;

    if (bind(sock_raw, (sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cerr << "[-] Error en bind: " << WSAGetLastError() << endl;
        closesocket(sock_raw);
        WSACleanup();
        return 1;
    }

    //Activación de modo promiscuo (SIO_RCVALL)
    int optval = 1;
    DWORD bytesRet = 0;
    if (WSAIoctl(sock_raw, SIO_RCVALL, &optval, sizeof(optval), nullptr, 0, &bytesRet, nullptr, nullptr) == SOCKET_ERROR) {
        cerr << "[-] Error al activar modo promiscuo: " << WSAGetLastError() << endl;
        closesocket(sock_raw);
        WSACleanup();
        return 1;
    }

    char buffer[65536];
    cout << "[*] Socket activo. Esperando paquetes..." << endl;

    //Captura del paquete
    int bytes_recibidos = recvfrom(sock_raw, buffer, sizeof(buffer), 0, nullptr, nullptr);
    if (bytes_recibidos == SOCKET_ERROR) {
        cerr << "[-] Error en recepcion: " << WSAGetLastError() << endl;
    } else {
        cout << "[+] Paquete capturado: " << bytes_recibidos << " bytes." << endl;
    }

    //Limpieza de recursos
    closesocket(sock_raw);
    WSACleanup();
    return 0;
}