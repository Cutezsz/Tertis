#pragma once

#include <easyx.h>
#include <graphics.h>
#include "Game.h"

class Block
{
public:
	Block(Game& game, int x = (MAP_WIDTH - 4) / 2, int y = 0);		// 构造函数，默认方块生成在地图中心
public:
	bool move(int dir = 0);	// 方块下落，dir为下左右方向， 返回false表示继续，true表示触底
	void draw_block(); 	// 绘制方块
	void clear_moving_block();	// 清除移动方块轨迹，每次方块下落时调用
	void add_block_to_map();	// 将移动方块添加到地图中
	void rotate();	// 旋转方块 0左1右
	bool is_touched() const;		// 碰撞检测
	static void generate_block();		// 生成新的方块
	void set_block_position(int x = (MAP_WIDTH - 4) / 2, int y = 0);	// 设置方块位置
	void rand_block_type();	// 随机生成方块类型

	void operator=(const Block& block);	// 重载赋值运算符

private:
	int x, y;		// 方块的坐标
	int block_type;	// 方块的类型
	COLORREF block_color;	// 方块的颜色
	Game& game;

	static bool block_shape[7][4][4];	// 一共七种方块形状，最多占4*4格子
	bool now_block_shape[4][4];	// 当前方块的形状
	bool turn_direction = false; // 记录顺时针还是逆时针旋转，0表示向左，1表示向右
};
