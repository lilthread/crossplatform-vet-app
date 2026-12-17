#include "../components/components.hpp"
#include "pages.hpp"

#include <imgui.h>
#include <format>

namespace Vet::inline v1::UI
{
  auto records(Context& ctx) -> void
  {
    heading("Medical records", "Clinical history for each patient.");

    if (ctx.patients.empty())
    {
      ::ImGui::TextDisabled("Register a patient before creating a record.");
      return;
    }

    if (::ImGui::Button("+ Add medical record"))
      ::ImGui::OpenPopup("New medical record");

    for (auto const& p : ctx.patients)
    {
      ::ImGui::PushID(static_cast<int>(p.id.value));

      if (::ImGui::TreeNode("patient", "%s", p.name.c_str()))
      {
        for (auto const& r : ctx.records)
        {
          if (r.patient_id != p.id)
            continue;

          auto recorded = std::format("{:%Y-%m-%d}", r.recorded_at);

          ::ImGui::Text("%s | %s",
                        recorded.c_str(),
                        r.diagnosis.c_str());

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
