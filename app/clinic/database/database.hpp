#pragma once
#include <sqlite3.h>
#include <filesystem>
#include <optional>
#include <vector>
#include "../models/entities.hpp"

namespace Vet::inline v1
{
  class Database final
  {
  public:
    explicit Database(std::filesystem::path const& path);
    auto initialize() -> void;

    auto get() const noexcept -> ::sqlite3*
    {
      return m_db;
    }

    // API
    auto insertOwner(Owner const&) -> Id;
    auto insertPatient(Patient const&) -> Id;
    auto insertAppointment(Appointment const&) -> Id;
    auto insertMedicalRecord(MedicalRecord const&) -> Id;

    auto getOwner(Id) const -> std::optional<Owner>;
    auto getPatient(Id) const -> std::optional<Patient>;

    auto listOwners(std::string const&) const -> std::vector<Owner>;
    auto listPatients(std::string const&) const -> std::vector<Patient>;
    auto listAppointments(std::string const&, std::string const&) const -> std::vector<Appointment>;
    auto listMedicalRecords(Id) const -> std::vector<MedicalRecord>;

    auto updateOwner(Owner const&) -> bool;
    auto updatePatient(Patient const&) -> bool;
    auto updateAppointmentStatus(Id, std::string const&) -> bool;

    auto deleteOwner(Id) -> bool;
    auto deletePatient(Id) -> bool;
    auto deleteAppointment(Id) -> bool;

    auto count(const std::string&) const -> int;
    // Others
    Database(Database&&) = delete;
    Database(const Database&) = delete;
    void operator=(Database&&) = delete;
    void operator=(const Database&) = delete;
    ~Database();

  private:
    auto exec(char const* str) const -> void;
    ::sqlite3* m_db{};
  };

}
