#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <imgui.h>
#include <vector>
#include "OptionsView.hpp"
#include "ui/UiUtils.hpp"
#include "app/Dto.hpp"
#include "app/GameService.hpp"
#include "ui/Leaderboard.hpp"

class MainMenu {
    public:
        MainMenu();
        ~MainMenu();

        void            setTitleFont(ImFont* font);
        void            render(sf::RenderWindow& window, GameInfo& gameInfo, GameService& gameService);
        bool            isTipsEnabled() const;
        bool            loadBackgroundFrames(int totalFrames = 60);

    private:
        void            renderBackground(sf::RenderWindow& window);
        void            renderHeader(const ImVec2& windowSize);
        void            renderModeButtons(const ImVec2& windowSize, GameInfo& gameInfo, GameService& gameService);
        void            renderOptions(const ImVec2& windowSize, GameInfo& gameInfo);
        void            clearInfo(GameInfo& gameInfo);

        ImFont*                     m_titleFont = nullptr;
        std::vector<sf::Texture>    m_bgTextures{};
        sf::Sprite                  m_bgSprite{};
        sf::Clock                   m_animClock{};
        int                         m_currentFrame = 0;
        float                       m_frameDuration = 0.06f;
        int                         m_frameDirection = 1;
        OptionsView                 m_optionsView;
        Leaderboard                 m_leaderboard;
};