#include <iostream>
#include <string>
#include <winsock2.h>

using namespace std;
//windows上使用网络功能需要开始网络权限
#pragma comment(lib,"ws2_32.lib")

typedef DWORD(WINAPI* PTHREAD_START_ROUTINE)(LPVOID lpThreadParameter);
DWORD WINAPI thread_func(LPVOID lpThreadParameter)
{
	SOCKET client_socket = *(SOCKET*)lpThreadParameter;
	free(lpThreadParameter);
	while (1)
	{
		char buffer[1024] = { 0 };
		int ret = recv(client_socket, buffer, 1024, 0);
		if (ret <= 0)break;
		cout << client_socket <<": " << buffer << endl;

		send(client_socket, buffer, (int)strlen(buffer), 0);
	}
	cout<< client_socket << " 已断开连接" << endl;
	//6.关闭连接
	closesocket(client_socket);

	return 0;
}
int main()
{
	//1,创建socket套接字
	/*
	SOCKET socket
	(
		int af,			// 协议地址簇   IPV4/IPV6   AF_INET/AF_INET6
		int type,		// 套接字类型	流式协议/数据报协议   SOCK_STREAM/SOCK_DGRAM
		int protocol	// 保护协议 一般为0
	);
	*/

	WSADATA wsaData;
	WSAStartup(MAKEWORD(2, 2), &wsaData);

	SOCKET listen_socket = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_socket == INVALID_SOCKET)
	{
		cout << "创建socket失败,错误代码：" << GetLastError() << endl;
		return -1;
	}

	//2.给这个socket绑定一个端口号
	/*
	struct sockaddr_in
	{
		ADDRESS_FAMILY sin_family;	//协议地址簇
		USHORT sin_port;			//端口号
		IN_ADDR sin_addr;			//IP地址
		CHAR sin_zero[8];			//保留地址
	}
	*/

	struct sockaddr_in Local = { 0 };
	Local.sin_family = AF_INET;
	Local.sin_port = htons(8080);
	Local.sin_addr.s_addr = htonl(INADDR_ANY);					//一般写全零 表示全部接收

	/*
	bind
	(
		SOCKET s,
		const struct sockaddr * name,
		int namelen
	);

	struct sockaddr
	{
		ADDRESS_FAMILY sa_family;  //协议地址簇
		CHAR sa_data[14];
	}
	*/

	if (-1 == bind(listen_socket, (struct sockaddr*)&Local, sizeof(Local)))
	{
		cout << "绑定端口失败,错误代码：" << GetLastError() << endl;
		return -1;
	}

	//3.给这个socket开启监听属性
	/*
	listen
	(
		SOCKET s,
		int backlog
	);
	*/

	if (-1 == listen(listen_socket, 10))
	{
		cout << "开启监听失败,错误代码：" << GetLastError() << endl;
		return -1;
	}

	//4.等待客户端连接
	/*//返回的客户端socket才是跟客户端通信的socket
	SOCKET accept
	(
		SOCKET s,				//监听套接字
		struct sockaddr * addr, //客户端地址
		int * addrlen 			//客户端地址长度
	);
	*/
	while (1)
	{
		SOCKET client_socket = accept(listen_socket, NULL, NULL);
		if (INVALID_SOCKET == client_socket)
			continue;
		//5.开始通讯
		/*
		recv
		(
			SOCKET s,		 //客户端socket
			char FAR* buf,	 //接收数据存到哪里
			int len,		 //接受的长度
			int flags		 //0
		);
		*/

		cout << "新客户端链接,Socket:"<< client_socket << endl;

		SOCKET* sockfd = (SOCKET*)malloc(sizeof(SOCKET));
		*sockfd = client_socket;

		//创建线程
		CreateThread(NULL, 0, thread_func, sockfd, 0, NULL);
	}

	
	return 0;
}