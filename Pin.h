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

private:
    int hModel_;
};

