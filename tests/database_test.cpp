#include <gtest/gtest.h>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>
#include <database/database.hpp>

class DatabaseTest : public ::testing::Test
{
protected:
  std::filesystem::path path = std::filesystem::temp_directory_path() / "clinvet_test.sqlite";

  std::unique_ptr<Vet::Database> db{};

  void SetUp() override
  {
    std::filesystem::remove(path);

    db = std::make_unique<Vet::Database>(path.string());
    db->initialize();
  }

  void TearDown() override
  {
    db.reset();
    std::filesystem::remove(path);
  }
};

TEST_F(DatabaseTest, InitializesAllTables)
{
  EXPECT_EQ(db->count("owners"), 0);
  EXPECT_EQ(db->count("patients"), 0);
  EXPECT_EQ(db->count("appointments"), 0);
  EXPECT_EQ(db->count("medical_records"), 0);
}

TEST_F(DatabaseTest, StoresNamesContainingQuotes)
{
  const std::string name = "Robert'); DROP TABLE owners; --";

  const auto id = db->insertOwner({0, name, "555", "", ""});

  const auto found = db->getOwner(id);

  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->full_name, name);

  // The SQL injection attempt must not execute.
  EXPECT_EQ(db->count("owners"), 1);
}

TEST_F(DatabaseTest, SearchHandlesQuotesAsOrdinaryText)
{
  const auto owner = db->insertOwner({0, "O'Brien", "555", "", ""});

  const auto results = db->listOwners("O'Brien");

  ASSERT_EQ(results.size(), 1U);
  EXPECT_EQ(results.front().id, owner);
  EXPECT_EQ(results.front().full_name, "O'Brien");
}

TEST_F(DatabaseTest, SearchDoesNotExecuteSqlInjection)
{
  db->insertOwner({0, "Alice", "111", "", ""});
  db->insertOwner({0, "Bob", "222", "", ""});

  const auto results = db->listOwners("' OR 1=1 --");

  EXPECT_TRUE(results.empty());
  EXPECT_EQ(db->count("owners"), 2);
}

TEST_F(DatabaseTest, PatientSearchTreatsInjectionAsData)
{
  const auto owner = db->insertOwner({0, "Owner", "", "", ""});

  db->insertPatient({0, owner, "Milo", "Cat", "Domestic", "M", "", ""});
  db->insertPatient({0, owner, "Luna", "Dog", "Poodle", "F", "", ""});

  const auto results = db->listPatients("' OR 1=1 --");

  EXPECT_TRUE(results.empty());
  EXPECT_EQ(db->count("patients"), 2);
}

TEST_F(DatabaseTest, UpdatingOwnerWithQuotesPreservesValue)
{
  const auto id = db->insertOwner({0, "Original Name", "555", "", ""});

  const Vet::Owner updated{id, "D'Angelo; DROP TABLE owners; --", "123", "test@example.com", "Somewhere"};

  ASSERT_TRUE(db->updateOwner(updated));

  const auto found = db->getOwner(id);

  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->full_name, updated.full_name);
  EXPECT_EQ(found->email, updated.email);
  EXPECT_EQ(db->count("owners"), 1);
}

