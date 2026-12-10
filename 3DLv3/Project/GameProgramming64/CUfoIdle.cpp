#include "CUfoIdle.h"
#include "CUfo.h"
#define KEY_COOLDOWN_TIME 30

// 回転速度
#define ROTATIONSPEED 2.0f

void CUfoIdle::Start(CXCharacter* parent)
{
	// 親のポインタを保存
	mpParent = parent;

	mState = EState::EIDLE;  // 状態の種類を待機にする
}

void CUfoIdle::Update()
{
	// Aキーで左回転、Dキーで右回転
	if (mInput.Key('A'))
	{
		mState = EState::EMOVE;
	}
	if (mInput.Key('D'))
	{
		mState = EState::EMOVE;
	}
	if (mInput.Key('W'))
	{
		mState = EState::EMOVE;
	}
	if (mInput.Key('S'))
	{
		mState = EState::EMOVE;
	}
	if (mInput.Key(VK_SPACE))
	{
		mState = EState::EMOVE;
	}
	if (mInput.Key(VK_SHIFT))
	{
		mState = EState::EMOVE;
	}
	if (mInput.Key(VK_RBUTTON))
	{
		mState = EState::EMOVE_FAST;
	}
	if (mInput.Key(VK_LBUTTON))
	{
		mState = EState::EABDUCTION;
	}

	//キーの連続入力を防ぐ
	if (inputCooldown-- < 0)
	{
		//改造人間を出す
		if (mInput.Key('E'))
		{
			CUfo* ufo = CUfo::Instance();
			int cyborgCnt = ufo->CyborgCount();
			if (cyborgCnt > 0)
			{
				ufo->CyborgCount(cyborgCnt - 1);
				ufo->AbductedHumanCount(ufo->AbductedHumanCount() - 1);

				//チャージ中でなければゲージを0にする
				if (ufo->CyborgChargeTime() == CYBORG_CHARGETIME)
				{
					ufo->CyborgChargeTime(0);
				}
			}
			inputCooldown = KEY_COOLDOWN_TIME;
		}
	}

}
