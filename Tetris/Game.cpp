#include "Game.h"
#include <easyx.h>
#include <graphics.h>

void Game::draw_game()
{
	// 画游戏边框
	roundrect(10, 10, 340, 430, 10, 10);
	// 画游戏区域 直角矩形
	rectangle(20, 20, 220, 420);

	setfillcolor(LIGHTCYAN);	// 如果方块落下了填充青色
	for (int i = 0; i < MAP_WIDTH; i++) {
		for (int j = 0; j < MAP_HEIGHT; j++) {
			if (map[i][j])
			{
				// 确定矩形坐标
				int rect_x = 20 + 20 * i, 
					rect_y = 20 + 20 * j;
				// 填色
				fillrectangle(rect_x, rect_y, rect_x + 20, rect_y + 20);
			}
		}
	}
}

void Game::draw_menu()
{
	// 设置左侧菜单字体
	LOGFONT font;
	gettextstyle(&font);		// 获取字体
	
	font.lfHeight = 30;		// 设置字高
	wcscpy_s(font.lfFaceName, _T("微软雅黑"));	// 设置字体
	font.lfQuality = DEFAULT_QUALITY;	// 设置字体输出精度为默认
	
	settextstyle(&font);		// 命令当前窗口使用字体font
	settextcolor(BLACK);		// 设置字体颜色为黑色

	// 绘制提示：下一方块
	outtextxy(235, 20, L"Next");
	rectangle(240, 60, 320, 140);	// 绘制下一个方块的边界框
	
	font.lfHeight = 20;		// 把字体变小点
	settextstyle(&font);	// 应用更改
	
	// 绘制分数
	wchar_t menu_text_str[40];	// 保存要显示的字符串
	wsprintf(menu_text_str, L"Score: %d", this->score);
	outtextxy(230, 150, menu_text_str);

	// 绘制时间
	wsprintf(menu_text_str, L"Time: %d", this->game_time);
	outtextxy(230, 175, menu_text_str);

	// 绘制操作提示
	font.lfHeight = 40;
	settextcolor(RED);
	settextstyle(&font);
	outtextxy(234, 250, L"Tetris");
}

bool Game::check_line(int line_id) const
{
	// 遍历第line_id行，如果全是1就返回true
	for (int i = 0; i < MAP_WIDTH; i++) {
		if (!map[i][line_id]) return false;
	}
	return true;
}

void Game::clear_line()
{
	// 循环检测每行是否可以消除
	int will_clear_line = -1;

	for (int j = 0; j < MAP_HEIGHT; j++) {
		if (check_line(j)) {
			will_clear_line = j;
			break;
		}
	}

	if (will_clear_line != -1) 
	{		// 将will_clear_line上方的所有行向下移动一格
		for (int i = will_clear_line; i > 0; i--) {
			for (int j = 0; j < MAP_WIDTH; j++) {
				map[j][i] = map[j][i - 1];
			}
		}

		this->score += 10;	// 消除一行加10分
	}
	this->draw_menu();		// 更新
}

void Game::update_time()
{
	game_time += 500;	// 每次调用增加500ms，加上游戏延迟500ms就是1s
}

void Game::set_map(int x, int y, bool state)
{
	map[x][y] = state;
}

bool Game::get_map(int x, int y)
{
	return map[x][y];
}
