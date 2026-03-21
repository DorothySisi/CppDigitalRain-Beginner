#include <iostream>
#include <string>
#include <WinSock2.h>
using namespace std;
#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    //1.创建socket套接字
    SOCKET client_Socket = socket(AF_INET, SOCK_STREAM, 0);
    if (INVALID_SOCKET == client_Socket)
    {
        cout << "创建socket失败,错误代码："<< GetLastError() << endl;
        return -1;
    }

    //2.连接服务器
    struct sockaddr_in target;
    target.sin_family = AF_INET;
    target.sin_port = htons(8080);
    target.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (-1 == connect(client_Socket, (struct sockaddr*)&target, sizeof(target)))
    {
        cout << "连接服务器失败,错误代码：" << GetLastError() << endl;
        closesocket(client_Socket);
        return -1;
    }

    //3.开始通讯
    while (1)
    {
        char sbuffer[1024] = { 0 };
        cout << "请输入:" << endl;
        cin >> sbuffer;

        send(client_Socket, sbuffer, strlen(sbuffer), 0);

        char rbuffer[1024] = { 0 };
        int ret = recv(client_Socket, rbuffer, sizeof(rbuffer), 0);
        if (ret <= 0)
        {
            cout << "服务器断开连接" << endl;
        }
        cout << rbuffer << endl;
    }
    //4.关闭连接
    closesocket(client_Socket);
}