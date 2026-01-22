#ifndef MOVE_VALIDATOR_HPP
#define MOVE_VALIDATOR_HPP

#include "ChessBoard.hpp"
#include "PortalSystem.hpp"

class MoveValidator {
public:
  MoveValidator(const ChessBoard& board, const PortalSystem& portals);

  // Taş kurallarına göre hamle geçerli mi?
  bool isValidMove(const std::string& from,
                   const std::string& to,
                   const PieceConfig& piece) const;

  // Portal kuralları dahil tüm kuralları içeren tam kontrol
  bool isValidMove(const std::string& from,
                   const std::string& to,
                   const std::string& playerColor) const;
  
  bool isPathClear(const std::string& from,
                 const std::string& to,
                 const PieceConfig& piece) const;

std::vector<std::string> getNeighbors(const std::string& pos,
                                      const PieceConfig& piece) const;
                 

private:
  const ChessBoard& board;
  const PortalSystem& portals;
};

#endif
