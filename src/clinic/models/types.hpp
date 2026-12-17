#pragma once
#include <chrono>
#include <cstdint>
#include <expected>
#include <utility>
#include <string>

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

  inline constexpr auto ToString(AppointmentStatus s) -> const char*
  {
    switch (s)
    {
      case AppointmentStatus::Scheduled:
        return "scheduled";
      case AppointmentStatus::Confirmed:
        return "confirmed";
      case AppointmentStatus::Completed:
        return "completed";
      case AppointmentStatus::Cancelled:
        return "cancelled";
      case AppointmentStatus::NoShow:
        return "no_show";
    }
    std::unreachable();
  }

  inline auto FromDbString(std::string_view s) -> AppointmentStatus
  {
    if (s == "confirmed") return AppointmentStatus::Confirmed;
    if (s == "completed") return AppointmentStatus::Completed;
    if (s == "cancelled") return AppointmentStatus::Cancelled;
    if (s == "no_show")   return AppointmentStatus::NoShow;
    if (s == "scheduled") return AppointmentStatus::Scheduled;
    throw std::runtime_error("Unknown appointment status");
  }

  using Sex = std::string;
  using Date = std::chrono::year_month_day;
  using DateTime = std::chrono::sys_seconds;
}
