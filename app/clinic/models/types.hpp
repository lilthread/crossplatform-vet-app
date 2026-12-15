#pragma once
#include <cstdint>
#include <expected>
#include <string>

namespace Vet::inline v1
{
  template <class Tag>
  struct Id final
  {
    constexpr Id() = default;

    constexpr explicit Id(std::int64_t v) : value(v)
    {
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

  using PersonName = std::string;
  using PetName = std::string;
  using Species = std::string;
  using Diagnosis = std::string;
  using Date = std::string;
  using DateTime = std::string;
}
