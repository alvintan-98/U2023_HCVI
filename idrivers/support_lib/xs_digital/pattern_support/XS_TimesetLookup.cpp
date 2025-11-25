//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_TimsetLookup.cpp
// Created: Oct 22, 2010
// Description:
//

#include "tester_config.h"

#include <XS_TimesetLookup.h>

// UOX inclded to use GetPinAttr

using namespace std;

// UPDATE UOX TEMPORARY to get this to compile.


// ***************************************************************************************
//     XS_TSLookupManager class
// ***************************************************************************************


XS_TSLookupManager* XS_TSLookupManager::m_instance = 0;    // static singleton pointer

XS_TSLookupManager::XS_TSLookupManager()
{
}

XS_TSLookupManager::~XS_TSLookupManager()
{
    for (std::vector<XS_TimeSetLookup*>::iterator iter(tslookupArray.begin()); iter != tslookupArray.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    tslookupArray.clear();
}

XS_TSLookupManager * XS_TSLookupManager::Instance()
{
    if (m_instance == NULL) {
        m_instance = new XS_TSLookupManager();
    }
    return m_instance;
}

// get pointer to XS_TimeSetLookup instance, or create one if missing
XS_TimeSetLookup* XS_TSLookupManager::
GetTimeSetLookup(int cpgid)
{
    if (cpgid < 0)
        return NULL;

    // if pId is beyond the array bounds, resize the array
    if (cpgid >= tslookupArray.size())
        tslookupArray.resize(cpgid + 1);

    // if needed, create an instance of XS_TimeSetLookup    
    if (tslookupArray[cpgid] == NULL)
        tslookupArray[cpgid] = new XS_TimeSetLookup(cpgid);

    return tslookupArray[cpgid];
}


// ***************************************************************************** 

static std::set<int> &xs_GetLoadedSiteSet()
{
    static std::set<int> LoadedSiteSet;
    static UTL::Sites CurrentLoadedSites;
    if (LoadedSiteSet.empty() || (CurrentLoadedSites != UTL::LoadedSites)) {
        LoadedSiteSet.clear();
        int nsites = 0;
        const UTL::SITE *loaded_sites = UTL_SiteInfo::GetLoadedSites(nsites);
        for (int ii = 0; ii < nsites; ii++)
            LoadedSiteSet.insert(loaded_sites[ii]);
        CurrentLoadedSites = UTL::LoadedSites;
    }
    return LoadedSiteSet;
}

XS_TimeSetLookup::
XS_TimeSetLookup(int cpgid) : Cpgid(cpgid), Modes(), Period()
{
}

XS_TimeSetLookup::
XS_TimeSetLookup(const XS_TimeSetLookup &ot) : Cpgid(ot.Cpgid), Modes(ot.Modes), Period(ot.Period)
{
}

XS_TimeSetLookup::
~XS_TimeSetLookup()
{
}

XS_TimeSetLookup &XS_TimeSetLookup::
operator=(const XS_TimeSetLookup &ot)
{
    Modes = ot.Modes;
    Period = ot.Period;
    return *this;
}
void XS_TimeSetLookup::
SetLTSAddress(EV_PIN_PEC_MODE_DATA mode, int pin, const UTLGCellSupport &gcellid, unsigned8 value, const std::set<int> &sites)
{
    if (pin >= 0) {
        if (mode >= Modes[pin].size())
            Modes[pin].resize(mode + 1);
        int cellid = gcellid.GetCellId();
        if (cellid >= 0) {
            if (cellid >= Modes[pin][mode].LU.size()) {
                UTLPatternNamespaceSupport ns(Cpgid);
                int max = ns.GetNumCellids(pin);
                if (cellid > max)
                    max = cellid + 1;
                Modes[pin][mode].LU.resize(max, 0xFF);
            }
            Modes[pin][mode].LU[cellid] = value;
            if (sites.empty())				// Loaded sites requested
                Modes[pin][mode].Sites = xs_GetLoadedSiteSet();
            else
                Modes[pin][mode].Sites = sites;
        }
    }
}

void XS_TimeSetLookup::
SetPeriodLTSAddress(int wftnameid, const UTLDigitalSlice &slice, unsigned8 value)
{
    if (wftnameid >= 0) {
        if (wftnameid >= Period[slice].size())
            Period[slice].resize(wftnameid + 1, 0xFF);
        Period[slice][wftnameid] = value;
    }
}

bool XS_TimeSetLookup::
IsValid(int pin) const
{
    std::map<int, std::vector<XS_PinLUData> >::const_iterator it1 = Modes.find(pin);
    return ((it1 != Modes.end()) && (it1 -> second.size() > 0)) ? true : false;
}
EV_PIN_PEC_MODE_DATA XS_TimeSetLookup::
GetIMode(int pin, int site) const
{
    std::map<int, std::vector<XS_PinLUData> >::const_iterator it1 = Modes.find(pin);
    if (it1 != Modes.end()) {
        for (int imode = 0; imode < it1 -> second.size(); imode++)
            if (it1 -> second[imode].Sites.find(site) != it1 -> second[imode].Sites.end())
                return EV_PIN_PEC_MODE_DATA(imode);
    }
    return EV_PIN_PEC_MODE_MAX;
}

const XS_PinLUData &XS_TimeSetLookup::
GetLTSAddress(int pin, EV_PIN_PEC_MODE_DATA mode) const
{
    std::map<int, std::vector<XS_PinLUData> >::const_iterator it1 = Modes.find(pin);
    if ((it1 != Modes.end()) && (it1 -> second.size() > mode))
        return it1 -> second[mode];
    static XS_PinLUData NIL;
    return NIL;
}

const std::vector<unsigned8> &XS_TimeSetLookup::
GetPeriodLTSAddress(const UTLDigitalSlice &slice) const
{
    std::map<UTLDigitalSlice, std::vector<unsigned8> >::const_iterator it1 = Period.find(slice);
    if (it1 != Period.end())
        return it1 -> second;
    static std::vector<unsigned8> NIL;
    return NIL;
}
