//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_TimsetLookup.hxx
// Created: Aug 21, 1997
// Description:
//

#ifndef XS_TIMESET_LOOKUP_H
#define XS_TIMESET_LOOKUP_H

#ifndef UTL_PATTERNLV_SUPPORT_H
#include <dev/UTL_ModelSupport.h>
#endif

#include <vector>

typedef unsigned char unsigned8;
typedef unsigned short unsigned16;
typedef unsigned int unsigned32;
#define EVP_SiteBitsNotUsed 0xFFFFFFFF


struct xs_component_data_{
    unsigned char alias : 8;
    unsigned8  timeset:8;
};

union UTL_MS_LTSA_Data {
  unsigned16 data;
  xs_component_data_ component_data;
};

struct XS_PinLUData {
    std::vector<unsigned8> LU;					// Indexed by cellid, contains timeset
    std::set<int> Sites;					// Set of sites this lookup belongs to
};

class EVP_VectorID;


// defines the pec modes - FX1 and previous cards were 4CH while FX2 cards could be 8CH
enum EV_PIN_PEC_MODE_DATA {
    EV_PIN_PEC_MODE_4CH,
    EV_PIN_PEC_MODE_FX2_8CH,
    EV_PIN_PEC_MODE_MAX
};



class XS_TimeSetLookup {
public:
    XS_TimeSetLookup(int cpgid);
    XS_TimeSetLookup(const XS_TimeSetLookup &ot);
    ~XS_TimeSetLookup();

    XS_TimeSetLookup &operator=(const XS_TimeSetLookup &ot);

	// Programming methods

    void SetLTSAddress(EV_PIN_PEC_MODE_DATA mode, int pin, const UTLGCellSupport &gcellid, unsigned8 value, const std::set<int> &sites);
	// Set period data for specified wftnameid and slice to specified value
    void SetPeriodLTSAddress(int wftnameid, const UTLDigitalSlice &slice, unsigned8 value);

	// Reading methods
	// Returns true if there is any data for specified pin
    bool IsValid(int pin) const;
	// Returns the imode for the specified pin and site
    EV_PIN_PEC_MODE_DATA GetIMode(int pin, int site) const;
	// Returns the data for specified pin and mode
    const XS_PinLUData &GetLTSAddress(int pin, EV_PIN_PEC_MODE_DATA mode) const;
	// Returns period LTSA data for specified slice
    const std::vector<unsigned8> &GetPeriodLTSAddress(const UTLDigitalSlice &slice) const;

private:
    int Cpgid;							// Namespace identifier that I belong to
    std::map<int, std::vector<XS_PinLUData> > Modes;		// Indexed by pin pgid, then by EV_PIN_PEC_MODE_DATA, contains XS_PinLUData
    std::map<UTLDigitalSlice, std::vector<unsigned8> > Period;	// Indexed by slice, then by wftnameid, contains period ltsa

    XS_TimeSetLookup();						// Disable
};

class XS_TSLookupManager{
   public:
        ~XS_TSLookupManager();

        // returns singleton instance
        static XS_TSLookupManager * Instance(); 

        // get PatternExec instance for pId, or create one if necessary
        XS_TimeSetLookup * GetTimeSetLookup(int cpgid);

   private:
        XS_TSLookupManager();

        static XS_TSLookupManager * m_instance;
        std::vector<XS_TimeSetLookup*>  tslookupArray;
};

#endif


