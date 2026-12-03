#include "apex/Position.h"

namespace apex {

using namespace Type;

namespace {

constexpr int whiteBackRank = 0;
constexpr int whitePawnRank = 1;
constexpr int blackPawnRank = 6;
constexpr int blackBackRank = 7;

}

Position Position::empty() noexcept {
    return Position{};
}

Position Position::startingPosition() noexcept {
    Position position = empty();
    position.placeBackRank(Color::White, whiteBackRank);
    position.placePawnRank(Color::White, whitePawnRank);
    position.placePawnRank(Color::Black, blackPawnRank);
    position.placeBackRank(Color::Black, blackBackRank);
    position.setSideToMove(Color::White);
    position.setCastlingRights(allCastling);
    return position;
}

void Position::placeBackRank(Color color, int rank) noexcept {
    constexpr std::array<PieceType, boardDimension> backRankOrder = {
        PieceType::Rook, PieceType::Knight, PieceType::Bishop, PieceType::Queen,
        PieceType::King, PieceType::Bishop, PieceType::Knight, PieceType::Rook,
    };

    for (int file = 0; file < boardDimension; ++file) {
        const Piece piece = makePiece(color, backRankOrder[static_cast<size_t>(file)]);
        placePiece(piece, makeSquare(file, rank));
    }
}

void Position::placePawnRank(Color color, int rank) noexcept {
    const Piece pawn = makePiece(color, PieceType::Pawn);
    for (int file = 0; file < boardDimension; file++) {
        placePiece(pawn, makeSquare(file, rank));
    }
}

Piece Position::pieceAt(Square square) const noexcept {
    for (size_t index = 0; index < pieceCount; index++) {
        if (containsSquare(pieceBitboards[index], square)) {
            return static_cast<Piece>(index);
        }
    }
    return Piece::None;
}

Bitboard Position::pieces(Piece piece) const noexcept {
    return pieceBitboards[pieceIndex(piece)];
}

Bitboard Position::occupancy(Color color) const noexcept {
    const size_t first = color == Color::White ? 0 : pieceTypeCount;
    Bitboard combined = emptyBitboard;
    for (size_t offset = 0; offset < pieceTypeCount; offset++) {
        combined |= pieceBitboards[first + offset];
    }
    return combined;
}

Bitboard Position::occupied() const noexcept {
    return occupancy(Color::White) | occupancy(Color::Black);
}

Bitboard Position::emptySquares() const noexcept {
    return ~occupied();
}

Color Position::sideToMove() const noexcept {
    return activeColor;
}

CastlingRights Position::castlingRights() const noexcept {
    return castling;
}

Square Position::enPassantSquare() const noexcept {
    return enPassant;
}

int Position::halfmoveClock() const noexcept {
    return halfmoves;
}

int Position::fullmoveNumber() const noexcept {
    return fullmoves;
}

bool Position::hasValidInvariants() const noexcept {
    return hasDisjointPieceBitboards() && hasOneKingPerSide();
}

bool Position::hasDisjointPieceBitboards() const noexcept {
    Bitboard seen = emptyBitboard;
    for (Bitboard board : pieceBitboards) {
        if ((seen & board) != emptyBitboard) {
            return false;
        }
        seen |= board;
    }
    return true;
}

bool Position::hasOneKingPerSide() const noexcept {
    return countPieces(pieces(Piece::WhiteKing)) == 1 &&
           countPieces(pieces(Piece::BlackKing)) == 1;
}

std::string Position::toBoardString() const {
    std::string output;
    for (int rank = boardDimension - 1; rank >= 0; --rank) {
        output += formatRank(rank);
        output += '\n';
    }
    output += "  a b c d e f g h\n";
    return output;
}

std::string Position::formatRank(int rank) const {
    std::string row;
    row += static_cast<char>('1' + rank);
    for (int file = 0; file < boardDimension; ++file) {
        row += ' ';
        row += pieceToChar(pieceAt(makeSquare(file, rank)));
    }
    return row;
}

void Position::placePiece(Piece piece, Square square) noexcept {
    removePiece(square);
    if (piece != Piece::None) {
        const size_t index = pieceIndex(piece);
        pieceBitboards[index] = withSquare(pieceBitboards[index], square);
    }
}

void Position::removePiece(Square square) noexcept {
    for (Bitboard& board : pieceBitboards) {
        board = withoutSquare(board, square);
    }
}

void Position::setSideToMove(Color color) noexcept {
    activeColor = color;
}

void Position::setCastlingRights(CastlingRights rights) noexcept {
    castling = rights;
}

void Position::setEnPassantSquare(Square square) noexcept {
    enPassant = square;
}

void Position::setHalfmoveClock(int count) noexcept {
    halfmoves = count;
}

void Position::setFullmoveNumber(int number) noexcept {
    fullmoves = number;
}

}