#include <imgui.h>
#include <chrono>
#include "components.hpp"

namespace Vet::inline v1::UI
{
  using namespace std::chrono;

  auto DateInput(char const* label, std::chrono::year_month_day& date) -> bool
  {
    int year = static_cast<int>(date.year());
    unsigned month = static_cast<unsigned>(date.month());
    unsigned day = static_cast<unsigned>(date.day());

    bool changed = false;

    ::ImGui::PushID(label);

    ::ImGui::Text("%s", label);

    changed |= ::ImGui::InputInt("Year", &year);
    changed |= ::ImGui::InputScalar("Month", ImGuiDataType_U32, &month);
    changed |= ::ImGui::InputScalar("Day", ImGuiDataType_U32, &day);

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

    int hour = time.hours().count();
    int minute = time.minutes().count();

    bool changed = false;

    ::ImGui::PushID(label);

    ::ImGui::Text("%s", label);

    changed |= ::ImGui::InputInt("Year", &year);
    changed |= ::ImGui::InputScalar("Month", ImGuiDataType_U32, &month);
    changed |= ::ImGui::InputScalar("Day", ImGuiDataType_U32, &day);

    changed |= ::ImGui::InputInt("Hour", &hour);
    changed |= ::ImGui::InputInt("Minute", &minute);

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
}
