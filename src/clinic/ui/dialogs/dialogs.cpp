#include "dialogs.hpp"
#include "../components/components.hpp"
#include "../context.hpp"

#include <imgui.h>
#include <imgui_stdlib.h>
#include <array>

namespace Vet::inline v1::UI
{
  inline constexpr std::array kSexes{"Unknown", "Male", "Female"};

  auto Dialogs::patient(Context& ctx) -> void
  {
    if (::ImGui::BeginPopupModal("Register patient", &patient_open, ImGuiWindowFlags_AlwaysAutoResize))
    {
      ::ImGui::InputText("Name", &name);
      ::ImGui::InputText("Species", &species);
      ::ImGui::InputText("Breed", &breed);
      DateInput("Birth date", date);
      ::ImGui::InputTextMultiline("Notes", &notes, ::ImVec2(350, 80));


      char const* preview = sex.empty() ? "Select sex" : sex.c_str();

      if (::ImGui::BeginCombo("Sex", preview))
      {
        for (auto const& s : kSexes)
        {
          bool const is_selected = (sex == s);

          if (::ImGui::Selectable(s, is_selected))
            sex = s;

          if (is_selected)
            ::ImGui::SetItemDefaultFocus();
        }
        ::ImGui::EndCombo();
      }

      if (ctx.owners.empty())
      {
        ::ImGui::TextDisabled("Create an owner first.");
      }
      else
      {
        const char* preview = "Select owner";

        for (auto const& o : ctx.owners)
          if (o.id == selected_owner)
            preview = o.full_name.c_str();

        if (::ImGui::BeginCombo("Owner", preview))
        {
          for (auto const& o : ctx.owners)
          {
            if (::ImGui::Selectable(o.full_name.c_str(), selected_owner == o.id))
            {
              selected_owner = o.id;
            }
          }

          ::ImGui::EndCombo();
        }
      }

      if (!ctx.owners.empty())
      {
        if (::ImGui::Button("Save"))
        {
          auto result = ctx.service.savePatient({PatientId{0}, selected_owner, name, species, breed, sex, date, notes});
          if (result)
          {
            ctx.data_dirty = true;
            ::ImGui::CloseCurrentPopup();
          }
          else
          {
            ctx.logError(result.error());
          }
        }
      }

      ::ImGui::SameLine();

      if (::ImGui::Button("Cancel"))
        ::ImGui::CloseCurrentPopup();

      ::ImGui::EndPopup();
    }
  }

  auto Dialogs::owner(Context& ctx) -> void
  {
    if (::ImGui::BeginPopupModal("Add owner", &owner_open, ImGuiWindowFlags_AlwaysAutoResize))
    {
      ::ImGui::InputText("Full name", &owner_name);
      ::ImGui::InputText("Phone", &phone);
      ::ImGui::InputText("Email", &email);
      ::ImGui::InputText("Address", &address);

      if (::ImGui::Button("Save##owner"))
      {
        auto result = ctx.service.saveOwner({OwnerId{0}, owner_name, phone, email, address});

        if (result)
        {
          ctx.data_dirty = true;
          owner_name[0] = '\0';
          phone[0] = '\0';
          email[0] = '\0';
          address[0] = '\0';
          sex = kSexes[0];

          ::ImGui::CloseCurrentPopup();
        }
        else
        {
          ctx.logError(result.error());
        }
      }

      ::ImGui::SameLine();

      if (::ImGui::Button("Cancel##owner"))
        ::ImGui::CloseCurrentPopup();

      ::ImGui::EndPopup();
    }
  }

  auto Dialogs::appointment(Context& ctx) -> void
  {
    if (::ImGui::BeginPopupModal("New appointment", &appointment_open, ImGuiWindowFlags_AlwaysAutoResize))
    {
      if (ctx.patients.empty())
      {
        ::ImGui::TextDisabled("Register a patient first.");
      }
      else
      {
        const char* preview = "Select patient";

        for (auto const& p : ctx.patients)
          if (p.id == selected_patient)
            preview = p.name.c_str();

        if (::ImGui::BeginCombo("Patient", preview))
        {
          for (auto const& p : ctx.patients)
          {
            if (::ImGui::Selectable(p.name.c_str(), selected_patient == p.id))
            {
              selected_patient = p.id;
            }
          }

          ::ImGui::EndCombo();
        }

        DateTimeInput("Date/time (YYYY-MM-DD)", recorded_at);

        ::ImGui::InputText("Reason", &reason);

        if (::ImGui::Button("Save##appointment"))
        {
          auto result = ctx.service.saveAppointment({.id = AppointmentId{0},
                                                     .patient_id = selected_patient,
                                                     .starts_at = recorded_at,
                                                     .reason = reason,
                                                     .status = AppointmentStatus::Scheduled});

          if (result)
          {
            ctx.data_dirty = true;
            recorded_at = {};
            reason[0] = '\0';

            ::ImGui::CloseCurrentPopup();
          }
          else
          {
            ctx.logError(result.error());
          }
        }
      }

      ::ImGui::SameLine();

      if (::ImGui::Button("Cancel##appointment"))
        ::ImGui::CloseCurrentPopup();

      ::ImGui::EndPopup();
    }
  }

  auto Dialogs::record(Context& ctx) -> void
  {
    if (::ImGui::BeginPopupModal("New medical record", &record_open, ImGuiWindowFlags_AlwaysAutoResize))
    {
      if (ctx.patients.empty())
      {
        ::ImGui::TextDisabled("Register a patient first.");
      }
      else
      {
        const char* preview = "Select patient";

        for (auto const& p : ctx.patients)
          if (p.id == selected_record_patient)
            preview = p.name.c_str();

        if (::ImGui::BeginCombo("Patient##record", preview))
        {
          for (auto const& p : ctx.patients)
          {
            if (::ImGui::Selectable(p.name.c_str(), selected_record_patient == p.id))
            {
              selected_record_patient = p.id;
            }
          }

          ::ImGui::EndCombo();
        }

        DateInput("Recorded at", date);

        ::ImGui::InputText("Diagnosis", &diagnosis);

        ::ImGui::InputText("Treatment", &treatment);

        ::ImGui::InputTextMultiline("Notes", &record_notes, ::ImVec2(350, 80));

        if (::ImGui::Button("Save##record"))
        {
          auto result = ctx.service.saveMedicalRecord({.id = RecordId{0},
                                                       .patient_id = selected_record_patient,
                                                       .appointment_id = AppointmentId{0},
                                                       .recorded_at = date,
                                                       .diagnosis = diagnosis,
                                                       .treatment = treatment,
                                                       .notes = record_notes});

          if (result)
          {
            ctx.data_dirty = true;
            diagnosis[0] = '\0';
            treatment[0] = '\0';
            record_notes[0] = '\0';

            ::ImGui::CloseCurrentPopup();
          }
          else
          {
            ctx.logError(result.error());
          }
        }
      }

      ::ImGui::SameLine();

      if (::ImGui::Button("Cancel##record"))
        ::ImGui::CloseCurrentPopup();

      ::ImGui::EndPopup();
    }
  }
}
