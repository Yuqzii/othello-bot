#pragma once

#include <memory>
#include <vector>

struct Move {
	int x;
	int y;
};

class Board {
public:
	Board();

	std::unique_ptr<Move> findBestMove(const bool black, const int depth);
	bool makeMove(const Move& move, const bool black);
	void print() const;

private:
	enum Colors {
		EMPTY = 0,
		WHITE,
		BLACK,
	};

	std::array<std::array<unsigned char, 8>, 8> values;

	int minimax(const bool black, const int depth, const int maxDepth) const;
	int getScore() const;
	std::vector<Move> getNextToOpposite(const bool black) const;
};
