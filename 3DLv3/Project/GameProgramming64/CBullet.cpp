#include "CBullet.h"
#include "CCollisionManager.h"
#include "CUfo.h"
#include "CEffect.h"

void CBullet::Collision(CCollider* m, CCollider* o)
{
	
	//衝突判定を行うコライダーかどうかを調べる
	if (!m->CanHitTag(o->Tag())) return;

	//コライダのmとoが衝突しているか判定
	if (CCollider::Collision(m, o)) {
		if (o->Tag() == ETag::EUFO)
		{
			//TODO:後で消す　dynamic_castは指定された型に変換する
			//               変換できないとnullptrを格納する
			//               HPの増減などの処理は武器側につける
			
			CUfo* ufo = dynamic_cast<CUfo*>(o->Parent());
			if (ufo != nullptr)
			{

				//UFOのダメージを受けるコライダかどうか
				const CCollider* bodyCol = ufo->GetBodyCol();
				if (o == bodyCol)
				{
					//UFOにダメージを与える
					ufo->TakeDamage(1);

					CVector dir = CVector(0.0f, 0.0f, 1.0f) * mMatrixRotate;
					dir.Normalize();

					ufo->Knockback(dir, 5.0f, 15);

					//エフェクト生成
					new CEffect(o->Parent()->Position(), 1.0f, 1.0f, "exp.tga", 4, 4, 2);

				}
			}
		}

		//衝突している時は無効にする
		mEnabled = false;
	}
	
}

CBullet::CBullet()
	: mLife(50)
	, mCollider(this, &mMatrix, CVector(0.0f, 0.0f, 0.0f), 1.0f)
{
	mCollider.Tag(ETag::EBULLET);
	mCollider.AddHitTag(ETag::ENONE);   //フィールド(その他もろもろのタグ)
	mCollider.AddHitTag(ETag::EUFO);    //UFOのタグ
}


//幅と奥行きの設定
//Set(幅, 奥行)
void CBullet::Set(float w, float d) {
	//スケール設定
	mScale = CVector(1.0f, 1.0f, 1.0f);
	//三角形の頂点設定→ヒント 3
	mT.Vertex(CVector(w, 0.0f, 0.0f), CVector(0.0f, 0.0f, -d), CVector(-w, 0.0f, 0.0f));
	//三角形の法線設定
	mT.Normal(CVector(0.0f, 1.0f, 0.0f));
}

//更新
void CBullet::Update() {
	//生存時間の判定
	if (mLife-- > 0) {
		CTransform::Update();
		//位置更新
		mPosition = mPosition + CVector(0.0f, 0.0f, 1.0f) * mMatrixRotate;
	}
	else {
		//無効にする
		mEnabled = false;
	}
}

//描画
void CBullet::Render() {
	//DIFFUSE黄色設定
	float c[] = { 1.0f, 1.0f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_DIFFUSE, c);
	//三角形描画→ヒント 12
	mT.Render(mMatrix);
	//mCollider.Render();
}

void CBullet::Collision()
{
	//コライダの優先度変更
	mCollider.ChangePriority();
	//衝突処理を実行
	CCollisionManager::Instance()->Collision(&mCollider, COLLISIONRANGE);
}