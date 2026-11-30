#include "CUfoDamage.h"
#include "CCollider.h"

CUfoDamage::CUfoDamage()
	: mKnockbackDir(0.0f,0.0f,0.0f)
	, mKnockbackPower(0.0f)
	, mTime(15)
{
}

void CUfoDamage::Start(CXCharacter* parent)
{//親のポインタを保存
	mpParent = parent;

	mState = EState::EDAMAGE; //状態の種類をアブダクション中にする
}

void CUfoDamage::Update()
{
	if (mTime-- > 0)
	{
		CVector p = mpParent->Position();
		
		mpParent->Position(p + mKnockbackDir * mKnockbackPower);

	}
	else
	{
		mState = EState::EIDLE;
		mTime = 0;
	}
	
}

void CUfoDamage::SetKnockback(const CVector& dir, const float power, const int time)
{
	mKnockbackDir = dir;
	mKnockbackPower = power;
	mTime = time;
}


