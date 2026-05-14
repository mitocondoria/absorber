#include "eventManager.h"
#include "event.h"
#include "some/rain.h"
#include "some/sunny.h"
#include "some/thunderstorm.h"
#include <stdlib.h>
#include <memory>
#include "../Sound/soundManager.h"
EventManager& EventManager::instance() {
	static EventManager eventManager;
	return eventManager; 
}
void EventManager::decideEvent(std::unique_ptr<Event>& eventP) {
	if (isExecuting) {
		isExecuting = eventP->execute();
		return;
	}
	if (Time::instance().timer % (eventConfirmedCooltime + eventUnConfirmedCooltime) != 0)return;
	switch(
		rand() % 3 + 1
		) {
	case 1:
		eventP = std::make_unique<Rain>();
		isExecuting = true;
		eventP->logPicture = rainLog;
		StopSE(getBackgroundSE());
		PlaySE(getRainSE(), true, 0.1F);
		setBackgroundSE(getRainSE());
		break;
	case 2:
		eventP = std::make_unique<Sunny>();
		isExecuting = true;
		eventP->logPicture = sunnyLog;
		StopSE(getBackgroundSE());
		PlaySE(getSunnySE(), true, 0.1F);
		setBackgroundSE(getSunnySE());
		break;
	case 3:
		eventP = std::make_unique<Thunderstorm>();
		isExecuting = true;
		eventP->logPicture = thunderstormLog;
		StopSE(getBackgroundSE());
		PlaySE(getRainSE(), true, 0.1F);
		setBackgroundSE(getRainSE());
		break;
	}
	PlaySE(getMessageSE(), false, 0.5F);
}
void EventManager::setUnCofirmedCooltime() {
	eventUnConfirmedCooltime = rand() % maxEventUnConfirmedCooltime + 1;
}