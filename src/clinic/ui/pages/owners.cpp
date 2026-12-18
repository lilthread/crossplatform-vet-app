#include "../components/components.hpp"
#include "pages.hpp"

#include <imgui.h>
#include <exception>
#include <stdexcept>

namespace Vet::inline v1::UI
{
  auto owners(Context& ctx) -> void
  {
    heading("Owners", "People responsible for your patients.");

    if (::ImGui::Button("+ Add owner"))
    {
      ctx.dialogs.owner_open = true;
      ::ImGui::OpenPopup("Add owner");
    }

    if (::ImGui::BeginTable("owners", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders))
    {
      ::ImGui::TableSetupColumn("NAME");
      ::ImGui::TableSetupColumn("PHONE");
      ::ImGui::TableSetupColumn("EMAIL");
      ::ImGui::TableSetupColumn("ADDRESS");
      ::ImGui::TableSetupColumn("DELETE");

      ::ImGui::TableHeadersRow();

      OwnerId delete_id{};

      for (auto const& o : ctx.owners)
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

        if (::ImGui::Button("Delete", ::ImVec2(-FLT_MIN, 0)))
          delete_id = o.id;

        ::ImGui::PopID();
      }

      ::ImGui::EndTable();

      if (delete_id)
      {
        try
        {
          if (ctx.db.deleteOwner(delete_id))
            ctx.data_dirty = true;
        }
        catch (std::runtime_error const& e)
        {
          ctx.logError(e.what());
        }
      }
    }
  }
}
