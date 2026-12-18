#pragma once
#include <clinic/database/database.hpp>
#include <clinic/models/entities.hpp>
#include <clinic/services/clinic_service.hpp>
#include <cstdint>
#include <vector>

#include <cstdio>
#include <print>
#include <string>
#include "dialogs/dialogs.hpp"

namespace Vet::inline v1::UI
{
  struct Context final
  {
    Database& db;
    ClinicService& service;

    std::vector<Patient>& patients;
    std::vector<Owner>& owners;
    std::vector<Appointment>& appointments;
    std::vector<MedicalRecord>& records;

    Dialogs& dialogs;

    bool& data_dirty;

    auto logError(auto const& message) const -> void
    {
      std::println("{}", message);
    }
  };
}
