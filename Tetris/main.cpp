#include <iostream>
#include "Game.h"
#include "Block.h"
#include <time.h>

int main()
{
	// 游戏窗口创建
	HWND HD = initgraph(350, 440);
	SetWindowText(HD, L"Tetris");

	setbkcolor(WHITE);
	cleardevice();
	setlinecolor(BLACK);

	// 生成数据（方块）
	srand(time(NULL));		// 随机化随机数种子
	Block::generate_block();		// 随机生成一个方块

	// 绘制界面
	Game game;
	game.draw_game();
	game.draw_menu();

	Block block(game);
	Block nxt_block(game, 11, 2);	// 初始位置

	// 记录时间
	clock_t st_time = 0;
	clock_t ed_time = 0;

	nxt_block.draw_block();		// 画出下一个方块

	ExMessage msg;

	// 主循环
	BeginBatchDraw();		// 防止闪屏
	while (true)
	{
		// 游戏界面更新
		block.clear_moving_block();
		clearrectangle(20, 20, 220, 420);	// 先清除一遍，再绘制一遍
		game.draw_game();

		// 按键交互
		while (peekmessage(&msg, EX_KEY) && msg.message == WM_KEYDOWN)		// 如果按下，函数只侦测按键信息
		{
			switch (msg.vkcode)
			{
			case VK_UP:		// ↑ 旋转
				block.rotate();
				break;
			case VK_DOWN:		// ↓ 加速下落
				if (block.move()) {		// 如果可以下落
					block.add_block_to_map();		// 添加到地图
					block = nxt_block;	// 新的方块赋值
					block.set_block_position();

					// 在 下一个方块 区域重新生成下一个
					nxt_block.clear_moving_block();
					nxt_block.set_block_position(11, 2);
					nxt_block.rand_block_type();
					nxt_block.draw_block();

					if (block.is_touched()) {		// 如果新方块生成后立即就触底，则游戏结束
						MessageBox(GetHWnd(), L"Game over!", L"Tip", MB_ICONWARNING);	// 弹出提示框
						goto exit;	// 退出游戏
					}
				}
				break;
			case VK_LEFT:		// ← 左移
                block.move(1);
				break;
			case VK_RIGHT:		// → 右移
				block.move(2);
				break;
			}

			
		}

		// 更新时间
		ed_time = clock();
		if (ed_time - st_time >= 500) {		// 如果时间间隔大于500ms
			if (block.move()) {		// 这里就自动下落了 间隔500ms
				block.add_block_to_map();		// 添加到地图
				block = nxt_block;	// 新的方块赋值
				block.set_block_position();

				// 在 下一个方块 区域重新生成下一个
				nxt_block.clear_moving_block();
				nxt_block.rand_block_type();
				nxt_block.set_block_position(11, 2);
				nxt_block.draw_block();

				if (block.is_touched()) {		// 如果新方块生成后立即就触底，则游戏结束
					MessageBox(GetHWnd(), L"Game over!", L"Tip", MB_ICONWARNING);	// 弹出提示框
					goto exit;	// 退出游戏
				}
			}
			st_time = ed_time;
			game.update_time();
		}

		// 方块数据更新
		block.draw_block();
		game.clear_line();		// 扫行

		FlushBatchDraw();		// 刷新屏幕
		Sleep(50);		// 休眠
	}

	// 退出
	exit:
    	EndBatchDraw();
        closegraph();

	return 0;
}