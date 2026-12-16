#pragma once
#include "../context.hpp"

namespace Vet::inline v1::UI
{
  auto dashboard(Context& ctx) -> void;
  auto patients(Context& ctx) -> void;
  auto owners(Context& ctx) -> void;
  auto appointments(Context& ctx) -> void;
  auto records(Context& ctx) -> void;
  auto settings(Context& ctx) -> void;
}
