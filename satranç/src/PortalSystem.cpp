#include "PortalSystem.hpp"
#include <algorithm>

PortalSystem::PortalSystem(const GameConfig& config) : config(config) {}

bool PortalSystem::isValidPortalMove(const std::string& from,
                                     const std::string& to,
                                     const std::string& color) const {

  for (const auto& portal : config.portals) {

    std::string entryKey = std::to_string(portal.positions.entry.x) + "," + std::to_string(portal.positions.entry.y);
    std::string exitKey  = std::to_string(portal.positions.exit.x) + "," + std::to_string(portal.positions.exit.y);

    if (from == entryKey && to == exitKey && !isInCooldown(portal.id)) {
      for (const auto& allowed : portal.properties.allowed_colors) {

        if (allowed == color)
          return true;
      }
    }
  }
  return false;
}

void PortalSystem::handleMove(const std::string& from,
                              const std::string& to,
                              const std::string& color) {

  for (const auto& portal : config.portals) {
    std::string entryKey = std::to_string(portal.positions.entry.x) + "," + std::to_string(portal.positions.entry.y);
    std::string exitKey  = std::to_string(portal.positions.exit.x) + "," + std::to_string(portal.positions.exit.y);

    if (from == entryKey && to == exitKey) {
      startCooldown(portal.id, portal.properties.cooldown);

      return;
    }
  }
}

void PortalSystem::startCooldown(const std::string& portalId, int duration) {

  cooldownQueue.push({portalId, duration});

  currentlyCooling.push_back(portalId);
}

void PortalSystem::updateCooldowns() {

  int n = cooldownQueue.size();

  for (int i = 0; i < n; ++i) {

    CooldownEntry entry = cooldownQueue.front();
    
    entry.turnsLeft--;

    if (entry.turnsLeft > 0) {

      cooldownQueue.push(entry);

    } else {
      currentlyCooling.erase(
        std::remove(currentlyCooling.begin(), currentlyCooling.end(), entry.portalId),
        currentlyCooling.end());
    }


  }
}

bool PortalSystem::isInCooldown(const std::string& portalId) const {

  return std::find(currentlyCooling.begin(), currentlyCooling.end(), portalId) != currentlyCooling.end();
}

void PortalSystem::undoLast() {
  if (!cooldownQueue.empty()) {
    CooldownEntry entry = cooldownQueue.back();

    cooldownQueue.pop();

    currentlyCooling.erase(
      std::remove(currentlyCooling.begin(), currentlyCooling.end(), entry.portalId),
      currentlyCooling.end());
  }
}

std::unordered_map<std::string, int> PortalSystem::getCooldownStatus() const {
  std::unordered_map<std::string, int> status;

  std::queue<CooldownEntry> temp = cooldownQueue;

  while (!temp.empty()) {
    const auto& entry = temp.front();
    
    status[entry.portalId] = entry.turnsLeft;
    temp.pop();
  }
  return status;
}
