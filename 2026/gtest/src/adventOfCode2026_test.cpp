#include <gtest/gtest.h>
#include <days.h>


void getData(const std::string& testName, std::string& funcName1, std::string& funcName2, std::ifstream& inputFile1, std::ifstream& inputFile2)
{
   const std::string year = "2026";
   const std::string day = testName.substr(testName.size() - 2, 2);

   funcName1 = "adventDay" + day + "P1" + year;
   funcName2 = "adventDay" + day + "P2" + year;

   inputFile1 = std::ifstream(DAY_EXAMPLE_PATH(day, "1"));
   inputFile2 = std::ifstream(DAY_EXAMPLE_PATH(day, "2"));
}
TEST(AdventOfCode2026, advOcodeD_01)
{
  const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
  std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
  std::ifstream inputFile1, inputFile2;

  getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

  EXPECT_EQ(186276, launchProblem[FUNCTIONNAME1](inputFile1));
  EXPECT_EQ(193050, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_02)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(16, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(32, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_03)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(5, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(5, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_04)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(16, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(16, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_05)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(4268, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(35332647, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_06)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(6, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(0, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_07)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(0, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(0, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_08)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(0, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(0, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_09)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(290521, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(662985, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_10)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(48384, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(11424, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_11)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(3545, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(40, launchProblem[FUNCTIONNAME2](inputFile2));
}

TEST(AdventOfCode2026, advOcodeD_12)
{
    const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
    std::string FUNCTIONNAME1; std::string FUNCTIONNAME2;
    std::ifstream inputFile1, inputFile2;

    getData(testName, FUNCTIONNAME1, FUNCTIONNAME2, inputFile1, inputFile2);

    EXPECT_EQ(2, launchProblem[FUNCTIONNAME1](inputFile1));
    EXPECT_EQ(0, launchProblem[FUNCTIONNAME2](inputFile2));
}

int main(int argc, char **argv) 
{
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}