#pragma once

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <string>
#include <vector>
#include <utility>

class Leaderboard {
public:
    Leaderboard() = default;

    void open(const std::string& filepath = "leaderboard.csv");
    bool isOpen() const { return m_isOpen; }
    void render(sf::RenderWindow& window);

private:
    void loadTopEntries(const std::string& filepath);

    bool m_isOpen = false;
    std::vector<std::pair<std::string, int>> m_topEntries;
};