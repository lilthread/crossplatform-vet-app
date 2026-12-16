#include "pages.hpp"
#include "../components/components.hpp"

#include <imgui.h>

namespace Vet::inline v1::UI
{
    auto settings(Context&) -> void
    {
        heading(
            "Settings",
            "Application information."
        );

        ::ImGui::TextWrapped(
            "ClinVet stores clinic data in a local SQLite database. "
            "Back up the database file regularly."
        );
    }
}
