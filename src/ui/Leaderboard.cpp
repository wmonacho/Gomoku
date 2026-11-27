#include "ui/Leaderboard.hpp"
#include "ui/UiUtils.hpp"
#include <fstream>
#include <filesystem>
#include <algorithm>

void Leaderboard::open(const std::string& filepath) {
    loadTopEntries(filepath);
    m_isOpen = true;
}

void Leaderboard::loadTopEntries(const std::string& filepath) {
    m_topEntries.clear();

    if (!std::filesystem::exists(filepath)) {
        return;
    }

    std::ifstream inFile(filepath);
    std::string line;

    while (std::getline(inFile, line)) {
        if (line.empty() || line == "name,wins") {
            continue;
        }

        std::size_t commaPos = line.find_last_of(',');
        if (commaPos == std::string::npos) {
            continue;
        }

        std::string name = line.substr(0, commaPos);
        try {
            int wins = std::stoi(line.substr(commaPos + 1));
            m_topEntries.emplace_back(name, wins);
        } catch (...) {
            continue;
        }
    }

    std::sort(m_topEntries.begin(), m_topEntries.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    if (m_topEntries.size() > 10) {
        m_topEntries.resize(10);
    }
}

void Leaderboard::render(sf::RenderWindow& window) {
    if (!m_isOpen) {
        return;
    }

    ImVec2 windowSize(static_cast<float>(window.getSize().x),
                      static_cast<float>(window.getSize().y));

    float panelWidth = 460.0f;
    float panelHeight = 420.0f;

    ImGui::SetNextWindowPos(ImVec2((windowSize.x - panelWidth) * 0.5f,
                                   (windowSize.y - panelHeight) * 0.5f));
    ImGui::SetNextWindowSize(ImVec2(panelWidth, panelHeight));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize
                           | ImGuiWindowFlags_NoMove
                           | ImGuiWindowFlags_NoCollapse;

    ImGui::Begin("Leaderboard - Top 10", nullptr, flags);

    add_space();

    if (m_topEntries.empty()) {
        const char* emptyMsg = "Play the game before check here !";
        float textW = ImGui::CalcTextSize(emptyMsg).x;
        ImGui::SetCursorPosX((panelWidth - textW) * 0.5f);
        ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "%s", emptyMsg);
    } else {
        ImGuiTableFlags tableFlags = ImGuiTableFlags_BordersInnerH
                                   | ImGuiTableFlags_RowBg
                                   | ImGuiTableFlags_SizingStretchProp;

        if (ImGui::BeginTable("LeaderboardTable", 3, tableFlags)) {
            ImGui::TableSetupColumn("Rang", ImGuiTableColumnFlags_WidthFixed, 60.0f);
            ImGui::TableSetupColumn("Joueur", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Victoires", ImGuiTableColumnFlags_WidthFixed, 90.0f);
            ImGui::TableHeadersRow();

            for (std::size_t i = 0; i < m_topEntries.size(); ++i) {
                ImGui::TableNextRow();

                // Rang
                ImGui::TableSetColumnIndex(0);
                if (i == 0) {
                    ImGui::TextColored(ImVec4(0.95f, 0.77f, 0.25f, 1.0f), "#1");
                } else {
                    ImGui::Text("#%zu", i + 1);
                }

                // Nom du joueur
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%s", m_topEntries[i].first.c_str());

                // Victoires
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%d", m_topEntries[i].second);
            }

            ImGui::EndTable();
        }
    }

    // Bouton Retour fixé en bas du panneau
    float btnW = 140.0f;
    float btnH = 36.0f;
    ImGui::SetCursorPosY(panelHeight - btnH - 20.0f);
    ImGui::SetCursorPosX((panelWidth - btnW) * 0.5f);

    if (ImGui::Button("Retour", ImVec2(btnW, btnH))) {
        m_isOpen = false;
    }

    ImGui::End();
}