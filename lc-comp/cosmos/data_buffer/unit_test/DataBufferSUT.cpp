/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "DataBufferSUT.h"
#include "cap/area/CapArea.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/thread_support/FutureData.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "data_buffer/DataBuffer.h"
#include <cfloat>
#include <climits>
#include <iomanip>
#include <map>

using namespace LTXC;
using LTXC::DataBuffer;
using DataType     = DataBuffer::DataType;
using PinId        = DataBuffer::PinId;
using BufferHandle = DataBuffer::BufferHandle;
using BufferExec   = DataBuffer::BufferExec;

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above
     5 - expected vs actual + all of above
  */

  // false = skip test      true = run test
  bool const IsTestDataBufferPinId(true);
  bool const IsTestDataBuffer(true);
  bool const IsTestDataBufferBufferHandle(true);
  bool const IsTestDataBufferBufferExec(true);
  bool const IsTestSimpleBufferExec(true);
  bool const IsTestLoopingBufferExec1(true);
  bool const IsTestLoopingBufferExec2(true);
  bool const IsTestSimpleTestCase(true);
  bool const IsTestCAPInterface(true && IsTestDataBufferBufferHandle); // requires buffs created in TestDataBufferBufferHandle
  bool const IsTestCAPInterfaceNegative(true && IsTestDataBufferBufferHandle); // requires buffs created in TestDataBufferBufferHandle
  bool const IsTestCAPCreateGlobalBuffer(true); //does not depend on buffs created in TestDataBufferBufferHandle
  bool const IsTestCAPGuiUsage(true && IsTestDataBufferBufferHandle); // requires buffs created in TestDataBufferBufferHandle
  bool const IsTestCleanup(IsTestDataBufferBufferHandle); // deletes buffs created in TestDataBufferBufferHandle

  double const tolerance(1e-9);

  char const dataTypeName[] = "NonData\0DblData\0I64Data\0I32Data\0I16Data\0I08Data\0U64Data\0U32Data\0U16Data\0U08Data";
  int const dataTypeNameIdx[] {0      , 8      , 8*2    , 8*3    , 8*4    , 8*5    , 8*6    , 8*7    , 8*8    , 8*9};

  unsigned long long verboseCount()
  {
    static char *tmp = getenv("VERBOSE_COUNT");
    return (tmp) ? atoi(tmp) : 10;
  }

  struct TypedBuffExp {
    std::string const buffName;
    DataType const type;
    struct Info { // per PinUid
      int const numSlices;
      std::vector<double> dbl;
      std::vector<Cosmos::long64> i64;
      std::vector<int> i32;
      std::vector<short> i16;
      std::vector<char> i8;
      std::vector<Cosmos::ulong64> u64;
      std::vector<unsigned int> u32;
      std::vector<unsigned short> u16;
      std::vector<unsigned char> u8;

      Info(DataType dataType, int numSlices, unsigned long long size) : numSlices(numSlices) {
        switch (dataType) {
        case DataType::DblData: dbl.resize(size); break;
        case DataType::I64Data: i64.resize(size); break;
        case DataType::I32Data: i32.resize(size); break;
        case DataType::I16Data: i16.resize(size); break;
        case DataType::I8Data:   i8.resize(size); break;
        case DataType::U64Data: u64.resize(size); break;
        case DataType::U32Data: u32.resize(size); break;
        case DataType::U16Data: u16.resize(size); break;
        case DataType::U8Data:   u8.resize(size); break;
        default: break;
        }
      }
    };
    std::map<unsigned int, Info> info; // [pin uId]={numSlices, data[]}

    TypedBuffExp(std::string const &buffName, DataType type) :
      buffName(buffName), type(type) {
    }
  };
  std::vector<TypedBuffExp> typedBuffExps; // expected buffers returned by CAPArea, released after CAP test

  class PinIdDerived : public PinId {
  public:
    PinIdDerived(char const *name = "", unsigned int uniqueId = 0, int utlId = -1, int siteId = 0) :
      PinId(name, uniqueId, utlId, siteId) {
    }
  };
  std::vector<PinIdDerived> typedBuffPinIds {
    PinIdDerived("19", 19, -190, 190),
    PinIdDerived( "3",  3, -30 ,  30),
    PinIdDerived("25", 25, -250, 250),
  };

  class BufferExecDerived : public BufferExec {
  public:
    BufferExecDerived(char const *name = "") :
      BufferExec(name) {
    }

    void userCode(BufferHandle &handle) {
    }
  };

  void dumpData(BufferHandle const &handle) {
    std::cout << handle;
    double const *dataPtr(handle.getConstDblArray());
    for (unsigned ddx(0), dLen(handle.getArraySize()); ddx < dLen; ++ddx, ++dataPtr) {
      if (!(ddx%5)) std::cout << std::endl;
      std::cout << " [" << std::setw(2) << ddx << ']' << std::setw(10) << *dataPtr;
    }
    std::cout << std::endl;
  }

  bool checkClose(double offset, BufferHandle &expected, BufferHandle &actual, double tolerance) {
    expected.setSliceId(0);
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(expected.getArraySize(), actual.getArraySize()));
    double const tol(fabs(tolerance * guardBand()));
    bool pass((expected.getArraySize() == actual.getArraySize()));
    if (pass) {
      double const *expPtr(expected.getConstDblArray());
      double const *actPtr(actual.getConstDblArray());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        double const &val(*actPtr);
        double const exp(*expPtr + offset);
        double const lo(exp - tol);
        double const hi(exp + tol);
        pass = (((std::isnan(lo ) && std::isnan(val)) ||  lo <= val) &&
                ((std::isnan(val) && std::isnan(hi )) || val <=  hi));
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected   +/-  P/F\n"
                << "  ---------- ---------- ---------- ----- ---" << std::endl;
      double const *expPtr(expected.getConstDblArray());
      double const *actPtr(actual.getConstDblArray());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        double const &val(*actPtr);
        double const exp(*expPtr + offset);
        double const lo(exp - tol);
        double const hi(exp + tol);
        int pass(((std::isnan(lo ) && std::isnan(val)) ||  lo <= val) &&
                 ((std::isnan(val) && std::isnan(hi )) || val <=  hi));
        if ((!pass && verboseLevel() >= 1) || verboseLevel() >= 4)
          dprintf("  %10d %10.5g %10.5g %5.0e%4s\n", sampleNo, val, exp, tolerance, passFail[pass]);
      }
      for (; sampleNo < actual.getArraySize(); ++sampleNo, ++actPtr)
        dprintf("  %10d %10.5g ---------- -----%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; sampleNo < expected.getArraySize(); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10.5g -----%4s\n", sampleNo, *expPtr + offset, passFail[0]);
    }
    return pass;
  }

  bool checkClose(std::vector<double> const &expected, BufferHandle &actual, double tolerance) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    double const tol(fabs(tolerance * guardBand()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      double const *expPtr(expected.data());
      double const *actPtr(actual.getConstDblArray());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        double const &val(*actPtr);
        double const exp(*expPtr);
        double const lo(exp - tol);
        double const hi(exp + tol);
        pass = (((std::isnan(lo ) && std::isnan(val)) ||  lo <= val) &&
                ((std::isnan(val) && std::isnan(hi )) || val <=  hi));
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected   +/-  P/F\n"
                << "  ---------- ---------- ---------- ----- ---" << std::endl;
      double const *expPtr(expected.data());
      double const *actPtr(actual.getConstDblArray());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        double const &val(*actPtr);
        double const exp(*expPtr);
        double const lo(exp - tol);
        double const hi(exp + tol);
        int pass(((std::isnan(lo ) && std::isnan(val)) ||  lo <= val) &&
                 ((std::isnan(val) && std::isnan(hi )) || val <=  hi));
        if ((!pass && verboseLevel() >= 1) || verboseLevel() >= 4)
          dprintf("  %10d %10.5g %10.5g %5.0e%4s\n", sampleNo, val, exp, tolerance, passFail[pass]);
      }
      for (; sampleNo < actual.getArraySize(); ++sampleNo, ++actPtr)
        dprintf("  %10d %10.5g ---------- -----%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; sampleNo < expected.size(); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10.5g -----%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<long long> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      long long const *expPtr(expected.data());
      long long const *actPtr(actual.getConstI64Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        long long const &val(*actPtr);
        long long const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      long long const *expPtr(expected.data());
      long long const *actPtr(actual.getConstI64Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<int> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      int const *expPtr(expected.data());
      int const *actPtr(actual.getConstI32Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int const &val(*actPtr);
        int const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      int const *expPtr(expected.data());
      int const *actPtr(actual.getConstI32Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<short> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      short const *expPtr(expected.data());
      short const *actPtr(actual.getConstI16Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        short const &val(*actPtr);
        short const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      short const *expPtr(expected.data());
      short const *actPtr(actual.getConstI16Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<char> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      char const *expPtr(expected.data());
      char const *actPtr(actual.getConstI8Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        char const &val(*actPtr);
        char const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      char const *expPtr(expected.data());
      char const *actPtr(actual.getConstI8Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<unsigned long long> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      unsigned long long const *expPtr(expected.data());
      unsigned long long const *actPtr(actual.getConstU64Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        unsigned long long const &val(*actPtr);
        unsigned long long const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      unsigned long long const *expPtr(expected.data());
      unsigned long long const *actPtr(actual.getConstU64Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<unsigned int> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      unsigned int const *expPtr(expected.data());
      unsigned int const *actPtr(actual.getConstU32Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        unsigned int const &val(*actPtr);
        unsigned int const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      unsigned int const *expPtr(expected.data());
      unsigned int const *actPtr(actual.getConstU32Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<unsigned short> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      unsigned short const *expPtr(expected.data());
      unsigned short const *actPtr(actual.getConstU16Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        unsigned short const &val(*actPtr);
        unsigned short const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      unsigned short const *expPtr(expected.data());
      unsigned short const *actPtr(actual.getConstU16Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkEqual(std::vector<unsigned char> const &expected, BufferHandle &actual) {
    actual.setSliceId(0);
    unsigned long long numSamples(std::min(static_cast<unsigned long long>(expected.size()), actual.getArraySize()));
    bool pass((expected.size() == actual.getArraySize()));
    if (pass) {
      unsigned char const *expPtr(expected.data());
      unsigned char const *actPtr(actual.getConstU8Array());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        unsigned char const &val(*actPtr);
        unsigned char const exp(*expPtr);
        pass = (val == exp);
      }
    }
    if (!pass || verboseLevel() >= 4) {
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      unsigned char const *expPtr(expected.data());
      unsigned char const *actPtr(actual.getConstU8Array());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expPtr, ++actPtr) {
        int pass(*actPtr == *expPtr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expPtr, passFail[pass]);
        }
      }
      for (; (sampleNo < actual.getArraySize()); ++sampleNo, ++actPtr)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      for (; (sampleNo < expected.size()); ++sampleNo, ++expPtr)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expPtr, passFail[0]);
    }
    return pass;
  }

  bool checkClose(std::vector<double>::const_iterator const &expectedBegin, std::vector<double>::const_iterator const &expectedEnd, Cosmos::ArrayOfDouble &actual, double tolerance) {
    unsigned long long count(0);
    std::size_t expectedSize(std::distance(expectedBegin, expectedEnd));
    std::size_t numSamples(std::min(expectedSize, static_cast<std::size_t>(actual.size())));
    double const tol(fabs(tolerance * guardBand()));
    bool pass((expectedSize == actual.size()));
    if (pass) {
      std::vector<double>::const_iterator expItr(expectedBegin);
      double const *actPtr(actual.getBuffer());
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expItr, ++actPtr) {
        double const &val(*actPtr);
        double const exp(*expItr);
        double const lo(exp - tol);
        double const hi(exp + tol);
        pass = (((std::isnan(lo ) && std::isnan(val)) ||  lo <= val) &&
                ((std::isnan(val) && std::isnan(hi )) || val <=  hi));
      }
    }
    if (!pass || verboseLevel() >= 4) {
      unsigned long long maxCount = verboseCount();
      std::cout << "  sample       actual    expected   +/-  P/F\n"
                << "  ---------- ---------- ---------- ----- ---" << std::endl;
      std::vector<double>::const_iterator expItr(expectedBegin);
      double const *actPtr(actual.getBuffer());
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expItr, ++actPtr) {
        double const &val(*actPtr);
        double const exp(*expItr);
        double const lo(exp - tol);
        double const hi(exp + tol);
        int pass(((std::isnan(lo ) && std::isnan(val)) ||  lo <= val) &&
                 ((std::isnan(val) && std::isnan(hi )) || val <=  hi));
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4 && count <= maxCount)) {
          dprintf("  %10d %10.5g %10.5g %5.0e%4s\n", sampleNo, val, exp, tolerance, passFail[pass]);
          ++count;
        }
      }
      count = 0;
      for (; (sampleNo < actual.size()) && (count <= maxCount); ++sampleNo, ++actPtr, ++count)
        dprintf("  %10d %10.5g ---------- -----%4s\n", sampleNo, *actPtr, passFail[0]);
      count = 0;
      for (; (expItr != expectedEnd) && (count <= maxCount); ++sampleNo, ++expItr, ++count)
        dprintf("  %10d ---------- %10.5g -----%4s\n", sampleNo, *expItr, passFail[0]);
    }
    return pass;
  }

  template<typename ActualType, typename Iter, typename Array, typename ArrayType>
  bool checkEqual(Iter const &expectedBegin, Iter const &expectedEnd, Array &actual) {
    unsigned long long count(0);
    std::size_t expectedSize(std::distance(expectedBegin, expectedEnd));
    double actualSizeDbl(ceil(static_cast<double>(actual.size())*sizeof(ArrayType)/sizeof(ActualType)));
    std::size_t actualSize(static_cast<std::size_t>(actual.size())*sizeof(ArrayType)/sizeof(ActualType));
    if (sizeof(ArrayType) != sizeof(ActualType) && (expectedSize % 2 == 1))
      --actualSize; //need to round down if expectedSize is odd
    std::size_t numSamples(std::min(expectedSize, actualSize));
    bool pass((expectedSize == actualSize));
    if (pass) {
      Iter expItr(expectedBegin);
      ActualType const *actPtr(reinterpret_cast<ActualType const *>(actual.getBuffer()));
      for (unsigned long long sampleNo(0); pass && sampleNo < numSamples; ++sampleNo, ++expItr, ++actPtr)
        pass = (*actPtr == *expItr);
    }
    if (!pass || verboseLevel() >= 4) {
      unsigned long long maxCount = verboseCount();
      std::cout << "  sample       actual    expected  P/F\n"
                << "  ---------- ---------- ---------- ---" << std::endl;
      Iter expItr(expectedBegin);
      ActualType const *actPtr(reinterpret_cast<ActualType const *>(actual.getBuffer()));
      unsigned long long sampleNo(0);
      for (; sampleNo < numSamples; ++sampleNo, ++expItr, ++actPtr) {
        int pass(*actPtr == *expItr);
        if ((!pass && verboseLevel() >= 1) || (verboseLevel() >= 4 && count <= maxCount)) {
          dprintf("  %10d %10d %10d%4s\n", sampleNo, *actPtr, *expItr, passFail[pass]);
          ++count;
        }
      }
      count = 0;
      for (; (sampleNo < actual.size()) && (count <= maxCount); ++sampleNo, ++actPtr, ++count)
        dprintf("  %10d %10d ----------%4s\n", sampleNo, *actPtr, passFail[0]);
      count = 0;
      for (; (expItr != expectedEnd) && (count <= maxCount); ++sampleNo, ++expItr, ++count)
        dprintf("  %10d ---------- %10d%4s\n", sampleNo, *expItr, passFail[0]);
    }
    return pass;
  }

  void testBufferHandle_setArraySize_getArray(BufferHandle &handle, unsigned int arrSliceSize, unsigned int numSlices, TypedBuffExp &typedBuffExp) {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
    if (!numSlices) {
      VERBOSE(handle.setArraySize(arrSliceSize));
    }
    else
      VERBOSE(handle.setArraySize(arrSliceSize, numSlices));

    unsigned long long const dLen(handle.getArraySize());
    if (dLen) {
      unsigned int const numSlicesExp((!numSlices) ? 1 : numSlices);
      unsigned long long const sliceSize(handle.getSliceSize());
      if (handle.isDbl()) {
        double *dptr(0);
        VERBOSE(dptr = handle.getDblArray());

        double *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.dbl.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx + sliceSize/1e3) * (((ddx / sliceSize) % 2) ? 1.0 : -1.0);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isI64()) {
        long long *dptr(0);
        VERBOSE(dptr = handle.getI64Array());
        long long *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.i64.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx) * (((ddx / sliceSize) % 2) ? 1LL : -1LL);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isI32()) {
        int *dptr(0);
        VERBOSE(dptr = handle.getI32Array());
        int *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.i32.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx) * (((ddx / sliceSize) % 2) ? 1 : -1);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isI16()) {
        short *dptr(0);
        VERBOSE(dptr = handle.getI16Array());
        short *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.i16.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx) * (((ddx / sliceSize) % 2) ? 1 : -1);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isI8()) {
        char *dptr(0);
        VERBOSE(dptr = handle.getI8Array());
        char *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.i8.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx) * (((ddx / sliceSize) % 2) ? 1 : -1);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isU64()) {
        unsigned long long *dptr(0);
        VERBOSE(dptr = handle.getU64Array());
        unsigned long long *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.u64.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isU32()) {
        unsigned int *dptr(0);
        VERBOSE(dptr = handle.getU32Array());
        unsigned int *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.u32.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isU16()) {
        unsigned short *dptr(0);
        VERBOSE(dptr = handle.getU16Array());
        unsigned short *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.u16.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx);
          *dExpPtr = *dptr;
        }
      }
      else if (handle.isU8()) {
        unsigned char *dptr(0);
        VERBOSE(dptr = handle.getU8Array());
        unsigned char *dExpPtr(typedBuffExp.info.emplace(handle.getPinId().getUniqueId(), TypedBuffExp::Info(handle.getDataType(), numSlicesExp, dLen)).first->second.u8.data());
        for (unsigned long long ddx(0); ddx < dLen; ++ddx, ++dptr, ++dExpPtr) {
          *dptr = (sliceSize + ddx);
          *dExpPtr = *dptr;
        }
      }
      VERBOSE(handle.setSliceId(numSlicesExp - 1));
      VERBOSE(handle.setDataComplete(true)); // last sliceId is complete = all slices are complete
    }
  }
  void testBufferHandle_getConstArray(BufferHandle &handle, unsigned int arrSliceSize, unsigned int numSlicesExp, TypedBuffExp const &typedBuffExp) {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
    VERBOSE_CHECK_EQUAL(arrSliceSize * numSlicesExp, handle.getArraySize());
    VERBOSE_CHECK_EQUAL(arrSliceSize               , handle.getSliceSize());
    VERBOSE_CHECK_EQUAL(               numSlicesExp, handle.getNumSlices());

    if (handle.getArraySize()) {
      if (handle.isDbl()) {
        VERBOSE_CHECK(checkClose(typedBuffExp.info.at(handle.getPinId().getUniqueId()).dbl, handle, tolerance));
      }
      else if (handle.isI64()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).i64, handle));
      }
      else if (handle.isI32()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).i32, handle));
      }
      else if (handle.isI16()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).i16, handle));
      }
      else if (handle.isI8()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).i8, handle));
      }
      else if (handle.isU64()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).u64, handle));
      }
      else if (handle.isU32()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).u32, handle));
      }
      else if (handle.isU16()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).u16, handle));
      }
      else if (handle.isU8()) {
        VERBOSE_CHECK(checkEqual(typedBuffExp.info.at(handle.getPinId().getUniqueId()).u8, handle));
      }
    }
  }
}

TEST(TestDataBufferPinId)
{
  PrintTestName(IsTestDataBufferPinId);

  typedef std::unique_ptr<PinId> PinIdUptr;
  typedef std::unique_ptr<PinId const> PinIdConstUptr;

  // The following codecannot be tested because we can't test implicit conversion unsigned->int even with explicit ctor in derived or base
  // subTestHeader("PinId(char const *name, unsigned int uniqueId, int utlId, int siteId) Negative");
  // CHECK_NEGATIVE(PinIdDerived("negUniqueId", -1), ""); 

  subTestHeader("PinId(char const *name, unsigned int uniqueId, int utlId, int siteId)");
  PinIdUptr pinIdPtr1, pinIdPtr2;
  VERBOSE(pinIdPtr1.reset(new PinIdDerived()));
  VERBOSE_CHECK_EQUAL(true, pinIdPtr1->isNull());
  VERBOSE_CHECK(checkEqual("", pinIdPtr1->getPinName()));
  VERBOSE_CHECK_EQUAL( 0, pinIdPtr1->getUniqueId());
  VERBOSE_CHECK_EQUAL(-1, pinIdPtr1->getUtlId());
  VERBOSE_CHECK_EQUAL( 0, pinIdPtr1->getSiteId());

  VERBOSE(pinIdPtr2.reset(new PinIdDerived("myPin2", 2, 22, 222)));
  VERBOSE_CHECK_EQUAL(false, pinIdPtr2->isNull());
  VERBOSE_CHECK(checkEqual("myPin2", pinIdPtr2->getPinName()));
  VERBOSE_CHECK_EQUAL(  2, pinIdPtr2->getUniqueId());
  VERBOSE_CHECK_EQUAL( 22, pinIdPtr2->getUtlId());
  VERBOSE_CHECK_EQUAL(222, pinIdPtr2->getSiteId());

  PinIdConstUptr pinIdcPtr1, pinIdcPtr2;
  VERBOSE(pinIdcPtr1.reset(new PinIdDerived()));
  VERBOSE_CHECK_EQUAL(true, pinIdcPtr1->isNull());
  VERBOSE_CHECK(checkEqual("", pinIdcPtr1->getPinName()));
  VERBOSE_CHECK_EQUAL( 0, pinIdcPtr1->getUniqueId());
  VERBOSE_CHECK_EQUAL(-1, pinIdcPtr1->getUtlId());
  VERBOSE_CHECK_EQUAL( 0, pinIdcPtr1->getSiteId());

  VERBOSE(pinIdcPtr2.reset(new PinIdDerived("myPinc", 1, 11, 111)));
  VERBOSE_CHECK_EQUAL(false, pinIdcPtr2->isNull());
  VERBOSE_CHECK(checkEqual("myPinc", pinIdcPtr2->getPinName()));
  VERBOSE_CHECK_EQUAL(  1, pinIdcPtr2->getUniqueId());
  VERBOSE_CHECK_EQUAL( 11, pinIdcPtr2->getUtlId());
  VERBOSE_CHECK_EQUAL(111, pinIdcPtr2->getSiteId());

  subTestHeader("copy ctor");
  PinIdUptr pinIdPtr2c;
  VERBOSE(pinIdPtr2c.reset(new PinId(*pinIdPtr2)));
  VERBOSE_CHECK_EQUAL(false, pinIdPtr2c->isNull());
  VERBOSE_CHECK(checkEqual("myPin2", pinIdPtr2c->getPinName()));
  VERBOSE_CHECK_EQUAL(  2, pinIdPtr2c->getUniqueId());
  VERBOSE_CHECK_EQUAL( 22, pinIdPtr2c->getUtlId());
  VERBOSE_CHECK_EQUAL(222, pinIdPtr2c->getSiteId());

  PinIdConstUptr pinIdcPtr2c;
  VERBOSE(pinIdcPtr2c.reset(new PinId(*pinIdcPtr2)));
  VERBOSE_CHECK_EQUAL(false, pinIdcPtr2c->isNull());
  VERBOSE_CHECK(checkEqual("myPinc", pinIdcPtr2c->getPinName()));
  VERBOSE_CHECK_EQUAL(  1, pinIdcPtr2c->getUniqueId());
  VERBOSE_CHECK_EQUAL( 11, pinIdcPtr2c->getUtlId());
  VERBOSE_CHECK_EQUAL(111, pinIdcPtr2c->getSiteId());

  subTestHeader("operator=");
  VERBOSE(*pinIdPtr2c = *pinIdPtr1);
  VERBOSE_CHECK_EQUAL(true, pinIdPtr2c->isNull());
  VERBOSE_CHECK(checkEqual("", pinIdPtr2c->getPinName()));
  VERBOSE_CHECK_EQUAL( 0, pinIdPtr2c->getUniqueId());
  VERBOSE_CHECK_EQUAL(-1, pinIdPtr2c->getUtlId());
  VERBOSE_CHECK_EQUAL( 0, pinIdPtr2c->getSiteId());

  VERBOSE(*pinIdPtr2c = *pinIdcPtr2);
  VERBOSE_CHECK_EQUAL(false, pinIdPtr2c->isNull());
  VERBOSE_CHECK(checkEqual("myPinc", pinIdPtr2c->getPinName()));
  VERBOSE_CHECK_EQUAL(  1, pinIdPtr2c->getUniqueId());
  VERBOSE_CHECK_EQUAL( 11, pinIdPtr2c->getUtlId());
  VERBOSE_CHECK_EQUAL(111, pinIdPtr2c->getSiteId());

  subTestHeader("getNullId operator==");
  PinIdUptr pinIdPtrDefault;
  VERBOSE(pinIdPtrDefault.reset(new PinIdDerived("", 0, -1, 0)));
  PinIdConstUptr pinIdcPtrDefault;
  VERBOSE(pinIdcPtrDefault.reset(new PinIdDerived("", 0, -1, 0)));
  if (verboseLevel() >= 5) std::cout << *pinIdPtrDefault << std::endl;
  VERBOSE_CHECK(*pinIdPtrDefault == PinId::getNullId());

  subTestHeader("operator==");
  VERBOSE_CHECK_EQUAL(true , *pinIdPtrDefault == PinId::getNullId());
  VERBOSE_CHECK_EQUAL(false, *pinIdPtr2 == *pinIdPtr1);
  VERBOSE_CHECK_EQUAL(true , *pinIdcPtr2 == *pinIdPtr2c);
  VERBOSE_CHECK_EQUAL(false, *pinIdPtr2c == *pinIdcPtr1);

  subTestHeader("operator!=");
  VERBOSE_CHECK_EQUAL(true , *pinIdPtr2 != *pinIdPtr1);
  VERBOSE_CHECK_EQUAL(false, *pinIdPtrDefault != PinId::getNullId());

  subTestHeader("operator<");
  VERBOSE_CHECK_EQUAL(true , *pinIdPtr1 < *pinIdPtr2);
  VERBOSE_CHECK_EQUAL(false, *pinIdPtr2 < *pinIdPtr1);
  VERBOSE_CHECK_EQUAL(true , *pinIdcPtr1 < *pinIdcPtr2);
  VERBOSE_CHECK_EQUAL(false, *pinIdcPtr2 < *pinIdcPtr1);
  VERBOSE_CHECK_EQUAL(true , *pinIdcPtr1 < *pinIdPtr2);
  VERBOSE_CHECK_EQUAL(false, *pinIdPtr2 < *pinIdcPtr1);

  subTestHeader("dtor");
  VERBOSE(pinIdPtrDefault.reset());
  VERBOSE(pinIdPtr1.reset());
  VERBOSE(pinIdPtr2.reset());
  VERBOSE(pinIdcPtrDefault.reset());
  VERBOSE(pinIdcPtr1.reset());
  VERBOSE(pinIdcPtr2.reset());
}

TEST(TestDataBuffer)
{
  PrintTestName(IsTestDataBuffer);

  // no need to test DataBuffer const because all apis are non-constant

  subTestHeader("ctor");
  DataBuffer *dataBufferPtr(0);
  VERBOSE(dataBufferPtr = &DataBuffer::get());
  DataBuffer &dataBuffer(*dataBufferPtr);

  subTestHeader("getDataBuffer"); // see setArraySize test for more getDataBuffer
  CHECK_NEGATIVE(dataBuffer.getDataBuffer(""), "ERROR (ValueSyntax): UTL_DATABUFFER.createBuffer: Empty name given");
  //BufferHandle handle0(dataBuffer.getDataBuffer(""));
  BufferHandle handle (dataBuffer.getDataBuffer("dataBuffer"));

  subTestHeader("getDataBuffer pinId"); // tested in dspWdspDIGXsEUT, indirectly tested in RedDragon2SitesLibEUT with CAP interface
  PinIdDerived pinId("pinId");
  PinIdDerived const pinIdc("pinIdc");
  VERBOSE(handle = dataBuffer.getDataBuffer("dataBuffer"));
  VERBOSE(handle = dataBuffer.getDataBuffer("dataBuffer", pinId)); 
  VERBOSE(handle = dataBuffer.getDataBuffer("dataBuffer", pinIdc));
  VERBOSE(handle = dataBuffer.getDataBuffer("dataBuffer", pinId, true));
  VERBOSE(handle = dataBuffer.getDataBuffer("dataBuffer", pinIdc, true));

  subTestHeader("assignExec"); // no get, so we just verify it does not have errors. assignExec used in test below (e.g. TestSimpleBufferExec and TestLoopingBufferExec)
  VERBOSE(dataBuffer.assignExec("dataBuffer", ""));
  CHECK_NEGATIVE(dataBuffer.assignExec("dataBuffer", "NonExistentExecObj"), "ERROR (ValueSyntax): UTL_DATABUFFER.AssignExec: ExecObject not found\nName=NonExistentExecObj");
  CHECK_NEGATIVE(dataBuffer.assignExec("NonExistentBuff", ""), "ERROR (ValueSyntax): UTL_DATABUFFER.AssignExec: NamedBuffer not found\nName=NonExistentBuff");

  subTestHeader("assignPerPinExec");
  VERBOSE(dataBuffer.assignPerPinExec("dataBuffer", ""));
  CHECK_NEGATIVE(dataBuffer.assignPerPinExec("dataBuffer", "NonExistentExecObj"), "ERROR (ValueSyntax): UTL_DATABUFFER.AssignExec: ExecObject not found\nName=NonExistentExecObj");
  CHECK_NEGATIVE(dataBuffer.assignPerPinExec("NonExistentBuff", ""), "ERROR (ValueSyntax): UTL_DATABUFFER.AssignExec: NamedBuffer not found\nName=NonExistentBuff");
  if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

  subTestHeader("releaseStorage");
  CHECK_NEGATIVE(dataBuffer.releaseStorage(""), "ERROR (ValueSyntax): UTL_DATABUFFER.createBuffer: Empty name given");
  VERBOSE(dataBuffer.releaseStorage("dataBuffer"));
  VERBOSE(dataBuffer.releaseStorage("NonExistentBuffer"));
  if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

  subTestHeader("reEnableExecution");
  CHECK_NEGATIVE(dataBuffer.reEnableExecution(""), "ERROR (ValueSyntax): UTL_DATABUFFER.createBuffer: Empty name given");
  VERBOSE(dataBuffer.reEnableExecution("dataBuffer"));
  VERBOSE(dataBuffer.reEnableExecution("NonExistentBuffer"));
  if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

  subTestHeader("displayStatus");
  VERBOSE(dataBuffer.displayStatus());
  VERBOSE(dataBuffer.displayStatus(true));

  //no dtor test because there is none
}

TEST(TestDataBufferBufferHandle)
{
  PrintTestName(IsTestDataBufferBufferHandle);

  typedef std::unique_ptr<BufferHandle> BufferHandleUptr;
  typedef std::unique_ptr<BufferHandle const> BufferHandlecUptr;

  subTestHeader("copy ctor");
  DataBuffer &dataBuffer(DataBuffer::get());
  BufferHandleUptr handlePtr1;
  VERBOSE(handlePtr1.reset(new BufferHandle(dataBuffer.getDataBuffer("Test1"))));
  if (verboseLevel() >= 5) std::cout << *handlePtr1 << std::endl;
  VERBOSE_CHECK(checkEqual("Test1", handlePtr1->getBufferName()));
  VERBOSE_CHECK_EQUAL(false , handlePtr1->isNull());
  VERBOSE_CHECK_EQUAL(true, handlePtr1->isValid());
  VERBOSE_CHECK_EQUAL(DataType::NonData, handlePtr1->getDataType());
  VERBOSE_CHECK(checkEqual("NON_DATA", handlePtr1->getDataTypeName()));
  VERBOSE_CHECK_EQUAL(true , PinId::getNullId() == handlePtr1->getPinId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getArraySize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getSliceSize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getSliceId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getNumSlices());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isDataComplete());
  VERBOSE_CHECK_EQUAL(true , handlePtr1->isWritable());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isDbl());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI16());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU16());
  VERBOSE_CHECK_EQUAL(static_cast<double             const *>(0), handlePtr1->getConstDblArray());
  VERBOSE_CHECK_EQUAL(static_cast<long long          const *>(0), handlePtr1->getConstI64Array());
  VERBOSE_CHECK_EQUAL(static_cast<int                const *>(0), handlePtr1->getConstI32Array());
  VERBOSE_CHECK_EQUAL(static_cast<short              const *>(0), handlePtr1->getConstI16Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned long long const *>(0), handlePtr1->getConstU64Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned int       const *>(0), handlePtr1->getConstU32Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned short     const *>(0), handlePtr1->getConstU16Array());
  VERBOSE_CHECK_EQUAL(static_cast<double             *>(0), handlePtr1->getDblArray());
  VERBOSE_CHECK_EQUAL(static_cast<long long          *>(0), handlePtr1->getI64Array());
  VERBOSE_CHECK_EQUAL(static_cast<int                *>(0), handlePtr1->getI32Array());
  VERBOSE_CHECK_EQUAL(static_cast<short              *>(0), handlePtr1->getI16Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned long long *>(0), handlePtr1->getU64Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned int       *>(0), handlePtr1->getU32Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned short     *>(0), handlePtr1->getU16Array());

  BufferHandlecUptr handlecPtr1;
  VERBOSE(handlecPtr1.reset(new BufferHandle(dataBuffer.getDataBuffer("constBuff"))));
  VERBOSE_CHECK(checkEqual("constBuff", handlecPtr1->getBufferName()));
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isNull());
  VERBOSE_CHECK_EQUAL(true, handlecPtr1->isValid());
  VERBOSE_CHECK_EQUAL(DataType::NonData, handlecPtr1->getDataType());
  VERBOSE_CHECK(checkEqual("NON_DATA", handlecPtr1->getDataTypeName()));
  VERBOSE_CHECK_EQUAL(true , PinId::getNullId() == handlecPtr1->getPinId());
  VERBOSE_CHECK_EQUAL(0    , handlecPtr1->getArraySize());
  VERBOSE_CHECK_EQUAL(0    , handlecPtr1->getSliceSize());
  VERBOSE_CHECK_EQUAL(0    , handlecPtr1->getSliceId());
  VERBOSE_CHECK_EQUAL(0    , handlecPtr1->getNumSlices());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isDataComplete());
  VERBOSE_CHECK_EQUAL(true , handlecPtr1->isWritable());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isDbl());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isI64());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isI32());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isI16());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isU64());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isU32());
  VERBOSE_CHECK_EQUAL(false, handlecPtr1->isU16());
  VERBOSE_CHECK_EQUAL(static_cast<double             const *>(0), handlecPtr1->getConstDblArray());
  VERBOSE_CHECK_EQUAL(static_cast<double             const *>(0), handlecPtr1->getConstDblArray());
  VERBOSE_CHECK_EQUAL(static_cast<long long          const *>(0), handlecPtr1->getConstI64Array());
  VERBOSE_CHECK_EQUAL(static_cast<int                const *>(0), handlecPtr1->getConstI32Array());
  VERBOSE_CHECK_EQUAL(static_cast<short              const *>(0), handlecPtr1->getConstI16Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned long long const *>(0), handlecPtr1->getConstU64Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned int       const *>(0), handlecPtr1->getConstU32Array());
  VERBOSE_CHECK_EQUAL(static_cast<unsigned short     const *>(0), handlecPtr1->getConstU16Array());

  BufferHandleUptr handlePtr1c;
  VERBOSE(handlePtr1c.reset(new BufferHandle(*handlePtr1)));
  VERBOSE_CHECK(checkEqual("Test1", handlePtr1c->getBufferName()));
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isNull());
  VERBOSE_CHECK_EQUAL(true , handlePtr1c->isValid());
  VERBOSE_CHECK_EQUAL(DataType::NonData, handlePtr1c->getDataType());
  VERBOSE_CHECK(checkEqual("NON_DATA", handlePtr1c->getDataTypeName()));
  VERBOSE_CHECK_EQUAL(true , PinId::getNullId() == handlePtr1c->getPinId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getArraySize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getSliceSize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getSliceId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getNumSlices());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isDataComplete());
  VERBOSE_CHECK_EQUAL(true , handlePtr1c->isWritable());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isDbl());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isI64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isI32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isI16());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isU64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isU32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isU16());
  // TODO test cpy ctor with non defaulted internals

  subTestHeader("operator=");
  VERBOSE(*handlePtr1c = *handlecPtr1);
  VERBOSE_CHECK(checkEqual("constBuff", handlePtr1c->getBufferName()));
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isNull());
  VERBOSE_CHECK_EQUAL(true , handlePtr1c->isValid());
  VERBOSE_CHECK_EQUAL(DataType::NonData, handlePtr1c->getDataType());
  VERBOSE_CHECK(checkEqual("NON_DATA", handlePtr1c->getDataTypeName()));
  VERBOSE_CHECK_EQUAL(true , PinId::getNullId() == handlePtr1c->getPinId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getArraySize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getSliceSize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getSliceId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1c->getNumSlices());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isDataComplete());
  VERBOSE_CHECK_EQUAL(true , handlePtr1c->isWritable());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isDbl());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isI64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isI32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isI16());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isU64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isU32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1c->isU16());
  // TODO test cpy ctor with non defaulted internals

  subTestHeader("setSliceId");
  VERBOSE(handlePtr1->setSliceId(0));
  VERBOSE_CHECK(checkEqual("Test1", handlePtr1->getBufferName()));
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isNull());
  VERBOSE_CHECK_EQUAL(true , handlePtr1->isValid());
  VERBOSE_CHECK_EQUAL(DataType::NonData, handlePtr1->getDataType());
  VERBOSE_CHECK(checkEqual("NON_DATA", handlePtr1->getDataTypeName()));
  VERBOSE_CHECK_EQUAL(true , PinId::getNullId() == handlePtr1->getPinId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getArraySize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getSliceSize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getSliceId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getNumSlices());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isDataComplete());
  VERBOSE_CHECK_EQUAL(true , handlePtr1->isWritable());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isDbl());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI16());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU16());

  subTestHeader("setPinId");
  PinIdDerived const pinId("myPin2", 2, 22, 222);
  VERBOSE(handlePtr1->setPinId(pinId));
  if (verboseLevel() >= 5) std::cout << *handlePtr1 << std::endl;
  VERBOSE_CHECK(checkEqual("Test1", handlePtr1->getBufferName()));
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isNull());
  VERBOSE_CHECK_EQUAL(true , handlePtr1->isValid());
  VERBOSE_CHECK_EQUAL(DataType::NonData, handlePtr1->getDataType());
  VERBOSE_CHECK(checkEqual("NON_DATA", handlePtr1->getDataTypeName()));
  VERBOSE_CHECK_EQUAL(true , pinId == handlePtr1->getPinId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getArraySize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getSliceSize());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getSliceId());
  VERBOSE_CHECK_EQUAL(0    , handlePtr1->getNumSlices());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isDataComplete());
  VERBOSE_CHECK_EQUAL(true , handlePtr1->isWritable());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isDbl());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isI16());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU64());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU32());
  VERBOSE_CHECK_EQUAL(false, handlePtr1->isU16());

  subTestHeader("waitForCompletion"); // TODO
  VERBOSE(handlePtr1->waitForCompletion(-DBL_MAX));
  VERBOSE(handlePtr1->waitForCompletion(0.0));
  VERBOSE(handlePtr1->waitForCompletion(DBL_MAX));
  VERBOSE(handlePtr1->waitForCompletion(INFINITY));
  VERBOSE(handlePtr1->waitForCompletion(NAN));
  VERBOSE(handlecPtr1->waitForCompletion(-DBL_MAX));
  VERBOSE(handlecPtr1->waitForCompletion(0.0));
  VERBOSE(handlecPtr1->waitForCompletion(DBL_MAX));
  VERBOSE(handlecPtr1->waitForCompletion(INFINITY));
  VERBOSE(handlecPtr1->waitForCompletion(NAN));

  subTestHeader("waitForAvailable"); // TODO
  VERBOSE(handlePtr1->waitForAvailable(0, 0.0));

  // TODO subTestHeader("get*Array Negative");
  //CHECK_NEGATIVE(handlePtr1->getDblArray(), "BufferHandle::getArray(): BufferHandle is not writable\ngetArray() returning a writable array requires a writable BufferHandle returned by getDataBuffer(buffName) or getDataBuffer(buffName, pinId, true)");

  subTestHeader("get*Array"); // fully tested in loop below
  VERBOSE_CHECK_EQUAL(true , 0 == handlePtr1->getConstDblArray());
  VERBOSE_CHECK_EQUAL(true , 0 == handlePtr1->getDblArray());
  VERBOSE_CHECK_EQUAL(true , 0 == handlecPtr1->getConstDblArray());

  { subTestHeader("setArraySize negative");
    BufferHandle handle(dataBuffer.getDataBuffer("TypedBuff0", DataType::NonData));
    CHECK_NEGATIVE(handle.setArraySize(10), "BufferHandle::setArraySize(): NonData DataType is not allowed\nCall BufferHandle::getDataBuffer() to set a DataType other than NonData");
    CHECK_NEGATIVE(handle.setArraySize(10, 10), "BufferHandle::setArraySize(): NonData DataType is not allowed\nCall BufferHandle::getDataBuffer() to set a DataType other than NonData");

    DataType const types[] { DataType::DblData, DataType::I64Data, DataType::I32Data, DataType::I16Data, DataType::I8Data, DataType::U64Data, DataType::U32Data, DataType::U16Data, DataType::U8Data };
    unsigned int arrSliceSize(0), numSlices(0);
    for (DataType const type : types) {
      std::string const buffName("TypedBuff"+std::to_string(type));
      subTestHeader("setArraySize getDblArray " + buffName);
      typedBuffExps.emplace_back(buffName, type); //  TestCAPInterface needs these
      auto &typedBuffExp(typedBuffExps.back());
      VERBOSE(handle = dataBuffer.getDataBuffer(buffName.c_str(), type));
      testBufferHandle_setArraySize_getArray(handle, arrSliceSize, numSlices, typedBuffExp);
      arrSliceSize += 1 << 8;
      for (auto const &pinId : typedBuffPinIds) {
        subTestHeader("setArraySize getDblArray " + buffName + " pinId " + pinId.getPinName(), 3);
        VERBOSE(handle = dataBuffer.getDataBuffer(buffName.c_str(), pinId, true, type));
        testBufferHandle_setArraySize_getArray(handle, arrSliceSize, numSlices, typedBuffExp);
        arrSliceSize += 1 << 8;
        ++numSlices;
      }
    }
    arrSliceSize = 0; numSlices = 0;
    for (auto const &typedBuffExp : typedBuffExps) {
      subTestHeader("getArraySize getSliceSize getNumSlices getConstDblArray " + typedBuffExp.buffName);
      VERBOSE(handle = dataBuffer.getDataBuffer(typedBuffExp.buffName.c_str()));
      testBufferHandle_getConstArray(handle, arrSliceSize, (!numSlices) ? 1 : numSlices, typedBuffExp);
      arrSliceSize += 1 << 8;
      for (auto const &pinId : typedBuffPinIds) {
        subTestHeader("getArraySize getSliceSize getNumSlices getConstDblArray " + typedBuffExp.buffName + " pinId " + pinId.getPinName(), 3);
        VERBOSE(handle = dataBuffer.getDataBuffer(typedBuffExp.buffName.c_str(), pinId));
        testBufferHandle_getConstArray(handle, arrSliceSize, (!numSlices) ? 1 : numSlices, typedBuffExp);
        arrSliceSize += 1 << 8;
        ++numSlices;
      }
    }

    subTestHeader("setSliceId Negative");
    CHECK_NEGATIVE(handle.setSliceId(handle.getNumSlices()), "BufferHandle::setSliceId(): Invalid sliceId\nsliceId 26 should be between 0 and (getNumSlices()-1) 25"); // can test only if numSlices!=0
    VERBOSE(dataBuffer.releaseStorage("TypedBuff0"));
    // TestCAPInterface needs the other TypedBuff* and will release them
  }

  subTestHeader("setDataComplete"); 
  VERBOSE(handlePtr1->setDataComplete(true));
  VERBOSE(handlePtr1->setDataComplete(false));

  VERBOSE(dataBuffer.releaseStorage("Test1"));
  VERBOSE(dataBuffer.releaseStorage("constBuff"));
  if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

  subTestHeader("dtor");
  VERBOSE(handlePtr1.reset());
  VERBOSE(handlecPtr1.reset());
  VERBOSE(handlePtr1c.reset());
}

TEST(TestDataBufferBufferExec)
{
  PrintTestName(IsTestDataBufferBufferExec);

  typedef std::unique_ptr<BufferExec> BufferExecUptr;
  typedef std::unique_ptr<BufferExec const> BufferExeccUptr;

  subTestHeader("ctor");
  BufferExecUptr execPtr;
  VERBOSE(execPtr.reset(new BufferExecDerived()));
  BufferExeccUptr execcPtr;
  VERBOSE(execcPtr.reset(new BufferExecDerived()));

  subTestHeader("userCode");
  DataBuffer &dataBuffer(DataBuffer::get());
  BufferHandle handle(dataBuffer.getDataBuffer("Test1"));
  VERBOSE(execPtr->userCode(handle));
  // userCode() is non const thus cannot call userCode() with const object

  VERBOSE(dataBuffer.releaseStorage("Test1"));

  subTestHeader("dtor");
  VERBOSE(execPtr.reset());
  VERBOSE(execcPtr.reset());
}

namespace {
  const char *execTestBuff("TestSimpBuffTExec1");
  const char *execRsltBuff("TestSimpBuffTRslt1");
  class TestExec1 : public BufferExec {
  public:
    Cosmos::CpuTickTime insTime;
    Cosmos::CpuTickTime launchTime;
    Cosmos::CpuTickTime setupTime;
    Cosmos::CpuTickTime waitTime;
    Cosmos::CpuTickTime exitTime;
    Cosmos::ulong64 threadId;
    Cosmos::AtomicCounter runCount;
    BufferHandle rsltBuf;

    TestExec1(): BufferExec("Test1Exer"), launchTime(0), setupTime(0), waitTime(0), exitTime(0), threadId(0),
                 rsltBuf(DataBuffer::get().getDataBuffer(execRsltBuff)) {}
    ~TestExec1() {}

    void userCode(BufferHandle &buff) {
      launchTime.tag();
      runCount.inc();
      threadId = 5; //pthread_self();
      setupTime.tag();
      buff.waitForCompletion(100e-3, true);
      waitTime.tag();
      rsltBuf.setDataComplete(true);
      exitTime.tag();
    }
  };
}
TEST(TestSimpleBufferExec)
{
  PrintTestName(IsTestSimpleBufferExec);

  // warning: do not use VERBOSE here since time measurements are captured
  Cosmos::CpuTickTime tag0;
  Cosmos::CpuTickTime tag1;
  TestExec1 bExec;
  DataBuffer &dataBuffer(DataBuffer::get());
  BufferHandle testBuf(dataBuffer.getDataBuffer(execTestBuff, DataType::I32Data)); // create global handle
  BufferHandle rsltBuf(dataBuffer.getDataBuffer(execRsltBuff, DataType::I32Data)); // create global handle
  Cosmos::CpuTickTime tag2;
  dataBuffer.assignExec(testBuf.getBufferName(), bExec.getName().c_str());
  testBuf.setArraySize(64);
  rsltBuf.setArraySize(1);
  Cosmos::ulong64 preThreadId(bExec.threadId);
  Cosmos::ulong64 preLaunchTag(bExec.launchTime.count());
  Cosmos::CpuTickTime tag3;
  testBuf.setDataComplete(true);
  Cosmos::CpuTickTime tag4;
  rsltBuf.waitForCompletion(250e-3);
  Cosmos::CpuTickTime tag5;
  Cosmos::MicroSecDelay::wait(200000); // Wait 200ms
                               
  std::cout<<" SimpleExec test:"<<pthread_self()<<" execThreadId"<<bExec.threadId
           <<" Overall "<<Cosmos::SecondsValue(tag5.time(tag0))
           <<" = "<<Cosmos::SecondsValue(tag1.time(tag0))
           <<" "<<Cosmos::SecondsValue(tag2.time(tag1))
           <<" "<<Cosmos::SecondsValue(tag3.time(tag2))
           <<" + ThreadTotal:"<<Cosmos::SecondsValue(tag5.time(tag3))
           <<" = "<<Cosmos::SecondsValue(tag4.time(tag3))
           <<" "<<Cosmos::SecondsValue(tag5.time(tag4));

  if (bExec.threadId != 0) {
    std::cout<<"\n  ThreadTiming: startup="<<Cosmos::SecondsValue(bExec.launchTime.time(tag3))
             <<" setup="<<Cosmos::SecondsValue(bExec.setupTime.time(bExec.launchTime))
             <<" wait="<<Cosmos::SecondsValue(bExec.waitTime.time(bExec.setupTime))
             <<" exit="<<Cosmos::SecondsValue(bExec.exitTime.time(bExec.waitTime))
             <<" return="<<Cosmos::SecondsValue(tag5.time(bExec.exitTime))
             <<" ThreadTotal="<<Cosmos::SecondsValue(tag5.time(bExec.launchTime))
             <<std::endl;
  }
  else {
    std::cout<<" No Exec"<<std::endl;
    VERBOSE_CHECK(false); // No Exec : should not reach this line
  }

  VERBOSE(dataBuffer.releaseStorage(execTestBuff, true));
  VERBOSE(dataBuffer.releaseStorage(execRsltBuff, true));
}

namespace {
  class LoopTestExec : public BufferExec {
  public:
    Cosmos::CpuTickTime insTime;
    Cosmos::CpuTickTime launchTime;
    Cosmos::CpuTickTime setupTime;
    Cosmos::CpuTickTime waitTime;
    Cosmos::CpuTickTime exitTime;
    Cosmos::AtomicCounter runCount;
    Cosmos::ulong64 threadId;
    BufferHandle rsltBuf;

    LoopTestExec(const char *execName, const char *rsltName): 
        BufferExec(execName), launchTime(0), setupTime(0), waitTime(0), exitTime(0), threadId(0),
        rsltBuf(DataBuffer::get().getDataBuffer(rsltName)) {}
    ~LoopTestExec() {}

    void userCode(BufferHandle &buff) {
      launchTime.tag();
      runCount.inc();
      threadId=pthread_self();
      setupTime.tag();
      buff.waitForCompletion(100e-3);
      waitTime.tag();
      rsltBuf.setDataComplete(true);
      exitTime.tag();
    }
  };

  // in global space to work around thread race issue if it's in TEST(TestLoopingBufferExec1) space
  char const *const capBufName("TestLoopCapBuff");
  char const *const rsltBuf1Name("TestLoopRslt1");
  char const *const rsltBuf2Name("TestLoopRslt2");
  LoopTestExec bExec("LoopTestExec1", rsltBuf1Name); // Self registers on creation.
  LoopTestExec bExec1("LoopTestExecA", rsltBuf1Name); // Self registers on creation.
  LoopTestExec bExec2("LoopTestExecB", rsltBuf2Name); // Self registers on creation.
}

TEST(TestLoopingBufferExec1)
{
  PrintTestName(IsTestLoopingBufferExec1);

  Cosmos::FutureData::ThreadPool &threadPool(Cosmos::FutureData::ThreadPool::Reference());
  int sNumFThreads = threadPool.numFreeThreads();
  int sNumAThreads = threadPool.numActiveThreads();
  int sPendingActs = threadPool.numPendingActions();
  Cosmos::CpuTickTime tag0;
  DataBuffer &dataBuffer(DataBuffer::get());
  BufferHandle testBuf(dataBuffer.getDataBuffer(capBufName,   DataType::I32Data)); // create global handle
  BufferHandle rsltBuf(dataBuffer.getDataBuffer(rsltBuf1Name, DataType::I32Data)); // create global handle
  dataBuffer.assignExec(testBuf.getBufferName(), bExec.getName().c_str());
  Cosmos::CpuTickTime tag1;
  for (int tcnt(10); --tcnt >= 0; ) {
    Cosmos::CpuTickTime tag2;
    testBuf.setArraySize(64);
    rsltBuf.setArraySize(1);
    Cosmos::ulong64 preLaunchTag(bExec.launchTime.count());
    Cosmos::CpuTickTime tag3;
    testBuf.setDataComplete(true);
    Cosmos::CpuTickTime tag4;
    rsltBuf.waitForCompletion(250e-3);
    Cosmos::CpuTickTime tag5;
    CHECK(bExec.launchTime.count() != preLaunchTag);
    std::ostringstream stm;
    stm<<"ThreadTiming:"
       <<" Total="<<Cosmos::SecondsValue(tag5.time(tag2))
       <<' '<<Cosmos::SecondsValue(tag3.time(tag2))
       <<' '<<Cosmos::SecondsValue(tag4.time(tag3))
       <<' '<<Cosmos::SecondsValue(tag5.time(tag4));

    Cosmos::MicroSecDelay::wait(100000); // Wait 100ms threads to clear out.
    if (bExec.launchTime.count() != preLaunchTag) {
      stm<<" Tstrt="<<Cosmos::SecondsValue(bExec.launchTime.time(tag3))
         <<" Total="<<Cosmos::SecondsValue(tag5.time(bExec.launchTime))
         <<" ["<<std::hex<<bExec.threadId<<std::dec
         <<"] ("<<Cosmos::SecondsValue(bExec.setupTime.time(bExec.launchTime))
         <<' '<<Cosmos::SecondsValue(bExec.waitTime.time(bExec.setupTime))
         <<' '<<Cosmos::SecondsValue(bExec.exitTime.time(bExec.waitTime))
         <<' '<<Cosmos::SecondsValue(tag5.time(bExec.exitTime))
         <<')';
    }
    else stm<<" ***** No Exec";
    std::cout<<stm.str()<<std::endl;
  }
  std::cout<<"PreLoop= "<<Cosmos::SecondsValue(tag1.time(tag0))
           <<" startingThreads:"<<sNumFThreads<<"+"<<sNumAThreads<<" "<<sPendingActs
           <<" endingThreads:"<<threadPool.numFreeThreads()<<"+"<<threadPool.numActiveThreads()
           <<" pending:"<<threadPool.numPendingActions()
           <<std::endl;

  VERBOSE(dataBuffer.releaseStorage(testBuf.getBufferName(), true));
  VERBOSE(dataBuffer.releaseStorage(rsltBuf.getBufferName(), true));
}

TEST(TestLoopingBufferExec2)
{
  PrintTestName(IsTestLoopingBufferExec2);

  Cosmos::FutureData::ThreadPool &threadPool(Cosmos::FutureData::ThreadPool::Reference());
  int sNumFThreads = threadPool.numFreeThreads();
  int sNumAThreads = threadPool.numActiveThreads();
  int sPendingActs = threadPool.numPendingActions();
  Cosmos::CpuTickTime tag0;
  DataBuffer &dataBuffer(DataBuffer::get());
  BufferHandle testBuf(dataBuffer.getDataBuffer(capBufName,    DataType::I32Data)); // create global handle
  BufferHandle rsltBuf1(dataBuffer.getDataBuffer(rsltBuf1Name, DataType::I32Data)); // create global handle
  BufferHandle rsltBuf2(dataBuffer.getDataBuffer(rsltBuf2Name, DataType::I32Data)); // create global handle
  dataBuffer.assignExec(testBuf.getBufferName(), bExec1.getName().c_str()); // TestBuf drives two processing threads.
  dataBuffer.assignExec(testBuf.getBufferName(), bExec2.getName().c_str());
  Cosmos::CpuTickTime tag1;
  for (int tcnt(10); --tcnt >= 0; ) {
    Cosmos::CpuTickTime tag2;
    testBuf.setArraySize(64);
    rsltBuf1.setArraySize(1);
    rsltBuf2.setArraySize(1);
    Cosmos::ulong64 preLaunchTag1(bExec1.launchTime.count());
    Cosmos::ulong64 preLaunchTag2(bExec2.launchTime.count());
    Cosmos::CpuTickTime tag3;
    testBuf.setDataComplete(true);
    Cosmos::CpuTickTime tag4;
    rsltBuf1.waitForCompletion(250e-3);
    rsltBuf2.waitForCompletion(250e-3);
    Cosmos::CpuTickTime tag5;
    CHECK(bExec1.launchTime.count() != preLaunchTag1);
    CHECK(bExec2.launchTime.count() != preLaunchTag2);
    std::ostringstream stm;
    stm<<"ThreadTiming:"
       <<" Total="<<Cosmos::SecondsValue(tag5.time(tag2))
       <<' '<<Cosmos::SecondsValue(tag3.time(tag2))
       <<' '<<Cosmos::SecondsValue(tag4.time(tag3))
       <<' '<<Cosmos::SecondsValue(tag5.time(tag4));
    std::cout<<stm.str()<<std::endl;

    Cosmos::MicroSecDelay::wait(100000); // Wait 100ms threads to clear out.
    if (bExec1.launchTime.count() != preLaunchTag1) {
      std::ostringstream stm;
      stm<<"   Tstrt="<<Cosmos::SecondsValue(bExec1.launchTime.time(tag3))
         <<" Total="<<Cosmos::SecondsValue(tag5.time(bExec1.launchTime))
         <<" ["<<std::hex<<bExec1.threadId<<std::dec
         <<"] ("<<Cosmos::SecondsValue(bExec1.setupTime.time(bExec1.launchTime))
         <<' '<<Cosmos::SecondsValue(bExec1.waitTime.time(bExec1.setupTime))
         <<' '<<Cosmos::SecondsValue(bExec1.exitTime.time(bExec1.waitTime))
         <<' '<<Cosmos::SecondsValue(tag5.time(bExec1.exitTime))
         <<')';
      std::cout<<stm.str()<<std::endl;
    }
    else std::cout<<" ***** No Exec"<<std::endl;
    if (bExec2.launchTime.count() != preLaunchTag1) {
      std::ostringstream stm;
      stm<<"   Tstrt="<<Cosmos::SecondsValue(bExec2.launchTime.time(tag3))
         <<" Total="<<Cosmos::SecondsValue(tag5.time(bExec2.launchTime))
         <<" ["<<std::hex<<bExec2.threadId<<std::dec
         <<"] ("<<Cosmos::SecondsValue(bExec2.setupTime.time(bExec2.launchTime))
         <<' '<<Cosmos::SecondsValue(bExec2.waitTime.time(bExec2.setupTime))
         <<' '<<Cosmos::SecondsValue(bExec2.exitTime.time(bExec2.waitTime))
         <<' '<<Cosmos::SecondsValue(tag5.time(bExec2.exitTime))
         <<')';
      std::cout<<stm.str()<<std::endl;
    }
  }
  std::cout<<"PreLoop= "<<Cosmos::SecondsValue(tag1.time(tag0))
           <<" startingThreads:"<<sNumFThreads<<"+"<<sNumAThreads<<" "<<sPendingActs
           <<" endingThreads:"<<threadPool.numFreeThreads()<<"+"<<threadPool.numActiveThreads()
           <<" pending:"<<threadPool.numPendingActions()
           <<std::endl;

  VERBOSE(dataBuffer.releaseStorage(testBuf.getBufferName(), true));
  VERBOSE(dataBuffer.releaseStorage(rsltBuf1.getBufferName(), true));
  VERBOSE(dataBuffer.releaseStorage(rsltBuf2.getBufferName(), true));
}

namespace {
  class BufferExeMeanDbl : public BufferExec {
  public:
    BufferExeMeanDbl(char const *execName = "", char const *buffNameResult = "") :
      BufferExec(execName),
      buffNameResult(buffNameResult) {
    }

    // 1. user implements calculation code in self-contained and reentrant userCode()
    void userCode(BufferHandle &captureh) {
      char const *const bufferName(captureh.getBufferName());
      PinId const &pinId(captureh.getPinId());
      double const *capturePtr(captureh.getConstDblArray());
      if (!capturePtr) // TODO call isValid()/isNull() instead?
        return;
      BufferHandle resulth(DataBuffer::get().getDataBuffer(buffNameResult, pinId, true));
      if (captureh.isDbl()) {
        double &result(*resulth.getDblArray());
        if (0 == captureh.getSliceId())
          result = 0.0; // warning: result shall be initialized to avoid UMR
        captureh.waitForCompletion(100e-3, true); // make sure slice's data are ready
        for (unsigned ddx(0), dLen(captureh.getSliceSize()); ddx < dLen; ++ddx, ++capturePtr)
          result += *capturePtr;
        if (captureh.getSliceId() + 1 == captureh.getNumSlices()) { // last slice
          result /= captureh.getArraySize();
          resulth.setDataComplete(true); // last slice complete =  all slices complete
        }
      }
    }

  private:
  char const *const buffNameResult;
  };

  class BufferExeIncrDbl : public BufferExec {
  public:
    BufferExeIncrDbl(char const *execName = "", double offset = 1.0, char const *buffNameResult = 0) :
      BufferExec(execName),
      offset(offset),
      buffNameResult(buffNameResult) {
    }

    // 1. user implements calculation code in self-contained and reentrant userCode()
    void userCode(BufferHandle &captureh) {
      if (verboseLevel() >= 5) std::cout << "captureh=" << captureh << std::endl;
      char const *const bufferName(captureh.getBufferName());
      PinId const &pinId(captureh.getPinId());
      if (!buffNameResult) { // modify input BufferHandle
        // param captureh is always not writable, need to get it again as writable
        BufferHandle captureh(DataBuffer::get().getDataBuffer(bufferName, pinId, true));
        if (captureh.isDbl() && captureh.isWritable()) {
          double *capturePtr(captureh.getDblArray());
          if (capturePtr) {
            VERBOSE(captureh.waitForCompletion(100e-3, true)); // make sure slice's data are ready
            for (unsigned ddx(0), dLen(captureh.getSliceSize()); ddx < dLen; ++ddx, ++capturePtr)
              *capturePtr += offset;
          }
        }
      }
      else if (captureh.isDbl()) { // store result in separate buffNameResult
        double const *capturePtr(captureh.getConstDblArray());
        BufferHandle resulth(DataBuffer::get().getDataBuffer(buffNameResult, pinId, true));
        if (verboseLevel() >= 5) std::cout << "resulth=" << resulth << std::endl;
        double *resultPtr(resulth.getDblArray());
        if (capturePtr && capturePtr) {
          // warning: resultPtr shall be initialized to avoid UMR
          VERBOSE(captureh.waitForCompletion(100e-3, true)); // make sure slice's data are ready
          for (unsigned ddx(0), dLen(captureh.getSliceSize()); ddx < dLen; ++ddx, ++capturePtr, ++resultPtr)
            *resultPtr = *capturePtr + offset;
          VERBOSE(resulth.setDataComplete(true)); // slice complete
        }
      }
    }

  private:
  double const offset;
  char const *const buffNameResult;
  };

  void doCapture(char const *buffName, PinId const &pinId) {
    BufferHandle handle(DataBuffer::get().getDataBuffer(buffName, pinId, true, DataType::DblData));
    VERBOSE(handle.setArraySize(20)); // rearms capture buffer
    for (unsigned sdx(0), sLen(handle.getNumSlices()); sdx < sLen; ++sdx) { // for each sliceId
      double data(sdx+1);
      double const dOffset(data / (handle.getArraySize()-1));
      VERBOSE(handle.setSliceId(sdx));
      double *dataPtr(handle.getDblArray());
      if (dataPtr) {
        for (unsigned ddx(0), dLen(handle.getSliceSize()); ddx < dLen; ++ddx, ++dataPtr, data -= dOffset)
          *dataPtr = (data < 1e-10) ? 0.0 : data;
        VERBOSE(handle.setDataComplete(true)); // slice complete
      }
    }
    if (verboseLevel() >= 5) dumpData(handle);
  }
}
TEST(TestSimpleTestCase)
{
  PrintTestName(IsTestSimpleTestCase);

  char const *const buffName("bufferSimpleCapture");
  char const *const execNameMean("execMeanDbl");
  char const *const buffNameResultMean("resultMeanDbl");
  double const secondsTimeOut(1.0);

  DataBuffer &dataBuffer(DataBuffer::get());

  { subTestHeader("SimpleResultSingle");
    BufferExeMeanDbl execMeanDbl(execNameMean, buffNameResultMean);

    // 2. user defines a named CaptureBuffer with associated pins
    PinIdDerived const pinId("myPin", 111, 11, 1);
    // for each pinId
    {
      BufferHandle captureh(dataBuffer.getDataBuffer(buffName)); // create global handle
      VERBOSE(captureh.setPinId(pinId)); // handle is now per pin
      if (verboseLevel() >= 5) std::cout << "captureh=" << captureh << std::endl;

      BufferHandle resulth(dataBuffer.getDataBuffer(buffNameResultMean, pinId, false, DataType::DblData));
      VERBOSE(resulth.setArraySize(1));
      if (verboseLevel() >= 5) std::cout << "resulth=" << resulth << std::endl;
    }

    // 3. user assigns a named ExecObject to the named CaptureBuffer
    VERBOSE(dataBuffer.assignExec(buffName, execNameMean));

    // 4. user defines a SettingsBuffer and stuffs it with setup info needed for calculation
    // 5. user defines a ReferenceBuffer and stuffs it with reference data needed for calculation
    // 6. user assigns the named CaptureBuffer to the instrument readback engine
    if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

    // 7. user sets up test

    // 8. user executes test. The named ExecObject is started in a thread (per pin per slice) when the CaptureData becomes available
    // 9. The named ExecObject does the calculation and puts data into result buffers. ExecObject accesses the SettingsBuffer and ReferenceBuffer during the caculation process.
    // for each pinId
    {
      doCapture(buffName, pinId);
    }

    // 10. User waits for result buffers to become available and reads them
    // for each pinId
    {
      BufferHandle resulth(dataBuffer.getDataBuffer(buffNameResultMean, pinId));
      VERBOSE_CHECK_EQUAL(resulth.getNumSlices() - 1, resulth.getSliceId());
      VERBOSE_CHECK_EQUAL(resulth.getSliceSize(), resulth.waitForCompletion(secondsTimeOut));

      if (resulth.isDataComplete()) {
        VERBOSE(resulth.setSliceId(0));
        VERBOSE_CHECK(checkClose(0.5, *resulth.getConstDblArray(), tolerance));
        if (verboseLevel() >= 5) dumpData(resulth);
      }
    }
  }

  subTestHeader("SimpleResultArray");
  // reuse DataBuffer
  char const *const execNameIncr("execIncrDbl");
  char const *const buffNameResultIncr("resultIncrDbl");

  double offset(-2.0);
  BufferExeIncrDbl execIncrDbl(execNameIncr, offset, buffNameResultIncr);

  // 2. user defines a named CaptureBuffer with associated pins
  PinIdDerived const pinId("myPin", 111, 11, 1);
  // for each pinId
  {
    BufferHandle captureh(dataBuffer.getDataBuffer(buffName, pinId)); // handle per pin
    if (verboseLevel() >= 5) std::cout << "captureh=" << captureh << std::endl;

    BufferHandle resulth(dataBuffer.getDataBuffer(buffNameResultIncr, pinId, false, DataType::DblData));
    VERBOSE(resulth.setArraySize(20));
    if (verboseLevel() >= 5) std::cout << "resulth=" << resulth << std::endl;
  }

  // 3. user assigns a named ExecObject to the named CaptureBuffer
  VERBOSE(dataBuffer.assignExec(buffName, execNameIncr));

  // 4. user defines a SettingsBuffer and stuffs it with setup info needed for calculation
  // 5. user defines a ReferenceBuffer and stuffs it with reference data needed for calculation
  // 6. user assigns the named CaptureBuffer to the instrument readback engine
  if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

  // 7. user sets up test

  // 8. user executes test. The named ExecObject is started in a thread (per pin per slice) when the CaptureData becomes available
  // 9. The named ExecObject does the calculation and puts data into result buffers. ExecObject accesses the SettingsBuffer and ReferenceBuffer during the caculation process.
  doCapture(buffName, pinId);

  // 10. User waits for result buffers to become available and reads them
  // for each pinId
  {
    BufferHandle resulth(dataBuffer.getDataBuffer(buffNameResultIncr, pinId));
    VERBOSE_CHECK_EQUAL(resulth.getNumSlices() - 1, resulth.getSliceId());
    VERBOSE_CHECK_EQUAL(resulth.getSliceSize(), resulth.waitForCompletion(secondsTimeOut));

    BufferHandle captureh(dataBuffer.getDataBuffer(buffName, pinId));
    if (resulth.isDataComplete()) {
      VERBOSE(resulth.setSliceId(0));
      VERBOSE_CHECK(checkClose(offset, captureh, resulth, tolerance));
      if (verboseLevel() >= 5) dumpData(resulth);
    }
  }

  subTestHeader("SimpleResultArrayOverwite");

  char const *const buffNameOvr("bufferSimpleOverwiteCapture");
  char const *const execNameIncrOvr("execIncrDblOvr"); // TODO no mngt of ExecBuffer thus do not reuse ExecName

  offset = 1.0;
  BufferExeIncrDbl execIncrDblOvr(execNameIncrOvr, offset);

  // 2. user defines a named CaptureBuffer with associated pins
  // for each pinId
  {
    BufferHandle captureh(dataBuffer.getDataBuffer(buffNameOvr, pinId)); // create handle per pin
    if (verboseLevel() >= 5) std::cout << "captureh=" << captureh << std::endl;
  }

  // 3. user assigns a named ExecObject to the named CaptureBuffer
  VERBOSE(dataBuffer.assignExec(buffNameOvr, execNameIncrOvr));

  // 4. user defines a SettingsBuffer and stuffs it with setup info needed for calculation
  // 5. user defines a ReferenceBuffer and stuffs it with reference data needed for calculation
  // 6. user assigns the named CaptureBuffer to the instrument readback engine
  if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

  // 7. user sets up test

  // 8. user executes test. The named ExecObject is started in a thread (per pin per slice) when the CaptureData becomes available
  // 9. The named ExecObject does the calculation and puts data into result buffers. ExecObject accesses the SettingsBuffer and ReferenceBuffer during the caculation process.
  doCapture(buffNameOvr, pinId);
  Cosmos::MicroSecDelay::wait(200000); // TODO give time to FutureData thread to execute BufferExec:UserCode (capture is complete before it is overwritten and set to complete again in UserCode)

  // 10. User waits for result buffers to become available and reads them
  // for each pinId
  {
    BufferHandle resulth(dataBuffer.getDataBuffer(buffNameOvr, pinId)); // overwriten capture
    VERBOSE_CHECK_EQUAL(resulth.getNumSlices() - 1, resulth.getSliceId());
    VERBOSE_CHECK_EQUAL(resulth.getSliceSize(), resulth.waitForCompletion(secondsTimeOut));

    BufferHandle captureh(dataBuffer.getDataBuffer(buffName, pinId)); // original capture
    if (resulth.isDataComplete()) {
      VERBOSE_CHECK(checkClose(offset, captureh, resulth, tolerance));
      if (verboseLevel() >= 5) dumpData(resulth);
    }
  }

  Cosmos::MicroSecDelay::wait(200000); // TODO hack: give time to FutureData thread to shutdown before dtor of BufferExec
  VERBOSE(dataBuffer.releaseStorage(buffName, true));
  VERBOSE(dataBuffer.releaseStorage(buffNameResultMean, true));
  VERBOSE(dataBuffer.releaseStorage(buffNameResultIncr, true));
  VERBOSE(dataBuffer.releaseStorage(buffNameOvr, true));
}

namespace {
  template <typename Iter, typename Array>
  struct CAPDataTest {
    int const offset;
    int const length;
    Iter expItrBegin;
    Iter expItrEnd;
    Array data;
  };

  template<typename Type, typename Array, typename ArrayType>
  class TestCAPItfData {
  private:
    typedef std::vector<Type> TypeList;
    typedef typename TypeList::const_iterator const_iterator;

  public:
    TestCAPItfData() {
    }
    void operator()(std::vector<Type> const &dataExp, Type expDef, int numSlicesExp, Cosmos::CapArea::Pointer &dataCap, std::string const &title) {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      long long arraySizeExp(dataExp.size()); // availSize=arraySize
      long long arraySize; // availSize=arraySize
      long long sliceSize;
      int numSlices, referenceCount;
      bool isDataComplete;
      VERBOSE(dataCap->getLL("AvailableSize", arraySize));
      VERBOSE_CHECK_EQUAL(arraySizeExp, arraySize);
      VERBOSE(dataCap->getLL("ArraySize", arraySize));
      VERBOSE_CHECK_EQUAL(arraySizeExp, arraySize);
      VERBOSE(dataCap->getLL("SliceSize", sliceSize));
      VERBOSE_CHECK_EQUAL(arraySizeExp/numSlicesExp, sliceSize);
      VERBOSE(dataCap->getI("NumSlices", numSlices));
      VERBOSE_CHECK_EQUAL(numSlicesExp, numSlices);
      VERBOSE(dataCap->getB("DataComplete", isDataComplete));
      VERBOSE_CHECK_EQUAL(true, isDataComplete);
      VERBOSE(dataCap->getI("ReferenceCount", referenceCount));

      // subset larger
      int const dSizeLarger(10);
      TypeList dExpLarger(dSizeLarger, expDef);
      int const dSizeLargerArrayType(dSizeLarger*sizeof(Type)/sizeof(ArrayType));
      Array dataLarger(dSizeLargerArrayType);
      Type *dExpLargerPtr(dExpLarger.data());
      Type *dataLargerPtr(reinterpret_cast<Type *>(dataLarger.getBuffer()));
      memcpy(dataLargerPtr, dExpLargerPtr, dSizeLarger*sizeof(Type));
      std::copy(dataExp.begin() + 2, dataExp.begin() + 2 + 6, dExpLarger.begin());

      //offset < 0, data empty
      TypeList dNegOffsetExp(dataExp.size() + 5);
      std::copy(dataExp.begin(), dataExp.end(), dNegOffsetExp.begin() + 5);

      //offset < 0, data larger than length
      int const dSizeLargerONeg(9);
      TypeList dExpLargerONeg(dSizeLargerONeg, expDef);
      int dSizeLargerArrayTypeONeg(dSizeLargerONeg*sizeof(Type)/sizeof(ArrayType));
      if (sizeof(Type) != sizeof(ArrayType)) { //round up for I16, U16
        double dSizeLargerArrayTypeONegDbl(ceil(static_cast<double>(dSizeLargerONeg)*sizeof(Type)/sizeof(ArrayType)));
        dSizeLargerArrayTypeONeg = static_cast<size_t>(dSizeLargerArrayTypeONegDbl);
      }
      Array dataLargerONeg(dSizeLargerArrayTypeONeg);
      Type *dExpLargerONegPtr(dExpLargerONeg.data());
      Type *dataLargerONegPtr(reinterpret_cast<Type *>(dataLargerONeg.getBuffer()));
      memcpy(dataLargerONegPtr, dExpLargerONegPtr, dSizeLargerONeg*sizeof(Type));
      std::copy(dataExp.begin(), dataExp.begin()+4, dExpLargerONeg.begin()+3);

      //offset < 0, data smaller than length
      int const dSizeSmallerONeg(7);
      TypeList dExpSmallerONeg(dSizeSmallerONeg, 0.0);
      std::copy(dataExp.begin(), dataExp.begin()+3, dExpSmallerONeg.begin()+4);

      std::vector<CAPDataTest<const_iterator, Array> > dataTests = {
        // offset,length, expItrBegin            , expItrEnd             , data {v=getValue, o=original, 0=zero}
        {  0,     0, dataExp.begin()        , dataExp.end()}        , //empty data - default
        { 10,    10, dataExp.begin()+10     , dataExp.begin()+10+10}, //empty data - subset
        {  2,     6, dExpLarger.begin()     , dExpLarger.end()      , dataLarger}, // subset larger  {v,v,v,v,v,v,o,o,o,o}
        { 20,     5, dataExp.begin()+20     , dataExp.begin()+20+5  , Array(2)}, //subset smaller {v,v,v,v,v} odd number of points to test I16 packed
        { -5,     0, dNegOffsetExp.begin()  , dNegOffsetExp.end()}  , //empty data - offset<0 {0,0,0,0,0,v,v,...,v}
        { -3,     4, dExpLargerONeg.begin() , dExpLargerONeg.end()  , dataLargerONeg}, //offset<0 data larger {o,o,o,v,v,v,v,o,o}
        { -4,     3, dExpSmallerONeg.begin(), dExpSmallerONeg.end() , Array(1)}, //offset<o data smaller {0, 0, 0, 0, v, v, v}
      };

      for (auto &test : dataTests) {
        subTestHeader(title + " s" + std::to_string(test.data.size()) + " o" + std::to_string(test.offset) + " l" + std::to_string(test.length), 3);
        VERBOSE(getArray(dataCap, test.data, test.offset, test.length));
        VERBOSE_CHECK(check(test.expItrBegin, test.expItrEnd, test.data));
      }
    }

  private:
    void getArray(Cosmos::CapArea::Pointer &, Array &, int, int) {
    }
    bool check(const_iterator const &, const_iterator const &, Array &) {
      return false;
    }
  };

  template<>
  void TestCAPItfData<double, Cosmos::ArrayOfDouble, double>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfDouble &data, int offset, int length) {
    dataCap->getDarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<double, Cosmos::ArrayOfDouble, double>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfDouble &actual) {
    return checkClose(expectedBegin, expectedEnd, actual, tolerance);
  }

  template<>
  void TestCAPItfData<Cosmos::long64, Cosmos::ArrayOfLongLong, Cosmos::long64>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfLongLong &data, int offset, int length) {
    dataCap->getLLarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<Cosmos::long64, Cosmos::ArrayOfLongLong, Cosmos::long64>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfLongLong &actual) {
    return checkEqual<Cosmos::long64, const_iterator, Cosmos::ArrayOfLongLong, Cosmos::long64>(expectedBegin, expectedEnd, actual);
  }

  template<>
  void TestCAPItfData<int, Cosmos::ArrayOfInt, int>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfInt &data, int offset, int length) {
    dataCap->getIarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<int, Cosmos::ArrayOfInt, int>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfInt &actual) {
    return checkEqual<int, const_iterator, Cosmos::ArrayOfInt, int>(expectedBegin, expectedEnd, actual);
  }

  template<>
  void TestCAPItfData<short, Cosmos::ArrayOfInt, int>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfInt &data, int offset, int length) {
    dataCap->getIarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<short, Cosmos::ArrayOfInt, int>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfInt &actual) {
    return checkEqual<short, const_iterator, Cosmos::ArrayOfInt, int>(expectedBegin, expectedEnd, actual);
  }

  template<>
  void TestCAPItfData<char, Cosmos::ArrayOfOctet, unsigned char>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfOctet &data, int offset, int length) {
    dataCap->getOarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<char, Cosmos::ArrayOfOctet, unsigned char>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfOctet &actual) {
    return checkEqual<char, const_iterator, Cosmos::ArrayOfOctet, unsigned char>(expectedBegin, expectedEnd, actual);
  }

  template<>
  void TestCAPItfData<Cosmos::ulong64, Cosmos::ArrayOfLongLong, Cosmos::long64>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfLongLong &data, int offset, int length) {
    dataCap->getLLarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<Cosmos::ulong64, Cosmos::ArrayOfLongLong, Cosmos::long64>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfLongLong &actual) {
    return checkEqual<Cosmos::long64, const_iterator, Cosmos::ArrayOfLongLong, Cosmos::long64>(expectedBegin, expectedEnd, actual);
  }

  template<>
  void TestCAPItfData<unsigned int, Cosmos::ArrayOfInt, int>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfInt &data, int offset, int length) {
    dataCap->getIarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<unsigned int, Cosmos::ArrayOfInt, int>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfInt &actual) {
    return checkEqual<unsigned int, const_iterator, Cosmos::ArrayOfInt, int>(expectedBegin, expectedEnd, actual);
  }

  template<>
  void TestCAPItfData<unsigned short, Cosmos::ArrayOfInt, int>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfInt &data, int offset, int length) {
    dataCap->getIarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<unsigned short, Cosmos::ArrayOfInt, int>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfInt &actual) {
    return checkEqual<unsigned short, const_iterator, Cosmos::ArrayOfInt, int>(expectedBegin, expectedEnd, actual);
  }

  template<>
  void TestCAPItfData<unsigned char,  Cosmos::ArrayOfOctet, unsigned char>::getArray(Cosmos::CapArea::Pointer &dataCap, Cosmos::ArrayOfOctet &data, int offset, int length) {
    dataCap->getOarray("Data", data, offset, length);
  }

  template<>
  bool TestCAPItfData<unsigned char,  Cosmos::ArrayOfOctet, unsigned char>::check(const_iterator const &expectedBegin, const_iterator const &expectedEnd, Cosmos::ArrayOfOctet &actual) {
    return checkEqual<unsigned char, const_iterator, Cosmos::ArrayOfOctet, unsigned char>(expectedBegin, expectedEnd, actual);
  }
}
// TestCAPInterface must be the last test because it depends on BufNames created in TestDataBufferHandle
TEST(TestCAPInterface)
{
  PrintTestName(IsTestCAPInterface);

  Cosmos::CapArea::Pointer dataBuffCap(Cosmos::CapArea::rootArea(""));
  dataBuffCap->setAreaName("UTL.Databuff");

  subTestHeader("UTL.Databuff");
  subTestHeader("UTL.Databuff AllBuffers Default (allKnown=false)", 3);
  Cosmos::ArrayOfString bufNames;
  dataBuffCap->getSarray("ActiveBuffers", bufNames, 0, 0);
  VERBOSE_CHECK_EQUAL(typedBuffExps.size(), bufNames.size());
  for (int idx(0), len(bufNames.size()); idx < len; ++idx)
    VERBOSE_CHECK_EQUAL(typedBuffExps[idx].buffName, bufNames[idx]);
  subTestHeader("UTL.Databuff.Buffers (allKnown=true)", 3);
  {
    Cosmos::ArrayOfString bufNamesAllKnown;
    std::vector<std::string> bufNamesAllKnownExp = {"NonExistentBuffer", "Test1", "TestLoopCapBuff", "TestLoopRslt1", "TestLoopRslt2", 
    "TestSimpBuffTExec1", "TestSimpBuffTRslt1", "TypedBuff0", "TypedBuff1", "TypedBuff2", "TypedBuff3", "TypedBuff4", "TypedBuff5", "TypedBuff6", "TypedBuff7", "TypedBuff8", 
    "TypedBuff9", "bufferSimpleCapture", "bufferSimpleOverwiteCapture", "constBuff", "dataBuffer", "resultIncrDbl", "resultMeanDbl"};
    dataBuffCap->getSarray("AllBuffers", bufNamesAllKnown, 0, 0);
    VERBOSE_CHECK_EQUAL(bufNamesAllKnownExp.size(), bufNamesAllKnown.size());
    for (int idx(0), len(bufNamesAllKnown.size()); idx < len; ++idx)
      VERBOSE_CHECK_EQUAL(bufNamesAllKnownExp[idx], bufNamesAllKnown[idx]);
  }

  subTestHeader("UTL.Databuff.NamedBuffer");
  Cosmos::CapArea::Pointer namedBuffCap(dataBuffCap->getArea("NamedBuffer"));

  std::map<int, int> const uidOffset {{0, 1}, {3, 3}, {19, 2}, {25, 4}}; // [uidKey]=1+index of typedBuffPinIds
  for (int idx(0), len(bufNames.size()); idx < len; ++idx) { //looping through BufNames TypedBuff1 to TypedBuff9 is the same as order in setArraySize test
    std::string name;
    int dataType;
    int uidExp(15+idx*5);
    int iReturn;
    subTestHeader("UTL.Databuff.NamedBuffer Name, DataType Default", 3);
    if (!idx) {
      VERBOSE(namedBuffCap->getS("Name", name));
      VERBOSE_CHECK_EQUAL(true, name.empty());
      VERBOSE(namedBuffCap->getI("DataType", dataType));
      VERBOSE_CHECK_EQUAL(DataType::NonData, dataType);
      VERBOSE(namedBuffCap->getI("Uid", iReturn));
      VERBOSE_CHECK_EQUAL(0, iReturn);
      VERBOSE(namedBuffCap->getI("UsageId", iReturn));
      VERBOSE_CHECK_EQUAL(0, iReturn);
    }
    subTestHeader("UTL.Databuff.NamedBuffer "+bufNames[idx]+" Name, DataType", 3);
    VERBOSE(namedBuffCap->setS("Name", bufNames[idx]));
    auto const &typedBuffExp(typedBuffExps[idx]);

    VERBOSE(namedBuffCap->getS("Name", name));
    VERBOSE_CHECK_EQUAL(typedBuffExp.buffName, name);
    VERBOSE(namedBuffCap->getI("DataType", dataType));
    VERBOSE_CHECK_EQUAL(typedBuffExp.type, dataType);
    VERBOSE(namedBuffCap->getI("Uid", iReturn));
    VERBOSE_CHECK_EQUAL(uidExp, iReturn);
    VERBOSE(namedBuffCap->getI("UsageId", iReturn));
    VERBOSE_CHECK_EQUAL(10, iReturn);

    subTestHeader("UTL.Databuff.NamedBuffer.DataLink");
    Cosmos::ArrayOfInt allUidKeys;
    VERBOSE(namedBuffCap->getIarray("DataLink", allUidKeys, 0, 0));
    for (int udx(0), len(allUidKeys.size()); udx < len; ++udx) {
      std::string title("UTL.Databuff.DataLink uid "+std::to_string(allUidKeys[udx]));
      subTestHeader(title, 3);
      VERBOSE(namedBuffCap->setI("DataLink", allUidKeys[udx]));
      VERBOSE(namedBuffCap->getI("DataLink", iReturn));
      VERBOSE_CHECK_EQUAL(allUidKeys[udx], iReturn);

      Cosmos::CapArea::Pointer dataCap(namedBuffCap->getArea("DataLink"));
      VERBOSE(dataCap->getS("Name", name));
      VERBOSE_CHECK_EQUAL(typedBuffExp.buffName, name);
      VERBOSE(dataCap->getI("DataType", dataType));
      VERBOSE_CHECK_EQUAL(typedBuffExp.type, dataType);
      VERBOSE(dataCap->getI("Uid", iReturn));
      VERBOSE_CHECK_EQUAL(uidExp+uidOffset.at(allUidKeys[udx]), iReturn);
      VERBOSE(dataCap->getI("UsageId", iReturn));
      VERBOSE_CHECK_EQUAL(8, iReturn);

      auto const &infoExp(typedBuffExp.info.at(allUidKeys[udx]));
      title.append(" Data ").append(dataTypeName + dataTypeNameIdx[dataType]);
      switch (dataType) {
      case DataType::DblData: {
        TestCAPItfData<double,          Cosmos::ArrayOfDouble  , double>()(infoExp.dbl, DBL_MAX,   infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfDouble origData;
        VERBOSE(dataCap->getDarray("Data", origData, 0, 0)); //store orig data
        double newDataArr[] = {1.1, 2.2, 3.3, 4.4};
        Cosmos::ConstArrayOfDouble newData(newDataArr, 4, false);
        VERBOSE(dataCap->setDarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfDouble newDataGet;
        VERBOSE(dataCap->getDarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setDarray("Data", 0, static_cast<Cosmos::ConstArrayOfDouble>(origData))); //restore orig data
        break;
      }
      case DataType::I64Data: {
        TestCAPItfData<Cosmos::long64,  Cosmos::ArrayOfLongLong, Cosmos::long64>()(infoExp.i64, LONG_MAX,  infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfLongLong origData;
        VERBOSE(dataCap->getLLarray("Data", origData, 0, 0)); //store orig data
        Cosmos::long64 newDataArr[] = {1111, -2222, 3333, -4444, 5555};
        Cosmos::ConstArrayOfLongLong newData(newDataArr, 5, false);
        VERBOSE(dataCap->setLLarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfLongLong newDataGet;
        VERBOSE(dataCap->getLLarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setLLarray("Data", 0, static_cast<Cosmos::ConstArrayOfLongLong>(origData))); //restore orig data
        break;
      }
      case DataType::I32Data: {
        TestCAPItfData<int,             Cosmos::ArrayOfInt, int     >()(infoExp.i32, INT_MAX,   infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfInt origData;
        VERBOSE(dataCap->getIarray("Data", origData, 0, 0)); //store orig data
        int newDataArr[] = {111, -222, 333};
        Cosmos::ConstArrayOfInt newData(newDataArr, 3, false);
        VERBOSE(dataCap->setIarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfInt newDataGet;
        VERBOSE(dataCap->getIarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setIarray("Data", 0, static_cast<Cosmos::ConstArrayOfInt>(origData))); //restore orig data
        break;
      }
      case DataType::I16Data: {
        TestCAPItfData<short,           Cosmos::ArrayOfInt, int     >()(infoExp.i16, SHRT_MAX,  infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfInt origData;
        VERBOSE(dataCap->getIarray("Data", origData, 0, 0)); //store orig data
        int newDataArr[] = {0x00FF, 0xFF11, 0x2233};
        Cosmos::ConstArrayOfInt newData(newDataArr, 3, false);
        VERBOSE(dataCap->setIarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfInt newDataGet;
        VERBOSE(dataCap->getIarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setIarray("Data", 0, static_cast<Cosmos::ConstArrayOfInt>(origData))); //restore orig data
        break;
      }
      case DataType::I8Data:  {
        TestCAPItfData<char,            Cosmos::ArrayOfOctet, unsigned char   >()(infoExp.i8 , CHAR_MAX,  infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfOctet origData;
        VERBOSE(dataCap->getOarray("Data", origData, 0, 0)); //store orig data
        unsigned char newDataArr[] = {0x01, 0x11, 0x03, 0x44, 0x05}; //must use unsigned char since CAP requires ArrayofOctet
        Cosmos::ConstArrayOfOctet newData(newDataArr, 5, false);
        VERBOSE(dataCap->setOarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfOctet newDataGet;
        VERBOSE(dataCap->getOarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setOarray("Data", 0, static_cast<Cosmos::ConstArrayOfOctet>(origData))); //restore orig data
        break;
      }
      case DataType::U64Data: {
        TestCAPItfData<Cosmos::ulong64, Cosmos::ArrayOfLongLong, Cosmos::long64>()(infoExp.u64, ULONG_MAX, infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfLongLong origData;
        VERBOSE(dataCap->getLLarray("Data", origData, 0, 0)); //store orig data
        Cosmos::long64 newDataArr[] = {1111, 2222, 3333, 4444, 5555, 6666}; //must use long64 instead of ulong64 since CAP requires ArrayofLongLong
        Cosmos::ConstArrayOfLongLong newData(newDataArr, 6, false);
        VERBOSE(dataCap->setLLarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfLongLong newDataGet;
        VERBOSE(dataCap->getLLarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setLLarray("Data", 0, static_cast<Cosmos::ConstArrayOfLongLong>(origData))); //restore orig data
        break;
      }
      case DataType::U32Data: {
        TestCAPItfData<unsigned int,    Cosmos::ArrayOfInt, int     >()(infoExp.u32, UINT_MAX,  infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfInt origData;
        VERBOSE(dataCap->getIarray("Data", origData, 0, 0)); //store orig data
        int newDataArr[] = {123, 234, 345, 456}; //must use int since CAP requires ArrayOfInt
        Cosmos::ConstArrayOfInt newData(newDataArr, 4, false);
        VERBOSE(dataCap->setIarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfInt newDataGet;
        VERBOSE(dataCap->getIarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setIarray("Data", 0, static_cast<Cosmos::ConstArrayOfInt>(origData))); //restore orig data
        break;
      }
      case DataType::U16Data: {
        TestCAPItfData<unsigned short,  Cosmos::ArrayOfInt, int     >()(infoExp.u16, USHRT_MAX, infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfInt origData;
        VERBOSE(dataCap->getIarray("Data", origData, 0, 0)); //store orig data
        int newDataArr[] = {0x00EE, 0x0011, 0x22EE}; //must use int since CAP requires ArrayOfInt
        Cosmos::ConstArrayOfInt newData(newDataArr, 3, false);
        VERBOSE(dataCap->setIarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfInt newDataGet;
        VERBOSE(dataCap->getIarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setIarray("Data", 0, static_cast<Cosmos::ConstArrayOfInt>(origData))); //restore orig data
        break;
      }
      case DataType::U8Data:  {
        TestCAPItfData<unsigned char,   Cosmos::ArrayOfOctet, unsigned char   >()(infoExp.u8 , UCHAR_MAX, infoExp.numSlices, dataCap, title);
        Cosmos::ArrayOfOctet origData;
        VERBOSE(dataCap->getOarray("Data", origData, 0, 0)); //store orig data
        unsigned char newDataArr[] = {0xFF, 0x11, 0xEE, 0x44, 0xDD, 0x55};
        Cosmos::ConstArrayOfOctet newData(newDataArr, 6, false);
        VERBOSE(dataCap->setOarray("Data", 0, newData)); //set new data
        Cosmos::ArrayOfOctet newDataGet;
        VERBOSE(dataCap->getOarray("Data", newDataGet, 0, 0));
        VERBOSE_CHECK_EQUAL(newData.size(), newDataGet.size());
        for (int ddx(0), len(newData.size()); ddx < len; ++ddx) {
          VERBOSE_CHECK_EQUAL(newData[ddx], newDataGet[ddx]); //check new data
        }
        VERBOSE(dataCap->setOarray("Data", 0, static_cast<Cosmos::ConstArrayOfOctet>(origData))); //restore orig data
        break;
      }
      default: break;
      }
    }

    VERBOSE(namedBuffCap->setS("Name", ""));
  }

  subTestHeader("UTL.Databuff help");
  VERBOSE(std::cout << dataBuffCap->help(""));
  subTestHeader("UTL.Databuff.Display");
  VERBOSE(dataBuffCap->setS("Display", ""));
  std::string strDisp;
  VERBOSE(dataBuffCap->getS("Display", strDisp));
  VERBOSE_CHECK_EQUAL(false, strDisp.empty());

  subTestHeader("UTL.Databuff.MemPool.Display");
  VERBOSE(dataBuffCap->setS("MemPool.Display", ""));
  strDisp.clear();
  VERBOSE(dataBuffCap->getS("MemPool.Display", strDisp));
  VERBOSE_CHECK_EQUAL(false, strDisp.empty());

  subTestHeader("UTL.Databuff.NamedBuffer help", 3);
  VERBOSE(std::cout << namedBuffCap->help(""));

  subTestHeader("UTL.Databuff.NamedBuffer Attributes", 3);
  //test default empty
  std::string attrKeyEmpty, attrValEmpty;
  VERBOSE(namedBuffCap->getS("AttributeKey", attrKeyEmpty));
  VERBOSE_CHECK_EQUAL("", attrKeyEmpty);
  Cosmos::ArrayOfString attrKeysEmpty;
  VERBOSE(namedBuffCap->getSarray("AttributeKey", attrKeysEmpty, 0, 0));
  VERBOSE_CHECK_EQUAL(0, attrKeysEmpty.size());
  VERBOSE(namedBuffCap->getS("AttributeValue", attrValEmpty));
  VERBOSE_CHECK_EQUAL("", attrValEmpty);

  for (int idx(0), len(bufNames.size()); idx < len; ++idx) { //looping through BufNames TypedBuff1 to TypedBuff9 is the same as order in setArraySize test
    subTestHeader("UTL.Databuff.NamedBuffer.Attributes Set "+bufNames[idx], 3);
    VERBOSE(namedBuffCap->setS("Name", bufNames[idx]));
    char attrChar('a');
    for (int adx(0); adx < (idx+1); ++adx) {
      VERBOSE(namedBuffCap->setS("AttributeKey", std::to_string(idx+1) + char(attrChar+adx)));
      VERBOSE(namedBuffCap->setS("AttributeValue", char(attrChar+adx)+std::to_string(idx+1)));
    }
  }
  
  for (int idx(0), len(bufNames.size()); idx < len; ++idx) { //looping through BufNames TypedBuff1 to TypedBuff9 is the same as order in setArraySize test
    subTestHeader("UTL.Databuff.NamedBuffer.Attributes Get "+bufNames[idx], 3);
    VERBOSE(namedBuffCap->setS("Name", bufNames[idx]));
    Cosmos::ArrayOfString attrKeys;
    VERBOSE(namedBuffCap->getSarray("AttributeKey", attrKeys, 0, 0)); //get all keys for bufName
    char attrChar('a');
    for (int adx(0); adx < (idx+1); ++adx) {
      VERBOSE_CHECK_EQUAL(std::to_string(idx+1) + char(attrChar+adx), attrKeys[adx]); //check key
      VERBOSE(namedBuffCap->setS("AttributeKey", attrKeys[adx]));
      std::string attrVal;
      VERBOSE(namedBuffCap->getS("AttributeValue", attrVal));
      VERBOSE_CHECK_EQUAL(char(attrChar+adx)+std::to_string(idx+1), attrVal); //check value
    }
  }

  //Execs TODO enhance when we have examples with execs
  for (int idx(0), len(bufNames.size()); idx < len; ++idx) { //looping through BufNames TypedBuff1 to TypedBuff9 is the same as order in setArraySize test
    subTestHeader("UTL.Databuff.NamedBuffer.Execs "+bufNames[idx], 3);
    VERBOSE(namedBuffCap->setS("Name", bufNames[idx]));
    Cosmos::ArrayOfString perPinExecs;
    VERBOSE(namedBuffCap->getSarray("PerPinExecs", perPinExecs, 0, 0));
    VERBOSE_CHECK_EQUAL(0, perPinExecs.size());
    Cosmos::ArrayOfString perSliceExecs;
    VERBOSE(namedBuffCap->getSarray("PerSliceExecs", perSliceExecs, 0, 0));
    VERBOSE_CHECK_EQUAL(0, perSliceExecs.size());
    Cosmos::ArrayOfString multiPinExecs;
    VERBOSE(namedBuffCap->getSarray("MultiPinExecs", multiPinExecs, 0, 0));
    VERBOSE_CHECK_EQUAL(0, multiPinExecs.size());
  }

  for (int idx(0), len(bufNames.size()); idx < len; ++idx) { //looping through BufNames TypedBuff1 to TypedBuff9 is the same as order in setArraySize test
    subTestHeader("UTL.Databuff.NamedBuffer.Display "+bufNames[idx], 3);
    VERBOSE(namedBuffCap->setS("Name", bufNames[idx]));
    VERBOSE(namedBuffCap->setS("Display", ""));
    std::string strDisp;
    VERBOSE(namedBuffCap->getS("Display", strDisp));
    VERBOSE_CHECK_EQUAL(false, strDisp.empty());

    Cosmos::ArrayOfInt allUidKeys;
    VERBOSE(namedBuffCap->getIarray("DataLink", allUidKeys, 0, 0));
    for (int udx(0), len(allUidKeys.size()); udx < len; ++udx) {
      VERBOSE(namedBuffCap->setI("DataLink", allUidKeys[udx]));
      Cosmos::CapArea::Pointer dataCap(namedBuffCap->getArea("DataLink"));
      if (!udx && !idx) { //only print help/display once
        subTestHeader("UTL.Databuff.DataLink.Display uid "+std::to_string(allUidKeys[udx]) + " help", 3);
        VERBOSE(std::cout << dataCap->help(""));
      }
      else
        subTestHeader("UTL.Databuff.DataLink.Display uid "+std::to_string(allUidKeys[udx]), 3);

      VERBOSE(dataCap->setS("Display", ""));
      std::string strDisp;
      VERBOSE(dataCap->getS("Display", strDisp));
      VERBOSE_CHECK_EQUAL(false, strDisp.empty());
    }
  }

}

TEST(TestCAPInterfaceNegative)
{
  PrintTestName(IsTestCAPInterfaceNegative);
  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
  Cosmos::CapArea::Pointer dataBuffCap(cap->getArea("UTL.Databuff"));
  Cosmos::ArrayOfString bufNames;
  dataBuffCap->getSarray("ActiveBuffers", bufNames, 0, 0);
  Cosmos::CapArea::Pointer namedBuffCap(dataBuffCap->getArea("NamedBuffer"));
  for (int idx(0), len(bufNames.size()); idx < len; ++idx) {
    VERBOSE(namedBuffCap->setS("Name", bufNames[idx]));
    auto const &typedBuffExp(typedBuffExps[idx]);
    int dataType;
    VERBOSE(namedBuffCap->getI("DataType", dataType));
    Cosmos::ArrayOfInt allUidKeys;
    VERBOSE(namedBuffCap->getIarray("DataLink", allUidKeys, 0, 0));
    for (int udx(0), len(allUidKeys.size()); udx < len; ++udx) {
      VERBOSE(namedBuffCap->setI("DataLink", allUidKeys[udx]));
      Cosmos::CapArea::Pointer dataCap(namedBuffCap->getArea("DataLink"));
      auto const &infoExp(typedBuffExp.info.at(allUidKeys[udx]));
      long long availSize;
      VERBOSE(dataCap->getLL("AvailableSize", availSize));
      subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Invalid data type"); //same for all
      switch (dataType) {
      case DataType::DblData: {
        Cosmos::ArrayOfLongLong dataLL;  
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I64 or U64\nBuffer:TypedBuff1 dataType: DOUBLE_DATA");
        Cosmos::ArrayOfInt dataI;  
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I32, U32, I16, or U16\nBuffer:TypedBuff1 dataType: DOUBLE_DATA");
        Cosmos::ArrayOfOctet dataO;  
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I8 or U8\nBuffer:TypedBuff1 dataType: DOUBLE_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, -1), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff1 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::I64Data: {
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff2 dataType: INT_64_DATA");
        Cosmos::ArrayOfInt dataI;  
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I32, U32, I16, or U16\nBuffer:TypedBuff2 dataType: INT_64_DATA");
        Cosmos::ArrayOfOctet dataO;  
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I8 or U8\nBuffer:TypedBuff2 dataType: INT_64_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfLongLong dataLL;
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, -11), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff2 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::I32Data: {
        Cosmos::ArrayOfLongLong dataLL;  
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I64 or U64\nBuffer:TypedBuff3 dataType: INT_32_DATA");
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff3 dataType: INT_32_DATA");
        Cosmos::ArrayOfOctet dataO;  
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I8 or U8\nBuffer:TypedBuff3 dataType: INT_32_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfInt dataI;
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, -111), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff3 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::I16Data: {
        Cosmos::ArrayOfLongLong dataLL;  
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I64 or U64\nBuffer:TypedBuff4 dataType: INT_16_DATA");
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff4 dataType: INT_16_DATA");
        Cosmos::ArrayOfOctet dataO;  
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I8 or U8\nBuffer:TypedBuff4 dataType: INT_16_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfInt dataI;
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, -2), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff4 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::I8Data:  {
        Cosmos::ArrayOfLongLong dataLL;  
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I64 or U64\nBuffer:TypedBuff5 dataType: INT_8_DATA");
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff5 dataType: INT_8_DATA");
        Cosmos::ArrayOfInt dataI;  
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I32, U32, I16, or U16\nBuffer:TypedBuff5 dataType: INT_8_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfOctet dataO;
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, -22), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff5 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::U64Data: {
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff6 dataType: UNSIGNED_64_DATA");
        Cosmos::ArrayOfInt dataI;  
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I32, U32, I16, or U16\nBuffer:TypedBuff6 dataType: UNSIGNED_64_DATA");
        Cosmos::ArrayOfOctet dataO;  
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I8 or U8\nBuffer:TypedBuff6 dataType: UNSIGNED_64_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfLongLong dataLL;
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, -222), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff6 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::U32Data: {
        Cosmos::ArrayOfLongLong dataLL;  
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I64 or U64\nBuffer:TypedBuff7 dataType: UNSIGNED_32_DATA");
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff7 dataType: UNSIGNED_32_DATA");
        Cosmos::ArrayOfOctet dataO;  
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I8 or U8\nBuffer:TypedBuff7 dataType: UNSIGNED_32_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfInt dataI;
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, -111), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff7 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::U16Data: {
        Cosmos::ArrayOfLongLong dataLL;  
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I64 or U64\nBuffer:TypedBuff8 dataType: UNSIGNED_16_DATA");
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff8 dataType: UNSIGNED_16_DATA");
        Cosmos::ArrayOfOctet dataO;  
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I8 or U8\nBuffer:TypedBuff8 dataType: UNSIGNED_16_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfInt dataI;
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, -111), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff8 availableSize: "+std::to_string(availSize));
        break;
      }
      case DataType::U8Data: {
        Cosmos::ArrayOfLongLong dataLL;  
        CHECK_NEGATIVE(dataCap->getLLarray("Data", dataLL, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I64 or U64\nBuffer:TypedBuff9 dataType: UNSIGNED_8_DATA");
        Cosmos::ArrayOfDouble dataD;
        CHECK_NEGATIVE(dataCap->getDarray("Data", dataD, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not double\nBuffer:TypedBuff9 dataType: UNSIGNED_8_DATA");
        Cosmos::ArrayOfInt dataI;  
        CHECK_NEGATIVE(dataCap->getIarray("Data", dataI, 0, 0), "ERROR (ValueSyntax): UTL.Databuff.NamedBuffer.DataLink.Data DataType is not I32, U32, I16, or U16\nBuffer:TypedBuff9 dataType: UNSIGNED_8_DATA");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Negative size request");
        Cosmos::ArrayOfOctet dataO;
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, 0, -22), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Negative size request");

        subTestHeader("Buffer,"+bufNames[idx]+", Uid,"+std::to_string(allUidKeys[udx])+", Offset>availableSize");
        CHECK_NEGATIVE(dataCap->getOarray("Data", dataO, availSize+1, 0), "ERROR (OutOfBounds): UTL.Databuff.NamedBuffer.DataLink.Data Offset larger than available size\nBuffer:TypedBuff9 availableSize: "+std::to_string(availSize));
        break;
      }
      default: break;
      }
    }
  }
}

namespace {
  struct NamedBufferCAPTest {
    std::string dataType;
    DataType dtype;
    std::string title;
    std::string bufName;
    Cosmos::ArrayOfDouble dblData;
    Cosmos::ArrayOfInt intData;
    Cosmos::ArrayOfOctet octetData;
    Cosmos::ArrayOfLongLong llData;
  };

  std::vector<DataType> allDataTypes = {DataType::NonData, DataType::DblData, DataType::I64Data, DataType::I32Data, DataType::I16Data, DataType::I8Data, DataType::U64Data, DataType::U32Data, DataType::U16Data, DataType::U8Data};
  std::vector<std::string> allDataTypeStrings = {"NON_DATA", "DOUBLE_DATA", "INT_64_DATA", "INT_32_DATA", "INT_16_DATA", "INT_8_DATA", "UNSIGNED_64_DATA", "UNSIGNED_32_DATA", "UNSIGNED_16_DATA", "UNSIGNED_8_DATA"};

  DataType primitiveType(DataType dataType) {
  switch (dataType) {
  case DataType::I64Data:
  case DataType::I16Data:
  case DataType::I8Data:
    dataType = DataType::I32Data;
    break;
  case DataType::U64Data:
  case DataType::U16Data:
  case DataType::U8Data:
    dataType = DataType::U32Data;
    break;
  default: break;
  }
  return dataType;
  }
}

TEST(TestCAPCreateGlobalBuffer)
{
  PrintTestName(IsTestCAPCreateGlobalBuffer);
  Cosmos::CapArea::Pointer dataBuffCap(Cosmos::CapArea::rootArea("")); //do not create new CapArea::Pointers except for original dataBuffCap and this one
  dataBuffCap->setAreaName("UTL.Databuff");
  Cosmos::ArrayOfInt pinUidKeys;    
  VERBOSE(dataBuffCap->getIarray("PinId.Uid", pinUidKeys, 0, 0));
  VERBOSE_CHECK_EQUAL(0, pinUidKeys.size()); //no real pinIds accessible from DataBufferSUT

  VERBOSE(dataBuffCap->setS("PinId.Name", "NonEmptyPinName"));
  CHECK_NEGATIVE(dataBuffCap->setS("NamedBuffer.Create", "NewBuff"), "ERROR (RuntimeError): UTL.Databuff.NamedBuffer.Create Invalid PinId\nCannot create new buffer without valid pin Id. Call getIarray with PinId.Uid for valid uids. Then setI with a valid uid.  Alternatively, setI using SiteId and PinId.Name where SiteId=0 and PinId.Name= represents a global buffer");
  VERBOSE(dataBuffCap->setI("PinId.SiteId", -1));
  CHECK_NEGATIVE(dataBuffCap->setS("NamedBuffer.Create", "NewBuff"), "ERROR (RuntimeError): UTL.Databuff.NamedBuffer.Create Invalid PinId\nCannot create new buffer without valid pin Id. Call getIarray with PinId.Uid for valid uids. Then setI with a valid uid.  Alternatively, setI using SiteId and PinId.Name where SiteId=0 and PinId.Name= represents a global buffer");

  subTestHeader("UTL.Databuff.NamedBuffer - Create new global buffer");
  VERBOSE(dataBuffCap->setI("PinId.SiteId", 0));
  VERBOSE(dataBuffCap->setS("PinId.Name", ""));
  dataBuffCap->setS("NamedBuffer.DataType", "DOUBLE_DATA");
  dataBuffCap->setS("NamedBuffer.Create", "TestBuffDblGlobal");
  Cosmos::CapArea::Pointer dataLinkCap(dataBuffCap->getArea("NamedBuffer.DataLink"));
  
  double arrDbl[] = {1.1, 2.2, 3.3};
  Cosmos::ArrayOfDouble arrDblExp(arrDbl, sizeof(arrDbl)/sizeof(arrDbl[0]), false);
  dataLinkCap->setDarray("Data", 0, arrDblExp);
  Cosmos::ArrayOfDouble arrDblResult;
  dataLinkCap->getDarray("Data", arrDblResult, 0, 0);
  VERBOSE_CHECK_EQUAL(arrDblExp.size(), arrDblResult.size());
  for (int idx(0), len(arrDblExp.size()); idx < len; ++idx) {
    VERBOSE_CHECK(checkClose(arrDblExp[idx], arrDblResult[idx], 0.0));
  }
  int utlId;
  dataBuffCap->getI("PinId.UtlId", utlId);
  VERBOSE_CHECK_EQUAL(-1, utlId);

  int arrInt32[] = {1, -2, 3, -4};
  Cosmos::ArrayOfInt arrInt32Exp(arrInt32, 4, false);

  short arrInt16[] = {0x4321, 0x4567, 0x0892, 0x0923, 0x1234};
  Cosmos::ArrayOfInt arrInt16Exp(3); //two I16 packed in each int32. odd number rounds up
  std::memcpy(arrInt16Exp.getBuffer(), arrInt16, sizeof(arrInt16));

  char arrInt8[] = {0x43, 0x45, 0x38, 0x09, 0x48};
  Cosmos::ArrayOfOctet arrInt8Exp(5);
  std::memcpy(arrInt8Exp.getBuffer(), arrInt8, sizeof(arrInt8)/sizeof(arrInt8[0]));

  long long arrInt64[] = {0x3210012322222222, 0x3333333300044455};
  Cosmos::ArrayOfLongLong arrInt64Exp(arrInt64, sizeof(arrInt64)/sizeof(arrInt64[0]), false);

  unsigned int arrU32[] = {0, 2, 4, 6, 8};
  Cosmos::ArrayOfInt arrU32Exp(sizeof(arrU32)/sizeof(arrU32[0]));
  std::memcpy(arrU32Exp.getBuffer(), arrU32, sizeof(arrU32));

  unsigned short arrU16[] = {0x1234, 0x4321, 0x2222, 0x3333, 0x2323};
  Cosmos::ArrayOfInt arrU16Exp(3);
  std::memcpy(arrU16Exp.getBuffer(), arrU16, sizeof(arrU16));

  unsigned char arrU8[] = {0x11, 0x22, 0x33, 0x09, 0x48};
  Cosmos::ArrayOfOctet arrU8Exp(5);
  std::memcpy(arrU8Exp.getBuffer(), arrU8, sizeof(arrU8)/sizeof(arrU8[0]));

  unsigned long long arrU64[] = {0x9210012322222222, 0x8833333300044455, 0x7737333300044999};
  Cosmos::ArrayOfLongLong arrU64Exp(3);
  std::memcpy(arrU64Exp.getBuffer(), arrU64, sizeof(arrU64));

  subTestHeader("CAP Area Create Buffers of All Data Types");
  std::vector<NamedBufferCAPTest> tests = {
  //     dataType (string),           dataType (enum),                                   title,             bufName,  data
    {      "DOUBLE_DATA",      DataType::DblData,        "NamedBuffer type DOUBLE_DATA global", "TestBuffDblGlobal", arrDblExp},
    {      "INT_32_DATA",      DataType::I32Data,        "NamedBuffer type INT_32_DATA global", "TestBuffI32Global", Cosmos::ArrayOfDouble(), arrInt32Exp},
    {      "INT_16_DATA",      DataType::I16Data,        "NamedBuffer type INT_16_DATA global", "TestBuffI16Global", Cosmos::ArrayOfDouble(), arrInt16Exp},
    {       "INT_8_DATA",       DataType::I8Data,         "NamedBuffer type INT_8_DATA global",  "TestBuffI8Global", Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrInt8Exp},
    {      "INT_64_DATA",      DataType::I64Data,        "NamedBuffer type INT_64_DATA global", "TestBuffI64Global", Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrInt64Exp},
    { "UNSIGNED_32_DATA",      DataType::U32Data,   "NamedBuffer type UNSIGNED_32_DATA global", "TestBuffU32Global", Cosmos::ArrayOfDouble(), arrU32Exp},
    { "UNSIGNED_16_DATA",      DataType::U16Data,   "NamedBuffer type UNSIGNED_16_DATA global", "TestBuffU16Global", Cosmos::ArrayOfDouble(), arrU16Exp},
    {  "UNSIGNED_8_DATA",       DataType::U8Data,    "NamedBuffer type UNSIGNED_8_DATA global",  "TestBuffU8Global", Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), arrU8Exp},
    { "UNSIGNED_64_DATA",      DataType::U64Data,   "NamedBuffer type UNSIGNED_64_DATA global", "TestBuffU64Global", Cosmos::ArrayOfDouble(), Cosmos::ArrayOfInt(), Cosmos::ArrayOfOctet(), arrU64Exp},
  
  };

  int idx(0), len(tests.size());
  for (auto const &test : tests) {
    if (verboseLevel() >= 3)
      std::cout << "Subtest " << (++idx) << " of " << len << ":  " << test.title << std::endl;
    
    dataBuffCap->setS("NamedBuffer.DataType", test.dataType);
    dataBuffCap->setS("PinId.Name", "");
    dataBuffCap->setI("PinId.SiteId", 0);
    dataBuffCap->setS("NamedBuffer.Create", test.bufName);

    for (int ddx(0), len(allDataTypes.size()); ddx < len; ++ddx) {
      DataType dataType(allDataTypes[ddx]);
      dataBuffCap->setS("NamedBuffer.DataType", allDataTypeStrings[ddx]);
      dataBuffCap->setS("PinId.Name", "");
      dataBuffCap->setI("PinId.SiteId", 0);
      if (dataType == DataType::NonData) {
        dataBuffCap->setS("NamedBuffer.Create", test.bufName); //should do nothing
      }
      else if (primitiveType(dataType) != primitiveType(test.dtype)) {
        CHECK_NEGATIVE(dataBuffCap->setS("NamedBuffer.Create", test.bufName), "ERROR (ValueSyntax): setDataType(): NamedBuffer DataType already set.\nCannot set DataType "+ allDataTypeStrings[ddx] +" for Namedbuffer \""+test.bufName+"\" because it was already set to "+test.dataType);
      }
    }
    dataLinkCap = dataBuffCap->getArea("NamedBuffer.DataLink");
    switch (test.dtype) {
    default: break; 
    case DataType::U32Data:
    case DataType::U16Data:
    case DataType::I16Data:
    case DataType::I32Data: {
      dataLinkCap->setIarray("Data", 0, test.intData);
      Cosmos::ArrayOfInt arrIntResult;
      dataLinkCap->getIarray("Data", arrIntResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.intData.size(), arrIntResult.size());
      for (int idx(0), len(arrIntResult.size()); idx < len; ++idx) {
          VERBOSE_CHECK_EQUAL(test.intData[idx], arrIntResult[idx]);
      }
      break;
    }
    case DataType::U8Data:
    case DataType::I8Data: {
      dataLinkCap->setOarray("Data", 0, test.octetData);
      Cosmos::ArrayOfOctet arrOctetResult;
      dataLinkCap->getOarray("Data", arrOctetResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.octetData.size(), arrOctetResult.size());
      for (int idx(0), len(arrOctetResult.size()); idx < len; ++idx) {
          VERBOSE_CHECK_EQUAL(test.octetData[idx], arrOctetResult[idx]);
      }
      break;
    }
    case DataType::U64Data :
    case DataType::I64Data: {
      dataLinkCap->setLLarray("Data", 0, test.llData);
      Cosmos::ArrayOfLongLong arrLLResult;
      dataLinkCap->getLLarray("Data", arrLLResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.llData.size(), arrLLResult.size());
      for (int idx(0), len(arrLLResult.size()); idx < len; ++idx) {
        VERBOSE_CHECK_EQUAL(test.llData[idx], arrLLResult[idx]);
      }
      break;
    }
    case DataType::DblData: {
      dataLinkCap->setDarray("Data", 0, test.dblData);
      Cosmos::ArrayOfDouble arrDblResult;
      dataLinkCap->getDarray("Data", arrDblResult, 0, 0);
      VERBOSE_CHECK_EQUAL(test.dblData.size(), arrDblResult.size());
      for (int idx(0), len(arrDblResult.size()); idx < len; ++idx) {
        VERBOSE_CHECK(checkClose(test.dblData[idx], arrDblResult[idx], 0.0));
      }
      break;
    }
    }
  } //end loop capdatatest
  
}

//This is a simple test case to show how to use the CAP area at the GUI.
//Creating new buffers using pinName cannot be tested here. See TestReddragon2SitesLibEUT.cpp in TEST(RFDataBuffCapArea) and TEST(RFDataBuffCAPAreaGUIUsage) for examples
TEST(TestCAPGuiUsage)
{
  PrintTestName(IsTestCAPGuiUsage);

  Cosmos::CapArea::Pointer dataBuffCap(Cosmos::CapArea::rootArea("")); //do not create new CapArea::Pointers except for original dataBuffCap and this one
  dataBuffCap->setAreaName("UTL.Databuff");

  Cosmos::ArrayOfString bufNamesAll;
  dataBuffCap->getSarray("AllBuffers", bufNamesAll, 0, 0);
  Cosmos::ArrayOfString bufNames;
  dataBuffCap->getSarray("ActiveBuffers", bufNames, 0, 0);
  std::cout << "ActiveBuffers," << bufNames.size() << ", AllBuffers," << bufNamesAll.size() << std::endl;
  for (int idx(0), len(bufNames.size()); idx < len; ++idx) { //looping through BufNames TypedBuff1 to TypedBuff9 is the same as order in setArraySize test
    std::string name;
    std::string dataType;
    int namedBuffUid;
    int namedBuffUsageId;
    dataBuffCap->cacheS("NamedBuffer.Name", bufNames[idx]); //select buffer as first item in this transaction
    int dataTypeReqId (dataBuffCap->requestS("NamedBuffer.DataType"));
    int uidReqId (dataBuffCap->requestI("NamedBuffer.Uid"));
    int usageIdReqId (dataBuffCap->requestI("NamedBuffer.UsageId"));
    int uidKeysReqId (dataBuffCap->requestIarray("NamedBuffer.DataLink", 0, 0));
    int attrKeysReqId (dataBuffCap->requestSarray("NamedBuffer.AttributeKey", 0, 0));
    Cosmos::ArrayOfInt allUidKeys;
    Cosmos::ArrayOfString allAttrKeys;
    //The first retrieve will trigger all prior cache and request operations in one transaction with the server
    dataBuffCap->retrieveS(dataTypeReqId, dataType); //This is where we retrieve the dataType name
    dataBuffCap->retrieveI(uidReqId, namedBuffUid); //This is where we retrieve the uid value
    dataBuffCap->retrieveI(usageIdReqId, namedBuffUsageId); //This is where we retrieve the usageId value
    dataBuffCap->retrieveIarray(uidKeysReqId, allUidKeys);
    dataBuffCap->retrieveSarray(attrKeysReqId, allAttrKeys);
    std::cout << "  NamedBuffer: bufName," << bufNames[idx] << ", uid," << namedBuffUid << ", usageId," << namedBuffUsageId << ", dataType," << dataType << ", numPins," << allUidKeys.size() << std::endl;
    std::cout << "  attributes attrKey,attrVal : "; 
    for (int adx(0), len(allAttrKeys.size()); adx < len; ++adx) {
        if (adx) std::cout << ", "; //don't print first time
        dataBuffCap->cacheS("NamedBuffer.AttributeKey", allAttrKeys[adx]);
        int attrValId(dataBuffCap->requestS("NamedBuffer.AttributeValue"));
        std::string attrVal;
        dataBuffCap->retrieveS(attrValId, attrVal);
        std::cout << allAttrKeys[adx] << "," << attrVal;
    }
    std::cout << std::endl;
    for (int udx(0), len(allUidKeys.size()); udx < len; ++udx) {
      dataBuffCap->cacheI("NamedBuffer.DataLink", allUidKeys[udx]);
      Cosmos::CapArea::Pointer dataLinkCap(dataBuffCap->getArea("NamedBuffer.DataLink")); //This performs a single transaction with the server sending the cache key and returning the DataLink
      int uidReqId (dataLinkCap->requestI("Uid"));
      int usageIdReqId (dataLinkCap->requestI("UsageId"));
      int dataTypeReqId (dataLinkCap->requestS("DataType"));
      int testGroupReqId(dataLinkCap->requestLL("TestGroup"));
      int availSizeReqId(dataLinkCap->requestLL("AvailableSize"));
      int arraySizeReqId(dataLinkCap->requestLL("ArraySize"));
      int numSlicesReqId(dataLinkCap->requestI("NumSlices"));
      int sliceSizeReqId(dataLinkCap->requestLL("SliceSize"));
      int dataCompleteReqId(dataLinkCap->requestB("DataComplete"));
      std::string dataType;
      int uid, usageId, siteId, numSlices;
      long long testGroup, availSize, arraySize, sliceSize; 
      bool isDataComplete;
      dataLinkCap->retrieveI(uidReqId, uid);
      dataLinkCap->retrieveI(usageIdReqId, usageId);
      dataLinkCap->retrieveS(dataTypeReqId, dataType);
      dataLinkCap->retrieveLL(testGroupReqId, testGroup);
      dataLinkCap->retrieveLL(availSizeReqId, availSize);
      dataLinkCap->retrieveLL(arraySizeReqId, arraySize);
      dataLinkCap->retrieveLL(sliceSizeReqId, sliceSize);
      dataLinkCap->retrieveI(numSlicesReqId, numSlices);
      dataLinkCap->retrieveB(dataCompleteReqId, isDataComplete);
      std::cout << "    DataLink: uid," << uid << ", usageId," << usageId << ", dataType," << dataType
                << ", availSize," << availSize << ", arraySize," << arraySize << ", sliceSize," << sliceSize << ", numSlices," << numSlices
                << ", isDataComplete," << isDataComplete<< ", testGroup," << testGroup << std::endl;
    }
  }
  //Method 1: Get pinUidKeys and set pin uid which uniquely represents pinName and site
  Cosmos::ArrayOfInt pinUidKeys;
  dataBuffCap->getIarray("PinId.Uid", pinUidKeys, 0, 0);
  std::cout << "pinUidKeys.size(), " << pinUidKeys.size() << std::endl;
  for (int udx(0), len(pinUidKeys.size()); udx < len; ++udx) {
    dataBuffCap->cacheI("PinId.Uid", pinUidKeys[udx]);
    int uidReqId (dataBuffCap->requestI("PinId.Uid"));
    int isValidReqId(dataBuffCap->requestB("PinId.Valid"));
    int pinIdNameReqId (dataBuffCap->requestS("PinId.Name"));
    int pinIdSiteReqId (dataBuffCap->requestI("PinId.SiteId"));
    int pinIdUtlReqId (dataBuffCap->requestI("PinId.UtlId"));
    std::string pinName;
    int uid, usageId, siteId, utlId, numSlices;
    bool isValid;
    dataBuffCap->retrieveS(pinIdNameReqId, pinName);
    dataBuffCap->retrieveI(uidReqId, uid);
    dataBuffCap->retrieveB(isValidReqId, isValid);
    dataBuffCap->retrieveI(pinIdSiteReqId, siteId);
    dataBuffCap->retrieveI(pinIdUtlReqId, utlId);
    std::cout << "PinId: pinName," << pinName << ", uid," << uid << ", siteId," << siteId << ", utlId," << utlId << ", isValid," << isValid;
  }

  //Method 2: Get pinNames, set name, and get sites for that name
  Cosmos::ArrayOfString pinNames;
  dataBuffCap->getSarray("PinId.Name", pinNames, 0, 0);
  for (int pdx(0), len(pinNames.size()); pdx < len; ++pdx) {
      dataBuffCap->cacheS("PinId.Name", pinNames[pdx]);
      int pinIdNameReqId (dataBuffCap->requestS("PinId.Name"));
      std::string pinName;
      dataBuffCap->retrieveS(pinIdNameReqId, pinName);
      VERBOSE(dataBuffCap->getS("PinId.Name", pinName));
      Cosmos::ArrayOfInt sites;
      VERBOSE(dataBuffCap->getIarray("PinId.SiteId", sites, 0, 0));
      for (int sdx(0), len(sites.size()); sdx < len; ++sdx) {
          VERBOSE(dataBuffCap->cacheI("PinId.SiteId", sites[sdx]));
          int pinIdSiteReqId (dataBuffCap->requestI("PinId.SiteId"));
          int isValidReqId(dataBuffCap->requestB("PinId.Valid"));
          int uidReqId (dataBuffCap->requestI("PinId.Uid"));
          int pinIdUtlReqId (dataBuffCap->requestI("PinId.UtlId"));
          int uid, siteId, utlId;
          bool isValid;
          dataBuffCap->retrieveI(pinIdSiteReqId, siteId);
          dataBuffCap->retrieveB(isValidReqId, isValid);
          dataBuffCap->retrieveI(uidReqId, uid);
          dataBuffCap->retrieveI(pinIdUtlReqId, utlId);
          std::cout << "PinId: pinName," << pinName << ", uid," << uid << ", siteId," << siteId << ", utlId," << utlId << ", isValid," << isValid;
      }
  }
  
}

//This test must go last for cleanup of TypedBuff* used above
TEST(TestCleanup)
{
  PrintTestName(IsTestCleanup);

  // buffs in typedBuffExps were created in TestDataBufferBufferHandle, now releasing them
  DataBuffer &dataBuffer(DataBuffer::get());
  for (auto const &typedBuffExp : typedBuffExps)
    VERBOSE(dataBuffer.releaseStorage(typedBuffExp.buffName.c_str()));

  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
  cap->setS("UTL.Databuff.MemPool.Display", "");
}

SIMPLE_RUN_ALL();
