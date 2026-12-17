#include "database.hpp"
#include <sqlite3.h>
#include <cstdint>
#include <string>
#include <type_traits>
#include <utility>
#include <chrono>
#include "queries.hpp"

namespace Vet::inline v1
{
  namespace
  {
    class Stmt final
    {
    public:
      ~Stmt()
      {
        ::sqlite3_finalize(m_stmt);
      }

      Stmt(::sqlite3* db, char const* sql)
      {
        if (::sqlite3_prepare_v2(db, sql, -1, &m_stmt, nullptr) != SQLITE_OK)
          throw std::runtime_error(::sqlite3_errmsg(db));
      }

      Stmt(const Stmt&) = delete;
      void operator=(const Stmt&) = delete;

      auto get() const noexcept -> ::sqlite3_stmt*
      {
        return m_stmt;
      }

      auto bindText(int index, std::string const& value) noexcept -> void
      {
        ::sqlite3_bind_text(m_stmt, index, value.c_str(), -1, SQLITE_TRANSIENT);
      }

      template <class T>
      auto bindId(int index, Id<T> id) noexcept -> void
      {
        ::sqlite3_bind_int64(m_stmt, index, id.value);
      }

      template <class E>
        requires std::is_enum_v<E>
      auto bindEnum(int index, E value) noexcept -> void
      {
        ::sqlite3_bind_int(m_stmt, index, static_cast<int>(std::to_underlying(value)));
      }

      auto bindNull(int index) noexcept -> void
      {
        ::sqlite3_bind_null(m_stmt, index);
      }

      auto bindDate(int index, std::chrono::year_month_day date) noexcept -> void
      {
        char buffer[16]{};

        std::snprintf(buffer,
                      sizeof(buffer),
                      "%04d-%02u-%02u",
                      static_cast<int>(date.year()),
                      static_cast<unsigned>(date.month()),
                      static_cast<unsigned>(date.day()));

        bindText(index, std::string{buffer});
      }

      auto bindDateTime(int index, std::chrono::sys_seconds datetime) noexcept -> void
      {
        auto dp = floor<std::chrono::days>(datetime);
        std::chrono::year_month_day date{dp};
        std::chrono::hh_mm_ss time{datetime - dp};

        char buffer[32]{};

        std::snprintf(buffer,
                      sizeof(buffer),
                      "%04d-%02u-%02u %02lld:%02lld:%02lld",
                      static_cast<int>(date.year()),
                      static_cast<unsigned>(date.month()),
                      static_cast<unsigned>(date.day()),
                      static_cast<long long>(time.hours().count()),
                      static_cast<long long>(time.minutes().count()),
                      static_cast<long long>(time.seconds().count()));

        bindText(index, std::string{buffer});
      }

      auto done() -> void
      {
        if (::sqlite3_step(m_stmt) != SQLITE_DONE)
          throw std::runtime_error(::sqlite3_errmsg(::sqlite3_db_handle(m_stmt)));
      }

      auto stepRow() -> bool
      {
        const int rc = ::sqlite3_step(m_stmt);
        if (rc == SQLITE_ROW)
          return true;
        if (rc == SQLITE_DONE)
          return false;
        throw std::runtime_error(::sqlite3_errmsg(::sqlite3_db_handle(m_stmt)));
      }

      auto colText(int index) noexcept -> std::string
      {
        auto const* p = ::sqlite3_column_text(m_stmt, index);
        return p ? reinterpret_cast<const char*>(p) : "";
      }

      auto colInt64(int index) noexcept -> ::sqlite3_int64
      {
        return ::sqlite3_column_int64(m_stmt, index);
      }

      template <class E>
        requires std::is_enum_v<E>
      auto colEnum(int index) noexcept -> E
      {
        return static_cast<E>(::sqlite3_column_int(m_stmt, index));
      }

      auto colDate(int index) noexcept -> std::chrono::year_month_day
      {
        auto value = colText(index);

        int y{}, m{}, d{};

        if (std::sscanf(value.c_str(), "%4d-%2d-%2d", &y, &m, &d) != 3)
          return std::chrono::year_month_day{};

        auto date = std::chrono::year{y} / std::chrono::month{static_cast<unsigned>(m)}
                    / std::chrono::day{static_cast<unsigned>(d)};

        return date.ok() ? date : std::chrono::year_month_day{};
      }

      auto colDateTime(int index) noexcept -> std::chrono::sys_seconds
      {
        auto value = colText(index);

        int y{}, m{}, d{}, h{}, min{}, s{};

        if (std::sscanf(value.c_str(), "%4d-%2d-%2d %2d:%2d:%2d", &y, &m, &d, &h, &min, &s) != 6)
          return {};

        auto date = std::chrono::year{y} / std::chrono::month{static_cast<unsigned>(m)}
                    / std::chrono::day{static_cast<unsigned>(d)};

        if (!date.ok() || h < 0 || h > 23 || min < 0 || min > 59 || s < 0 || s > 59)
          return {};

        return std::chrono::sys_days{date} + std::chrono::hours{h} + std::chrono::minutes{min}
               + std::chrono::seconds{s};
      }

    private:
      ::sqlite3_stmt* m_stmt{};
    };

    static auto readOwner(Stmt& s) noexcept -> Owner
    {
      return {.id = OwnerId{s.colInt64(0)},
              .full_name = s.colText(1),
              .phone = s.colText(2),
              .email = s.colText(3),
              .address = s.colText(4)};
    }

    static auto readPatient(Stmt& s) noexcept -> Patient
    {
      return Patient{.id = PatientId{s.colInt64(0)},
                     .owner_id = OwnerId{s.colInt64(1)},
                     .name = s.colText(2),
                     .species = s.colText(3),
                     .breed = s.colText(4),
                     .sex = s.colEnum<Sex>(5),
                     .birth_date = s.colDate(6),
                     .notes = s.colText(7)};
    }

    static auto readAppointment(Stmt& s) noexcept -> Appointment
    {
      return Appointment{.id = AppointmentId{s.colInt64(0)},
                         .patient_id = PatientId{s.colInt64(1)},
                         .starts_at = s.colDateTime(2),
                         .reason = s.colText(3),
                         .status = s.colEnum<AppointmentStatus>(4)};
    }

    static auto readMedicalRecord(Stmt& s) noexcept -> MedicalRecord
    {
      return MedicalRecord{.id = RecordId{s.colInt64(0)},
                           .patient_id = PatientId{s.colInt64(1)},
                           .appointment_id = AppointmentId{s.colInt64(2)},
                           .recorded_at = s.colDate(3),
                           .diagnosis = s.colText(4),
                           .treatment = s.colText(5),
                           .notes = s.colText(6)};
    }
  }

  // Impl Database

  Database::Database(std::filesystem::path const& path)
  {
    if (::sqlite3_open(path.c_str(), &m_db) != SQLITE_OK) [[unlikely]]
    {
      char const* msg = m_db ? ::sqlite3_errmsg(m_db) : "SQLite open failed";
      if (m_db)
        ::sqlite3_close(m_db);
      m_db = nullptr;
      throw std::runtime_error(msg);
    }
    ::sqlite3_busy_timeout(m_db, 3000);
    exec("PRAGMA foreign_keys = ON;");
  }

  Database::~Database()
  {
    if (m_db)
      ::sqlite3_close(m_db);
  }

  auto Database::initialize() -> void
  {
    exec(sql::initialize);
  }

  auto Database::exec(char const* sql) const -> void
  {
    if (char* errormsg = nullptr; ::sqlite3_exec(m_db, sql, nullptr, nullptr, &errormsg) != SQLITE_OK)
    {
      char const* message = errormsg ? errormsg : ::sqlite3_errmsg(m_db);
      ::sqlite3_free(errormsg);
      throw std::runtime_error(message);
    }
  }

  auto Database::insertOwner(Owner const& owners) -> OwnerId
  {
    auto s = Stmt{m_db, sql::insert_owner};
    s.bindText(1, owners.full_name);
    s.bindText(2, owners.phone);
    s.bindText(3, owners.email);
    s.bindText(4, owners.address);
    s.done();
    return OwnerId{::sqlite3_last_insert_rowid(m_db)};
  }

  auto Database::insertPatient(Patient const& patient) -> PatientId
  {
    auto s = Stmt{m_db, sql::insert_patient};
    s.bindId(1, patient.owner_id);
    s.bindText(2, patient.name);
    s.bindText(3, patient.species);
    s.bindText(4, patient.breed);
    s.bindEnum(5, patient.sex);
    s.bindDate(6, patient.birth_date);
    s.bindText(7, patient.notes);
    s.done();
    return PatientId{::sqlite3_last_insert_rowid(m_db)};
  }

  auto Database::insertAppointment(Appointment const& appointment) -> AppointmentId
  {
    auto s = Stmt{m_db, sql::insert_appointment};
    s.bindId(1, appointment.patient_id);
    s.bindDateTime(2, appointment.starts_at);
    s.bindText(3, appointment.reason);
    s.bindEnum(4, appointment.status);
    s.done();
    return AppointmentId{::sqlite3_last_insert_rowid(m_db)};
  }

  auto Database::insertMedicalRecord(MedicalRecord const& mrecord) -> RecordId
  {
    auto s = Stmt{m_db, sql::insert_record};
    s.bindId(1, mrecord.patient_id);
    s.bindId(2, mrecord.appointment_id);
    s.bindDate(3, mrecord.recorded_at);
    s.bindText(4, mrecord.diagnosis);
    s.bindText(5, mrecord.treatment);
    s.bindText(6, mrecord.notes);
    s.done();
    return RecordId{::sqlite3_last_insert_rowid(m_db)};
  }

  auto Database::getOwner(OwnerId id) const -> std::optional<Owner>
  {
    auto s = Stmt{m_db, sql::get_owner};
    s.bindId(1, id);
    if (!s.stepRow())
      return std::nullopt;
    return readOwner(s);
  }

  auto Database::getPatient(PatientId id) const -> std::optional<Patient>
  {
    auto s = Stmt{m_db, sql::get_patient};
    s.bindId(1, id);
    if (!s.stepRow())
      return std::nullopt;
    return readPatient(s);
  }

  auto Database::listOwners(std::string const& search) const -> std::vector<Owner>
  {
    auto s = Stmt{m_db, sql::list_owners};
    const auto q = "%" + search + "%";
    s.bindText(1, q);
    s.bindText(2, q);

    auto out = std::vector<Owner>{};

    while (s.stepRow())
    {
      out.push_back(readOwner(s));
    }
    return out;
  }

  auto Database::listPatients(std::string const& search) const -> std::vector<Patient>
  {
    auto s = Stmt{m_db, sql::list_patients};
    const auto q = "%" + search + "%";
    s.bindText(1, q);
    s.bindText(2, q);
    s.bindText(3, q);

    auto out = std::vector<Patient>{};

    while (s.stepRow())
    {
      out.push_back(readPatient(s));
    }
    return out;
  }

  auto Database::listAppointments(const std::string& from, const std::string& to) const -> std::vector<Appointment>
  {
    auto s = Stmt{m_db, sql::list_appointments};
    s.bindText(1, from);
    s.bindText(2, from);
    s.bindText(3, to);
    s.bindText(4, to);

    auto out = std::vector<Appointment>{};

    while (s.stepRow())
    {
      out.push_back(readAppointment(s));
    }
    return out;
  }

  auto Database::listMedicalRecords(PatientId patient_id) const -> std::vector<MedicalRecord>
  {
    auto s = Stmt{m_db, sql::list_records};
    s.bindId(1, patient_id);
    auto out = std::vector<MedicalRecord>{};

    while (s.stepRow())
    {
      out.push_back(readMedicalRecord(s));
    }
    return out;
  }

  auto Database::listMedicalRecords() const -> std::vector<MedicalRecord>
  {
    auto s = Stmt{m_db, sql::list_records_all};
    auto out = std::vector<MedicalRecord>{};

    while (s.stepRow())
    {
      out.push_back(readMedicalRecord(s));
    }
    return out;
  }

  auto Database::updateOwner(Owner const& o) -> bool
  {
    auto s = Stmt{m_db, sql::update_owner};
    s.bindText(1, o.full_name);
    s.bindText(2, o.phone);
    s.bindText(3, o.email);
    s.bindText(4, o.address);
    s.bindId(5, o.id);
    s.done();
    return changesOk();
  }

  auto Database::updatePatient(Patient const& p) -> bool
  {
    auto s = Stmt{m_db, sql::update_patient};
    s.bindId(1, p.owner_id);
    s.bindText(2, p.name);
    s.bindText(3, p.species);
    s.bindText(4, p.breed);
    s.bindEnum(5, p.sex);
    s.bindDate(6, p.birth_date);
    s.bindText(7, p.notes);
    s.bindId(8, p.id);
    s.done();
    return changesOk();
  }

  auto Database::updateAppointmentStatus(AppointmentId id, AppointmentStatus status) -> bool
  {
    auto s = Stmt{m_db, sql::update_appointment};
    s.bindEnum(1, status);
    s.bindId(2, id);
    s.done();
    return changesOk();
  }

  auto Database::deleteOwner(OwnerId id) -> bool
  {
    auto s = Stmt{m_db, sql::delete_owner};
    s.bindId(1, id);
    s.done();
    return changesOk();
  }

  auto Database::deletePatient(PatientId id) -> bool
  {
    auto s = Stmt{m_db, sql::delete_patient};
    s.bindId(1, id);
    s.done();
    return changesOk();
  }

  auto Database::deleteAppointment(AppointmentId id) -> bool
  {
    auto s = Stmt{m_db, sql::delete_appointment};
    s.bindId(1, id);
    s.done();
    return changesOk();
  }

  auto Database::count(Table t) const -> std::int64_t
  {
    const char* sql = nullptr;
    switch (t)
    {
      case Table::Owners:
        sql = sql::count_owners;
        break;
      case Table::Patients:
        sql = sql::count_patients;
        break;
      case Table::Appointments:
        sql = sql::count_appts;
        break;
      case Table::MedicalRecords:
        sql = sql::count_records;
        break;
    }
    Stmt s{m_db, sql};
    s.stepRow();
    return ::sqlite3_column_int(s.get(), 0);
  }

  auto Database::changesOk() const noexcept -> bool
  {
    return ::sqlite3_changes(m_db) != 0;
  }
}
