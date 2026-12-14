#include "database.hpp"
#include <sqlite3.h>
#include <cstdint>
#include <functional>
#include <string>

namespace Vet::inline v1
{
  namespace
  {
    constexpr static const char* _INIT = R"SQL(
    CREATE TABLE IF NOT EXISTS owners (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      full_name TEXT NOT NULL,
      phone TEXT NOT NULL DEFAULT '',
      email TEXT NOT NULL DEFAULT '',
      address TEXT NOT NULL DEFAULT '',
      created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
    );
    CREATE TABLE IF NOT EXISTS patients (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      owner_id INTEGER NOT NULL REFERENCES owners(id) ON DELETE RESTRICT,
      name TEXT NOT NULL,
      species TEXT NOT NULL,
      breed TEXT NOT NULL DEFAULT '',
      sex TEXT NOT NULL DEFAULT '',
      birth_date TEXT NOT NULL DEFAULT '',
      notes TEXT NOT NULL DEFAULT '',
      created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
    );
    CREATE INDEX IF NOT EXISTS idx_patients_owner ON patients(owner_id);
    CREATE INDEX IF NOT EXISTS idx_patients_name ON patients(name);
    CREATE TABLE IF NOT EXISTS appointments (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      patient_id INTEGER NOT NULL REFERENCES patients(id) ON DELETE CASCADE,
      starts_at TEXT NOT NULL,
      reason TEXT NOT NULL DEFAULT '',
      status TEXT NOT NULL DEFAULT 'scheduled'
        CHECK(status IN ('scheduled','confirmed','completed','cancelled','no_show')),
      created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
    );
    CREATE INDEX IF NOT EXISTS idx_appointments_starts ON appointments(starts_at);
    CREATE TABLE IF NOT EXISTS medical_records (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      patient_id INTEGER NOT NULL REFERENCES patients(id) ON DELETE CASCADE,
      appointment_id INTEGER REFERENCES appointments(id) ON DELETE SET NULL,
      recorded_at TEXT NOT NULL,
      diagnosis TEXT NOT NULL,
      treatment TEXT NOT NULL DEFAULT '',
      notes TEXT NOT NULL DEFAULT ''
    );
)SQL";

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

      auto text(int index, std::string const& value) -> void
      {
        ::sqlite3_bind_text(m_stmt, index, value.c_str(), -1, SQLITE_TRANSIENT);
      }

      auto integer(int index, Id value) -> void
      {
        ::sqlite3_bind_int64(m_stmt, index, value);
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

      auto done() -> void
      {
        if (::sqlite3_step(m_stmt) != SQLITE_DONE)
          throw std::runtime_error(::sqlite3_errmsg(::sqlite3_db_handle(m_stmt)));
      }

      auto colStr(int index) -> std::string
      {
        auto const* p = ::sqlite3_column_text(m_stmt, index);
        return p ? reinterpret_cast<const char*>(p) : "";
      }

      auto colInt64(int index) -> ::sqlite3_int64
      {
        return ::sqlite3_column_int64(m_stmt, index);
      }

      auto readOwner() -> Owner
      {
        return {
          .id = colInt64(0), .full_name = colStr(1), .phone = colStr(2), .email = colStr(3), .address = colStr(4)};
      }

      auto readPatient() -> Patient
      {
        return Patient{.id = colInt64(0),
                       .owner_id = colInt64(1),
                       .name = colStr(2),
                       .species = colStr(3),
                       .breed = colStr(4),
                       .sex = colStr(5),
                       .birth_date = colStr(6),
                       .notes = colStr(7)};
      }

    private:
      ::sqlite3_stmt* m_stmt{};
    };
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
    exec(_INIT);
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

  auto Database::insertOwner(Owner const& owners) -> Id
  {
    auto s = Stmt{m_db, "INSERT INTO owners(full_name,phone,email,address) VALUES(?,?,?,?)"};
    s.text(1, owners.full_name);
    s.text(2, owners.phone);
    s.text(3, owners.email);
    s.text(4, owners.address);
    s.done();
    return ::sqlite3_last_insert_rowid(m_db);
  }

  auto Database::insertPatient(Patient const& patient) -> Id
  {
    auto s = Stmt{m_db,
                  "INSERT INTO patients(owner_id,name,species,breed,sex,birth_date,notes) "
                  "VALUES(?,?,?,?,?,?,?)"};
    s.integer(1, patient.owner_id);
    s.text(2, patient.name);
    s.text(3, patient.species);
    s.text(4, patient.breed);
    s.text(5, patient.sex);
    s.text(6, patient.birth_date);
    s.text(7, patient.notes);
    s.done();
    return ::sqlite3_last_insert_rowid(m_db);
  }

  auto Database::insertAppointment(Appointment const& appointment) -> Id
  {
    auto s = Stmt{m_db, "INSERT INTO appointments(patient_id,starts_at,reason,status) VALUES(?,?,?,?)"};
    s.integer(1, appointment.patient_id);
    s.text(2, appointment.starts_at);
    s.text(3, appointment.reason);
    s.text(4, appointment.status);
    s.done();
    return ::sqlite3_last_insert_rowid(m_db);
  }

  auto Database::insertMedicalRecord(MedicalRecord const& mrecord) -> Id
  {
    auto s = Stmt{m_db,
                  "INSERT INTO medical_records(patient_id,appointment_id,recorded_at,"
                  "diagnosis,treatment,notes) VALUES(?,NULLIF(?,0),?,?,?,?)"};
    s.integer(1, mrecord.patient_id);
    s.integer(2, mrecord.appointment_id);
    s.text(3, mrecord.recorded_at);
    s.text(4, mrecord.diagnosis);
    s.text(5, mrecord.treatment);
    s.text(6, mrecord.notes);
    s.done();
    return ::sqlite3_last_insert_rowid(m_db);
  }

  auto Database::getOwner(Id id) const -> std::optional<Owner>
  {
    auto s = Stmt{m_db, "SELECT id,full_name,phone,email,address FROM owners WHERE id=?"};
    s.integer(1, id);
    if (!s.stepRow())
      return std::nullopt;
    return s.readOwner();
  }

  auto Database::getPatient(Id id) const -> std::optional<Patient>
  {
    auto s = Stmt{m_db,
                  "SELECT id,owner_id,name,species,breed,sex,birth_date,notes "
                  "FROM patients WHERE id=?"};
    s.integer(1, id);
    if (!s.stepRow())
      return std::nullopt;
    return s.readPatient();
  }

  auto Database::listOwners(std::string const& search) const -> std::vector<Owner>
  {
    auto s = Stmt{m_db,
                  "SELECT id,full_name,phone,email,address FROM owners "
                  "WHERE full_name LIKE ? OR phone LIKE ? ORDER BY full_name"};
    const auto q = "%" + search + "%";
    s.text(1, q);
    s.text(2, q);

    auto out = std::vector<Owner>{};

    while (s.stepRow())
    {
      out.push_back(s.readOwner());
    }
    return out;
  }

  auto Database::listPatients(std::string const& search) const -> std::vector<Patient>
  {
    auto s = Stmt{m_db,
                  "SELECT id,owner_id,name,species,breed,sex,birth_date,notes FROM patients "
                  "WHERE name LIKE ? OR species LIKE ? OR breed LIKE ? ORDER BY name"};

    const auto q = "%" + search + "%";
    s.text(1, q);
    s.text(2, q);
    s.text(3, q);

    auto out = std::vector<Patient>{};

    while (s.stepRow())
    {
      out.push_back(s.readPatient());
    }
    return out;
  }

  auto Database::listAppointments(const std::string& from, const std::string& to) const -> std::vector<Appointment>
  {
    const char* sql =
      "SELECT id,patient_id,starts_at,reason,status FROM appointments "
      "WHERE (?='' OR starts_at>=?) AND (?='' OR starts_at<=?) "
      "ORDER BY starts_at";
    auto s = Stmt{m_db, sql};
    s.text(1, from);
    s.text(2, from);
    s.text(3, to);
    s.text(4, to);

    auto out = std::vector<Appointment>{};

    while (s.stepRow())
    {
      out.push_back({.id = s.colInt64(0),
                     .patient_id = s.colInt64(1),
                     .starts_at = s.colStr(2),
                     .reason = s.colStr(3),
                     .status = s.colStr(4)});
    }
    return out;
  }

  auto Database::listMedicalRecords(Id patient_id) const -> std::vector<MedicalRecord>
  {
    auto s = Stmt{m_db,
                  "SELECT id,patient_id,COALESCE(appointment_id,0),recorded_at,"
                  "diagnosis,treatment,notes FROM medical_records "
                  "WHERE patient_id=? ORDER BY recorded_at DESC"};
    s.integer(1, patient_id);
    auto out = std::vector<MedicalRecord>{};

    while (s.stepRow())
    {
      out.push_back({.id = s.colInt64(0),
                     .patient_id = s.colInt64(1),
                     .appointment_id = s.colInt64(2),
                     .recorded_at = s.colStr(3),
                     .diagnosis = s.colStr(4),
                     .treatment = s.colStr(5),
                     .notes = s.colStr(6)});
    }
    return out;
  }

  auto Database::updateOwner(Owner const& o) -> bool
  {
    auto s = Stmt{m_db, "UPDATE owners SET full_name=?,phone=?,email=?,address=? WHERE id=?"};
    s.text(1, o.full_name);
    s.text(2, o.phone);
    s.text(3, o.email);
    s.text(4, o.address);
    s.integer(5, o.id);
    s.done();
    return ::sqlite3_changes(m_db) != 0;
  }

  auto Database::updatePatient(Patient const& p) -> bool
  {
    auto s = Stmt{m_db,
                  "UPDATE patients SET owner_id=?,name=?,species=?,breed=?,sex=?,"
                  "birth_date=?,notes=? WHERE id=?"};
    s.integer(1, p.owner_id);
    s.text(2, p.name);
    s.text(3, p.species);
    s.text(4, p.breed);
    s.text(5, p.sex);
    s.text(6, p.birth_date);
    s.text(7, p.notes);
    s.integer(8, p.id);
    s.done();
    return ::sqlite3_changes(m_db) != 0;
  }

  auto Database::updateAppointmentStatus(Id id, std::string const& status) -> bool
  {
    auto s = Stmt{m_db, "UPDATE appointments SET status=? WHERE id=?"};
    s.text(1, status);
    s.integer(2, id);
    s.done();
    return ::sqlite3_changes(m_db) != 0;
  }

  auto Database::deleteOwner(Id id) -> bool
  {
    auto s = Stmt{m_db, "DELETE FROM owners WHERE id=?"};
    s.integer(1, id);
    s.done();
    return ::sqlite3_changes(m_db) != 0;
  }

  auto Database::deletePatient(Id id) -> bool
  {
    auto s = Stmt{m_db, "DELETE FROM patients WHERE id=?"};
    s.integer(1, id);
    s.done();
    return ::sqlite3_changes(m_db) != 0;
  }

  auto Database::deleteAppointment(Id id) -> bool
  {
    auto s = Stmt{m_db, "DELETE FROM appointments WHERE id=?"};
    s.integer(1, id);
    s.done();
    return ::sqlite3_changes(m_db) != 0;
  }

  auto Database::count(const std::string& table) const -> int
  {
    // Fixed allow-list: never interpolate arbitrary user input into SQL.
    if (table != "owners" && table != "patients" && table != "appointments" && table != "medical_records")
      throw std::invalid_argument("Unknown table");
    const auto sql = "SELECT COUNT(*) FROM " + table;
    auto s = Stmt{m_db, sql.c_str()};
    s.stepRow();
    return ::sqlite3_column_int(s.get(), 0);
  }
}
