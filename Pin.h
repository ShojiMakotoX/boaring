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

    XMFLOAT3 position_;
    XMFLOAT3 rotate_;
    XMFLOAT3 scale_;

private:
    int hModel_;
};

