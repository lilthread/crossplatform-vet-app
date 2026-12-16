#include "components.hpp"
#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto heading(const char* title, const char* subtitle) noexcept -> void
  {
    ::ImGui::Text("%s", title);
    ::ImGui::TextDisabled("%s", subtitle);
    ::ImGui::Spacing();
  }
}
