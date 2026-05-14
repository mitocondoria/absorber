#pragma once
#include "event.h"
#include "../Sprite/object.h"
#include <memory>
class EventManager {
private:
	EventManager(){}
public :
	static EventManager& instance();
	const int eventConfirmedCooltime = 4000;
	int eventUnConfirmedCooltime = 0;
	const int maxEventUnConfirmedCooltime = 200;
	bool isExecuting = false;
	Object benefit;
	Object note;
	Object danger;
	//ÉçÉO
	int thunderstormLog = -1;
	int sunnyLog = -1;
	int rainLog = -1;
	std::unique_ptr<Event> event = nullptr;
	void decideEvent(std::unique_ptr<Event>& eventP);
    void setUnCofirmedCooltime();
};

