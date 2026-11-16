#include "Pin.h"
#include "Engine\\Model.h"
#include "Ball.h"
#include <DirectXMath.h>

Pin::Pin(GameObject* parent)
	:GameObject(parent,"Pin"),hModel_(-1),
	position_{0.0f,0.0f,0.0f},
	rotate_{0.0f,0.0f,0.0f},
	scale_{1.0f,1.0f,1.0f}
{
}

Pin::~Pin()
{
}

void Pin::Initialize()
{
	hModel_ = Model::Load("Pin.fbx");
	transform_.position_ = { 0.0f,0.0f,3.0f };
	SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0.5f, 0), 0.75f);
	AddCollider(collision);
	isHit_ = false;
	strength_ = 0.05f;
	velocity_ = { 0.0f,0.0f,0.0f };
	decel = 0.95f;

	
}

void Pin::Update()
{
	if (isHit_ == true)
	{
		transform_.position_.x += velocity_.x;
		//transform_.position_.y += velocity_.y;
		transform_.position_.z += velocity_.z;

		velocity_.x*= decel;
		velocity_.y *= decel;
		velocity_.z *= decel;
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

	if (ball != nullptr&&isHit_ == false)
	{
		this->KnockBack(ball);
		isHit_ = true;
	}
}

void Pin::KnockBack(GameObject* pTarget)
{
	//ボールの位置
	XMFLOAT3 ballPos = pTarget->GetPosition();

	//ピンの位置
	XMFLOAT3 pinPos = this->GetPosition();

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

	 XMStoreFloat3(&velocity_,direction);
}



