#include "uScene.h"

namespace un
{
    Scene::Scene()
        : mGameObjects{}
    {
    }
    Scene::~Scene()
    {
    }
    void Scene::Initialize()
    {
    }
    void Scene::Update()
    {

        for (GameObject* gameObj : mGameObjects)
        {
            gameObj->Update();
        }
    }
    void Scene::LateUpdate()
    {
    }
    void Scene::Render(HDC hdc)
    {
        for (GameObject* gameObj : mGameObjects)
        {
            gameObj->Render(hdc);
        }
    }
    void Scene::AddGameObject(GameObject* gameObject)
    {
        mGameObjects.push_back(gameObject);
    }
}