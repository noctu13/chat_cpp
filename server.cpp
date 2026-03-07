#pragma comment(lib, "ws2_32.lib")
#pragma warning(disable: 4996)                          // для исправления ошибки с inet_addr
 
#define _WINSOCK_DEPRECATED_NO_WARNINGS                 // для избежания ошибок
 
#include <winsock2.h>
#include <iostream>
#include <string>
#include <vector>
 
 
SOCKET Connections[100];                                //  массив для хранения подключений
int Counter = 0;                                        //  индекс подключений
vector <string> loginvec;
 
enum Packet {
    P_ChatMessageAll,
};
 
bool ProcessPacket(int index, Packet packettype) {
    switch (packettype) {
    case P_ChatMessageAll:
    {
        int msg_size;                                   //  переменная для записи размера строки
        recv(Connections[index], (char*)&msg_size, sizeof(int), NULL);
        char* msg = new char[msg_size + 1];
        msg[msg_size] = '\0';
        recv(Connections[index], msg, msg_size, NULL);
        for (int i = 0; i < Counter; i++) {             // отправка сообщений всем клиентам, кроме того, кто написал
            if (i == index) {
                continue;
            }
 
            Packet msgtype = P_ChatMessageAll;
            send(Connections[i], (char*)&msgtype, sizeof(Packet), NULL);    // отправка типа пакета
            send(Connections[i], (char*)&msg_size, sizeof(int), NULL);      // оптравка размера сообщения
            send(Connections[i], msg, msg_size, NULL);                      // отправка сообщения
        }
        delete[] msg;
        break;
    }
    default:
        std::cout << "Unrecognized packet: " << packettype << std::endl;
        break;
    }
 
    return true;
}
 
void ClientHandler(int index) {                             // функция для приема пакетов и вызова ProcessPacket
    Packet packettype;
    while (true) {
        recv(Connections[index], (char*)&packettype, sizeof(Packet), NULL);     // прием пакета и запись в переменную
 
        if (!ProcessPacket(index, packettype)) {
            break;
        }
    }
    closesocket(Connections[index]);
}
 
int main(int argc, char* argv[]) {
    WSAData wsaData;                                        //  создание структуры
    WORD DLLVersion = MAKEWORD(2, 1);                       //  запрос версии библиотеки
    if (WSAStartup(DLLVersion, &wsaData) != 0) {            //  загрузка библиотеки
        std::cout << "Error load DLLVersion" << std::endl;
        exit(1);
    }
 
    SOCKADDR_IN addr;                                       // заполнениеинформации о сокете
    ZeroMemory(&addr, sizeof(addr));
    int sizeofaddr = sizeof(addr);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(1111);
    addr.sin_family = AF_INET;
 
    SOCKET sListen = socket(AF_INET, SOCK_STREAM, NULL);    //  создание слушающего сокета
    bind(sListen, (SOCKADDR*)&addr, sizeof(addr));          //  привязка адреса сокету
    listen(sListen, SOMAXCONN);                             //  прослушивание порта
 
    SOCKET newConnection;                                   // объявление нового сокета, для удержания соединения
    for (int i = 0; i < 100; i++) {
        newConnection = accept(sListen, (SOCKADDR*)&addr, &sizeofaddr);
 
        if (newConnection == 0) {
            std::cout << "Error new сonnection!";
        }
        else {
            std::cout << "Client Connected!" << std::endl;
            int login_size;
            string login;
            
            recv(newConnection, (char*)&login_size, sizeof(int), NULL); 
            recv(newConnection, login, login_size, NULL);
            loginvec.push_back();

            std::string msg = "###SERVER MASSAGE###: You connected to server!";
            int msg_size = msg.size();                                      // переменная для хранения размера строки
            Packet msgtype = P_ChatMessageAll;
            send(newConnection, (char*)&msgtype, sizeof(Packet), NULL);     // отправка пакета клиенту
            send(newConnection, (char*)&msg_size, sizeof(int), NULL);       // отправка размера строки
            send(newConnection, msg.c_str(), msg_size, NULL);               // отправка строки
 
            Connections[i] = newConnection;                                 //  записываем соединение в массив
            Counter++;
            CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)ClientHandler, (LPVOID)(i), NULL, NULL);   //  для работы 2 потоков
        }
    }
 
 
    system("pause");
    return 0;
}