#include "clinic_service.hpp"
#include <cmath>
#include <cstdint>
#include <exception>
#include <expected>
#include <ranges>

namespace Vet::inline v1
{
  namespace
  {
    // TODO: INPUT VALIDATION
  }

  auto ClinicService::saveOwner(Owner const& o) noexcept -> Result<OwnerId>
  {
    if (o.full_name.empty())
      return std::unexpected("Owner name is required.");
    // if (!o.email.empty() && !std::contains(o.email, "@"))
    // return std::unexpected("Email address is invalid.");
    try
    {
      if (o.id)
      {
        if (!m_db.updateOwner(o))
          return std::unexpected("Owner not found");
        return o.id;
      }
      return m_db.insertOwner(o);
    }
    catch (std::exception const& e)
    {
      return std::unexpected(e.what());
    }
  }

  auto ClinicService::savePatient(Patient const& p) noexcept -> Result<PatientId>
  {
    try
    {
      if (p.id)
      {
        if (!m_db.updatePatient(p))
          return std::unexpected("Patient not found.");
        return p.id;
      }
      return m_db.insertPatient(p);
    }
    catch (std::exception const& e)
    {
      return std::unexpected(e.what());
    }
  }

  auto ClinicService::saveAppointment(Appointment const& a) noexcept -> Result<AppointmentId>
  {
    try
    {
      return m_db.insertAppointment(a);
    }
    catch (std::exception const& e)
    {
      return std::unexpected(e.what());
    }
  }

  auto ClinicService::saveMedicalRecord(MedicalRecord const& r) noexcept -> Result<RecordId>
  {
    try
    {
      return m_db.insertMedicalRecord(r);
    }
    catch (std::exception const& e)
    {
      return std::unexpected(e.what());
    }
  }
}
