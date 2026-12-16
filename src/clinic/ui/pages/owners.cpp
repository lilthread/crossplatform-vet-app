#include "pages.hpp"
#include "../components/components.hpp"

#include <imgui.h>
#include <exception>

namespace Vet::inline v1::UI
{
  auto owners(Context& ctx) -> void
  {
    heading("Owners", "People responsible for your patients.");

    if (::ImGui::Button("+ Add owner"))
      ::ImGui::OpenPopup("Add owner");

    if (::ImGui::BeginTable("owners", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders))
    {
      ::ImGui::TableSetupColumn("NAME");
      ::ImGui::TableSetupColumn("PHONE");
      ::ImGui::TableSetupColumn("EMAIL");
      ::ImGui::TableSetupColumn("ADDRESS");
      ::ImGui::TableSetupColumn("DELETE");

      ::ImGui::TableHeadersRow();

      auto const owners = ctx.db.listOwners(ctx.search);
      OwnerId delete_id{};

      for (auto const& o : owners)
      {
        ::ImGui::TableNextRow();

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(o.full_name.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(o.phone.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(o.email.c_str());

        ::ImGui::TableNextColumn();
        ::ImGui::TextUnformatted(o.address.c_str());

        ::ImGui::TableNextColumn();

        ::ImGui::PushID(static_cast<int>(o.id.value));

        if (::ImGui::SmallButton("Delete"))
          delete_id = o.id;

        ::ImGui::PopID();
      }

      ::ImGui::EndTable();

      if (delete_id)
      {
        try
        {
          ctx.db.deleteOwner(delete_id);
        }
        catch (std::exception const& e)
        {
          ctx.logError(e.what());
        }
      }
    }
  }
}
