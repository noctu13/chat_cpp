#pragma comment(lib, "ws2_32.lib")
#pragma warning(disable: 4996)                              // для исправления ошибки с inet_addr
 
#define _WINSOCK_DEPRECATED_NO_WARNINGS                     // для избежания ошибок
 
#include <winsock2.h>
#include <iostream>
#include <string>
#include "user.h"
 
SOCKET Connection;                                              // создание нового сокета, для присоединения к серверу
 
enum Packet {
    P_ChatMessage,                                              // тип пакета
};
 
bool ProcessPacket(Packet packettype) {                         // функция для отбработки приходящих пакетов
    switch (packettype) {
    case P_ChatMessage:
    {
        int msg_size;                                           // переменная для хранения размера строки
        recv(Connection, (char*)&msg_size, sizeof(int), NULL);  //  прием сообщения от сервера
        char* msg = new char[msg_size + 1];                     // дин. массив для принятия сообщений
        msg[msg_size] = '\0';
        recv(Connection, msg, msg_size, NULL);
        std::cout << msg << std::endl;
        delete[] msg;
        break;
    }
    default:
        std::cout << "Unrecognized packet: " << packettype << std::endl;
        break;
    }
 
    return true;
}
 
void ClientHandler() {                                                  //  функция для принятия типа пакета
    Packet packettype;
    while (true) {
        recv(Connection, (char*)&packettype, sizeof(Packet), NULL);     //  прием пакета и запись его в переменную  
 
        if (!ProcessPacket(packettype)) {                               //  передача пакета в функцию
            break;
        }
    }
    closesocket(Connection);
}
 
int main(int argc, char* argv[]) {
    
    std::cout << "Hello, Client! Go to registration!" << std::endl;
    User UserOne;
    std::string login, password;
    std::cout << "Enter you Login:" << std::endl;
    std::cin >> login;
    int login_size = login.size();
    std::cout << "Enter you Password:" << std::endl;
    std::cin >> password;
    UserOne.UserRegistration(login,password);
 
    WSAData wsaData;
    WORD DLLVersion = MAKEWORD(2, 1);
    if (WSAStartup(DLLVersion, &wsaData) != 0) {
        std::cout << "Error" << std::endl;
        exit(1);
    }
 
    SOCKADDR_IN addr;
    ZeroMemory(&addr, sizeof(addr));
    int sizeofaddr = sizeof(addr);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(1111);
    addr.sin_family = AF_INET;
 
    Connection = socket(AF_INET, SOCK_STREAM, NULL);
    if (connect(Connection, (SOCKADDR*)&addr, sizeof(addr)) != 0) {             //  коннектимся к серверу
        std::cout << "Error: failed connect to server." << std::endl;
        return 1;
    }
    std::cout << "Connected to server!" << std::endl;

    send(Connection, (char*)&login_size, sizeof(int), NULL);
    send(Connection, login.c_str(), login_size, NULL);
 
    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)ClientHandler, NULL, NULL, NULL);
 
    std::string msg1;
    while (true) {                                                              // цикл написания и отправки сообщений
        std::getline(std::cin, msg1);
        int msg_size = msg1.size();                                             // размер строки
        Packet packettype = P_ChatMessage;                                      // создание пакета
        send(Connection, (char*)&packettype, sizeof(Packet), NULL);             // посылаем пакет серверу
        send(Connection, (char*)&msg_size, sizeof(int), NULL);                  // посылаем серверу размер строки
        send(Connection, msg1.c_str(), msg_size, NULL);                         // посылаем строку
    }
 
    system("pause");
    return 0;
}