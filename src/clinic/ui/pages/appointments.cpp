#include "pages.hpp"
#include "../components/components.hpp"

#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto appointments(Context& ctx) -> void
  {
    heading("Appointments", "Schedule and update clinic visits.");

    if (::ImGui::Button("+ New appointment"))
      ::ImGui::OpenPopup("New appointment");

    if (::ImGui::BeginTable("appointments", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders))
    {
      ::ImGui::TableSetupColumn("WHEN");
      ::ImGui::TableSetupColumn("PATIENT");
      ::ImGui::TableSetupColumn("REASON");
      ::ImGui::TableSetupColumn("STATUS");
      ::ImGui::TableSetupColumn("COMPLETE");

      ::ImGui::TableHeadersRow();

      for (auto const& a : ctx.db.listAppointments("", ""))
      {
        auto p = ctx.db.getPatient(a.patient_id);

        ::ImGui::TableNextRow();

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(a.starts_at.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p ? p->name.c_str() : "—");

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(a.reason.c_str());

        ::ImGui::TableNextColumn();
        const auto status = ToString(a.status);
        ::ImGui::TextUnformatted(status.c_str());

        ::ImGui::TableNextColumn();

        ::ImGui::PushID(static_cast<int>(a.id.value));

        if (a.status != AppointmentStatus::Completed && ::ImGui::SmallButton("Complete"))
        {
          try
          {
            ctx.db.updateAppointmentStatus(a.id, AppointmentStatus::Completed);
          }
          catch (std::exception const& e)
          {
            ctx.logError(e.what());
          }
        }

        ::ImGui::PopID();
      }

      ::ImGui::EndTable();
    }
  }
}
