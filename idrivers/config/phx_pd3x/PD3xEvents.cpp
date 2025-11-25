/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/    
/*
 * History:
 *   02/10/20 athongkh
 *     Copied from ../phx_gx1/GX1Events.cpp@@/main/UTL_integration/U1909_integration/1
*/

#include "PD3xEvents.h" // Assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "instrument_generic/generic/Instrument.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "PD3xGlobals.h"

using namespace LTXC;
using namespace Phoenix;
using namespace PHX_PD3x;                   // for register definitions
using namespace SEG1;
using namespace SEG1::CPIN;
using namespace SEG1::PD3;

using PHX_PD3x::NUM_SEGMENTS;

namespace LTXC {
namespace PHX_PD3x {

//-----------------------------------------------------------------------------
namespace {
// _trigDly Should not be used. PAT_START_INST_T0 is programmed partly at init and partly in the cal applicator
enum { 
    MaxTrigDly = (PAT_START_INST_T0_DAT >> PAT_START_INST_T0_DAT_OFFSET)
};

// See comments in in CpiBasicUserEvAction.h about resource reservations

enum {
    PD3xUserX       = 8,
    PD3xPatCtlOffs  = 160 // 16 PD3xPatCtl events 4 per segment 160-175
};

// PD3x-specific:
const int UserActSegOffs[5] = {-1,  32,   48,   96,  112 }; // 8 per segment
const int UserGenSegOffs[5] = {-1,  40,   56,  104,  120 }; // 8 per segment
const int PatCtlSegOffs[5]  = {-1, 160,  164,  168,  172 }; // 4 per segment
const int PatBsySegOffs[5]  = {-1, 176,  177,  178,  179 }; // 1 per segment
const int FrameSegOffs[5]   = {-1, 184,  185,  186,  187 }; // 1 per segment

const Cosmos::BitMask _PatFailSegBitMask("180-183");

//  These valuses cause MA0_Slot3.PD3xPatCtl:EventSetup event already allocated, errors in PDBurstTestEUT
// const int FrameSegOffs[5]   = {-1, 180,  181,  182,  183 }; // 1 per segment
// const Cosmos::BitMask _PatFailSegBitMask("185-188");




enum {
    ecSeg1PatStart  = PD3xPatCtlOffs,  // In-  PatStart
    ecSeg1PatKill,                     // In-  PatKill
    ecSeg1PatResum,                    // In-  PatResume
    ecSeg1MTDResum                     // In-  MTDResume
};

// User Action
const Cosmos::BitMask _emptyBitMask;

const Cosmos::BitMask _Seg1UserActIds("32-39");
const Cosmos::BitMask _Seg2UserActIds("48-55");
const Cosmos::BitMask _Seg3UserActIds("96-103");
const Cosmos::BitMask _Seg4UserActIds("112-119");
const Cosmos::BitMask *_UserActIds[5] = {
    &_emptyBitMask, &_Seg1UserActIds, &_Seg2UserActIds, &_Seg3UserActIds, &_Seg4UserActIds };

// User Generator
const Cosmos::BitMask _Seg1UserGenIds("40-47");
const Cosmos::BitMask _Seg2UserGenIds("56-63");
const Cosmos::BitMask _Seg3UserGenIds("104-111");
const Cosmos::BitMask _Seg4UserGenIds("120-127");
const Cosmos::BitMask *_UserGenIds[5] = { &_emptyBitMask, &_Seg1UserGenIds, &_Seg2UserGenIds, &_Seg3UserGenIds, &_Seg4UserGenIds };

// Pattern control, busy, frame, and fail:
const Cosmos::BitMask _PD3xPatCtlIds("160-184");

const Cosmos::BitMask _PD3xAllIds(
    _Seg1UserActIds | _Seg1UserGenIds |
    _Seg2UserActIds | _Seg2UserGenIds |
    _Seg3UserActIds | _Seg3UserGenIds |
    _Seg4UserActIds | _Seg4UserGenIds | _PD3xPatCtlIds
);

const Cosmos::KeyToken &_kPatCtrl(Cosmos::KeyToken::get("Pattern", false));
const Cosmos::KeyToken &_kUsrCtrl(Cosmos::KeyToken::get("User", false));
const Cosmos::PooledString _pHwEvent("HwEvent");
const Cosmos::PooledString _pFlGroup("FailGroup");
const Cosmos::PooledString _pUserEv("User");
const Cosmos::PooledString _pDly("Delay");

// ------------------------------
// 0x000 = Pattern input events
// ------------------------------
Cosmos::TokenCodeSet patECmds(false);  // CodeSet for PatternControl Sync event.
const Cosmos::TokenCode _ePStrA("PatStart",  ecSeg1PatStart&3, patECmds);
const Cosmos::TokenCode _ePStpA("PatStop",   ecSeg1PatKill&3,  patECmds);
const Cosmos::TokenCode _ePKilA("PatKill",   ecSeg1PatKill&3,  patECmds);
const Cosmos::TokenCode _ePResA("PatResume", ecSeg1PatResum&3, patECmds);
const Cosmos::TokenCode _ePStrB("Start",     ecSeg1PatStart&3, patECmds);
const Cosmos::TokenCode _ePStpB("Stop",      ecSeg1PatKill&3,  patECmds);
const Cosmos::TokenCode _ePKilB("Kill",      ecSeg1PatKill&3,  patECmds);
const Cosmos::TokenCode _ePResB("Resume",    ecSeg1PatResum&3, patECmds);
const Cosmos::TokenCode _eMResA("MTDResume", ecSeg1MTDResum&3, patECmds);

Cosmos::TokenCodeSet msyncCmds(false);// CodeSet for MoonSync Opcode event.
const Cosmos::TokenCode _eMoonA("MoonAlign",      0x004, msyncCmds);
const Cosmos::TokenCode _eMoonC("ClearMoonCount", 0x005, msyncCmds);

// ------------------------------
// 0x010 = Pattern output events
// ------------------------------
Cosmos::TokenCodeSet patEGens(false);// CodeSet for PatternControl Sync event.
const Cosmos::TokenCode _ePBsyA("PatBusy",   0x010, patEGens);
const Cosmos::TokenCode _ePDonA("PatDone",   0x010, patEGens);
const Cosmos::TokenCode _ePBsyB("Busy",      0x010, patEGens);
const Cosmos::TokenCode _ePDonB("Done",      0x010, patEGens);
const Cosmos::TokenCode _ePFram("Frame",     0x011, patEGens);
const Cosmos::TokenCode _ePUSFm("USeqFrame", 0x012, patEGens);

// ------------------------------
// 0x020 = Pattern Fail events
// ------------------------------
Cosmos::TokenCodeSet patFCodes(false);// CodeSet for PatternControl Sync event.
const Cosmos::TokenCode _ePFalS("SequentialFail", 0x020, patFCodes); // F0 line

// ------------------------------
// 0x040 = User events
// ------------------------------
Cosmos::TokenCodeSet usrEvCodes(false); // CodeSet for io user events.
const Cosmos::TokenCode _eUsrX("UserX",  0x048, usrEvCodes);
const Cosmos::TokenCode _eUsrY("UserY",  0x049, usrEvCodes);
const Cosmos::TokenCode _eUsr0("User0",  0x040, usrEvCodes);
const Cosmos::TokenCode _eUsr1("User1",  0x041, usrEvCodes);
const Cosmos::TokenCode _eUsr2("User2",  0x042, usrEvCodes);
const Cosmos::TokenCode _eUsr3("User3",  0x043, usrEvCodes);
const Cosmos::TokenCode _eUsr4("User4",  0x044, usrEvCodes);
const Cosmos::TokenCode _eUsr5("User5",  0x045, usrEvCodes);
const Cosmos::TokenCode _eUsr6("User6",  0x046, usrEvCodes);
const Cosmos::TokenCode _eUsr7("User7",  0x047, usrEvCodes);

Cosmos::TokenCodeSet ioEvCodes(patECmds, usrEvCodes); // CodeSet for Input/Output events.
Cosmos::TokenCodeSet patOpCods(patECmds, msyncCmds); // CodeSet for Opcode events.
Cosmos::TokenCodeSet patFSet(patOpCods, patEGens, patFCodes, usrEvCodes); // CodeSet for Pattern control.

// The ActionCreator for the PD3x pattern control Events.
class PatControlEvAcc : public Core::EventLink::ActionCreator {
public: 
    PatControlEvAcc(): ActionCreator("PD3x:PatControlEvAcc") {}
    ~PatControlEvAcc() {}
    void createAction(Core::EventMessage&, Core::EventLink&, 
        const Core::EventLink::Capability&, bool actNGen,
        const Core::EventMessage::Intent&) const;
    void applicableResources(Core::Resource&, const Core::InstrumentInfo&,
        const Core::EventLink::Capability&) const;
    const Cosmos::TokenCode *matchUserIntent(const Core::EventMessage::Intent&,
        const Core::EventLink::Capability&) const;
private: // Disallow copies of any kind.
    PatControlEvAcc(const PatControlEvAcc&);
    PatControlEvAcc &operator=(const PatControlEvAcc&);
};
//-----------------------------------------------------
PatControlEvAcc _patCtlEvAcc; // A static <singleton> object.
}

//-----------------------------------------------------------------------
// Called for each slot; breaks up the request into one or more segment action objects;
// each action object is independent and independently added to the EventMessage.
void PatControlEvAcc::createAction(Core::EventMessage &msg, Core::EventLink &lnk, 
    const Core::EventLink::Capability &evCap, bool actNGen,
    const Core::EventMessage::Intent &utt) const
{
    if (&evCap.getActionCreator() != this) return; // Not our capability, nothing to do.
    const Cosmos::TokenCode *tCode(matchUserIntent(utt, evCap));
    if (!tCode) return;// No match, nothing to do.

    Phoenix::ImaEvent     &iMsg(static_cast<Phoenix::ImaEvent&>(msg));
    Phoenix::CpiEventLink &iLnk(static_cast<Phoenix::CpiEventLink&>(lnk));
    Core::Resource dBus(iLnk.getInstrInfo().getRsrcId());

    for (int segNum = 1; segNum <= NUM_SEGMENTS; ++segNum) { 

        Core::RegisterBus &segBus(iLnk.getInstrInfo().getInstr().getRegisterBusByIndex(segNum));
        Core::Resource segRsrc(segBus.getRsrcId());
        segRsrc &= utt.getResource();
        if (segRsrc.empty()) {
            continue; // to next segNum
        }

        if (!segBus.statusItemExists("PAT_BUSY"))
            continue;
        const Core::HwStatus::ItemPtr bsy(segBus.getStatusItem("PAT_BUSY"));
        if ( !bsy.valid())
            continue;

        if      (tCode->code() & 0x40)                                                   { msg.addAction(new PD3xUserEv  (*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum),                actNGen); } // 0x04x = User events
        else if (tCode->code() == _ePStrA.code())                                        { msg.addAction(new PD3xPatStart(*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum),                actNGen); } // 0x000 = PatStart input
        else if ((tCode->code() == _eMoonA.code()) || (tCode->code() == _eMoonC.code())) { msg.addAction(new PD3xMoonSync(*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum),                actNGen); } // "MoonAlign"
        else if (tCode->code() < 0x10)                                                   { msg.addAction(new PD3xPatCtl  (*tCode, actNGen, segRsrc, utt, iMsg, iLnk, segNum),                actNGen); } // Other pattern Inputs: 0x002=PatStop, 0x003=PatResume
        else if (tCode->code() == 0x10)                                                  { msg.addAction(new PD3xPatBusy         (actNGen, segRsrc, utt, iMsg, iLnk, segNum),                actNGen); } // 0x010 = PatBusy
        else if ((tCode->code() == 0x11) || (tCode->code() == 0x12))                     { msg.addAction(new PD3xPatFrame        (actNGen, segRsrc, utt, iMsg, iLnk, segNum, tCode->code()), actNGen); } // 0x011 = Frame, 0x012 = USeqFrame
    }
    if (tCode->code() & 0x20)  {
        // 0x20 = Pattern Fail events
        int segMask = 0;
        Core::Resource res(utt.getResource());
        res &= dBus;
        for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr)
            segMask |= (1 << (segItr.getFirstResourceItem().getInstrRelativeId() / MAX_RESOURCES_PER_SEGMENT)); // 80 channels per segment on PD3x
        msg.addAction(new PD3xPatFail (*tCode, actNGen, res, utt, iMsg, iLnk, segMask), actNGen);
    }
}

// Called for each slot; Returns one resource from each segment.
void PatControlEvAcc::applicableResources(Core::Resource &rsrc, const Core::InstrumentInfo &iInfo,
    const Core::EventLink::Capability &evCap) const
{
    if (&evCap.getActionCreator() != this) 
        rsrc -= rsrc;// Set to null resource group.
    else {
        rsrc &= iInfo.getRsrcId();
        if (rsrc.empty()) {
            return;
        }

        // Get the first resource out of each segment
        Core::Resource retVal;
        for (int segNum = 1; segNum <= NUM_SEGMENTS; ++segNum) {

            Core::RegisterBus &segBus(iInfo.getInstr().getRegisterBusByIndex(segNum));
            Core::Resource segRsrc(segBus.getRsrcId());
            segRsrc &= rsrc;
            if (segRsrc.empty()) {
                continue; // to next segNum
            }

            const Core::HwStatus::ItemPtr bsy(segBus.getStatusItem("PAT_BUSY"));
            if ( !bsy.valid())
                continue;

            Core::RsrcItemIter rItr(segRsrc);
            if (!rItr.atEnd()) {
                retVal += (*rItr); // Add the first resource from the segment
            }
        }
        rsrc = retVal;
    }
}

const Cosmos::TokenCode *PatControlEvAcc::matchUserIntent(const Core::EventMessage::Intent &utt,
    const Core::EventLink::Capability &evCap) const
{
    if (evCap.getKey() != _kPatCtrl) return 0; // Only match with our registered capability set.

    Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
    aItr = utt.getAttributes().find(Cosmos::PooledString(_kPatCtrl.getName().c_str()));
    if (aItr != utt.getAttributes().end()) { // Allow definition as: Pattern=<Code>.
        if (aItr->second.empty()) return 0; // No value name.
        return patFSet.find(aItr->second.begin()->cString());
    }
    aItr = utt.getAttributes().find(_pFlGroup);
    if (aItr != utt.getAttributes().end()) { // Allow definition as: FailGroup=<FCode>.
        if (aItr->second.empty()) return 0; // No value name.
        return patFCodes.find(aItr->second.begin()->cString());
    }
    aItr = utt.getAttributes().find(_pUserEv);
    if (aItr != utt.getAttributes().end()) { // Allow definition as: User=<UserEv>.
        if (aItr->second.empty()) return 0; // No value name.
        return usrEvCodes.find(aItr->second.begin()->cString());
    }
    // Check for attribute: HwEvent=<Code>.
    aItr = utt.getAttributes().find(_pHwEvent);
    if (aItr == utt.getAttributes().end()) return 0;// Not defined.
    if (aItr->second.empty()) return 0; // No value name.
    // Allow intentName to be Pattern; with attribute: HwEvent=<Code>.
    if (_kPatCtrl == utt.getName().cString())
        return patFSet.find(aItr->second.begin()->cString());
    // Allow intentName to be User; with attribute: HwEvent=<User#>.
    if (_kUsrCtrl == utt.getName().cString())
        return usrEvCodes.find(aItr->second.begin()->cString());
    return 0;
}

//-----------------------------------------------------------------------
// Called once per slot
void PD3xEvent::registerToLink(Phoenix::CpiEventLink &link)
{
    Core::EventLink::CapabilitySet caps;
    Core::EventLink::Capability::AttributeTable atTbl;
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=Event;")
    +_pHwEvent.cString()+"="+ioEvCodes.list()));
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor;Type=OpCode;Delay=327.675uS;")
    +_pHwEvent.cString()+"="+patOpCods.list()));
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Busy;")
    +_pHwEvent.cString()+"="+patEGens.list()));
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Actor,Generator;Type=Fail;")
    +_pFlGroup.cString()+"="+patFCodes.list()));
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;")
    +_pUserEv.cString()+"="+usrEvCodes.list()));
    atTbl.push_back(Core::EventLink::Capability::parseAtMap(std::string("Class=Generator;Type=Event;PatternTriggersPerSegment=Trig8;")));
    caps.insert(Core::EventLink::Capability(_kPatCtrl, atTbl, _patCtlEvAcc));
    link.addCapabilities(caps);
    link.addManagedEventIds(_PD3xAllIds);
}

//-----------------------------------------------------------------------
// PD3xEvent objects (and derived objects), are one-per-segment.
// The passed=in resource never applies to multiple segments
PD3xEvent::PD3xEvent(const Core::Resource &rsrc, bool isActor, const Core::EventMessage::Intent &utt,
    Phoenix::ImaEvent &msg, CpiEventLink &lnk, int segNum)
    :
    Action(utt, rsrc), _instrLink(lnk), _parMsg(msg), _actNGen(isActor), _segNum(segNum),
    _actionBus(rsrc.getFirstResourceItem().getRegisterBus()),
    _allocCount(lnk.getEvCounter(msg,segNum))
    
{
}

PD3xEvent::~PD3xEvent()
{
}

void PD3xEvent::configure()
{
    _parMsg.setType(neededType());
}

bool PD3xEvent::validate(std::ostream &errDetail)
{
    if (validMode() && (_parMsg.getType() == neededType()))
        return false;

    errDetail<<"Conflicting type request."
        <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
        <<" is "<<(_actNGen?"actor(":"generator(")<<_parMsg.typeName()
        <<"), Intent["<<getIntent().getName()
        <<"] requires "<<(validMode()?"(":(_actNGen?"generator(":"actor("))
        <<_parMsg.typeName(neededType())<<") ";
    return true;
}

void PD3xEvent::setup(Core::HWContext &hwc)
{
}

void PD3xEvent::re_arm(Core::HWContext &hwc)
{
}

void PD3xEvent::release(Core::HWContext&)
{
}

//-----------------------------------------------------------------------
PD3xPatCtl::PD3xPatCtl(const Cosmos::TokenCode &evId, bool isActor, const Core::Resource &rsrc,
    const Core::EventMessage::Intent &utt, 
    Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum)
    :
    PD3xEvent(rsrc, isActor, utt, msg, lnk, segNum), _evId(evId.code()&7), _trigDly(0),
    _allocId(-1), _lnkEv(-1)
{
}

PD3xPatCtl::~PD3xPatCtl()
{
}

int PD3xPatCtl::getHwId() const
{
    if (_allocId < 0) return _allocId;
    return _allocId & 3;
}

// Returns the LSB of the PAT_START_INST_T0 register; 5nS nominal (at clockRef50 = 50MHz)
double PD3xPatCtl::getTrigDlyLsb() const
{
    double masterPeriod = 1.0/Core::TesterBusIf().getMasterClockFreq(); // ~20nS
    return masterPeriod / 4.0; // ~5nS
}

void PD3xPatCtl::configure()
{
    Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
    aItr = getIntent().getAttributes().find(_pDly);
    if (aItr != getIntent().getAttributes().end()) {
        if (aItr->second.empty())
            _trigDly = -1; // Force validate err if no value.
        else 
            _trigDly = (int) (Cosmos::SecondsValue(aItr->second.begin()->cString(), -1) / getTrigDlyLsb());
    }

    // Setting Msg type deferred to validation time. Allow others to code to opcode / event.
}

int PD3xPatCtl::neededType() const
{
    if ((_trigDly > 0) || (_parMsg.getType() != ImaEvent::EOpEvent)) {
        // OK to use the "Seg1" enums, because we are only looking at the 3 LSB'a
        if      ((_evId & 3) == (ecSeg1PatStart&3)) return ImaEvent::EOpStart;
        else if ((_evId & 3) == (ecSeg1PatResum&3)) return ImaEvent::EOpResume;
        else if ((_evId & 3) == (ecSeg1MTDResum&3)) return ImaEvent::EOpResume;
        else if ((_evId & 3) == (ecSeg1PatKill &3)) return ImaEvent::EOpStop;
    }
    return ImaEvent::EOpEvent;// Direct event sticks once set.
}

bool PD3xPatCtl::validate(std::ostream &errDetail)
{
    if (_parMsg.getType() == ImaEvent::EOpUnalloc) { // If unallocated, set to Opcode style event.
        // OK to use the "Seg1" enums, because we are only looking at the 3 LSB'a
        if      ((_evId & 3) == (ecSeg1PatStart&3)) _parMsg.setType(ImaEvent::EOpStart);
        else if ((_evId & 3) == (ecSeg1PatResum&3)) _parMsg.setType(ImaEvent::EOpResume);
        else if ((_evId & 3) == (ecSeg1MTDResum&3)) _parMsg.setType(ImaEvent::EOpResume);
        else if ((_evId & 3) == (ecSeg1PatKill &3)) _parMsg.setType(ImaEvent::EOpStop);
    }
    bool err(PD3xEvent::validate(errDetail));
    if ((_trigDly < 0) || (_trigDly > MaxTrigDly)) {
        _trigDly = 0;
        std::string dstr("<-->");
        Core::EventMessage::Intent::AttributeMap::const_iterator aItr;
        aItr = getIntent().getAttributes().find(_pDly);
        if (aItr != getIntent().getAttributes().end() && !aItr->second.empty())
            dstr = aItr->second.begin()->cString();
        errDetail<<"Invalid delay value. Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
            <<"', Intent["<<getIntent().getName()<<"] Delay='"<<dstr
            <<"', Max="<<Cosmos::SecondsValue(static_cast<double>(MaxTrigDly)*getTrigDlyLsb())<<" ";
        err = true; 
    }
    return err;
}

void PD3xPatCtl::setup(Core::HWContext &hwc)
{
    _lnkEv   = -1;
    bool isMTDResume = (_evId == (ecSeg1MTDResum & 3)) ? true : false;
    int realId = isMTDResume ? (ecSeg1PatResum & 3) : _evId;
    _allocId = realId + PatCtlSegOffs[_segNum];
    if ( !_instrLink.registerId(_allocId)) {
        std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
               <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
               <<", Segment "<<_segNum;
        _allocId = -1;
        COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
            (_instrLink.getInstrInfo().getIndexName()+
            ".PD3xPatCtl:EventSetup event already allocated."), detail.str());
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_actionBus);
    int link(_instrLink.evLinkId());
    int eopc(_parMsg.getType());
    if (eopc != ImaEvent::EOpEvent)
    {
        // _trigDly is an integer number of 5nS LSB's (at 50Mhz MasterClock)
        // PAT_START_INST_T0 should not be written here. There are two fields, the DAT field is
        // a hard coded (in PD3xBoardSection selfInit())
        // value which is characterized as the difference in time of pipeline stages between DPIN and PD3x
        // The second field, is the PD3x slot to slot difference, which is handled by the PD3xCal Applicator
        // reg.write(PAT_START_INST_T0, (_trigDly << PAT_START_INST_T0_DAT_OFFSET) & PAT_START_INST_T0_DAT);
        // Write the associate OPID for the associated PTR.
        reg.write(EVMAP, (EVMAP_PTR_WE  | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) |
            EVMAP_OPID_WE | ((_parMsg.getHwId()  << EVMAP_OPID_OFFSET) & EVMAP_OPID)));
    }
    else
    { // Event type control, setup it up.
        _lnkEv = _parMsg.getLinkId(link);
        if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
            _lnkEv = _allocCount.allocateEv(true); // Pat control is always an action event.
            if (_lnkEv >= 0) // Inform parent of our linkEv mapping.
                _parMsg.setLinkId(link, (_lnkEv & 0x7));
            else {
                std::stringstream detail;
                detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
                    <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
                    <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
                    <<", Segment "<<_segNum;
                COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
                    (_instrLink.getInstrInfo().getIndexName()+
                    ".PD3xPatCtl:EventSetup event already allocated."), detail.str());
            }
        }
        if (_lnkEv >= 0) // Map Link event0-7 to segment interface 0-3
        {
            unsigned int data = 
            EVMAP_PTR_WE | ((realId <<EVMAP_PTR_OFFSET) & EVMAP_PTR) |
            EVMAP_EV_WE  | ((_lnkEv<<EVMAP_EV_OFFSET) & 7 & EVMAP_EV);
            reg.write(EVMAP, data);
        }
    }
    if (isMTDResume)
        reg.write(RESUME_CSR, RESUME_CSR_MOON_WE);// disconnect moon counter from resume
    else if (_evId == (ecSeg1PatResum & 3))
        reg.write(RESUME_CSR, RESUME_CSR_MOON_WE | RESUME_CSR_MOON);// connect moon counter to resume
    hwc.usDelay() |= reg.getTag(0).get();
}

void PD3xPatCtl::release(Core::HWContext &hwc)
{
    if (_allocId == -1) return;  // not registered for this instance, return
    _instrLink.releaseId(_allocId);
    _allocCount.releaseEv(_lnkEv);
    _lnkEv = _allocId = -1;

    Core::Register &reg(hwc.getRegister());
    // Turn off enable, clear Opc&Dly
    reg.setRegisterBus(_actionBus);
    int eopc(_parMsg.getType());
    if (eopc != ImaEvent::EOpEvent) // Clear OPID to 0
        reg.write(EVMAP, (EVMAP_PTR_WE | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) | EVMAP_OPID_WE));

    hwc.usDelay() |= reg.getTag(0).get();
}

void PD3xPatCtl::describeMapping(std::ostream &ostr) const
{
    ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()<<"."<<_segNum;
    if (_parMsg.getType() == ImaEvent::EOpEvent)
        ostr<<"(E"<<(_lnkEv&7);
    else
        ostr<<"(opc"<<(int)(_parMsg.getType()&0xf);
    // OK to use the "Seg1" enums, because we are only looking at the 3 LSB'a
    if      ((_allocId & 3) == (ecSeg1PatStart&3))  ostr<<"=pStr)";
    else if ((_allocId & 3) == (ecSeg1PatResum&3))  ostr<<"=pRes)";
    else if ((_allocId & 3) == (ecSeg1MTDResum&3))  ostr<<"=mRes)";
    else if ((_allocId & 3) == (ecSeg1PatKill &3))  ostr<<"=Kill)";
    else ostr<<"=x)";
}

//-----------------------------------------------------------------------
PD3xPatStart::PD3xPatStart(const Cosmos::TokenCode &evId, bool isActor, const Core::Resource &rsrc,
    const Core::EventMessage::Intent &utt, ImaEvent &msg, CpiEventLink &lnk, int segNum)
    :
    PD3xPatCtl(evId,isActor,rsrc,utt,msg,lnk,segNum),
    patBusy(rsrc.getRegisterBus().getStatusItem("PAT_BUSY"))
{
}

PD3xPatStart::~PD3xPatStart()
{
}

void PD3xPatStart::re_arm(Core::HWContext &hwc)
{
    if (!patBusy.valid())
        return;

    int idNum = PatBsySegOffs[_segNum];
    if (patBusy->isSet())
        _instrLink.registerId(idNum);
    else
        _instrLink.releaseId (idNum);
}

void PD3xPatStart::doCpuPostAction(Core::HWContext &hwc)
{
    if (!patBusy.valid()) 
        return;

    int idNum = PatBsySegOffs[_segNum];
    _instrLink.registerId(idNum);
}

//-----------------------------------------------------------------------
PD3xMoonSync::PD3xMoonSync(const Cosmos::TokenCode &t, bool a, const Core::Resource &r,
    const Core::EventMessage::Intent &i, Phoenix::ImaEvent &e, CpiEventLink &lnk, int segNum)
    :
    PD3xEvent(r,a,i,e,lnk,segNum), _tcode(t.code())
{
}

PD3xMoonSync::~PD3xMoonSync()
{
}

void PD3xMoonSync::configure()
{
    PD3xEvent::configure();
    _parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

bool PD3xMoonSync::validate(std::ostream &errDetail)
{
    if (PD3xEvent::validate(errDetail)) 
        return true; // Log type issues first.

    if (_parMsg.getLinkId(0) == _tcode)
        return false;  // We are ok to go.

    errDetail<<"Conflicting MSync operand type request."
        <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
        <<" needs typeCode "<<_tcode<<", actual="<<_parMsg.getLinkId(0)<<" ";
    return true;
}

void PD3xMoonSync::setup(Core::HWContext &hwc)
{
    _parMsg.setLinkId(0, _tcode); // Set linkId[0] to our required MSync id type.
}

int PD3xMoonSync::getHwId() const
{ // Non allocated event, no HW resources required.
    //  Our object exist only to perform the PreAction / PostAction 
    return 0;
}

void PD3xMoonSync::describeMapping(std::ostream&) const 
{ // Nothing to describe.
}

void PD3xMoonSync::doCpuPreAction(Core::HWContext &hwc)
{ 
    Core::Register &reg(hwc.getRegister());// Enable MoonAlign sync to this segment.
    reg.setRegisterBus(_actionBus);
    if (_tcode == _eMoonA.code()) 
        reg.write(MOON_REF50_CNT, (MOON_REF50_CNT_MSYNC_EN_WE | MOON_REF50_CNT_MSYNC_EN));
    else
        reg.write(PAT_START_MOON_CNT, (PAT_START_MOON_CNT_MSYNC_EN_WE | PAT_START_MOON_CNT_MSYNC_EN));

    hwc.usDelay() |= reg.getTag(0).get();
}

void PD3xMoonSync::doCpuPostAction(Core::HWContext &hwc)
{
    // PD3x MSync enables auto-clear, no need to write any HW.
}

//-----------------------------------------------------------------------
PD3xPatBusy::PBusy::PBusy(const Core::Resource &rsrc, Phoenix::CpiEventLink &lnk, int segNum)
    :
    Item("PD3xBusyWait"), _instrLink(lnk), _segNum(segNum),
    patBusy(rsrc.getRegisterBus().getStatusItem("PAT_BUSY")), _active(false)
{
}

PD3xPatBusy::PBusy::~PBusy()
{
}

void PD3xPatBusy::PBusy::arm(Core::HWContext &hwc)
{
    _active = patBusy.valid();
}

Core::HwStatus::Condition PD3xPatBusy::PBusy::activeState() const
{ // Active is only initiated by idAllocation (activation from PD3xPatStart action).
    if (!_active)
        return Core::HwStatus::IsClear;
    int idNum = PatBsySegOffs[_segNum];
    if (_instrLink.idAllocated(idNum))
        return Core::HwStatus::IsSet;
    return Core::HwStatus::IsClear;
}

bool PD3xPatBusy::PBusy::isSet() const
{ // Do not look at status unless Pattern started.
    if (!_active)
        return false;

    int idNum = PatBsySegOffs[_segNum];
    if (_instrLink.idAllocated(idNum)) {
        if (patBusy->isSet())
            return true;
        _instrLink.releaseId(idNum); // Clear started & active flag.
        _active = false;
    }
    return false;
}

bool PD3xPatBusy::PBusy::operator==(const Item &itm) const
{
    const PD3xPatBusy::PBusy *rhs(dynamic_cast<const PD3xPatBusy::PBusy*>(&itm));
    if (!rhs) return false;
    return &rhs->_instrLink == &_instrLink && rhs->patBusy.get() == patBusy.get();
}

PD3xPatBusy::PD3xPatBusy(bool isActor, const Core::Resource &rsrc, const Core::EventMessage::Intent &utt,
    Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum)
    :
    PD3xEvent(rsrc,isActor,utt,msg,lnk,segNum), _busy(new PBusy(rsrc, lnk, segNum))
{
}

PD3xPatBusy::~PD3xPatBusy()
{
}

int PD3xPatBusy::getHwId() const
{
    return 0;
}

void PD3xPatBusy::re_arm(Core::HWContext &hwc)
{
    _busy->arm(hwc);
}

Core::HwStatus::Event PD3xPatBusy::getCpuStatus()
{
    return Core::HwStatus::Event(_busy.get(), _busy->activeState());
}

void PD3xPatBusy::describeMapping(std::ostream&) const
{
}

//-----------------------------------------------------------------------
PD3xPatFail::PD3xPatFail(const Cosmos::TokenCode &failId, bool isActor, const Core::Resource &rsrc,
    const Core::EventMessage::Intent &utt, 
    Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum)
    :
    PD3xEvent(rsrc, isActor, utt, msg, lnk, segNum), _fcode(failId.code() & 3), _allocId(-1)
{
}

PD3xPatFail::~PD3xPatFail()
{
}

int PD3xPatFail::getHwId() const
{
    if (_allocId < 0) return _allocId;
    return _allocId & 1;
}

static const char *getGlobalLocalStr(bool  is_local)
{
    return is_local?"Local Fail":"Global Fail";
}

void PD3xPatFail::setup(Core::HWContext &hwc)
{
    bool is_local_fail = _parMsg.getSlots().isSingle();
    _allocId = _instrLink.allocateId(_PatFailSegBitMask, is_local_fail);
    if (_allocId < 0) {
        std::stringstream detail;
        detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
              <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
              <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
              <<", "<<getGlobalLocalStr(is_local_fail);
        COSMOS_USER_THROW(Core::EventAllocationError, 
             (_instrLink.getInstrInfo().getIndexName()+
             ".PD3xPatFail:Setup failbit already allocated."), detail.str());
    }
    if (!is_local_fail && ((_allocId & 3) > 1)) {// Global fails can only be in fail bus 0 or 1 (160, 161)
        std::stringstream detail;
        detail<<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()<<" ("<<_allocId
              <<"), Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
              <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
              <<", "<<getGlobalLocalStr(is_local_fail);
        _allocId = -1;
        COSMOS_USER_THROW(Core::EventAllocationError, 
            (_instrLink.getInstrInfo().getIndexName()+
            ".PD3xPatFail:Setup greater than 2 global fails per slot."), detail.str());
    }
    if ((_allocId & 3) < 2)
        _parMsg.setFailGroup(_instrLink, _allocId & 3); // Only report event switch connections

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_instrLink.getInstrInfo().getInstr().getRegisterBusByIndex(0));// EFAILXP is in seg0
    reg.write(SEG0::CPIN4::EFAILXP, (0x10 | _segNum) << (8 * (_allocId & 3)));
}

void PD3xPatFail::release(Core::HWContext &hwc)
{
    if (_allocId == -1) return;  // not registered for this instance, return
    _instrLink.releaseId(_allocId);
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_instrLink.getInstrInfo().getInstr().getRegisterBusByIndex(0));// EFAILXP is in seg0
    reg.write(SEG0::CPIN4::EFAILXP, 0x10 << (8 * (_allocId & 3)));
    _allocId = -1;
}

void PD3xPatFail::describeMapping(std::ostream& ostr) const
{
    ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()<<"=F"<<(_allocId & 3)<<"(";
    if ((_allocId & 3) < 2)
        ostr<<"G)";
    else
        ostr<<"L)";
}

//-----------------------------------------------------------------------
PD3xUserEv::PD3xUserEv(const Cosmos::TokenCode &evId, bool ag, const Core::Resource &rsrc,
    const Core::EventMessage::Intent &itt,
    Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum)
    :
    PD3xEvent(rsrc, ag, itt, msg, lnk, segNum), _usrId(evId.code()&0xf), _allocId(-1), _lnkEv(-1)
{
}

PD3xUserEv::~PD3xUserEv()
{
}

int PD3xUserEv::getHwId() const
{
  if (_allocId < 0) return _allocId;
  return _allocId & 7; // Return the assigned ID 0-7 for the slot interface.
}

void PD3xUserEv::createErrDetails(std::stringstream& detail)
{
    
    detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
	   <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
	   <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
	   <<", Segment "<<_segNum
	   <<", MaxLines="<< _allocCount.limit();
}

void PD3xUserEv::setup(Core::HWContext &hwc)
{
    _lnkEv   =  -1;
    _allocId = _usrId + (_actNGen ? UserActSegOffs[_segNum] : UserGenSegOffs[_segNum]);
    if (_usrId & PD3xUserX) {
        bool topDown(_usrId & 1); // false(0) allocate lo->hi, true(1) allocate hi->lo
        _allocId = _actNGen ? _instrLink.allocateId(*_UserActIds[_segNum], topDown) : _instrLink.allocateId(*_UserGenIds[_segNum], topDown);
        if (_allocId < 0) {
	    std::stringstream detail;
	    createErrDetails(detail);
            COSMOS_USER_THROW(Core::NoAvailableEvents, 
                (_instrLink.getInstrInfo().getIndexName()+
                ".PD3xPatCtl:EventSetup no available events."), detail.str());
        }
    }
    else if (!_instrLink.registerId(_allocId)) {
        _allocId = -1;
        std::stringstream detail;
	createErrDetails(detail);
        COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
            (_instrLink.getInstrInfo().getIndexName()+
            ".PD3xPatCtl:EventSetup event already allocated."), detail.str());
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_actionBus);

    bool err(false);
    if (_actNGen) { // Setup action based on input event from EVS.
        int link(_instrLink.evLinkId());
        _lnkEv = _parMsg.getLinkId(link);
        if (_lnkEv < 0) { // Allocate eventLink id, 0-7 from instrument.
            _lnkEv = _allocCount.allocateEv(true);
            if (_lnkEv < 0) err = true;
            else // Inform parent of our linkEv mapping.
            _parMsg.setLinkId(link, (_lnkEv & 0x7));
        }
        if (_lnkEv >= 0) {
            reg.write(CPIN::EVMAP, CPIN::EVMAP_PTR_WE | (_allocId&7)<<CPIN::EVMAP_PTR_OFFSET |
            CPIN::EVMAP_EV_WE  | (_lnkEv  &7)<<CPIN::EVMAP_EV_OFFSET);
        }
    }
    else { // Setup to generate an event to the EVS.
        if (_parMsg.getGenId() < 0) { // Not assigned yet, be first to take responsibility.
            _lnkEv = _allocCount.allocateEv(false); // Allocate a generation event.
            if (_lnkEv < 0) err = true; // Out of allocatable events.
            else {
                _parMsg.setGenId(_instrLink, (_lnkEv & 0x7));

                // Map Segment user event to Link event0-7.
                reg.write(CPIN::EVMAP,
                CPIN::EVMAP_PTR_WE  | (_allocId&7)<<CPIN::EVMAP_PTR_OFFSET |
                CPIN::EVMAP_OUT     |
                CPIN::EVMAP_EV_WE   | (_lnkEv  &7)<<CPIN::EVMAP_EV_OFFSET);
            }
        }
    }
    hwc.usDelay() |= reg.getTag(0).get();

    if (err) {
        _allocId = -1;
        std::stringstream detail;
	createErrDetails(detail);
        COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
            (_instrLink.getInstrInfo().getIndexName()+
            ".PD3xPatCtl:EventSetup event already allocated."), detail.str());
    }
}

void PD3xUserEv::release(Core::HWContext &hwc)
{
    if (_allocId == -1) return;  // not registered for this instance, return
    _instrLink.releaseId(_allocId);
    _allocCount.releaseEv(_lnkEv);
    _lnkEv = _allocId = -1;
}

void PD3xUserEv::describeMapping(std::ostream &ostr) const
{
    if (!_actNGen) { // generate event
      ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
          <<"(u"<<(int)(_allocId&7)<<"."<<_segNum<<"=";
      if (_lnkEv < 0) ostr<<"x)";
      else ostr <<"E"<<(_lnkEv&7)<<")";
    }
    else { // action event
        ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()
        <<"(E"<<(_lnkEv&7)<<"=u"<<(int)(_allocId&7)<<"."<<_segNum<<")";
    }
}

//-----------------------------------------------------------------------

PD3xPatFrame::PD3xPatFrame(bool isActor, const Core::Resource &rsrc, const Core::EventMessage::Intent &utt,
    Phoenix::ImaEvent &msg, Phoenix::CpiEventLink &lnk, int segNum, int fCode)
    :
    PD3xEvent(rsrc, isActor, utt, msg, lnk, segNum), _shrId(0), _fcode(fCode)
{
}

PD3xPatFrame::~PD3xPatFrame()
{
}

// In setup we report our segement to the link so we can see what other segments on this
// board are in the same frame group. We program the SHRID (shared id) in the setupFinalize
// method below.
void PD3xPatFrame::setup(Core::HWContext&)
{
    _shrId = 0;
    int idNum = FrameSegOffs[_segNum];
    if (idNum == -1) return;  // not registered for this instance, return
    if (!_instrLink.registerId(idNum)) {
        _shrId = -1;// indicates error
        std::stringstream detail;
        detail <<"Event["<<_parMsg.getUid()<<"]:"<<_parMsg.getName()
               <<", Intent["<<getIntent().getName()<<(_actNGen?"]:Act=":"]:Gen=")<<_parMsg.typeName()
               <<", Slot="<<_instrLink.getInstrInfo().getSlotId()
               <<", Segment "<<_segNum;
        COSMOS_USER_THROW(Core::EventAlreadyAllocated, 
            (_instrLink.getInstrInfo().getIndexName()+
        ".PD3xPatCtl:EventSetup event already allocated."), detail.str());
    }
}

// Update the EVMAP register to program shared ids (SHRID). This is needed only on
// PD3x currently because it is the only digital at this time that has more than a
// single segment. The SHRID manages just the segments on this board.
void PD3xPatFrame::setupFinalize(Core::HWContext& hwc)
{
    _shrId = 0;
    std::vector<bool> ids(NUM_SEGMENTS);// ids for each segment
    int num = 0, first = -1;
    for (int seg = 0; seg < NUM_SEGMENTS; seg++) {
        ids[seg] = _instrLink.idAllocated(FrameSegOffs[seg + 1]);// segs start at 1
        if (ids[seg]) {
            if (first < 0)
                first = seg;
            num++;
        }
    }
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_actionBus);
    if (num > 1) // need SHRID
        _shrId = 1 + first;// shrids start at 1
    int eopc(_parMsg.getType());
    reg.write(EVMAP,
      EVMAP_PTR_WE  | EVMAP_OUT | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) | 
      EVMAP_OPID_WE | ((_parMsg.getHwId() << EVMAP_OPID_OFFSET) & EVMAP_OPID) | 
      (_shrId << EVMAP_SHRID_OFFSET));
    _parMsg.markActive(_instrLink);
    _parMsg.setIdAttribute(ImaEvent::EAttrUSeq, (_fcode == 0x12) ? true : false);
}

void PD3xPatFrame::release(Core::HWContext& hwc)
{
    int idNum = FrameSegOffs[_segNum];
    if (idNum == -1) return;  // not registered for this instance, return
    _instrLink.releaseId(idNum);
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_actionBus);
    int eopc(_parMsg.getType());
    reg.write(EVMAP,
        EVMAP_PTR_WE  | EVMAP_OUT | ((((eopc - 1) & 0x7) << EVMAP_PTR_OFFSET) & EVMAP_PTR) | 
        EVMAP_OPID_WE | ((_parMsg.getHwId() << EVMAP_OPID_OFFSET) & EVMAP_OPID) | 
        (0 << EVMAP_SHRID_OFFSET));
    _parMsg.setIdAttribute(ImaEvent::EAttrUSeq, false);
}

void PD3xPatFrame::describeMapping(std::ostream& ostr) const
{
    ostr<<"S"<<_instrLink.getInstrInfo().getSlotId()<<"(F."<<_segNum<<"="<<_shrId<<")";
}

int PD3xPatFrame::getHwId() const
{
    return -1;
}

//-----------------------------------------------------------------------

}; // end namespace PHX_PD3x
}; // end namespace LTXC
