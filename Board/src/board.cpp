#include "board.hpp"

#include <cctype>
#include <sstream>

namespace apex {

Board::Board() {
    reset();
}
void Board::clear() {
    squares_.fill(Piece{});
    sideToMove_ = Color::White;
    castling_ = NoCastling;
    enPassant_ = NoSquare;
    halfmoveClock_ = 0;
    fullmoveNumber_ = 1;
    kingSquare_ = {NoSquare, NoSquare};
}

void Board::setPiece(Square sq, Piece p) {
    if (p.type == PieceType::King) {
        kingSquare_[static_cast<int>(p.color)] = sq;
    }
    squares_[sq] = p;
}
void Board::clearSquare(Square sq) {
    if (squares_[sq].type == PieceType::King) {
        kingSquare_[static_cast<int>(squares_[sq].color)] = NoSquare;
    }
    squares_[sq] = Piece{};
}

void Board::loadFEN(std::string_view fen) {
    clear();
    std::istringstream iss{std::string(fen)};
    std::string placement, turn, castlingStr, epStr;
    iss >> placement >> turn >> castlingStr >> epStr;
    iss >> halfmoveClock_ >> fullmoveNumber_;

    int rank = 7;
    int file = 0;
    for (char ch : placement) {
        if (ch == '/') {
            rank--;
            file = 0;
        } else if (ch >= '1' && ch <= '8') {
            file += (ch - '0');
        } else {
            Color color = std::isupper(static_cast<unsigned char>(ch))
                              ? Color::White
                              : Color::Black;
            PieceType type = PieceType::None;
            switch (std::tolower(static_cast<unsigned char>(ch))) {
                case 'p': type = PieceType::Pawn;   break;
                case 'n': type = PieceType::Knight; break;
                case 'b': type = PieceType::Bishop; break;
                case 'r': type = PieceType::Rook;   break;
                case 'q': type = PieceType::Queen;  break;
                case 'k': type = PieceType::King;   break;
            }
            setPiece(makeSquare(rank, file), Piece{type, color});
            file++;
        }
    }

    sideToMove_ = (turn == "w") ? Color::White : Color::Black;

    for (char ch : castlingStr) {
        if (ch == 'K') castling_ |= WhiteKingSide;
        if (ch == 'Q') castling_ |= WhiteQueenSide;
        if (ch == 'k') castling_ |= BlackKingSide;
        if (ch == 'q') castling_ |= BlackQueenSide;
    }

    if (epStr != "-" && epStr.size() == 2) {
        int epFile = epStr[0] - 'a';
        int epRank = epStr[1] - '1';
        enPassant_ = makeSquare(epRank, epFile);
    }
}

namespace {

char pieceToChar(Piece p) {
    if (p.isEmpty()) return '.';

    char c = '.';
    switch (p.type) {
        case PieceType::Pawn:   c = 'p'; break;
        case PieceType::Knight: c = 'n'; break;
        case PieceType::Bishop: c = 'b'; break;
        case PieceType::Rook:   c = 'r'; break;
        case PieceType::Queen:  c = 'q'; break;
        case PieceType::King:   c = 'k'; break;
        default: break;
    }

    if (p.color == Color::White) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return c;
}

} // namespace

std::string Board::toString() const {
    std::ostringstream out;

    for (int rank = 7; rank >= 0; rank--) {
        out << (rank + 1) << "  ";
        for (int file = 0; file < 8; file++) {
            Piece p = at(makeSquare(rank, file));
            out << pieceToChar(p) << ' ';
        }
        out << '\n';
    }

    out << "\n   a b c d e f g h\n";
    return out.str();
}

}