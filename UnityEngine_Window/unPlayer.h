#pragma once
#include "..\\UnityEngine_SOURCE\\uGameObject.h"

namespace un
{


	class Player : public GameObject
	{
	public:
		void Initialize() override;
		void Update() override;
		void LateUpdate() override;
		void Render(HDC hdc) override;

	private:
	};
}