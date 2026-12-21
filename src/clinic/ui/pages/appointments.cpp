#include <imgui.h>
#include <clinic/models/types.hpp>
#include <stdexcept>
#include "../components/components.hpp"
#include "pages.hpp"
#include <algorithm>

namespace Vet::inline v1::UI
{
  constexpr std::array kStatuses{AppointmentStatus::Scheduled,
                                 AppointmentStatus::Confirmed,
                                 AppointmentStatus::Completed,
                                 AppointmentStatus::Cancelled,
                                 AppointmentStatus::NoShow};

  auto appointments(Context& ctx) -> void
  {
    heading("Appointments", "Schedule and update clinic visits.");

    if (::ImGui::Button("+ New appointment"))
    {
      ctx.dialogs.appointment_open = true;
      ::ImGui::OpenPopup("New appointment");
    }

    if (::ImGui::BeginTable("appointments", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders))
    {
      ::ImGui::TableSetupColumn("WHEN");
      ::ImGui::TableSetupColumn("PATIENT");
      ::ImGui::TableSetupColumn("REASON");
      ::ImGui::TableSetupColumn("STATUS");
      ::ImGui::TableHeadersRow();

      for (auto const& a : ctx.appointments)
      {
        auto p = std::ranges::find_if(ctx.patients, [id = a.patient_id](auto const& p) { return p.id == id; });

        ::ImGui::TableNextRow();
        ::ImGui::PushID(static_cast<int>(a.id.value));

        ::ImGui::TableNextColumn();

        auto const when = std::format("{:%Y-%m-%d %H:%M}", a.starts_at);

        ::ImGui::TextUnformatted(when.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p != ctx.patients.end() ? p->name.c_str() : "—");

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(a.reason.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::SetNextItemWidth(-FLT_MIN);
        if (::ImGui::BeginCombo("##status", ToString(a.status)))
        {
          for (auto const s : kStatuses)
          {
            bool const selected = s == a.status;
            if (::ImGui::Selectable(ToString(s), selected) && !selected)
            {
              try
              {
                if (ctx.db.updateAppointmentStatus(a.id, s))
                  ctx.data_dirty = true;
              }
              catch (std::runtime_error const& e)
              {
                ctx.logError(e.what());
              }
            }
            if (selected)
              ::ImGui::SetItemDefaultFocus();
          }
          ::ImGui::EndCombo();
        }

        ::ImGui::PopID();
      }

      ::ImGui::EndTable();
    }
  }
}
