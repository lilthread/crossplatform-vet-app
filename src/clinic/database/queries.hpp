#pragma once

namespace Vet::inline v1::sql
{
  inline constexpr auto initialize = R"SQL(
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

  inline constexpr auto insert_owner =
    "INSERT INTO owners(full_name, phone, email, address) "
    "VALUES (?, ?, ?, ?)";

  inline constexpr auto insert_patient =
    "INSERT INTO patients(owner_id,name,species,breed,sex,birth_date,notes) "
    "VALUES(?,?,?,?,?,?,?)";

  inline constexpr auto insert_appointment =
    "INSERT INTO appointments(patient_id,starts_at,reason,status) VALUES(?,?,?,?)";

  inline constexpr auto insert_record =
    "INSERT INTO medical_records(patient_id,appointment_id,recorded_at,diagnosis,treatment,notes) "
    "VALUES(?,NULLIF(?,0),?,?,?,?)";

  inline constexpr auto get_owner =
    "SELECT id, full_name, phone, email, address "
    "FROM owners WHERE id = ?";

  inline constexpr auto get_patient =
    "SELECT id,owner_id,name,species,breed,sex,birth_date,notes "
    "FROM patients WHERE id=?";

  inline constexpr auto list_owners =
    "SELECT id, full_name, phone, email, address "
    "FROM owners "
    "WHERE full_name LIKE ? OR phone LIKE ? "
    "ORDER BY full_name";

  inline constexpr auto list_patients =
    "SELECT id,owner_id,name,species,breed,sex,birth_date,notes FROM patients "
    "WHERE name LIKE ? OR species LIKE ? OR breed LIKE ? ORDER BY name";

  inline constexpr auto list_appointments =
    "SELECT id,patient_id,starts_at,reason,status FROM appointments "
    "WHERE (?='' OR starts_at>=?) AND (?='' OR starts_at<=?) "
    "ORDER BY starts_at";

  inline constexpr auto list_records =
    "SELECT id,patient_id,COALESCE(appointment_id,0),recorded_at,"
    "diagnosis,treatment,notes FROM medical_records "
    "WHERE patient_id=? ORDER BY recorded_at DESC";

  inline constexpr auto list_records_all = "SELECT * FROM medical_records";

  inline constexpr auto update_owner =
    "UPDATE owners SET full_name=?, phone=?, email=?, "
    "address=? WHERE id=?";

  inline constexpr auto update_patient =
    "UPDATE patients SET owner_id=?,name=?,species=?,breed=?,sex=?,"
    "birth_date=?,notes=? WHERE id=?";

  inline constexpr auto update_appointment = "UPDATE appointments SET status=? WHERE id=?";

  inline constexpr auto delete_owner = "DELETE FROM owners WHERE id=?";

  inline constexpr auto delete_patient = "DELETE FROM patients WHERE id=?";

  inline constexpr auto delete_appointment = "DELETE FROM appointments WHERE id=?";

  inline constexpr auto count_owners = "SELECT COUNT(*) FROM owners";
  inline constexpr auto count_patients = "SELECT COUNT(*) FROM patients";
  inline constexpr auto count_appts = "SELECT COUNT(*) FROM appointments";
  inline constexpr auto count_records = "SELECT COUNT(*) FROM medical_records";
}
