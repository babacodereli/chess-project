#include "ChessBoard.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>

ChessBoard::ChessBoard(const GameConfig& config) : config(config) {

  for (const auto& piece : config.pieces) {
    for (const auto& [color, positions] : piece.positions) {
      for (const auto& pos : positions) {
        std::string key = toKey(pos.x, pos.y);
        PieceConfig copy = piece;
        copy.positions.clear();
        copy.color = color;
        boardMap[key] = copy;
      }
    }
  }

  for (const auto& piece : config.custom_pieces) {
    for (const auto& [color, positions] : piece.positions) {
      for (const auto& pos : positions) {
        std::string key = toKey(pos.x, pos.y);
        PieceConfig copy = piece;
        copy.positions.clear();
        copy.color = color;
        boardMap[key] = copy;
      }
    }
  }
}

bool ChessBoard::hasPieceAt(const std::string& pos) const {
  return boardMap.count(pos) > 0;
}

PieceConfig ChessBoard::getPieceAt(const std::string& pos) const {
  auto it = boardMap.find(pos);
  if (it != boardMap.end()) {
    return it->second;
  }
  return PieceConfig{};
}

void ChessBoard::movePiece(const std::string& from, const std::string& to) {
  if (!hasPieceAt(from)) return;
  boardMap[to] = boardMap[from];
  boardMap.erase(from);
}

void ChessBoard::undoMove(const std::string& from, const std::string& to) {
  if (!hasPieceAt(to)) return;
  boardMap[from] = boardMap[to];
  boardMap.erase(to);
}

std::string ChessBoard::toKey(int x, int y) const {

  return std::to_string(x) + "," + std::to_string(y);
}

std::string ChessBoard::toKey(const std::string& pos) const {

  return pos;
}

void ChessBoard::setPortals(const std::vector<PortalConfig>& portals) {
  portalList = portals;
}

void ChessBoard::updatePortalCooldowns(const std::unordered_map<std::string, int>& cooldowns) {
  cooldownMap = cooldowns;
}

const std::unordered_map<std::string, PieceConfig>& ChessBoard::getBoardMap() const {
  return boardMap;
}

const std::vector<PortalConfig>& ChessBoard::getPortalList() const {

  return portalList;
}

void ChessBoard::display() const {
  std::cout << "\n==== Chess Game ====\n\n";
  for (int y = config.game_settings.board_size - 1; y >= 0; --y) {
    std::cout << y << " ";
    for (int x = 0; x < config.game_settings.board_size; ++x) {
      std::string key = toKey(x, y);
      bool printed = false;

      if (boardMap.count(key)) {
        const auto& piece = boardMap.at(key);

        char symbol = piece.type[0];
        if (piece.type == "Knight") symbol = 'N';
        if (piece.type == "King")   symbol = 'K';
        if (piece.type == "Queen")  symbol = 'Q';
        if (piece.type == "Rook")   symbol = 'R';

        if (piece.type == "Bishop") symbol = 'B';
        if (piece.type == "Pawn")   symbol = 'P';
        if (piece.type == "Teleporter") symbol = 'T';

        
        if (piece.color == "white")
          std::cout << "\033[1;37m" << symbol << "\033[0m ";
        else
          std::cout << "\033[1;35m" << symbol << "\033[0m ";

        printed = true;
      }

      if (!printed) {
        for (const auto& portal : portalList) {
          std::string entryKey = toKey(portal.positions.entry.x, portal.positions.entry.y);
          std::string exitKey  = toKey(portal.positions.exit.x, portal.positions.exit.y);

          if (key == entryKey || key == exitKey) {
            int remaining = cooldownMap.count(portal.id)
                            ? cooldownMap.at(portal.id)
                            : portal.properties.cooldown;

            if (remaining > 0)
              std::cout << "\033[1;33m" << remaining << "\033[0m ";
            else
              std::cout << "\033[1;32m0\033[0m ";
            printed = true;
            break;
          }
        }
      }

      if (!printed) std::cout << ". ";
    }
    std::cout << "\n";
  }

  std::cout << "  ";
  for (int x = 0; x < config.game_settings.board_size; ++x) {
    std::cout << x << " ";
  }
  std::cout << "\n";
}
