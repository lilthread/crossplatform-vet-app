#pragma once

namespace Vet::inline v1::UI
{
  auto heading(const char* title, const char* subtitle) noexcept -> void;

  enum class Page
  {
    Dashboard,
    Patients,
    Owners,
    Appointments,
    Records,
    Settings
  };

  auto sidebar(Page& current) -> void;

  auto statCard(const char* label, int value, const char* hint) noexcept -> void;
}
