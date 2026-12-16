#include "components.hpp"
#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto statCard(const char* label, int value, const char* hint) noexcept -> void
  {
    ::ImGui::BeginChild(label, ::ImVec2(0, 100), true);

    ::ImGui::TextDisabled("%s", label);
    ::ImGui::Spacing();

    ::ImGui::SetWindowFontScale(1.7F);
    ::ImGui::Text("%d", value);
    ::ImGui::SetWindowFontScale(1.0F);

    ::ImGui::TextDisabled("%s", hint);

    ::ImGui::EndChild();
  }
}
