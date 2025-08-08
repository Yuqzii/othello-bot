#include <iostream>

#include "board.h"

constexpr int depth = 7;

int main() {
	Board board;
	bool black = true;
	board.print();
	bool prevNoMove = false;
	while (true) {
		if (black) {
			auto move = board.findBestMove(black, depth);
			if (!move) {
				std::cout << "No valid moves for " << (black ? "black" : "white") << "!";
			} else {
				board.makeMove(*move, black);
				std::cout << "Placed " << (black ? "black" : "white") << " on (" << move->x << ", "
				          << move->y << ")." << std::endl;
			}
		} else {
			Move otherMove{};
			std::cin >> otherMove.x >> otherMove.y;
			board.makeMove(otherMove, false);
		}
		board.print();
		black = !black;

		//		auto move = board.findBestMove(black, depth);
		//		if (!move) {
		//			std::cout << "Opps, no moves" << std::endl;
		//			if (prevNoMove) break;
		//			prevNoMove = true;
		//		} else {
		//			board.makeMove(*move, black);
		//			prevNoMove = false;
		//		}
		//		board.print();
		//		black = !black;
	}
}
