#include "CUfoDamage.h"
#include "CCollider.h"

CUfoDamage::CUfoDamage()
	: mKnockbackDir(0.0f,0.0f,0.0f)
	, mKnockbackPower(0.0f)
	, mKnockbackTime(0)
{
}

void CUfoDamage::Start(CXCharacter* parent)
{
	//親のポインタを保存
	mpParent = parent;

	mState = EState::EDAMAGE; //状態の種類をダメージ状態にする
}

void CUfoDamage::Update()
{
	if (mKnockbackTime-- > 0)
	{
		CVector p = mpParent->Position();
		
		mpParent->Position(p + mKnockbackDir * mKnockbackPower);

	}
	else
	{
		mState = EState::EIDLE;
		mKnockbackTime = 0;
	}
	
}

//ノックバックの設定をする
void CUfoDamage::SetKnockback(const CVector& dir, const float power, const int time)
{
	mKnockbackDir = dir;
	mKnockbackPower = power;
	mKnockbackTime = time;
}


