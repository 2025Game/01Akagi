#include "CCyborgWalk.h"
#include "CXCharacter.h"

//移動速度
#define VELOCITY 0.1f
// 回転速度
#define ROTATIONSPEED 2.0f
#define WAITTIME 100.0f

CCyborgWalk::CCyborgWalk()
	: mStepNum(0)
	, mDestinationPos(0.0f,0.0f,0.0f)
	, mWaitTime(0)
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
	printf("歩く");
}

void CCyborgWalk::Collision(CCollider* m, CCollider* o)
{

}
