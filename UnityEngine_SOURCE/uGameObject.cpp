#include "uGameObject.h"
#include "uInput.h"
#include "uTime.h"

un::GameObject::GameObject()
{
}

un::GameObject::~GameObject()
{
}

void un::GameObject::Update()
{
	const int speed = 100.0f;

	if (Input::GetKey(eKeyCode::A))
	{
		mX -= speed * Time::DeltaTime();
	}

	if (Input::GetKey(eKeyCode::D))
	{
		mX += speed * Time::DeltaTime();
	}

	if (Input::GetKey(eKeyCode::W))
	{
		mY -= speed * Time::DeltaTime();
	}

	if (Input::GetKey(eKeyCode::S))
	{
		mY += speed * Time::DeltaTime();
	}

}

void un::GameObject::LateUpdate()
{
}

void un::GameObject::Render(HDC hdc)
{
	HBRUSH blueBrush = CreateSolidBrush(RGB(0, 0, 255));

	// 기본 흰색배경에 검은선을 custom으로 변경하겠다는 의미
	// 분홍 브러쉬 DC에 선택 그리고 흰색 브러쉬 반환값 반환
	HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, blueBrush);

	HPEN redPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
	HPEN oldPen = (HPEN)SelectObject(hdc, redPen);
	SelectObject(hdc, oldPen);


	Rectangle(hdc, 100 + mX, 100 + mY, 200 + mX, 200 + mY);

	SelectObject(hdc, oldBrush);

	// 호출될 때마다 힙 영역에 계속 쌓이게 되기 때문에 해제해줘야 한다.
	DeleteObject(blueBrush);
	DeleteObject(redPen);
}
