#pragma once
#include <clinic/models/entities.hpp>
#include "../context.hpp"

namespace Vet::inline v1::UI
{
  class Dialogs final
  {
  public:
    auto render(Context& ctx) -> void;

  private:
    char m_name[128]{};
    char m_species[64]{};
    char m_breed[80]{};
    Date m_date{std::chrono::year{2000}, std::chrono::month{1}, std::chrono::day{1}};
    char m_notes[512]{};

    char m_owner_name[128]{};
    char m_phone[40]{};
    char m_email[128]{};
    char m_address[200]{};

    char m_reason[256]{};

    DateTime m_recorded_at{};
    char m_diagnosis[512]{};
    char m_treatment[512]{};
    char m_record_notes[512]{};

    Sex m_sex{Sex::Unknown};

    OwnerId m_selected_owner{};
    PatientId m_selected_patient{};
    PatientId m_selected_record_patient{};

    auto patient(Context& ctx) -> void;
    auto owner(Context& ctx) -> void;
    auto appointment(Context& ctx) -> void;
    auto record(Context& ctx) -> void;
  };
}
