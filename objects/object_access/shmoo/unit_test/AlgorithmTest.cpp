////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sys/stat.h>
#include <iostream>
#include "unit_test/LtxSutMacros.h"
#include "symtab.hxx"
#include "UTL_ShmooAlgorithm.h"
#include "UnisonInclude.h"
#include "UnisonRelease.h"

// all search algorithm tests are repeated for serial search algorithms

using namespace UTL;

namespace {
  ShmooData &setupShmooData(Shmoo &shmoo)
  {
    ShmooData &data = const_cast<ShmooData &>(shmoo.GetData());
    data.Setup(shmoo);
    return data;
  }

  ShmooData &setupAlgorithmAndShmooData(ShmooAlgorithm *algorithm,
                                        const char     *shmooName,
                                        int             transition,
                                        int             maxX = -1,
                                        bool            passFirst = true)
  {
    Shmoo      shmoo = Shmoo::Find(shmooName);
    ShmooData &data  = setupShmooData(shmoo);
    algorithm->Setup(shmoo, data);

    if (maxX < 0) maxX = data.GetMaxAxisCoordinate(0);
    int maxY = data.GetMaxAxisCoordinate(1);
    int maxZ = data.GetMaxAxisCoordinate(2);

    TM_RESULT passToFail[2] = { TM_PASS, TM_FAIL };
    TM_RESULT failToPass[2] = { TM_FAIL, TM_PASS };
    TM_RESULT *res = (passFirst ? passToFail : failToPass);

    for (int z = 0; z <= maxZ; ++z) {
      if (maxZ > 0)
        data.SetAxisCoordinate(2, z);

      for (int y = 0; y <= maxY; ++y) {
        if (maxY > 0)
          data.SetAxisCoordinate(1, y);

        for (int x = 0; x <= maxX; ++x) {
          data.SetAxisCoordinate(0, x);
          data.SetValue(0, TMResultM(x <= transition ? res[0] : res[1]));
        }
      }
    }

    return data;
  }

  ShmooData &setupMultiSiteSearch(UnsignedM      &transition,
                                  ShmooAlgorithm *algorithm,
                                  const char     *name,
                                  int             transSite4 = 30)
  {
    transition[SITE_1] = 2;
    transition[SITE_2] = 3;
    transition[SITE_3] = 4;
    transition[SITE_4] = transSite4;

    // setup Algorithm & ShmooData (fail to pass)
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, name,
                                                 transition[SITE_1], -1, false);

    int maxY = data.GetMaxAxisCoordinate(1);
    int maxZ = data.GetMaxAxisCoordinate(2);
    for (int z = 0; z <= maxZ; ++z) {
      if (maxZ > 0)
        data.SetAxisCoordinate(2, z);

      for (int y = 0; y <= maxY; ++y) {
        if (maxY > 0)
          data.SetAxisCoordinate(1, y);

        // overwrite ShmooData to have different transition per site

        TMResultM res = TM_FAIL;
        data.SetAxisCoordinate(0, transition[SITE_1]);
        res[SITE_1] = TM_PASS; data.SetValue(0, res);
        data.SetAxisCoordinate(0, transition[SITE_2]);
        res[SITE_2] = TM_PASS; data.SetValue(0, res);
        data.SetAxisCoordinate(0, transition[SITE_3]);
        res[SITE_3] = TM_PASS; data.SetValue(0, res);

        for (int x = transition[SITE_3] + 1; x < transSite4; ++x) {
          data.SetAxisCoordinate(0, x);
          data.SetValue(0, res);
        }
      }
    }

    return data;
  }

  ShmooData &setupSomeTransition(int transition, ShmooAlgorithm *algorithm, const char *name)
  {
    // setup Algorithm & ShmooData
    Shmoo      shmoo = Shmoo::Find(name);
    ShmooData &data  = setupShmooData(shmoo);
    algorithm->Setup(shmoo, data);

    // build ShmooData to have no transition on site 1 & 3
    for (int x = 0; x < 6; ++x) {
      data.SetAxisCoordinate(0, x);
      TMResultM res = TM_PASS;
      if (x > transition) {
        res[SITE_2] = TM_FAIL;
        res[SITE_4] = TM_FAIL;
      }
      data.SetValue(0, res);
    }

    return data;
  }

  void printCoord(std::ostringstream &strm, UnsignedM &coord, int cnt = -1)
  {
    if (cnt >= 0) {
      strm.width(2);
      strm << std::right << cnt << ": ";
    }

    strm.width(16);
    strm << std::left << coord.GetText() << UTL::ActiveSites;
  }
}

//-----------------------------------------------------------------------------
TEST(Scan)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SCAN");
  CHECK(algorithm);
  CHECK_EQUAL("SCAN", algorithm->GetName());
  CHECK_EQUAL(0,      algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,      algorithm->GetNumberOfSupportedAxes());

  { // 1D Scan
    Shmoo      shmoo = Shmoo::Find("Shmoo1");
    ShmooData &data  = setupShmooData(shmoo);
    algorithm->Setup(shmoo, data);

    int numX = data.GetMaxAxisCoordinate(0) + 1;
    int cnt  = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,   algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,   algorithm->GetCoordinate(2));
    }
    CHECK_EQUAL(numX, cnt);
  }

  { // 2D Scan
    Shmoo      shmoo = Shmoo::Find("Shmoo2");
    ShmooData &data  = setupShmooData(shmoo);
    algorithm->Setup(shmoo, data);

    int numX = data.GetMaxAxisCoordinate(0) + 1;
    int numY = data.GetMaxAxisCoordinate(1) + 1;
    int cnt  = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(cnt % numX, algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX, algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,          algorithm->GetCoordinate(2));
    }
    CHECK_EQUAL(numX * numY, cnt);
  }

  { // 3D Scan
    Shmoo      shmoo = Shmoo::Find("Shmoo3");
    ShmooData &data  = setupShmooData(shmoo);
    algorithm->Setup(shmoo, data);

    int numX  = data.GetMaxAxisCoordinate(0) + 1;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numZ  = data.GetMaxAxisCoordinate(2) + 1;
    int numXY = numX * numY;
    int cnt   = 0;

    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      UnsignedM x = algorithm->GetCoordinate(0);
      UnsignedM y = algorithm->GetCoordinate(1);
      UnsignedM z = algorithm->GetCoordinate(2);

      CHECK_EQUAL(cnt % numX,          x);
      CHECK_EQUAL((cnt / numX) % numY, y);
      CHECK_EQUAL(cnt / numXY,         z);
      CHECK_EQUAL(SV_SCALAR_S,         x.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,         y.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,         z.GetDataConfig());
    }
    CHECK_EQUAL(numXY * numZ, cnt);
  }
}

//-----------------------------------------------------------------------------
TEST(LinearSearch)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINEAR_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("LINEAR_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,               algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,               algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from pass to fail & transition is the last pass
  int transition = 5;
  int numX       = transition + 2; // till find fail

  { /// 1D Linear
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition, transition);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,   algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,   algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,       cnt);
    CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D Linear
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition, transition);

    int cnt  = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(cnt % numX, algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX, algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,          algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D Linear
    // setup Algorithm & ShmooData for testing
    int transition = 5; // last pass
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition, transition);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      UnsignedM x = algorithm->GetCoordinate(0);
      UnsignedM y = algorithm->GetCoordinate(1);
      UnsignedM z = algorithm->GetCoordinate(2);

      CHECK_EQUAL(cnt % numX,          x);
      CHECK_EQUAL((cnt / numX) % numY, y);
      CHECK_EQUAL(cnt / numXY,         z);
      CHECK_EQUAL(SV_SCALAR_S,         x.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,         y.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,         z.GetDataConfig());
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(BinarySearch)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("BINARY_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("BINARY_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,               algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,               algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from pass to fail & transition is the last pass
  int      transition = 5;
  int      numX       = 7;
  unsigned expected[] = { 0, 30, 15, 7, 3, 5, 6 };

  { /// 1D Binary
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt], algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,       cnt);
    CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D Binary
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX,           algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,                    algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D Binary
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      UnsignedM x = algorithm->GetCoordinate(0);
      UnsignedM y = algorithm->GetCoordinate(1);
      UnsignedM z = algorithm->GetCoordinate(2);

      CHECK_EQUAL(expected[cnt % numX], x);
      CHECK_EQUAL((cnt / numX) % numY,  y);
      CHECK_EQUAL(cnt / numXY,          z);
      CHECK_EQUAL(SV_SCALAR_S,          x.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,          y.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,          z.GetDataConfig());
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(BinLinSearch)
{
  // increase axis # of steps
  Axis("Axis1").SetNumberOfSteps(50);

  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("BINLIN_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("BINLIN_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,               algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,               algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from fail to pass & transition is the last fail
  int transition = 47;
  int firstPass  = transition + 1;

  // do binary search using the end condition of (numSteps / 20) and found 46
  // as the last point i.e. the last with same test result as the 1st point
  // then do linear search from 43 which is (46 - 3)
  int      numX       = 13;
  unsigned expected[] = { 0, 50, 25, 37, 43, 46, 48,   43, 44, 45, 46, 47, 48 };

  { /// 1D BinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt], algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,      cnt);
    CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D BinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX,           algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,                    algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D BinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition, -1, false);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      UnsignedM x = algorithm->GetCoordinate(0);
      UnsignedM y = algorithm->GetCoordinate(1);
      UnsignedM z = algorithm->GetCoordinate(2);

      CHECK_EQUAL(expected[cnt % numX], x);
      CHECK_EQUAL((cnt / numX) % numY,  y);
      CHECK_EQUAL(cnt / numXY,          z);
      CHECK_EQUAL(SV_SCALAR_S,          x.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,          y.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,          z.GetDataConfig());
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(LinLinSearch)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINLIN_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("LINLIN_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,               algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,               algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from fail to pass & transition is the last fail
  int transition = 5;
  int firstPass  = transition + 1;

  // do linear search using the step size of (numSteps / 20) and found 5
  // as the last point i.e. the last with same test result as the 1st point
  // then do linear search from 2 which is (5 - 3)
  int      numX       = 9;
  unsigned expected[] = { 0, 2, 5, 7,   2, 3, 4, 5, 6 };

  { /// 1D LinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt], algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,      cnt);
    CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D LinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX,           algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,                    algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D LinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition, -1, false);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      UnsignedM x = algorithm->GetCoordinate(0);
      UnsignedM y = algorithm->GetCoordinate(1);
      UnsignedM z = algorithm->GetCoordinate(2);

      CHECK_EQUAL(expected[cnt % numX], x);
      CHECK_EQUAL((cnt / numX) % numY,  y);
      CHECK_EQUAL(cnt / numXY,          z);
      CHECK_EQUAL(SV_SCALAR_S,          x.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,          y.GetDataConfig());
      CHECK_EQUAL(SV_SCALAR_S,          z.GetDataConfig());
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(MultiSiteLinear)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINEAR_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData
  Shmoo      shmoo = Shmoo::Find("Shmoo1");
  ShmooData &data  = setupShmooData(shmoo);
  algorithm->Setup(shmoo, data);

  // build ShmooData to have different transition per site
  TMResultM res        = TM_FAIL;
  int       transition = 2;
  int       numX       = 6;
  for (int x = 0; x < numX; ++x) {
    data.SetAxisCoordinate(0, x);
    if (x >= transition)
      res[SITE((int)SITE_1 + x - transition)] = TM_PASS;
    data.SetValue(0, res);
  }

  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM x = algorithm->GetCoordinate(0);
    switch (cnt) {
      case  3: CHECK_EQUAL("2, 3, 3, 3", x.GetText()); break;
      case  4: CHECK_EQUAL("2, 3, 4, 4", x.GetText()); break;
      case  5: CHECK_EQUAL("2, 3, 4, 5", x.GetText()); break;
      default: CHECK_EQUAL(cnt,          x);
               CHECK_EQUAL(SV_SCALAR_S,  x.GetDataConfig()); break;
    }
  }

  CHECK_EQUAL(numX,           cnt);
  CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition,     data.GetTransitionCoordinate(0, UTL::SITE_1));
  CHECK_EQUAL(transition + 1, data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition + 2, data.GetTransitionCoordinate(0, UTL::SITE_3));
  CHECK_EQUAL(transition + 3, data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(MultiSiteBinary)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("BINARY_SEARCH");
  CHECK(algorithm);

  // setup ShmooData to have different transition per site
  UnsignedM transition;
  ShmooData &data = setupMultiSiteSearch(transition, algorithm, "Shmoo1");

  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM x = algorithm->GetCoordinate(0);
    switch (cnt) {
      case 0: CHECK_EQUAL("0, 0, 0, 0",     x.GetText()); break;
      case 1: CHECK_EQUAL("50, 50, 50, 50", x.GetText()); break;
      case 2: CHECK_EQUAL("25, 25, 25, 25", x.GetText()); break;
      case 3: CHECK_EQUAL("12, 12, 12, 37", x.GetText()); break;
      case 4: CHECK_EQUAL("6, 6, 6, 31",    x.GetText()); break;
      case 5: CHECK_EQUAL("3, 3, 3, 28",    x.GetText()); break;
      case 6: CHECK_EQUAL("1, 1, 4, 29",    x.GetText()); break;
      case 7: CHECK_EQUAL("2, 2, 3, 30",    x.GetText()); break;
    }
    CHECK_EQUAL((cnt < 3 ? SV_SCALAR_S : SV_SCALAR_M), x.GetDataConfig());
  }

  CHECK_EQUAL(8,                  cnt);
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition[SITE_1], data.GetTransitionCoordinate(0, UTL::SITE_1));
  CHECK_EQUAL(transition[SITE_2], data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition[SITE_3], data.GetTransitionCoordinate(0, UTL::SITE_3));
  CHECK_EQUAL(transition[SITE_4], data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(MultiSiteBinLin)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("BINLIN_SEARCH");
  CHECK(algorithm);

  // setup ShmooData to have different transition per site
  UnsignedM transition;
  ShmooData &data = setupMultiSiteSearch(transition, algorithm, "Shmoo1");

  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    switch (cnt) {
      // binary
      case 0:  CHECK_EQUAL("0, 0, 0, 0",     algorithm->GetCoordinate(0).GetText()); break;
      case 1:  CHECK_EQUAL("50, 50, 50, 50", algorithm->GetCoordinate(0).GetText()); break;
      case 2:  CHECK_EQUAL("25, 25, 25, 25", algorithm->GetCoordinate(0).GetText()); break;
      case 3:  CHECK_EQUAL("12, 12, 12, 37", algorithm->GetCoordinate(0).GetText()); break;
      case 4:  CHECK_EQUAL("6, 6, 6, 31",    algorithm->GetCoordinate(0).GetText()); break;
      case 5:  CHECK_EQUAL("3, 3, 3, 28",    algorithm->GetCoordinate(0).GetText()); break;
      case 6:  CHECK_EQUAL("1, 1, 4, 29",    algorithm->GetCoordinate(0).GetText()); break;

      // linear
      case 7:  CHECK_EQUAL("0, 0, 0, 26",    algorithm->GetCoordinate(0).GetText()); break;
      case 8:  CHECK_EQUAL("1, 1, 1, 27",    algorithm->GetCoordinate(0).GetText()); break;
      case 9:  CHECK_EQUAL("2, 2, 2, 28",    algorithm->GetCoordinate(0).GetText()); break;
      case 10: CHECK_EQUAL("2, 3, 3, 29",    algorithm->GetCoordinate(0).GetText()); break;
      case 11: CHECK_EQUAL("2, 3, 4, 30",    algorithm->GetCoordinate(0).GetText()); break;
    }

  CHECK_EQUAL(12,                 cnt);
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition[SITE_1], data.GetTransitionCoordinate(0, UTL::SITE_1));
  CHECK_EQUAL(transition[SITE_2], data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition[SITE_3], data.GetTransitionCoordinate(0, UTL::SITE_3));
  CHECK_EQUAL(transition[SITE_4], data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(MultiSiteLinLin)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINLIN_SEARCH");
  CHECK(algorithm);

  // setup ShmooData to have different transition per site
  UnsignedM transition;
  ShmooData &data = setupMultiSiteSearch(transition, algorithm, "Shmoo1", 9);

  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    switch (cnt) {
      // linear step size 2
      case 0:  CHECK_EQUAL("0, 0, 0, 0",  algorithm->GetCoordinate(0).GetText()); break;
      case 1:  CHECK_EQUAL("2, 2, 2, 2",  algorithm->GetCoordinate(0).GetText()); break;
      case 2:  CHECK_EQUAL("2, 5, 5, 5",  algorithm->GetCoordinate(0).GetText()); break;
      case 3:  CHECK_EQUAL("2, 5, 5, 7",  algorithm->GetCoordinate(0).GetText()); break;
      case 4:  CHECK_EQUAL("2, 5, 5, 10", algorithm->GetCoordinate(0).GetText()); break;

      // linear step size 1
      case 5:  CHECK_EQUAL("0, 0, 0, 4", algorithm->GetCoordinate(0).GetText()); break;
      case 6:  CHECK_EQUAL("1, 1, 1, 5", algorithm->GetCoordinate(0).GetText()); break;
      case 7:  CHECK_EQUAL("2, 2, 2, 6", algorithm->GetCoordinate(0).GetText()); break;
      case 8:  CHECK_EQUAL("2, 3, 3, 7", algorithm->GetCoordinate(0).GetText()); break;
      case 9:  CHECK_EQUAL("2, 3, 4, 8", algorithm->GetCoordinate(0).GetText()); break;
      case 10: CHECK_EQUAL("2, 3, 4, 9", algorithm->GetCoordinate(0).GetText()); break;
    }

  CHECK_EQUAL(11,                 cnt);
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition[SITE_1], data.GetTransitionCoordinate(0, UTL::SITE_1));
  CHECK_EQUAL(transition[SITE_2], data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition[SITE_3], data.GetTransitionCoordinate(0, UTL::SITE_3));
  CHECK_EQUAL(transition[SITE_4], data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(NoTransition)
{
  // setup ShmooData with no transition
  Shmoo      shmoo = Shmoo::Find("Shmoo1");
  ShmooData &data  = setupShmooData(shmoo);
  int        max  = data.GetMaxAxisCoordinate(0);
  for (int x = 0; x <= max; ++x) {
    data.SetAxisCoordinate(0, x);
    data.SetValue(0, TMResultM(TM_FAIL));
  }

  // Linear no transition
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINEAR_SEARCH");
  algorithm->Setup(shmoo, data);
  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
  CHECK_EQUAL(max + 1, cnt);
  CHECK_EQUAL(0,       data.GetNumberOfTransitions(UTL::SITE_1));

  // Binary no transition (due to same first & last point results)
  algorithm = ShmooAlgorithmManager::GetAlgorithm("BINARY_SEARCH");
  algorithm->Setup(shmoo, data);
  for (cnt = 0, algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    if (cnt == 0) CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
    else          CHECK_EQUAL(max, algorithm->GetCoordinate(0));
  }
  CHECK_EQUAL(2, cnt);
  CHECK_EQUAL(0, data.GetNumberOfTransitions(UTL::SITE_1));

  // BinLin no transition (due to same first & last point results)
  algorithm = ShmooAlgorithmManager::GetAlgorithm("BINLIN_SEARCH");
  algorithm->Setup(shmoo, data);
  for (cnt = 0, algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    if (cnt == 0) CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
    else          CHECK_EQUAL(max, algorithm->GetCoordinate(0));
  }
  CHECK_EQUAL(2, cnt);
  CHECK_EQUAL(0, data.GetNumberOfTransitions(UTL::SITE_1));

  // LinLin no transition
  algorithm = ShmooAlgorithmManager::GetAlgorithm("LINLIN_SEARCH");
  algorithm->Setup(shmoo, data);
  float delta = max / 20.0;
  for (cnt = 0, algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    CHECK_EQUAL((unsigned)(cnt * delta), algorithm->GetCoordinate(0));
  CHECK_EQUAL(21, cnt);
  CHECK_EQUAL(0,  data.GetNumberOfTransitions(UTL::SITE_1));
}

//-----------------------------------------------------------------------------
TEST(SomeTransitionLinear)
{
  // reduce axis # of steps
  Axis("Axis1").SetNumberOfSteps(5);

  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINEAR_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");

  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    switch (cnt) {
      case 0: CHECK_EQUAL("0, 0, 0, 0", algorithm->GetCoordinate(0).GetText()); break;
      case 1: CHECK_EQUAL("1, 1, 1, 1", algorithm->GetCoordinate(0).GetText()); break;
      case 2: CHECK_EQUAL("2, 2, 2, 2", algorithm->GetCoordinate(0).GetText()); break;
      case 3: CHECK_EQUAL("3, 3, 3, 3", algorithm->GetCoordinate(0).GetText()); break;
      case 4: CHECK_EQUAL("4, 3, 4, 3", algorithm->GetCoordinate(0).GetText()); break;
      case 5: CHECK_EQUAL("5, 3, 5, 3", algorithm->GetCoordinate(0).GetText()); break;
    }

  CHECK_EQUAL(6,          cnt);
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(SomeTransitionBinary)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("BINARY_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");

  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    switch (cnt) {
      case 0: CHECK_EQUAL("0, 0, 0, 0", algorithm->GetCoordinate(0).GetText()); break;
      case 1: CHECK_EQUAL("5, 5, 5, 5", algorithm->GetCoordinate(0).GetText()); break;
      case 2: CHECK_EQUAL("5, 2, 5, 2", algorithm->GetCoordinate(0).GetText()); break;
      case 3: CHECK_EQUAL("5, 3, 5, 3", algorithm->GetCoordinate(0).GetText()); break;
    }

  CHECK_EQUAL(4,          cnt);
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(SomeTransitionBinLin)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("BINLIN_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");

  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    switch (cnt) {
      case 0: CHECK_EQUAL("0, 0, 0, 0", algorithm->GetCoordinate(0).GetText()); break;
      case 1: CHECK_EQUAL("5, 5, 5, 5", algorithm->GetCoordinate(0).GetText()); break;
      case 2: CHECK_EQUAL("5, 2, 5, 2", algorithm->GetCoordinate(0).GetText()); break;
      case 3: CHECK_EQUAL("5, 3, 5, 3", algorithm->GetCoordinate(0).GetText()); break;

      case 4: CHECK_EQUAL("5, 0, 5, 0", algorithm->GetCoordinate(0).GetText()); break;
      case 5: CHECK_EQUAL("5, 1, 5, 1", algorithm->GetCoordinate(0).GetText()); break;
      case 6: CHECK_EQUAL("5, 2, 5, 2", algorithm->GetCoordinate(0).GetText()); break;
      case 7: CHECK_EQUAL("5, 3, 5, 3", algorithm->GetCoordinate(0).GetText()); break;
    }

  CHECK_EQUAL(8,          cnt);
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(SomeTransitionLinLin)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINLIN_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");

  // only the 2nd stage is run because the delta of the 1st stage is less than 1
  // i.e. same as LINEAR
  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    switch (cnt) {
      case 0: CHECK_EQUAL("0, 0, 0, 0", algorithm->GetCoordinate(0).GetText()); break;
      case 1: CHECK_EQUAL("1, 1, 1, 1", algorithm->GetCoordinate(0).GetText()); break;
      case 2: CHECK_EQUAL("2, 2, 2, 2", algorithm->GetCoordinate(0).GetText()); break;
      case 3: CHECK_EQUAL("3, 3, 3, 3", algorithm->GetCoordinate(0).GetText()); break;
      case 4: CHECK_EQUAL("4, 3, 4, 3", algorithm->GetCoordinate(0).GetText()); break;
      case 5: CHECK_EQUAL("5, 3, 5, 3", algorithm->GetCoordinate(0).GetText()); break;
    }

  CHECK_EQUAL(6,          cnt);
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,          data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(SerialLinearSearch)
{
  // set back axis # of steps to the initial value
  Axis("Axis1").SetNumberOfSteps(30);

  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINEAR_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("SERIAL_LINEAR_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,                      algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,                      algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from pass to fail & transition is the last pass
  int transition = 5;
  int numX       = transition + 2; // till find fail

  { /// 1D Serial Linear
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition, transition);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,   algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,   algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,       cnt);
    CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D Serial Linear
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition, transition);

    int cnt  = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(cnt % numX, algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX, algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,          algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D Serial Linear
    // setup Algorithm & ShmooData for testing
    int transition = 5; // last pass
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition, transition);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(cnt % numX,          algorithm->GetCoordinate(0));
      CHECK_EQUAL((cnt / numX) % numY, algorithm->GetCoordinate(1));
      CHECK_EQUAL(cnt / numXY,         algorithm->GetCoordinate(2));
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(SerialBinarySearch)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINARY_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("SERIAL_BINARY_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,                      algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,                      algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from pass to fail & transition is the last pass
  int      transition = 5;
  int      numX       = 7;
  unsigned expected[] = { 0, 30, 15, 7, 3, 5, 6 };

  { /// 1D Serial Binary
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt], algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,       cnt);
    CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D Serial Binary
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX,           algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,                    algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D Serial Binary
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL((cnt / numX) % numY,  algorithm->GetCoordinate(1));
      CHECK_EQUAL(cnt / numXY,          algorithm->GetCoordinate(2));
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,          data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(transition, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(SerialBinLinSearch)
{
  // increase axis # of steps
  Axis("Axis1").SetNumberOfSteps(50);

  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINLIN_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("SERIAL_BINLIN_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,                      algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,                      algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from fail to pass & transition is the last fail
  int transition = 47;
  int firstPass  = transition + 1;

  // do binary search using the end condition of (numSteps / 20) and found 46
  // as the last point i.e. the last with same test result as the 1st point
  // then do linear search from 43 which is (46 - 3)
  int      numX       = 13;
  unsigned expected[] = { 0, 50, 25, 37, 43, 46, 48,   43, 44, 45, 46, 47, 48 };

  { /// 1D Serial BinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt], algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,      cnt);
    CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D Serial BinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX,           algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,                    algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D Serial BinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition, -1, false);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL((cnt / numX) % numY,  algorithm->GetCoordinate(1));
      CHECK_EQUAL(cnt / numXY,          algorithm->GetCoordinate(2));
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(SerialLinLinSearch)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINLIN_SEARCH");
  CHECK(algorithm);
  CHECK_EQUAL("SERIAL_LINLIN_SEARCH", algorithm->GetName());
  CHECK_EQUAL(1,                      algorithm->GetMaxSearchTransition());
  CHECK_EQUAL(3,                      algorithm->GetNumberOfSupportedAxes());

  // setup ShmooData to transit from fail to pass & transition is the last fail
  int transition = 5;
  int firstPass  = transition + 1;

  // do linear search using the step size of (numSteps / 20) and found 5
  // as the last point i.e. the last with same test result as the 1st point
  // then do linear search from 2 which is (5 - 3)
  int      numX       = 9;
  unsigned expected[] = { 0, 2, 5, 7,   2, 3, 4, 5, 6 };

  { /// 1D Serial LinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo1", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt], algorithm->GetCoordinate(0));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,             algorithm->GetCoordinate(2));
    }

    CHECK_EQUAL(numX,      cnt);
    CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1));
    CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1));
  }

  { /// 2D Serial LinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo2", transition, -1, false);

    int cnt = 0;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL(cnt / numX,           algorithm->GetCoordinate(1));
      CHECK_EQUAL(0,                    algorithm->GetCoordinate(2));
    }

    int numY = data.GetMaxAxisCoordinate(1) + 1;
    CHECK_EQUAL(numX * numY, cnt);
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y));
      CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y));
    }
  }

  { /// 3D Serial LinLin
    // setup Algorithm & ShmooData for testing
    ShmooData &data = setupAlgorithmAndShmooData(algorithm, "Shmoo3", transition, -1, false);

    int cnt   = 0;
    int numY  = data.GetMaxAxisCoordinate(1) + 1;
    int numXY = numX * numY;
    for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
      CHECK_EQUAL(expected[cnt % numX], algorithm->GetCoordinate(0));
      CHECK_EQUAL((cnt / numX) % numY,  algorithm->GetCoordinate(1));
      CHECK_EQUAL(cnt / numXY,          algorithm->GetCoordinate(2));
    }

    int numZ = data.GetMaxAxisCoordinate(2) + 1;
    CHECK_EQUAL(numXY * numZ, cnt);
    for (int z = 0; z < numZ; ++z)
      for (int y = 0; y < numY; ++y) {
        CHECK_EQUAL(1,         data.GetNumberOfTransitions(UTL::SITE_1, y, z));
        CHECK_EQUAL(firstPass, data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      }
  }
}

//-----------------------------------------------------------------------------
TEST(SerialMultiSiteLinear3D)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINEAR_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData
  Shmoo      shmoo = Shmoo::Find("Shmoo3");
  ShmooData &data  = setupShmooData(shmoo);
  algorithm->Setup(shmoo, data);

  // build ShmooData to have different transition per site
  int transition = 2;
  int numX       = 6;
  int numY       = data.GetMaxAxisCoordinate(1) + 1;
  int numZ       = data.GetMaxAxisCoordinate(2) + 1;
  int numXY      = numX * numY;
  for (int z = 0; z < numZ; ++z) {
    data.SetAxisCoordinate(2, z);

    for (int y = 0; y < numY; ++y) {
      data.SetAxisCoordinate(1, y);
      TMResultM res = TM_FAIL;

      for (int x = 0; x < numX; ++x) {
        data.SetAxisCoordinate(0, x);
        if (x >= transition)
          res[SITE((int)SITE_1 + x - transition)] = TM_PASS;
        data.SetValue(0, res);
      }
    }
  }

  std::vector<std::string> expectedX = {
          "0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4",
          "1, 1, 1, 1      SITE_1,SITE_2,SITE_3,SITE_4",
          "2, 2, 2, 2      SITE_1,SITE_2,SITE_3,SITE_4",
          "3, 3, 3         SITE_2,SITE_3,SITE_4",
          "4, 4            SITE_3,SITE_4",
          "5               SITE_4" };

  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM x = algorithm->GetCoordinate(0);
    UnsignedM y = algorithm->GetCoordinate(1);
    UnsignedM z = algorithm->GetCoordinate(2);
    std::ostringstream strm;
    printCoord(strm, x);

    CHECK_EQUAL(SV_SCALAR_S,           x.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           y.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           z.GetDataConfig());
    CHECK_EQUAL(expectedX[cnt % numX], strm.str());
    CHECK_EQUAL((cnt / numX) % numY,   y);
    CHECK_EQUAL(cnt / numXY,           z);
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(numXY * numZ,    cnt);
  for (int z = 0; z < numZ; ++z)
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_1, y, z));
      CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_2, y, z));
      CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_3, y, z));
      CHECK_EQUAL(1,              data.GetNumberOfTransitions(UTL::SITE_4, y, z));
      CHECK_EQUAL(transition,     data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      CHECK_EQUAL(transition + 1, data.GetTransitionCoordinate(0, UTL::SITE_2, y, z));
      CHECK_EQUAL(transition + 2, data.GetTransitionCoordinate(0, UTL::SITE_3, y, z));
      CHECK_EQUAL(transition + 3, data.GetTransitionCoordinate(0, UTL::SITE_4, y, z));
    }
}

//-----------------------------------------------------------------------------
TEST(SerialMultiSiteBinary3D)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINARY_SEARCH");
  CHECK(algorithm);

  // setup ShmooData to have different transition per site
  UnsignedM  transition;
  ShmooData &data = setupMultiSiteSearch(transition, algorithm, "Shmoo3");
  std::vector<std::string> expectedX = {
          "0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4",
          "50, 50, 50, 50  SITE_1,SITE_2,SITE_3,SITE_4",
          "25, 25, 25, 25  SITE_1,SITE_2,SITE_3,SITE_4",
          "12, 12, 12      SITE_1,SITE_2,SITE_3",
          "6, 6, 6         SITE_1,SITE_2,SITE_3",
          "3, 3, 3         SITE_1,SITE_2,SITE_3",
          "1, 1            SITE_1,SITE_2",
          "2, 2            SITE_1,SITE_2",
          "4               SITE_3",
          "3               SITE_3",
          "37              SITE_4",
          "31              SITE_4",
          "28              SITE_4",
          "29              SITE_4",
          "30              SITE_4" };

  int numX  = expectedX.size();
  int numY  = data.GetMaxAxisCoordinate(1) + 1;
  int numZ  = data.GetMaxAxisCoordinate(2) + 1;
  int numXY = numX * numY;

  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM x = algorithm->GetCoordinate(0);
    UnsignedM y = algorithm->GetCoordinate(1);
    UnsignedM z = algorithm->GetCoordinate(2);
    std::ostringstream strm;
    printCoord(strm, x);

    CHECK_EQUAL(SV_SCALAR_S,           x.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           y.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           z.GetDataConfig());
    CHECK_EQUAL(expectedX[cnt % numX], strm.str());
    CHECK_EQUAL((cnt / numX) % numY,   y);
    CHECK_EQUAL(cnt / numXY,           z);
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(numXY * numZ,    cnt);
  for (int z = 0; z < numZ; ++z)
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_1, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_2, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_3, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_4, y, z));
      CHECK_EQUAL(transition[SITE_1], data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      CHECK_EQUAL(transition[SITE_2], data.GetTransitionCoordinate(0, UTL::SITE_2, y, z));
      CHECK_EQUAL(transition[SITE_3], data.GetTransitionCoordinate(0, UTL::SITE_3, y, z));
      CHECK_EQUAL(transition[SITE_4], data.GetTransitionCoordinate(0, UTL::SITE_4, y, z));
    }
}

//-----------------------------------------------------------------------------
TEST(SerialMultiSiteBinLin3D)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINLIN_SEARCH");
  CHECK(algorithm);

  // setup ShmooData to have different transition per site
  UnsignedM  transition;
  ShmooData &data = setupMultiSiteSearch(transition, algorithm, "Shmoo3");
  std::vector<std::string> expectedX = {
          "0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4", // binary
          "50, 50, 50, 50  SITE_1,SITE_2,SITE_3,SITE_4",
          "25, 25, 25, 25  SITE_1,SITE_2,SITE_3,SITE_4",
          "12, 12, 12      SITE_1,SITE_2,SITE_3",
          "6, 6, 6         SITE_1,SITE_2,SITE_3",
          "3, 3, 3         SITE_1,SITE_2,SITE_3",
          "1, 1            SITE_1,SITE_2",
          "4               SITE_3",
          "37              SITE_4",
          "31              SITE_4",
          "28              SITE_4",
          "29              SITE_4",
          "0, 0, 0         SITE_1,SITE_2,SITE_3",        // linear
          "1, 1, 1         SITE_1,SITE_2,SITE_3",
          "2, 2, 2         SITE_1,SITE_2,SITE_3",
          "3, 3            SITE_2,SITE_3",
          "4               SITE_3",
          "26              SITE_4",
          "27              SITE_4",
          "28              SITE_4",
          "29              SITE_4",
          "30              SITE_4" };

  int numX  = expectedX.size();
  int numY  = data.GetMaxAxisCoordinate(1) + 1;
  int numZ  = data.GetMaxAxisCoordinate(2) + 1;
  int numXY = numX * numY;

  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM x = algorithm->GetCoordinate(0);
    UnsignedM y = algorithm->GetCoordinate(1);
    UnsignedM z = algorithm->GetCoordinate(2);
    std::ostringstream strm;
    printCoord(strm, x);

    CHECK_EQUAL(SV_SCALAR_S,           x.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           y.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           z.GetDataConfig());
    CHECK_EQUAL(expectedX[cnt % numX], strm.str());
    CHECK_EQUAL((cnt / numX) % numY,   y);
    CHECK_EQUAL(cnt / numXY,           z);
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(numXY * numZ,    cnt);
  for (int z = 0; z < numZ; ++z)
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_1, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_2, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_3, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_4, y, z));
      CHECK_EQUAL(transition[SITE_1], data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      CHECK_EQUAL(transition[SITE_2], data.GetTransitionCoordinate(0, UTL::SITE_2, y, z));
      CHECK_EQUAL(transition[SITE_3], data.GetTransitionCoordinate(0, UTL::SITE_3, y, z));
      CHECK_EQUAL(transition[SITE_4], data.GetTransitionCoordinate(0, UTL::SITE_4, y, z));
    }
}

//-----------------------------------------------------------------------------
TEST(SerialMultiSiteLinLin3D)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINLIN_SEARCH");
  CHECK(algorithm);

  // setup ShmooData to have different transition per site
  UnsignedM  transition;
  ShmooData &data = setupMultiSiteSearch(transition, algorithm, "Shmoo3", 9);
  std::vector<std::string> expectedX = {
          "0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4", // linear step size 2
          "2, 2, 2, 2      SITE_1,SITE_2,SITE_3,SITE_4",
          "5, 5, 5         SITE_2,SITE_3,SITE_4",
          "7               SITE_4",
          "10              SITE_4",
          "0, 0, 0         SITE_1,SITE_2,SITE_3",        // linear step size 1
          "1, 1, 1         SITE_1,SITE_2,SITE_3",
          "2, 2, 2         SITE_1,SITE_2,SITE_3",
          "3, 3            SITE_2,SITE_3",
          "4, 4            SITE_3,SITE_4",
          "5               SITE_4",
          "6               SITE_4",
          "7               SITE_4",
          "8               SITE_4",
          "9               SITE_4" };

  int numX  = expectedX.size();
  int numY  = data.GetMaxAxisCoordinate(1) + 1;
  int numZ  = data.GetMaxAxisCoordinate(2) + 1;
  int numXY = numX * numY;

  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM x = algorithm->GetCoordinate(0);
    UnsignedM y = algorithm->GetCoordinate(1);
    UnsignedM z = algorithm->GetCoordinate(2);
    std::ostringstream strm;
    printCoord(strm, x);

    CHECK_EQUAL(SV_SCALAR_S,           x.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           y.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,           z.GetDataConfig());
    CHECK_EQUAL(expectedX[cnt % numX], strm.str());
    CHECK_EQUAL((cnt / numX) % numY,   y);
    CHECK_EQUAL(cnt / numXY,           z);
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(numXY * numZ,    cnt);
  for (int z = 0; z < numZ; ++z)
    for (int y = 0; y < numY; ++y) {
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_1, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_2, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_3, y, z));
      CHECK_EQUAL(1,                  data.GetNumberOfTransitions(UTL::SITE_4, y, z));
      CHECK_EQUAL(transition[SITE_1], data.GetTransitionCoordinate(0, UTL::SITE_1, y, z));
      CHECK_EQUAL(transition[SITE_2], data.GetTransitionCoordinate(0, UTL::SITE_2, y, z));
      CHECK_EQUAL(transition[SITE_3], data.GetTransitionCoordinate(0, UTL::SITE_3, y, z));
      CHECK_EQUAL(transition[SITE_4], data.GetTransitionCoordinate(0, UTL::SITE_4, y, z));
    }
}

//-----------------------------------------------------------------------------
TEST(SerialNoTransition)
{
  // setup ShmooData with no transition
  Shmoo      shmoo = Shmoo::Find("Shmoo1");
  ShmooData &data  = setupShmooData(shmoo);
  int        max  = data.GetMaxAxisCoordinate(0);
  for (int x = 0; x <= max; ++x) {
    data.SetAxisCoordinate(0, x);
    data.SetValue(0, TMResultM(TM_FAIL));
  }

  // Serial Linear no transition
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINEAR_SEARCH");
  algorithm->Setup(shmoo, data);
  int cnt = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
  CHECK_EQUAL(max + 1, cnt);
  CHECK_EQUAL(0,       data.GetNumberOfTransitions(UTL::SITE_1));

  // Serial Binary no transition (due to same first & last point results)
  algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINARY_SEARCH");
  algorithm->Setup(shmoo, data);
  for (cnt = 0, algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    if (cnt == 0) CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
    else          CHECK_EQUAL(max, algorithm->GetCoordinate(0));
  }
  CHECK_EQUAL(2, cnt);
  CHECK_EQUAL(0, data.GetNumberOfTransitions(UTL::SITE_1));

  // Serial BinLin no transition (due to same first & last point results)
  algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINLIN_SEARCH");
  algorithm->Setup(shmoo, data);
  for (cnt = 0, algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    if (cnt == 0) CHECK_EQUAL(cnt, algorithm->GetCoordinate(0));
    else          CHECK_EQUAL(max, algorithm->GetCoordinate(0));
  }
  CHECK_EQUAL(2, cnt);
  CHECK_EQUAL(0, data.GetNumberOfTransitions(UTL::SITE_1));

  // Serial LinLin no transition
  algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINLIN_SEARCH");
  algorithm->Setup(shmoo, data);
  float delta = max / 20.0;
  for (cnt = 0, algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt)
    CHECK_EQUAL((unsigned)(cnt * delta), algorithm->GetCoordinate(0));
  CHECK_EQUAL(21, cnt);
  CHECK_EQUAL(0,  data.GetNumberOfTransitions(UTL::SITE_1));
}

//-----------------------------------------------------------------------------
TEST(SerialSomeTransitionLinear)
{
  // reduce axis # of steps
  Axis("Axis1").SetNumberOfSteps(5);

  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINEAR_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");
  std::vector<std::string> expected = {
          " 0: 0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4",
          " 1: 1, 1, 1, 1      SITE_1,SITE_2,SITE_3,SITE_4",
          " 2: 2, 2, 2, 2      SITE_1,SITE_2,SITE_3,SITE_4",
          " 3: 3, 3, 3, 3      SITE_1,SITE_2,SITE_3,SITE_4",
          " 4: 4, 4            SITE_1,SITE_3",
          " 5: 5, 5            SITE_1,SITE_3" };

  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM coord = algorithm->GetCoordinate(0);
    std::ostringstream strm;
    printCoord(strm, coord, cnt);
    CHECK_EQUAL(SV_SCALAR_S,   coord.GetDataConfig());
    CHECK_EQUAL(expected[cnt], strm.str());
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(expected.size(), cnt);
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(SerialSomeTransitionBinary)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINARY_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");
  std::vector<std::string> expected = {
          " 0: 0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4",
          " 1: 5, 5, 5, 5      SITE_1,SITE_2,SITE_3,SITE_4",
          " 2: 2, 2            SITE_2,SITE_4",
          " 3: 3, 3            SITE_2,SITE_4" };

  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM coord = algorithm->GetCoordinate(0);
    std::ostringstream strm;
    printCoord(strm, coord, cnt);
    CHECK_EQUAL(SV_SCALAR_S,   coord.GetDataConfig());
    CHECK_EQUAL(expected[cnt], strm.str());
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(expected.size(), cnt);
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(SerialSomeTransitionBinLin)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_BINLIN_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");
  std::vector<std::string> expected = {
          " 0: 0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4", // binary
          " 1: 5, 5, 5, 5      SITE_1,SITE_2,SITE_3,SITE_4",
          " 2: 2, 2            SITE_2,SITE_4",
          " 3: 3, 3            SITE_2,SITE_4",
          " 4: 0, 0            SITE_2,SITE_4",               // linear
          " 5: 1, 1            SITE_2,SITE_4",
          " 6: 2, 2            SITE_2,SITE_4",
          " 7: 3, 3            SITE_2,SITE_4" };

  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM coord = algorithm->GetCoordinate(0);
    std::ostringstream strm;
    printCoord(strm, coord, cnt);
    CHECK_EQUAL(SV_SCALAR_S,   coord.GetDataConfig());
    CHECK_EQUAL(expected[cnt], strm.str());
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(expected.size(), cnt);
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(SerialSomeTransitionLinLin)
{
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("SERIAL_LINLIN_SEARCH");
  CHECK(algorithm);

  // setup Algorithm & ShmooData to have no transition on site 1 & 3
  int        transition = 2;
  ShmooData &data       = setupSomeTransition(transition, algorithm, "Shmoo1");
  std::vector<std::string> expected = {
          " 0: 0, 0, 0, 0      SITE_1,SITE_2,SITE_3,SITE_4",
          " 1: 1, 1, 1, 1      SITE_1,SITE_2,SITE_3,SITE_4",
          " 2: 2, 2, 2, 2      SITE_1,SITE_2,SITE_3,SITE_4",
          " 3: 3, 3, 3, 3      SITE_1,SITE_2,SITE_3,SITE_4",
          " 4: 4, 4            SITE_1,SITE_3",
          " 5: 5, 5            SITE_1,SITE_3" };

  // only the 2nd stage is run because the delta of the 1st stage is less than 1
  // i.e. same as LINEAR
  UTL::Sites saveActiveSites = UTL::ActiveSites; // save active sites
  int        cnt             = 0;
  for (algorithm->Begin(); algorithm->End() != true; algorithm->Next(), ++cnt) {
    UnsignedM coord = algorithm->GetCoordinate(0);
    std::ostringstream strm;
    printCoord(strm, coord, cnt);
    CHECK_EQUAL(SV_SCALAR_S,   coord.GetDataConfig());
    CHECK_EQUAL(expected[cnt], strm.str());
  }

  CHECK_EQUAL(saveActiveSites, UTL::ActiveSites); // check active sites are restored
  CHECK_EQUAL(expected.size(), cnt);
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_1));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_2));
  CHECK_EQUAL(0,               data.GetNumberOfTransitions(UTL::SITE_3));
  CHECK_EQUAL(1,               data.GetNumberOfTransitions(UTL::SITE_4));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_2));
  CHECK_EQUAL(transition,      data.GetTransitionCoordinate(0, UTL::SITE_4));
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  Shmoo           shmoo     = Shmoo::Find("Shmoo1");
  ShmooAlgorithm *algorithm = ShmooAlgorithmManager::GetAlgorithm("LINEAR_SEARCH");
  algorithm->Setup(UTL_VOID, const_cast<ShmooData &>(shmoo.GetData())); // invalid shmoo

  // to prevent valgrind memory leakage
  BaseSymbol *obj = TR_FindSymbol("Shmoo1"); obj->Destruct();
  obj = TR_FindSymbol("Shmoo2"); obj->Destruct();
  obj = TR_FindSymbol("Shmoo3"); obj->Destruct();
}

//-----------------------------------------------------------------------------
bool prepare()
{
  return (Shmoo("Shmoo1").Valid() && Shmoo("Shmoo2").Valid() && Shmoo("Shmoo3").Valid()
          && Axis("Axis1").Valid());
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("algorithm.uno", prepare)
