#include "CGameOverScene.h"
#include "CSceneManager.h"
#include "CCamera.h"
#define TEX_BACKGROUND "StarrySky.jpg"
#define TEX_OVERTEXT "Image_GameOver_Text.png"
#define TEXCOORD  0, 800, 600, 0

CGameOverScene::CGameOverScene()
	: CSceneBase(EScene::eOver)
	, mTime(10)
{
}

CGameOverScene::~CGameOverScene()
{
	
}

void CGameOverScene::Load()
{
	mBackGroundTexture.Load(TEX_BACKGROUND);
	mGameOverTextTexture.Load(TEX_OVERTEXT);
}

void CGameOverScene::Update()
{
	CCamera::Start(0, 800, 0, 600); //2Dï`âÊäJén

	mBackGroundTexture.DrawImage(
		0.0f,
		800.0f,
		0.0f,
		600.0f,
		TEXCOORD
	);
	mGameOverTextTexture.DrawImage(
		0.0f,
		800.0f,
		0.0f,
		600.0f,
		TEXCOORD);

	CCamera::End(); //2Dï`âÊèIóπ}


	if (mInput.Key(VK_RETURN) && mTime <= 0)
	{
		CSceneManager::Instance()->ChangeScene(EScene::eClear);
	}

	if (mTime > 0)
	{
		mTime--;
	}
}
