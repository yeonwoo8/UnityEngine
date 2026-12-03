#pragma once
#include "..\\UnityEngine_SOURCE\\uSceneManager.h"
#include "uPlayScene.h"



namespace un {

	void LoadScenes()
	{
		SceneManager::CreateScene<PlayScene>(L"PlayScene");
		//SceneManager::CreateScene<PlayScene>(L"PlayScene");
		//SceneManager::CreateScene<PlayScene>(L"PlayScene");

		SceneManager::LoadScene(L"PlayScene");
	}
}
