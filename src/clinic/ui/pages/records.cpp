#include "pages.hpp"
#include "../components/components.hpp"

#include <imgui.h>

namespace Vet::inline v1::UI
{
  auto records(Context& ctx) -> void
  {
    heading("Medical records", "Clinical history for each patient.");

    const auto patients = ctx.db.listPatients(ctx.search);

    if (patients.empty())
    {
      ::ImGui::TextDisabled("Register a patient before creating a record.");
      return;
    }

    if (::ImGui::Button("+ Add medical record"))
      ::ImGui::OpenPopup("New medical record");

    for (auto const& p : patients)
    {
      ::ImGui::PushID(static_cast<int>(p.id.value));

      if (::ImGui::TreeNode("patient", "%s", p.name.c_str()))
      {
        for (auto const& r : ctx.db.listMedicalRecords(p.id))
        {
          ::ImGui::Text("%s | %s", r.recorded_at.c_str(), r.diagnosis.c_str());

          if (!r.treatment.empty())
            ::ImGui::TextDisabled("Treatment: %s", r.treatment.c_str());

          if (!r.notes.empty())
            ::ImGui::TextWrapped("%s", r.notes.c_str());

          ::ImGui::Separator();
        }

        ::ImGui::TreePop();
      }

      ::ImGui::PopID();
    }
  }
}
