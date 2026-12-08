#include "CApplication3.h"
#include "CSceneManager.h"
CApplication3::CApplication3()
{
}
CApplication3::~CApplication3()
{
}
void CApplication3::Start()
{

	CSceneManager::Instance()->ChangeScene(EScene::eGame);
}
void CApplication3::Update()
{
	CSceneManager::Instance()->Update();
}