#pragma once
#include "Engine\\GameObject.h"


//ピンがヒットしたときに応じて変える
enum PinHit
{
    HitRight,
    HitFront,
    HitLeft,
    Hit_MAX
};

class Pin :
    public GameObject
{
public:
    Pin(GameObject* parent);
    ~Pin();
    void Initialize()override;
    void Update()override;
    void Draw()override;
    void Release()override;
    void OnCollision(GameObject* pTarget)override; //ピンとボールの当たり判定
    void BallKnockBack(GameObject* pTarget);//ボールから衝撃を受ける
    bool PinKnockBack(GameObject* pTarget);//別のピンから衝撃を受ける
    void CommonKnockBack(GameObject* pTarget, XMFLOAT3 power);//共通部分のKnockBack処理
    void HitBall();//衝撃を受けたピンを移動・回転させる
    bool IsMoving();//ピンが移動中かどうかの判定
    bool IsDown();//ピンが倒れた状態かどうかの判定
    void Reset();//ピンの位置などを初期状態へ

    bool IsVisible() { return isVisible_; }
    void Hide();
    

    XMFLOAT3 position_;
    XMFLOAT3 rotate_;
    XMFLOAT3 scale_;

    XMFLOAT3 GetVelocity() { return velocity_; }

    void SaveInitialPosition();

private:
    int hModel_;
    int pinHitState_;//ピンの倒れるときの状態
    XMFLOAT3 velocity_;//ピンの移動速度
    bool isHit_;//衝突済みかどうか
    float strength_;//ボールから受ける衝撃の強さ
    float sideHitThreshold_;//左右からのヒットを判定する閾値(これによって、吹っ飛ぶ方向を管理する）
    float decel;//減速スピード
    float rotstrength_;//回転時の強さ
    float rotMaxX;//X軸回転の最大
    float rotMaxZ;//Z軸回転の最大(プラス）
    float rotMinZ;//Z軸回転の最大（マイナス）
    const float STOP_VELOCITY_THRESHOLD;//停止と判定する速度の閾値
    XMFLOAT3 acceleration_;//ピンの加速度について
    XMFLOAT3 force_;//ピンの力
    float mass_;
    const float MIN_ROTATION_SPEED;
    bool pinHit_;//ピンとピンが衝突済みかどうか
    XMFLOAT3 initialPosition_;
    bool isVisible_;//ピンの表示・非表示管理


};

