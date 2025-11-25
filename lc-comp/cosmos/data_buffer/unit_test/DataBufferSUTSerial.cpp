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
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/FutureData.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "data_buffer/DataBuffer.h"
#include <map>
#include <random>
#include <climits>
#include <unistd.h>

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
  bool const IsTestMemoryPool(true);

  class PinIdDerived : public PinId {
  public:
    PinIdDerived(char const *name = "", unsigned int uniqueId = 0, int utlId = -1, int siteId = 0) :
      PinId(name, uniqueId, utlId, siteId) {
    }
  };

  class BufferExecDerived : public BufferExec {
  public:
    BufferExecDerived(char const *name = "") :
      BufferExec(name) {
    }

    void userCode(BufferHandle &handle) {
    }
  };

}

namespace {
  class TestMemoryPoolExec : public BufferExec {
  public:
    char const *const rsltBufName;
    Cosmos::AtomicCounter runCount;
    Cosmos::Mutex _mu;
    struct TagTimes {
      PinId   pinId;
      Cosmos::CpuTickTime launchTag;
      Cosmos::CpuTickTime setupTag;
      Cosmos::CpuTickTime waitTag;
      Cosmos::CpuTickTime procTag;
      Cosmos::CpuTickTime exitTag;
      Cosmos::ulong64 threadId;
      Cosmos::AtomicCounter runCount;
      unsigned dsize;

      TagTimes(): pinId(DataBuffer::PinId::getNullId()), launchTag(0), setupTag(0), waitTag(0), procTag(0), exitTag(0), threadId(0), dsize(0) {}
    };
    std::map<unsigned, TagTimes> _tagMap;

    TestMemoryPoolExec(char const *execName, char const *rsltBufName) :
      BufferExec(execName), rsltBufName(rsltBufName), distribution(1, 5) {}
    TestMemoryPoolExec(TestMemoryPoolExec const &) = delete;
    TestMemoryPoolExec(TestMemoryPoolExec &&) = delete;
    ~TestMemoryPoolExec() {}

    void userCode(BufferHandle &buff) {
      TagTimes &mytags(getTags(buff.getPinId().getUniqueId()));
      mytags.launchTag.tag();
      mytags.pinId = buff.getPinId();
      mytags.threadId = pthread_self();
      mytags.runCount.inc();
      runCount.inc();
      DataBuffer &dataBuffer(DataBuffer::get());
      DataBuffer::BufferHandle rsltBuf(dataBuffer.getDataBuffer(rsltBufName, buff.getPinId(), true, DataType::I32Data));
      if (!rsltBuf.getNumSlices()) // on 1st sliceId only thus only once per pinId
        rsltBuf.setArraySize(random() * 100000); // medium: 100k-500k
      unsigned long long currSize(0ULL);
      mytags.setupTag.tag();
      while (true) {
        unsigned long long dSize(buff.waitForAvailable(currSize+4096ULL, 100e-3)); // Get data in chunks of at least 4k doubles.
        if (!mytags.waitTag.count()) mytags.waitTag.tag(); // Only tag first wait.
        if (dSize <= currSize) break; // Data complete or time-out, exit loop
        currSize = dSize;
      }
      mytags.dsize = currSize;
      mytags.procTag.tag();

      // process before calling setDataComplete() because parent thread owns rsltBufName, otherwise potential UMR
      char const *tempBuffName(&(rsltBufName[1]));
      DataBuffer::BufferHandle tempBuf(dataBuffer.getDataBuffer(tempBuffName, buff.getPinId(), true, DataType::DblData));
      if (!tempBuf.getSliceId()) // on 1st sliceId only thus only once per pinId
        tempBuf.setArraySize(random()); // small: 1-5
      //dataBuffer.releaseStorage(tempBuffName);
      //dataBuffer.reEnableExecution(tempBuffName);

      //rsltBuf.setDataComplete(true); // notify threads listening rsltBuf (in this case, parent tread)
      mytags.exitTag.tag(); // potential UMW if parent thread deletes exec (owning _tagMap) before this is executed
      rsltBuf.setDataComplete(true); // notify threads listening rsltBuf (in this case, parent tread)
    }

  private:
    std::default_random_engine generator;
    std::uniform_int_distribution<int> distribution;

    TagTimes &getTags(unsigned idx) {
      Cosmos::Mutex::Lock lock(_mu);
      return _tagMap[idx];
    }

    int random() {
      Cosmos::Mutex::Lock lock(_mu);
      return distribution(generator);
    }
  };

  // in global space to work around thread race issue if it's in TEST(TestMemoryPool) space
  char const *const testBufName("TestMemoryPoolCapt");
  char const *const rsltBufName("TestMemoryPoolRslt");
  std::vector<std::string> names;
  std::vector<PinIdDerived> pinIds;
  std::vector<std::unique_ptr<TestMemoryPoolExec> > execs;

  struct Accum { // accumulator for average
    int cnt;
    Cosmos::BitMask slice;
    double tot, rel, set, com, wai;

    Accum() : cnt(0), slice(), tot(0.0), rel(0.0), set(0.0), com(0.0), wai(0.0) {
    }
  };
}

TEST(TestMemoryPool)
{
  PrintTestName(IsTestMemoryPool);
  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea(""));
  Cosmos::CapArea::Pointer dataBuffCap(cap->getArea("UTL.Databuff"));
  VERBOSE(dataBuffCap->setS("MemPool.Display", ""));

  std::default_random_engine generator;
  std::uniform_int_distribution<int> distribution(1, 20);
  bool const isVG(getenv("DO_VALGRIND")); // Use less memory to avoid crash
  int const uidMax((isVG) ? 5 : 15), execsMax(2), cntMax((isVG) ? 2 : 4), tcntMax((isVG) ? 3 : 10);

  names.clear();
  names.reserve(uidMax + execsMax);
  pinIds.clear();
  pinIds.reserve(uidMax);
  for (int uid(uidMax); --uid >= 0; ) {
    names.emplace_back(std::to_string(uid)); // names must be statically stored
    pinIds.emplace_back(names.back().c_str(), uid, uid, uid);
  }
  execs.clear();
  execs.reserve(execsMax);

  Cosmos::FutureData::ThreadPool &threadPool(Cosmos::FutureData::ThreadPool::Reference());
  int sNumFThreads = threadPool.numFreeThreads();
  int sNumAThreads = threadPool.numActiveThreads();
  int sPendingActs = threadPool.numPendingActions();
  DataBuffer &dataBuffer(DataBuffer::get());

  BufferHandle testBuf(dataBuffer.getDataBuffer(testBufName, DataType::DblData));
  for (int idx(execsMax); idx > 0; --idx) {
    std::string const idxStr(std::to_string(idx));
    names.emplace_back(rsltBufName + idxStr); // names must be statically stored
    execs.emplace_back(new TestMemoryPoolExec(("TestMemoryPoolExec" + idxStr).c_str(), names.back().c_str())); // Self registers on creation
  }

  unsigned long long sliceSizes[cntMax * tcntMax];
  for (auto &sliceSize : sliceSizes)
    sliceSize = distribution(generator) * 1000000ULL; // large: 1M-20M
  int sdx((tcntMax < 10) ? (tcntMax>>1) : 5);
  for (int cnt(cntMax); --cnt >= 0; )
    //sliceSizes[sdx + cnt * tcntMax] = 256ULL * 1024ULL * 1024ULL; // 268M = max allocation size
    //sliceSizes[sdx + cnt * tcntMax] = 256ULL * 1000000ULL; // 256M = max allocation size
    //sliceSizes[sdx + cnt * tcntMax] = 128ULL * 1000000ULL; // 128M = max allocation size
    sliceSizes[sdx + cnt * tcntMax] = 64ULL * 1000000ULL; // 64M = max allocation size

  sdx = -1;
  Accum accums[2]; // [0=releaseStorage], [1=reEnableExecution]

  for (int cnt(cntMax); --cnt >= 0; ) {
    bool const isRelease(cnt & 1);
    for (int tcnt(tcntMax); --tcnt >= 0; ) {
      Cosmos::CpuTickTime tstart;
      // not reEnableExecution() to give a chance for mempool to release/reuse memloc
      (isRelease) ? dataBuffer.releaseStorage(testBuf.getBufferName(), true) : dataBuffer.reEnableExecution(testBuf.getBufferName()); // clears assigned execs thus need to reassign
      for (auto const &exec : execs) {
        (isRelease) ? dataBuffer.releaseStorage(exec->rsltBufName, true) : dataBuffer.reEnableExecution(testBuf.getBufferName());
        dataBuffer.assignPerPinExec(testBuf.getBufferName(), exec->getName().c_str()); // TestBuf drives execsMax processing threads.
      }

      Cosmos::CpuTickTime trel;
      unsigned long long const sliceSize(sliceSizes[++sdx]);
      for (auto const &pinId : pinIds)
        dataBuffer.getDataBuffer(testBuf.getBufferName(), pinId, true, DataType::DblData).setArraySize(sliceSize); // same size for all pins
      Cosmos::CpuTickTime tsize;
      for (auto const &pinId : pinIds)
        dataBuffer.getDataBuffer(testBuf.getBufferName(), pinId, true).setDataComplete(true);

      Cosmos::CpuTickTime tcomplete;
      for (auto const &exec : execs)
        for (auto const &pinId : pinIds)
          dataBuffer.getDataBuffer(exec->rsltBufName, pinId).waitForCompletion(500e-3);
      Cosmos::CpuTickTime tend;

      for (auto const &exec : execs)
        for (auto const &pinId : pinIds)
          VERBOSE_CHECK_EQUAL(true , dataBuffer.getDataBuffer(exec->rsltBufName, pinId).isDataComplete());

      Cosmos::MicroSecDelay::wait(200000); // Wait 200ms threads to clear out.
      if (verboseLevel() >= 3) {
        std::ostringstream stm;
        stm<<"ThreadTiming,"<<((isRelease)?"releaseStorage   ":"reEnableExecution")
           <<", #execs,"<<execs.size()
           <<", #pins,"<<pinIds.size()
           <<", sliceSize,"<<std::setw(3)<<(sliceSize/1000000)
           <<"M, total,"<<Cosmos::SecondsValue(tend.time(tstart))
           <<", release,"<<Cosmos::SecondsValue(trel.time(tstart))
           <<", setArray,"<<Cosmos::SecondsValue(tsize.time(trel))
           <<", complete,"<<Cosmos::SecondsValue(tcomplete.time(tsize))
           <<", wait,"<<Cosmos::SecondsValue(tend.time(tcomplete));
        std::cout<<stm.str()<<std::endl;
#if 0 // TODO too many details, need to enhance (ie mean...)
        for (auto const &exec : execs) {
          std::ostringstream stm;
          stm<<' '<<exec->getName()
             <<", #elems,"<<exec->_tagMap.size()
             <<", execCounts,"<<exec->runCount.get();
          std::cout<<stm.str()<<std::endl;
          for (auto const &tag : exec->_tagMap) {
            std::ostringstream stm;
            stm<<"  ["<<std::setw(3)<<tag.first<<"],"<<tag.second.pinId
               <<", runC,"<<tag.second.runCount.get()
               <<",dsize,"<<tag.second.dsize
               <<" launch,"<<Cosmos::SecondsValue(tag.second.launchTag.time(tstart))
               <<" total,"<<Cosmos::SecondsValue(tag.second.exitTag.time(tag.second.launchTag))
               <<" return,"<<Cosmos::SecondsValue(tend.time(tag.second.exitTag))
               <<" ["<<std::hex<<tag.second.threadId<<std::dec
               <<"] (setup,"<<Cosmos::SecondsValue(tag.second.setupTag.time(tag.second.launchTag))
               <<" wait,"<<Cosmos::SecondsValue(tag.second.waitTag.time(tag.second.setupTag))
               <<" proc,"<<Cosmos::SecondsValue(tag.second.procTag.time(tag.second.waitTag))
               <<" exit,"<<Cosmos::SecondsValue(tag.second.exitTag.time(tag.second.procTag))
               <<')';
            std::cout<<stm.str()<<std::endl;
          }
        }
#endif
      }
      Accum &accum(accums[isRelease]);
      ++accum.cnt;
      accum.slice += (sliceSize/1000000);
      accum.tot += tend.time(tstart);
      accum.rel += trel.time(tstart);
      accum.set += tsize.time(trel);
      accum.com += tcomplete.time(tsize);
      accum.wai += tend.time(tcomplete);
    }
  }
  sdx = -1;
  char hostName[HOST_NAME_MAX] = "Unknown";
  gethostname(hostName, HOST_NAME_MAX);
  for (auto const &accum : accums) {
    std::ostringstream stm;
    stm<<"Averaged ThreadTiming,"<<((++sdx & 1)?"releaseStorage   ":"reEnableExecution")
       <<", total,"<<Cosmos::SecondsValue(accum.tot / accum.cnt)
       <<", release,"<<Cosmos::SecondsValue(accum.rel / accum.cnt)
       <<", setArray,"<<Cosmos::SecondsValue(accum.set / accum.cnt)
       <<", complete,"<<Cosmos::SecondsValue(accum.com / accum.cnt)
       <<", wait,"<<Cosmos::SecondsValue(accum.wai / accum.cnt)
       <<", host,"<<hostName
       <<", #execs,"<<execs.size()
       <<", #pins,"<<pinIds.size()
       <<", #runs,"<<accum.cnt
       <<", sliceSize,\""<<accum.slice<<"\"M";
    std::cout<<stm.str()<<std::endl;
  }
  std::cout<<"PreLoop, startingThreads,fre,"<<sNumFThreads<<",act,"<<sNumAThreads<<",pen,"<<sPendingActs
           <<", endingThreads,fre,"<<threadPool.numFreeThreads()<<",act,"<<threadPool.numActiveThreads()
           <<",pen,"<<threadPool.numPendingActions()<<std::endl;
  if (verboseLevel() >= 5) std::cout << dataBuffer << std::endl;

  VERBOSE(dataBuffer.releaseStorage(testBuf.getBufferName(), true));
  for (auto const &exec : execs) {
    VERBOSE(dataBuffer.releaseStorage(exec->rsltBufName, true));
    VERBOSE(dataBuffer.releaseStorage(&(exec->rsltBufName[1]), true));
  }
  dataBuffCap->setS("MemPool.Display", "");
}

SIMPLE_RUN_ALL();
