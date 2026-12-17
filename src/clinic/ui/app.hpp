#pragma once
#include <clinic/database/database.hpp>
#include <clinic/models/entities.hpp>
#include <clinic/services/clinic_service.hpp>

#include <cstdint>
#include <vector>
#include "components/components.hpp"
#include "dialogs/dialogs.hpp"

namespace Vet::inline v1::UI
{
  class App final
  {
  public:
    explicit App(Database& db) noexcept : m_db{db}, m_service{m_db}
    {
    }

    auto render() -> void;

  private:
    Database& m_db;
    ClinicService m_service;

    // cache
    std::vector<Patient> m_patients{};
    std::vector<Owner> m_owners{};
    std::vector<Appointment> m_appointments{};
    std::vector<MedicalRecord> m_records{};

    bool m_data_dirty{true};

    Page m_current{Page::Dashboard};
    Dialogs m_dialogs{};

    char m_search[128]{};

    auto refreshData() noexcept -> void;
  };
}
