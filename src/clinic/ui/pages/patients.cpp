#include "pages.hpp"
#include "../components/components.hpp"

#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto patients(Context& ctx) -> void
  {
    heading("Patients", "Register and manage animals.");

    ::ImGui::SetNextItemWidth(280);

    ::ImGui::InputTextWithHint("##patientsearch", "Search name, species or breed", ctx.search, 128);

    ::ImGui::SameLine();

    if (::ImGui::Button("+ Register patient"))
      ::ImGui::OpenPopup("Register patient");

    if (::ImGui::BeginTable("patients", 6, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable))
    {
      ::ImGui::TableSetupColumn("NAME");
      ::ImGui::TableSetupColumn("SPECIES");
      ::ImGui::TableSetupColumn("BREED");
      ::ImGui::TableSetupColumn("OWNER");
      ::ImGui::TableSetupColumn("SEX");
      ::ImGui::TableSetupColumn("DELETE");

      ::ImGui::TableHeadersRow();

      auto const patients = ctx.db.listPatients(ctx.search);

      PatientId delete_id{};

      for (auto const& p : patients)
      {
        auto owner = ctx.db.getOwner(p.owner_id);

        ::ImGui::TableNextRow();

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p.name.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p.species.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(p.breed.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(owner ? owner->full_name.c_str() : "—");

        ::ImGui::TableNextColumn();
        const auto sex = ToString(p.sex);
        ::ImGui::TextUnformatted(sex.c_str());

        ::ImGui::TableNextColumn();

        ::ImGui::PushID(static_cast<int>(p.id.value));

        if (::ImGui::SmallButton("Delete"))
          delete_id = p.id;

        ::ImGui::PopID();
      }

      ::ImGui::EndTable();

      if (delete_id)
      {
        try
        {
          ctx.db.deletePatient(delete_id);
        }
        catch (std::exception const& e)
        {
          ctx.logError(e.what());
        }
      }
    }
  }
}
