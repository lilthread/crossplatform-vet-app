#pragma once

#include <clinic/database/database.hpp>
#include <clinic/services/clinic_service.hpp>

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

    Page m_current{Page::Dashboard};
    Dialogs m_dialogs{};

    char m_search[128]{};
    char m_error[256]{};
  };
}
