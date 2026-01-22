#pragma once

#include "ChessBoard.hpp"
#include "PortalSystem.hpp"
#include "MoveValidator.hpp"
#include "ConfigReader.hpp"
#include <stack>

struct MoveRecord {
  std::string from;
  std::string to;
};

class GameManager {
public:
  GameManager(const GameConfig& config);

  void startGame();         
  void displayBoard();
  void handleUndo();

private:
  GameConfig config;
  ChessBoard board;
  PortalSystem portals;
  MoveValidator moveValidator;

  std::string currentPlayer;
  int turnCount;
  int turnLimit;

  std::stack<MoveRecord> moveHistory;
};
