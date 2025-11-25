#pragma once
/*************************************************************************\
* (c) Copyright 2013-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 * CAP drivers for:
 *   MP1DiagPattern.Parser  instrument area.
 *   MP1DiagPattern.Parser.File
 *   MP1DiagPattern.Parser.Sequence
 *   MP1DiagPattern.Parser.Timing
 *   MP1DiagPattern.Parser.Pattern
 *   MP1DiagPattern.Parser.IOSet
 *
*/
#include "cap/worker/driver/CapFactory.h"

namespace LTXC {
  namespace MP1DiagPatPsr {
    class Sequence;
    class Pattern;
    class IOS;

    namespace Cap {
      //-----------------------------------------------------------------------
      // MP1DiagPattern.Parser.File driver
      class FileCap : public Cosmos::CapDriver {
      public:
        //----------------------------------------------------
        // All access is thru registered cap interface which is
        //  managed by our Factory which is only object with access.
        class Factory : public Cosmos::CapFactory {
        public:
          Factory(); // Only supported as singleton, exception otherwise.
          ~Factory() {}

          Cosmos::CapImpl::DriverDesc const &getDescription() const;
          FileCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
          void doInit(Cosmos::CapContext &) {}
          void doReset(Cosmos::CapContext &) {}

        private: // Disallow any copies.
          Factory(Factory const &);
          Factory &operator=(Factory const &);
        };

      private:
        std::string filename;
        bool isPatClear;
        bool isParallel40;

        FileCap(Cosmos::CapContext &);
        ~FileCap() {} // Only deleted by base-class definition.

        // Name of file.
        void setName(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void getName(Cosmos::Token const &, std::string &, Cosmos::CapContext &);
        // Flag to clear previous pattern data when parsing a new pattern file.
        void setPatternClear(Cosmos::Token const &, bool, Cosmos::CapContext &, bool);
        void isPatternClear(Cosmos::Token const &, bool &, Cosmos::CapContext &);
        // Flag to specify Parallel (72 channels) or Parallel40Mode.
        void setParallel40Mode(Cosmos::Token const &, bool, Cosmos::CapContext &, bool);
        void isParallel40Mode(Cosmos::Token const &, bool &, Cosmos::CapContext &);

        // Invoke methods.
        void doParse(Cosmos::Token const &, Cosmos::CapContext &);

        // Disallow copies of any kind.
        FileCap(FileCap const &);
        FileCap &operator=(FileCap const &);
      };

      //-----------------------------------------------------------------------
      // MP1DiagPattern.Parser.Sequence driver
      class SequenceCap : public Cosmos::CapDriver {
      public:
        //----------------------------------------------------
        // All access is thru registered cap interface which is
        //  managed by our Factory which is only object with access.
        class Factory : public Cosmos::CapFactory {
        public:
          Factory(); // Only supported as singleton, exception otherwise.
          ~Factory() {}

          Cosmos::CapImpl::DriverDesc const &getDescription() const;
          SequenceCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
          void doInit(Cosmos::CapContext &) {}
          void doReset(Cosmos::CapContext &) {}

        private: // Disallow any copies.
          Factory(Factory const &);
          Factory &operator=(Factory const &);
        };

      private: 
        //const EventLink::Capability::AttributeSet *_attrVals;
        MP1DiagPatPsr::Sequence *selectedCap;
        //std::string _selectedAttr;
        
        SequenceCap(Cosmos::CapContext &);
        ~SequenceCap() {} // Only deleted by base-class definition.

        // Name of sequences.
        void setName(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void getName(Cosmos::Token const &, std::string &, Cosmos::CapContext &);
        void getNames(Cosmos::Token const &, Cosmos::ArrayOfString &, int, int, Cosmos::CapContext &);

        void getNumPages(Cosmos::Token const &, int &val, Cosmos::CapContext &);
        void getSegments(Cosmos::Token const &, Cosmos::ArrayOfInt &, int, int, Cosmos::CapContext &);

        void doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void getDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        // Disallow copies of any kind.
        SequenceCap(SequenceCap const &);
        SequenceCap &operator=(SequenceCap const &);
      };

      //-----------------------------------------------------------------------
      // MP1DiagPattern.Parser.Pattern driver
      class PatternCap : public Cosmos::CapDriver {
      public:
        //----------------------------------------------------
        // All access is thru registered cap interface which is
        //  managed by our Factory which is only object with access.
        class Factory : public Cosmos::CapFactory {
        public:
          Factory(); // Only supported as singleton, exception otherwise.
          ~Factory() {}

          Cosmos::CapImpl::DriverDesc const &getDescription() const;
          PatternCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
          void doInit(Cosmos::CapContext &) {}
          void doReset(Cosmos::CapContext &) {}

        private: // Disallow any copies.
          Factory(Factory const &);
          Factory &operator=(Factory const &);
        };

      private:
        MP1DiagPatPsr::Pattern *selectedCap;

        PatternCap(Cosmos::CapContext &);
        ~PatternCap() {} // Only deleted by base-class definition.

        // Name of patterns.
        void setName(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void getName(Cosmos::Token const &, std::string &, Cosmos::CapContext &);
        void getNames(Cosmos::Token const &, Cosmos::ArrayOfString &, int, int, Cosmos::CapContext &);

        void getNumPages(Cosmos::Token const &, int &val, Cosmos::CapContext &);
        void getVectors(Cosmos::Token const &, Cosmos::ArrayOfInt &, int, int, Cosmos::CapContext &);

        void doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void getDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        // Disallow copies of any kind.
        PatternCap(PatternCap const &);
        PatternCap &operator=(PatternCap const &);
      };

      //-----------------------------------------------------------------------
      // MP1DiagPattern.Parser.IOSet driver
      class IOSetCap : public Cosmos::CapDriver {
      public:
        //----------------------------------------------------
        // All access is thru registered cap interface which is
        //  managed by our Factory which is only object with access.
        class Factory : public Cosmos::CapFactory {
        public:
          Factory(); // Only supported as singleton, exception otherwise.
          ~Factory() {}

          Cosmos::CapImpl::DriverDesc const &getDescription() const;
          IOSetCap *driverTokenHandler(Cosmos::CapContext &, Cosmos::CapImpl::CallBack *);
          void doInit(Cosmos::CapContext &) {}
          void doReset(Cosmos::CapContext &) {}

        private: // Disallow any copies.
          Factory(Factory const &);
          Factory &operator=(Factory const &);
        };

      private:
        MP1DiagPatPsr::IOS *selectedCap;

        IOSetCap(Cosmos::CapContext &);
        ~IOSetCap() {} // Only deleted by base-class definition.

        // Name of user IOSets.
        void setName(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void getName(Cosmos::Token const &, std::string &, Cosmos::CapContext &);
        void getNames(Cosmos::Token const &, Cosmos::ArrayOfString &, int, int, Cosmos::CapContext &);

        void getIOS(Cosmos::Token const &, Cosmos::ArrayOfInt &, int, int, Cosmos::CapContext &);

        void doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void getDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        // Disallow copies of any kind.
        IOSetCap(IOSetCap const &);
        IOSetCap &operator=(IOSetCap const &);
      };
    }
  }
}
