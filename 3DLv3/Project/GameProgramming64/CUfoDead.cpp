#include "CUfoDead.h"
#include "CXCharacter.h"
#include "CCollider.h"
#include "CSceneManager.h"
#include "CEffect.h"
#define WAITTIME 20



void CUfoDead::Start(CXCharacter* parent)
{
	//親のポインタを保存
	mpParent = parent;

	mState = EState::EDEAD; //状態の種類を死亡状態にする

	mWaitTime = WAITTIME;
}

void CUfoDead::Update()
{
	// ステップごとに処理を切り替え
	switch (mStepNum)
	{
	case 0: {  //ノックバックさせる

		if (mKnockbackTime-- < 0)
		{
			CVector p = mpParent->Position();

			mpParent->Position(p + mKnockbackDir * mKnockbackPower);

			if (mWaitTime-- < 0)
			{
				//エフェクト生成
				new CEffect(mpParent->Position(), 5.0f, 5.0f, "exp.tga", 4, 4, 2);

				mWaitTime = WAITTIME;
			}

		}
		else
		{
			mKnockbackTime = 0;
			mWaitTime = WAITTIME * 0.8f;
			mStepNum++; //ステップを進める
		}

		
		break;
	}
	case 1: {   //墜落する]


		CVector p = mpParent->Position();

		mpParent->Position(p + CVector(0.0f, 1.0f, 0.0f) * -1.0f);


		if (mWaitTime-- < 0)
		{
			//エフェクト生成
			new CEffect(mpParent->Position(), 5.0f, 5.0f, "exp.tga", 4, 4, 2);

			mWaitTime = WAITTIME * 0.8f;
		}
		break;
	}
	case 2:   


		break;

	}
}

void CUfoDead::Collision(CCollider* m, CCollider* o)
{
	//自分  : ufoのカプセルコライダー
	//衝突先:フィールドのコライダでなければ処理しない
	if (!((m->Tag() == ETag::EUFO))
		&& !(o->Tag() == ETag::EFIELD)) return;
	// 自身のコライダタイプの判定
	switch (m->Type())
	{
	case CCollider::EType::ECAPSULE: // カプセルコライダ
		// 相手のコライダがトライアングルコライダの時
		if (o->Type() == CCollider::EType::ETRIANGLE)
		{

			CVector adjusts; // 調整用ベクトル

			// トライアングルとカプセルの衝突判定
			if (CCollider::CollisionTriangleCapsule(o, m, &adjusts))
			{
				CSceneManager::Instance()->ChangeScene(EScene::eOver);
			}
		}
		break;
	}
}

//ノックバックの設定をする
void CUfoDead::SetKnockback(const CVector& dir, const float power, const int time)
{
	mKnockbackDir = dir;
	mKnockbackPower = power;
	mKnockbackTime = time;
}