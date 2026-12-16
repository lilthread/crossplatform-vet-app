#include "pages.hpp"

#include "../components/components.hpp"

#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto dashboard(Context& ctx) -> void
  {
    heading("Clinic overview", "A summary of your veterinary clinic.");

    if (::ImGui::Button("+ Register patient"))
      ::ImGui::OpenPopup("Register patient");

    ::ImGui::SameLine();

    if (::ImGui::Button("+ Add owner"))
      ::ImGui::OpenPopup("Add owner");

    ::ImGui::SameLine();

    if (::ImGui::Button("+ Appointment"))
      ::ImGui::OpenPopup("New appointment");

    ::ImGui::Spacing();

    if (::ImGui::BeginTable("stats", 4, ImGuiTableFlags_SizingStretchSame))
    {
      ::ImGui::TableNextColumn();
      statCard("PATIENTS", static_cast<int>(ctx.db.count(Table::Patients)), "Registered animals");

      ::ImGui::TableNextColumn();
      statCard("OWNERS", static_cast<int>(ctx.db.count(Table::Owners)), "Registered owners");

      ::ImGui::TableNextColumn();
      statCard("APPOINTMENTS", static_cast<int>(ctx.db.count(Table::Appointments)), "All appointments");

      ::ImGui::TableNextColumn();
      statCard("MEDICAL RECORDS", static_cast<int>(ctx.db.count(Table::MedicalRecords)), "Clinical history");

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

      for (auto const& a : ctx.db.listAppointments("", ""))
      {
        auto p = ctx.db.getPatient(a.patient_id);

        ::ImGui::TableNextRow();

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(a.starts_at.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p ? p->name.c_str() : "(missing)");

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(a.reason.c_str());

        ::ImGui::TableNextColumn();
        const auto status = ToString(a.status);
        ::ImGui::TextUnformatted(status.c_str());
      }

      ::ImGui::EndTable();
    }
  }
}
