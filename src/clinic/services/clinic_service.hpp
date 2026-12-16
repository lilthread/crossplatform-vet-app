#pragma once
#include <clinic/database/database.hpp>
#include <cstdint>
#include <expected>

namespace Vet::inline v1
{
  class ClinicService final
  {
  public:
    template <class T>
    using Result = std::expected<T, std::string>;

    explicit ClinicService(Database& db) noexcept : m_db{db}
    {
    }

    auto saveOwner(Owner const&) noexcept -> Result<OwnerId>;
    auto savePatient(Patient const&) noexcept -> Result<PatientId>;
    auto saveAppointment(Appointment const&) noexcept -> Result<AppointmentId>;
    auto saveMedicalRecord(MedicalRecord const&) noexcept -> Result<RecordId>;
  private:
    Database& m_db;
  };
}
