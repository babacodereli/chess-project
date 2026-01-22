#include "GameManager.hpp"
#include <iostream>
#include <sstream>

GameManager::GameManager(const GameConfig& config)
    : config(config),
      board(config),
      portals(config),
      moveValidator(board, portals),

      currentPlayer("white"),

      turnCount(0),
      turnLimit(config.game_settings.turn_limit) {
  board.setPortals(config.portals);
}

void GameManager::startGame() {

  std::cout << "==== Game Configuration ====\n";
  std::cout << "Game: " << config.game_settings.name << "\n";
  std::cout << "Board size: " << config.game_settings.board_size << "x" << config.game_settings.board_size << "\n";
  std::cout << "Turn limit: " << turnLimit << "\n\n";

  while (turnCount < turnLimit) {

    portals.updateCooldowns();
    board.updatePortalCooldowns(portals.getCooldownStatus());
    board.display();

    std::cout << "\nTurn " << (turnCount + 1) << " (" << currentPlayer << "): ";
    std::string command;
    std::getline(std::cin, command);


    if (command.substr(0, 4) == "move") {

      std::istringstream iss(command.substr(5));
      std::string from, to;
      iss >> from >> to;

      if (!board.hasPieceAt(from)) {

        std::cout << "No piece at " << from << ".\n";
        continue;
      }

      PieceConfig piece = board.getPieceAt(from);
      
      if (piece.color != currentPlayer) {
        std::cout << "That is not your piece.\n";
        continue;
      }

      if (!moveValidator.isValidMove(from, to, piece)) {
        std::cout << "Invalid move for " << piece.type << ".\n";
        continue;
      }

      if (board.hasPieceAt(to)) {
        PieceConfig captured = board.getPieceAt(to);
        std::cout << "Captured " << captured.color << " " << captured.type << "!\n";
      }

      board.movePiece(from, to);
      portals.handleMove(from, to, piece.color);
      moveHistory.push({from, to});

      std::cout << "Move completed.\n";
      turnCount++;
      currentPlayer = (currentPlayer == "white") ? "black" : "white";
    } else if (command == "undo") {
      handleUndo();
    } else if (command == "quit") {
      std::cout << "Game ended by user.\n";
      return;
    } else {
      std::cout << "Invalid command. Try again.\n";
    }
  }

  std::cout << "\nGame over. Turn limit reached.\n";
}

void GameManager::handleUndo() {
  if (moveHistory.empty()) {
    std::cout << "Nothing to undo.\n";
    return;
  }

  MoveRecord lastMove = moveHistory.top();
  moveHistory.pop();

  board.undoMove(lastMove.from, lastMove.to);
  currentPlayer = (currentPlayer == "white") ? "black" : "white";
  turnCount--;

  std::cout << "Undo completed.\n";
}

void GameManager::displayBoard() {
  board.display();
}
