#include "CGameClearScene.h"
#include "CSceneManager.h"
#include "CCamera.h"
#define TEX_BACKGROUND "StarrySky.jpg"
#define TEX_CLEARTEXT "Image_StageClear_Text.png"
#define TEXCOORD 0, 800, 600, 0


CGameClearScene::CGameClearScene()
	: CSceneBase(EScene::eClear)
	, mTime(10)
{
}

CGameClearScene::~CGameClearScene()
{
}

void CGameClearScene::Load()
{
	mBackGroundTexture.Load(TEX_BACKGROUND);
	mGameClearTextTexture.Load(TEX_CLEARTEXT);
}

void CGameClearScene::Update()
{
	CCamera::Start(0, 800, 0, 600); //2Dï`âÊäJén

	mBackGroundTexture.DrawImage(
		0.0f,
		800.0f,
		0.0f,
		600.0f,
		TEXCOORD
	);
	mGameClearTextTexture.DrawImage(
		0.0f,
		800.0f,
		0.0f,
		600.0f,
		TEXCOORD);

	CCamera::End(); //2Dï`âÊèIóπ}

	if (mInput.Key(VK_RETURN) && mTime <= 0)
	{
		CSceneManager::Instance()->ChangeScene(EScene::eGame);
	}
	
	
	if (mTime > 0)
	{
		mTime--;
	}
}
