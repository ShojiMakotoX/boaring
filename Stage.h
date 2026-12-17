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

    void UpdateScore();
    void ResetScoreUpdateFlag();//集計済みフラグを戻す

    bool CompletedScore();

    XMFLOAT3 position_;
    XMFLOAT3 rotate_;
    XMFLOAT3 scale_;

private:
    int hModel_;
    bool isScoreUpdated_;//スコアを集計済みかどうかを確かめる
    int previousBallState_;//前回の処理の状態を覚えておく変数

};

