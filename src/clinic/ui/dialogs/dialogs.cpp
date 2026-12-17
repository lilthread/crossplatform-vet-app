#include "dialogs.hpp"
#include "../components/components.hpp"

#include <imgui.h>
#include <exception>

namespace Vet::inline v1::UI
{
  inline static constexpr const char* sexes[] = {"Unknown", "Male", "Female"};

  auto Dialogs::render(Context& ctx) -> void
  {
    patient(ctx);
    owner(ctx);
    appointment(ctx);
    record(ctx);
  }

  auto Dialogs::patient(Context& ctx) -> void
  {
    if (::ImGui::BeginPopupModal("Register patient", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
      ::ImGui::InputText("Name", m_name, sizeof(m_name));
      ::ImGui::InputText("Species", m_species, sizeof(m_species));
      ::ImGui::InputText("Breed", m_breed, sizeof(m_breed));
      DateInput("Birth date", m_date);
      ::ImGui::InputTextMultiline("Notes", m_notes, sizeof(m_notes), ::ImVec2(350, 80));

      int idx_sex{};

      if (::ImGui::Combo("Sex", &idx_sex, sexes, IM_ARRAYSIZE(sexes)))
      {
        m_sex = sexes[idx_sex];
      }

      if (ctx.owners.empty())
      {
        ::ImGui::TextDisabled("Create an owner first.");
      }
      else
      {
        const char* preview = "Select owner";

        for (auto const& o : ctx.owners)
          if (o.id == m_selected_owner)
            preview = o.full_name.c_str();

        if (::ImGui::BeginCombo("Owner", preview))
        {
          for (auto const& o : ctx.owners)
          {
            if (::ImGui::Selectable(o.full_name.c_str(), m_selected_owner == o.id))
            {
              m_selected_owner = o.id;
            }
          }

          ::ImGui::EndCombo();
        }
      }

      if (::ImGui::Button("Save") && !ctx.owners.empty())
      {
        auto result =
          ctx.service.savePatient({PatientId{0}, m_selected_owner, m_name, m_species, m_breed, m_sex, m_date, m_notes});
        if (result)
        {
          ctx.data_dirty = true;
          *this = Dialogs{};
          ::ImGui::CloseCurrentPopup();
        }
        else
        {
          ctx.logError(result.error());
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
    if (::ImGui::BeginPopupModal("Add owner", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
      ::ImGui::InputText("Full name", m_owner_name, sizeof(m_owner_name));
      ::ImGui::InputText("Phone", m_phone, sizeof(m_phone));
      ::ImGui::InputText("Email", m_email, sizeof(m_email));
      ::ImGui::InputText("Address", m_address, sizeof(m_address));

      if (::ImGui::Button("Save##owner"))
      {
        auto result = ctx.service.saveOwner({OwnerId{0}, m_owner_name, m_phone, m_email, m_address});

        if (result)
        {
          ctx.data_dirty = true;
          m_owner_name[0] = '\0';
          m_phone[0] = '\0';
          m_email[0] = '\0';
          m_address[0] = '\0';
          m_sex = sexes[0];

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
    if (::ImGui::BeginPopupModal("New appointment", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
      if (ctx.patients.empty())
      {
        ::ImGui::TextDisabled("Register a patient first.");
      }
      else
      {
        const char* preview = "Select patient";

        for (auto const& p : ctx.patients)
          if (p.id == m_selected_patient)
            preview = p.name.c_str();

        if (::ImGui::BeginCombo("Patient", preview))
        {
          for (auto const& p : ctx.patients)
          {
            if (::ImGui::Selectable(p.name.c_str(), m_selected_patient == p.id))
            {
              m_selected_patient = p.id;
            }
          }

          ::ImGui::EndCombo();
        }

        DateTimeInput("Date/time (YYYY-MM-DD)", m_recorded_at);

        ::ImGui::InputText("Reason", m_reason, sizeof(m_reason));

        if (::ImGui::Button("Save##appointment"))
        {
          auto result = ctx.service.saveAppointment({.id = AppointmentId{0},
                                                     .patient_id = m_selected_patient,
                                                     .starts_at = m_recorded_at,
                                                     .reason = m_reason,
                                                     .status = AppointmentStatus::Scheduled});

          if (result)
          {
            ctx.data_dirty = true;
            m_recorded_at = {};
            m_reason[0] = '\0';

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
    if (::ImGui::BeginPopupModal("New medical record", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
    {
      if (ctx.patients.empty())
      {
        ::ImGui::TextDisabled("Register a patient first.");
      }
      else
      {
        const char* preview = "Select patient";

        for (auto const& p : ctx.patients)
          if (p.id == m_selected_record_patient)
            preview = p.name.c_str();

        if (::ImGui::BeginCombo("Patient##record", preview))
        {
          for (auto const& p : ctx.patients)
          {
            if (::ImGui::Selectable(p.name.c_str(), m_selected_record_patient == p.id))
            {
              m_selected_record_patient = p.id;
            }
          }

          ::ImGui::EndCombo();
        }

        DateInput("Recorded at", m_date);

        ::ImGui::InputText("Diagnosis", m_diagnosis, sizeof(m_diagnosis));

        ::ImGui::InputText("Treatment", m_treatment, sizeof(m_treatment));

        ::ImGui::InputTextMultiline("Notes", m_record_notes, sizeof(m_record_notes), ::ImVec2(350, 80));

        if (::ImGui::Button("Save##record"))
        {
          auto result = ctx.service.saveMedicalRecord({.id = RecordId{0},
                                                       .patient_id = m_selected_record_patient,
                                                       .appointment_id = AppointmentId{0},
                                                       .recorded_at = m_date,
                                                       .diagnosis = m_diagnosis,
                                                       .treatment = m_treatment,
                                                       .notes = m_record_notes});

          if (result)
          {
            ctx.data_dirty = true;
            m_diagnosis[0] = '\0';
            m_treatment[0] = '\0';
            m_record_notes[0] = '\0';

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
