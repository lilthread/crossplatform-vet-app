#include "app.hpp"

#include "components/components.hpp"
#include "context.hpp"
#include "pages/pages.hpp"

#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto App::render() -> void
  {
    Context ctx{.db = m_db, .service = m_service, .search = m_search, .error = m_error};

    ::ImGui::Begin("Veterinary Clinic",
                   nullptr,
                   ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize
                     | ImGuiWindowFlags_NoSavedSettings);

    sidebar(m_current);

    ::ImGui::SameLine();

    ::ImGui::BeginChild("content", ::ImVec2(0, 0));

    switch (m_current)
    {
      case Page::Dashboard:
        dashboard(ctx);
        break;

      case Page::Patients:
        patients(ctx);
        break;

      case Page::Owners:
        owners(ctx);
        break;

      case Page::Appointments:
        appointments(ctx);
        break;

      case Page::Records:
        records(ctx);
        break;

      case Page::Settings:
        settings(ctx);
        break;
    }

    m_dialogs.render(ctx);

    if (m_error[0] != '\0')
    {
      ::ImGui::Spacing();

      ::ImGui::TextColored(::ImVec4(1.F, .25F, .25F, 1.F), "%s", m_error);
    }

    ::ImGui::EndChild();
    ::ImGui::End();
  }
}  // namespace Vet
