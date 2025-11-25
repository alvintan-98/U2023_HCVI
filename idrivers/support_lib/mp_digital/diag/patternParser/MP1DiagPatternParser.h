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

#include <map>
#include <string>
#include <vector>
#include "config/phx_mp1/MP1Globals.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"

namespace LTXC {
  namespace MP1DiagPatPsr {
    // iof = int32 index, off = 32 bit offset, msk = 32 bit mask
    enum { iof, off, msk };
    enum { /*NUM_UVEC_PER_SVEC = 8, */NUM_UVEC_PER_VPACKET = 32, NUM_SVEC_PER_VPAGE = 128 };

    // TODO get type vals from regdef?
    class Segment {
      friend std::ostream &operator<<(std::ostream &out, Segment const &self);

    public:
      static int const VecPageStartAddress[];
      static int const VecPageStartOffset[];
      static int const ScanVecStartAddress[];
      static int const ScanChainNum[];
      //static int const ParJumpCacheOffset[];
      static int const ParAttrFC[];
      static int const ParAttrDC[];
      static int const ParAttrIF[];
      static int const ParAttrSR[];
      static int const Type[];
      static int const VecPageStopAddress[];
      static int const VecPageStopOffset[];
      static int const ScanSegmentLength[];
      static int const ScanChainLength[];
      static int const ParRepeat[];
      static int const Last[];
      enum {Size = 4,
            ParAttrOff = 0x1, ParAttrInitOff = 0x2, ParAttrInitOn = 0x3,
            TypePAR = 1, TypePAR40 = 1, TypeSCAN = 5,
            LastEND = 0xE};
      int data[Size];
      int &attributesFlags;

      Segment(int &attributesFlags);

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
    };
    typedef Cosmos::ManagedObjectVector<Segment> SegmentList;


    class Vector {
      friend std::ostream &operator<<(std::ostream &out, Vector const &self);

    public:
      static int const Datum[];
      static int const Ios[];
      static int const Operand[];
      static int const FC[]; // FC/DC mutually exclusive
      static int const DC[];
      static int const Opcode[];
      static int const OperandJmpOffset[];
      static int const OperandJmpIndex[];
      static int const Condition[];
      // PAR: off: vectorIdx; iof: channelIdx, OperandIdx, OpCodeIdx
      enum {SizePar = 84, SizePar40 = 52, IosChanOffset = 8,
            // Attributes
            AttrNop = 0, AttrSglOn = 1, AttrContOff = 2, AttrContOn = 3,
            // opcodes
            INCR = 0, RPTi = 1, RPT = 2, SCANi = 3, SCAN = 4,
            HALT = 5, HALT_FAIL = 6, SET_FLAG = 7, CLR_FLAG = 8, TRIG = 9,
            JMP = 10, JMP_KAP = 11, L1HEAD = 12, LOOPTO1 = 13, L2HEAD = 14,
            LOOPTO2 = 15, SCMATCH = 16,
						// operands
						OPER_FLAGTCI = 0x4, OPER_FLAGIFAIL = 0x8, OPER_FLAGCPU = 0x10,
						OPER_FLAG1 = 0x20, OPER_FLAG2 = 0x80, OPER_FLAG3 = 0x80, 
						OPER_FLAGSEQF = 0x100,
            // conditions
            UNCOND = 0, _RESUME_SF = 1, GLOBAL_SF = 2,
            COND_FLAG1 = 3, COND_FLAG2 = 4, COND_FLAG3 = 5};
      // SCAN: ScanChainOffset V3-V0, 2 bit scan/vector; iof: scanChainIdx
      enum {SizeScan = 2, ScanChainOffset = 8};
      int size;
      int *data;
      int numUserVectors;

      void parsePinDataPar(std::string const &datum, int iosetIdx0, int iosetIdx1, int iosetOffset);

      Vector(int const size = SizePar);

      int const adjustIof(int iof) const;

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int iof40; // to adjust for par40 iof (instead of par72)
      int channelMax;
      int refCount;

      ~Vector(); // Only deletable by destroy method

      Vector(Vector const &rhs);
      Vector &operator=(Vector const &rhs);
    };
    typedef Cosmos::ManagedObjectVector<Vector> VectorList;

    class Playlist {
    public:
      int loadAddress;
      enum PlaylistType { TypePAR, TypePAR40, TypeSCAN };
      PlaylistType type;
      bool tciPar;
      bool stopOnfailPar;
      int stopOnCountPar;
      int ignoreFailCountPar;
      int attributesFlags;
      SegmentList segments;

      Playlist();

      // Get hardware writable Sequence Order Table
      // array : hardware writable array of int in Sequence Order Table Format
      // offset: packet offset, default is packet 0 (first packet)
      // length: number of packets, default is all packets
      void getIArray(Cosmos::ArrayOfInt &array, int offset = 0, int length = 0) const;

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
    };
    typedef Cosmos::ManagedObjectMap<std::string, Playlist> PlaylistMap;

    class Sequence {
      friend std::ostream &operator<<(std::ostream &out, Sequence const &self);

    public:
      enum {FCoffset = 0, DCoffset, IFoffset, SRoffset}; // sequence attributesFlags offsets

      std::string name;
      std::string mainPlaylistName;
      std::string scanPlaylistName;
      Cosmos::BitMask channelsSdrPin;

      Sequence();
      Playlist const &getPlaylist(std::string const &name) const;

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
    };
    typedef Cosmos::ManagedObjectMap<std::string, Sequence> SequenceMap;

    class Timing {
      friend std::ostream &operator<<(std::ostream &out, Timing const &self);

    public:
      std::string name;
      double period;
      int repDecRate;
      double  tx[MAX_PORT_PER_BOARD_MP1];
      double atx[MAX_PORT_PER_BOARD_MP1];
      double  rx[MAX_PORT_PER_BOARD_MP1];

      Timing();

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
    };
    typedef Cosmos::ManagedObjectVector<Timing> TimingList;

    class Pattern {
      friend std::ostream &operator<<(std::ostream &out, Pattern const &self);

    public:
      int loadAddress;
      int pageAddress;
      int pageOffset;
      std::string name;
      Cosmos::BitMask channels;
      VectorList vectors;
      int iosetOffset;
      typedef std::vector<std::string> VecDatumList;
      VecDatumList vecDatums;

      Pattern(int loadAddress = 0, std::string const &name = std::string());

      // Get hardware writable Pattern Set
      // array : hardware writable array of int in Pattern Set Format
      // offset: packet offset, default is packet 0 (first packet)
      // length: number of packets, default is all packets
      void getIArray(Cosmos::ArrayOfInt &array, int offset = 0, int length = 0) const;

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      int refCount;
    };

    class PatternMap : public Cosmos::ManagedObjectMap<int, Pattern> {
      public:
        PatternMap() {}
        virtual ~PatternMap() {}   // TODO:  s/b protected

        iterator lower_bound(ElemMap::key_type const &key) { return  _map.lower_bound(key); }
        const_iterator lower_bound(ElemMap::key_type const &key) const { return  _map.lower_bound(key); }

      private: // Disallow copies of any kind.
        PatternMap(PatternMap const &);
        PatternMap &operator=(PatternMap const &);
    };
    //typedef Cosmos::ManagedObjectMap<int, Pattern> PatternMap; //<loadaddress, Pattern>

    class IOSet {
      friend std::ostream &operator<<(std::ostream &out, IOSet const &self);
      friend bool operator==(IOSet const &lhs, IOSet const &rhs);
      friend bool operator!=(IOSet const &lhs, IOSet const &rhs);

    public:
      static int const DriveEnable[];
      static int const DriveAltEnable[];
      static int const ChannelMask15_00[];
      static int const ChannelMask47_16[];
      static int const ChannelMask71_48[];
      // iof: IOS_MAP_DAT[2-0]
      enum {Size = 3, DrivePortOffset = 2};
      int data[Size];

      void fill(std::string const &vecDatum);
      void parseData(std::string const &datum);

      IOSet();
    };

    class IOS {
      friend std::ostream &operator<<(std::ostream &out, IOS const &self);

    public:
			// IO set # 511 is reserved exclusively for use by Pipe Stage Alignment,
			// part of SetPeriod.
      enum {Size = 512, KAPOffset = 256, PipeAlignIndex = 511};
      std::string name;

      IOS(std::string const &name = std::string());
      ~IOS();  // TODO:  s/b protected

      void clear();
      int insert(IOSet *const ioset, int index = -1, int offset = 0); // insert at index (if index = -1, if already exists, return index else insert at next avail index and return index), offset = index offet (for PAR vs. KAP)
      // Get hardware writable IOSet Map
      // array : hardware writable array of int in IOSet Map Format
      // offset: ioset index offset, default is index 0
      // length: number of iosets, default is all 512 iosets
      void getIArray(Cosmos::ArrayOfInt &array, int offset = 0, int length = 0) const;

      void incRefCount() { ++refCount; }
      void destroy()     { if (--refCount <= 0) delete this; }

    private:
      IOSet *iosets[Size];
      Cosmos::BitMask indexes;
      Cosmos::BitMask indexesKap;
      int refCount;
    };
    typedef Cosmos::ManagedObjectMap<std::string, IOS> IOSMap;
  }

  class MP1DiagPatternParser {
    friend std::ostream &operator<<(std::ostream &out, MP1DiagPatternParser const &self);

  public:
    static MP1DiagPatternParser *currentParser();

    MP1DiagPatPsr::SequenceMap sequences;
    MP1DiagPatPsr::PlaylistMap playlists;
    MP1DiagPatPsr::TimingList timings;
    MP1DiagPatPsr::PatternMap patterns;
    MP1DiagPatPsr::IOSMap ioss;
    MP1DiagPatPsr::IOS *iosCurrent;
    MP1DiagPatPsr::IOS iosGenerated; // ios named "IOS auto-generated from all Patterns"

    class LabelAddress
    {
      friend std::ostream &operator<<(std::ostream &out, LabelAddress const &self);

    public:
      enum {JmpCacheIndexFirst = 4, JmpCacheIndexLast = 15, JmpCacheIndexKAP = 16, JmpCacheIndexDef = -1};

      static int jmpCacheIndexCurrent;
      static std::string const KAPLabelName;
      static std::string const JMPLabelName;

      int address; // sequencer vector page address
      int offset; // sequencer vector offset in page
      //bool isJmp;  // label is used as a JMP label

      typedef std::list<int *> DependencyList; // ptr to data in segment data or jump cache
      DependencyList addressDeps;
      DependencyList offsetDeps;

      LabelAddress(int address = -1, int offset = -1, int jmpCacheIdx = JmpCacheIndexDef) : address(address), offset(offset)/*, isJmp(false)*/, jmpCacheIdx(jmpCacheIdx) {}

      int insertJmpCacheIndex();
      int getJmpCacheIndex() const { return jmpCacheIdx; }

    private:
      int jmpCacheIdx;
    };
    // map <label, vector address>
    typedef std::map<std::string, LabelAddress> LabelAddressMap;
    typedef std::pair<MP1DiagPatternParser::LabelAddressMap::iterator, bool> LabelAddressMapInsertReturn;
    LabelAddressMap labels;
    typedef std::vector<int> CountList;
    CountList indirectCounts;

    MP1DiagPatternParser();

    // Parse the diag pattern file
    void parse(char const *filename, bool clear, bool isParallel40 = false);
    int getPatternIOSUsage() const { return patternIOSUsage; }
    void setPatternIOSUsage(int val) { patternIOSUsage = val; }

    // turn get/set/clear vector datum storage for comparison with capture memory
    bool isStoreVecDatum() const { return _isStoreVecDatum; }
    void setStoreVecDatum(bool val) { _isStoreVecDatum = val; }

    bool isParallel40() const { return _isParallel40; }

    // Get hardware writable Indirect Counters
    // array : hardware writable array of int
    void getIndirectCountIArray(Cosmos::ArrayOfInt &array) const;

  private:
    static MP1DiagPatternParser *current;

    int patternIOSUsage;
    bool _isStoreVecDatum;
    bool _isParallel40;

    // Disallow copies of any kind.
    MP1DiagPatternParser(MP1DiagPatternParser const &);
    MP1DiagPatternParser &operator=(MP1DiagPatternParser const &);
  };
}
