#include "board.h"

#include <iostream>

Board::Board() : values{} {
	values[3][3] = WHITE;
	values[4][3] = BLACK;
	values[3][4] = BLACK;
	values[4][4] = WHITE;
}

std::unique_ptr<Move> Board::findBestMove(const bool black, const int depth) {
	auto moves = getNextToOpposite(black);

	std::size_t bestIdx = SIZE_T_MAX;
	int bestScore = black ? -INT_MAX : INT_MAX;
	for (std::size_t i = 0; i < moves.size(); i++) {
		Board newBoard{*this};
		const bool valid = newBoard.makeMove(moves[i], black);
		if (valid) {
			const int score = newBoard.minimax(!black, 1, depth);
			if (bestIdx == SIZE_T_MAX || (black && score > bestScore) ||
			    (!black && score < bestScore)) {
				bestIdx = i;
				bestScore = score;
			}
		}
	}

	if (bestIdx == SIZE_T_MAX) return std::unique_ptr<Move>{nullptr};
	std::unique_ptr<Move> bestPtr = std::make_unique<Move>(moves[bestIdx]);
	return std::move(bestPtr);
}

int Board::getScore() const {
	int res = 0;
	for (auto row : values)
		for (unsigned char val : row) res += val == 2;
	return res;
}

int Board::minimax(const bool black, const int depth, const int maxDepth) const {
	if (depth == maxDepth) return getScore();

	Move* bestMove = nullptr;
	int bestScore = black ? -INT_MAX : INT_MAX;
	auto nextToOpposite = getNextToOpposite(black);
	for (Move& move : nextToOpposite) {
		Board newBoard{*this};
		const bool valid = newBoard.makeMove(move, black);
		if (valid) {
			const int score = newBoard.minimax(!black, depth + 1, maxDepth);
			if (!bestMove || (black && score > bestScore) || (!black && score < bestScore)) {
				bestMove = &move;
				bestScore = score;
			}
		}
	}

	return bestScore;
}

std::vector<Move> Board::getNextToOpposite(const bool black) const {
	std::vector<Move> result;
	auto oppColor = black ? WHITE : BLACK;

	for (int x = 0; x < values.size(); x++) {
		for (int y = 0; y < values.size(); y++) {
			if (values[x][y] == EMPTY &&
			    ((x > 0 && values[x - 1][y] == oppColor) ||
			     (x < values.size() - 1 && values[x + 1][y] == oppColor) ||
			     (y > 0 && values[x][y - 1] == oppColor) ||
			     (y < values.size() - 1 && values[x][y + 1] == oppColor) ||
			     (x > 0 && y > 0 && values[x - 1][y - 1] == oppColor) ||
			     (x > 0 && y < values.size() - 1 && values[x - 1][y + 1] == oppColor) ||
			     (x < values.size() - 1 && y > 0 && values[x + 1][y - 1] == oppColor) ||
			     (x < values.size() - 1 && y < values.size() - 1 &&
			      values[x + 1][y + 1] == oppColor)))
				result.emplace_back(x, y);
		}
	}

	return result;
}

bool Board::makeMove(const Move& move, const bool black) {
	std::vector<std::pair<int, int>> updates;
	std::vector<std::pair<int, int>> cur;

	const auto [sx, sy] = move;

	auto check = [&](const int x, const int y) -> bool {
		if (values[x][y] == EMPTY)
			return true;
		else if (values[x][y] == (black ? BLACK : WHITE)) {
			updates.insert(updates.end(), cur.begin(), cur.end());
			return true;
		}
		cur.emplace_back(x, y);
		return false;
	};

	for (int x = sx + 1; x < values.size(); x++)
		if (check(x, sy)) break;

	cur.clear();
	for (int x = sx - 1; x >= 0; x--)
		if (check(x, sy)) break;

	cur.clear();
	for (int y = sy + 1; y < values.size(); y++)
		if (check(sx, y)) break;

	cur.clear();
	for (int y = sy - 1; y >= 0; y--)
		if (check(sx, y)) break;

	cur.clear();
	for (int x = sx + 1, y = sy + 1; x < values.size() && y < values.size(); x++, y++)
		if (check(x, y)) break;

	cur.clear();
	for (int x = sx + 1, y = sy - 1; x < values.size() && y >= 0; x++, y--)
		if (check(x, y)) break;

	cur.clear();
	for (int x = sx - 1, y = sy + 1; x >= 0 && y < values.size(); x--, y++)
		if (check(x, y)) break;

	cur.clear();
	for (int x = sx - 1, y = sy - 1; x >= 0 && y >= 0; x--, y--)
		if (check(x, y)) break;

	const bool wasValid = !updates.empty();
	for (auto [x, y] : updates) values[x][y] = (black ? BLACK : WHITE);
	values[sx][sy] = (black ? BLACK : WHITE);
	return wasValid;
}

void Board::print() const {
	for (int y = 0; y < values.size(); y++) {
		for (int x = 0; x < values.size(); x++)
			std::cout << (values[x][y] == BLACK ? 'B' : (values[x][y] == WHITE ? 'W' : '.')) << ' ';
		std::cout << '\n';
	}
	std::cout << std::endl;
}
