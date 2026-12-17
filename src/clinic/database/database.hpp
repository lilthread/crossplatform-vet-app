#pragma once
#include <sqlite3.h>
#include <clinic/models/entities.hpp>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace Vet::inline v1
{
  enum class Table
  {
    Owners,
    Patients,
    Appointments,
    MedicalRecords
  };

  class Database final
  {
  public:
    ~Database();
    explicit Database(std::filesystem::path const& path);
    auto initialize() -> void;

    auto insertOwner(Owner const&) -> OwnerId;
    auto insertPatient(Patient const&) -> PatientId;
    auto insertAppointment(Appointment const&) -> AppointmentId;
    auto insertMedicalRecord(MedicalRecord const&) -> RecordId;

    auto getOwner(OwnerId) const -> std::optional<Owner>;
    auto getPatient(PatientId) const -> std::optional<Patient>;

    auto listOwners(std::string const&) const -> std::vector<Owner>;
    auto listPatients(std::string const&) const -> std::vector<Patient>;
    auto listAppointments(std::string const&, std::string const&) const -> std::vector<Appointment>;
    auto listMedicalRecords(PatientId) const -> std::vector<MedicalRecord>;
    auto listMedicalRecords() const -> std::vector<MedicalRecord>;

    auto updateOwner(Owner const&) -> bool;
    auto updatePatient(Patient const&) -> bool;
    auto updateAppointmentStatus(AppointmentId, AppointmentStatus) -> bool;

    auto deleteOwner(OwnerId) -> bool;
    auto deletePatient(PatientId) -> bool;
    auto deleteAppointment(AppointmentId) -> bool;

    auto count(Table) const -> std::int64_t;

    Database(Database&&) = delete;
    Database(const Database&) = delete;
    void operator=(Database&&) = delete;
    void operator=(const Database&) = delete;

  private:
    ::sqlite3* m_db{};

    auto exec(char const* str) const -> void;
    auto changesOk() const noexcept -> bool;
  };

}
