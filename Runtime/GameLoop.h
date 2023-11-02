#pragma once

class GameLoop {
public:

	GameLoop();
	~GameLoop();

	void handleEvents();
	void update();
	void render();
	void clean();
	//poopy

};
