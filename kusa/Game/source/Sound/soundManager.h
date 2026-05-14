#pragma once
#include <Sound.h>
#include <GWLib.h>
int getWoodButtonSE();
int getErrorSE();
int getGrowSE();
int getThunderSE();
int getMessageSE();
int getGameOverSE();
int getSunnySE();
int getRainSE();
int getSpreadPaperSE();
void initSE();
void releaseSE();
void setBackgroundSE(int se);
int getBackgroundSE();
void setMasterVolumeSE(int se);
int getMasterVolumeSE();
