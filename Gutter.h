#pragma once
#include "Engine\\GameObject.h"
class Gutter :
    public GameObject
{
public:
    Gutter(GameObject* parent);
    ~Gutter();
    void Initialize()override;
    void Update()override;
    void Release()override;
    void Draw()override;

    XMFLOAT3 position_;
    XMFLOAT3 rotate_;
    XMFLOAT3 scale_;

    

private:
    int hModelLeft_;
    int hModelRight_;

    Transform transformLeft_;
    Transform transformRight_;
};

