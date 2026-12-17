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
  namespace
  {
/*    auto validDateTime(std::string_view value) -> bool
    {
      if (value.size() != 16)
        return false;

      for (std::size_t i = 0; i < value.size(); ++i)
      {
        if (i == 4 || i == 7)
        {
          if (value[i] != '-')
            return false;
        }
        else if (i == 10)
        {
          if (value[i] != ' ')
            return false;
        }
        else if (i == 13)
        {
          if (value[i] != ':')
            return false;
        }
        else if (!std::isdigit(static_cast<unsigned char>(value[i])))
        {
          return false;
        }
      }
      return true;
    }

    auto validDate(std::string_view value) -> bool
    {
      if (value.size() != 10)
        return false;

      return value[4] == '-' && value[7] == '-'
             && std::all_of(value.begin(),
                            value.end(),
                            [index = std::size_t{0}](char c) mutable
                            {
                              const auto i = index++;

                              if (i == 4 || i == 7)
                                return c == '-';

                              return (bool)std::isdigit(static_cast<unsigned char>(c));
                            });
    }*/
  }  // namespace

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

    /*if (!p.birth_date.empty() && !validDate(p.birth_date))
      return std::unexpected("Birth date must use YYYY-MM-DD.");
*/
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

    /*if (!validDateTime(a.starts_at))
      return std::unexpected("Invalid appointment date/time.");
*/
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
/*
    if (!validDateTime(r.recorded_at))
      return std::unexpected("Invalid recorded date/time.");
*/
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
