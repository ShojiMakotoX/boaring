#pragma once
#include "Engine\\GameObject.h"
#include "Engine\\Text.h"

class Score :
    public GameObject
{
public:
    Score(GameObject* parent);
    ~Score();
    void Initialize()override;
    void Update()override;
    void Draw()override;
    void Release()override;
    void ScoreCount(GameObject* pTarget);

    

    
private:
    int score_;//スコア（得点を加算していくもの）
    int highscore_;//ハイスコア（2回目以降に役立つ）
    int Frame_;//何フレーム投げるか（ボウリングだと10だけど…）
    int pins;//GetPins（）の戻り値を受け取る変数用意
    int isHit_;
    int ballRemain;//残り投げられる投球回数の取得
    int ballCount_;//何回目のボールか（減るよりかは増えるほうが自然な気がする）
    int downPinCount_;//倒れたピンの本数を記録する
    int PinCountMax_;//ピンの最大倒れた数
    int firstBallPins_;//1回目で倒れたピンの数
    int secondBallPins_;//2回目で倒れたピンの数
    int totalPins_;//フレームごとのピンの合計
   
    //何フレーム目かを示す
    int FrameX_;
    int FrameY_;
    //何ボール目かを示す
    int BallX_;
    int BallY_;
    //ピンが倒れた合計を示す
    int PinX_;
    int PinY_;

    Text scoreText_;
    Text pinText_;

};

