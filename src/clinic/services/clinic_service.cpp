#include "clinic_service.hpp"
#include <cmath>
#include <cstdint>
#include <exception>
#include <expected>
#include <ranges>
#include <stdexcept>
#include <string_view>

namespace Vet::inline v1
{
  auto ClinicService::saveOwner(Owner const& o) noexcept -> Result<OwnerId>
  {
    if (o.full_name.empty())
      return std::unexpected("Owner name is required.");

    try
    {
      if (!o.id)
        return m_db.insertOwner(o);

      if (!m_db.updateOwner(o))
        return std::unexpected("Owner not found");
    }
    catch (std::runtime_error const& e)
    {
      return std::unexpected(e.what());
    }
    return o.id;
  }

  auto ClinicService::savePatient(Patient const& p) noexcept -> Result<PatientId>
  {
    if (p.name.empty())
      return std::unexpected("Patient name is required.");

    if (p.species.empty())
      return std::unexpected("Patient species is required.");

    if (!m_db.getOwner(p.owner_id))
      return std::unexpected("Selected owner does not exist.");

    try
    {
      if (!p.id)
        return m_db.insertPatient(p);

      if (!m_db.updatePatient(p))
        return std::unexpected("Patient not found.");
      return p.id;
    }
    catch (std::runtime_error const& e)
    {
      return std::unexpected(e.what());
    }
  }

  auto ClinicService::saveAppointment(Appointment const& a) noexcept -> Result<AppointmentId>
  {
    if (!m_db.getPatient(a.patient_id))
      return std::unexpected("Patient does not exist.");

    if (a.reason.empty())
      return std::unexpected("Appointment reason is required.");

    try
    {
      return m_db.insertAppointment(a);
    }
    catch (std::runtime_error const& e)
    {
      return std::unexpected(e.what());
    }
  }

  auto ClinicService::saveMedicalRecord(MedicalRecord const& r) noexcept -> Result<RecordId>
  {
    if (!m_db.getPatient(r.patient_id))
      return std::unexpected("Patient does not exist.");

    if (r.diagnosis.empty())
      return std::unexpected("Diagnosis is required.");

    try
    {
      return m_db.insertMedicalRecord(r);
    }
    catch (std::runtime_error const& e)
    {
      return std::unexpected(e.what());
    }
  }

}
