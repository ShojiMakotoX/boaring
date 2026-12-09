#include "Pin.h"
#include "Engine\\Model.h"
#include "Ball.h"
#include <DirectXMath.h>

Pin::Pin(GameObject* parent)
	:GameObject(parent, "Pin"),
	hModel_(-1),
	pinHitState_(-1),
	strength_(0.25f),
	velocity_{ 0.0f,0.0f,0.0f },
	decel(0.9f),
	rotstrength_(1.0f),
	rotMaxX(75.0f),
	rotMaxZ(60.0f),
	rotMinZ(-60.0f),
	sideHitThreshold_(0.3f),
	STOP_VELOCITY_THRESHOLD(0.001f),
	acceleration_{ 0.0f,0.0f,0.0f },
	force_{0.0f,0.0f,0.0f},
	mass_{1.0f},
	MIN_ROTATION_SPEED{1.0f}
{
}

Pin::~Pin()
{
}

void Pin::Initialize()
{
	hModel_ = Model::Load("Pin.fbx");
	transform_.position_ = { 0.0f,0.0f,0.0f };
	transform_.rotate_ = { 0.0f,0.0f,0.0f };
	transform_.scale_ = { 1.0f,1.0f,1.0f };
	BoxCollider* collision = new BoxCollider(XMFLOAT3(0.0f,0.75f,0.0f),XMFLOAT3(1.0f,1.5f,1.0f));
	AddCollider(collision);
	isHit_ = false;
	pinHit_ = false;
	
}

void Pin::Update()
{
	//ボールとピンが当たったときの動き
	if (isHit_ == true)
	{
		HitBall();
		
	}
}

void Pin::Draw()
{
	
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Pin::Release()
{
}

void Pin::OnCollision(GameObject* pTarget)
{
	//オブジェクト取得
	Ball* ball = dynamic_cast<Ball*>(pTarget);

	Pin* pin = dynamic_cast<Pin*>(pTarget);

	if (ball != nullptr)
	{
		float power = ball->GetThrowPower();

		if (ball != nullptr && isHit_ == false)
		{
			this->BallKnockBack(ball,power);
			isHit_ = true;
		}
	}

	

	if (pin != nullptr)
	{
		XMFLOAT3 otherVelocity = pin->GetVelocity();

		velocity_.x += otherVelocity.x;
		velocity_.y += otherVelocity.y;
		velocity_.z += otherVelocity.z;
	}

	
}

void Pin::BallKnockBack(GameObject* pTarget)
{
	//ボールの位置
	XMFLOAT3 ballPos = pTarget->GetPosition();

	//ピンの位置
	XMFLOAT3 pinPos = this->GetPosition();

	XMFLOAT3 impactVelocity;

	//目的地から、現在地の座標を引いて、座標を求める
	float dx = pinPos.x - ballPos.x;
	float dy = pinPos.y - ballPos.y;
	float dz = pinPos.z - ballPos.z;

	//ベクトル作成
	XMVECTOR direction = XMVectorSet(dx, dy, dz, 0.0f);
	//正規化する
	direction = XMVector3Normalize(direction);
	//強さをかける
	direction = XMVectorScale(direction,strength_);

	
	XMStoreFloat3(&impactVelocity, direction);

	CommonKnockBack(this, impactVelocity);



	
}

void Pin::PinKnockBack(GameObject* pTarget)
{
	//ピンの位置
	XMFLOAT3 pinPos1 = pTarget->GetPosition();
	XMFLOAT3 pinPos2 = this->GetPosition();

	//ピンの速度ベクトル持ってくる
	

	//目的地から、現在地の座標を引いて、座標を求める
	float dx = pinPos2.x - pinPos1.x;
	float dy = pinPos2.y - pinPos1.y;
	float dz = pinPos2.z - pinPos1.z;

	XMFLOAT3 impactVelocity;
	//ベクトル作成
	XMVECTOR direction = XMVectorSet(dx, dy, dz, 0.0f);
	//正規化する
	direction = XMVector3Normalize(direction);
	//強さをかける
	direction = XMVectorScale(direction, impactVelocity);

	XMStoreFloat3(&impactVelocity, direction);

	CommonKnockBack(this, impactVelocity);
	
}

void Pin::CommonKnockBack(GameObject* pTarget, XMFLOAT3 impactVelocity)
{
	//ベクトル作成
	XMVECTOR direction = XMVectorSet(dx, dy, dz, 0.0f);
	//正規化する
	direction = XMVector3Normalize(direction);
	

	XMStoreFloat3(&force_, direction);
	acceleration_.x = force_.x / mass_;
	acceleration_.y = force_.y / mass_;
	acceleration_.z = force_.z / mass_;

	//加速についての情報
	velocity_.x += acceleration_.x;
	velocity_.y += acceleration_.y;
	velocity_.z += acceleration_.z;

	if (rotstrength_ < MIN_ROTATION_SPEED)
	{
		rotstrength_ = MIN_ROTATION_SPEED;
	}


	if (dx <= -sideHitThreshold_)
	{
		pinHitState_ = HitRight;
	}
	else if (dx >= sideHitThreshold_)
	{
		pinHitState_ = HitLeft;
	}
	else
	{
		pinHitState_ = HitFront;
	}
}

void Pin::HitBall()
{
	//物理演算の距離についての情報
	transform_.position_.x += velocity_.x;
	transform_.position_.y += velocity_.y;
	transform_.position_.z += velocity_.z;

	switch (pinHitState_)
	{
	case HitRight:
		//ピンの回転についての情報
		if (transform_.rotate_.x < rotMaxX)
		{
			transform_.rotate_.x += rotstrength_;
		}
		else if (transform_.rotate_.x > rotMaxX)
		{
			transform_.rotate_.x = rotMaxX;
		}

		if (transform_.rotate_.z < rotMaxZ)
		{
			transform_.rotate_.z += rotstrength_;
		}
		else if (transform_.rotate_.z > rotMaxZ)
		{
			transform_.rotate_.z = rotMaxZ;
		}
		break;
	case HitFront:
		//ピンの回転についての情報
		if (transform_.rotate_.x < rotMaxX)
		{
			transform_.rotate_.x += rotstrength_;
		}
		else if (transform_.rotate_.x > rotMaxX)
		{
			transform_.rotate_.x = rotMaxX;
		}
		break;
	case HitLeft:
		//ピンの回転についての情報
		if (transform_.rotate_.x < rotMaxX)
		{
			transform_.rotate_.x += rotstrength_;
		}
		else if (transform_.rotate_.x > rotMaxX)
		{
			transform_.rotate_.x = rotMaxX;
		}

		if (transform_.rotate_.z > rotMinZ)
		{
			transform_.rotate_.z -= rotstrength_;
		}
		else if (transform_.rotate_.z < rotMinZ)
		{
			transform_.rotate_.z = rotMinZ;
		}
		break;
	}

	velocity_.x *= decel;
	velocity_.y *= decel;
	velocity_.z *= decel;

	if (abs(velocity_.x) < STOP_VELOCITY_THRESHOLD)
	{
		velocity_.x = 0.0f;
	}
	if (abs(velocity_.y) < STOP_VELOCITY_THRESHOLD)
	{
		velocity_.y = 0.0f;
	}if (abs(velocity_.z) <STOP_VELOCITY_THRESHOLD)
	{
		velocity_.z = 0.0f;
	}



}

bool Pin::IsMoving()
{
	if (velocity_.x != 0.0f ||
		velocity_.y != 0.0f ||
		velocity_.z != 0.0f)
	{
		return true;
	}

	//ピンごとの回転によって停止を判断する
	switch (pinHitState_)
	{
	case HitRight:
	{
		if (transform_.rotate_.x < rotMaxX || transform_.rotate_.z <rotMaxZ)
		{
			return true;
		}
		
	}
	break;
	case HitFront:
	{
		if (transform_.rotate_.x < rotMaxX)
		{
			return true;
		}
		
	}
	break;
	case HitLeft:
	{
		if (transform_.rotate_.x < rotMaxX || transform_.rotate_.z > rotMinZ)
		{
			return true;
		}
		
	}
	break;

	}

	return false;
}



