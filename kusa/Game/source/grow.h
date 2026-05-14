#pragma once
#include <GWLib.h>
#include "Sound/soundManager.h"
#include "Map/map.h"
#include "Operation.h"
#include "Sprite/Plant/grower.h"
#include "Sprite/Plant/Root/root.h"
#include "Sprite/Plant/Stem/stem.h"
#include "Sprite/Plant/Leave/leave.h"

void setPredictionLinePic(int pic);
int getPredictionLinePic();
void secureRoute();
void selectRootButton(bool& first_touch);
void selectStemButton(bool& first_touch);
void selectLeaveButton(bool& first_touch);
void startDrag();
void draging();
void cancelDrag();
void decideTile();
void predictionSquare(int x, int y);
bool canEnter(std::string s1, int col, int row, Grower grower);
bool canEnter(std::string s1, std::string s2, int col, int row, Grower grower);