#pragma once


class Game {
private:
    Game(){};
public:
    static Game& instance();
    void GameInitialize();
    void GameFinalize();
    void GameUpdate();
    void GameRender();
    void GameRenderUI();
    void reset();
    int debug = 0;
	long fps = 0;
};


