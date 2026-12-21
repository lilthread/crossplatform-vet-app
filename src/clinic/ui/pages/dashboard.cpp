#include "pages.hpp"

#include "../components/components.hpp"

#include <imgui.h>
#include <algorithm>

namespace Vet::inline v1::UI
{
  auto dashboard(Context& ctx) -> void
  {
    heading("Clinic overview", "A summary of your veterinary clinic.");

    if (::ImGui::Button("+ Register patient"))
    {
      ctx.dialogs.patient_open = true;
      ::ImGui::OpenPopup("Register patient");
    }

    ::ImGui::SameLine();

    if (::ImGui::Button("+ Add owner"))
    {
      ctx.dialogs.owner_open = true;
      ::ImGui::OpenPopup("Add owner");
    }

    ::ImGui::SameLine();

    if (::ImGui::Button("+ Appointment"))
    {
      ctx.dialogs.appointment_open = true;
      ::ImGui::OpenPopup("New appointment");
    }

    ::ImGui::Spacing();

    if (::ImGui::BeginTable("stats", 4, ImGuiTableFlags_SizingStretchSame))
    {
      ::ImGui::TableNextColumn();
      statCard("PATIENTS", static_cast<int>(ctx.patients.size()));

      ::ImGui::TableNextColumn();
      statCard("OWNERS", static_cast<int>(ctx.owners.size()));

      ::ImGui::TableNextColumn();
      statCard("APPOINTMENTS", static_cast<int>(ctx.appointments.size()));

      ::ImGui::TableNextColumn();
      statCard("MEDICAL RECORDS", static_cast<int>(ctx.records.size()));

      ::ImGui::EndTable();
    }

    ::ImGui::Spacing();

    heading("Upcoming appointments", "Scheduled clinic visits");

    if (::ImGui::BeginTable("upcoming", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders))
    {
      ::ImGui::TableSetupColumn("DATE / TIME");
      ::ImGui::TableSetupColumn("PATIENT");
      ::ImGui::TableSetupColumn("REASON");
      ::ImGui::TableSetupColumn("STATUS");

      ::ImGui::TableHeadersRow();

      for (auto const& a : ctx.appointments)
      {
        auto p = std::ranges::find_if(ctx.patients, [id = a.patient_id](auto const& p) { return p.id == id; });

        ::ImGui::TableNextRow();

        ::ImGui::TableNextColumn();

        auto recorded = std::format("{:%Y-%m-%d %H:%M:%S}", a.starts_at);
        ::ImGui::TextUnformatted(recorded.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p != ctx.patients.end() ? p->name.c_str() : "(missing)");

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(a.reason.c_str());

        ::ImGui::TableNextColumn();
        const auto status = ToString(a.status);
        ::ImGui::TextUnformatted(status);
      }

      ::ImGui::EndTable();
    }
  }
}
