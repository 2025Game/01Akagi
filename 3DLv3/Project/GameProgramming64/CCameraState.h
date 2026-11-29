#ifndef CCAMERA_STATE_H
#define CCAMERA_STATE_H

enum class ECamState
{
    FreeLook,   // マウスで見回す通常状態
    FixedMove,  // 指定した座標へ移動・固定する状態（イベントやレール移動）
    Follow      // プレイヤーの後ろを自動追従する状態
};

#endif // !CCAMERA_STATE_H

