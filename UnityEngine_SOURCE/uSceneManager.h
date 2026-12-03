#pragma once
#include "uScene.h"

namespace un
{
	class SceneManager
	{
	public:
		template <typename T>
		static Scene* CreateScene(const std::wstring& name)
		{
			T* scene = new T();
			scene->SetName(name);
			scene->Initialize();

			mScene.insert(std::make_pair(name, scene));

			return scene;
		}

		static Scene* LoadScene(const std::wstring& name)
		{
			
			// mScene에서 찾아서 title Scene에서 active scene
			std::map<std::wstring, Scene*>::iterator iter
				= mScene.find(name);

			// 씬이 없으면
			if (iter == mScene.end())
			{
				return nullptr;
			}

			mActiveScene = iter->second;

			return iter->second;
		}

		static void Initialize();
		static void Update();
		static void LateUpdate();
		static void Render(HDC hdc);

	private:
		// scene을 보다 더 빠르게 쓰기 위해 트리를 쓴다.
		// static std::vector<Scene*> mScene;
		static std::map<std::wstring, Scene*> mScene;
		static Scene* mActiveScene;
	};
}

