#ifndef CHESS_BOARD_HPP
#define CHESS_BOARD_HPP

#include "ConfigReader.hpp"
#include "PortalSystem.hpp"
#include <unordered_map>
#include <string>

class ChessBoard {
public:
  ChessBoard(const GameConfig& config);

  bool hasPieceAt(const std::string& pos) const;
  PieceConfig getPieceAt(const std::string& pos) const;
  void movePiece(const std::string& from, const std::string& to);
  void undoMove(const std::string& from, const std::string& to);

  void setPortals(const std::vector<PortalConfig>& portals);
  void updatePortalCooldowns(const std::unordered_map<std::string, int>& cooldowns);
  void display() const;

  const std::unordered_map<std::string, PieceConfig>& getBoardMap() const;
  const std::vector<PortalConfig>& getPortalList() const; 

private:
  GameConfig config;
  std::unordered_map<std::string, PieceConfig> boardMap;
  std::vector<PortalConfig> portalList;
  std::unordered_map<std::string, int> cooldownMap;

  std::string toKey(int x, int y) const;
  std::string toKey(const std::string& pos) const;
};

#endif
