#pragma once
/*************************************************************************\
* (c) Copyright 2015-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* CPI Status pooler helper                                                *
\*************************************************************************/

/*!
 * @file
 * Helper classes for the CPI controlled Status Pooler.
 * Objects of class CpiStatusPooler are meant to live on the stack.
 *
 * example 1: // wait and check timeout
 *  Phoenix::CpiStatusPooler status(hwc, "SWITCH_BUSY");
 *  Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(rsrc)); // segRsrcTimedOut has same lifetime as status
 *  if (segRsrcTimedOut.any())
 *    ; //throw error
 *
 * example 2: // append in loop then wait and check timeout
 *  int const usTimeoutMaxDacBusy(10);
 *  Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY");
 *  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
 *    // write register
 *    status.append(reg, usTimeoutMaxDacBusy);
 *  }
 *  if (status.waitAndCheckTimeout(rsrc).any())
 *    ; //throw error
 * 
 * example 3: // terminate measure if timing out
 *  class TerminateMeasure: public Phoenix::CpiStatusCleaner {
 *  public:
 *    TerminateMeasure() : Phoenix::CpiStatusCleaner() {}
 *    virtual ~TerminateMeasure() {}
 *
 *    void clean(Core::Register &reg, std::string const &name) {
 *      if ("MEAS_BUSY" == name)
 *        reg.write(MEASURE_CSR, MEASURE_CSR_STOP_WE |  MEASURE_CSR_STOP);
 *    }
 *
 *  private:
 *    TerminateMeasure(TerminateMeasure const &) = delete;
 *    TerminateMeasure &operator=(TerminateMeasure const &) = delete;
 *  };
 *
 *  // in measure read code: append, wait and check timeout
 *  Phoenix::CpiStatusPooler status(hwc, "MEAS_BUSY", TerminateMeasure());
 *  Core::Resource const &segRsrcTimedOut(status.appendWaitAndCheckTimeout(rsrc, 1.0e6)); // segRsrcTimedOut has same lifetime as status
 *  if (segRsrcTimedOut.any())
 *    ; //throw error
 * 
*/

#include <string>
#include <vector>
#include "boost/tokenizer.hpp"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SegmentRsrcIter.h"

namespace LTXC {
  namespace Phoenix {
    // Cleaner class for the status pooler when timing out
    // Derive from this class to perform hardware actions (ie. terminate any active measure) when timing out
    // see example 3 above
    class CpiStatusCleaner {
    public:
      CpiStatusCleaner() {}
      virtual ~CpiStatusCleaner() {}

      virtual void clean(Core::Register &reg, std::string const &name) {}
    };

    // see example 1 to 3 above
    class CpiStatusPooler {
    public:
      template <typename T = CpiStatusCleaner,
                typename X = typename std::enable_if<std::is_base_of<CpiStatusCleaner, T>::value, T>::type >
      CpiStatusPooler(Core::HWContext &hwc, std::string const &nameList, T const &cleaner = CpiStatusCleaner()) : hwc(hwc), cleaner(new T), usTagDelay(0) {
        typedef boost::tokenizer<boost::escaped_list_separator<char>> LabelTokenizer;
        LabelTokenizer tok(nameList);
        for (LabelTokenizer::const_iterator ttr(tok.begin()), tEnd(tok.end()); ttr != tEnd; ++ttr)
          names.push_back(*ttr);
      }
      template <typename T = CpiStatusCleaner,
                typename X = typename std::enable_if<std::is_base_of<CpiStatusCleaner, T>::value, T>::type >
      CpiStatusPooler(Core::HWContext &hwc, std::string const &nameList, unsigned int usDly, T const &cleaner = CpiStatusCleaner()) : hwc(hwc), cleaner(new T), usTagDelay(usDly) {
        typedef boost::tokenizer<boost::escaped_list_separator<char>> LabelTokenizer;
        LabelTokenizer tok(nameList);
        for (LabelTokenizer::const_iterator ttr(tok.begin()), tEnd(tok.end()); ttr != tEnd; ++ttr)
          names.push_back(*ttr);
      }
      virtual ~CpiStatusPooler() {delete cleaner;}

      // append a tagged status item
      // Caller is required to set the resource priorly
      void append(Core::Register &reg, int usTimeout) {
        bool const isSim(hwc.isSimMode());
        Core::HwStatus::TagPtr tag(reg.getTag(usTagDelay)); // setResource must be called priorly
        for (auto itr(names.begin()), iEnd(names.end()); itr != iEnd; ++itr) {
          Core::HwStatus::ItemPtr busy(reg.getStatusItem(*itr));
          if (!isSim)
            tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeout);
        }
        hwc.usDelay() |= tag.get();
      }
      // append a tagged status item per segment of resource rsrc
      void append(Core::Resource const &rsrc, int usTimeout) {
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(segItr.getFirstResourceItem());
          append(reg, usTimeout);
        }
      }

      Core::Resource const &waitAndCheckTimeout(Core::Resource const &rsrc) {
        hwc.usDelay().wait(); // wait on all segments

        segRsrcTimedOut.clear();
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
          reg.setResource(segItr.getFirstResourceItem());
          for (auto itr(names.begin()), iEnd(names.end()); itr != iEnd; ++itr) {
            Core::HwStatus::ItemPtr busy(reg.getStatusItem(*itr));
            if (busy->isSet()) {
              cleaner->clean(reg, *itr);
              segRsrcTimedOut += segItr.getRsrcId();
            }
          }
        }
        return segRsrcTimedOut;
      }

      Core::Resource const &appendWaitAndCheckTimeout(Core::Resource const &rsrc, int usTimeout) {
        append(rsrc, usTimeout);
        return waitAndCheckTimeout(rsrc);
      }

    private:
      Core::HWContext &hwc;
      CpiStatusCleaner *cleaner;
      Core::Resource segRsrcTimedOut; // to avoid dynamic creations
      typedef std::vector<std::string> NameList;
      NameList names;
      unsigned int usTagDelay; // defaults to 0, can be set as part of constructor, used for getTag(usTagDelay) control

      CpiStatusPooler(CpiStatusPooler const &) = delete;
      CpiStatusPooler &operator=(CpiStatusPooler const &) = delete;
    };
  }
}
