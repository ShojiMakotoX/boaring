#include "Ball.h"
#include "Engine\\Model.h"
#include "Engine\\Input.h"
#include "PinManager.h"

Ball::Ball(GameObject* parent)
	:GameObject(parent, "Ball"),
	hModel_(-1),
	position_{ 0.0f,0.0f,0.0f },
	rotate_{ 0.0f,0.0f,0.0f },
	scale_{ 1.0f,1.0f,1.0f },
	ballState_(-1),
	speed_(0.0f),
	accel_(0.0f),
	maxSpeed_(0.0f),
	ballThrow_(2),
	ballMax_(20.0f)
{
}

Ball::~Ball()
{
}

void Ball::Initialize()
{
	hModel_ = Model::Load("Ball.fbx");
	transform_.position_ = { 0.0f,1.5f,-7.0f };
	ballState_ = IDLE;
	speed_ = 0.005f;
	accel_ = 0.005f;
	maxSpeed_ = 0.5f;
	
	SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0.0f, 0), 0.5f);
	AddCollider(collision);
}

void Ball::Update()
{
	switch (ballState_)
	{
	case IDLE:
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
	case THROW:
		accel_+= 0.005f;//投げる強さを管理したい
		if (accel_ > maxSpeed_)
		{
			accel_ = maxSpeed_;
		}
		if (Input::IsKeyUp(DIK_SPACE))
		{
			ballState_ = PITCH;
		}
		break;
	case PITCH:
	{
		transform_.position_.z += speed_+accel_;

		if (transform_.position_.z >= ballMax_)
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
			transform_.position_ = { 0.0f,1.5f,-7.0f };
			ballState_ = IDLE;
			accel_ = 0.05f;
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
