#include "CSceneManager.h"

CSceneManager* CSceneManager::spInstance = nullptr;

CSceneManager::CSceneManager()
	: mpScene(nullptr)
	, mpNextScene(nullptr)
{
}

CSceneManager::~CSceneManager() = default;

CSceneManager* CSceneManager::Instance()
{
	if (spInstance == nullptr)
	{
		spInstance = new CSceneManager();
	}
	return spInstance;
}

void CSceneManager::Update()
{
	//TODO:後で消す
		/*AI説明
		* std::unique_ptr（ユニークポインタ）は、名前の通り「世界に1つだけ（所有者は必ず1人だけ）」という厳しいルールを持っています。
		* もし普通の変数のように = で代入しようとすると、持ち主が2人に増えてしまうためエラーになります。
		*
		*  std::unique_ptr<CTitleScene> sceneA = std::make_unique<CTitleScene>();
		*
        *   // ❌ エラー！コピーして持ち主を2人にすることはできない
        *   std::unique_ptr<CSceneBase> sceneB = sceneA; 
		*
        *   // ⭕ OK！sceneA から sceneB へ「所有権を移動」させる
        *   std::unique_ptr<CSceneBase> sceneB = std::move(sceneA);
		* 
		* std::move をすると何が起きるのか？
		* 1. sceneB が新しい持ち主になる（CTitleScene を管理するようになる）
		* 2. sceneA は空っぽ（nullptr）になる（持ち主ではなくなる）
		*この時、scneBにもともと入っていた古いシーンは行き場を失うため、その場で自動的に delete されて消えます。これがスマートポインタでメモリリークが起きない仕組みです。
		* 
		*/
	if (mpNextScene)
	{
		mpScene = std::move(mpNextScene);
		mpScene->Load();
	}

	if (mpScene)
	{
		mpScene->Update();
	}

}

//シーンを変える時に呼び出される
void CSceneManager::ChangeScene(EScene scene)
{
	// enum に応じてシーンを生成し、予約用に入れる
	switch (scene)
	{
	case EScene::eTitle:
		mpNextScene = std::make_unique<CTitleScene>();
		break;

	case EScene::eGame:
		mpNextScene = std::make_unique<CGameScene>();
		break;

	case EScene::eClear:
		mpNextScene = std::make_unique<CGameClearScene>();
		break;

	case EScene::eOver:
		mpNextScene = std::make_unique<CGameOverScene>();
		break;
	}

}
