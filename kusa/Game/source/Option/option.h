#pragma once
#include "../Sprite/Button/button.h"
void initOption();
void releaseOption();
void updateOption();
void RenderOption();

Button& getOptionButton();

int getSaveTimer();

void setSaveTimer(int timer);
