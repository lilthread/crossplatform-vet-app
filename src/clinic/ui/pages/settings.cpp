#include <imgui.h>
#include "../components/components.hpp"
#include "pages.hpp"

namespace Vet::inline v1::UI
{
  // TODO:
  auto settings(Context&) -> void
  {
    heading("Settings", "Application information.");

    ::ImGui::TextWrapped(
      "ClinVet stores clinic data in a local SQLite database. "
      "Back up the database file regularly.");

  /*
    static char const* themes[] = {"Dark", "Light"};

    int selected = static_cast<int>(ctx.current_theme);

    if (::ImGui::Combo("Appearance", &selected, themes, IM_ARRAYSIZE(themes)))
    {
      ctx.current_theme = static_cast<Theme>(selected);
      changeTheme(ctx.current_theme);
    }*/
  }
}
