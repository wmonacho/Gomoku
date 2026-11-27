#pragma once

#include <SFML/Graphics.hpp>
#include <imgui.h>
#include "app/Dto.hpp"
#include "ui/UiUtils.hpp"

class OptionsView {
public:
    OptionsView();

    // Ouvre la page et copie les noms actuels depuis GameInfo dans les buffers
    void open(const GameInfo& gameInfo);

    // Rendu pleine page des options
    void render(sf::RenderWindow& window, GameInfo& gameInfo);

    bool isOpen() const { return m_isOpen; }
    void close()        { m_isOpen = false; }

private:
    bool m_isOpen = false;
    char m_p1NameBuffer[64];
    char m_p2NameBuffer[64];
};