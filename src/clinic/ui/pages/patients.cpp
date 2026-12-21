#include "../components/components.hpp"
#include "pages.hpp"

#include <imgui.h>
#include <imgui_stdlib.h>
#include <algorithm>

namespace Vet::inline v1::UI
{
  auto patients(Context& ctx) -> void
  {
    heading("Patients", "Register and manage animals.");

    ::ImGui::SetNextItemWidth(280);

    ::ImGui::InputTextWithHint("##patientsearch", "Search name, species or breed", &ctx.dialogs.search);

    ::ImGui::SameLine();

    if (::ImGui::Button("+ Register patient"))
    {
      ctx.dialogs.patient_open = true;
      ::ImGui::OpenPopup("Register patient");
    }

    if (::ImGui::BeginTable("patients", 6, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable))
    {
      ::ImGui::TableSetupColumn("NAME");
      ::ImGui::TableSetupColumn("SPECIES");
      ::ImGui::TableSetupColumn("BREED");
      ::ImGui::TableSetupColumn("OWNER");
      ::ImGui::TableSetupColumn("SEX");
      ::ImGui::TableSetupColumn("DELETE");

      ::ImGui::TableHeadersRow();

      PatientId delete_id{};

      for (auto const& p : ctx.patients)
      {
        auto owner = std::ranges::find_if(ctx.owners, [id = p.owner_id](auto const& o) { return o.id == id; });

        ::ImGui::TableNextRow();

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p.name.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p.species.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p.breed.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(owner != ctx.owners.end() ? owner->full_name.c_str() : "—");

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p.sex.c_str());

        ::ImGui::TableNextColumn();

        ::ImGui::PushID(static_cast<int>(p.id.value));

        if (::ImGui::Button("Delete", ::ImVec2(-FLT_MIN, 0)))
          delete_id = p.id;

        ::ImGui::PopID();
      }

      ::ImGui::EndTable();

      if (delete_id)
      {
        if (!ctx.db.deletePatient(delete_id))
          ctx.logError("Error couldn't delete patient");
        else
          ctx.data_dirty = true;
      }
    }
  }
}
