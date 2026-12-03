#include "Application.h"
#include "uInput.h"
#include "uTime.h"
#include "uSceneManager.h"


namespace un
{
	Application::Application()
		: mHwnd(nullptr)
		, mHdc(nullptr)
		, mWidth(0)
		, mHeight(0)
		, mBackHdc(NULL)
		, mBackBitmap(NULL)
	{

	}

	Application::~Application()
	{

	}
	void Application::Initialize(HWND hwnd, UINT width, UINT height)
	{
		mHwnd = hwnd; 
		mHdc = GetDC(hwnd);

		RECT rect = {0,0,width,height};
		AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, false);


		mWidth = rect.right - rect.left;
		mHeight = rect.bottom - rect.top;


		SetWindowPos(hwnd, nullptr, 0,0, rect.right - rect.left, rect.bottom - rect.top, 0);
		ShowWindow(mHwnd, true);

		// 윈도우 해상도에 맞는 백버퍼(도화지) 생성
		mBackBitmap = CreateCompatibleBitmap(mHdc, width, height);
		
		// 메모리를 더 쓰고 연산을 적게 하자.
		// 백버퍼를 가리킬 DC 생성
		mBackHdc = CreateCompatibleDC(mHdc);

		HBITMAP oldBitmap = (HBITMAP)SelectObject(mBackHdc, mBackBitmap);
		DeleteObject(oldBitmap);

		//mPlayer.SetPosition(0, 0);

		//for (size_t i = 0; i < 100; i++)
		//{
		//	GameObject* gameObj = new GameObject();
		//	gameObj->SetPosition(rand() % 1600, rand() % 900);
		//	mGameObjects.push_back(gameObj);
		//}

		SceneManager::Initialize();

		Input::Initialize();
		Time::Initialize();
	}
	void Application::Run()
	{
		Update();
		LateUpdate();
		Render();
	}
	void Application::Update()
	{
		Input::Update();
		Time::Update();



		//for (size_t i = 0; i < mGameObjects.size(); i++)
		//{
		//	mGameObjects[i]->Update();
		//}

		//mPlayer.Update();

		SceneManager::Update();
	}
	void Application::LateUpdate()
	{

	}
	void Application::Render()
	{
		clearRenderTarget();

		Time::Render(mBackHdc);

		//for (size_t i = 0; i < mGameObjects.size(); i++)
		//{
		//	mGameObjects[i]->Render(mBackHdc);
		//}
		SceneManager::Render(mBackHdc);

		copyRenderTarget(mBackHdc, mHdc);

	}
	void Application::clearRenderTarget()
	{
		// Clear
		Rectangle(mBackHdc, -1, -1, 1600, 900);
	}
	void Application::copyRenderTarget(HDC source, HDC dest)
	{
		// BackBuffer에 있는 걸 원본 Buffer에 복사(그려준다)
		BitBlt(dest, 0, 0, mWidth, mHeight, source, 0, 0, SRCCOPY);
	}
}