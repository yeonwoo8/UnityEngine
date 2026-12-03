#include "uPlayScene.h"
#include "uGameObject.h"
#include "unPlayer.h"
#include "unTransform.h"
#include "unSpriteRenderer.h"

namespace un
{
    PlayScene::PlayScene()
    {
    }
    PlayScene::~PlayScene()
    {
    }
    void PlayScene::Initialize()
    {

        {
            Player* bg = new Player();
            Transform* tr
                = bg->AddComponent<Transform>();
            tr->SetPos(Vector2(0,0));

            tr->SetName(L"TR");

            SpriteRenderer* sr
                = bg->AddComponent<SpriteRenderer>();
            sr->SetName(L"SR");

            sr->ImageLoad(L"C:\\Users\\USER\\source\\repos\\UnityEngine\\Resources\\CloudOcean.png");

            AddGameObject(bg);
        }
    }
    void PlayScene::Update()
    {
        Scene::Update(); // 풀네임 명시 - 부모의 Update()
    }
    void PlayScene::LateUpdate()
    {
        Scene::LateUpdate();
    }
    void PlayScene::Render(HDC hdc)
    {
        Scene::Render(hdc);
    }
}