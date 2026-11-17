#pragma once
#include "Engine\\GameObject.h"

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
    void KnockBack(GameObject* pTarget);//ピンの吹き飛ばし処理
    void HitBall();

    XMFLOAT3 position_;
    XMFLOAT3 rotate_;
    XMFLOAT3 scale_;

    XMFLOAT3 GetPosition() { return position_; }
    XMFLOAT3 GetRotate() { return rotate_; }
    XMFLOAT3 GetScale() { return scale_; }
    

private:
    int hModel_;
    XMFLOAT3 velocity_;//ピンの移動速度
    bool isHit_;//衝突済みかどうか
    float strength_;//強さ
    XMFLOAT3 direction_;//方向
    float decel;//減速スピード
    float rotstrength_;//回転時の強さ
    float rotMax;
};

