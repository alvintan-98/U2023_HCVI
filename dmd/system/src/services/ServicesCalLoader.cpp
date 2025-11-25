#include "CInstrumentManager.h"
#include "ServicesCalLoader.h"
#include <map>                               //    STL map class

using namespace CSC::DMD;
using namespace CSC::DMD::CalManager;
namespace {
  DoubleList *pathLenghtsPerSite = 0;
}

