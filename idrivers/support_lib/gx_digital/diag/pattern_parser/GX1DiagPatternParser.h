#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <string>
#include <vector>
#include <map>
#include "config/phx_gx1/GX1Globals.h"
#include "cosmos/cosmlib/managed_object/ManagedObjectContainers.h"
#include <iostream>
#include "GX1DiagPatternRec.h"

namespace LTXC {
  namespace GX1DiagPatPsr {
  class GX1DiagTokenParser {
  public:
    GX1DiagTokenParser(const std::string &tStr, const char separators);
    virtual ~GX1DiagTokenParser() {
    };
    std::string pop(void);
    void unpop(std::string str) { _tokenSet.insert(_tokenSet.begin(),str); }

  private:
    std::vector<std::string> _tokenSet;

  private: // Disallow copies of any kind.
    GX1DiagTokenParser (const GX1DiagTokenParser &);
    GX1DiagTokenParser & operator = (const GX1DiagTokenParser &);
  };

    class Vector {
      friend std::ostream &operator<<(std::ostream &out, Vector const &self);

    public:
      static int const Datum[];
      static int const Operand[];
      static int const FC[]; // FC/DC mutually exclusive
      static int const DC[];
      static int const Condition[];
      // PAR: off: vectorIdx; iof: channelIdx, OperandIdx, OpCodeIdx
      enum xcOpcode {xCNOP = 0, xCON = 1, xCONE = 3, xCOFF = 2};
      enum xSPGOpcode {SPGNOP = 0, SPGNEXT = 1, SPGEXIT = 2, SPGRSVD = 2};
      enum FCOpcode {FCNOP = 0, FCRST = 1, FCOFF = 2, FCFAIL = 3};
      enum instOpcode {INCR = 0, RPT = 0x200000, RPTi = 0x100000, HALT = 0x500000, HALTF = 0x600000, SET_FLAG = 0x700000, CLR_FLAG = 0x800000, TRIG = 0x900000, JMP=0xA00000, JMPKA=0xB00000, LOOPHEAD=0xC00000, LOOPTO=0xD00000, JSR=0x1100000, JSRI=0x1200000, JSRM=0x1300000, RET=0x1400000, SELECT=0x1500000};
      enum condCode {UNCOND = 0, CPU = 1, GLOBAL_SF = 2,UFLAG1 = 3,
		     UFLAG2 = 4, UFLAG3 = 5, MSPGBUSY = 6, EVAL = 7};
      enum flagCode {FLGCPU = 0x10, FLGUFLAG1 = 0x20, FLGUFLAG2 = 0x40, FLGUFLAG3 = 0x80};
      enum {SizePar = 64};
      int size;
      unsigned short *data;

      void parsePinData(std::string const &datum);
      void parseMicroInst(std::string const &datum);
      void parseTimeSet(std::string const &datum);
      void parsePatternSelect(std::string const &datum);
      unsigned long long getOpcode() { return _opcode; }
      bool getJmp() { return !_jmpLabel.empty(); }
      const std::string &getJmpLabel() { return _jmpLabel; }
      void setJmp(unsigned int jmpAddr) { _opcode &= 0xFFF00000FFFFFFFFll;_opcode |= (unsigned long long)(jmpAddr) << 32; }
      void setTimeSet(unsigned int timeset) { _opcode &= 0xFFFFFFFFFFFFFF00ll; _opcode |= timeset; }
      void setPatternSelect(unsigned int patternselect) { _opcode &= 0xFFFFFFFFFFFF00FFll; _opcode |= (patternselect << 8); }

      Vector(const GX1DiagPatternRec *patRec, int const size = SizePar);
      ~Vector(); // Only deletable by destroy method

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      void setDCOpcode(enum xcOpcode opcode) { _opcode &= 0xCFFFFFFFFFFFFFFFll;_opcode |= ((unsigned long long)opcode) << 60; }
      void setHCOpcode(enum xcOpcode opcode) { _opcode &= 0x3FFFFFFFFFFFFFFFll;_opcode |= ((unsigned long long)opcode) << 62; }
      void setFCAOpcode(enum FCOpcode opcode) { _opcode &= 0xFFFFFFFFFFCFFFFFll;_opcode |= ((unsigned long long)opcode) << 22; }
      void setFCBOpcode(enum FCOpcode opcode) { _opcode &= 0xFFFFFFFFFF3FFFFFll;_opcode |= ((unsigned long long)opcode) << 24; }
      void setDSPGOpcode(enum xSPGOpcode opcode) { _opcode &= 0xFFFFFFFFFFFCFFFFll;_opcode |= ((unsigned long long)opcode) << 16; }
      void setRSPGOpcode(enum xSPGOpcode opcode) { _opcode &= 0x3FFFFFFFFFF3FFFFll;_opcode |= ((unsigned long long)opcode) << 18; }
      void setScopeTrg(void) { _opcode &= 0xFFFFFFFFFBFFFFFFll;_opcode |= 1ll << 26; }
      void setTSU(void) { _opcode &= 0xFFFFFFFFF7FFFFFFll;_opcode |= 1ll << 27; }
      void setFreqMeas(void) { _opcode &= 0xFFFFFFFFEFFFFFFFll;_opcode |= 1ll << 28; }
      void setRpt(bool indirect, unsigned int count) { _opcode &= 0xFE000000FFFFFFFFll;_opcode |= (unsigned long long)(((indirect) ? RPTi : RPT) | count) << 32; }
      enum xcOpcode ParseCapture(GX1DiagTokenParser &myParser);
      enum FCOpcode ParseFail(GX1DiagTokenParser &myParser);
      enum xSPGOpcode ParseSPG(GX1DiagTokenParser &myParser);
      void parseCondition(GX1DiagTokenParser &myParser);
      void parseFlag(unsigned int, GX1DiagTokenParser &myParser);
      void setCond(enum condCode opcode) { _opcode &= 0xF1FFFFFFFFFFFFFFll;_opcode |= (unsigned long long)(opcode) << 57; }
      void setStop(bool fail) { _opcode &= 0xFE0FFFFFFFFFFFFFll;_opcode |= (unsigned long long)(((fail) ? HALTF : HALT)) << 32; }
      void setFlag(unsigned int flagNum, bool setOn) { _opcode &= 0xFE0FFFFFFFFFFFFFll;_opcode |= (unsigned long long)(((setOn) ? SET_FLAG : CLR_FLAG) | flagNum) << 32; }
      void setTrig(unsigned int count) { _opcode &= 0xFE000000FFFFFFFFll;_opcode |= (unsigned long long)(count | TRIG) << 32; }
      void setJmpLabel(const std::string &label) { _opcode &= 0xFE0FFFFFFFFFFFFFll;_opcode |= (unsigned long long)(JMP) << 32; _jmpLabel = label; }
      void setJmpKa(void) { _opcode &= 0xFE0FFFFFFFFFFFFFll;_opcode |= (unsigned long long)(JMPKA) << 32; }
      void setLoopHead(unsigned int count) { _opcode &= 0xFE000000FFFFFFFFll;_opcode |= (unsigned long long)(LOOPHEAD | count) << 32; }
      void setLoopTo(unsigned int count) { _opcode &= 0xFE000000FFFFFFFFll;_opcode |= (unsigned long long)(LOOPTO | count) << 32; }
      void setJsr(const std::string &label) { _opcode &= 0xFE0FFFFFFFFFFFFFll;_opcode |= (unsigned long long)(JSR) << 32; _jmpLabel = label; }
      void setJsri(void) { _opcode &= 0xFE0FFFFFFFFFFFFFll;_opcode |= (unsigned long long)(JSRI) << 32; }
      void setRet(void) { _opcode &= 0xFE0FFFFFFFFFFFFFll;_opcode |= (unsigned long long)(RET) << 32; }
      void setSelect(bool dsp, unsigned int segVal) { _opcode &= 0xFE000000FFFFFFFFll;_opcode |= (unsigned long long)(SELECT | segVal | (dsp?0:0x8000)) << 32; }
    private:
      int refCount;
      unsigned long long _opcode;
      std::string _jmpLabel;
      const GX1DiagPatternRec *_patRec;

      Vector(Vector const &rhs);
      Vector &operator=(Vector const &rhs);
    };
    typedef Cosmos::ManagedObjectVector<Vector> VectorList;

    /*
    class Timing {
      friend std::ostream &operator<<(std::ostream &out, Timing const &self);

    public:
      std::string name;
      double period;
      double  tx[MAX_PORT_PER_BOARD_GX1];
      double atx[MAX_PORT_PER_BOARD_GX1];
      double  rx[MAX_PORT_PER_BOARD_GX1];
      double tref;

      Timing();

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
    };
    typedef Cosmos::ManagedObjectVector<Timing> TimingList;
    */
    class Pattern {
      friend std::ostream &operator<<(std::ostream &out, Pattern const &self);

    public:
      int loadAddress;
      std::string name;
      VectorList vectors;

      Pattern(int loadAddress = 0, std::string const &name = std::string());

      // Get hardware writable Pattern Set
      // array : hardware writable array of int in Pattern Set Format
      // offset: page offset, default is page 0 (first page)
      // length: number of pages, default is all pages
      //      void getIArray(Cosmos::ArrayOfInt &array, int offset = 0, int length = 0) const;

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
    };
    typedef Cosmos::ManagedObjectVector<Pattern> PatternList;

    struct IOS {
      std::string name;
    };
    //    typedef std::vector<IOS> IOSList;
  }

  class GX1DiagPatternParser {
    friend std::ostream &operator<<(std::ostream &out, GX1DiagPatternParser const &self);

  public:
  
    //    GX1DiagPatPsr::TimingList timings;
    GX1DiagPatPsr::PatternList patterns;
    //    GX1DiagPatPsr::IOSList userIosets;
    //    GX1DiagPatPsr::IOSetList iosets;
    //    GX1DiagPatPsr::IOSetList iosetsKap;

    class LabelAddress
    {
      friend std::ostream &operator<<(std::ostream &out, LabelAddress const &self);

    public:
      int address;
      int length;
      typedef std::list<int *> DependencyList;
      DependencyList patternJmpDeps;
      DependencyList segmentStartDeps;
      struct LengthDependency
      {
        int *lengthPtr;
        std::string startLabel;
        LengthDependency(int *lengthPtr, std::string const &startLabel) : lengthPtr(lengthPtr), startLabel(startLabel) {}
        LengthDependency(LengthDependency const &rhs) : lengthPtr(rhs.lengthPtr), startLabel(rhs.startLabel) {}
      };
      typedef std::list<LengthDependency> LengthDependencyList;
      LengthDependencyList segmentLengthDeps;

      LabelAddress(int address = -1) : address(address), length(-1) {}
    };
    // map <label, vector address>
    typedef std::map<std::string, LabelAddress> LabelAddressMap;
    LabelAddressMap labels;

    GX1DiagPatternParser();

    // Parse the diag pattern file
    void parse(char const *filename);

  private:
    static GX1DiagPatternParser *current;

    // Disallow copies of any kind.
    GX1DiagPatternParser(GX1DiagPatternParser const &);
    GX1DiagPatternParser &operator=(GX1DiagPatternParser const &);
  };
}
