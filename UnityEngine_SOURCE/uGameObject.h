#pragma once
#include "CommonInclude.h"

namespace un
{
	class GameObject
	{
	public:
		GameObject();
		~GameObject();

		void Update();
		void LateUpdate();
		void Render(HDC hdc);

		void SetPosition(float x, float y)
		{
			mX = x;
			mY = y;
		}

		int GetPositionX() { return mX; }
		int GetPositionY() { return mY; }

	private:
		// 게임 오브젝트 좌표
		float mX;
		float mY;



	};

}