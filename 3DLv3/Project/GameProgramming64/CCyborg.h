#ifndef CCYBORG_H
#define CCYBORG_H
#include "CXCharacter.h"
#include "CColliderCapsule.h"
#include "CCollider.h"
#include "CCyborgWalk.h"

class CCyborg : public CXCharacter
{
public:
	//CRancher(位置, 回転, 拡大縮小)
	CCyborg(const CVector& pos, const CVector& rot = CVector()
		, const CVector& scale = CVector(2.5f, 2.5f, 2.5f));
	void Update() override;
	//衝突処理
	//Collision(コライダ1, コライダ2)
	void Collision(CCollider* m, CCollider* o);
	//衝突処理
	void Collision();
private:
	enum class ECyborgState
	{
		Start,	//降下状態
		Idle,	//待機状態
		Chase,	//追跡状態
		Attack,	//攻撃状態
		Damage,	//ダメージ状態
		Dead	//死亡状態
	};

	void ChangeState(ECyborgState state);

	void StateStart();
	void StateIdle();
	void StateChase();
	void StateAttack();
	void StateDamage();
	void StateDead();

	static CModelX msModel;
	CColliderCapsule mColliderCapsule; //カプセルコライダ
	CCollider mSearchCollider;         //索敵コライダ

	ECyborgState mState = ECyborgState::Start;	//改造人間の状態
	int mStateStep = 0;
	float mElapsedTime = 0.0f;

	//CState* mpState;  //状態処理
	//std::unique_ptr<CCyborgWalk> mpWalk;     //歩く状態
};

#endif // !CCYBORG_H
