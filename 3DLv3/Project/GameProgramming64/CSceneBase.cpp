#include "CSceneBase.h"
#include "CTaskManager.h"
#include "CCollisionManager.h"

CSceneBase::CSceneBase(EScene scene)
{
	mSceneType = scene;
}

CSceneBase::~CSceneBase()
{
	CTaskManager::Instance()->DeleteAll();
}

EScene CSceneBase::GetSceneType() const
{
	return mSceneType;
}
