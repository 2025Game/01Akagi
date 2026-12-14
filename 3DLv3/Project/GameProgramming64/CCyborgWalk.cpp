#include "CCyborgWalk.h"
#include "CXCharacter.h"
#include "CCollider.h"

//移動速度
#define VELOCITY 0.1f
// 回転速度
#define ROTATIONSPEED 2.0f
#define WAITTIME 100.0f

CCyborgWalk::CCyborgWalk()
	: mStepNum(0)
	, mDestinationPos(0.0f,0.0f,0.0f)
	, mWaitTime(WAITTIME)
{
}

void CCyborgWalk::Start(CXCharacter* parent)
{
	//親のポインタを保存
	mpParent = parent;
	//アニメーションの変更
	mpParent->ChangeAnimation(1, true, 60);
	mState = EState::EWALK; //状態の種類を歩くにする
}

void CCyborgWalk::Update()
{
	

}

void CCyborgWalk::SetPoint(const CVector& enemyPos)
{
	CVector pos, pos2;
	pos = mDestinationPos - mpParent->Position();
	pos2 = enemyPos - mpParent->Position();
	if (pos.Length() < pos2.Length())
	{
		mDestinationPos = enemyPos;
	}
}

void CCyborgWalk::Collision(CCollider* m, CCollider* o)
{
	//自身のコライダタイプの判定
	switch (m->Type()) {
	case CCollider::EType::ESPHERE:
		if (o->Type() == CCollider::EType::ECAPSULE
			&& o->Tag() == ETag::ERANCHER 
			&& mWaitTime < 0)
		{
			CCollider* col = o;
			if (CCollider::Collision(m, col))
			{
				SetPoint(col->Position());
				mWaitTime = WAITTIME;
			}
		}
	}
}
