#include "/Users/marius/CLionProjects/Chess/Pieces/Scripts/Piece.h"
#include "string"
#include "../../chess.h"
using namespace std;
namespace {
    string boardToFen(const BoardGrid& board, PieceColor sideToMove) {
        string fen;
        for (int y = 0; y < 8; ++y) {
            int empty = 0;
            for (int x = 0; x < 8; ++x) {
                const auto& piece = board[y][x];
                if (piece == nullptr) {
                    ++empty;
                    continue;
                }
                if (empty!=0) {
                    fen += to_string(empty);
                    empty = 0;
                }

                char symbol = piece->getType() == PieceType::PAWN ? 'p'
                            : piece->getType() == PieceType::ROOK ? 'r'
                            : piece->getType() == PieceType::KNIGHT ? 'n'
                            : piece->getType() == PieceType::BISHOP ? 'b'
                            : piece->getType() == PieceType::QUEEN ? 'q' : 'k';

                fen += piece->getColor() == PieceColor::WHITE ? static_cast<char>(symbol - ('a' - 'A')) : symbol;


            }
            if (empty != 0) fen += to_string(empty);
            if (y!=7) fen += '/';

        }
        fen += sideToMove==PieceColor::WHITE ? " w - - 0 1" : " b - - 0 1";
        return fen;
    }
}
Piece::Piece(PieceType pieceT, PieceColor c, int pieceX, int pieceY)
    :type(pieceT), color(c), g_x(pieceX), g_y(pieceY), hasMoved(false), captured(false){}

bool Piece::isLegalMove(int x, int y, const BoardGrid& board) const{
    if (x < 0 || x >= 8 || y < 0 || y >= 8) return false;
    const chess::Board position(boardToFen(board, color));
    const chess::Square from(g_x+(7-g_y)*8);
    const chess::Square to(x+(7-y)*8);
    return position.isLegal(chess::Move::make(from, to));
}

PieceColor Piece::getColor() const  { return color; }
PieceType Piece::getType() const  { return type; }
int Piece::getX() const  { return g_x; }
int Piece::getY() const  { return g_y; }
bool Piece::getHasMoved() const  { return hasMoved; }
bool Piece::isCaptured() const  { return captured; }

void Piece::setPosition(int x, int y) {
    g_x = x;
    g_y = y;
    hasMoved = true;
}

void Piece::capture() {
    captured = true;
}

void Piece::setCaptured(bool value) {
    captured = value;
}