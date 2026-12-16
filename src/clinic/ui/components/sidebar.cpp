#include "components.hpp"

#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto sidebar(Page& current) -> void
  {
    ::ImGui::BeginChild("sidebar", ::ImVec2(215, 0), true);

    ::ImGui::Text("ClinVet");
    ::ImGui::TextDisabled("Veterinary clinic");

    ::ImGui::Separator();

    auto item = [&current](const char* label, Page page) -> void
    {
      const bool active = current == page;

      if (active)
        ::ImGui::PushStyleColor(ImGuiCol_Button, ::ImVec4(.12F, .40F, .33F, 1.F));

      if (::ImGui::Button(label, ::ImVec2(-1, 38)))
        current = page;

      if (active)
        ::ImGui::PopStyleColor();
    };

    item("Dashboard", Page::Dashboard);
    item("Patients", Page::Patients);
    item("Owners", Page::Owners);
    item("Appointments", Page::Appointments);
    item("Medical records", Page::Records);

    ::ImGui::Spacing();
    ::ImGui::Separator();

    item("Settings", Page::Settings);

    ::ImGui::EndChild();
  }
}
