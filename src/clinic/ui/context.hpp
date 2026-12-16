#pragma once

#include <clinic/database/database.hpp>
#include <clinic/services/clinic_service.hpp>

#include <cstdio>
#include <string>

namespace Vet::inline v1::UI
{
  struct Context final
  {
    Database& db;
    ClinicService& service;

    char* search{};
    char* error{};

    auto logError(std::string const& message) const -> void
    {
      if (error)
        std::snprintf(error, 256, "%s", message.c_str());
    }
  };
}
