#include "CUfo.h"
#include "CCyborg.h"
#include "CCollisionManager.h"
#include "CSceneManager.h"
#include "CCamera.h"
#include "CEffect.h"

#define UFO_MODEL "res\\paladin\\Paladin WProp J Nordstrom@Idle.fbx.x"
#define UFO_RADIUS 2.0f
#define KEY_COOLDOWN_TIME 30


//UFOのインスタンス
CUfo* CUfo::mpInstance = nullptr;

//インスタンスの取得
CUfo* CUfo::Instance()
{
	//インスタンスが無ければ
	if (mpInstance == nullptr)
	{	//インスタンスを生成する
		mpInstance = new CUfo();
	}
	return mpInstance;
}

CUfo::CUfo() //TODO:UFOにぴったりのコライダーを考える
	: mColliderCapsule(this, &mMatrix, CVector(0.0f,3.5f,0.0f), CVector(0.0f, 0.5f, 0.0f), UFO_RADIUS)
	, mAttackCapsule(this, &mMatrix, CVector(0.0f, 3.5f, 0.0f), CVector(0.0f, 3.5f, 50.0f), 5.0f)
	, mHp(MAX_HP)
	, mCyborgCount(0)
	, mCyborgChargeTimer(0)
{
	
	mBottomCollider[0].Set(
		this,
		&mMatrix,
		CVector(-4.0f, 1.0f, -4.0f),
		CVector(4.0f, 1.0f, 4.0f),
		CVector(4.0, 1.0f, -4.0)
		);
	mBottomCollider[1].Set(
		this,
		&mMatrix,
		CVector(-4.0f, 1.0f, -4.0f),
		CVector(-4.0f, 1.0f, 4.0f),
		CVector(4.0, 1.0f, 4.0f)
		);
	
	// 待機状態の作成
	mpIdle = std::make_unique<CUfoIdle>();
	// 最初は待機状態
	// get()はunique_ptrが保持しているポインタを取得する関数
	mpState = mpIdle.get();
	mpState->Start(this);
	mState = mpState->State();

	//動く状態の作成
	mpMove = std::make_unique<CUfoMove>();
	//はやく動く状態の作成
	mpMoveFast = std::make_unique<CUfoMoveFast>();
	//アブダクション中状態の作成
	mpAbduction = std::make_unique<CUfoAbduction>();
	//攻撃状態の作成
	mpAttack = std::make_unique<CUfoAttack>();
	//ダメージ状態の作成
	mpDamage = std::make_unique<CUfoDamage>();
	//死亡状態の作成
	mpDead = std::make_unique<CUfoDead>();

	//タグの設定
	Tag(ETag::EUFO);
	mColliderCapsule.Tag(ETag::EUFO);
	mBottomCollider[0].Tag(ETag::EABDUCTION_HATCH);
	mBottomCollider[1].Tag(ETag::EABDUCTION_HATCH);
	mAttackCapsule.Tag(ETag::EUFO_ATTACK_BEAM);
	
	//カメラの親をプレイヤーにする
	//CCamera::Instance()->Parent(this);
	
	mpInstance = this;
}

void CUfo::Update()
{
	// 状態の更新
	mpState->Update();
	//状態の切り替え
	if (mState != mpState->State())
	{
		mState = mpState->State();
		switch (mState) {
		case EState::EIDLE:
			mpState = mpIdle.get();
			break;
		case EState::EMOVE:
			mpState = mpMove.get();
			break;
		case EState::EMOVE_FAST:
			mpState = mpMoveFast.get();
			break;
		case EState::EABDUCTION:
			mpState = mpAbduction.get();
			break;
		case EState::EATTACK:
			mpState = mpAttack.get();
			break;
		case EState::EDAMAGE:
			mpState = mpDamage.get();
			break;
		case EState::EDEAD:
			mpState = mpDead.get();
			break;
		default:
			break;
		}
		mpState->Start(this);
	}

	//TODO:UFOをカメラが向いている方向（正面）に向くようにする
	CVector camRot = CCamera::Instance()->Rotation();
	Rotation(CVector(0.0f, camRot.Y(), 0.0f));

	// 親クラスの更新
	CXCharacter::Update();

	//アブダクション中でないとき
	if (mpState->State() != EState::EABDUCTION)
	{
		//カメラの位置をプレイヤーの位置から、少し上にする
		CCamera::Instance()->Position(mPosition + CVector(0.0f, 4.0f, 0.0f));
	}

	//改造人間を作る(改造ゲージをチャージする)
	if (mAbductedHumanCount > 0
		&& mAbductedHumanCount > mCyborgCount
		&& mCyborgCount < MAX_CYBORG)
	{
		ChargeCyborg();
	}
	else if (mCyborgCount == MAX_CYBORG)
	{
		mCyborgChargeTimer = CYBORG_CHARGETIME;
	}

	//キーの連続入力を防ぐ
	if (inputCooldown-- < 0)
	{
		//待機、移動、高速移動状態の場合にのみ、改造人間を出すことができる
		if (mpState->State() == EState::EIDLE
			|| mpState->State() == EState::EMOVE
			|| mpState->State() == EState::EMOVE_FAST)
		{
			//Eキー改造人間を出す
			if (mInput.Key('E'))
			{
				if (mCyborgCount > 0)
				{
					new CCyborg(mPosition);
					mCyborgCount--;
					mAbductedHumanCount--;

					//チャージ中でなければゲージを0にする
					if (mCyborgChargeTimer == CYBORG_CHARGETIME)
					{
						mCyborgChargeTimer = 0;
					}
				}
				inputCooldown = KEY_COOLDOWN_TIME;
			}
		}


	}

	//コライダの更新
	mColliderCapsule.Update();
	mAttackCapsule.Update();

}

void CUfo::Collision(CCollider* m, CCollider* o)
{
	if (o == &mColliderCapsule
		|| o == &mBottomCollider[0] || o == &mBottomCollider[1]
		|| o == &mAttackCapsule
		|| o->Tag() == ETag::ECYBORG)
	{
		//相手がプレイヤーのコライダの時は、衝突処理を行わない
		return;
	}

	// 状態クラスの衝突処理
	mpState->Collision(m, o);

	//自身のコライダタイプの判定
	switch (m->Type()) {
	case CCollider::EType::ECAPSULE:
		if (m == &mAttackCapsule) { return; } //攻撃用コライダは判定しない
		if (o->Type() == CCollider::EType::ETRIANGLE)
		{


			CVector adjust;//調整用ベクトル
			if (CCollider::CollisionTriangleCapsule(o, m, &adjust))
			{
				//位置の更新(mPosition + adjust)
				//現在でのワールド座標の位置
				mPosition = (CVector() * mMatrix + adjust);

				//ステージのコライダならばダメージを与えてノックバックさせる
				if (o->Tag() == ETag::EFIELD
					&& mpState->State() != EState::EDAMAGE)
				{
					TakeDamage(1);
					Knockback(adjust.Normalize(), 2.0f, 10);

					
				}
				else if (o->Tag() == ETag::EFIELD
					&& mpState->State() != EState::EDEAD)
				{
					//HPが0になったら
					if (mHp <= 0)
					{
						mpState->State(EState::EDEAD);
					}
				}
				
			}


			//行列の更新
			CTransform::Update();
		}
		if (o->Type() == CCollider::EType::ECAPSULE)
		{
			CVector adjust;//調整用ベクトル
			//カプセルとカプセルの衝突判定
			if (CCollider::CollisionCapsuleCapsule(m, o, &adjust))
			{
				//衝突している場合、プレイヤーの位置を調整する
				mPosition = CVector() * mMatrix + adjust;
				//親子関係がある場合
				if (m->Parent() && m->Parent()->Parent())
				{
					//親のローカル座標へ変換
					mPosition = mPosition *
						m->Parent()->Parent()->CombinedMatrix().Inverse();
				}
				//行列の更新
				CTransform::Update();
			}
		}
		break;
	}
}
//衝突処理
void CUfo::Collision()
{
	mColliderCapsule.ChangePriority();
	CCollisionManager::Instance()->Collision(
		&mColliderCapsule, COLLISIONRANGE
	);

	mBottomCollider[0].ChangePriority();
	
	mBottomCollider[1].ChangePriority();
	CCollisionManager::Instance()->Collision(
		&mBottomCollider[0], COLLISIONRANGE
	);
	CCollisionManager::Instance()->Collision(
		&mBottomCollider[1], COLLISIONRANGE
	);
	

	//TODO:死亡状態を作ったらここでエラーが出て来ることがあるので要改善（どのようにしてDEADをの演出をしてゲームオーバー画面に遷移させるか）
	/*mAttackCapsule.ChangePriority();
	CCollisionManager::Instance()->Collision(
		&mAttackCapsule, COLLISIONRANGE
	);*/

}
void CUfo::Init(CModelX* model)
{
	CXCharacter::Init(model);
}

const CCollider* CUfo::GetBodyCol() const
{
	return &mColliderCapsule;
}

int CUfo::HP()
{
	return mHp;
}

void CUfo::TakeDamage(int damage)
{
	mHp -= damage;
	printf("HP:%d\n", mHp);

	//HPが0になったら
	if (mHp <= 0)
	{
		mpState->State(EState::EDEAD);
	}
}

//ノックバックさせる
void CUfo::Knockback(const CVector& dir, float power, int time)
{

	CUfoDamage* damage = dynamic_cast<CUfoDamage*>(mpState);
	//すでにダメージ状態なら処理しない
	if (damage == nullptr)
	{
		damage = mpDamage.get();
		//ノックバックに必要なパラメータを準備する
		damage->SetKnockback(dir, power, time);

		//HPが0になったら
		if (mHp <= 0)
		{
			//死亡状態にする
			mpState->State(EState::EDEAD);
		}
		else
		{
			//ダメージ状態にする
			mpState->State(EState::EDAMAGE);
		}
		
	}
	

}

//連れ去った人数を取得する
int CUfo::AbductedHumanCount() const
{
	return  mAbductedHumanCount;
}

//連れ去った人数を設定する
void CUfo::AbductedHumanCount(int count)
{
	mAbductedHumanCount = count;
}

//連れ去った動物の数を取得する
int CUfo::AbductedAnimalCount() const
{
	return mAbductedAnimalCount;
}

//連れ去った動物の数を設定する
void CUfo::AbductedAnimalCount(int count)
{
	mAbductedAnimalCount = count;
}

//完成した改造人間を取得する
int CUfo::CyborgCount() const
{
	return mCyborgCount;
}

//完成した改造人間の数を設定する
void CUfo::CyborgCount(int count)
{
	mCyborgCount = count;
}

///改造人間を作るための時間を計るタイマーを取得する
int CUfo::CyborgChargeTime()
{
	return mCyborgChargeTimer;
}

///改造人間を作るための時間を計るタイマーを設定する
void CUfo::CyborgChargeTime(int time)
{
	mCyborgChargeTimer = time;
}

//改造人間を作る(改造ゲージをチャージする)
void CUfo::ChargeCyborg()
{
	//タイマーをすすめる
	if (mCyborgChargeTimer < CYBORG_CHARGETIME)
	{
		mCyborgChargeTimer++;
	}
	else
	{
		
		mCyborgChargeTimer = CYBORG_CHARGETIME;

		//まだ作れるなら
		if (mAbductedHumanCount > mCyborgCount)
		{
			mCyborgCount++;
			mCyborgChargeTimer = 0;
		}
	}
}

