#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <TestProg.hxx>
#include <hwp.h>
#include <PatSetup.hxx>
                                                                                                   
#include <evIterator.hxx>
#include <FX1_stage_dependencies.h>
#include <register_names.h>
#include <reg_arrays.h>
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <unit_test/LtxUtso.h>

using namespace std;

//#include <DatalogData.h>
struct AliasFromTo {
  char Drive;
  char Compare;
  bool Pass;
  char FChar;
  char PChar;
  char DriveChange;
  char CompareChange;
} MSDIExpect[] = {
  { 'X', 'X', true,  '.', '.', 'X', 'X' },
  { 'X', 'M', true,  'F', '~', 'X', 'V' },
  { 'X', 'V', false, 'V', '=', 'X', 'M' },
  { 'X', 'L', false, '*', '0', 'X', 'H' },
  { 'X', 'H', false, '-', '1', 'X', 'L' },
  { '0', 'X', true,  '.', '.', '1', 'X' },
  { '0', 'M', false, 'F', '~', '1', 'V' },
  { '0', 'V', true,  'V', '=', '1', 'M' },
  { '0', 'L', true,  '*', '0', '1', 'H' },
  { '0', 'H', false, '-', '1', '1', 'L' },
  { '1', 'X', true,  '.', '.', '0', 'X' },
  { '1', 'M', false, 'F', '~', '0', 'V' },
  { '1', 'V', true,  'V', 'V', '0', 'M' },
  { '1', 'L', false, '*', '0', '0', 'H' },
  { '1', 'H', true,  '-', '1', '0', 'L' }
};

struct PatChange {
  int vec;
  int pin;
  char before;
  char after;
  PatChange (int vector_number, int pin_index, char character_before, char character_after)
	: vec(vector_number), pin(pin_index), before(character_before), after(character_after) {}
};

struct PatFail { // needs to keep information about what is supposed to fail and what actually failed.  E.g. if a vector was supposed to fail and didn't, the actual_char will be the same as the expected_char
  int vec;
  int cycle;
  int pinMask;
  std::string expect;
  std::string actual;
  PatFail (int vector_number, int cycle_number, int fail_pin_mask, std::string expected_string, std::string actual_string)
	: vec(vector_number), cycle(cycle_number), pinMask(fail_pin_mask), expect(expected_string), actual(actual_string) {}
};

struct PatternChangeSet {
  const char *buildName;
  const char *patName;
  std::vector<PatChange*> *changeList;
  std::vector<PatFail*> *failList;
  PatternChangeSet (const char *pattern_name, const char *build_id)
	: patName(pattern_name), buildName(build_id) { changeList = new std::vector<PatChange*>; failList = new std::vector<PatFail*>; }
};

enum DPTS_CHANGE_TYPES { // if for some reason, you only want to make changes on drive pins or compare pins.  Doesn't do anything yet.
  DPTS_Drive = 0,
  DPTS_Compare = 1,
};

class DigitalPatternTestSupport {
  // what about threaded patterns?
public:
  DigitalPatternTestSupport( const char *pattern_name );
  int getExpectedFailCount();
  void insertFails( DigitalPatternPinStruct patChanges );
  void insertRandomChanges(int number_of_changes, DPTS_CHANGE_TYPES types);
  void runRandom( double time ); // makes random changes, executes the pattern, compares the result and continues until the time is up
  DigitalPatternPinStruct getResults(); // all results if for some reason you want to look through them
  DigitalPatternPinStruct getFailingResults(); // only the failing results, most used
  void analyzeFailures(std::vector<DigitalPatternTestSupport> otherData); // a place to put expert knowledge about how to debug pattern problems.  Simply prints out data to start
  void Print( PatternChangeSet *pattern_changes );
  void Print();
  void burst();
  void validate( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_ ); // calls all validate methods
  void validateTestResult( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_);
  void validateCycleCount( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_);
  void validateFailCount( const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_);
 private:
  PinML myPins;
  bool connectedToTester;
  TMResultM expectedTestResult;
  bool GetStat(char dr, char cp, char &dlchar);
  const char *PatName;
  Pattern Pat;
  std::vector<unsigned int> FailCycles;
  std::vector<unsigned int> FailVec;
  std::vector<unsigned int> FailPinMask;
  std::vector<std::string> FailDLStr;
  std::map<int, int> D2C;
  std::map<char, char> changeMap;
  int NumFails;
  PatternChangeSet *patChanges;
  UnsignedM perChanFails[1024];
  int expectedCycleCount;
  int expectedFailCount;
  boolean printFailingPattern;
};
