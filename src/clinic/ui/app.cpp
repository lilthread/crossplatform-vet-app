#include "app.hpp"

#include <imgui.h>
#include <stdexcept>
#include "components/components.hpp"
#include "context.hpp"
#include "pages/pages.hpp"

namespace Vet::inline v1::UI
{
  auto App::render() -> void
  {
    refreshData();

    auto ctx = Context{.db = m_db,
                       .service = m_service,
                       .patients = m_patients,
                       .owners = m_owners,
                       .appointments = m_appointments,
                       .records = m_records,
                       .dialogs = m_dialogs,
                       .data_dirty = m_data_dirty};

    ::ImGui::Begin("Veterinary Clinic",
                   nullptr,
                   ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize
                     | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);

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

    m_dialogs.patient(ctx);
    m_dialogs.owner(ctx);
    m_dialogs.appointment(ctx);
    m_dialogs.record(ctx);

    /*if (m_error[0] != '\0')
    {
      ::ImGui::Spacing();

      ::ImGui::TextColored(::ImVec4(1.F, .25F, .25F, 1.F), "%s", m_error);
    }*/

    ::ImGui::EndChild();
    ::ImGui::End();
  }

  auto App::refreshData() noexcept -> void
  {
    if (!m_data_dirty) [[likely]]
      return;

    try
    {
      m_patients = m_db.listPatients("");
      m_owners = m_db.listOwners("");
      m_appointments = m_db.listAppointments("", "");
      m_records = m_db.listMedicalRecords();

      m_data_dirty = false;
    }
    catch (std::runtime_error const& e)
    {
      std::println("{}", e.what());
    }
  }
}  // namespace Vet
