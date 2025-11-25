#ifndef DMD_DSP_SEND_H
#define DMD_DSP_SEND_H

// ***************************************************************************** 
// DMD_DSPSend.h
// ***************************************************************************** 

#include <vector>
#include "DMD_ModelSupport.h"
#include "StringVars.h"

class DMD_DSPSend {

 public:
    DMD_DSPSend(const UTL::StringS &name, bool isGroup, int hwType);
    ~DMD_DSPSend();

    bool debugDump(FILE* fp) const;

    bool resolveScanConfig();

    void loadSend(const UTL::StringS& name, const UTL::UnsignedM1D &data, bool extendedLoad);
    void loadSendData(const UTL::StringS& name, const UTL::UnsignedM1D &data);
    void loadSendDataExtended(const UTL::StringS& name, const UTL::UnsignedM1D &data);
    bool checkLoadDataForSharedPins(const UnsignedM1D &data, UTL_DIGITAL_SEND_WAVEFORM* waveform);

    // for scan setup
    int getScanConfigId() { return _scanConfigId; }

    // physical scan start memory address
    unsigned int getScanAddr() { return _scanAddr; }

 private:
    // no default constructor
    DMD_DSPSend();

    // no copies allowed
    DMD_DSPSend(const DMD_DSPSend &);
    DMD_DSPSend & operator=(const DMD_DSPSend &);

    static const int MAX_PINS_PER_WORD=128;
    static const int DSP_WORD_SIZE=32;

    UTL::StringS _name;
    bool _isGroup;
    int _hwType;

    // begin - these members are related to send data loading
    // they are not used if this send belongs to a _group
    int _scanConfigId; // this is the handle to the structure that is used to setup the muxes for scan
    unsigned int _scanMode; // is derived from scanConfigId
    int _dsmPid; // this is the handle for scan memory allocation
    unsigned int _scanAddr; // is derived from _dsmPid
    // end - these members are related to send data loading
};

// This class implements a manager for DSPSends.
//

class DMD_DSPSendMgr {
 public:
    DMD_DSPSendMgr();
    ~DMD_DSPSendMgr();

    bool debugDump(FILE* fp) const;

    DMD_DSPSend * addDSPSend(const UTL::StringS& name, bool isGroup, int hwType);

    // find the DMD_DSPSend with this name, if any
    DMD_DSPSend * findDSPSend(const UTL::StringS&name);

    // find the DMD_DSPSend group with this name, if any
    DMD_DSPSend * findDSPSendGroup(const UTL::StringS&name);

    // clear the DSP send with this name. If no name is given, clear all DSPSends
    bool  clearDSPSendMap(const UTL::StringS& name = UTL::UTL_VOID);

    // for scan setup
    int getScanConfigId(int domainIdx);

    // physical scan start memory address
    unsigned int getScanAddr(int domainIdx);

    // to find extended DSP available in a tester or not
    bool getExtendedDSPStatus() { return _extendedDSPStatus; }
 private:
    // no copies allowed
    DMD_DSPSendMgr(const DMD_DSPSendMgr &);
    DMD_DSPSendMgr & operator=(const DMD_DSPSendMgr &);

    typedef std::map<UTL::StringS, DMD_DSPSend*> DMD_DSPSendMap;
    DMD_DSPSendMap _dspSends;
    DMD_DSPSendMap _dspSendGroups;

    bool _extendedDSPStatus;
};

class DMD_DSPSendMgrs : public std::map<int, DMD_DSPSendMgr *> // <namespaceId, DMD_DSPSendMgr *>
{
private:
    static DMD_DSPSendMgrs *_instance;

private:
    DMD_DSPSendMgrs();
    DMD_DSPSendMgrs(const DMD_DSPSendMgrs& rhs);
    DMD_DSPSendMgrs& operator =(const DMD_DSPSendMgrs& rhs);

public:
    static DMD_DSPSendMgr* getInstance();
    ~DMD_DSPSendMgrs();
};

#endif // DMD_DSP_SEND_H

