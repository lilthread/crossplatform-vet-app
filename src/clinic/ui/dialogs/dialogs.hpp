#pragma once
#include <clinic/models/entities.hpp>

namespace Vet::inline v1::UI
{
  struct Context;

  struct Dialogs final
  {
    bool patient_open = false;
    bool owner_open = false;
    bool appointment_open = false;
    bool record_open = false;
    char search[128]{};
    char name[128]{};
    char species[64]{};
    char breed[80]{};
    Date date{std::chrono::year{2000}, std::chrono::month{1}, std::chrono::day{1}};
    char notes[512]{};
    char owner_name[128]{};
    char phone[40]{};
    char email[128]{};
    char address[200]{};
    char reason[256]{};
    DateTime recorded_at{};
    char diagnosis[512]{};
    char treatment[512]{};
    char record_notes[512]{};
    char const* sex{};
    OwnerId selected_owner{};
    PatientId selected_patient{};
    PatientId selected_record_patient{};

    auto patient(Context& ctx) -> void;
    auto owner(Context& ctx) -> void;
    auto appointment(Context& ctx) -> void;
    auto record(Context& ctx) -> void;
  };
}
