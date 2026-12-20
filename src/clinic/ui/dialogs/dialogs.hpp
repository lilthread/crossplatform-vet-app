#pragma once
#include <clinic/models/entities.hpp>

namespace Vet::inline v1::UI
{
  struct Context;

  struct Dialogs final
  {
    std::string search{};
    std::string name{};
    std::string species{};
    std::string breed{};
    std::string notes{};
    std::string owner_name{};
    std::string phone{};
    std::string email{};
    std::string address{};
    std::string reason{};
    std::string diagnosis{};
    std::string treatment{};
    std::string record_notes{};
    std::string sex{"Unknown"};
    Date date{std::chrono::year{2027}, std::chrono::month{1}, std::chrono::day{1}};
    DateTime recorded_at {std::chrono::sys_days{std::chrono::year{2027} / 1 / 1}};
    OwnerId selected_owner{};
    PatientId selected_patient{};
    PatientId selected_record_patient{};
    bool patient_open = false;
    bool owner_open = false;
    bool appointment_open = false;
    bool record_open = false;

    auto patient(Context& ctx) -> void;
    auto owner(Context& ctx) -> void;
    auto appointment(Context& ctx) -> void;
    auto record(Context& ctx) -> void;
  };
}
