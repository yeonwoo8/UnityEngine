// Editor_Window.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "Editor_Window.h"
// 경로 추가
#include "..\\UnityEngine_SOURCE\Application.h"
#include "..\\UnityEngine_Window\unLoadScene.h"

//#pragma comment (lib, "..\\x64\\Debug\\UnityEngine_Window.lib")

un::Application application;

ULONG_PTR gpToken;
Gdiplus::GdiplusStartupInput gpsi;

#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int); 
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,  // 프로그램의 인스턴스 핸들
                     _In_opt_ HINSTANCE hPrevInstance,// 바로 앞에 실행된 현재 프로그램의 인스턴스 핸들, 없을 경우에는 NULL
                               // 지금은 신경 쓰지 않아도 되는 값
                     _In_ LPWSTR    lpCmdLine, // 명령행으로 입력된 프로그램 인수 (거의 안 씀)
                     _In_ int       nCmdShow) // 프로그램이 실행될 형태, 보통 모양 정보통이 전달된다.

{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_EDITORWINDOW, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance); // ★


    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_EDITORWINDOW));

    MSG msg;
    
    while (true)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                break;
            }

            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            application.Run();
        }
    }

    Gdiplus::GdiplusShutdown(gpToken);


    return (int) msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//  나는 이렇게 구성되었다. 램에다가 등록
ATOM MyRegisterClass(HINSTANCE hInstance)
{

    WNDCLASSEXW wcex;
    //윈도우 설정
    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc; // 함수 포인터 안에 주소를 저장함->메시지큐에서 하나씩 빠질때 실행됨
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_EDITORWINDOW));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_EDITORWINDOW);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
    // IconSm -> 마우스 화살표 이미지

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
   
   const UINT width = 1600;
   const UINT height = 900;

   // szWindowClass를 참조하여 Editor~라는 이름의 정보를 기반으로 윈도우 만들고 핸들 반환
   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, 1600, 900, nullptr, nullptr, hInstance, nullptr);

   application.Initialize(hWnd, width,height);

   // 핸들은 포인터이기 때문에 주소가 넘어간 것이 됨.

   if (!hWnd)
   {
      return FALSE;
   }

   // 메모리에 만든 것을 화면에 보여주기
   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);


   // GDI+ 초기화 (이미지 로드 전에 반드시 필요)
   Gdiplus::GdiplusStartup(&gpToken, &gpsi, NULL);

   // LoadScene 
   un::LoadScenes();

   return TRUE;
}
// WndClass 정의 -> CreateWindow -> ShowWindow -> 메시지 루프
//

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
    // 매 프레임 마다 실행
    switch (message)
    {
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
        // DC에 관해 알아야함
        // 
        // DC : 화면에 출력에 필요한 모든 정보를 가지는 데이터 구조체 이며
        // GDI 모듈에 의해서 관리된다.
        // 어떤 폰트를 사용할 것인가? 어떤 선의 굵기를 정해줄건가 어떤 색상으로 그려줄껀가
        // 화면 출력에 필요한 모든 경우는 WINAPI에서는 DC를 통해서 작업을 진행할 수 있다.
        // 
        // 핸들선언->GDI 오브젝트 만듦(CreatePen..) -> DC에 선택하되 이전 핸들 저장 반드시 필요 -> 사용 -> 선택 해제 -> 삭제
        // 
        // 
        // 
        // 
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            // ★ 매개변수로 hdc가 들어가는 이유는 여러 윈도우가 존재할 수 있기 때문에 특정 윈도우를 지정해줘야하기 때문이다.
            // 왼쪽 위가 (0,0)이고 오른쪽 밑이 윈도우 크기임을 고려하여
            // 점 두 개면 사각형 하나 그릴 수 있다.
            

            /*
            HBRUSH brush = CreateSolidBrush(RGB(255, 0, 255));

            // 기본 흰색배경에 검은선을 custom으로 변경하겠다는 의미
            // 분홍 브러쉬 DC에 선택 그리고 흰색 브러쉬 반환값 반환
            HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

            Rectangle(hdc, 100, 100, 200, 200);

            SelectObject(hdc, oldBrush);
            
            // 호출될 때마다 힙 영역에 계속 쌓이게 되기 때문에 해제해줘야 한다.
            DeleteObject(brush);

            // 선 바꾸기
            HPEN redPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
            // PS_SOLID : 선
            // PS_DOT : 점

            HPEN oldPen = (HPEN)SelectObject(hdc, redPen);


            Ellipse(hdc, 200, 200, 300, 300);

            SelectObject(hdc, oldPen);
            DeleteObject(redPen);
            */

            // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY: // 윈도우 x버튼 눌러서 종료
        PostQuitMessage(0);
        break;
    // case WM_MOVE : 윈도우 이동시킬 때
    // case WM_LBUTTONDOWN : 좌클릭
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
