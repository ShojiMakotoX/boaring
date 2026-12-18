#include "Ball.h"
#include "Engine\\Model.h"
#include "Engine\\Input.h"
#include "PinManager.h"
#include "Stage.h"

/// <summary>
/// ボウリングの投げるボールについての処理
/// </summary>
/// <param name="M.Shoji"></param>

Ball::Ball(GameObject* parent)
	:GameObject(parent, "Ball"),
	hModel_(-1),
	position_{ 0.0f,0.0f,0.0f },
	rotate_{ 0.0f,0.0f,0.0f },
	scale_{ 0.0f,0.0f,0.0f },
	ballState_(-1),
	speed_(0.0f),
	throwPower_(0.0f),
	ballThrow_(0),
	ballThrowMax_(0.0f),
	throwPowerAdd_(0.0f),
	ballDistance_(0.0f)
{
}

Ball::~Ball()
{
}

void Ball::Initialize()
{
	hModel_ = Model::Load("Ball.fbx");
	transform_.position_ = { 0.0f,1.5f,-7.0f };
	transform_.scale_ = { 1.0f,1.0f,1.0f };
	ballState_ = IDLE;
	speed_ = 0.0f;
	throwPower_ = 0.0f;
	ballThrow_ = 2;
	ballThrowMax_ = 1.0f;
	throwPowerAdd_ = 0.0085f;
	ballDistance_ = 20.0f;
	
	
	SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0.0f, 0), 0.35f);
	AddCollider(collision);
}

void Ball::Update()
{
	switch (ballState_)
	{
	case IDLE:
	{
		if (Input::IsKey(DIK_RIGHT))
		{
			transform_.position_.x += 0.05f;
		}
		if (Input::IsKey(DIK_LEFT))
		{
			transform_.position_.x -= 0.05f;
		}
		//スペースキーを押したらボールが転がるように（仮）
		if (Input::IsKeyDown(DIK_SPACE))
		{
			//ボールを投げる強さを増やす
			ballState_ = THROW;
			/*transform_.position_.z += 1.0f;*/
		}
		break;
	}
	case THROW:
	{
		throwPower_ += throwPowerAdd_;//投げる強さを管理したい
		if (throwPower_ > ballThrowMax_)
		{
			throwPower_ = ballThrowMax_;
		}
		if (Input::IsKeyUp(DIK_SPACE))
		{
			speed_ = throwPower_;
			ballState_ = PITCH;
		}
		break;
	}
	case PITCH:
	{
		transform_.position_.z += speed_;
		float move = transform_.position_.z - (-7.0f);

		if (move >= ballDistance_)
		{
			ballState_ = THROW_END;
		}
		break;
	}
	case THROW_END:
	{
		PinManager* pinManager = dynamic_cast<PinManager*>(FindObject("PinManager"));

		if (pinManager == nullptr)
		{
			return;
		}
		if (pinManager->IsMoving() == true)
		{

		}
		else
		{
			ballState_ = WAIT_SCORE;
		}
		break;
	}

	case WAIT_SCORE:
	{
		Stage* stage = dynamic_cast<Stage*>(FindObject("Stage"));

		PinManager* pinManager = dynamic_cast<PinManager*>(FindObject("PinManager"));

		if (stage == nullptr)
		{
			return;
		}

		if (pinManager == nullptr)
		{
			return;
		}

		//スコア集計が完了しているかの確認
		if (stage->CompletedScore())
		{
			//ボールを初期値に戻す
			transform_.position_ = { 0.0f,1.5f,-7.0f };
			throwPower_ = 0.0f;
			speed_ = 0.0f;

			ballThrow_--;
			if (ballThrow_ == 0)
			{

				pinManager->Reset();
				ballThrow_ = 2;
			}

			ballState_ = IDLE;
		}


		break;
	}

	}

	
	
}

void Ball::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Ball::Release()
{
}
