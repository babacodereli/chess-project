#include "MoveValidator.hpp"
#include <cmath>
#include <sstream>
#include <unordered_set>
#include <queue>

MoveValidator::MoveValidator(const ChessBoard& board,
                             const PortalSystem& portals)
    : board(board), portals(portals) {}

bool MoveValidator::isValidMove(const std::string& from,
                                const std::string& to,
                                const std::string& playerColor) const {
  if (!board.hasPieceAt(from)) return false;
  PieceConfig piece = board.getPieceAt(from);
  if (piece.color != playerColor) return false;

  //  Önce portal geçişi kontrolü
  if (portals.isValidPortalMove(from, to, playerColor)) return true;

  

  return isValidMove(from, to, piece);

}

bool MoveValidator::isValidMove(const std::string& from,

                                const std::string& to,
                                const PieceConfig& piece) const {
  int x1, y1, x2, y2;
  char comma;
  std::istringstream(from) >> x1 >> comma >> y1;
  std::istringstream(to) >> x2 >> comma >> y2;

  int dx = std::abs(x2 - x1);

  int dy = std::abs(y2 - y1);


  const std::string& type = piece.type;

  if (type == "Pawn") {
    bool forward = (piece.color == "white") ? (y2 > y1) : (y2 < y1);
    int moveDist = std::abs(y2 - y1);



    if (x1 == x2 && forward &&
        (moveDist == 1 || (moveDist == 2 && (y1 == 1 || y1 == 6)))) {
      if (!board.hasPieceAt(to)) return true;
    }

    if (dx == 1 && moveDist == 1 && forward) {

      if (board.hasPieceAt(to)) {

        PieceConfig target = board.getPieceAt(to);
        if (target.color != piece.color) return true;
      }
    }

    return false;
  }

  else if (type == "Knight") {

    if ((dx == 2 && dy == 1) || (dx == 1 && dy == 2)) return true;
  }

  else {
    if (!isPathClear(from, to, piece)) return false;


    if (type == "Bishop" && dx == dy) return true;

    if (type == "Rook" && (dx == 0 || dy == 0)) return true;
    if (type == "Queen" && (dx == dy || dx == 0 || dy == 0)) return true;
    if (type == "King" && dx <= 1 && dy <= 1) return true;
  }

  return false;
}

bool MoveValidator::isPathClear(const std::string& from,
                                const std::string& to,
                                const PieceConfig& piece) const {

  std::unordered_set<std::string> visited;
  std::queue<std::string> q;

  q.push(from);
  visited.insert(from);

  while (!q.empty()) {
    std::string current = q.front();
    q.pop();

    if (current == to) return true;

    for (const auto& neighbor : getNeighbors(current, piece)) {
      if (visited.count(neighbor)) continue;
      if (board.hasPieceAt(neighbor) && neighbor != to) continue;

      visited.insert(neighbor);
      q.push(neighbor);
    }
  }

  return false;
}

std::vector<std::string> MoveValidator::getNeighbors(const std::string& pos,
                                                     const PieceConfig& piece) const {
  int x, y;
  char comma;
  std::istringstream(pos) >> x >> comma >> y;

  std::vector<std::string> neighbors;

  const int dx[] = {1, -1, 0, 0,  1, -1, 1, -1};
  const int dy[] = {0, 0, 1, -1, 1, -1, -1, 1};

  for (int i = 0; i < 8; ++i) {
    int nx = x + dx[i];
    int ny = y + dy[i];
    if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8) {
      std::string next = std::to_string(nx) + "," + std::to_string(ny);
      neighbors.push_back(next);
    }
  }

  for (const auto& portal : board.getPortalList()) {
    std::string entry = std::to_string(portal.positions.entry.x) + "," + std::to_string(portal.positions.entry.y);
    std::string exit  = std::to_string(portal.positions.exit.x) + "," + std::to_string(portal.positions.exit.y);

    if (entry == pos && !portals.isInCooldown(portal.id)) {
      for (const auto& color : portal.properties.allowed_colors) {
        if (color == piece.color) {
          neighbors.push_back(exit);
        }
      }
    }
  }

  return neighbors;
}
