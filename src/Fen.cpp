#include "apex/Fen.h"

#include <charconv>
#include <vector>

namespace apex {

using namespace Type;

namespace {

constexpr size_t fenFieldCount = 6;

class FenParser {
public:
    explicit FenParser(std::string_view input) noexcept : fen(input) {}

    std::optional<Position> parse() {
        const std::vector<std::string_view> fields = splitBySpaces(fen);
        if (fields.size() != fenFieldCount) {
            return std::nullopt;
        }

        if (!parsePiecePlacement(fields[0])) {
            return std::nullopt;
        }

        const auto side = parseSideToMove(fields[1]);
        const auto rights = parseCastlingRights(fields[2]);
        const auto enPassant = parseEnPassantSquare(fields[3]);
        const auto halfmoves = parseNonNegativeInt(fields[4]);
        const auto fullmoves = parseNonNegativeInt(fields[5]);

        if (!side || !rights || !enPassant || !halfmoves || !fullmoves || *fullmoves < 1) {
            return std::nullopt;
        }

        position.setSideToMove(*side);
        position.setCastlingRights(*rights);
        position.setEnPassantSquare(*enPassant);
        position.setHalfmoveClock(*halfmoves);
        position.setFullmoveNumber(*fullmoves);
        return position;
    }

private:
    static std::vector<std::string_view> splitBySpaces(std::string_view text) {
        std::vector<std::string_view> fields;
        size_t cursor = 0;

        while (cursor < text.size()) {
            while (cursor < text.size() && text[cursor] == ' ') {
                ++cursor;
            }
            const size_t start = cursor;
            while (cursor < text.size() && text[cursor] != ' ') {
                ++cursor;
            }
            if (cursor > start) {
                fields.push_back(text.substr(start, cursor - start));
            }
        }

        return fields;
    }

    bool parsePiecePlacement(std::string_view placement) {
        int rank = boardDimension - 1;
        size_t start = 0;

        while (start <= placement.size()) {
            const size_t slash = placement.find('/', start);
            const size_t end = slash == std::string_view::npos ? placement.size() : slash;
            if (rank < 0 || !parseRank(placement.substr(start, end - start), rank)) {
                return false;
            }

            --rank;
            if (slash == std::string_view::npos) {
                break;
            }
            start = slash + 1;
        }

        return rank == -1;
    }

    bool parseRank(std::string_view rankText, int rank) {
        int file = 0;

        for (char symbol : rankText) {
            if (symbol >= '1' && symbol <= '8') {
                file += symbol - '0';
                continue;
            }

            const Piece piece = charToPiece(symbol);
            if (piece == Piece::None || file >= boardDimension) {
                return false;
            }

            position.placePiece(piece, makeSquare(file, rank));
            ++file;
        }

        return file == boardDimension;
    }

    static std::optional<Color> parseSideToMove(std::string_view token) {
        if (token == "w") return Color::White;
        if (token == "b") return Color::Black;
        return std::nullopt;
    }

    static std::optional<CastlingRights> parseCastlingRights(std::string_view token) {
        if (token == "-") {
            return noCastling;
        }

        CastlingRights rights = noCastling;
        for (char symbol : token) {
            const CastlingRights flag = castlingFlag(symbol);
            if (flag == noCastling || (rights & flag) != 0) {
                return std::nullopt;
            }
            rights |= flag;
        }
        return rights;
    }

    static CastlingRights castlingFlag(char symbol) noexcept {
        switch (symbol) {
            case 'K': return whiteKingSide;
            case 'Q': return whiteQueenSide;
            case 'k': return blackKingSide;
            case 'q': return blackQueenSide;
            default:  return noCastling;
        }
    }

    static std::optional<Square> parseEnPassantSquare(std::string_view token) {
        if (token == "-") {
            return Square::None;
        }
        return parseSquare(token);
    }

    static std::optional<int> parseNonNegativeInt(std::string_view token) {
        int value = 0;
        const char* begin = token.data();
        const char* end = token.data() + token.size();
        const auto [ptr, error] = std::from_chars(begin, end, value);

        if (error != std::errc{} || ptr != end || value < 0) {
            return std::nullopt;
        }
        return value;
    }

    std::string_view fen;
    Position position = Position::empty();
};

class FenSerializer {
public:
    explicit FenSerializer(const Position& board) noexcept : position(board) {}

    std::string serialize() const {
        std::string fen = serializePiecePlacement();
        fen += ' ';
        fen += position.sideToMove() == Color::White ? 'w' : 'b';
        fen += ' ';
        fen += serializeCastlingRights();
        fen += ' ';
        fen += squareToString(position.enPassantSquare());
        fen += ' ';
        fen += std::to_string(position.halfmoveClock());
        fen += ' ';
        fen += std::to_string(position.fullmoveNumber());
        return fen;
    }

private:
    std::string serializePiecePlacement() const {
        std::string placement;
        for (int rank = boardDimension - 1; rank >= 0; --rank) {
            placement += serializeRank(rank);
            if (rank > 0) {
                placement += '/';
            }
        }
        return placement;
    }

    std::string serializeRank(int rank) const {
        std::string result;
        int emptyRun = 0;

        for (int file = 0; file < boardDimension; ++file) {
            const Piece piece = position.pieceAt(makeSquare(file, rank));
            if (piece == Piece::None) {
                ++emptyRun;
                continue;
            }

            if (emptyRun > 0) {
                result += static_cast<char>('0' + emptyRun);
                emptyRun = 0;
            }
            result += pieceToChar(piece);
        }

        if (emptyRun > 0) {
            result += static_cast<char>('0' + emptyRun);
        }
        return result;
    }

    std::string serializeCastlingRights() const {
        const CastlingRights rights = position.castlingRights();
        if (rights == noCastling) {
            return "-";
        }

        std::string result;
        if ((rights & whiteKingSide) != 0) result += 'K';
        if ((rights & whiteQueenSide) != 0) result += 'Q';
        if ((rights & blackKingSide) != 0) result += 'k';
        if ((rights & blackQueenSide) != 0) result += 'q';
        return result;
    }

    const Position& position;
};

}

std::optional<Position> parseFen(std::string_view fen) {
    return FenParser(fen).parse();
}

std::string toFen(const Position& position) {
    return FenSerializer(position).serialize();
}

}