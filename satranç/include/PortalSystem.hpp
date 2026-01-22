#ifndef PORTAL_SYSTEM_HPP
#define PORTAL_SYSTEM_HPP

#include "ConfigReader.hpp"
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>

class PortalSystem {
public:
  PortalSystem(const GameConfig& config);

  bool isValidPortalMove(const std::string& from,
                         const std::string& to,
                         const std::string& color) const;

  void handleMove(const std::string& from,
                  const std::string& to,
                  const std::string& color);

  void updateCooldowns();
  void undoLast();
  bool isInCooldown(const std::string& portalId) const;

  std::unordered_map<std::string, int> getCooldownStatus() const;

private:
  struct CooldownEntry {

    std::string portalId;
    int turnsLeft;
  };

  GameConfig config;
  std::queue<CooldownEntry> cooldownQueue;
  std::vector<std::string> currentlyCooling;

  void startCooldown(const std::string& portalId, int duration);
 
};

#endif
