#include "Block.h"

bool Block::block_shape[7][4][4] = { false };	// 初始化方块形状数据

Block::Block(Game& game, int x, int y)
	: x(x), y(y), game(game)	// 初始化方块位置
{
	block_type = rand() % 7;	// 随机生成一个方块类型

	// 根据类型变换颜色
	switch (block_type)
	{
	case 0:
		block_color = LIGHTBLUE;
		break;
	case 1:
		block_color = LIGHTRED;
		break;
	case 2:
		block_color = LIGHTGREEN;
		break;
	case 3:
		block_color = BROWN;
		break;
	case 4:
		block_color = LIGHTBLUE;
		break;
	case 5:
		block_color = YELLOW;
		break;
	case 6:
		block_color = LIGHTMAGENTA;
		break;
	default:
		break;
	}

	// 更新当前方块为对应形状
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			now_block_shape[i][j] = block_shape[block_type][i][j];
		}
	}
	turn_direction = true;		// 默认顺时针旋转
}

bool Block::move(int dir)
{
	switch (dir)
	{
	case 0:
		y++;
		if (is_touched()) {
			y--;	// 防止越界
			return true;
		}
		break;
	case 1:
		x--;
		if (is_touched()) {
			x++;
		}
		break;
	case 2:
		x++;
		if (is_touched()) {
			x--;
		}
		break;
	}

	return false;	// 没有撞到底下，返回false
}

void Block::draw_block()
{
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			// 形状状态为1，且不能越界，再绘制
			if (now_block_shape[i][j] && j + y >= 0) {
				setfillcolor(this->block_color);
				int rect_x = 20 + 20 * (x + i),
					rect_y = 20 + 20 * (y + j);
				fillrectangle(rect_x, rect_y, rect_x + 20, rect_y + 20);
			}
		}
	}
}

void Block::clear_moving_block()
{		// 清楚轨迹，就是把之前方块所在位置画成白色
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			if (now_block_shape[i][j]) {
				// 默认白色
				int rect_x = 20 + 20 * (x + i),
					rect_y = 20 + 20 * (y + j);
				// 清楚方块
				clearrectangle(rect_x, rect_y, rect_x + 20, rect_y + 20);
			}
		}
	}
}

void Block::add_block_to_map()
{
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			if (now_block_shape[i][j]) {
				game.set_map(x + i, y + j, true);		// 设置地图状态为有方块
			}
		}
	}
}

void Block::rotate()
{
	if (block_type == 4) return;	// 田字格方块旋转没用

	int tmp = 0;	// 便于交换
	if (turn_direction) {		// 顺时针旋转
		// 四角旋转
		tmp = now_block_shape[0][0];
		now_block_shape[0][0] = now_block_shape[2][0];
		now_block_shape[2][0] = now_block_shape[2][2];
		now_block_shape[2][2] = now_block_shape[0][2];
		now_block_shape[0][2] = tmp;
		// 中心旋转
        tmp = now_block_shape[1][0];
		now_block_shape[1][0] = now_block_shape[0][1];
		now_block_shape[0][1] = now_block_shape[1][2];
        now_block_shape[1][2] = now_block_shape[2][1];
        now_block_shape[2][1] = tmp;
	}
	else {		// 逆时针旋转
		tmp = now_block_shape[0][0];
        now_block_shape[0][0] = now_block_shape[0][2];
        now_block_shape[0][2] = now_block_shape[2][2];
        now_block_shape[2][2] = now_block_shape[2][0];
        now_block_shape[2][0] = tmp;

        tmp = now_block_shape[1][0];
        now_block_shape[1][0] = now_block_shape[0][1];
        now_block_shape[0][1] = now_block_shape[1][2];
        now_block_shape[1][2] = now_block_shape[2][1];
        now_block_shape[2][1] = tmp;
	}

	// 处理特殊情况
	switch (block_type)
	{
	case 0:	// 长条形 ■■■■
		if (now_block_shape[1][3]) {
			now_block_shape[1][3] = false;
            now_block_shape[3][1] = true;
		}
		else {
			now_block_shape[3][1] = true;
            now_block_shape[1][3] = false;
		}
		break;
	case 5:		// Z字型
		/*
		■ ■
		  ■ ■
		*/
		break;
	case 6:
		if (!is_touched()) {
			turn_direction = !turn_direction;		// 旋转方向取反
		}
		break;
	}

	if (is_touched()) {
        turn_direction = !turn_direction;		// 旋转方向取反
		rotate();	// 旋转回去
	}
}

bool Block::is_touched() const
{
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			if (!now_block_shape[i][j]) continue;

			int nx = x + i;
			int ny = y + j;

			// 先检查格子边界（格子坐标，而非像素）
			if (nx < 0 || nx >= MAP_WIDTH || ny >= MAP_HEIGHT) {
				return true;
			}

			// 只在 ny >= 0 时检查地图占用（避免访问负索引）
			if (ny >= 0 && game.get_map(nx, ny)) {
				return true;
			}
		}
	}
	return false;
}

void Block::generate_block()
{
	// 长条
	block_shape[0][1][0] = block_shape[0][1][1] = block_shape[0][1][2] = block_shape[0][1][3] = true;
	// 7形 正
	block_shape[1][0][0] = block_shape[1][1][0] = block_shape[1][1][1] = block_shape[1][1][2] = true;
	// 7形 反
	block_shape[2][2][0] = block_shape[2][1][0] = block_shape[2][1][1] = block_shape[2][1][2] = true;
	// 凸方块
	block_shape[3][1][0] = block_shape[3][0][1] = block_shape[3][1][1] = block_shape[3][2][1] = true;
	// 田字形
	block_shape[4][0][0] = block_shape[4][0][1] = block_shape[4][1][0] = block_shape[4][1][1] = true;
	// z形 正
	block_shape[5][0][0] = block_shape[5][0][1] = block_shape[5][1][1] = block_shape[5][1][2] = true;
	// z形 反
	block_shape[6][0][1] = block_shape[6][0][2] = block_shape[6][1][0] = block_shape[6][1][1] = true;
}

void Block::set_block_position(int x, int y)
{
	this->x = x;
    this->y = y;
}

void Block::rand_block_type()
{		// 初始化，构造函数拿过来用
	block_type = rand() % 7;	// 随机生成一个方块类型

	// 根据类型变换颜色
	switch (block_type)
	{
	case 0:
		block_color = LIGHTBLUE;
		break;
	case 1:
		block_color = LIGHTRED;
		break;
	case 2:
		block_color = LIGHTGREEN;
		break;
	case 3:
		block_color = BROWN;
		break;
	case 4:
		block_color = LIGHTBLUE;
		break;
	case 5:
		block_color = YELLOW;
		break;
	case 6:
		block_color = LIGHTMAGENTA;
		break;
	default:
		break;
	}

	// 更新当前方块为对应形状
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			now_block_shape[i][j] = block_shape[block_type][i][j];
		}
	}
	turn_direction = true;		// 默认顺时针旋转
}

void Block::operator=(const Block& block)
{		// 重载赋值运算符，方便复制方块到Next Block
	x = block.x, y = block.y, 
	block_type = block.block_type, block_color = block.block_color;
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			this->now_block_shape[i][j] = block.now_block_shape[i][j];
		}
	}
}
