#pragma once
#include "Engine\\GameObject.h"
#include <vector>
#include "Pin.h"

using namespace std;

class PinManager :
    public GameObject
{
public:
    PinManager(GameObject* parent);
    ~PinManager();

    void Initialize()override;
    void Update()override;
    void Draw()override;
    void Release()override;

    void Reset();

    bool IsMoving();

    vector <Pin*> GetPins();

private:
    vector<Pin*>pins_;//複数のピンを保持
    const int PIN_COUNT;//最大ピン（最終的には10になる予定（WiiSportsResortみたいに100ピンボウリングはできたらかなぁ）
};

