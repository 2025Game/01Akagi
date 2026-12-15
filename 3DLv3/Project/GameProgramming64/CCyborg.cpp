#include "CCyborg.h"
#include "CCollisionManager.h"

#define _USE_MATH_DEFINES
#include <math.h>
// ラジアンを度数に変換するための定数
const float RAD_TO_DEG = 180.0f / (float)M_PI;

#define CYBORG_MODEL "res\\ラグナ.x"  //TODO:変える
#define GRAVITY 1.0625f     // 重力 (初期値: 0.0625f)
#define SEARCH_RADIUS 40.0f


//static変数の定義
CModelX CCyborg::msModel;

CCyborg::CCyborg(const CVector& pos, const CVector& rot, const CVector& scale)
	: mColliderCapsule(this, &mCombinedMatrix, CVector(0.0f, 10.0f, 0.0f),
		CVector(0.0f, 0.0f, 0.0f), 1.0f)
	//, mSearchCollider(this, &mCombinedMatrix, CVector(0.0f, 5.0f, 0.0f), 
	//	SEARCH_RADIUS)
{
	//1つ作成されたらその後初期値の代入はされない。
	static bool first = true;
	if (first)
	{
		msModel.Load(CYBORG_MODEL);
		first = false;
	}
	Init(&msModel);
	mPosition = pos;
	mRotation = rot;
	mScale = scale;

	//// 歩く状態の作成
	//mpWalk = std::make_unique<CCyborgWalk>();

	////最初は歩く状態
	//mpState = mpWalk.get();
	//mpState->Start(this);
	//mState = mpState->State();

	////状態の更新
	//mpState->Update();

	//タグの設定
	Tag(ETag::ECYBORG);
	mColliderCapsule.Tag(ETag::ECYBORG);
	mSearchCollider.Tag(ETag::ESEARCH);
}

void CCyborg::Update()
{

	switch (mState)
	{
	case ECyborgState::Start:	StateStart();	 break;
	case ECyborgState::Idle:	StateIdle();	 break;
	case ECyborgState::Chase:	StateChase();	 break;
	case ECyborgState::Attack:  StateAttack();	 break;
	case ECyborgState::Damage:  StateDamage();	 break;
	case ECyborgState::Dead:	StateDead();	 break;
	}
	// 状態の更新
	//mpState->Update();

	//状態の切り替え
	//if (mState != mpState->State())
	//{
	//	mState = mpState->State();
	//	switch (mState) {
	//	case EState::EWALK:
	//		mpState = mpWalk.get();
	//		break;
	//	default:
	//		break;
	//	}
	//	mpState->Start(this);

	//}
	// GRAVITYの大きさぶんだけ、下方向へ移動させる
	mPosition = mPosition - CVector(0.0f, GRAVITY, 0.0f);

	// 親クラスの更新
	CXCharacter::Update();

	mColliderCapsule.Update();
}

void CCyborg::Collision(CCollider* m, CCollider* o)
{
	if (o == &mColliderCapsule
		|| o == &mSearchCollider)
	{
		//相手がプレイヤーのコライダの時は、衝突処理を行わない
		return;
	}

	// 状態クラスの衝突処理
	//mpState->Collision(m, o);

	//自身のコライダタイプの判定
	switch (m->Type()) {
	case CCollider::EType::ECAPSULE:

		if (o->Type() == CCollider::EType::ETRIANGLE)
		{
			//相手がUFOの開口部のコライダーの場合は処理を行わない
			if (o->Tag() == ETag::EABDUCTION_HATCH)
			{
				return;
			}

			CVector adjust;//調整用ベクトル
			//三角形とカプセルの衝突判定
			if (CCollider::CollisionTriangleCapsule(o, m, &adjust))
			{
				//位置の更新(mPosition + adjust)
				//現在でのワールド座標の位置
				mPosition = (CVector() * mMatrix + adjust);
				//前方の位置を求める
				CVector forward = (CVector(0.0f, 0.0f, 1.0f) * mMatrix + adjust);
				if (o->Parent())
				{
					mPosition = mPosition *
						o->Parent()->CombinedMatrix().Inverse();

					//親のローカル座標へ変換
					forward = forward * o->Parent()->CombinedMatrix().Inverse();

				}

				//ローカル座標での向きを求める
				forward = forward - mPosition;
				//atan2fとRAD_TO_DEGを使ってY軸の回転角度を度数で求める
				//求めた回転角度をY軸に設定する
				mRotation = CVector(mRotation.X(), atan2f(forward.X(), forward.Z()) * RAD_TO_DEG, mRotation.Z());



				//親の設定
				mpParent = o->Parent();

				//行列の更新
				CTransform::Update();
			}
		}

		if (o->Type() == CCollider::EType::ECAPSULE)
		{


			CVector adjust;//調整用ベクトル
			//カプセルとカプセルの衝突判定
			if (CCollider::CollisionCapsuleCapsule(o, m, &adjust))
			{

				//UFOの攻撃が当たった時
				if (o->Parent()->State() == EState::EATTACK
					&& o->Tag() == ETag::EUFO_ATTACK_BEAM)
				{
					//CVector fwd = o->Parent()->CombinedMatrix().VectorZ();
					//mpState->State(EState::EDAMAGE);

					//mPosition = mPosition + fwd.Normalize() * 1.0f;

				}
			}
		}

		break;
	}
}

void CCyborg::Collision()
{
	mColliderCapsule.ChangePriority();
	CCollisionManager::Instance()->Collision(
		&mColliderCapsule, COLLISIONRANGE);
	mSearchCollider.ChangePriority();
	CCollisionManager::Instance()->Collision(
		&mSearchCollider, COLLISIONRANGE
	);
}

void CCyborg::ChangeState(ECyborgState state)
{
	mState = state;
	mStateStep = 0;
	mElapsedTime = 0.0f;
}

void CCyborg::StateStart()
{
}

void CCyborg::StateIdle()
{
	//索敵範囲内に敵がいる場合は、追跡状態へ遷移
	if (true)
	{
		ChangeState(ECyborgState::Chase);
	}
	else
	{

	}
}

void CCyborg::StateChase()
{
	//敵の方向へ移動
	//攻撃範囲内になった場合は攻撃状態に移動
}

void CCyborg::StateAttack()
{
}

void CCyborg::StateDamage()
{
}

void CCyborg::StateDead()
{
}
