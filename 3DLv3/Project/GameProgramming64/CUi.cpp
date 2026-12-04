#include <stdio.h>
#include "CUi.h"
#include "CCamera.h"
#include "CUfo.h"
#include "Utility.h"
#define PLAYER_HP_FRAME_TEX "UI\\HP_Frame.png"
#define PLAYER_HP_BAR_TEX   "UI\\HP_BAR.png"
#define PLAYER_HP_FRAME_TEXCOORD  4, 399, 78, 49 
#define PLAYER_HP_BAR_TEXCOORD  0, 389, 0, 24 


void CUi::Enemy(int enemy)
{
	mEnemy = enemy;
}

void CUi::Hp(int hp)
{
	mHp = hp;
}

CUi::CUi()
	: mTime(0)
	, mHp(0)
	, mPosY(0.0f)
	, mRotX(0.0f)

{	//フォントファイルのロード
	mFont.Load("FontWhite.png", 1, 64);
	//HPフレームのロード
	mHpFrameTexture.Load(PLAYER_HP_FRAME_TEX);
	//HPバーのロード
	mHpBarTexture.Load(PLAYER_HP_BAR_TEX);


	
}

void CUi::Time(int time)
{
	mTime = time;
}

void CUi::Render()
{
	CCamera::Start(0, 800, 0, 600);	//2D描画開始

	//HPバーの表示
	float PlayerHpRaito = (float)CUfo::Instance()->HP() / (float)MAX_HP;
	//mHpTexture.DrawImage(5.0f, Utility::lerp(5.0f, 400.0f, PlayerHp), 570.0f, 585.0f, PLAYER_HP_TEXCOORD);
	CVector frame_pos = CVector(5.0f, 570.0f, 0.0f);
	CVector frame_size = CVector(395.0f, 29.0f, 0.0f);
	mHpFrameTexture.DrawImage(
		frame_pos.X(),
		frame_pos.X() + frame_size.X(),
		frame_pos.Y(),
		frame_pos.Y() + frame_size.Y(),
		PLAYER_HP_FRAME_TEXCOORD

		);
	CVector bar_pos =  frame_pos + CVector(4.0f, 2.0f, 0.0f);
	CVector bar_size = CVector(389.0f, 24.0f, 0.0f);
	bar_size.X(bar_size.X() * PlayerHpRaito);
	

	CVector color = CVector(0.0f, 1.0f, 0.0f);
	if (PlayerHpRaito <= 0.1f) color = CVector(1.0f, 0.0f, 0.0f);
	else if (PlayerHpRaito <= 0.5f) color = CVector(1.0f, 1.0f, 0.0f);
	mHpBarTexture.SetColor(color);


	mHpBarTexture.DrawImage(
		bar_pos.X(),
		bar_pos.X() + bar_size.X(),
		bar_pos.Y(),
		bar_pos.Y() + bar_size.Y(),
		PLAYER_HP_BAR_TEXCOORD
	);

	//描画色の設定（緑色の半透明）
	glColor4f(0.0f, 1.0f, 0.0f, 0.5f);
	//文字列編集エリアの作成
	char buf[64];

	//Y座標の表示
	//文字列の設定
	sprintf(buf, "PY:%7.2f", mPosY);
	//文字列の描画
	mFont.Draw(500, 330, 8, 16, buf);

	//X軸回転値の表示
	//文字列の設定
	sprintf(buf, "RX:%7.2f", mRotX);
	//文字列の描画
	mFont.Draw(500, 300, 8, 16, buf);

	//Y軸回転値の表示
	//文字列の設定
	sprintf(buf, "RY:%7.2f", mRotY);
	//文字列の描画
	mFont.Draw(500, 200, 8, 16, buf);

	CCamera::End();	//2D描画終了
}

void CUi::Start()
{
	mFont.Draw(36, 300, 18, 36, "START PUSH ENTER KEY!");
}

void CUi::Clear()
{
	mFont.Draw(36, 300, 18, 36, "GAME CLEAR!!");
	mFont.Draw(36, 200, 18, 36, "PUSH ENTER KEY!");
}

void CUi::Over()
{
	mFont.Draw(36, 300, 18, 36, "GAME OVER!!");
	mFont.Draw(36, 200, 18, 36, "PUSH ENTER KEY!");
}

void CUi::PosY(float f)
{
	mPosY = f;
}

void CUi::RotX(float f)
{
	mRotX = f;
}

void CUi::RotY(float f)
{
	mRotY = f;
}
