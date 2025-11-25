#ifndef XS_DSP_SEND_H
#define XS_DSP_SEND_H

// ***************************************************************************** 
// XS_DSPSend.h
// ***************************************************************************** 

#include "UnisonDriver.h"
#include <vector>

#if !defined (XS_PATTERNLV_H)
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#endif

class XS_DSPSegment;

enum XS_DSPSendDoubleLoad {
    XS_DSPSendDoubleLoad_None = 0,
    XS_DSPSendDoubleLoad_16Ch = 1,
    XS_DSPSendDoubleLoad_32Ch = 2
};
class XS_DSPSend {
public:

    XS_DSPSend(const DigitalSendTypeS &type, const PinML &pins, const StringS &name, const StringS &sendRef, const StringS &groupName,
	       const UnsignedS &wordCount, const UnsignedS &wordSize, const WordOrientationS &orient, const UTL_ReferenceType &refType,
               const StringS &segmentName, const UTL_MuxModeType &muxModeType, XS_DSPSendDoubleLoad doubleLoad, const int slice);
    ~XS_DSPSend();  
  
    bool debugDump(FILE* fp) const;

    static int getDataSize(const int wordCount, const int wordSize);
    static int getNumVectors(const DigitalSendTypeS type, const int wordCount, const int wordSize, const UTL_MuxModeType& muxModeType );
    static int getNumDataPass(const int wordSize);
    static XS_DSPSendDoubleLoad evaluateNeedForDoubleLoad(const PinML &pins, const DigitalSendTypeS type, const int wordCount, const int wordSize, const UTL_MuxModeType &muxModeType);

    // get functions for private member variable
    const DigitalSendTypeS &getType() const { return _type; }
    const PinML &getPins() const { return _pins; }
    const StringS &getName() const { return _name; }
    const StringS &getSendRef() const { return _sendRef; }
    const StringS &getGroupName() const { return _groupName; }
    unsigned int getMaxWordCount() const { return _maxWordCount; }
    unsigned int getWordSize() const { return _wordSize; }
    const WordOrientationS &getOrientation() const { return _orientation; }
    const UTL_ReferenceType &getRefType() const { return _refType; }
    const StringS &getSegmentName() const { return _segmentName; }
    const UTL_MuxModeType& getMuxMode() const { return _muxModeType; }
    const UnsignedM1D &getData() const { return _data; }
    const UnsignedS &getRatio() const { return _ratio; }
    const XS_DSPSendDoubleLoad getDoubleLoad() { return _doubleLoad; }
    bool checkLoadDataForSharedPins(const UnsignedM1D &data);
    int getDigitalSliceId() { return _digitalSliceId; }

    // set function for private member variable
    void setMaxWordCount(unsigned int wc) { _maxWordCount = wc; }
    void setWordSize(unsigned int ws) { _wordSize = ws; }
    void setOrientation(WordOrientationS orient) { _orientation = orient; }
    // void setData(const UnsignedM1D & data) { _data = data;}
    void setDigitalSliceId(int slice) { _digitalSliceId = slice; }

    // services this class provides
    void loadDSPSend(const UnsignedM1D &data, const UnsignedS &ratio);
    void loadRegSend(const UnsignedM1D &data, const UnsignedS &offset, const UnsignedS &length);
                                                                           
private:
    // applicable for UTL_PAT_REF_DSPSend only
    void setupDPM(int &pid, int &dpmAddr, int &dpmLength); 
    void loadDPMData(const int dpmAddr, const int dpmLength); 
    static void getMuxPins(int * retarray, int pin, const UTL_MuxModeType &muxModeType);

    static const int MAX_PINS_PER_WORD=128;
    static const int MAX_MUX_USAGE=4;		// FXHS support 4 way mux
    static const int DSP_WORD_SIZE=32;

    DigitalSendTypeS _type;
    PinML _pins;
    StringS _name;
    StringS _sendRef;
    StringS _groupName;
    unsigned int _maxWordCount;
    unsigned int _wordSize;
    WordOrientationS _orientation; // WORD_MSB_FIRST, WORD_LSB_FIRST

    UTL_ReferenceType _refType;         
    StringS _segmentName;       // same as _groupName if user passed in one, otherwise defaults to _name
         
    UnsignedM1D _data;
    XS_DSPSendDoubleLoad _doubleLoad; // added for DSP send per SPR137001

    // UnsignedM _length;
    // UnsignedM _offset;
    UTL_MuxModeType _muxModeType;
    UnsignedS _ratio;
    int _digitalSliceId;
};

//
// This class implements a manager for DSPSends.
//
class XS_DSPSendMgr {
 public:
    ~XS_DSPSendMgr();

    bool debugDump(FILE* fp) const;

    // returns singleton instance
    static XS_DSPSendMgr * getInstance();
                                                
    XS_DSPSend * findDSPSend(const StringS & name);
                                                                             
    XS_DSPSend * addDSPSend(const DigitalSendTypeS &type, const PinML &pins, const StringS& name, const StringS &sendRef, const StringS &groupName,
			    const UnsignedS &wordCount, const UnsignedS &wordSize, const WordOrientationS &orient);
                                                                             
    void getDSPSendNames(StringS1D &name);

    void getDSPSendInfo(const StringS &name, DigitalSendInfoStruct &value);
                                                                            
    void clearDSPSendMap(const StringS &name = UTL_VOID, const bool deleteDSPSegment = true);

    void startDSPSend(const StringS1D &Names, const UnsignedS1D &offset, 
		      const UnsignedS1D &length, const DigitalSendSwitchModeS &SwitchMode); 

    XS_DSPSegment * findSegment(const StringS & segmentName);
    XS_DSPSegment * addSegment(const StringS& segmentName, const int pid, const int length, const int dpmAddr, const int dpmLength);

    // returns -1 if segment doesn't exist
    int getSegmentLength(const StringS &segmentName, StringS &longestSegmentName);

    // returns array of DSP Send segment PIDs
    std::vector<int>& GetDspSendSelSegments() { return DspSendSelectSegment; }

private:
    // true - no resource conflict between "pins" and segment pins (if segment already exists)
    bool checkSegmentPins(const StringS &segmentName, const PinML &pins, StringS &conflictSends);

    // singleton
    XS_DSPSendMgr();

    // no copies allowed
    XS_DSPSendMgr(const XS_DSPSendMgr &);
    XS_DSPSendMgr & operator=(const XS_DSPSendMgr &);

    typedef std::map<StringS, XS_DSPSend*> XS_DSPSendMap;        // <SendName, XS_DSPSend>
    XS_DSPSendMap _dspSends;

    // applicable for UTL_PAT_REF_DSPSend only
    typedef std::map<StringS, XS_DSPSegment*> XS_DSPSegmentMap;  // <SegmentName, XS_DSPSegment>
    XS_DSPSegmentMap _dspSegments;

    // applicable for UTL_PAT_REF_DSPSend only
    typedef std::multimap<StringS, XS_DSPSend*> XS_DSPLookupMMap; // <SegmentName, XS_DSPSend>
    XS_DSPLookupMMap _dspSegmentSendLookup;

    std::vector<int> DspSendSelectSegment; // an array of DSP Send segment PIDs
};

class XS_DSPSegment {
public:
    XS_DSPSegment(const StringS name, int pid, int length, int  dpmAddr, int dpmLength):
	_name(name), _pid(pid), _length(length), _dpmAddr(dpmAddr), _dpmLength(dpmLength) {}
    ~XS_DSPSegment() {}

    StringS GetName() const { return _name; }
    int  GetPid() const { return _pid; }
    int  GetLength() const { return _length; } 
    int  GetDpmAddr() const { return _dpmAddr; }
    int  GetDpmLength() const { return _dpmLength; }

private:
    StringS _name;
    int _pid;
    int _length; // _length determines _dpmLength, but is not the same as _dphLength
    int _dpmAddr;
    int _dpmLength;
    //int _vSegId;    // for Fractional Bus Support?
};

////////////////////////////////////////////////////////////////////////////////
// XS_DSPSend_PatLdr 
////////////////////////////////////////////////////////////////////////////////

// The abstract base class from which all DSP Send pattern loaders are derived.
class XS_DSPSend_PatLdr {
public:
    virtual ~XS_DSPSend_PatLdr() {}
    virtual void Init (int tChannel, int ptr, XS_ExecutionMode execMode) = 0;
    virtual void Write (unsigned8 data) = 0;
    virtual void Finish (int startAddr, int rate) = 0;
};

// Derived class for FX1 and FX-HV.  These are programmed identically
class XS_DSPSend_PatLdr_FX1 : public XS_DSPSend_PatLdr {
public:
    XS_DSPSend_PatLdr_FX1(void)  : _sendWord(0), _tChannel(0), _ptr(0), _vecCnt(0), _execMode(XS_ExecuteNormal), _ptrInc(4) {};
    ~XS_DSPSend_PatLdr_FX1() {};

    virtual void Init (int tChannel, int ptr, XS_ExecutionMode execMode);
    virtual void Write (unsigned8 data);
    virtual void Finish (int startAddr, int rate);
protected:
    // Create a translation structure for DSPSend Data bits and End bits.
    // 4 bytes per 32bit word (12 vectors)
    // 3 vectors per byte
    // 2 bits per vector - ED (1 End bit, 1 Data bit)
    // The register word should end up looking like the following:
    // |x|x|E2|D2|E1|D1|E0|D0|x|x|E5|D5|E4|D4|E3|D3|x|x|E8|D8|E7|D7|E6|D6|x|x|E11|D11|E10|D10|E9|D9|
    static const int NUM_VECTORS_PER_WORD=12;
    struct DSPSendVector {
        unsigned32 dataBit;
        unsigned32 endBit;
    };
    static DSPSendVector GetSendVector(int index) {
        static DSPSendVector sendVectorLookup[NUM_VECTORS_PER_WORD] = {
                    {   0x1000000,      0x2000000 },    // vector  0
                    {   0x4000000,      0x8000000 },    // vector  1
                    {   0x10000000,     0x20000000 },   // vector  2
                    {   0x10000,        0x20000 },      // vector  3
                    {   0x40000,        0x80000 },      // vector  4
                    {   0x100000,       0x200000 },     // vector  5
                    {   0x100,          0x200 },        // vector  6
                    {   0x400,          0x800 },        // vector  7
                    {   0x1000,         0x2000 },       // vector  8
                    {   0x1,            0x2 },          // vector  9
                    {   0x4,            0x8 },          // vector 10
                    {   0x10,           0x20 },         // vector 11
        };
        return sendVectorLookup[index];
    }
    int GetRateWord(int rate);

    int _sendWord;
    int _tChannel;
    int _ptr;
    int _vecCnt;
    XS_ExecutionMode _execMode;
    int _ptrInc;
};

// Derived class for FX2 and FXHS.  Supports 4/8 Patgen mode
class XS_DSPSend_PatLdr_FX2 : public XS_DSPSend_PatLdr {
public:
    XS_DSPSend_PatLdr_FX2(boolean pg8mode);
    ~XS_DSPSend_PatLdr_FX2();
    virtual void Init (int tChannel, int ptr, XS_ExecutionMode execMode);
    virtual void Write (unsigned8 data);
    virtual void Finish (int startAddr, int rate);

protected:
    static const int NUM_VECTORS_PER_WORD=24;
    static const int *GetSendBit4() {
        static int sendBit4[NUM_VECTORS_PER_WORD] = {
            0x01000000,  // bit 24
            0x02000000,  // bit 25
            0x04000000,  // bit 26
            0x08000000,  // bit 27
            0x10000000,  // bit 28
            0x20000000,  // bit 29
            0x00010000,  // bit 16
            0x00020000,  // bit 17
            0x00040000,  // bit 18
            0x00080000,  // bit 19
            0x00100000,  // bit 20
            0x00200000,  // bit 21
            0x00000100,  // bit  8
            0x00000200,  // bit  9
            0x00000400,  // bit 10
            0x00000800,  // bit 11
            0x00001000,  // bit 12
            0x00002000,  // bit 13
            0x00000001,  // bit  0
            0x00000002,  // bit  1
            0x00000004,  // bit  2
            0x00000008,  // bit  3
            0x00000010,  // bit  4
            0x00000020   // bit  5
        };
        return sendBit4;
    }

    static const int *GetSendBit8() {
        static int sendBit8[NUM_VECTORS_PER_WORD] = {
            0x10000000,  // bit 28
            0x20000000,  // bit 29
            0x40000000,  // bit 30
            0x01000000,  // bit 24
            0x02000000,  // bit 25
            0x04000000,  // bit 26
            0x00100000,  // bit 20
            0x00200000,  // bit 21
            0x00400000,  // bit 22
            0x00010000,  // bit 16
            0x00020000,  // bit 17
            0x00040000,  // bit 18
            0x00001000,  // bit 12
            0x00002000,  // bit 13
            0x00004000,  // bit 14
            0x00000100,  // bit  8
            0x00000200,  // bit  9
            0x00000400,  // bit 10
            0x00000010,  // bit  4
            0x00000020,  // bit  5
            0x00000040,  // bit  6
            0x00000001,  // bit  0
            0x00000002,  // bit  1
            0x00000004   // bit  2
        };
        return sendBit8;
    }
  
    int GetRateWord(int rate);
    int GetCountWord(int count);

    int _sendWord;
    int _tChannel;
    int _ptr;
    int _vecCnt;
    XS_ExecutionMode _execMode;
    boolean _patGen8Mode;
    const int * _sendBit;
    int _sendBitSize;
    int _ptrInc;
};

#endif // XS_DSP_SEND_H
