#pragma once
#include "Vei2.h"
#include "Graphics.h"
#include "RectI.h"
#include "Sound.h"

class MineField {
public:
	enum class State {
		Lost,
		Won,
		Playing
	};
private:
	class Tile {
	public:
		enum class State {
			Hidden,
			Flagged,
			Revealed
		};
	public:
		void SpawnMine();
		bool HasMine() const;
		void Draw(const Vei2& screenPos, MineField::State state, Graphics& gfx) const;	//screen position in pixels
		void Reveal();
		bool IsRevealed() const;
		void ToggleFlag();
		bool IsFlagged() const;
		void SetNeighborMineCount(int mineCount);
		bool HasNoNeighbourMines() const;

	private:
		State state = State::Hidden;
		bool hasBomb = false;
		int nNeighborMines = -1; //-1 means uninitialized
	};
public:
	MineField(const Vei2& center, int nMines);
	void Draw(Graphics& gfx) const;	//grid position in pixels
	RectI GetRect() const;
	void OnRevealClick(const Vei2& screenPos);
	void OnFlagClick(const Vei2& screenPos);
	State GetState() const;
	int Min(int a, int b) const;
	int Max(int a, int b) const;
private:
	void RevealTile(const Vei2& gridPos);
	Tile& TileAt(const Vei2& gridPos);	//this one is not const cause of Tile&, const doesnt allow modifying
	const Tile& TileAt(const Vei2& gridPos) const;
	Vei2 ScreenToGrid(const Vei2& screenPos);
	int CountNeighborMines(const Vei2& gridPos);
	bool GameIsWon() const;
private:
	//grid of tiles stats:
	static constexpr int width = 8;
	static constexpr int height = 6;
	static constexpr int borderThickness = 10;
	static constexpr Color borderColor = Colors::Blue;
	Sound sndLose = Sound(L"spayed.wav");
	Vei2 topleft;	//for centering the game screen
	bool isGameOver = false;
	State state = State::Playing;
	Tile field[width * height];
	//these stats are in pixels, and it needs to be scaled with tileSIze
};

///////////////////////////////////////////////////////////////////////////////

































