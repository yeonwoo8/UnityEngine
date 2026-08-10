#pragma once
#include "CommonInclude.h"

namespace un
{

	enum class eKeyState
	{
		Down,
		Pressed,
		Up,
		None
	};

	enum class eKeyCode
	{
		Q, W, E, R, T, Y, U, I, O, P,
		A, S, D, F, G, H, J, K, L,
		Z, X, C, V, B, N, M,
		Left, Right, Down, Up,
		End,
	};

	class Input
	{
	public:
		struct Key
		{
			eKeyCode keyCode; // 무슨 키를 눌렀는지 -> 대소문자 문제로 인해 enum으로 만들기
			eKeyState state;
			bool bPressed;
		};

		static void Initialize();
		static void Update();
		static bool GetKeyDown(eKeyCode code) { return Keys[(UINT)code].state == eKeyState::Down; };
		static bool GetKeyUp(eKeyCode code) { return Keys[(UINT)code].state == eKeyState::Up; };
		static bool GetKey(eKeyCode code) { return Keys[(UINT)code].state == eKeyState::Pressed; };
		
	private:
		//eKeyState mState[];
		static std::vector<Key> Keys;
		static void createKeys();
		static void updateKeys();
		static void updateKey(Key& key);
		static bool isKeyDown(eKeyCode code);
		static void updateKeyDown(Key& key);
		static void updateKeyUp(Key& key);


	};
}
