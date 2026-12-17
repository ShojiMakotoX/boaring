#pragma once
#include "Engine\\GameObject.h"

enum BALL
{
    IDLE,//待機状態
    PITCH,//ローリング状態
    THROW,//ボールの球を投げる直前のこと
    THROW_END,//ボールの投球完了
    WAIT_SCORE,//スコアの集計を待つ
    BALL_MAX
};

class Ball :
    public GameObject
{
public:
    Ball(GameObject* parent);
    ~Ball();
    void Initialize()override;
    void Update()override;
    void Draw()override;
    void Release()override;

    XMFLOAT3 position_;
    XMFLOAT3 rotate_;
    XMFLOAT3 scale_;

    XMFLOAT3 GetPosition() { return position_; }
    XMFLOAT3 GetRotate() { return rotate_; }
    XMFLOAT3 GetScale() { return scale_; }

    //ボールの進むスピードの取得
    float GetSpeed() { return speed_; }

    //ボールを投げる強さ
    float GetThrowPower() { return throwPower_; };

    //投球回数の取得
    int GetBallThrow()
    {
        return ballThrow_;
    }
    //ボールの状態を取得する
    int GetBallState()
    {
        return ballState_;
    }

private:
    int hModel_;
    int ballState_;//ボールの状態管理
    float speed_;//ボールのスピード
    float throwPower_;//ボールの投げる力
    float ballThrowMax_;//ボールの投げる力の上限
    float throwPowerAdd_;//ボールのスピード増加量
    float ballDistance_;//ボールを投げる最大距離
    int ballThrow_;//ボールを何回投げられるか
    

};