#pragma once

#include <easyx.h>
#define MAP_WIDTH 10
#define MAP_HEIGHT 20

class Game
{
public:
	// 画游戏界面
	void draw_game();
	// 画游戏右侧菜单
	void draw_menu();
	// 检测该行是否可以消除
	bool check_line(int line_id) const;
	// 消除该行
	void clear_line();

	// 更新游戏时间
	void update_time();
	// 设置map状态
	void set_map(int x, int y, bool state);
	// 获取map状态
	bool get_map(int x, int y);
private:
	// 地图状态，1是涂色，0是空白
	bool map[MAP_WIDTH][MAP_HEIGHT]{ false };
	// 定义分数和时间
	int score = 0;
	int game_time = 0;
};
