//-----------------------------------------------------------------------------
// AdapterBoardValidationCheckLIB.cpp
//-----------------------------------------------------------------------------

#include "UODResMapInterface.h"
#include "UTLDMDHelpers.h"

#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  // return true is on simulator
  bool isSim() {
    static bool isSim = UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator();
    return isSim;
  }

  // printout debug info
  bool isDebug() {
    static bool debug = !!::getenv("PG_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  // check Get/ReadUnsignedStatus
  bool checkGoldenFile(const char *goldenfile, const char *resultFile) {
    std::ifstream f1(goldenfile), f2(resultFile);
    std::string line1, line2;
    if (!f1.is_open()) {
      std::cerr << "Fail to open file " << goldenfile << "." << std::endl;
      return false;
    }
    if (!f2.is_open()) {
      std::cerr << "Fail to open file " << resultFile << "." << std::endl;
      return false;
    }

    while (!f1.eof() && !f2.eof()) {
      getline(f1, line1);
      getline(f2, line2);
      if (line1.compare(line2)) {
        std::cerr << "ERROR! Configuration " << goldenfile << " FAILED!" << std::endl;
        return false;
      }
    }
    if (!f1.eof() || !f2.eof()) {
      std::cerr << "ERROR! Configuration " << goldenfile << " FAILED!" << std::endl;
      return false;
    }

    f1.close();
    f2.close();
    return true;
  }

}

TEST(ValidationCheck)
{
	DumpDebug0("ValidationCheck");
	UODResMapInterface *uodIF = UODResMapInterface::Instance(); 
	std::ofstream logFile2("AdapterBoardValidationCheck.txt");
	// print resMap
	uodIF->printResMap(logFile2);
	logFile2.close();
	if (isSim())
		CHECK(checkGoldenFile("AdapterBoardValidationCheck_Golden.txt", "AdapterBoardValidationCheck.txt"));
}

