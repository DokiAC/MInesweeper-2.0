#include "SpriteCodex.h"
#include "MineField.h"
#include <assert.h>
#include <random>
#include <iostream>
#include <algorithm>

MineField::MineField(const Vei2& center, int nMines)
	:
	topleft(center - Vei2(width * SpriteCodex::tileSize, height * SpriteCodex::tileSize) / 2)
{
	assert(nMines > 0 && nMines < width * height);
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> xDist(0, width - 1);
	std::uniform_int_distribution<int> yDist(0, height - 1);

	//spawn random mines
	for (int i = 0; i < nMines; i++) {
		Vei2 spawnPos;
		do {
			spawnPos = { xDist(rng), yDist(rng) };
		} while (TileAt(spawnPos).HasMine());
		TileAt(spawnPos).SpawnMine();
	}

	for (Vei2 gridPos = { 0,0 }; gridPos.y < height; gridPos.y++) {
		for (gridPos.x = 0; gridPos.x < width; gridPos.x++) {
			TileAt(gridPos).SetNeighborMineCount(CountNeighborMines(gridPos));
		}
	}

	//reaveal test
	/*for (int i = 0; i < 120; i++) {
		Vei2 gridPos = { xDist(rng), yDist(rng) };
		if (!TileAt(gridPos).IsRevealed()) {
			TileAt(gridPos).Reveal();
		}
	}*/
}

void MineField::Tile::SpawnMine() {
	assert(!hasBomb);
	hasBomb = true;
}

bool MineField::Tile::HasMine() const {
	return hasBomb;
}

MineField::Tile& MineField::TileAt(const Vei2& gridPos) {
	return field[gridPos.y * width + gridPos.x];
}

const MineField::Tile& MineField::TileAt(const Vei2& gridPos) const {
	return field[gridPos.y * width + gridPos.x];
}

void MineField::Tile::Draw(const Vei2& screenPos, MineField::State fieldState, Graphics& gfx) const {
	if (fieldState != MineField::State::Lost) {
		switch (state) {
		case State::Hidden:
			SpriteCodex::DrawTileButton(screenPos, gfx);
			break;
		case State::Flagged:
			SpriteCodex::DrawTileButton(screenPos, gfx);
			SpriteCodex::DrawTileFlag(screenPos, gfx);
			break;
		case State::Revealed: {
			if (!hasBomb) {
				SpriteCodex::DrawTileNumber(screenPos, nNeighborMines, gfx);
			}
			else {
				SpriteCodex::DrawTileBomb(screenPos, gfx);
			}
		}
							break;
		}
	}
	else {
		switch (state) {
		case State::Hidden:
			if (HasMine()) {
				SpriteCodex::DrawTileBomb(screenPos, gfx);
			}
			else {
				SpriteCodex::DrawTileButton(screenPos, gfx);
			}
			break;
		case State::Flagged:
			if (HasMine()) {
				SpriteCodex::DrawTileBomb(screenPos, gfx);
				SpriteCodex::DrawTileFlag(screenPos, gfx);
			}
			else {
				SpriteCodex::DrawTileBomb(screenPos, gfx);
				SpriteCodex::DrawTileCross(screenPos, gfx);
			}
			break;
		case State::Revealed: {
			if (!hasBomb) {
				SpriteCodex::DrawTileNumber(screenPos, nNeighborMines, gfx);
			}
			else {
				SpriteCodex::DrawTileBombRed(screenPos, gfx);
			}
		}
							break;
		}
	}
}

bool MineField::Tile::HasNoNeighbourMines() const {
	return nNeighborMines == 0;
}

void MineField::Draw(Graphics& gfx) const {
	gfx.DrawRect(GetRect().GetExpanded(borderThickness), borderColor);
	gfx.DrawRect(GetRect(), SpriteCodex::baseColor);
	for (Vei2 gridPos = { 0, 0 }; gridPos.y < height; gridPos.y++) {
		for (gridPos.x = 0; gridPos.x < width; gridPos.x++) {
			TileAt(gridPos).Draw(topleft + gridPos * SpriteCodex::tileSize, state, gfx);	//this TileAt function is called in const context
			//from grid space to screen space
		}
	}
}

RectI MineField::GetRect() const {
	return RectI(topleft, width * SpriteCodex::tileSize, height * SpriteCodex::tileSize);
}

void MineField::Tile::Reveal() {
	assert(state == State::Hidden);
	state = State::Revealed;
}

bool MineField::Tile::IsRevealed() const {
	return state == State::Revealed;
}

void MineField::RevealTile(const Vei2& gridPos) {
	Tile& tile = TileAt(gridPos);
	if (!tile.IsRevealed() && !tile.IsFlagged()) {
		tile.Reveal();
		if (tile.HasMine()) {
			state = State::Lost;
			sndLose.Play();
		}

		else if (tile.HasNoNeighbourMines()) {
			const int xStart = Max(0, gridPos.x - 1);
			const int yStart = Max(0, gridPos.y - 1);
			const int xEnd = Min(width - 1, gridPos.x + 1);
			const int yEnd = Min(height - 1, gridPos.y + 1);

			for (Vei2 gridPos = { xStart,yStart }; gridPos.y <= yEnd; gridPos.y++) {
				for (gridPos.x = xStart; gridPos.x <= xEnd; gridPos.x++) {
					RevealTile(gridPos);
				}
			}
		}
	}
}

void MineField::OnRevealClick(const Vei2& screenPos) {
	if (state == State::Playing) {
		const Vei2 gridPos = ScreenToGrid(screenPos);
		assert(gridPos.x >= 0 && gridPos.x < width && gridPos.y >= 0 && gridPos.y < height);
		RevealTile(gridPos);
		if (GameIsWon()) {
			state = State::Won;
		}
	}
}

void MineField::OnFlagClick(const Vei2& screenPos) {
	if (state == State::Playing) {
		const Vei2 gridPos = ScreenToGrid(screenPos);
		assert(gridPos.x >= 0 && gridPos.x < width && gridPos.y >= 0 && gridPos.y < height);
		Tile& tile = TileAt(gridPos);
		if (!tile.IsRevealed()) {
			tile.ToggleFlag();
		}
	}
}

Vei2 MineField::ScreenToGrid(const Vei2& screenPos) {
	return (screenPos - topleft) / SpriteCodex::tileSize;
}

void MineField::Tile::ToggleFlag() {
	assert(!IsRevealed());
	if (state == State::Hidden) {
		state = State::Flagged;
	}
	else {
		state = State::Hidden;
	}
}

bool MineField::Tile::IsFlagged() const {
	return state == State::Flagged;
}

void MineField::Tile::SetNeighborMineCount(int mineCount) {
	assert(nNeighborMines == -1);
	nNeighborMines = mineCount;
}

int MineField::CountNeighborMines(const Vei2& gridPos) {
	const int xStart = Max(0, gridPos.x - 1);
	const int yStart = Max(0, gridPos.y - 1);
	const int xEnd = Min(width - 1, gridPos.x + 1);
	const int yEnd = Min(height - 1, gridPos.y + 1);

	int count = 0;
	for (Vei2 gridPos = { xStart,yStart }; gridPos.y <= yEnd; gridPos.y++) {
		for (gridPos.x = xStart; gridPos.x <= xEnd; gridPos.x++) {
			if (TileAt(gridPos).HasMine()) {
				count++;
			}
		}
	}
	return count;
}

bool MineField::GameIsWon() const {
	for (const Tile& t : field) {
		if ((t.HasMine() && !t.IsFlagged()) || (!t.HasMine() && t.IsRevealed())) {
			return false;
		}
	}
	return true;
}

MineField::State MineField::GetState() const {
	return state;
}

int MineField::Max(int a, int b) const {
	int max = a;
	if (a < b) {
		max = b;
	}
	return max;
}

int MineField::Min(int a, int b) const {
	int min = a;
	if (a > b) {
		min = b;
	}
	return min;
}














