#pragma once
#include <cstdint>
#include <expected>
#include <string>
#include <chrono>

namespace Vet::inline v1
{
  template <class>
  struct Id final
  {
    constexpr Id() = default;

    constexpr explicit Id(std::int64_t v) : value(v)
    {
    }

    explicit operator bool() const
    {
      return value > 0;
    }

    friend constexpr auto operator<=>(Id, Id) = default;
    std::int64_t value{};
  };

  using OwnerId = Id<struct OwnerTag>;
  using PatientId = Id<struct PatientTag>;
  using AppointmentId = Id<struct AppointmentTag>;
  using RecordId = Id<struct RecordTag>;

  enum class AppointmentStatus : std::uint8_t
  {
    Scheduled,
    Confirmed,
    Completed,
    Cancelled,
    NoShow
  };

  enum class Sex : std::uint8_t
  {
    Unknown,
    Male,
    Female
  };

  inline constexpr auto ToString(Sex s) noexcept -> char const*
  {
    switch (s)
    {
      case Sex::Unknown:
        return "Unknown";
      case Sex::Male:
        return "Male";
      case Sex::Female:
        return "Female";
    }

    return "Unknown";
  }

  inline constexpr auto ToString(AppointmentStatus s) noexcept -> char const*
  {
    switch (s)
    {
      case AppointmentStatus::Scheduled:
        return "Scheduled";
      case AppointmentStatus::Confirmed:
        return "Confirmed";
      case AppointmentStatus::Completed:
        return "Completed";
      case AppointmentStatus::Cancelled:
        return "Cancelled";
      case AppointmentStatus::NoShow:
        return "No Show";
    }
    return "Unknown";
  }

  using Date = std::chrono::year_month_day;
  using DateTime = std::chrono::sys_seconds;
}
