// ServerTry.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "ServerTry.h"
#include <WinSock2.h>
#pragma comment(lib, "ws2_32.lib")
#include <WS2tcpip.h>
#include <stdio.h>
#pragma comment(linker, "/entry:wWinMainCRTStartup /subsystem:console") 
#define WM_ASYNC (WM_USER + 1) 

#define MAX_LOADSTRING 100

#define CLIENT 0
#define SERVER 1
#define NEWBI 2
#define SETTIME 3
#define RE 91

#include <list>
using namespace std;

SOCKET listenSocket;
int i = 0;

class Client
{
public:
	int number;
	float x;
	float y;
	float vspeed;
	float hspeed;
	int key_x;
	int shot;
	int hp;
	int key_y;
	int real_hp;
	int id ;
	int start_time;
	char name[20];
};

class SocketInfo
{
public:
	SOCKET socket;
	Client client;
	bool die = true;
};


list<SocketInfo*> linkSocket;
int start_time = -1;
#include <time.h>



// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_SERVERTRY, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_SERVERTRY));

	MSG msg;
	ZeroMemory(&msg, sizeof(msg));
	printf("127.0.0.1 서버 가동시작 \n");


	// 기본 메시지 루프입니다.
	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			static int t = 0;
			if (t != time(NULL))
			{
				t = time(NULL);

				if (start_time > 0)
				{
					start_time--;

					for (SocketInfo* s : linkSocket)
					{
						Client tmp_c;
						tmp_c.id = SETTIME;
						tmp_c.start_time = start_time;
						tmp_c.shot = 0;

						send(s->socket, (char*)& tmp_c, sizeof(tmp_c), 0);
					}

				}
			}

			
		}
	}

    return (int) msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_SERVERTRY));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_SERVERTRY);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      0, 0, 100,100, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	int size, option;
	WORD evnt, error;
	
    switch (message)
    {
	case WM_CREATE:
		WSADATA wsaData;
		option = 1;

		if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
		{

		}
		listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
		if (listenSocket == INVALID_SOCKET)
		{

		}
		setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, (char*)& option, sizeof(option));
		u_long on;
		on = 1;
		ioctlsocket(listenSocket, FIONBIO, &on);

		SOCKADDR_IN addr;
		memset(&addr, 0, sizeof(addr));
		addr.sin_family = PF_INET;
		addr.sin_addr.s_addr = INADDR_ANY;
		addr.sin_port = htons(3417);

		bind(listenSocket, (SOCKADDR*)& addr, sizeof(addr));
		listen(listenSocket, 5);

		WSAAsyncSelect(listenSocket, hWnd, WM_ASYNC, FD_ACCEPT);

		break;
	case WM_ASYNC:
		evnt = WSAGETSELECTEVENT(lParam);
		error = WSAGETSELECTERROR(lParam);

		switch (evnt)
		{
		case FD_ACCEPT:
			SOCKADDR_IN addr;
			size = sizeof(addr);

			SocketInfo* tmp_socket;
			tmp_socket = new SocketInfo;

			if (start_time > 0 || start_time == -1)
			{
				tmp_socket->die = false;
			}

			tmp_socket->socket = accept(listenSocket, (SOCKADDR*)& addr, &size);

			linkSocket.push_back(tmp_socket);

			printf("Clinet가 접속하였습니다.\n");

			//뉴비를 위해서 한번 쏴주기
			for (SocketInfo* s : linkSocket)
			{
				Client tmp_c;
				tmp_c.id = NEWBI;
				tmp_c.shot = 0;

				send(s->socket, (char*)& tmp_c, sizeof(tmp_c), 0);
				//printf("%s 에게 요청 \n", s->client.name);
			}

			//최초 게임 실행
			if (start_time == -1)
			if (linkSocket.size() == 2)
			{
				start_time = 10;

				for (SocketInfo* s : linkSocket)
				{
					Client tmp_c;
					tmp_c.id = SETTIME;
					tmp_c.shot = 0;
					
					tmp_c.start_time = start_time;

					send(s->socket, (char*)& tmp_c, sizeof(tmp_c), 0);
				}
			}
			
			

			
			WSAAsyncSelect(tmp_socket->socket, hWnd, WM_ASYNC, FD_READ | FD_CLOSE);
			break;
		case FD_READ:
			//for (SOCKET* s : linkSocket)
			//{
			//	i++;
			//	POINTS pt;
			//	recv(*s, (char*)& pt, sizeof(pt), 0);
			//	printf("\n클라이언트%d : %d , %d",i, pt.x, pt.y);
			//}

			SOCKET sock;
			sock = (SOCKET)wParam;

			Client c;

			int retval;
			retval = 0;
			retval = recv(sock, (char*)& c, sizeof(c), 0);

			if (c.id == RE)
			{
				if (linkSocket.size() != 1)
				{
					int alive = 0;
					for (SocketInfo* s : linkSocket)
					{
						if (s->die == false)
						{
							alive++;
						}
					}

					printf("RE: %d \n", alive);

					if (alive <= 1)
					{
						start_time = 10;

						for (SocketInfo* s : linkSocket)
						{
							Client tmp_c;
							tmp_c.id = SETTIME;
							tmp_c.shot = 0;

							tmp_c.start_time = start_time;

							send(s->socket, (char*)& tmp_c, sizeof(tmp_c), 0);
							s->die = false;
						}
					}
				}
				break;
			}

			

			//printf("asd : %d\n", retval);

			//if (retval == 0)
			//{// 우아한종료 
			//	exit(0);
			//	for (SocketInfo s : linkSocket)
			//	{
			//		if (s.socket == sock)
			//		{
			//			//delete(&s);
			//			linkSocket.remove(s);
			//			break;
			//		}
			//	}
			//	//closesocket
			//}
			//else if (retval == SOCKET_ERROR)
			//{
			//	exit(0);
			//	for (SocketInfo s : linkSocket)
			//	{
			//		if (s.socket == sock)
			//		{
			//			//delete(&s);
			//			linkSocket.remove(s);
			//			break;
			//		}
			//	}
			//}

			for (SocketInfo* s : linkSocket)
			{
				if (sock == s->socket)
				{
					/*char tmp[20];
					if (c.name[0] != -1)
					{
						for (int i = 0; i < 20; i++)
						{
							s->client.name[i] = c.name[i];
						}
					}*/
					s->client = c;

					if (c.real_hp == 0)
					{
						//printf("ANG\n");
						s->die = true;
					}

					break;
				}
			}

			if (c.name[0] != -1)
			{
				printf("%s \n",c.name);
			}

			for (SocketInfo* s : linkSocket)
			{
				send(s->socket, (char*)& c, sizeof(c), 0);
			}
			
			i++;
			//printf("Packet %duser , %d \n",c.number,i);



			//printf("\n클라이언트%d : %d , %d", c.number, (int)c.x, (int)c.y);

			//Player2::me->position = D3DXVECTOR2(pt.x, pt.y);
			break;
		case FD_CLOSE:
			//SOCKET closeSock = (SOCKET)
			for (SocketInfo* s : linkSocket)
			{
				if ((SOCKET)wParam == s->socket)
				{
					printf("%d 접속 끊김\n",s->client.number);

					for (SocketInfo* asd : linkSocket)
					{
						s->client.hp = -100;
						send(asd->socket, (char*)& s->client, sizeof(s->client), 0);
					}

					//delete(&s);
					linkSocket.remove(s);

					if (linkSocket.size() <= 1)
					{
						start_time = -1;
					}

					break;
				}
			}
			
			//closesocket(linkSocket);
			break;
		default:
			break;
		}
		break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 메뉴 선택을 구문 분석합니다:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
