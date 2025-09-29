
#include "MainWindow.h"
#include "Game.h"
#include "SpriteCodex.h"

Game::Game(MainWindow& wnd)
	:
	wnd(wnd),
	gfx(wnd),
	field(gfx.GetRect().GetCenter(), 4)
{
	int factFive = Factorial(5);
}

void Game::Go()
{
	gfx.BeginFrame();
	UpdateModel();
	ComposeFrame();
	gfx.EndFrame();
}

void Game::UpdateModel()
{
	/*if (wnd.mouse.LeftIsPressed()) {
		const Vei2 mousePos = wnd.mouse.GetPos();
		if (field.GetRect().Contains(mousePos)) {
			field.OnRevealClick(mousePos);
		}
	}
	else if (wnd.mouse.RightIsPressed()) {
		const Vei2 mousePos = wnd.mouse.GetPos();
		if (field.GetRect().Contains(mousePos)) {
			field.OnFlagClick(mousePos);
		}
	}*/

	//fixing blinking flag on right click: if we hold button longer than 16ms
	//it's going to count it as multiple r clicks and it's gonna blink
	while (!wnd.mouse.IsEmpty()) {
		const auto e = wnd.mouse.Read();	//mouse event
		if (field.GetState() == MineField::State::Playing) {
			if (e.GetType() == Mouse::Event::Type::LPress) {
				const Vei2 mousePos = e.GetPos();
				if (field.GetRect().Contains(mousePos)) {
					field.OnRevealClick(mousePos);
				}
			}
			else if (e.GetType() == Mouse::Event::Type::RPress) {
				const Vei2 mousePos = e.GetPos();
				if (field.GetRect().Contains(mousePos)) {
					field.OnFlagClick(mousePos);
				}
			}
		}
	}//end while
}

void Game::ComposeFrame()
{
	field.Draw(gfx);
	if (field.GetState() == MineField::State::Won) {
		SpriteCodex::DrawWin(gfx.GetRect().GetCenter(), gfx);
	}
}

int Game::Factorial(int n) {
	if (n == 1) {
		return n;
	}
	else {
		return n * Factorial(n - 1);
	}
}














