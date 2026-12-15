#include <gtest/gtest.h>
#include <clinic/services/clinic_service.hpp>
#include <filesystem>
#include <memory>
#include <stdexcept>

class ServiceTest : public ::testing::Test
{
protected:
  std::filesystem::path path = std::filesystem::temp_directory_path() / "clinvet_service_test.sqlite";
  std::unique_ptr<Vet::Database> db;
  std::unique_ptr<Vet::ClinicService> service;

  void SetUp() override
  {
    std::filesystem::remove(path);
    db = std::make_unique<Vet::Database>(path.string());
    db->initialize();
    service = std::make_unique<Vet::ClinicService>(*db);
  }

  void TearDown() override
  {
    service.reset();
    db.reset();
    std::filesystem::remove(path);
  }
};

TEST_F(ServiceTest, RejectsOwnerWithoutName)
{
  const auto result = service->saveOwner({});
  EXPECT_FALSE(result);
  EXPECT_EQ(result.error(), "Owner name is required.");
}
/*
TEST_F(ServiceTest, RejectsInvalidEmail)
{
  const auto result = service->saveOwner({Vet::OwnerId{0}, "Owner", "", "not-an-email", ""});
  EXPECT_FALSE(result);
}
*/
TEST_F(ServiceTest, CreatesOwner)
{
  const auto result = service->saveOwner({Vet::OwnerId{0}, "Grace Hopper", "555", "grace@example.com", ""});
  ASSERT_TRUE(result);
  EXPECT_GT(result.value(), Vet::OwnerId{0});
}

TEST_F(ServiceTest, RequiresOwnerForPatient)
{
  const auto result = service->savePatient({Vet::PatientId{0}, Vet::OwnerId{0}, "Milo", "Cat", "", Vet::Sex::Male, "", ""});
  EXPECT_FALSE(result);
}

TEST_F(ServiceTest, CreatesPatientForExistingOwner)
{
  const auto owner = service->saveOwner({.id=Vet::OwnerId{0}, .full_name="Owner"});
  ASSERT_TRUE(owner);
  const auto patient = service->savePatient({Vet::PatientId{0}, owner.value(), "Milo", "Cat", "", Vet::Sex::Male, "", ""});
  EXPECT_TRUE(patient);
}

TEST_F(ServiceTest, ValidatesAppointmentDateFormat)
{
  const auto result = service->saveAppointment({Vet::AppointmentId{0}, Vet::PatientId{1}, "tomorrow", "Checkup", Vet::AppointmentStatus::Scheduled});
  EXPECT_FALSE(result);
}

TEST_F(ServiceTest, ValidatesMedicalDiagnosis)
{
  const auto result = service->saveMedicalRecord({Vet::RecordId{0}, Vet::PatientId{1}, Vet::AppointmentId{0}, "2026-12-14 10:00", "", "", ""});
  EXPECT_FALSE(result);
}
