#include "grow.h"
#include "suction.h"
int predictionLine = -1;
void setPredictionLinePic(int pic) {
	predictionLine = pic;
}

int getPredictionLinePic() {
	return predictionLine;
}
void selectRootButton(bool& first_touch) {
	Operation::instance().mouse.click_mode = 1;
	first_touch = false;
	PlaySE(getWoodButtonSE(), false, 0.3F);
}
void selectStemButton(bool& first_touch) {
	Operation::instance().mouse.click_mode = 2;
	first_touch = false;
	PlaySE(getWoodButtonSE(), false, 0.3F);
}
void selectLeaveButton(bool& first_touch) {
	Operation::instance().mouse.click_mode = 3;
	first_touch = false;
	PlaySE(getWoodButtonSE(), false, 0.3F);
}
void startDrag() {
	Operation& operation = Operation::instance();
	Player& player = Player::instance();
	Map& map = Map::instance();
	int mouseCol = operation.nowVec.mapY / 32;
	int mouseRow = operation.nowVec.mapX / 32;
	Root root;
	Stem stem;
	Leave leave;
	if ((operation.mouse.click_mode == 1 
		&& canEnter("plant", "root", mouseCol, mouseRow, root))
		|| (operation.mouse.click_mode == 2 
			&& canEnter("plant", "stem", mouseCol, mouseRow, stem))
		|| (operation.mouse.click_mode == 3 
			&& canEnter("leave", "stem", mouseCol, mouseRow, leave))) {
		stackTile.push({ mouseRow,mouseCol });
		map.tileMap[mouseCol][mouseRow]->temporaryBlock = true;
		predictionPlaces.push_back({ mouseRow,mouseCol });
		operation.isDrag = true;
	}
}
void draging() {
	Operation& operation = Operation::instance();
	if (operation.isDrag) {
		float dx = operation.nowVec.mapX - operation.keepVec.mapX;
		float dy = operation.nowVec.mapY - operation.keepVec.mapY;
		int steps = myPythagoras(dx, dy) / 8.0F;
		for (int i = 0; i < steps; i++) {
			auto [divideX, divideY] = myLerp(operation.keepVec, operation.nowVec, steps);
			predictionSquare((operation.keepVec.mapX + divideX * i), (operation.keepVec.mapY + divideY * i));
		}
		predictionSquare(operation.nowVec.mapX, operation.nowVec.mapY);
	}
}
void cancelDrag() {
	Operation& operation = Operation::instance();
	Map& map = Map::instance();
	operation.isDrag = false;
	operation.mouse.click_mode = 0;
	predictionPlaces = std::vector<std::pair<int, int>>();
	while (!stackTile.empty()) {
		auto [row, col] = stackTile.front();
		stackTile.pop();
		map.tileMap[col][row]->temporaryBlock = false;
	}
}
void decideTile() {
	Operation& operation = Operation::instance();
	Map& map = Map::instance();
	Player& player = Player::instance();
	if (operation.mouse.click_mode == 0 || !operation.isDrag) return;
	operation.isDrag = false;
	Root root_cost;
	Stem stem_cost;
	Leave leave_cost;
	int loop_num = stackTile.size();
	std::vector<std::pair<int, int>> saveArray = std::vector<std::pair<int, int>>();
	int cumulativeWater = 0;
	int cumulativeLight = 0;
	predictionPlaces = std::vector<std::pair<int, int>>();
	for (int i = 0;i < loop_num;i++) {
		auto [row, col] = stackTile.front();
		saveArray.push_back({ row,col });
		stackTile.pop();
		map.tileMap[col][row]->temporaryBlock = false;
		switch (operation.mouse.click_mode) {
		case 1:
			cumulativeWater += root_cost.cost_water;
			cumulativeLight += root_cost.cost_light;
			break;
		case 2:
			cumulativeWater += stem_cost.cost_water;
			cumulativeLight += stem_cost.cost_light;
			break;
		case 3:
			cumulativeWater += leave_cost.cost_water;
			cumulativeLight += leave_cost.cost_light;
			break;
		}
	}
	if (player.water - cumulativeWater <= 0 || player.light - cumulativeLight <= 0) {
		PlaySE(getErrorSE(), false, 0.3F);
		return;
	}
	PlaySE(getGrowSE(), false, 0.1F);
	for (int i = 0;i < loop_num;i++) {
		auto [row, col] = saveArray[i];
		if (operation.mouse.click_mode == 1 && canEnter("plant", "root", col, row, root_cost)) {
			player.water -= root_cost.cost_water;
			player.light -= root_cost.cost_light;
			Root* root = new Root();
			root->mapX = map.tileMap[col][row]->mapX;
			root->mapY = map.tileMap[col][row]->mapY;
			root->x = map.tileMap[col][row]->x;
			root->y = map.tileMap[col][row]->y;
			root->width = map.tileMap[col][row]->width;
			root->height = map.tileMap[col][row]->height;
			root->handle = RootMaster::instance().temp_root[0];
			root->kind = "root";
			if (map.tileMap[col][row]->kind == "diamond") player.hasDiamond++;
			player.score++;
			map.tileMap[col][row] = root;
			player.haveRoots.push_back({ row,col });
		}
		if (operation.mouse.click_mode == 2 && canEnter("plant", "stem", col, row, stem_cost)) {
			player.water -= stem_cost.cost_water;
			player.light -= stem_cost.cost_light;
			Stem* stem = new Stem();
			stem->mapX = map.tileMap[col][row]->mapX;
			stem->mapY = map.tileMap[col][row]->mapY;
			stem->x = map.tileMap[col][row]->x;
			stem->y = map.tileMap[col][row]->y;
			stem->width = map.tileMap[col][row]->width;
			stem->height = map.tileMap[col][row]->height;
			stem->handle = StemMaster::instance().temp_stem[0];
			stem->kind = "stem";
			if (map.tileMap[col][row]->kind == "diamond") player.hasDiamond++;
			player.score++;
			map.tileMap[col][row] = stem;
			player.haveStems.push_back({ row,col });
		}
		if (operation.mouse.click_mode == 3 && canEnter("leave", "stem", col, row, leave_cost)) {
			player.water -= leave_cost.cost_water;
			player.light -= leave_cost.cost_light;
			Leave* leave = new Leave();
			leave->mapX = map.tileMap[col][row]->mapX;
			leave->mapY = map.tileMap[col][row]->mapY;
			leave->x = map.tileMap[col][row]->x;
			leave->y = map.tileMap[col][row]->y;
			leave->width = map.tileMap[col][row]->width;
			leave->height = map.tileMap[col][row]->height;
			leave->handle = LeaveMaster::instance().temp_leave;
			leave->kind = "leave";
			if (map.tileMap[col][row]->kind == "diamond") player.hasDiamond++;
			player.score++;
			map.tileMap[col][row] = leave;
			player.haveLeaves.push_back({ row,col });
		}
	}
	secureRoute();
}
void predictionSquare(int x, int y) {
	Map& map = Map::instance();
	Player& player = Player::instance();
	Operation& operation = Operation::instance();
	int mouseCol = (int)(y / 32);
	int mouseRow = (int)(x / 32);
	if (!map.tileMap[mouseCol][mouseRow]->temporaryBlock) {
		Root root;
		Stem stem;
		Leave leave;
		if ((operation.mouse.click_mode == 1 && canEnter("plant", "root", mouseCol, mouseRow, root))
			|| (operation.mouse.click_mode == 2 && canEnter("plant", "stem", mouseCol, mouseRow, stem))
			|| (operation.mouse.click_mode == 3 && canEnter("leave", "stem", mouseCol, mouseRow, leave))) {
			stackTile.push({ mouseRow,mouseCol });
			map.tileMap[mouseCol][mouseRow]->temporaryBlock = true;
			predictionPlaces.push_back({ mouseRow,mouseCol });
		}
	}
}
void secureRoute() {
	Player& player = Player::instance();
	Map& map = Map::instance();
	bool visited[WORLD_COL][WORLD_ROW];
	std::memset(visited, false, sizeof(visited));
	std::queue<std::pair<int, int>> queue;
	player.connectMaterials.clear();
	queue.push({ WORLD_COL / 2,WORLD_ROW / 2 });
	visited[WORLD_COL / 2][WORLD_ROW / 2] = true;
	int dx[4] = { 1, -1, 0, 0 };
	int dy[4] = { 0, 0, 1, -1 };
	player.haveLeaves.clear();
	player.haveStems.clear();
	player.haveRoots.clear();
	while (!queue.empty()) {
		auto [x, y] = queue.front();
		queue.pop();
		if (map.tileMap[y][x]->kind == "root") {
			auto [handle, rotate] = rootConnection(x, y);
			map.tileMap[y][x]->handle = RootMaster::instance().temp_root[handle];
			map.tileMap[y][x]->rotate = rotate;
			player.haveRoots.push_back({ x,y });
		}
		if (map.tileMap[y][x]->kind == "stem") {
			auto [handle, rotate] = stemConnection(x, y);
			map.tileMap[y][x]->handle = StemMaster::instance().temp_stem[handle];
			map.tileMap[y][x]->rotate = rotate;
			player.haveStems.push_back({ x, y });
		}
		if (map.tileMap[y][x]->kind == "leave") {
			player.haveLeaves.push_back({ x,y });
		}
		for (int i = 0;i < 4;i++) {
			int nx = x + dx[i];
			int ny = y + dy[i];
			if (nx < 0 || nx >= WORLD_ROW || ny < 0 || ny >= WORLD_COL) continue;
			if (visited[ny][nx]) continue;
			if (map.tileMap[ny][nx]->kind == "air") continue;
			if (map.tileMap[ny][nx]->kind == "water")
			{
				for (int j = 0;j < 4;j++) {
					int nnx = nx + dx[j];
					int nny = ny + dy[j];
					if (nnx < 0 || nnx >= WORLD_ROW || nny < 0 || nny >= WORLD_COL) continue;
					if (map.tileMap[nny][nnx]->kind != "root") continue;
					player.connectMaterials.push_back({ nx,ny });
					break;
				}
			}
			if (map.tileMap[ny][nx]->kind == "light")
			{
				for (int j = 0;j < 4;j++) {
					int nnx = nx + dx[j];
					int nny = ny + dy[j];
					if (nnx < 0 || nnx >= WORLD_ROW || nny < 0 || nny >= WORLD_COL) continue;
					if (map.tileMap[nny][nnx]->kind != "leave") continue;
					player.connectMaterials.push_back({ nx,ny });
					break;
				}
			}
			//DistanceToSeed‚ð‚à‚Æ‚ß‚é
			int shortestDistance = 10000;
			for (int j = 0; j < 4; j++) {
				int nnx = nx + dx[j];
				int nny = ny + dy[j];
				if (nnx < 0 || nnx >= WORLD_ROW || nny < 0 || nny >= WORLD_COL) continue;
				if (map.tileMap[nny][nnx]->getDistanceToSeed() == -1) continue;
				if (map.tileMap[nny][nnx]->kind == "water")continue;
				if (map.tileMap[nny][nnx]->kind == "light")continue;
				if (map.tileMap[nny][nnx]->kind == "root"
					&& (map.tileMap[ny][nx]->kind == "stem" || map.tileMap[ny][nx]->kind == "leave"))continue;
				if (map.tileMap[nny][nnx]->kind == "stem"
					&& (map.tileMap[ny][nx]->kind == "root"))continue;
				if (map.tileMap[nny][nnx]->kind == "leave"
					&& map.tileMap[ny][nx]->kind == "root")continue;
				if (shortestDistance > map.tileMap[nny][nnx]->getDistanceToSeed()) {
					shortestDistance = map.tileMap[nny][nnx]->getDistanceToSeed();
				}
			}
			map.tileMap[ny][nx]->setDistanceToSeed(shortestDistance + 1);
			visited[ny][nx] = true;
			if(map.tileMap[ny][nx]->kind == "leave"
				|| map.tileMap[ny][nx]->kind == "stem"
				|| map.tileMap[ny][nx]->kind == "root"
				|| map.tileMap[ny][nx]->kind == "plant")queue.push({nx,ny});
		}
	}
}
bool canEnter(std::string s1, std::string s2, int col, int row, Grower grower) {
	Player& player = Player::instance();
	Map& map = Map::instance();
	if (row < 0 || row >= WORLD_ROW || col < 0 || col >= WORLD_COL) return false;
	if (map.tileMap[col][row]->kind != "air" && map.tileMap[col][row]->kind != "diamond")return false;
	if (player.water - grower.cost_water <= 0 || player.light - grower.cost_light <= 0) return false;
	int dx[4]{ 1,-1,0,0 };
	int dy[4]{ 0,0,1,-1 };
	for (int i = 0;i < 4;i++) {
		if (row + dx[i] < 0 || row + dx[i] >= WORLD_ROW || col + dy[i] < 0 || col + dy[i] >= WORLD_COL) continue;
		if (((map.tileMap[col + dy[i]][row + dx[i]]->kind == s1
			|| map.tileMap[col + dy[i]][row + dx[i]]->kind == s2)
			&& (player.haveRoots.end() != std::find(player.haveRoots.begin(), player.haveRoots.end(), std::pair{ row + dx[i],col + dy[i] })
				|| player.haveStems.end() != std::find(player.haveStems.begin(), player.haveStems.end(), std::pair{ row + dx[i],col + dy[i] })
				|| player.haveLeaves.end() != std::find(player.haveLeaves.begin(), player.haveLeaves.end(), std::pair{ row + dx[i],col + dy[i] })
			|| (col + dy[i] == WORLD_COL / 2 && row + dx[i] == WORLD_ROW / 2)))
			|| map.tileMap[col + dy[i]][row + dx[i]]->temporaryBlock) return true;
	}
	return false;
}

bool canEnter(std::string s1, int col, int row, Grower grower) {
	Player& player = Player::instance();
	Map& map = Map::instance();
	if (row < 0 || row >= WORLD_ROW || col < 0 || col >= WORLD_COL) return false;
	if (map.tileMap[col][row]->kind != "air" && map.tileMap[col][row]->kind != "diamond")return false;
	if (player.water - grower.cost_water > 0 && player.light - grower.cost_light > 0) return false;
	int dx[4]{ 1,-1,0,0 };
	int dy[4]{ 0,0,1,-1 };
	for (int i = 0;i < 4;i++) {
		if (row + dx[i] < 0 || row + dx[i] >= WORLD_ROW || col + dy[i] < 0 || col + dy[i] >= WORLD_COL) continue;
		if ((map.tileMap[col + dy[i]][row + dx[i]]->kind == s1
			&& (player.haveRoots.end() != std::find(player.haveRoots.begin(), player.haveRoots.end(), std::pair{ row + dx[i],col + dy[i] })
			    || player.haveStems.end() != std::find(player.haveStems.begin(), player.haveStems.end(), std::pair{ row + dx[i],col + dy[i] })
				|| player.haveLeaves.end() != std::find(player.haveLeaves.begin(), player.haveLeaves.end(), std::pair{ row + dx[i],col + dy[i] })
				|| (col + dy[i] == WORLD_COL / 2 && row + dx[i] == WORLD_ROW / 2)))
			|| map.tileMap[col + dy[i]][row + dx[i]]->temporaryBlock) return true;
	}
	return false;
}