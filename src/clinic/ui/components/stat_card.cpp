#include <imgui.h>
#include "components.hpp"

namespace Vet::inline v1::UI
{
  auto statCard(char const* label, int value, char const* hint) -> void
  {
    if (::ImGui::BeginChild(
          label, {0, 100}, true, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
    {
      ::ImGui::TextDisabled("%s", label);

      ::ImGui::Spacing();

      ::ImGui::SetWindowFontScale(1.4F);
      ::ImGui::Text("%d", value);
      ::ImGui::SetWindowFontScale(1.0F);

      ::ImGui::TextDisabled("%s", hint);
    }
    ::ImGui::EndChild();
  }
}
