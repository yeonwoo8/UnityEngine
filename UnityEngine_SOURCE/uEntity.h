#pragma once
#include "CommonInclude.h"

namespace un
{
	class Entity
	{
	public:
		Entity();
		virtual ~Entity();

		void SetName(const std::wstring& name) { mName = name;  }
		std::wstring& GetName() { return mName; }
			
	private:
		// wstring : 한글도 된다.
		std::wstring mName;

	};
}

