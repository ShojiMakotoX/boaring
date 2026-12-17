#include "PinManager.h"
#include "Pin.h"
#include "Score.h"

PinManager::PinManager(GameObject* parent)
	:GameObject(parent,"PinManager"),
	PIN_COUNT(10)
{
}

PinManager::~PinManager()
{
}

void PinManager::Initialize()
{
		
	for (int i = 0;i < PIN_COUNT;i++)
	{
		Pin* pin = new Pin(this);


		pin->Pin::Initialize();

		if (i == 0)
		{
			pin->SetPosition(XMFLOAT3(0.0f, 0.0f, 0.0f));
		}
		if (i == 1)
		{
			pin->SetPosition(XMFLOAT3(0.6f, 0.0f, 1.0f));
		}
		if (i == 2)
		{
			pin->SetPosition(XMFLOAT3(-0.6f, 0.0f, 1.0f));
		}
		if (i == 3)
		{
			pin->SetPosition(XMFLOAT3(-1.2f, 0.0f, 2.0f));
		}
		if (i == 4)
		{
			pin->SetPosition(XMFLOAT3(0.0f, 0.0f, 2.0f));
		}
		if (i == 5)
		{
			pin->SetPosition(XMFLOAT3(1.2f, 0.0f, 2.0f));
		}
		if (i == 6)
		{
			pin->SetPosition(XMFLOAT3(-1.8f, 0.0f, 3.0f));
		}
		if (i == 7)
		{
			pin->SetPosition(XMFLOAT3(-0.6f, 0.0f, 3.0f));
		}
		if (i == 8)
		{
			pin->SetPosition(XMFLOAT3(0.6f, 0.0f, 3.0f));
		}
		if (i == 9)
		{
			pin->SetPosition(XMFLOAT3(1.8f, 0.0f, 3.0f));
		}
		
		pin->SaveInitialPosition();

		pins_.push_back(pin);
		
	}
}

void PinManager::Update()
{

	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->UpdateSub();
	}

	for (int i = 0;i < PIN_COUNT;i++)
	{
		
		for (int j = i + 1;j < PIN_COUNT;j++)
		{
			if (pins_[i]->IsVisible() && pins_[j]->IsVisible())
			{
				pins_[i]->Collision(pins_[j]);
				pins_[j]->Collision(pins_[i]);
			}
			
		}
	}

	for (int i = 0;i < PIN_COUNT;i++)
	{
		if (pins_[i]->IsDown())
		{
			//倒れたピンに関しての処理
			pins_[i]->Hide();
		}
	}

	//Score取得
	Score* score = dynamic_cast<Score*>(FindObject("Score"));

	if (score == nullptr)
	{
		return;
	}
}

void PinManager::Draw()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->DrawSub();
	}
}

void PinManager::Release()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->ReleaseSub();
		delete pins_[i];//メモリを空に
	}
	pins_.clear();
}

void PinManager::Reset()
{
	for (int i = 0;i < PIN_COUNT;i++)
	{
		pins_[i]->Reset();
	}
}

bool PinManager::IsMoving()
{
	//ピンが動いている間はTrue,全てが止まったらfalseを返す
	for (int i = 0;i < PIN_COUNT;i++)
	{
		if (pins_[i]->IsMoving())
		{
			return true;
		}
	}
	return false;
}

vector<Pin*> PinManager::GetPins()
{
	return pins_;
}

