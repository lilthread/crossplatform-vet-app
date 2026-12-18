#include <imgui.h>
#include <chrono>
#include "components.hpp"

namespace Vet::inline v1::UI
{
  using namespace std::chrono;

  namespace
  {
    // Compact int field with a "-" / "+" free look: fixed width, no step buttons.
    inline auto CompactInt(char const* id, int* value, float width) -> bool
    {
      ::ImGui::SetNextItemWidth(width);
      return ::ImGui::InputInt(id, value, 0, 0); // step = 0 hides the +/- buttons
    }

    inline auto CompactU32(char const* id, unsigned* value, float width) -> bool
    {
      ::ImGui::SetNextItemWidth(width);
      return ::ImGui::InputScalar(id, ImGuiDataType_U32, value);
    }
  } // namespace

  auto DateInput(char const* label, std::chrono::year_month_day& date) -> bool
  {
    int year = static_cast<int>(date.year());
    unsigned month = static_cast<unsigned>(date.month());
    unsigned day = static_cast<unsigned>(date.day());

    bool changed = false;

    ::ImGui::PushID(label);
    ::ImGui::Text("%s", label);

    // Widths based on font size so it scales with DPI / font changes
    float const em = ::ImGui::GetFontSize();
    float const w_year = em * 5.0f;
    float const w_small = em * 3.0f;

    changed |= CompactInt("##year", &year, w_year);
    ::ImGui::SameLine();
    changed |= CompactU32("##month", &month, w_small);
    ::ImGui::SameLine();
    changed |= CompactU32("##day", &day, w_small);
    ::ImGui::SameLine();
    ::ImGui::TextDisabled("Y / M / D");

    ::ImGui::PopID();

    if (changed)
    {
      auto new_date = std::chrono::year{year} / std::chrono::month{month} / std::chrono::day{day};

      if (new_date.ok())
        date = new_date;
    }

    return changed;
  }

  auto DateTimeInput(char const* label, std::chrono::sys_seconds& datetime) -> bool
  {
    auto date_point = floor<days>(datetime);
    year_month_day date{date_point};
    hh_mm_ss time{datetime - date_point};

    int year = static_cast<int>(date.year());
    unsigned month = static_cast<unsigned>(date.month());
    unsigned day = static_cast<unsigned>(date.day());

    int hour = static_cast<int>(time.hours().count());
    int minute = static_cast<int>(time.minutes().count());

    bool changed = false;

    ::ImGui::PushID(label);
    ::ImGui::Text("%s", label);

    float const em = ::ImGui::GetFontSize();
    float const w_year = em * 5.0f;
    float const w_small = em * 3.0f;

    // Date row
    changed |= CompactInt("##year", &year, w_year);
    ::ImGui::SameLine();
    changed |= CompactU32("##month", &month, w_small);
    ::ImGui::SameLine();
    changed |= CompactU32("##day", &day, w_small);
    ::ImGui::SameLine();
    ::ImGui::TextDisabled("Y / M / D");

    // Time row
    changed |= CompactInt("##hour", &hour, w_small);
    ::ImGui::SameLine();
    ::ImGui::TextUnformatted(":");
    ::ImGui::SameLine();
    changed |= CompactInt("##minute", &minute, w_small);
    ::ImGui::SameLine();
    ::ImGui::TextDisabled("H : M");

    ::ImGui::PopID();

    if (changed)
    {
      auto new_date = std::chrono::year{year} / std::chrono::month{month} / std::chrono::day{day};

      if (new_date.ok() && hour >= 0 && hour < 24 && minute >= 0 && minute < 60)
      {
        datetime = std::chrono::sys_days{new_date} + std::chrono::hours{hour} + std::chrono::minutes{minute};
      }
    }

    return changed;
  }
} // namespace Vet::inline v1::UI
