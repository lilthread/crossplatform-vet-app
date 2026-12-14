#pragma  once
#include <cstdint>
#include <string>

namespace Vet::inline v1
{
using Id    = std::int64_t;

struct Owner
{
  Id          id {};
  std::string full_name {};
  std::string phone {};
  std::string email {};
  std::string address {};
};

struct Patient
{
  Id          id{};
  Id          owner_id{};
  std::string name {};
  std::string species {};
  std::string breed {};
  std::string sex {};
  std::string birth_date {}; // ISO-8601: YYYY-MM-DD; empty if unknown
  std::string notes {};
};

struct Appointment
{
  Id          id {};
  Id          patient_id {};
  std::string starts_at {}; // ISO-8601 local date/time: YYYY-MM-DD HH:MM
  std::string reason {};
  std::string status {"scheduled"};
};

struct MedicalRecord
{
  Id          id {};
  Id          patient_id {};
  Id          appointment_id {}; // 0 means not linked to an appointment
  std::string recorded_at {}; // ISO-8601 local date/time
  std::string diagnosis {};
  std::string treatment {};
  std::string notes {};
};

}
