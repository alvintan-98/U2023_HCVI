// IMPORT -- STANDARD LIBRARIES ************************************************
#include <dlfcn.h>
#include <unistd.h>

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <UTL_MidData.h>

// IMPORT -- UNISON LIBRARIES **************************************************
#include <unit_test/LtxSutMacros.h>


// *****************************************************************************
bool LoadMyUnso()
{
  void *dlOpenPtr1 = NULL;
  const char* sourceFile = "./libErrorTestLib.un.so";

  bool dlstat = true;

  if (access(sourceFile, F_OK) == 0) {
    dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);

    if (dlOpenPtr1 == NULL) {
      std::cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
           << dlerror() << std::endl;
      dlstat = false;
    }
  }
  else {
    std::cout << "FAILED: access(" << sourceFile << ", F_OK)" << std::endl;
    dlstat = false;
  }

  return dlstat;
}

SIMPLE_RUN_ALL_WITH_SETUP(LoadMyUnso)


