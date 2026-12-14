#include "ui/OptionsView.hpp"
#include <cstring>
#include <cstdio>

OptionsView::OptionsView() {
    std::memset(m_p1NameBuffer, 0, sizeof(m_p1NameBuffer));
    std::memset(m_p2NameBuffer, 0, sizeof(m_p2NameBuffer));
}

void OptionsView::open(const GameInfo& gameInfo) {
    std::snprintf(m_p1NameBuffer, sizeof(m_p1NameBuffer), "%s", gameInfo.p1Info.name.c_str());
    std::snprintf(m_p2NameBuffer, sizeof(m_p2NameBuffer), "%s", gameInfo.p2Info.name.c_str());
    m_isOpen = true;
}

void OptionsView::render(sf::RenderWindow& window, GameInfo& gameInfo) {
    if (!m_isOpen) return;

    ImVec2 windowSize(static_cast<float>(window.getSize().x),
                      static_cast<float>(window.getSize().y));

    float panelWidth = 440.0f;
    float panelHeight = 290.0f;

    ImGui::SetNextWindowPos(ImVec2((windowSize.x - panelWidth) * 0.5f,
                                   (windowSize.y - panelHeight) * 0.5f));
    ImGui::SetNextWindowSize(ImVec2(panelWidth, panelHeight));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize
                           | ImGuiWindowFlags_NoMove
                           | ImGuiWindowFlags_NoCollapse;

    ImGui::Begin("Options", nullptr, flags);

    add_space();
    ImGui::Text("Player configuration");
    ImGui::Separator();
    add_space();

    // Champ Joueur 1
    ImGui::Text("Name for player 1 :");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputText("##p1_name", m_p1NameBuffer, sizeof(m_p1NameBuffer));

    add_space(2);

    // Champ Joueur 2
    ImGui::Text("Name for player 2 :");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputText("##p2_name", m_p2NameBuffer, sizeof(m_p2NameBuffer));

    add_space(5);
    
    const char* difficultyLabels[] = { "Easy", "Medium", "Hard" };
    ImGui::Text("AI configuration");
    ImGui::Separator();
    add_space();

    ImGui::Text("Player 1 level of AI");
    int p1Diff = static_cast<int>(gameInfo.p1Info.difficulty);
    if (ImGui::Combo("##P1Difficulty", &p1Diff, difficultyLabels, IM_ARRAYSIZE(difficultyLabels))) {
        gameInfo.p1Info.difficulty = static_cast<Difficulty>(p1Diff);
    }

    add_space(2);

    ImGui::Text("Player 2 level of AI");
    int p2Diff = static_cast<int>(gameInfo.p2Info.difficulty);
    if (ImGui::Combo("##P2Difficulty", &p2Diff, difficultyLabels, IM_ARRAYSIZE(difficultyLabels))) {
        gameInfo.p2Info.difficulty = static_cast<Difficulty>(p2Diff);
    }

    // Boutons centrés
    float btnW = 140.0f;
    float btnH = 36.0f;
    float spacing = 20.0f;
    float totalW = (btnW * 2.0f) + spacing;
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - totalW) * 0.5f);

    if (ImGui::Button("Enregistrer", ImVec2(btnW, btnH))) {
        if (m_p1NameBuffer[0] != '\0') {
            gameInfo.p1Info.name = m_p1NameBuffer;
        }
        if (m_p2NameBuffer[0] != '\0') {
            gameInfo.p2Info.name = m_p2NameBuffer;
        }
        m_isOpen = false;
    }

    ImGui::SameLine(0.0f, spacing);

    if (ImGui::Button("Retour", ImVec2(btnW, btnH))) {
        m_isOpen = false;
    }

    ImGui::End();
}