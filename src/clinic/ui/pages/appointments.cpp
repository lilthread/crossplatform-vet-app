#include "../components/components.hpp"
#include "pages.hpp"

#include <imgui.h>
#include <stdexcept>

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

      for (auto const& a : ctx.appointments)
      {
        auto p = std::ranges::find_if(ctx.patients, [id = a.patient_id](auto const& p) { return p.id == id; });

        ::ImGui::TableNextRow();

        ::ImGui::TableNextColumn();

        auto recorded = std::format("{:%Y-%m-%d %H:%M:%S}", a.starts_at);
        ::ImGui::TextUnformatted(recorded.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p != ctx.patients.end() ? p->name.c_str() : "—");

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(a.reason.c_str());

        ::ImGui::TableNextColumn();
        const auto status = ToString(a.status);
        ::ImGui::TextUnformatted(status);

        ::ImGui::TableNextColumn();

        ::ImGui::PushID(static_cast<int>(a.id.value));

        if (a.status != AppointmentStatus::Completed && ::ImGui::SmallButton("Complete"))
        {
          try
          {
            if (ctx.db.updateAppointmentStatus(a.id, AppointmentStatus::Completed))
              ctx.data_dirty = true;
          }
          catch (std::runtime_error const& e)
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
