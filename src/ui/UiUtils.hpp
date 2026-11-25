#pragma once

#include <imgui.h>

inline void add_space(int count = 1) {
    for (int i = 0; i < count; ++i) {
        ImGui::Spacing();
    }
}