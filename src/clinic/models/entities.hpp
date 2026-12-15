#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include "types.hpp"

namespace Vet::inline v1
{
  struct Owner final
  {
    OwnerId id{};
    std::string full_name{};
    std::string phone{};
    std::string email{};
    std::string address{};
  };

  struct Patient final
  {
    PatientId id{};
    OwnerId owner_id{};
    std::string name{};
    std::string species{};
    std::string breed{};
    Sex sex{Sex::Unknown};
    Date birth_date;
    std::string notes{};
  };

  struct Appointment final
  {
    std::optional<AppointmentId> id{};
    PatientId patient_id{};
    DateTime starts_at{};
    std::string reason{};
    AppointmentStatus status{AppointmentStatus::Scheduled};
  };

  struct MedicalRecord final
  {
    RecordId id{};
    PatientId patient_id{};
    AppointmentId appointment_id{};
    std::string recorded_at{};
    std::string diagnosis{};
    std::string treatment{};
    std::string notes{};
  };

}
