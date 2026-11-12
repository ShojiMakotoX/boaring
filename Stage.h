#pragma once
#include "Engine\\GameObject.h"
class Stage :
    public GameObject
{
public:
    Stage(GameObject* parent);
    ~Stage();
    void Initialize()override;
    void Update()override;
    void Draw()override;
    void Release()override;
   
    void CheckHitStage();
    void CheckHitBall();

    XMFLOAT3 position_;
    XMFLOAT3 rotate_;
    XMFLOAT3 scale_;

private:
    int hModel_;

};

