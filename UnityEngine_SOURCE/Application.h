#pragma once
#include "uGameObject.h"

namespace un
{
	class Application
	{
	public:
		Application();
		~Application();

		void Initialize(HWND hwnd, UINT width, UINT height);
		void Run();

		void Update();
		void LateUpdate();
		void Render();

	private:
		void clearRenderTarget();
		void copyRenderTarget(HDC source, HDC dest);
		void adjustWindowRect(HWND hwnd, UINT width, UINT height);
		void createBuffer(UINT width, UINT height);
		void initializeEtc();

	private:
		HWND mHwnd;
		HDC mHdc;

		// 계속해서 버퍼를 바꾸는 것은 비효율적이므로
		// 뒤에 DC를 띄워서 그것에 덮어씌우는 방식으로 한다.
		HDC mBackHdc;

		// 이차원 배열 픽셀개수를 의미하는 : [1920][1080]
		// 하나 하나의 값은 struct { char R, char G, char B } 
		HBITMAP mBackBitmap;

		// 해상도 관련
		UINT mWidth;
		UINT mHeight;



		//float mX;
		//float mY;
		//GameObject mPlayer;

		//std::vector<GameObject*> mGameObjects;

		// 각각의 씬이 오브젝트들을 들고 있으면 된다.!
		//std::vector<Scene*> mScenes;
	};
} 
