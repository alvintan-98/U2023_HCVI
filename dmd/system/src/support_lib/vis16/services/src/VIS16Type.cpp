//------------------------------------------------------------------------------
// Copyright (C) LTX-Credence Corporation 2003-2018 ALL RIGHTS RESERVED
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//
// Description: This class is to represent VIS16 type instrument.
//
//------------------------------------------------------------------------------

#include <cmath>
#include "VIS16Type.h"
#include "CSCEnv.h"
#include "VIS16.h"
#include "VISWaveformMgr.h"
#include "UtilImpl.h"

// This macro defines a loop that iterates over all installed VIS16 boards and
// calls function x for each initialized CSCVIS16CardImp object.
#define FOR_EACH_CARD(x) \
  for (std::vector<int>::const_iterator ctr(usedCardsIndex.begin()), cEnd(usedCardsIndex.end()); ctr != cEnd; ++ctr) \
    cards[*ctr]->x;

#define FOR_EACH_CARD_WAVE(x) \
  for (std::vector<int>::const_iterator ctr(vis->usedCardsIndex.begin()), cEnd(vis->usedCardsIndex.end()); ctr != cEnd; ++ctr) \
    vis->cards[*ctr]->x;

using namespace csc;
using namespace vis16;
using namespace CSC::DMD;
using namespace LTXC;

// const double CSCVIS16Type::s_vRanges[] = {2.040, 6.080, 20.1435, 60.0783};
// new values 05/11/2005
const double CSCVIS16Type::s_vRanges[] = {2.079776, 6.119776, 20.183224, 60.944572};
const double CSCVIS16Type::s_iRngOvh = 1.01862721;
const double CSCVIS16Type::s_iRanges[] = {300e-9*s_iRngOvh, 3e-6*s_iRngOvh, 300e-6*s_iRngOvh, 3e-3*s_iRngOvh,
                                     30e-3*s_iRngOvh,300e-3*s_iRngOvh, 300e-3*s_iRngOvh};
           // diff ranges       20mV   200mV  2V    10V
const double CSCVIS16Type::s_vDiffRanges[] = {0.02, 0.2,  2.0, 10.0};
const double CSCVIS16Type::s_apiVRanges[] = {2.0, 6.0, 20.0, 60.0};
const double CSCVIS16Type::s_apiIRanges[] = {300e-9, 3e-6, 300e-6, 3e-3,
                                             30e-3 ,300e-3, 300e-3};
                                             
/**
\brief Data storage class for CSCVIS16Type.

Attributes needed by CSCVIS16Type are no longer directly in the class but
are now stored here. In CSCVIS16Type there is now only a pointer to this class and
an object of this type is created in the CSCVIS16Type constructor and deleted
in the destructor.
This is done to avoid binary incompatibilities when attributes need to be added,
changed or removed. This is only to ease development and has no effect on API
compatibility 
***************************************************************************/                                             
struct CSCVIS16TypeData
{
  CSCVIS16TypeData() : m_wMgr(0) {
    // init gang mode table
    int idx = 0;
    for (; idx < 16; ++idx) //  0-15
      m_gmTable[idx] = SingleMode;
    for (; idx < 24; ++idx) // 16-23
      m_gmTable[idx] = DualMode;

    m_wMgr = VISWaveformMgr::getInstance();
  }

  //##ModelId=411D0D9A00ED
  vis16::GangMode m_gmTable[24];

  VISWaveformMgr *m_wMgr;
  CSCVIS16Type::SineWave m_sine;
  CSCVIS16Type::RampWave m_ramp;
  CSCVIS16Type::ArbitraryWave m_arbitrary;
};
                                             
//##ModelId=411BF28E02CE
//##ModelId=411BF28E02CF
/**
\brief Constructor
\param pRsMap Pointer to resource map object, is stored in an attribute 
                      derrived from CInstrumentType, for further use.
Initialize all attributes.
*****************************************************************************/
CSCVIS16Type::CSCVIS16Type(CSCRM_ResMapInterface *pRsMap) : CSCInstrumentType(pRsMap), d(0), m_siteCount(0)
{
  memset(cards, 0, sizeof(CSCVIS16CardImp *) * MaxTotalSlot);
  memset(m_qualSites, 0, sizeof(m_qualSites));

  VISWaveformMgr::addVISType();
  d = new CSCVIS16TypeData();
  d->m_sine.setInst(this);
  d->m_ramp.setInst(this);
  d->m_arbitrary.setInst(this);
}

//##ModelId=411BF28E02EC
/**
\brief Perform hardware reset on each board.

This is not a complete reset so it does not reboot the FPGAs and reread
calibration values from eeprom, but it resets all registers.
*****************************************************************************/
void CSCVIS16Type::initInstruments()
{
   FOR_EACH_CARD(hardReset());
   CSCUtilImpl::DMD_wait(1e-3);
}

//##ModelId=411BF28E02ED
/**
\brief Calls sot() for each  board.

First this function checks if there is still a hardReset in progress. Since
hardReset is very slow (several hundret ms) it does not wait until it is finished.
This is done here.
It also checks if there was an emergency powerdown because of over temperature. In
this case an exception is thrown which terminates the program. The system must be
powerd off and on for VIS16 boards to return from emergency powerdown state.

The following initialization is then also done for all boards:
\arg CSCVIS16CardImp::setVIGates(loadInitSigID, Off, Off);
\arg CSCVIS16CardImp::setMGate(loadInitSigID, Off);
\arg CSCVIS16CardImp::setOGateHigh(loadInitSigID, Off);
\arg CSCVIS16CardImp::setOGateLow(loadInitSigID, Off);
\arg CSCVIS16CardImp::setIClamp(loadInitSigID, I300u, 0, 0);
\arg CSCVIS16CardImp::setVForce(loadInitSigID, V20, 0x8000);
\arg CSCVIS16CardImp::setSlewRate(loadInitSigID, Fast);
\arg CSCVIS16CardImp::setSettlingTime(loadInitSigID, Slow);
\arg CSCVIS16CardImp::unlinkFS(loadInitSigID);
\arg CSCVIS16CardImp::setClampFS(loadInitSigID, false);
\arg CSCVIS16CardImp::resetAlarms(loadInitSigID);
*****************************************************************************/
void CSCVIS16Type::sot() 
{
   FOR_EACH_CARD(sot());
}


//##ModelId=411BF28E02F7
/**
\brief Calls eot() for each board.

The following initialization is done for all boards:
\arg CSCVIS16CardImp::setVIGates(loadInitSigID, Off, Off);
\arg CSCVIS16CardImp::setMGate(loadInitSigID, Off);
\arg CSCVIS16CardImp::setOGateHigh(loadInitSigID, Off);
\arg CSCVIS16CardImp::setOGateLow(loadInitSigID, Off);
*****************************************************************************/
void CSCVIS16Type::eot() 
{
   FOR_EACH_CARD(eot());
}


//##ModelId=411BF28E0301
/** 
\brief Calls loadInit() for all boards.

Dos some initialization at job load time.This is slightly more that what is done
on sot().

The following initializaton is done for all boards:
\arg CSCVIS16CardImp::setVIGates(loadInitSigID, Off, Off);
\arg CSCVIS16CardImp::setMGate(loadInitSigID, Off);
\arg CSCVIS16CardImp::setOGateHigh(loadInitSigID, Off);
\arg CSCVIS16CardImp::setOGateLow(loadInitSigID, Off);
\arg CSCVIS16CardImp::setIClamp(loadInitSigID, I300u, 0, 0);
\arg CSCVIS16CardImp::setVForce(loadInitSigID, V20, 0x8000);
\arg CSCVIS16CardImp::setSlewRate(loadInitSigID, Fast);
\arg CSCVIS16CardImp::setSettlingTime(loadInitSigID, Slow);
\arg CSCVIS16CardImp::setMeasFilter(loadInitSigID, 0);
\arg CSCVIS16CardImp::setMultiple(loadInitSigID, 1);
\arg CSCVIS16CardImp::setSampleFrequency(loadInitSigID, 671089); // 100kHz (100,0000536KHz)
\arg CSCVIS16CardImp::unlinkFS(loadInitSigID);
\arg CSCVIS16CardImp::setClampFS(loadInitSigID, false);
*************************************************************************/
void CSCVIS16Type::loadInit() 
{
   FOR_EACH_CARD(loadInit());
}

//##ModelId=411BF28E030A
/**
\brief Destructor

Deletes all card imp objects that were allocated in the constructor and also all
allocated waveform objects that still exist.
*****************************************************************************/
CSCVIS16Type::~CSCVIS16Type()
{
   csc::UINT32 i=0;
   for( i=0; i < MaxTotalSlot ; i++ ) {
      delete cards[i];
   }
   // the waveforms can not be simply deleted inside a loop because the
   // destructor removes the waveform from the list, which confuses the
   // iterator, leading to multiple removals of the same entry. -> memory fault
   VISWaveformMgr::removeVISType();
   delete d;
}


//##ModelId=411BF28E030B
/**
\brief Create card imp object for a board.

\param slot Slot where the board sits.
\param pDevDriver Pointer to the device driver objects associated with the
specified slot.

Creates a CSCVIS16CardImp object for a board and connects a device driver object
to it.
*****************************************************************************/
bool CSCVIS16Type::enrollDriver(
  csc::UINT32 slot,
  Core::InstrumentInfo const * instInfo)
{
   cards[slot] = new CSCVIS16CardImp(instInfo, slot, "");
   usedCardsIndex.push_back(slot);
   return true;
}


//##ModelId=411BF28E0332
bool CSCVIS16Type::loadResource(csc::UINT32 slot, CSCRM_SigSiteMap *pSigSiteMap)
{
   char *pArrSigMap;
   char *pArrSiteMap;
   csc::UINT32 width= 0;
   csc::UINT32 depth= 0;
   bool result = true;

   // load Signal Map
   pSigSiteMap->getSignalMap(pArrSigMap,width, depth );
   //cout << endl << "Loading Signal map for slot:" << slot << endl;
   result = cards[slot]->loadSignalMap( pArrSigMap, width, depth);
   //cout << "Loading Signal map for slot:" << slot << "done." << endl;
   if(result) {
      pSigSiteMap->getSiteMap(pArrSiteMap,width, depth );
      //cout << endl << "Loading Site map for slot:" << slot << endl;
      result = cards[slot]->loadSiteMap( pArrSiteMap, width, depth);
      //cout << "Loading Site map for slot:" << slot << "done." << endl;
   }
   return result;
}

bool CSCVIS16Type::updateHWPinGrp(UINT32 slot, UINT32 grpID, CSCRM_SigSiteMap* pSigSiteMap)
{
    char *pArrSigMap;
    //char *pArrSiteMap;
    csc::UINT32 width= 0;
    csc::UINT32 depth= 0;
    bool result = true;

    // load Signal Map
    pSigSiteMap->getSignalMap(pArrSigMap,width, depth );
    result = cards[slot]->updateHWPinGrp(pArrSigMap, width, depth, grpID);

    //result = cards[slot]->loadSiteMap( pArrSiteMap, width, depth);
    return result;
}

// This is used for CAL EEPROM dump utility
CSCVIS16CardImp *CSCVIS16Type::getCardImp(csc::UINT32 slot)
{
  return cards[slot];
}

//##ModelId=411BF28E035A
bool CSCVIS16Type::getInstantiatedBrdList( std::vector<csc::UINT32> &brdLst )
{
  for (std::vector<int>::const_iterator cItr(usedCardsIndex.begin()), cEnd(usedCardsIndex.end()); cItr != cEnd; ++cItr) {
    brdLst.push_back(*cItr);
  }
  return true;
}


//##ModelId=411BF28E036E
bool CSCVIS16Type::generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount,
                   CSCRM_SigSiteMap *pSigSiteMap)
{
   if (pSigSiteMap) {
      m_siteCount = siteCount;
      pSigSiteMap->generateSigMap(sigGroupCount, channelCount);
      pSigSiteMap->generateSiteMap(siteCount, channelCount);
      return true;
   }
   return false;
}


//##ModelId=411BF28E03A0
bool CSCVIS16Type::setTableInfo( csc::SignalID sigGroupID, csc::Site site, csc::Channel channel,
                               CSCRM_SigSiteMap *pSigSiteMap, bool bGroup, CSCSignalType sigType)
{
   if (pSigSiteMap) {
      pSigSiteMap->setSigMapBit(sigGroupID, channel);
      pSigSiteMap->setSiteMapBit(site, channel);
      return true;
   }
   return false;
}

//##ModelId=411BF28E03E6
bool CSCVIS16Type::isFuncTestAvailable()
{
   return false;
}

//##ModelId=411BF28F0009
bool CSCVIS16Type::isIddAvailable()
{
   return false;
}


//##ModelId=411BF28F000B
bool CSCVIS16Type::getQualifySite( int &siteCount, csc::UINT32 *qualifiedSiteBits)
{
   siteCount = m_siteCount;
   std::memcpy(qualifiedSiteBits, m_qualSites, 32);
   return true;
}

//##ModelId=411BF28F0030
bool CSCVIS16Type::setQualifySite(int siteCount,  csc::UINT32 *qualifiedSiteBits)
{
   m_siteCount = siteCount;
   std::memcpy(m_qualSites, qualifiedSiteBits, 32);
   FOR_EACH_CARD(setQualifySite(siteCount, qualifiedSiteBits));
   return true;
}

bool CSCVIS16Type::updateQualifySite(int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits)
{
   if (m_siteCount != siteCount) {
      m_siteCount = siteCount;
      std::memcpy(m_qualSites, qualifiedSiteBits, 32);
   }
   else
	std::memcpy(&m_qualSites[wordOffset], &qualifiedSiteBits[wordOffset], wordCount * sizeof(csc::UINT32));
   FOR_EACH_CARD(updateQualifySite(siteCount, wordOffset, wordCount, qualifiedSiteBits));
   return true;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Public interface
///////////////////////////////////////////////////////////////////////////////



//##ModelId=411BF28F004E
/**
\brief Set ranges for positive and negative supply

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param vPosSupply  Range for positive supply.
\param vNegSupply  Range for negative supply.

The power supply is set implicitely when setting the force voltage, so it is still
here for diag purpose only.

This sets the positive and negative supply ranges.
Supply ranges are used to reduce power loss.
The reason why these two ranges are set within one method is, that setting these
values is relatively slow ( <1ms), but setting them both at once is save, so setting both
takes the same time then setting just one.
Separate commands therefor would double the required time for setting both
ranges.
For the negative supply absolute values of the parameters are used, so it does not matter if they
are given positive or negative.
Values must be between 0V and 72.0V.
  0.0V <= value <= 24.0V selects the 24V range,
 24.0V <  value <= 32.0V selects the 32V range and
 32.0V <  value <= 72.0V selects the 72V range.
Other values throw an CSCErrorInvalidRangeException.
******************************************************************************/
void CSCVIS16Type::setSupplyRanges(csc::SignalID sigGroupID, double vPosSupply, double vNegSupply) 
{
  CSCVIS16CardImp::Supply vPos, vNeg;

  if (vPosSupply < 0 || vPosSupply > 72.0) {
    CSCErrorInvalidRangeException exc("VIS16Type::setSupplyRanges() - invalid range");
    exc.setFormattedMessage(exc.getFormat(), "supply voltage ranges for VIS16", "24V, 32V and 72V");
    THROW_FORMAT(exc);
  }
  else if (vPosSupply > 32.0)
    vPos = CSCVIS16CardImp::S72;
  else if (vPosSupply > 24.0)
    vPos = CSCVIS16CardImp::S32;
  else // default
    vPos = CSCVIS16CardImp::S24;

  if (vNegSupply > 0 || vNegSupply < -72.0) {
    CSCErrorInvalidRangeException exc("VIS16Type::setSupplyRanges() - invalid range");
    exc.setFormattedMessage(exc.getFormat(), "supply voltage ranges for VIS16", "-24V, -32V and -72V");
    THROW_FORMAT(exc);
  }
  else if (vNegSupply < -32.0)
    vNeg = CSCVIS16CardImp::S72;
  else if (vNegSupply < -24.0)
    vNeg = CSCVIS16CardImp::S32;
  else // default
    vNeg = CSCVIS16CardImp::S24;

   FOR_EACH_CARD(setSupplyRanges(sigGroupID, vPos, vNeg));
}



//##ModelId=411BF28F0076
/**
\brief Set force voltage and range.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param vRange      Voltage range to be used. Valid ranges are 2V, 6V, 20V and 60V.
\param vForce      Force voltage to be set.

The ranges need to match exactly, otherwise an    CSCErrorInvalidRangeException will
be thrown.
If vForce is set outside the specified range an  CSCOutOfRangeException is thrown.
The values set may exceed the limits by 1LSB of the underlying DAC.  This is done to
avoid and execption when setting a value that was read with getVForce() and getVRange().
*******************************************************************************/
void CSCVIS16Type::setVForce(csc::SignalID sigGroupID, double vRange, double vForce) 
{
  double rVal = fabs(vRange);
  if (rVal > 60.0) {
    CSCErrorInvalidRangeException exc("VIS16Type::setVForce() - out of range");
    exc.setFormattedMessage(exc.getFormat(), "forcing voltage range for VIS16", "2V, 6V, 20V or 60V");
    THROW_FORMAT(exc);
  }

  CSCVIS16CardImp::VRange range;
  if      (rVal <= 2.0)
    range = CSCVIS16CardImp::V2;
  else if (rVal <= 6.0)
    range = CSCVIS16CardImp::V6;
  else if (rVal <= 20.0)
    range = CSCVIS16CardImp::V20;
  else // default
    range = CSCVIS16CardImp::V60;

  double vVal = fabs(vForce);
  // vForce must be within selected vRange
  if (vVal > getVRangeMaxVal(range)) {
    CSCErrorServicesVOutOfRngException exc("VIS16Type::setVForce() - out of range");
    exc.setFormattedMessage(exc.getFormat(), vVal, -rVal, rVal);
    THROW_FORMAT(exc);
  }

  // convert voltage value to proper dac value
  csc::UINT32 voltage = voltageToDac(vForce, range);
  FOR_EACH_CARD(setVForce(sigGroupID, range, voltage));
}


//##ModelId=411BF28F00A8
/**
\brief Readback of force voltage set with serVForce()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval vForce Force voltage value for the selected channel.
***************************************************************************/
void CSCVIS16Type::getVForce (csc::SignalID sigID, double &vForce) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 value = 0;
   CSCVIS16CardImp::VRange range = CSCVIS16CardImp::V60;

   sigToBrdChan(sigID, "getVForce()", slot, chanNum);
   cards[slot]->getVRangeStored(chanNum, range);
   cards[slot]->getVForce(chanNum, value);

   // convert value to real voltage value, this also depends on the cuurent range
   vForce = dacToVoltage(value, range);
}

//##ModelId=411BF28F00C6
/**
\brief Readback of positive supply range set with  setSupplyRanges()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval vSupply Positive supply range for the selected channel.
***************************************************************************/
void CSCVIS16Type::getVPosSupplyRange(csc::SignalID sigID, double &vSupply) 
{
   int slot;
   csc::Channel chanNum;
   CSCVIS16CardImp::Supply sup;

   sigToBrdChan(sigID, "getVPosSupplyRange()", slot, chanNum);
   cards[slot]->getVPosSupplyRange(chanNum, sup);

   switch (sup) {
      case CSCVIS16CardImp::S24:
         vSupply = 24.0;
         break;

      case CSCVIS16CardImp::S32:
         vSupply = 32.0;
         break;

      case CSCVIS16CardImp::S72:
         vSupply = 72.0;
         break;

      default:
         vSupply = 0.0;
   }
}


//##ModelId=411BF28F00F8
 /**
\brief Readback of negative supply range set with  setSupplyRanges()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval vSupply Negative supply range for the selected channel.
***************************************************************************/
void CSCVIS16Type::getVNegSupplyRange(csc::SignalID sigID, double &vSupply) 
{
   int slot;
   csc::Channel chanNum;
   CSCVIS16CardImp::Supply sup;

   sigToBrdChan(sigID, "getVNegSupplyRange()", slot, chanNum);
   cards[slot]->getVNegSupplyRange(chanNum, sup);

   switch (sup) {
      case CSCVIS16CardImp::S24:
         vSupply = -24.0;
         break;

      case CSCVIS16CardImp::S32:
         vSupply = -32.0;
         break;

      case CSCVIS16CardImp::S72:
         vSupply = -72.0;
         break;

      default:
         vSupply = 0.0;
   }
}


//##ModelId=411BF28F0121
/**
\brief Readback of voltage range set with serVForce()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval vRange Voltage range value for the selected channel.
***************************************************************************/
bool CSCVIS16Type::getVRange(csc::SignalID sigID, double &vRange) 
{
   int slot;
   csc::Channel chanNum;
   CSCVIS16CardImp::VRange range = CSCVIS16CardImp::V60;

   sigToBrdChan(sigID, "getVRange()", slot, chanNum);
   cards[slot]->getVRange(chanNum, range);
   vRange = vRangeToValue(range);
   return true;
}


//##ModelId=411BF28F013F
/**
\brief Set positive and negative current clamp and current clamp range.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param iRange      Current range to be used, this applies to positive and negative clamp.
                  Ranges are 300nA, 3uA, 300uA, 30mA, 100mA (only with Vrange 60V), 300mA.
\param vForce      Force voltage to be set.

The ranges must match exactly, Invalid values will throw an  CSCErrorInvalidRangeException.
Ganged mode is currently not supported.
Actuallty the 0.1A range is just a software limitation of the 0.3A range to reduce
worst case power consumption. It is not yet specified how many channels can use in 0.3A
range simultanuously, this will be limited within this method, once exact values are
available.

If posClamp or negClamp is set outside the specified range an
CSCOutOfRangeException is thrown.

The hardware would also support separate ranges for positive and negativ clamp,
but since this seems not to be very useful, the specified range applies to positive
and negative clamp now.
The values set may exceed the limits by 1LSB of the underlying DAC.  This is done to
avoid and execption when setting a value that was read with getIClamp() and getIRange().
******************************************************************************/
double CSCVIS16Type::setIClampNoWait(csc::SignalID sigGroupID, double iRange, double posClamp, double negClamp) 
{
  double mult = getGangModeMult(sigGroupID);
  double rPosClamp = posClamp * mult;
  double rNegClamp = negClamp * mult;
  double rVal = fabs(iRange * mult);
  double vrange = 0.0;
  getVRangeStored(sigGroupID, vrange);
  if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
    CSCErrorInvalidRangeException exc("VIS16Type::setIClampNoWait() - out of range");
    switch(getGangMode(sigGroupID)) {
    case SingleMode:
      exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                              "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
      break;
    case DualMode:
      exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                              "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
      break;
    }
    THROW_FORMAT(exc);
  }

  CSCVIS16CardImp::IRange range;
  if      (rVal <= 300e-9)
    range = CSCVIS16CardImp::I300n;
  else if (rVal <= 3e-6)
    range = CSCVIS16CardImp::I3u;
  else if (rVal <= 300e-6)
    range = CSCVIS16CardImp::I300u;
  else if (rVal <= 0.003)
    range = CSCVIS16CardImp::I3m;
  else if (rVal <= 0.03)
    range = CSCVIS16CardImp::I30m;
  else if (rVal <= 0.1)
    range = CSCVIS16CardImp::I100m;
  else // default
    range = CSCVIS16CardImp::I300m;

  // iClamp must be within selected vRange
  double rangeMaxVal = getIRangeMaxVal(range);
  if (rPosClamp < 0.0 || rPosClamp > rangeMaxVal) {
    CSCErrorServicesIOutOfRngException exc("VIS16Type::setIClamp() - out of range");
    exc.setFormattedMessage(exc.getFormat(), posClamp, iRange);
    THROW_FORMAT(exc);
  }
  if (rNegClamp > 0.0 || rNegClamp < -rangeMaxVal) {
    CSCErrorServicesIOutOfRngException exc("VIS16Type::setIClamp() - out of range");
    exc.setFormattedMessage(exc.getFormat(), negClamp, iRange);
    THROW_FORMAT(exc);
  }

   // convert voltage value to proper dac value
  csc::UINT32 pClamp = posClampToDac(rPosClamp, range);
  csc::UINT32 nClamp = negClampToDac(rNegClamp, range);

  double delay = 0.0;
  for (std::vector<int>::const_iterator ctr(usedCardsIndex.begin()), cEnd(usedCardsIndex.end()); ctr != cEnd; ++ctr) {
    double newDelay = cards[*ctr]->setIClamp(sigGroupID, range, pClamp, nClamp);
    if (newDelay > delay)
      delay = newDelay;
  }
  return delay;	
}

void CSCVIS16Type::setIClamp(csc::SignalID sigGroupID, double iRange, double posClamp, double negClamp) 
{
  double delay = setIClampNoWait(sigGroupID, iRange, posClamp, negClamp);
  if (delay > 0.0)
    CSCUtilImpl::DMD_wait(delay);
}

//##ModelId=411BF28F0171
/**
\brief Readback of current clamp range set with serIClamp()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval iRange Current range value for the selected channel.
***************************************************************************/
void CSCVIS16Type::getIClampRange (csc::SignalID sigID, double &iRange) 
{
   int slot;
   csc::Channel chanNum;
   //bool status;
   CSCVIS16CardImp::IRange range = CSCVIS16CardImp::I300m;

   sigToBrdChan(sigID, "getIClampRange()", slot, chanNum);
   cards[slot]->getIClampRange(chanNum, range);
   iRange = iRangeToValue(range);

   double mult = getGangModeMult(sigID);
   iRange /= mult;
}


//##ModelId=411BF28F018F
/**
\brief Readback of positive clamp value set with  setIClamp()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval clamp Positive clamp value for the selected channel.
***************************************************************************/
void CSCVIS16Type::getIPosClamp (csc::SignalID sigID, double &clamp) 
{
   int slot;
   csc::Channel chanNum;
   CSCVIS16CardImp::IRange range = CSCVIS16CardImp::I300m;
   csc::UINT32 rawClamp;

   sigToBrdChan(sigID, "getIPosClamp()", slot, chanNum);
   cards[slot]->getIClampRangeStored(chanNum, range);
   cards[slot]->getIPosClamp(chanNum, rawClamp);

   clamp = dacToPosClamp(rawClamp, range);
   double mult = getGangModeMult(sigID);
   clamp /= mult;
}


//##ModelId=411BF28F01B7
/**
\brief Readback of negative clamp value set with  setIClamp()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval clamp Negative clamp value for the selected channel.
***************************************************************************/
void CSCVIS16Type::getINegClamp (csc::SignalID sigID, double &clamp) 
{
   int slot;
   csc::Channel chanNum;
   CSCVIS16CardImp::IRange range = CSCVIS16CardImp::I300m;
   csc::UINT32 rawClamp;

   sigToBrdChan(sigID, "getINegClamp()", slot, chanNum);
   cards[slot]->getIClampRangeStored(chanNum, range);
   cards[slot]->getINegClamp(chanNum, rawClamp);

   clamp = dacToNegClamp(rawClamp, range);
   double mult = getGangModeMult(sigID);
   clamp /= mult;
}

//##ModelId=411BF28F01D5
/**
\brief Set slew rate.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param rate        Possible values are Slow and Fast.
**************************************************************************/
void CSCVIS16Type::setSlewRate(csc::SignalID sigGroupID, CSCVIS16Timing rate) 
{
   if( (rate != Slow)
       && (rate != Fast) ) {
        CSCErrorInvalidRangeException e("VIS16Type::setSlewRate() - invalid value");
        e.setFormattedMessage(e.getFormat(), "possible timing values for VIS16",
                              "Slow, Fast");
        THROW_FORMAT(e);
   }
   FOR_EACH_CARD(setSlewRate(sigGroupID, rate));
}


//##ModelId=411BF28F01F3
/**
\brief Readback of slew rate, set with  setSlewRate()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval rate Slew rate value for the selected channel, possible values are
            "Fast" and "Slow".
***************************************************************************/
void CSCVIS16Type::getSlewRate(csc::SignalID sigID, CSCVIS16Timing &rate) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getSlewRate()", slot, chanNum);
   cards[slot]->getSlewRate(chanNum, rate);
}


//##ModelId=411BF28F021B
/**
\brief Set settling time.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param time        Possible values are VerySlow, Slow, Fast and VeryFast.
**************************************************************************/
void CSCVIS16Type::setSettlingTime(csc::SignalID sigGroupID, CSCVIS16Timing time) 
{

   if( (time != Slow)
       && (time != Fast)
       && (time != VerySlow)
       && (time != VeryFast) ) {
        CSCErrorInvalidRangeException e("VIS16Type::setSettlingTime() - invalid value");
        e.setFormattedMessage(e.getFormat(), "possible timing values for VIS16",
                              "VerySlow, Slow, Fast, VeryFast");
        THROW_FORMAT(e);
   }
   FOR_EACH_CARD(setSettlingTime(sigGroupID, time));
}


//##ModelId=411BF28F0239
/**
\brief Readback of settling time, set with  setSettlingTime()

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval rate Settling time value for the selected channel, possible values are
            VerySlow, Slow, Fast, veryFast.
***************************************************************************/
void CSCVIS16Type::getSettlingTime(csc::SignalID sigID, CSCVIS16Timing &time) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getSettlingTime()", slot, chanNum);
   cards[slot]->getSettlingTime(chanNum, time);
}


//##ModelId=411BF28F0261
/**
\brief Start gating and/or measurement timers.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\retval mask  Mask that specifies the timers to be started.

This starts the specified gate timer and the measurement timer if selected.


Possible values are:
\arg TrigVGate=1
\arg TrigIGate=2
\arg TrigMGate=4
\arg TrigOGateLow=8
\arg TrigOGateHigh=16
\arg TrigGenerator=32
\arg TrigMeasurement=64
\arg TrigAll=127  start all timers

Values can be ored together to start multiple timers.
***************************************************************************/
void CSCVIS16Type::trigger(csc::SignalID sigGroupID, unsigned int mask) 
{
   FOR_EACH_CARD(trigger(sigGroupID, mask));
}

//##ModelId=411BF28F0289
/**
\brief Stop all runnung timers.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)

Stop all running timers. This is sometimes necessary to return to a save state.
For example if a measurement was interruped/aborted for some reason.
***************************************************************************/
void CSCVIS16Type::stopTimers(csc::SignalID sigGroupID)
{
   FOR_EACH_CARD(stopTimers(sigGroupID));
}

// Gates / Line Functions
//##ModelId=411BF28F029D
/**
\brief Contolling the modulation gate.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param mode   New gate mode

Possible Values are:
\arg On  Gate is closed (switched on)
\arg Off Gate is open (switched off)
\arg External Gate state depends on external trigger settings, set with setMGateTrigger()
\arg Timer Gate state depends on timer settings, set with setMGateTimer()
\arg ExternalInverted same as External but with inverted logic.
\arg TimerInverted same as Timer but with inverted logic.

*************************************************************************/
void CSCVIS16Type::setMGate(csc::SignalID sigGroupID,  CSCVIS16GateState mode) 
{
   FOR_EACH_CARD(setMGate(sigGroupID, mode));
}


//##ModelId=411BF28F02BB
/**
\brief Read back modulation gate mode.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval mode  Gate mode, set with setMGate()
**************************************************************************/
void CSCVIS16Type::getMGate (csc::SignalID sigID, CSCVIS16GateState &mode) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getMGate()", slot, chanNum);
   cards[slot]->getMGate(chanNum, mode);
}


//##ModelId=411BF28F02E3
/**
\brief Setup external trigger input for modulation gate.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)

\param trigger    Trigger line to be used as trigger input. This can be internal lines
                  Trg0-Trg15, CompV1Trg, CompV2Trg, CompI1Trg, CompI2Trg, CompHysVTrg, CompHysITrg, 
                             Sync100kHz or Sync100Hz.

This setting is only used if the modulation gate is set to External, ExternalInverted,
in setMGate(), or if the related timer source is set to  T_Soft, T_Rising, T_Falling, T_Any with
setMGateTimer() an the gat is set to timer input with setMGate().
**************************************************************************/
void CSCVIS16Type::setMGateTrigger(csc::SignalID sigGroupID, CSCVIS16TriggerLine trigger) 
{
   FOR_EACH_CARD(setMGateTrigger(sigGroupID, trigger));
}


//##ModelId=411BF28F030B
/**
\brief Read back modulation gate external trigger settings.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)

\retval trigger  Trigger line used as trigger input.

\retval inverted True if trigger line is inverted.
*************************************************************************/
void CSCVIS16Type::getMGateTrigger(csc::SignalID sigID, CSCVIS16TriggerLine &trigger) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getMGateTrigger()", slot, chanNum);
   cards[slot]->getMGateTrigger(chanNum, trigger);
}


//##ModelId=411BF28F0333
/**
\brief Setup modulation gate timer input.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param source Possible values are TDNC, T_Soft, T_Rising, T_Falling and T_Any.
                          TDNC does not change the current setting.
                          T_Soft enables software trigger with trigger() functions.
                          All other values set external trigger input.

The timer is used when the modulation gate is switched to Timer using setMGate().
The timer can be started with function trigger() if external is set to false.
The value of 'inverted' directly affects the output of the trigger, so if 'inverted'
is true the output has  high level if the trigger is not started, so the modulation
gate state may change when changing the timer setting, not only when the timer
is started/running.
**************************************************************************/
void CSCVIS16Type::setMGateTimer(csc::SignalID sigGroupID,  double delay, double duration, CSCVIS16TriggerSource source) 
{
   csc::UINT32 delayVal = delayToValue(delay);
   csc::UINT32 durationVal = delayToValue(duration);
   FOR_EACH_CARD(setMGateTimer(sigGroupID, delayVal, durationVal, source));
}


//##ModelId=411BF28F036F
/**
\brief Readback modulation gate timer settings

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param  source Look at setMGateTimer() for possible values.

**************************************************************************/
void CSCVIS16Type::getMGateTimer(csc::SignalID sigID,  double &delay, double &duration, CSCVIS16TriggerSource &source) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal, durationVal;

   sigToBrdChan(sigID, "getMGateTimer()", slot, chanNum);
   cards[slot]->getMGateTimer(chanNum, delayVal, durationVal, source);
   delay = valueToDelay(delayVal);
   duration = valueToDelay(durationVal);
}


//##ModelId=411BF28F03AB
 /**
\brief Contolling voltage(source) and current(clamp) gate.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)

\param vGate   New gate mode vor voltage (source) gate.

\param iGate   New gate mode for current (clamp) gate.

Possible Values for vGate and iGate are:
\arg On  Gate is closed (switched on)
\arg Off Gate is open (switched off)
\arg External Gate state depends on external trigger settings, set with setMGateTrigger()
\arg Timer Gate state depends on timer settings, set with setMGateTimer()
\arg ExternalInverted same as External but with inverted logic.
\arg TimerInverted same as Timer but with inverted logic.

The DNC value is useful when only one of the gates must be changed, independend of
the state of the other gate.
*************************************************************************/
void CSCVIS16Type::setVIGates(csc::SignalID sigGroupID, CSCVIS16GateState vGate,  CSCVIS16GateState iGate) 
{
   FOR_EACH_CARD(setVIGates(sigGroupID, vGate, iGate));
}

//##ModelId=411BF28F03DE
/**
\brief Read back voltage (source) gate mode.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval mode  Gate mode, set with setVIGates()
**************************************************************************/
void CSCVIS16Type::getVGate (csc::SignalID sigID, CSCVIS16GateState &vGate) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getVGate()", slot, chanNum);
   cards[slot]->getVGate(chanNum, vGate);
}

//##ModelId=411BF2900014
/**
\brief Read back current (clamp) gate mode.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval mode  Gate mode, set with setVIGates()
**************************************************************************/
void CSCVIS16Type::getIGate (csc::SignalID sigID, CSCVIS16GateState &iGate) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getIGate()", slot, chanNum);
   cards[slot]->getIGate(chanNum, iGate);
}


//##ModelId=411BF290008C
/**
\brief Setup voltage (source) gate timer input.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setVGateTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.

The timer is used when the voltage (source) gate is switched to Timer using setVIGates().
The timer can be started with function trigger() if external is set to false.
The value of 'inverted' directly affects the output of the trigger, so if 'inverted'
is true the output has  high level if the trigger is not started, so the voltage
gate state may change when changing the timer setting, not only when the timer
is started/running.
**************************************************************************/
void CSCVIS16Type::setVGateTimer(csc::SignalID sigGroupID,  double delay, double duration, CSCVIS16TriggerSource source) 
{
   csc::UINT32 delayVal = delayToValue(delay);
   csc::UINT32 durationVal = delayToValue(duration);
   FOR_EACH_CARD(setVGateTimer(sigGroupID, delayVal, durationVal, source));
}


//##ModelId=411BF29000C8
/**
\brief Readback voltage gate timer settings

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setVGateTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.
**************************************************************************/
void CSCVIS16Type::getVGateTimer(csc::SignalID sigID,  double &delay, double &duration, CSCVIS16TriggerSource &source) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal, durationVal;

   sigToBrdChan(sigID, "getVGateTimer()", slot, chanNum);
   cards[slot]->getVGateTimer(chanNum, delayVal, durationVal, source);
   delay = valueToDelay(delayVal);
   duration = valueToDelay(durationVal);
}


//##ModelId=411BF290015E
/**
\brief Setup current (clamp) gate timer input.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setIGateTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.

The timer is used when the current (clamp) gate is switched to Timer using setVIGates().
The timer can be started with function trigger() if external is set to false.
The value of 'inverted' directly affects the output of the trigger, so if 'inverted'
is true the output has  high level if the trigger is not started, so the current
gate state may change when changing the timer setting, not only when the timer
is started/running.
**************************************************************************/
void CSCVIS16Type::setIGateTimer(csc::SignalID sigGroupID,  double delay, double duration, CSCVIS16TriggerSource source) 
{
   csc::UINT32 delayVal = delayToValue(delay);
   csc::UINT32 durationVal = delayToValue(duration);
   FOR_EACH_CARD(setIGateTimer(sigGroupID, delayVal, durationVal, source));
}


//##ModelId=411BF290019A
/**
\brief Readback current (clamp) gate timer settings

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setIGateTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.
**************************************************************************/
void CSCVIS16Type::getIGateTimer(csc::SignalID sigID,  double &delay, double &duration, CSCVIS16TriggerSource &source) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal, durationVal;

   sigToBrdChan(sigID, "getIGateTimer()", slot, chanNum);
   cards[slot]->getIGateTimer(chanNum, delayVal, durationVal, source);
   delay = valueToDelay(delayVal);
   duration = valueToDelay(durationVal);
}


//##ModelId=411BF29001D6
/**
\brief Contolling the high output gate.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param mode   New gate mode

Possible Values are:
\arg On  Gate is closed (switched on)
\arg Off Gate is open (switched off)
\arg External Gate state depends on external trigger settings, set with setMGateTrigger()
\arg Timer Gate state depends on timer settings, set with setMGateTimer()
\arg ExternalInverted same as External but with inverted logic.
\arg TimerInverted same as Timer but with inverted logic.
*************************************************************************/
void CSCVIS16Type::setOGateHigh(csc::SignalID sigGroupID, CSCVIS16GateState state) 
{
   FOR_EACH_CARD(setOGateHigh(sigGroupID, state));
}


//##ModelId=411BF29001FE
/**
\brief Read back high output gate mode.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval mode  Gate mode, set with setOGateHigh()
**************************************************************************/
void CSCVIS16Type::getOGateHigh(csc::SignalID sigID, enum CSCVIS16GateState &state) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getOGateHigh()", slot, chanNum);
   cards[slot]->getOGateHigh(chanNum, state);
}


//##ModelId=411BF290026C
/**
\brief Readback high output gate timer settings

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setOGateHighTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.
    **************************************************************************/
void CSCVIS16Type::setOGateHighTimer(csc::SignalID sigGroupID,  double delay, double duration, CSCVIS16TriggerSource source) 
{
   csc::UINT32 delayVal = delayToValue(delay);
   csc::UINT32 durationVal = delayToValue(duration);
   FOR_EACH_CARD(setOGateHighTimer(sigGroupID, delayVal, durationVal, source));
}


//##ModelId=411BF29002A9
/**
\brief Readback high output gate timer settings

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setOGateHighTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.
**************************************************************************/
void CSCVIS16Type::getOGateHighTimer(csc::SignalID sigID,  double &delay, double &duration, CSCVIS16TriggerSource &source) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal, durationVal;

   sigToBrdChan(sigID, "getOGateHighTimer()", slot, chanNum);
   cards[slot]->getOGateHighTimer(chanNum, delayVal, durationVal, source);
   delay = valueToDelay(delayVal);
   duration = valueToDelay(durationVal);
}


//##ModelId=411BF29002E5
/**
\brief Contolling the low output gate.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param mode   New gate mode

Possible Values are:
\arg On  Gate is closed (switched on)
\arg Off Gate is open (switched off)
\arg External Gate state depends on external trigger settings, set with setMGateTrigger()
\arg Timer Gate state depends on timer settings, set with setMGateTimer()
\arg ExternalInverted same as External but with inverted logic.
\arg TimerInverted same as Timer but with inverted logic.
*************************************************************************/
void CSCVIS16Type::setOGateLow(csc::SignalID sigGroupID, CSCVIS16GateState state) 
{
   FOR_EACH_CARD(setOGateLow(sigGroupID, state));
}


//##ModelId=411BF290030D
/**
\brief Read back low output gate mode.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval mode  Gate mode, set with setOGateLow()
**************************************************************************/
void CSCVIS16Type::getOGateLow(csc::SignalID sigID, CSCVIS16GateState &state) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getOGateLow()", slot, chanNum);
   cards[slot]->getOGateLow(chanNum, state);
}


//##ModelId=411BF290037B
/**
\brief Setup timer for low output gate.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setOGateLowTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.
**************************************************************************/
void CSCVIS16Type::setOGateLowTimer(csc::SignalID sigGroupID,  double delay, double duration, CSCVIS16TriggerSource source) 
{
   csc::UINT32 delayVal = delayToValue(delay);
   csc::UINT32 durationVal = delayToValue(duration);
   FOR_EACH_CARD(setOGateLowTimer(sigGroupID, delayVal, durationVal, source));
}


//##ModelId=411BF29003B7
/**
\brief Readback low output gate timer settings

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)

\param delay Delay before changing timer output level to high.

\param duration Duration the timer output has high level.

\param external If true, the timer is started by a low/high edge on the trigger input
               line selected with setOGateLowTrigger().
               If false, the timer can be started with trigger() function.

\param inverted Invert timer output levels.
**************************************************************************/
void CSCVIS16Type::getOGateLowTimer(csc::SignalID sigID,  double &delay, double &duration, CSCVIS16TriggerSource &source) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal, durationVal;

   sigToBrdChan(sigID, "getOGateLowTimer()", slot, chanNum);
   cards[slot]->getOGateLowTimer(chanNum, delayVal, durationVal, source);
   delay = valueToDelay(delayVal);
   duration = valueToDelay(durationVal);
}


//##ModelId=411BF2910015
/**
\brief Close internal force, sense line connection.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
 
****************************************************************************/
void CSCVIS16Type::linkFS(csc::SignalID sigGroupID) 
{
   FOR_EACH_CARD(linkFS(sigGroupID));
}


//##ModelId=411BF2910029
/**
\brief Open internal force, sense line connection.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
 
****************************************************************************/
void CSCVIS16Type::unlinkFS(csc::SignalID sigGroupID) 
{
   FOR_EACH_CARD(unlinkFS(sigGroupID));
}


//##ModelId=411BF291003D
/**
\brief Readback state of internal force sense line connection.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval link    Reference to variable that returns current link state.
                true=connected, false=disconnected.
****************************************************************************/
void CSCVIS16Type::getLinkFS(csc::SignalID sigID, bool &link) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getLinkFS()", slot, chanNum);
   cards[slot]->getLinkFS(chanNum, link);
}


//##ModelId=411BF2910065
/**
\brief Enable/Disable force, sense hardware clamp.

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param sw true=clamp set, false=not set.

Enable the hardware clamp between force and sense (between high force and 
high sense, between low force and low sense).
****************************************************************************/
void CSCVIS16Type::setClampFS (csc::SignalID sigGroupID, bool sw) 
{
   FOR_EACH_CARD(setClampFS(sigGroupID, sw));
}


//##ModelId=411BF2910083
/**
\brief Readback state of force, sense hardware clamp.

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval sw    Reference to variable that returns current force, sense hardware.
              clamp state.  true=connected, false=disconnected.
****************************************************************************/
void CSCVIS16Type::getClampFS (csc::SignalID sigID, bool &sw) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getClampFS()", slot, chanNum);
   cards[slot]->getClampFS(chanNum, sw);

}


// Measurement Functions
//##ModelId=411BF29100A1
/**
\brief Select measurement mode

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
\param mode Measurement mode (CSCVIS16MeasMode)

Set the measurement mode for next measurement (voltage, current or differential voltage).
\sa trigger()
\sa getSampledValues()
\sa setMultiple()
\sa setMeasFilter() 
...
****************************************************************************/
void CSCVIS16Type::setMeasMode(csc::SignalID sigGroupID, CSCVIS16MeasMode mode) 
{
   FOR_EACH_CARD(setMeasMode(sigGroupID, mode));
}

/**
\brief Set measurement mode.

This funciton is overloaded
because the CSCMeasMode has other attributes for other VI instruments
The interface has to use CSCMeasMode for user VIS common API
Leave setMeasMode(SignalID, CSCVIS16MeasMode) for internal use.
******************************************************************************/
void CSCVIS16Type::setMeasMode(csc::SignalID sigGroupID, CSCMeasMode mode) 
{
   CSCVIS16MeasMode source;
   switch (mode) {
   case MEAS_VOLTAGE:
       source = Voltage;
       break;
   case MEAS_CURRENT:
       source = Current;
       break;
   case MEAS_DIFF_V:
       source = DiffVM;
       break;
   default:
       CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::setMeasMode() - The given mode is not supported on specified instrument.");
       e.setFormattedMessage(e.getFormat(), "VIS16Type::setMeasMode() with the given mode");
       THROW_FORMAT(e);
       break;
   }
   FOR_EACH_CARD(setMeasMode(sigGroupID, source));
}


//##ModelId=411BF29100BF
/**
\brief Readback measurement mode

\param sigID  Signal this command refers to (this is actually the
                  channel to be used, this should be alway a single channel.)
\retval mode Measurement mode read back.

\sa setMeasMode()
***************************************************************************/
void CSCVIS16Type::getMeasMode(csc::SignalID sigID, CSCVIS16MeasMode &mode) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getMeasMode()", slot, chanNum);
   cards[slot]->getMeasMode(chanNum, mode);
}

/**
\brief Get measurement mode.

This funciton is overloaded
because the CSCMeasMode has other attributes for other VI instruments
The interface has to use CSCMeasMode for user VIS common API
Leave setMeasMode(SignalID, CSCVIS16MeasMode) for internal use.
******************************************************************************/
void CSCVIS16Type::getMeasMode(csc::SignalID sigID, CSCMeasMode &mode) 
{
   CSCVIS16MeasMode source;
   getMeasMode(sigID, source);
   switch (source) {
   case Voltage:
       mode = MEAS_VOLTAGE;
       break;
   case Current:
       mode = MEAS_CURRENT;
       break;
   default:
       mode = MEAS_DIFF_V;
       break;
   }
}


//##ModelId=411BF29100DD
/**
\brief Select diff voltmeter measurement range

\param sigGroupID  Signal group this command refers to (this is actually the
                  channels to be changed)
                  
\param range  Possible values are 0.02 (20mV), 0.2(200mV), 2.0(2V) and 5.0 (5V).

*****************************************************************************/
void CSCVIS16Type::setDiffVMRange(csc::SignalID sigGroupID, double range) 
{
  if (range < 0.0 || range > 5.0) {
    CSCErrorInvalidRangeException exc("VIS16Type::setDiffVMRange() - out of range");
    exc.setFormattedMessage(exc.getFormat(), "differential measurement voltage range for VIS16", "20mV, 200mV, 2V, 5V");
    THROW_FORMAT(exc);
  }

  CSCVIS16CardImp::DiffVRange rangeVal;
  if      (range <= 0.02)
    rangeVal = CSCVIS16CardImp::DiffV20m;
  else if (range <= 0.2)
    rangeVal = CSCVIS16CardImp::DiffV200m;
  else if (range <= 2.0)
    rangeVal = CSCVIS16CardImp::DiffV2;
  else // 5V, default
    rangeVal = CSCVIS16CardImp::DiffV5;
  FOR_EACH_CARD(setDiffVMRange(sigGroupID, rangeVal));
}

//##ModelId=411BF2910105
void CSCVIS16Type::getDiffVMRange(csc::SignalID sigID, double &range) 
{
  int slot;
  csc::Channel chanNum;
  CSCVIS16CardImp::DiffVRange rangeVal;

  sigToBrdChan(sigID, "getDiffVMRange()", slot, chanNum);
  cards[slot]->getDiffVMRange(chanNum, rangeVal);
  if      (rangeVal == CSCVIS16CardImp::DiffV20m)
    range = 0.02;
  else if (rangeVal == CSCVIS16CardImp::DiffV200m)
    range = 0.2;
  else if (rangeVal == CSCVIS16CardImp::DiffV2)
    range = 2.0;
  else // CSCVIS16CardImp::DiffV5, default
    range = 5.0;
}


//##ModelId=411BF2910123
void CSCVIS16Type::setMeasFilter(csc::SignalID sigGroupID, double filter) 
{
   csc::UINT32 filterVal;
   // FIXME this calculation must be changed when final values are defined
   if( ( (filter <= (12500.0 + 1e-9)) && (filter >= (12500.0 - 1e-9)) )
       || ( (filter <= (5000.0 + 1e-9)) && (filter >= (5000.0 - 1e-9)) )) {
      filterVal = 1;
   } else if( ( (filter <= (25000.0 + 1e-15)) && (filter >= (25000.0 - 1e-15)) )
       || ( (filter <= (21000.0 + 1e-15)) && (filter >= (21000.0 - 1e-15)) ) ) {
      filterVal = 2;
   } else if( (filter <= (0.0 + 1e-15)) && (filter >= (0.0 - 1e-15)) ) {
      filterVal = 0;
   } else if(filter < 0.0){ // selftest only filter mode
      filterVal = 10;
   } else {
      CSCErrorInvalidVIS16FilterException e("VIS16Type::setMeasFilter() - invalid filter time const");
      e.setFormattedMessage(e.getFormat(), "5kHz", "21kHz" );
      THROW_FORMAT(e);
   }
   FOR_EACH_CARD(setMeasFilter(sigGroupID, filterVal));
}


//##ModelId=411BF2910141
void CSCVIS16Type::getMeasFilter(csc::SignalID sigID, double &filter) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 filterVal;

   sigToBrdChan(sigID, "getMeasFilter()", slot, chanNum);
   cards[slot]->getMeasFilter(chanNum, filterVal);
   switch(filterVal) {
      case 1:
         filter = 5000.0;
         break;
      case 2:
         filter = 21000.0;
         break;
      case 10:
         filter = -1.0;
         break;
      default:
         filter = 0.0;
   }
}


//##ModelId=411BF291016A
void CSCVIS16Type::setDelay(csc::SignalID sigGroupID, double delay) 
{
  const double eps = 50e-9; // tolerance  50ns, since resolution is 100ns this should be OK
  csc::UINT32 delayVal;
  if( (delay > (5.0 + eps)) || (delay < (0.0 - eps)) ) {
     CSCErrorOutOfRangeInStrException e("VIS16Type::setDelay() - out of range");
     e.setFormattedMessage(e.getFormat(), "measurement delay of VIS16",
                           "0", "5s");
     THROW_FORMAT(e);
  }
  delayVal = delayToValue(delay);
  FOR_EACH_CARD(setDelay(sigGroupID, delayVal));
}


//##ModelId=411BF2910188
void CSCVIS16Type::getDelay(csc::SignalID sigID, double &delay) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal;

   sigToBrdChan(sigID, "getDelay()", slot, chanNum);
   cards[slot]->getDelay(chanNum, delayVal);
   delay = valueToDelay(delayVal);
}


//##ModelId=411BF29101A6
void CSCVIS16Type::setSampleFrequency(csc::SignalID sigGroupID, double frequency) 
{
  csc::UINT32 frequencyVal;
  double eps = (67108864.0 / 10e6)/2.0; // 0.5 * LSB of counter resoluteion
  if( (frequency > (250000.0 + eps)) || (frequency < 0.000001) ) {
     CSCErrorOutOfRangeInStrException e("VIS16Type::setSampleFrequency() - out of range");
     e.setFormattedMessage(e.getFormat(), "measurement frequency of VIS16",
                           "1Hz", "250kHz");
     THROW_FORMAT(e);
  }
  frequencyVal = sampleFreqToDac(frequency);
  FOR_EACH_CARD(setSampleFrequency(sigGroupID, frequencyVal));
}


//##ModelId=411BF29101C4
void CSCVIS16Type::getSampleFrequency (csc::SignalID sigID, double &frequency) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 frequencyVal;

   sigToBrdChan(sigID, "getSampleFrequency()", slot, chanNum);
   cards[slot]->getSampleFrequency(chanNum, frequencyVal);
   frequency = dacToSampleFreq(frequencyVal);
}


//##ModelId=411BF29101EC
void CSCVIS16Type::setMultiple(csc::SignalID sigGroupID, csc::UINT32 sampleCount) 
{
  csc::UINT32 sampleCountVal;
  // FIXME may have to be changed, depending on hardware
  if( (sampleCount < 1) || (sampleCount > VIS16_SAMPLES_MAX_AVERAGE) ) {
    std::ostringstream maxAvg;
     maxAvg << VIS16_SAMPLES_MAX_AVERAGE;
     CSCErrorOutOfRangeInStrException e("VIS16Type::setMultiple() - out of range");
     e.setFormattedMessage(e.getFormat(), "measurement count of VIS16",
                           "1", maxAvg.str().c_str());
     THROW_FORMAT(e);
  }
  sampleCountVal = sampleCount;
  FOR_EACH_CARD(setMultiple(sigGroupID, sampleCountVal));
}


void CSCVIS16Type::setMeasSampleCount(csc::SignalID sigGroupID, csc::UINT32 sampleCount, CSCSampleMode sampleMode) 
{

    if (sampleMode == SAMPLE_AVERAGE) {
        if ((sampleCount > VIS16_SAMPLES_MAX_AVERAGE) || (sampleCount < 1)) {
            std::ostringstream maxAvg;
            maxAvg << VIS16_SAMPLES_MAX_AVERAGE;
            CSCErrorOutOfRangeInStrException e("VIS16Type::setMeasSampleCount() - out of range");
            e.setFormattedMessage(e.getFormat(), "measurement count of VIS16",
                                  "1", maxAvg.str().c_str());
            THROW_FORMAT(e);
        }
    } else { // Capture mode
        csc::UINT32 maxSamples = 8192;
    for(std::vector<int>::const_iterator ctr(usedCardsIndex.begin()), cEnd(usedCardsIndex.end()); ctr != cEnd; ++ctr) {
      csc::UINT32 const minSampleMemSize = cards[*ctr]->getMinSampleMemSize(sigGroupID);
      if (maxSamples > minSampleMemSize)
        maxSamples = minSampleMemSize;
    }
        std::ostringstream maxAvg;
            maxAvg << maxSamples;
        if ((sampleCount > maxSamples) || (sampleCount < 1)) {
            CSCErrorOutOfRangeInStrException e("VIS16Type::setMeasSampleCount() - out of range");
            e.setFormattedMessage(e.getFormat(), "measurement count of VIS16",
                                  "1", maxAvg.str().c_str()); 
            THROW_FORMAT(e);
        }                   
    }
    setMultiple(sigGroupID, sampleCount);
}

//##ModelId=411BF291020A
void CSCVIS16Type::getMultiple(csc::SignalID sigID, csc::UINT32 &sampleCount) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 sampleCountVal;

   sigToBrdChan(sigID, "getMultiple()", slot, chanNum);
   cards[slot]->getMultiple(chanNum, sampleCountVal);
   sampleCount = sampleCountVal;
}


//##ModelId=411BF2910228
void CSCVIS16Type::setPeriods(csc::SignalID sigGroupID, csc::UINT32 periodCount) 
{
  csc::UINT32 sampleCountVal;
  csc::UINT32 samplesPerPeriod;
  double frequency;
  // FIXME may have to be changed, if max sample count changes
  // for now we have a maximum of 65536 samples / (150Khz/60Hz) == 26.2144 periods
  if( (periodCount < VIS16_PERIODIC_MIN) || (periodCount > VIS16_PERIODIC_MAX) ) {
     CSCErrorOutOfRangeInStrException e("VIS16Type::setPeriods() - out of range");
     e.setFormattedMessage(e.getFormat(), "measurement period count of VIS16",
                           "1", "26");
     THROW_FORMAT(e);
  }
  // FIXME may have to be changed, depending on hardware
  // calculate the hightes possible frequency to be used for measurement
  frequency = 100000; // this should be calculated depending on periodCount duration of one
                         // period and the maximum number of samples that can be used.
                         // for now we always use 100KHz and limit periods to 26
                         // FIXME changed from 150KHz to 100KHz which should
                         // give more stable results 
  samplesPerPeriod =  (csc::UINT32)((double)frequency / getLineFrequency());

  sampleCountVal = periodCount * samplesPerPeriod;
  FOR_EACH_CARD(setSampleFrequency(sigGroupID, sampleFreqToDac(frequency)));
  FOR_EACH_CARD(setMultiple(sigGroupID, sampleCountVal));
}


//##ModelId=411BF2910250
void CSCVIS16Type::getPeriods(csc::SignalID sigID, csc::UINT32 &periodCount) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 sampleCountVal;
   csc::UINT32 frequencyVal;

   sigToBrdChan(sigID, "getPeriods()", slot, chanNum);
   cards[slot]->getSampleFrequency(chanNum, frequencyVal);
   cards[slot]->getMultiple(chanNum, sampleCountVal);
   // Result is now rounded (plus 0.5) to compensate rounding errors, sometimes the returned value was smaller
   // then the values set with setPeriods().
   periodCount = (csc::UINT32)(((sampleCountVal * getLineFrequency()) / dacToSampleFreq(frequencyVal)) + 0.5);
}


//##ModelId=411BF291028C
void CSCVIS16Type::setExtMeasTrigger(csc::SignalID sigGroupID, CSCVIS16TriggerSource source) 
{
   FOR_EACH_CARD(setExtMeasTrigger(sigGroupID, source));
}


//##ModelId=411BF29102AA
void CSCVIS16Type::getExtMeasTrigger(csc::SignalID sigID, CSCVIS16TriggerSource &source) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getExtMeasTrigger()", slot, chanNum);
   cards[slot]->getExtMeasTrigger(chanNum, source);
}


//##ModelId=411BF29102C9
void CSCVIS16Type::getMeasuredValue(csc::SignalID sigID, csc::Site site, double timeoutSec, double &value, bool &measureCompleted) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 sourceVal;
   csc::UINT32 count;
   //csc::UINT32 status;
   int val;
   CSCVIS16MeasMode mode;
   getMeasModeStored(sigID, mode);

   sigSiteToBrdChan(sigID, site, "getMeasuredValue()", slot, chanNum);
   cards[slot]->getMeasuredValue(chanNum, mode==Current, timeoutSec, sourceVal, count, measureCompleted);
   val = sourceVal;
   if(count > 0) {
      val /= (int)count;
   }

   CSCVIS16CardImp::VRange vRange;
   CSCVIS16CardImp::DiffVRange diffVRange;
   CSCVIS16CardImp::IRange iRange;

   switch(mode) {
      case Voltage:
         cards[slot]->getVRangeStored(chanNum, vRange);
         value = measDataToVoltage(val, vRange);
      break;
      case Current:
         cards[slot]->getIClampRangeStored(chanNum, iRange);
         value = measDataToCurrent(val, iRange);
      break;
      case DiffVM:
         cards[slot]->getDiffVMRange(chanNum, diffVRange);
         value = measDataToDiffVM(val, diffVRange);
      break;
      case ST_MUX:
         cards[slot]->getVRangeStored(chanNum, vRange);
         value = measDataToStMux(val, vRange);
      break;
      default: {
         value = 0.0;
      }
   }
}

/**
\brief Upload measurement values from meas RAM.
\param sigID Together with \esite this selects the board and channel for
              which this command is executed.
\param site Select active site for which the data should be uploaded.
            This makes it easier to upload data for a signal that spans multiple sites.
\param offset Offset in number of measured values to start data upload.
\param count Number of measurement values to upload. Count is automatically limited to the available number
             of measurements.
\param timeoutSec The timeout value in seconds. 
\retval values This vector gets the measured values. Be aware that it is cleared before new
               values are added.

There are only multiple values available if countinous mode is enabled with setContinuousMeasMode().
Otherwise there is always only the last measurement available. To start a new series of measurements
just call resetDigitizer() this resets both measurement and sample RAM
.               
\note The values are converted from the internal number representation to double
      values during upload. This conversion depends on measurement mode and
      range setting. This means that the uploaded values are only correct if the
      same measurement mode and range is set that was set when the data was
      acquired.
*****************************************************************************/
void CSCVIS16Type::getMeasData(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, double timeoutSec, std::vector<double> &values, bool &measureCompleted)
{
   int slot;
   csc::Channel chanNum;
   std::vector<csc::UINT32> sourceVal;
   int val;
   //csc::UINT32 status;
   csc::UINT32 sampleCount = 0;
   CSCVIS16MeasMode mode;
   getMeasModeStored(sigID, mode);

   sigSiteToBrdChan(sigID, site, "getMeasData()", slot, chanNum);
   cards[slot]->getMeasData(chanNum, mode==Current, offset, count, timeoutSec, sampleCount, sourceVal, measureCompleted);

   CSCVIS16CardImp::VRange vRange;
   CSCVIS16CardImp::DiffVRange diffVRange;
   CSCVIS16CardImp::IRange iRange;

   values.clear();
   values.resize(sourceVal.size());

   switch(mode) {
      case Voltage:
         cards[slot]->getVRangeStored(chanNum, vRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            val = sourceVal[cnt];
            if(count >0) {
               val /= (int)sampleCount;
            }
            values[cnt] = measDataToVoltage(val,vRange);
         }
      break;
      case Current:
         cards[slot]->getIClampRangeStored(chanNum, iRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            val = sourceVal[cnt];
            if(count >0) {
               val /= (int)sampleCount;
            }
            values[cnt] = measDataToCurrent(val, iRange);
         }
      break;
      case DiffVM:
         cards[slot]->getDiffVMRange(chanNum, diffVRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            val = sourceVal[cnt];
            if(count >0) {
               val /= (int)sampleCount;
            }
            values[cnt] = measDataToDiffVM(val, diffVRange);
         }
      break;
      case ST_MUX:
         cards[slot]->getVRangeStored(chanNum, vRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            val = sourceVal[cnt];
            if(count >0) {
               val /= (int)sampleCount;
            }
            values[cnt] = measDataToStMux(val,  vRange);
         }
      break;
   }
}

/**
\brief Get number of measurement values in meas RAM.
\param sigID Together with \esite this selects the board and channel for
              which this command is executed.
\retval count Number of measurement values currently in meas RAM.

\note If meas ram is full (or it's size is 0) the
      value returned by this function will not increase, even if additional measurements.
      are taken. If countinuous measurement is disabled with setContinuousMeasurement(),
      the maximum value is 1.
\sa setMemoryConfiguration()
******************************************************************************/
void CSCVIS16Type::getMeasCount(csc::SignalID sigID, csc::Site site, csc::UINT32& count)
{
   int slot;
   csc::Channel chanNum;
   
   sigSiteToBrdChan(sigID, site, "getMeasCount()", slot, chanNum);
   cards[slot]->getMeasCount(chanNum, count);
}

//##ModelId=411BF29102FA
/**
\brief Upload sample values from sample RAM.
\param sigID Together with \esite this selects the board and channel for which this command is executed.
\param site Select active site for which the data should be uploaded. This makes it easier to upload data for a signal that spans multiple sites.
\param offset Sample offset for data upload. If this is higher than 8192 (the theoretical maximum), it is set to (availableSampleCount - numSamplesPerMeasurement) so that samples of last measurement are read.
\param count Number of samples to upload. Count is automatically limited to the available number of samples.
\param timeoutSec The timeout value in seconds. 
\retval values This vector gets the sampled values. Be aware that it is cleared before new values are added.

Sample data from more than one measurement may be available if continuous measurement is enabled with setContinuousMeasMode(). 
To reset RAM addresses in continuous mode just call resetDigitizer().
When the digitizer runs out of memory it stops sampling, following samples are not stored.
               
\note The values are converted from the internal number representation to double values during upload. This conversion depends on measurement mode and range setting. This means that the uploaded values are only correct if the same measurement mode and range is set that was set when the data was acquired.
*****************************************************************************/
void CSCVIS16Type::getSampledValues(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, double timeoutSec, std::vector<double> &values, bool &measureCompleted) 
{
  int slot;
  csc::Channel chanNum;
  std::vector<int> sourceVal;
  //csc::UINT32 status;
  CSCVIS16MeasMode mode;
  getMeasModeStored(sigID, mode);

  sigSiteToBrdChan(sigID, site, "getSampledValues()", slot, chanNum);
  if(offset > 8192)
    cards[slot]->getLastSampledValues(chanNum, mode==Current, timeoutSec, sourceVal, measureCompleted);
  else
    cards[slot]->getSampledValues(chanNum, mode==Current, offset, count, timeoutSec, sourceVal, measureCompleted);

   CSCVIS16CardImp::VRange vRange;
   CSCVIS16CardImp::DiffVRange diffVRange;
   CSCVIS16CardImp::IRange iRange;

   values.clear();
   values.resize(sourceVal.size());

   switch(mode) {
      case Voltage:
         cards[slot]->getVRangeStored(chanNum, vRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            values[cnt] = measDataToVoltage(sourceVal[cnt], vRange);
         }
      break;
      case Current:
         cards[slot]->getIClampRangeStored(chanNum, iRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            values[cnt] = measDataToCurrent(sourceVal[cnt], iRange);
         }
      break;
      case DiffVM:
         cards[slot]->getDiffVMRange(chanNum, diffVRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            values[cnt] = measDataToDiffVM(sourceVal[cnt], diffVRange);
         }
      break;
      case ST_MUX:
         cards[slot]->getVRangeStored(chanNum, vRange);
         for(csc::UINT32 cnt = 0;cnt < sourceVal.size();++cnt) {
            values[cnt] = measDataToStMux(sourceVal[cnt], vRange);
         }
      break;
   }
}

bool CSCVIS16Type::waitForMeasurementCompletion(csc::SignalID sigID, csc::Site site, double timeoutSec)
{
   int slot;
   csc::Channel chanNum;
   sigSiteToBrdChan(sigID, site, "waitForMeasurementCompletion()", slot, chanNum);
   return cards[slot]->waitForMeasurementCompletion(chanNum, timeoutSec);
}

void CSCVIS16Type::setMeasTriggerLine(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) 
{
   FOR_EACH_CARD(setMeasTriggerLine(sigGroupID, trigger));
}


void CSCVIS16Type::getMeasTriggerLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getMeasTriggerLine()", slot, chanNum);
   cards[slot]->getMeasTriggerLine(chanNum, trigger);
}


void CSCVIS16Type::resetDigitizer(csc::SignalID sigGroupID) 
{
   FOR_EACH_CARD(resetDigitizer(sigGroupID));
}

/**
\brief Enable/disable continous measurements.
\param sigGroupID Selects the boards and channels the command is executed for.
\param enable When set to \etrue continouse measurement is eanabled, otherwise
              it is disabled. Default is disabled to stay compatible with previous
              versions.
              
When countinuous measurement is disabled (default) the sample and measurement RAM 
and the related counters are cleared before measurement starts. Otherwise each trigger
(external or with trigger() function) adds its data to measurement and sample RAM.
Until there is no space left \sa setMemoryConfiguration().
This is most useful when measurement is triggered by an external signal.
To check how many measurement resuls or samples are already stored use getMeasCount()
and getSampleCount();
*****************************************************************************/
void CSCVIS16Type::setContinuousMeasMode(csc::SignalID sigGroupID, bool enable)
{
   FOR_EACH_CARD(setContinuousMeasMode(sigGroupID, enable));
}

/**
\brief Read continuous meas mode setting for a channel.
\param sigID Selects the channel (first active channel is taken) to be used.
\retval enabled True if enabled, otherwise false.

Read value set with setContinuousMode(). Default is disabled.
***************************************************************************/
void CSCVIS16Type::getContinuousMeasMode(csc::SignalID sigID, bool& enabled)
{
   int slot;
   csc::Channel chanNum;
   
   sigToBrdChan(sigID, "getContinuousMeasMode()", slot, chanNum);
   cards[slot]->getContinuousMeasMode(chanNum, enabled);
}


void CSCVIS16Type::setGenerator(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) 
{
   FOR_EACH_CARD(setGenerator(sigGroupID, state));
}

void CSCVIS16Type::getGenerator(csc::SignalID sigID, enum vis16::CSCVIS16GateState &state) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getGenerator()", slot, chanNum);
   cards[slot]->getGenerator(chanNum, state);
}

void CSCVIS16Type::setGeneratorTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) 
{
   FOR_EACH_CARD(setGeneratorTrigger(sigGroupID, trigger));
}

void CSCVIS16Type::getGeneratorTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getGeneratorTrigger()", slot, chanNum);
   cards[slot]->getGeneratorTrigger(chanNum, trigger);
}

void CSCVIS16Type::setGeneratorTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source) 
{
   csc::UINT32 delayVal = delayToValue(delay);
   csc::UINT32 durationVal = delayToValue(duration);
   FOR_EACH_CARD(setGeneratorTimer(sigGroupID, delayVal, durationVal, source));
}

void CSCVIS16Type::getGeneratorTimer(csc::SignalID sigID,  double &delay, double &duration, vis16::CSCVIS16TriggerSource &source) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal, durationVal;

   sigToBrdChan(sigID, "getGeneratorTimer()", slot, chanNum);
   cards[slot]->getGeneratorTimer(chanNum, delayVal, durationVal, source);
   delay = valueToDelay(delayVal);
   duration = valueToDelay(durationVal);
}


void CSCVIS16Type::setGeneratorWaveform(csc::SignalID sigGroupID, const std::string& wfName)
{
   CSC::DMD::VISWaveform* wf = d->m_wMgr->getWaveform(wfName); // throws an error if waveform wa not found
   if(wf != 0) {
      // This is really something that sould not be necessary in C++
      // but I do not have a better solution.
      switch(wf->getType()) {
         case CSC::DMD::WF_SINE:
            d->m_sine = *(dynamic_cast<VISSineWaveImpl*>(wf));
            d->m_sine.applySettings(sigGroupID);
            break;
         case CSC::DMD::WF_RAMP:
            d->m_ramp = *(dynamic_cast<VISRampWaveImpl*>(wf));
            d->m_ramp.applySettings(sigGroupID);
            break;
         case CSC::DMD::WF_ARBITRARY:
            d->m_arbitrary = *(dynamic_cast<VISArbitraryWaveImpl*>(wf));
            d->m_arbitrary.applySettings(sigGroupID);
            break;
         default: {
            CSCErrorVIS16UnknownWaveformException e("VIS16Type::setGeneratorWaveform() - unknown waveform type");
            e.setFormattedMessage(e.getFormat(), wfName.c_str());
         }
      }
   } 
}

void CSCVIS16Type::getGeneratorWaveform(csc::SignalID sigID, std::string& wfName)
{
  int slot;
  csc::Channel chanNum;
  sigToBrdChan(sigID, "getGeneratorWaveform()", slot, chanNum);
  cards[slot]->getWaveformName(chanNum, wfName);
}


void CSCVIS16Type::setGeneratorStepTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger)
{
   FOR_EACH_CARD(setGeneratorStepTrigger(sigGroupID, trigger));
}

void CSCVIS16Type::getGeneratorStepTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine& trigger)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getGeneratorStepTrigger()", slot, chanNum);
   cards[slot]->getGeneratorStepTrigger(chanNum, trigger);
}




void CSCVIS16Type::setVLimitHi(csc::SignalID sigGroupID, double voh, double vRange) 
{
  double rVal = fabs(vRange);
  if (rVal > 60.0) {
    CSCErrorInvalidRangeException exc("VIS16Type::setVLimitHi() - out of range");
    exc.setFormattedMessage(exc.getFormat(), "voltage range for VIS16", "2V, 6V, 20V or 60V");
    THROW_FORMAT(exc);
  }

  CSCVIS16CardImp::VRange range;
  if      (rVal <= 2.0)
    range = CSCVIS16CardImp::V2;
  else if (rVal <= 6.0)
    range = CSCVIS16CardImp::V6;
  else if (rVal <= 20.0)
    range = CSCVIS16CardImp::V20;
  else // default
    range = CSCVIS16CardImp::V60;

  double vVal = fabs(voh);
  // voh must be within selected vRange + 15%, so comparators can be programmed
  // 15% more than actual range
  if (vVal > (rVal * 1.15)) {
    CSCErrorServicesVOutOfRngException exc("VIS16Type::setVLimitHi() - out of range");
    exc.setFormattedMessage(exc.getFormat(), vVal, -rVal, rVal);
    THROW_FORMAT(exc);
  }

  // convert voltage value to proper dac value
  csc::UINT32 voltage = voltageToCompDac(voh, range);
  FOR_EACH_CARD(setVOH(sigGroupID, voltage));
}


double CSCVIS16Type::getVLimitHi (csc::SignalID sigID) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 value = 0;
   CSCVIS16CardImp::VRange range = CSCVIS16CardImp::V60;

   sigToBrdChan(sigID, "getVLimitHi()", slot, chanNum);
   cards[slot]->getVRangeStored(chanNum, range);
   cards[slot]->getVOH(chanNum, value);

   // convert value to real voltage value, this also depends on the cuurent range
   return (compDacToVoltage(value, range));
}


void CSCVIS16Type::setVLimitLo(csc::SignalID sigGroupID, double vol, double vRange) 
{
  double rVal = fabs(vRange);
  if (rVal > 60.0) {
    CSCErrorInvalidRangeException exc("VIS16Type::setVLimitLo() - out of range");
    exc.setFormattedMessage(exc.getFormat(), "voltage range for VIS16", "2V, 6V, 20V or 60V");
    THROW_FORMAT(exc);
  }

  CSCVIS16CardImp::VRange range;
  if      (rVal <= 2.0)
    range = CSCVIS16CardImp::V2;
  else if (rVal <= 6.0)
    range = CSCVIS16CardImp::V6;
  else if (rVal <= 20.0)
    range = CSCVIS16CardImp::V20;
  else // default
    range = CSCVIS16CardImp::V60;

  double vVal = fabs(vol);
  // vol must be within selected vRange + 15%, so comparators can be programmed
  // 15% more than actual range
  if (vVal > (rVal * 1.15)) {
    CSCErrorServicesVOutOfRngException exc("VIS16Type::setVLimitLo() - out of range");
    exc.setFormattedMessage(exc.getFormat(), vVal, -rVal, rVal);
    THROW_FORMAT(exc);
  }

  // convert voltage value to proper dac value
  csc::UINT32 voltage = voltageToCompDac(vol, range);
  FOR_EACH_CARD(setVOL(sigGroupID, voltage));
}


double CSCVIS16Type::getVLimitLo (csc::SignalID sigID) 
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 value = 0;
   CSCVIS16CardImp::VRange range = CSCVIS16CardImp::V60;

   sigToBrdChan(sigID, "getVLimitLo()", slot, chanNum);
   cards[slot]->getVRangeStored(chanNum, range);
   cards[slot]->getVOL(chanNum, value);

   // convert value to real voltage value, this also depends on the cuurent range
   return(compDacToVoltage(value, range));
}


void CSCVIS16Type::setILimitHi(csc::SignalID sigGroupID, double ioh, double iRange) 
{
  double mult = getGangModeMult(sigGroupID);
  double rVal = fabs(iRange * mult);
  double rIoh = ioh * mult;
  double vrange = 0.0;
  getVRangeStored(sigGroupID, vrange);
  if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
    CSCErrorInvalidRangeException exc("VIS16Type::setILimitHi() - out of range");
    switch(getGangMode(sigGroupID)) {
    case SingleMode:
        exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                                "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
        break;
    case DualMode:
        exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                                "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
        break;
    }
    THROW_FORMAT(exc);
  }

  CSCVIS16CardImp::IRange range;
  if      (rVal <= 300e-9)
    range = CSCVIS16CardImp::I300n;
  else if (rVal <= 3e-6)
    range = CSCVIS16CardImp::I3u;
  else if (rVal <= 300e-6)
    range = CSCVIS16CardImp::I300u;
  else if (rVal <= 0.003)
    range = CSCVIS16CardImp::I3m;
  else if (rVal <= 0.03)
    range = CSCVIS16CardImp::I30m;
  else if (rVal <= 0.1)
    range = CSCVIS16CardImp::I100m;
  else // default
    range = CSCVIS16CardImp::I300m;

  // ioh must be within selected iRange + 15%, so comparators can be programmed
  // 15% more than actual range
  if ((rIoh < -(rVal * 1.15)) || (rIoh > (rVal * 1.15))) {
    CSCErrorServicesIOutOfRngException exc("VIS16Type::setILimitHi() - out of range");
    exc.setFormattedMessage(exc.getFormat(), ioh, iRange);
    THROW_FORMAT(exc);
  }

  // convert current value to proper dac value
  csc::UINT32 iohValue = currentToCompDac(rIoh, range);
  FOR_EACH_CARD(setIOH(sigGroupID, iohValue));
}


double CSCVIS16Type::getILimitHi (csc::SignalID sigID) 
{
   int slot;
   csc::Channel chanNum;
   CSCVIS16CardImp::IRange range = CSCVIS16CardImp::I300m;
   csc::UINT32 rawIoh;

   sigToBrdChan(sigID, "getILimitHi()", slot, chanNum);
   cards[slot]->getIClampRangeStored(chanNum, range);
   cards[slot]->getIOH(chanNum, rawIoh);

   return(compDacToCurrent(rawIoh, range));
}


void CSCVIS16Type::setILimitLo(csc::SignalID sigGroupID, double iol, double iRange) 
{
  double mult = getGangModeMult(sigGroupID);
  double rVal = fabs(iRange * mult);
  double rIol = iol * mult;
  double vrange = 0.0;
  getVRangeStored(sigGroupID, vrange);
  if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
    CSCErrorInvalidRangeException exc("VIS16Type::setILimitLo() - out of range");
    switch(getGangMode(sigGroupID)) {
    case SingleMode:
        exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                                "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
        break;
    case DualMode:
        exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                                "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
        break;
    }
    THROW_FORMAT(exc);
  }

  CSCVIS16CardImp::IRange range;
  if      (rVal <= 300e-9)
    range = CSCVIS16CardImp::I300n;
  else if (rVal <= 3e-6)
    range = CSCVIS16CardImp::I3u;
  else if (rVal <= 300e-6)
    range = CSCVIS16CardImp::I300u;
  else if (rVal <= 0.003)
    range = CSCVIS16CardImp::I3m;
  else if (rVal <= 0.03)
    range = CSCVIS16CardImp::I30m;
  else if (rVal <= 0.1)
    range = CSCVIS16CardImp::I100m;
  else // default
    range = CSCVIS16CardImp::I300m;

  // ioh must be within selected iRange + 15%, so comparators can be programmed
  // 15% more than actual range
  if ((rIol < -(rVal * 1.15)) || (rIol > (rVal * 1.15))) {
    CSCErrorServicesIOutOfRngException exc("VIS16Type::setILimitLo() - out of range");
    exc.setFormattedMessage(exc.getFormat(), iol, rVal);
    THROW_FORMAT(exc);
  }

  // convert current value to proper dac value
  csc::UINT32 iolValue = currentToCompDac(rIol, range);
  FOR_EACH_CARD(setIOL(sigGroupID, iolValue));
}


double CSCVIS16Type::getILimitLo (csc::SignalID sigID) 
{
   int slot;
   csc::Channel chanNum;
   CSCVIS16CardImp::IRange range = CSCVIS16CardImp::I300m;
   csc::UINT32 rawIol;

   sigToBrdChan(sigID, "getILimitLo()", slot, chanNum);
   cards[slot]->getIClampRangeStored(chanNum, range);
   cards[slot]->getIOL(chanNum, rawIol);

   return(compDacToCurrent(rawIol, range));
}


CSC::DMD::CSCCompareState CSCVIS16Type::getVComp(csc::SignalID sigID, csc::Site site)
{
   int slot;
   csc::Channel chanNum;
   UINT32 compStateMask = 0;
   sigSiteToBrdChan(sigID, site, "getVComp()", slot, chanNum);
   cards[slot]->getCompState(chanNum, compStateMask);
   compStateMask &= 0x0003;
   switch(compStateMask) {
      case 0:
         return CMPSTATE_L;
      case 2:
         return CMPSTATE_Z;
      default:
         return CMPSTATE_H;
   }
}


CSC::DMD::CSCCompareState CSCVIS16Type::getIComp(csc::SignalID sigID, csc::Site site)
{
   int slot;
   csc::Channel chanNum;
   UINT32 compStateMask = 0;
   sigSiteToBrdChan(sigID, site, "getIComp()", slot, chanNum);
   cards[slot]->getCompState(chanNum, compStateMask);
   compStateMask &= 0x000c;
   compStateMask >>= 2;
   switch(compStateMask) {
      case 0:
         return CMPSTATE_L;
      case 2:
         return CMPSTATE_Z;
      default:
         return CMPSTATE_H;
   }
}



void CSCVIS16Type::getCompState(csc::SignalID sigID, csc::Site site, csc::UINT32& state)
{
   int slot;
   csc::Channel chanNum;
   sigSiteToBrdChan(sigID, site, "getCompState()", slot, chanNum);
   cards[slot]->getCompState(chanNum, state);
}

//##ModelId=41DDCAAB0012
/**
\brief Load cal values from eeprom into shadow registers.
\param slot   Slot to be accessed.
\param mask unused

Rereads all calibration values from eeprom into hardware registers.
Since the mask parameter is not used there are always all cal values read.
\attention This does not update the calibration shadow registers. You have to
additionally call loadCalValues() for the shadow registers to be up to date.
*****************************************************************************/
void CSCVIS16Type::resetCalValues(csc::UINT32 slot, csc::UINT32 mask)
{
  if (cards[slot])
    cards[slot]->resetCalValues();
} 


//##ModelId=41DDCAAB0062
/**
\brief Load cal values from eeprom into shadow registers.
\param slot   Slot to be accessed.
\param mask This is a bit mask for the channels to be used.
            bit0 = Channel0 ... bit15 = CHannel15, any of bits 16-31
            refer to common values, for example resitor cal values.

This loads cal data for the selected channels into the software
shadow calibration registers.
This does NOT reset the calibration registers to the values of the eeprom,
but only the software copies of the registers.
Since the calibration registers are read only and are initialized automatically
on power up, this function is the only way to set the shadow registers to the
eeprom values.
\attention This function overwrites all shadow register values that were already change
by function writeCalReg().
****************************************************************************/
bool CSCVIS16Type::loadCalValues(csc::UINT32 slot, csc::UINT32 mask)
{
  
  bool ret = true;
  if (cards[slot])
    ret = cards[slot]->loadCalValues(mask);

  return(ret);
}

bool CSCVIS16Type::verifyCalChecksum(csc::UINT32 slot, csc::UINT32 mask)
{
  
  bool ret = true;
  if (cards[slot])
    ret = cards[slot]->verifyCalChecksum(mask);

  return(ret);
}


//##ModelId=41DDCAAB00A8
/**
\brief Store cal values from shadow registers into eeprom.
\param slot   Slot to be accessed.
\param mask This is a bit mask for the channels to be used.
            bit0 = Channel0 ... bit15 = CHannel15, any of bits 16-31
            refer to common values, for example resitor cal values.

This stores the calibration shadow registers for the selected channels in the
eeprom. Keep in mind that the shadow calibration registers must be filled with
loadCalValues() before they are changed with writeCalReg(), otherwise the data
may be partially uninitialized.
****************************************************************************/
void CSCVIS16Type::storeCalValues(csc::UINT32 slot, csc::UINT32 mask)
{
  if (cards[slot])
    cards[slot]->storeCalValues(mask);
}


//##ModelId=41DDCAAB00EE
/**
\brief Write a new value to a calibration register.
\param slot   Slot to be accessed.
\param channel The channel to be changed.
\param offset  The Register Offset (the calibration register)
\param data    The new value (only the lower 10 bit are used)

This function also sets the hardware register and the shadow calibration register.
\note Changing the calibration register does not immediately change the related
DAC because the calibration value is only used when the DAC value is written.
For the change to take affect also the DAC value must be written by calling
setVForce() for setting the voltage DAC e.g.
\attention The shadow register values set with this function are overwritten by
loadCalValues() and the hardware register values are overwritten by resetCalValues().
*****************************************************************************/
void CSCVIS16Type::writeCalReg(csc::UINT32 slot, int channel, csc::UINT32 offset, csc::UINT32 data)
{
  if (cards[slot])
    cards[slot]->writeCalReg(channel, offset, data);
}


/**
\brief Read calibration register value.
\param slot   Slot to be accessed.
\param channel The channel to be accessed.
\param offset  The Register Offset (the calibration register)
\param data    Referece to variable where the read value is stored
               (only the lower 10 bit are used)

This function read the calibration value from the specified calibration
shadow register.
\attention The shadow register values  are overwritten by
loadCalValues() and the hardware register values are overwritten by resetCalValues().
*****************************************************************************/
void CSCVIS16Type::readCalReg(csc::UINT32 slot, int channel, csc::UINT32 offset, csc::UINT32 &data)
{
  if (cards[slot])
    cards[slot]->readCalReg(channel, offset, data);
}


/**
\brief Read calibration register value.
\param slot   Slot to be accessed.
\param location This enum specifies the resistor this calibration value is for.
\param value The measured resistor value.

The value is internally stored as a 16bit unsigned integer value What is actually stored 
is an integer representation of the offset to the expected resistor value that 
is given by the location parameter.
The value is not stored into the eeprom until storeCalValues() is called with a mask
that has one of bits 16-32 set. (0x0001xxxx).
This information is stored in common data block of the eeprom.
*****************************************************************************/
void CSCVIS16Type::setResistorCalValue(csc::UINT32 slot, vis16::CSCVIS16EepromData location, double value)
{
  if (cards[slot])
    cards[slot]->setResistorCalValue(location, value);
}


/**
\brief Read calibration register value.
\param slot   Slot to be accessed.
\param location This enum specifies the resistor this calibration value is for.
\retval value This is the resistor value that is stored in the eeprom, or more 
              precisely the value that was read into software registers with
              function loadCalValues() or that was previously set with setResistorCalValue.
              
Values are read by loadCalValues() if on of bits 16-32 of the mask parameter is set.
(0x0001xxxx).
*****************************************************************************/
void CSCVIS16Type::getResistorCalValue(csc::UINT32 slot, vis16::CSCVIS16EepromData location, double &value)
{
  if (cards[slot])
    cards[slot]->getResistorCalValue(location, value);
}




// Memory Configuration

/**
\brief Configure per channel memory.
\param sigGroupID Selects the boards and channels for which this command is executed.
\param waveMemory Memory for generator waveforms.
\param measureMemory Memory for measurement results.
\param sampleMemory Sample Memory for measurement samples.
\param tmuMemrory Memory for tmu timer events.

There are 8K of memory available for each channel, which can be used for
waveforms, tmu time events, measurements and for samples.
The memory can be assigned to the uses in blocks of 1K. Any combination is possible
as long as the total number of 8K is not exceeded.
*****************************************************************************/
void CSCVIS16Type::setMemoryConfiguration(csc::SignalID sigGroupID, csc::UINT32 waveMemory, csc::UINT32 measureMemory, csc::UINT32 sampleMemory, csc::UINT32 tmuMemory)
{
  if (waveMemory + sampleMemory + measureMemory + tmuMemory > 8) {
    // throw exception memory configuration error
    CSCErrorOutOfRangeInStrException exc("VIS16Type::setMemoryConfiguration() - out of range");
    exc.setFormattedMessage(exc.getFormat(), "memory size (in Kbyte) for VIS16", "0", "8. The sum of all four memory sizes (in Kbyte) should not exceed 8.");
    THROW_FORMAT(exc);
  }

  csc::UINT32 config = 0;
  int pos = 0;
  // memory type has to be in the order as described in regef: wave, tmu, sample, meas
  // thus fill in config in the same order
  // use for loop instead of while loop for readability
  for (;    waveMemory > 0; --waveMemory) {
    config |= RTGenerator << pos;
    pos += 2;
  }
  for (;     tmuMemory > 0; --tmuMemory) {
    config |= RTTMU << pos;
    pos += 2;
  }
  for (;  sampleMemory > 0; --sampleMemory) {
    //config |= RTSample << pos;
    pos += 2;
  }
  int lastPos = 16;
  for (; measureMemory > 0; --measureMemory) {
    lastPos -= 2; // auto-decrement from last address in ram
    config |= RTMeas << lastPos;
  }

  // the remainder (unused) is sample memory by default
  FOR_EACH_CARD(setMemoryConfiguration(sigGroupID, config));
}

/**
\brief Configure per channel memory.
\param sigGroupID Selects the boards and channels for which this command is executed.
\retval waveMemory Memory for generator waveforms.
\retval measureMemory Memory for measurement results.
\retval sampleMemory Sample Memory for measurement samples.
\retval tmuMemory Memory for tmu timer events.

Read back memory configuration.
\sa setMemoryConfiguration()
*****************************************************************************/
void CSCVIS16Type::getMemoryConfiguration(csc::SignalID sigID, csc::UINT32 &waveMemory, csc::UINT32 &measureMemory, csc::UINT32 &sampleMemory, csc::UINT32 &tmuMemory)
{
  waveMemory = 0;
  measureMemory = 0;
  sampleMemory = 0;
  tmuMemory = 0;

  int slot;
  csc::Channel chanNum;
  sigToBrdChan(sigID, "getMemoryConfiguration()", slot, chanNum);
  csc::UINT32 config = 0;
  bool isValid = false;
  cards[slot]->getMemoryConfiguration(chanNum, config, isValid);
  // for older boards that do not support memory configuration isValid=false
  if (!isValid)
    return;

  config &= 0xFFFF; // make sure there are no invalid bits
  // calculate memory sizes 
  while (config) {
    switch (config & 0x3) {
    case RTMeas:
      ++measureMemory;
      break;
    case RTGenerator:
      ++waveMemory;
      break;
    case RTTMU:
      ++tmuMemory;
      break;
    default: // value is RTSample which is calculated later (default)
      break;
    }
    config >>= 2;
  }
  // meas ram is always at end of memory
  // unused memory are defaulted to sample ram
  sampleMemory = 8 - waveMemory - tmuMemory - measureMemory;
}

   
/**
\brief Set the trigger source for an internal trigger line (Extearnal and internal source).

\param slot   Slot to be accessed.
\param internalLine Must be one of Trg0..Trg15 (internal trigger lines).
\param source Can be an external trigger line (Trig_In0..Trig_In7) or the output
              of an comparator of a cannel (CompI1Trg..CompHysVTrg). 
              In this case the channel parameter specifies the related channel.
\param channel The channel used as trigger source. Only used if source is a
               comparator output.
               
The trigger source for an internal trigger line can be either an external trigger line
or an internal trigger source (one of the comparator outputs). The channel
parameter is only used when a comparator is selected as source, otherwise it
has no meaning.
So this funcion is use for routing external events to internal destinations, as
well as to route internal sources to external lines.
****************************************************************************/
void CSCVIS16Type::setTriggerSource(csc::UINT32 slot, int internalLine, int source, csc::UINT32 channel)
{
  // FIXME range check for parameters is missing
  if (cards[slot])
    cards[slot]->setTriggerSource(internalLine, source, channel);
}



                          
// Kelvin Test Functions
void CSCVIS16Type::setKelvinLink(csc::SignalID sigGroupID, bool link)
{
   FOR_EACH_CARD(setKelvinLink(sigGroupID, link));
}


void CSCVIS16Type::latchKelvinStatus(csc::SignalID sigGroupID)
{
   FOR_EACH_CARD(latchKelvinStatus(sigGroupID));
}


void CSCVIS16Type::doKelvinTest(csc::SignalID sigGroupID)
{
    setKelvinLink(sigGroupID, true);
    CSCUtilImpl::DMD_wait(1e-3);
    latchKelvinStatus(sigGroupID);
    setKelvinLink(sigGroupID, false);
}


void CSCVIS16Type::getKelvin(csc::SignalID sigID, csc::Site site, CSC::DMD::CSCKelvinResult& res)
{
   int slot;
   csc::Channel chanNum;

	sigSiteToBrdChan(sigID, site, "getKelvin()", slot, chanNum);
  cards[slot]->getKelvin(chanNum, res);
}




//##ModelId=411BF2910336
void CSCVIS16Type::readReg(csc::UINT32 slot, csc::UINT32 address,
                   csc::UINT32 &data, double time)
{
  if (cards[slot])
    // Pass in -1 to use default delay after read
    cards[slot]->readReg(address, data , time);
}


//##ModelId=411BF2910372
void CSCVIS16Type::writeReg(csc::UINT32 slot, csc::UINT32 address,
                             csc::UINT32 data, double time)
{
  if (cards[slot])
    cards[slot]->writeReg(address, data , time);
}



///////////////////////////////////////////////////////////////////////////////
// DIAG only interface methods
///////////////////////////////////////////////////////////////////////////////


//##ModelId=411BF2920017
void CSCVIS16Type::setDMMToCalSBus(csc::UINT32 slot, CSCVIS16GateState hiFOn, CSCVIS16GateState hiSOn, CSCVIS16GateState hiGuardOn,
                        CSCVIS16GateState loFOn, CSCVIS16GateState loSOn, CSCVIS16GateState loGuardOn)
{
  if (cards[slot])
    cards[slot]->setDMMToCalSBus(hiFOn, hiSOn, hiGuardOn, loFOn, loSOn, loGuardOn );
}



void CSCVIS16Type::setDMMCalSToCalBus(csc::UINT32 slot, vis16::CSCVIS16GateState hiSTSOn, vis16::CSCVIS16GateState hiFTSOn, vis16::CSCVIS16GateState hiFTFOn,
                        vis16::CSCVIS16GateState loSTSOn, vis16::CSCVIS16GateState loFTSOn, vis16::CSCVIS16GateState loFTFOn)
{
  if (cards[slot])
    cards[slot]->setDMMCalSToCalBus(hiSTSOn, hiFTSOn, hiFTFOn, loSTSOn, loFTSOn, loFTFOn );
}


//##ModelId=411BF2920071
void CSCVIS16Type::setCalibrationLoads(csc::UINT32 slot, CSCVIS16StCalLoad load)
{
  if (cards[slot])
    cards[slot]->setCalibrationLoads(load);
}


//##ModelId=411BF29200CB
void CSCVIS16Type::setChannelToCalBus(csc::UINT32 slot, csc::UINT32 channel, CSCVIS16GateState hiF, CSCVIS16GateState hiS,
                                      vis16::CSCVIS16GateState hiG,  CSCVIS16GateState loS, bool exclusive)
{
  if (cards[slot])
    cards[slot]->setChannelToCalBus(channel, hiF, hiS, hiG, loS, exclusive);
}


//##ModelId=411BF2920125
void CSCVIS16Type::setStMux(csc::UINT32 slot, CSCVIS16StMux sel)
{
  if (cards[slot])
    cards[slot]->setStMux(sel);
}


//##ModelId=411BF2920143
double CSCVIS16Type::getStMuxFactor(csc::UINT32 slot)
{
  if (cards[slot])
    return cards[slot]->getStMuxFactor();
  return 1.0;
}


//##ModelId=411BF2920193
void CSCVIS16Type::setAGNDToCalBus(csc::UINT32 slot, bool force, bool guard)
{
  if (cards[slot])
    cards[slot]->setAGNDToCalBus(force, guard);
}


///////////////////////////////////////////////////////////////////////////////
// private methods
///////////////////////////////////////////////////////////////////////////////

//##ModelId=411BF29201ED
vis16::GangMode CSCVIS16Type::getGangMode(csc::SignalID sigID)
{
   static GangMode oldMode = SingleMode;
   static csc::SignalID sig = 0;

   // use last value if signal has not changed
   // to avoid unneccesary calculations
   if(sig == sigID) {
      return oldMode;
   }

   int slot;
   bool status;
   csc::Channel chanNum = 0;

   status = getFirstSiteChanBySig(sigID, slot, chanNum);
   if(status) {
      oldMode =  d->m_gmTable[chanNum];
   } else {
      oldMode =  SingleMode;
   }
   return oldMode;
}


//##ModelId=411BF2920201
double CSCVIS16Type::getGangModeMult(csc::SignalID sigID)
{
   return 1.0 / static_cast<double>(getGangMode(sigID));
}

/**
\brief Convert voltage value to DAC value.

No range checking is done here overflow must be prohibited by caller
***********************************************************************************/
//##ModelId=411BF292021F
csc::UINT32 CSCVIS16Type::voltageToDac(double vForce, CSCVIS16CardImp::VRange range)
{
   double rng = s_vRanges[range];
   double fullRng = rng * 2.0;
   // DAC7654
   //return static_cast<csc::UINT32>( floor(((-vForce)+rng)*(65536.0/fullRng))+0.5 );

   // DAC5545
   return static_cast<csc::UINT32>( floor(((-vForce)+rng)*(65536.0/fullRng))+0.5 );
}


//##ModelId=411BF292023D
double CSCVIS16Type::dacToVoltage(csc::UINT32 voltage, CSCVIS16CardImp::VRange range)
{
   double rng = s_vRanges[range];
   double fullRng = rng * 2.0;
   // DAC7654
   //return -(((fullRng * ((double)voltage))/65536.0) - rng);

   // DAC5545
   return -(((fullRng * ((double)voltage))/65536.0) - rng);
}

//##ModelId=411BF2920265
csc::UINT32 CSCVIS16Type::posClampToDac(double clamp, CSCVIS16CardImp::IRange range)
{
   //static const double rngOvh = 1.0014521056;
   //static const double ranges[] = {300e-9*rngOvh, 3e-6*rngOvh, 300e-6*rngOvh, 30e-3*rngOvh,
   //                                300e-3*rngOvh, 300e-3*rngOvh};
   double rng = s_iRanges[range];
   // DAC7654
   //return static_cast<csc::UINT32>( floor((clamp * 65536.0) / rng)+0.5 );

   // DAC5545
   return static_cast<csc::UINT32>( floor( ((clamp*65536.0) / (rng)) + 0.5) );
}


//##ModelId=411BF2920283
double CSCVIS16Type::dacToPosClamp(csc::UINT32 clamp, CSCVIS16CardImp::IRange range)
{
   //static const double rngOvh = 1.0014521056;
   //static const double ranges[] = {300e-9*rngOvh, 3e-6*rngOvh, 300e-6*rngOvh, 30e-3*rngOvh,
   //                                300e-3*rngOvh, 300e-3*rngOvh};
   double rng = s_iRanges[range];
   // DAC7654
   //return ((((double)clamp) * rng) / 65536.0);

   // DAC5545
   return (((rng) * ((double)clamp))/65536.0);
}



//##ModelId=411BF29202A1
csc::UINT32 CSCVIS16Type::negClampToDac(double clamp, CSCVIS16CardImp::IRange range)
{
   return posClampToDac(fabs(clamp), range);
}



//##ModelId=411BF29202BF
double CSCVIS16Type::dacToNegClamp(csc::UINT32 clamp, CSCVIS16CardImp::IRange range)
{
   return -dacToPosClamp(clamp, range);
}




void CSCVIS16Type::rampSlewRateToDac(double value, double stepOffset, CSCModulationMode mode, 
                                      csc::UINT32& frequ, csc::UINT32& increment)
{
   //int stepWidth = 1;
   double f = fabs(value/stepOffset);
   sampleFrequToValue(f, mode, frequ, increment);

   //double maxFreq = 625e3;
   //if(mode == MODULATION_VOLTAGE) {
   //   maxFreq = 1.33e6;
   //}
   
//   stepWidth = static_cast<int>(floor((f / maxFreq) + 1.0));
//   
//   
//   if(stepWidth <= 64) {
//      f /= (double)stepWidth;
//      frequ = (csc::UINT32)(268435456.0 / 50e6 * f);
//      increment = stepWidth;
//   } else {
//      if(mode == MODULATION_VOLTAGE){
//         frequ = 0x6D3A06;
//      } else {
//         frequ = 0x333333;
//      }
//      increment = 64;
//   }
}


//double CSCVIS16Type::dacToRampSlewRate(csc::UINT32 value)
//{
//   csc::UINT32 steps = value >> 23;
//   csc::UINT32 frequ = value & 0x007fffff;
//   double f = ((double)frequ/67108864.0)*10000000.0 * (double)steps;
//   return 1.0/f;
//
//}


csc::UINT32 CSCVIS16Type::voltageToCompDac(double vForce, CSCVIS16CardImp::VRange range)
{
   double rng = s_vRanges[range];
   double fullRng = rng * 2.0 * 1.25; // the effective range is extended with
                                      // factor 1.25 to be able to set comparator
                                      // levels slightly out of the range. 
   return static_cast<csc::UINT32>( floor(vForce*(65536.0/fullRng))+0.5 + 32768.0);
}

double CSCVIS16Type::compDacToVoltage(csc::UINT32 voltage, CSCVIS16CardImp::VRange range)
{
   double rng = s_vRanges[range];
   double fullRng = rng * 2.0 * 1.25; // the effective range is extended with
                                      // factor 1.25 to be able to set comparator
                                      // levels slightly out of the range. 
   return ((((double)voltage) - 32768.0) * (fullRng/65536.0));
}

csc::UINT32 CSCVIS16Type::currentToCompDac(double current, CSCVIS16CardImp::IRange range)
{
   double rng = s_iRanges[range] * 2.0 * 1.25; // the effective range is extended with
                                         // factor 1.25 to be able to set comparator
                                         // levels slightly out of the range. 
   return static_cast<csc::UINT32>( floor( ((current*65536.0) / (rng)) + 0.5) +  32768.0);
}

double CSCVIS16Type::compDacToCurrent(csc::UINT32 current, CSCVIS16CardImp::IRange range)
{
   double rng = s_iRanges[range] * 2.0 * 1.25; // the effective range is extended with
                                          // factor 1.25 to be able to set comparator
                                          // levels slightly out of the range. 
   return ((((double)current) - 32768.0) * (rng/65536.0));
}


//csc::UINT32 CSCVIS16Type::delayToDac(double delay)
//{
//   if(delay > 0.065536) { // delays longer than 65.535ms need other range
//      return 0x010000 + (csc::UINT32)(delay / 100e-6);
//   } else {
//      return (csc::UINT32)(delay / 1e-6);
//   }
//}



//double CSCVIS16Type::dacToDelay(csc::UINT32 delay)
//{
//   if(delay & 0x010000) {
//      return 100e-6 * (double)(delay & 0x0ffff);
//   } else {
//      return 1e-6 * (double)(delay & 0x0ffff);
//   }
//}


//##ModelId=411BF29202DE
csc::UINT32 CSCVIS16Type::sampleFreqToDac(double freq)
{
   const double mult = 67108864.0 / 10e6;
   return static_cast<csc::UINT32>( floor(freq * mult)+0.5 );
}


//##ModelId=411BF29202F2
double CSCVIS16Type::dacToSampleFreq(csc::UINT32 freq)
{
   const double mult = 10e6 / 67108864.0; // 10Mhz * 2^26
   return static_cast<double>(freq) * mult;
}


//##ModelId=411BF29203E2
void CSCVIS16Type::sigToBrdChan(csc::SignalID sigID, const std::string& caller, int &brd,
                      csc::Channel& chan)
{
   int slot;
   csc::Channel chanNum;
   bool status;

   status = getFirstSiteChanBySig(sigID, slot, chanNum);
   if (status == false) {
      std::string msg = "VIS16Type::";
      msg += caller;
      CSCErrorServicesInvalidResInfoException e(msg);
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
   }
   brd = slot;
   chan = chanNum;
}

//##ModelId=411BF2930040
void CSCVIS16Type::sigSiteToBrdChan(csc::SignalID sigID, csc::Site site, const std::string& caller,
                                    int &brd, csc::Channel& chan)
{
   int slot;
   csc::Channel chanNum;
   bool status;

   status = getChanBySigSite(sigID, site, slot, chanNum);
   if (status == false) {
      std::string msg = "VIS16Type::";
      msg += caller;
      CSCErrorServicesInvalidResInfoException e(msg);
      e.setFormattedMessage(e.getFormat());
      THROW_FORMAT(e);
   }
   brd = slot;
   chan = chanNum;
}


//##ModelId=411BF29301F9
csc::UINT32 CSCVIS16Type::delayToValue(double delay)
{
   csc::UINT32 delayVal;
   // if delay is smaller then 200ns use no delay at all 
   if (delay<200e-9)
   	delayVal = 0;
   else
      delayVal = static_cast<csc::UINT32>( floor(delay / 100e-9)+0.5 )-1;
   return delayVal;
}

//##ModelId=411BF2930217
double CSCVIS16Type::valueToDelay(csc::UINT32 value)
{
   //double delay;
   //   delay = ((double)value + 1.0) * 100e-9;
   //return delay;
   return CSCVIS16CardImp::valueToDelay(value);
}


//##ModelId=411BF2920310
double CSCVIS16Type::vRangeToValue(CSCVIS16CardImp::VRange range)
{
   double vRange;
   switch(range) {
      case CSCVIS16CardImp::V2:
         vRange = 2.0;
         break;
      case CSCVIS16CardImp::V6:
         vRange = 6.0;
         break;
      case CSCVIS16CardImp::V20:
         vRange = 20.0;
         break;
      default: {
         vRange = 60.0;
         }
   }
   return vRange;
}


//##ModelId=411BF2920324
double CSCVIS16Type::iRangeToValue(CSCVIS16CardImp::IRange range)
{
   double iRange;
   switch(range) {
      case CSCVIS16CardImp::I300n:
         iRange = 300e-9;
         break;
      case CSCVIS16CardImp::I3u:
         iRange = 3e-6;
         break;
      case CSCVIS16CardImp::I300u:
         iRange = 300e-6;
         break;
      case CSCVIS16CardImp::I3m:
         iRange = 0.003;
         break;
      case CSCVIS16CardImp::I30m:
         iRange = 0.03;
         break;
      case CSCVIS16CardImp::I100m:
         iRange = 0.1;
         break;
      default: {
         iRange = 0.3;
         }
   }
   return iRange;
}


//##ModelId=411BF2920338
double CSCVIS16Type::measDataToVoltage(int voltage, CSCVIS16CardImp::VRange range)
{
   //double rng = s_vRanges[range];

   // full range is basically    range *2.0
   // there is then another correction factor that is a voltage devider
   // with a 7.32KOhm and a 11.5KOhm resistor the transforms the 4V scaled full scale
   // voltage to the 5V range input of the ADC.
   //const double Rx64 = 1.0/((1.0/7.32) + (1.0/240.0)); // 4CH version
   //const double Rx64 = 7.1;
   //double fullRng = rng * (2.0 * ((2.5*11.5)/(4.0 * Rx64)) );
   //return -((double)voltage * (fullRng / 65536.0));
   return -((double)voltage * getVMeasRangeLSB((vis16::CSCVIS16VRange)range));
}


//##ModelId=411BF2920356
double CSCVIS16Type::measDataToCurrent(int current, CSCVIS16CardImp::IRange range)
{
   const double Rx64 = 7.1;
   double rng = s_iRanges[range];
   double fullRng = rng * (2.0 * ((2.5*11.5)/(4.0 * Rx64)) );
   return -((double)current * (fullRng / 65536.0));
}



//##ModelId=411BF2920374
double CSCVIS16Type::measDataToDiffVM(int voltage, CSCVIS16CardImp::DiffVRange range)
{
              // diff ranges       20mV   200mV  2V    10V
   static const double ranges[] = {125.0, 12.5,  1.25, 0.25};
   double vu = ranges[range];
   double gainFactor = ((10.0+50.0) / 50.0) / vu;

   double fullRng = 2.0 * 2.5 * gainFactor;
   return -((double)voltage * (fullRng / 65536.0));
}



//##ModelId=411BF2920392
double CSCVIS16Type::measDataToStMux(int voltage, CSCVIS16CardImp::VRange range)
{
   double fullRng = 5.0;
   return (double)voltage * (fullRng / 65536.0);
}


bool CSCVIS16Type::sineFrequToValue(double frequency, csc::UINT32& freqValue, csc::UINT32& increment)
{
   // maximum sample frequency = 625KHz
   const double MaxFrq = 625e3 / 1024.0;
     
   const double counterRes = 268435456.0 / 50e6;// 2^28/50MHz
   freqValue = 0;
   increment = 0;
   double incVal = ceil(frequency/MaxFrq);
   increment = static_cast<csc::UINT32>(incVal) -1;
   frequency = (frequency * 1024.0) /incVal;
   freqValue = static_cast<csc::UINT32>((frequency * counterRes) + 0.5);
   return (increment < 512);
}


bool CSCVIS16Type::sampleFrequToValue(double frequency, CSCModulationMode mode,
                                      csc::UINT32& freqValue, csc::UINT32& increment)
{
   // maximum sample frequency = 625KHz
   double maxFreq = 625e3;
   if(mode == MODULATION_VOLTAGE) {
      maxFreq = 1.33e6;
   }
     
   const double counterRes = 268435456.0 / 50e6;// 2^28/50MHz
   freqValue = 0;
   increment = 0;
   double incVal = ceil(frequency/maxFreq);
   
   if (incVal == 0) {
     increment = 0;
   } else {
     increment = static_cast<csc::UINT32>(incVal) -1;
     frequency /= incVal;
   }
   
   freqValue = static_cast<csc::UINT32>((frequency * counterRes) + 0.5);
   return (increment < 512);
}




csc::UINT32 CSCVIS16Type::sinePhaseToValue(double phase)
{
   phase = phase / 360.0 - floor(phase / 360.0);
   double value = phase * 1024.0 + 0.5;
   return static_cast<csc::UINT32>(value);
}


csc::UINT32 CSCVIS16Type::amplitudeToVValue(double amplitude, CSCVIS16CardImp::VRange range)
{
   double rangeFactor = s_apiVRanges[range] / s_vRanges[range];
   double ampFactor = amplitude / s_apiVRanges[range];
   csc::UINT32 value = (csc::UINT32)(65536.0 * (ampFactor * rangeFactor));
   if(value == 0) {
      value = 1;
   } else if(value > 65535) {
      value = 0;
   }
   return value;
}

csc::UINT32 CSCVIS16Type::amplitudeToIValue(double amplitude, CSCVIS16CardImp::IRange range)
{
   double rangeFactor = s_apiIRanges[range] / s_iRanges[range];
   double ampFactor = amplitude / s_apiIRanges[range];
   csc::UINT32 value = (csc::UINT32)(65536.0 * (ampFactor * rangeFactor));
   if(value == 0) {
      value = 1;
   } else if(value > 65535) {
      value = 0;
   }
   return value;
}



double CSCVIS16Type::waveToVValueFactor(CSCVIS16CardImp::VRange range)
{
   double rangeFactor = 1.0 / s_vRanges[range];
   return rangeFactor * 32768.0;
}

double CSCVIS16Type::waveToIValueFactor(CSCVIS16CardImp::IRange range)
{
   double rangeFactor = 1.0 / s_iRanges[range];
   return rangeFactor * 32768.0;
}



csc::UINT32 CSCVIS16Type::minMaxToVValue(double value, CSCVIS16CardImp::VRange range)
{
   double rangeFactor = s_apiVRanges[range] / s_vRanges[range];
   double ampFactor = value / s_apiVRanges[range];
   csc::UINT32 regValue = (int)(32768.0 * (ampFactor * rangeFactor));
   return regValue;
}

csc::UINT32 CSCVIS16Type::minMaxToIValue(double value, CSCVIS16CardImp::IRange range)
{
   double rangeFactor = s_apiIRanges[range] / s_iRanges[range];
   double ampFactor = value / s_apiIRanges[range];
   csc::UINT32 regValue = (int)(32768.0 * (ampFactor * rangeFactor));
   return regValue;
}


double CSCVIS16Type::tmsFcRegDataToValue(csc::UINT32 value, double duration)
{
   return ((double)value) / duration; 
}


double CSCVIS16Type::tmsIcRegDataToValue(csc::UINT32 value)
{
   return ((double)value) * 10e-9; 
}


csc::UINT32 CSCVIS16Type::tmsConvertStatus(csc::UINT32 value)
{
   value &= 0x0300;
   csc::UINT32 res = 0;
   if((value == 0x0000) || (value == 0x0100)) {
      res = TMS_BUSY;
      if(value == 0x0100) {
         res += TMS_MEASURING;
      }
   } else if(value == 0x0300) {
      res = TMS_OVERFLOW;
   } else { // 0x200, measurement complete
      res = 0;
   }
   return res;
}


//##ModelId=411BF29301C7
bool CSCVIS16Type::getChanBySigSite(csc::SignalID sigID, csc::Site site,
                             int &slot,
                             csc::Channel &chanNum)
{
    csc::ResID  resID = 0;
    CSCRM_ResourceInfo *pResInfo;
    std::vector<CSCRM_ResChannelPair*>* pPairList;
    //std::vector<csc::Site> *qualifiedSites;

     // Get Resource and channel pair list.
    pPairList = m_pRsMap->getResChannel(sigID, site);
    if(!pPairList) {
        return false;
    }

    // Get resource id of first res/chan pair to get module/slot number.
    resID = (*pPairList)[0]->getResource();
    chanNum = (*pPairList)[0]->getChannel();

    pResInfo = m_pRsMap->getResourceInfoByID(resID);
    if(!pResInfo) {
        return false;
    }

    slot = pResInfo->getSlot();
    return true;
}


//##ModelId=411BF293022B
double CSCVIS16Type::getLineFrequency()
{
  static double lineFrequ = 0.0;
  if (lineFrequ)
    return lineFrequ;

   // use the LineFreq keyword defined in $DMD/sys/dmd.env
   CSCEnv *env = CSCEnv::getInstance();
  std::string const &lineFreq(env->getEnv("LineFreq"));
  lineFrequ = (lineFreq.empty()) ? 50.0 : atof(lineFreq.c_str());
  return lineFrequ;
}

// The following functions are to support the user APIs
void CSCVIS16Type::gateOn(csc::SignalID sigGroupID) 
{
    setVIGates(sigGroupID, On, On);
}

void CSCVIS16Type::gateOff(csc::SignalID sigGroupID) 
{
    setVIGates(sigGroupID, Off, Off);
}

void CSCVIS16Type::setVoltageSlewRate(csc::SignalID sigGroupID, const CSCSlewRateSetting slewRate) 
{
    if (slewRate == SLEW_SLOW) {
        setSlewRate(sigGroupID, Slow);
    } else {
        setSlewRate(sigGroupID, Fast);
    }
}

void CSCVIS16Type::getVoltageSlewRate(csc::SignalID sigGroupID, CSCSlewRateSetting &slewRate) 
{
    CSCVIS16Timing rate;
    getSlewRate(sigGroupID, rate);
    if (rate == Slow) {
        slewRate = SLEW_SLOW;
    } else {
        slewRate = SLEW_FAST;
    }
}

void CSCVIS16Type::setCompensation(csc::SignalID sigGroupID, CSCCompensationSetting compensation) 
{
    switch (compensation) {
    case COMP_VERY_SLOW:
        setSettlingTime(sigGroupID, VerySlow);
        break;
    case COMP_SLOW:
        setSettlingTime(sigGroupID, Slow);
        break;
    case COMP_NORMAL:
        setSettlingTime(sigGroupID, Fast);
        break;
    case COMP_FAST:
        setSettlingTime(sigGroupID, Fast);
        break;
    case COMP_VERY_FAST:
        setSettlingTime(sigGroupID, VeryFast);
        break;
    }
}

void CSCVIS16Type::getCompensation(csc::SignalID sigGroupID, CSCCompensationSetting &compensation) 
{
    CSCVIS16Timing rate;
    getSettlingTime(sigGroupID, rate);
    switch (rate) {
    case VerySlow:
        compensation = COMP_VERY_SLOW;
        break;
    case Slow:
        compensation = COMP_SLOW;
        break;
    case Fast:
        compensation = COMP_FAST;
        break;
    case VeryFast:
        compensation = COMP_VERY_FAST;
        break;
    }
}

void CSCVIS16Type::connect(csc::SignalID sigGroupID) 
{
    setOGateHigh(sigGroupID, On);
    setOGateLow(sigGroupID, On);
}

void CSCVIS16Type::disconnect(csc::SignalID sigGroupID) 
{
    setOGateHigh(sigGroupID, Off);
    setOGateLow(sigGroupID, Off);
}

void CSCVIS16Type::open(csc::SignalID sigGroupID, const CSCVISConns connection) 
{
    switch (connection) {
    case VIS_KELVIN_LINK:
        unlinkFS(sigGroupID);
        break;
    case VIS_KELVIN_CLAMP:
        setClampFS(sigGroupID, false);
        break;
    case VIS_MODULATION:
        setMGate(sigGroupID, Off);
        break;
    default:
        // the relay/gate with no individual controlling would fall into here
        CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::open() - This enum is not supported on specified instrument.");
        e.setFormattedMessage(e.getFormat(), " with the given connection type");
        THROW_FORMAT(e);
        break;
    }
}

void CSCVIS16Type::close(csc::SignalID sigGroupID, const CSCVISConns connection) 
{
    switch (connection) {
    case VIS_KELVIN_LINK:
        linkFS(sigGroupID);
        break;
    case VIS_KELVIN_CLAMP:
        setClampFS(sigGroupID, true);
        break;
    case VIS_MODULATION:
        setMGate(sigGroupID, On);
        break;
    case VIS_LO_FORCE:
        // This relay is alwayse closed
        break;
    default:
        // the relay/gate with no individual controlling would fall into here
        CSCErrorServicesInstrTypeNotSupportAPIException e("CInstrumentType::close() - This enum is not supported on specified instrument.");
        e.setFormattedMessage(e.getFormat(), " with the given connection type");
        THROW_FORMAT(e);
        break;
    }
}

void CSCVIS16Type::getSampleDataCount(csc::SignalID sigID, csc::Site site, csc::UINT32 &sampleCount)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getSampleDataCount()", slot, chanNum);

  csc::UINT32 sampleCountVal;
  cards[slot]->getSampleDataCount(chanNum, sampleCountVal);
  sampleCount = sampleCountVal;
}

void CSCVIS16Type::setIForce(csc::SignalID sigGroupID, const double range, const double current) 
{
    setIClamp(sigGroupID, range, fabs(current), -fabs(current));
}

void CSCVIS16Type::getIForce(csc::SignalID sigGroupID, double &current) 
{
    getIPosClamp(sigGroupID, current);
}


void CSCVIS16Type::resetAlarms(csc::SignalID sigGroupID) 
{
    FOR_EACH_CARD(resetAlarms(sigGroupID));
}

csc::UINT32 CSCVIS16Type::getAlarmStatus(csc::SignalID sigID) 
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "getAlarmStatus()", slot, chanNum);
   return cards[slot]->getAlarmStatus(chanNum);
}

void CSCVIS16Type::setVGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState vGate) 
{
    setVIGates(sigGroupID, vGate, DNC);
}

void CSCVIS16Type::setIGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState iGate) 
{
    setVIGates(sigGroupID, DNC, iGate);
}


CSCConnectStatus CSCVIS16Type::getConnectStatus(csc::SignalID sigGroupID, CSCVISConns connection) 
{
    bool status = false;
    CSCConnectStatus connStatus;
    CSCVIS16GateState gate;

    switch (connection) {
    case VIS_HI_FORCE:
    case VIS_HI_SENSE:
    case VIS_HI_GUARD:
        getOGateHigh(sigGroupID, gate);
        if (gate == Off) {
            connStatus = DISCONNECT;
        } else {
            connStatus = CONNECT;
        }
        break;
    case VIS_LO_FORCE:
        // always connect
        connStatus = CONNECT;
        break;
    case VIS_LO_SENSE:
        getOGateLow(sigGroupID, gate);
        if (gate == Off) {
            connStatus = DISCONNECT;
        } else {
            connStatus = CONNECT;
        }
        break;
    case VIS_KELVIN_LINK:
        getLinkFS(sigGroupID, status);
        if (status == true) {
            connStatus = CONNECT;
        } else {
            connStatus = DISCONNECT;
        }
        break;
    case VIS_KELVIN_CLAMP:
        getClampFS(sigGroupID, status);
        if (status == true) {
            connStatus = CONNECT;
        } else {
            connStatus = DISCONNECT;
        }
        break;
    case VIS_MODULATION:
        getMGate(sigGroupID, gate);
        if (gate == Off) {
            connStatus = DISCONNECT;
        } else {
            connStatus = CONNECT;
        }
        break;
    default:
        // No such relay/gate available on this instrument
        connStatus = DISCONNECT;
        break;
    }
    return connStatus;
}





double CSCVIS16Type::getVRangeValue(CSCVIS16VRange rng)
{
  return s_vRanges[(CSCVIS16CardImp::VRange)rng];
}


double CSCVIS16Type::getVRangeLSB(CSCVIS16VRange rng)
{
   return (s_vRanges[(CSCVIS16CardImp::VRange)rng] / 32768.0);
}


double CSCVIS16Type::getVDiffRangeValue(CSCVIS16VDiffRange rng)
{
   return s_vDiffRanges[(CSCVIS16CardImp::DiffVRange)rng];
}


double CSCVIS16Type::getVDiffRangeLSB(CSCVIS16VDiffRange rng)
{
   return (s_vDiffRanges[(CSCVIS16CardImp::DiffVRange)rng] / 32768.0);
}


double CSCVIS16Type::getIRangeValue(CSCVIS16IRange rng)
{
   return (s_iRanges[(CSCVIS16CardImp::IRange)rng] * s_iRngOvh);
}


double CSCVIS16Type::getIRangeLSB(CSCVIS16IRange rng)
{
   return ((s_iRanges[(CSCVIS16CardImp::IRange)rng] * s_iRngOvh ) / 32768.0);
}


double CSCVIS16Type::getVMeasRangeLSB(vis16::CSCVIS16VRange rng)
{
   return (getVMeasRangeValue(rng)*2.0) / 65536.0;
}


double CSCVIS16Type::getVMeasRangeValue(vis16::CSCVIS16VRange rng)
{
   double range = s_vRanges[rng];
   const double Rx64 = 7.1;
   return (range * ((2.5*11.5)/(4.0 * Rx64)));
}


int CSCVIS16Type::getBoardVersion(csc::UINT32 slot)
{
  if (cards[slot])
    return cards[slot]->getBoardVersion();
  return 0;
}

VISWaveform* CSCVIS16Type::createSineWave(const std::string& name, CSCModulationMode mode)
{
   VISWaveform* w = d->m_wMgr->createSineWave(name);
   w->setModulationMode(mode);
   return w;
}


VISWaveform* CSCVIS16Type::getWaveform(const std::string& name)
{
   return d->m_wMgr->getWaveform(name);
}


bool CSCVIS16Type::downloadWaveform(csc::SignalID sigGroupID, const std::string& wName)
{
   double rangeStored=0.0;
   double waveMult = 1.0;
   double minVal=0.0, maxVal=0.0;
   VISArbitraryWaveImpl* aw = dynamic_cast<VISArbitraryWaveImpl*>(getWaveform(wName));
   if(aw == 0) {
      return false;
   }
   DspWaveform* wave = aw->getWaveformData();
   wave->minMaxMeas(DspWaveform::wfcValue ,&minVal, &maxVal, (int*)0, (int*)0);
   if (minVal < 0.0)
     minVal = -minVal;
   if (maxVal < 0.0)
     maxVal = -maxVal;
   double maxAmpl = (minVal > maxVal) ? minVal : maxVal;
   
   if(!aw->rangeSet()) {
      if(aw->modulationMode() == MODULATION_VOLTAGE) {
         getVRangeStored(sigGroupID, rangeStored);
      } else if(aw->modulationMode() == MODULATION_CURRENT) {
         getIClampRangeStored(sigGroupID, rangeStored);
      }
   } else {
      rangeStored = fabs(aw->getRange());
   }
   
   if(aw->modulationMode() == MODULATION_VOLTAGE) {
      // error if m_range == 0 or m_range > MaxVForce
      if (rangeStored > 60.0) {
         CSCErrorInvalidRangeException exc("VIS16Type::downloadWaveform() - amplitude out of range");
         exc.setFormattedMessage(exc.getFormat(), "forcing voltage range for VIS16", "2V, 6V, 20V or 60V");
         THROW_FORMAT(exc);
      }
      CSCVIS16CardImp::VRange rngVal;
      if      (rangeStored <= 2.0)
         rngVal = CSCVIS16CardImp::V2;
      else if (rangeStored <= 6.0)
         rngVal = CSCVIS16CardImp::V6;
      else if (rangeStored <= 20.0)
         rngVal = CSCVIS16CardImp::V20;
      else // default
         rngVal = CSCVIS16CardImp::V60;

      // all wave values must be within range
      if (maxAmpl > rangeStored) {
         CSCErrorServicesVOutOfRngException e("VIS16Type::downloadWaveform() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), maxAmpl, rangeStored);
         THROW_FORMAT(e);
      }
      waveMult = waveToVValueFactor(rngVal);
   } 
   else if(aw->modulationMode() == MODULATION_CURRENT) {
      double mult = getGangModeMult(sigGroupID);
      double rVal = fabs(rangeStored * mult);
      double vrange = 0.0;
      getVRangeStored(sigGroupID, vrange);
      if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
          CSCErrorInvalidRangeException exc("VIS16Type::downloadWaveform() - amplitude out of range");
          switch(getGangMode(sigGroupID)) {
          case SingleMode:
              exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                                      "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
              break;
          case DualMode:
              exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                                      "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
              break;
          }
          THROW_FORMAT(exc);
      }

      CSCVIS16CardImp::IRange rngVal;
      if      (rVal <= 300e-9)
         rngVal = CSCVIS16CardImp::I300n;
      else if (rVal <= 3e-6)
         rngVal = CSCVIS16CardImp::I3u;
      else if (rVal <= 300e-6)
         rngVal = CSCVIS16CardImp::I300u;
      else if (rVal <= 0.003)
         rngVal = CSCVIS16CardImp::I3m;
      else if (rVal <= 0.03)
         rngVal = CSCVIS16CardImp::I30m;
      else if (rVal <= 0.1)
         rngVal = CSCVIS16CardImp::I100m;
      else // default
         rngVal = CSCVIS16CardImp::I300m;

      // all wave values must be within range
      if (maxAmpl > rangeStored) {
         CSCErrorServicesIOutOfRngException e("VIS16Type::downloadWaveform() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), maxAmpl, rangeStored);
         THROW_FORMAT(e);
      }
      waveMult = waveToIValueFactor(rngVal);
   }
#ifdef VISDEBUG
//    double * tmpData = wave->getDoubleDataPtr();
//    int cnt = wave->getElementCount();
//    cout << "CSCVIS16Type::loadWaveform  waveMult=" <<  waveMult << endl;
//    for(int i = 0;i < cnt;i++){
//       cout << tmpData[i] << endl;
//    }
#endif
   //wave->mult(65536.0);
   wave->mult(waveMult);
   // DspWaveform* longWave= new DspWaveform(wave->getElementCount(), DspWaveform::wftRLong, "_visTempDownloadIntWave", false);
   // wave->encode(DspWaveform::edcTwosComp, 16, &longWave);
   //int count = longWave->getElementCount();
   //int *data = longWave->getIntDataPtr();
   int count = wave->getElementCount(); 
   double* data = wave->getDoubleDataPtr();
   // convert into unsigned int values.
   csc::UINT32 value;
   std::vector<csc::UINT32>waveData;
   int tmpValue;
   for(int i = 0;i < count;i++) {
      tmpValue = static_cast<int>(data[i] + 0.5);
      value = static_cast<csc::UINT32>(tmpValue & 0x0000ffff);
      waveData.push_back(value);
   }
   // now download data to memory.
   FOR_EACH_CARD(loadWaveform(sigGroupID, aw->getOffset(), waveData));
   //delete longWave;
   return true;
}


// bool CSCVIS16Type::downloadNormalisedWaveform(csc::SignalID sigGroupID, std::string const &wName)
// {
//    double minVal=0.0, maxVal=0.0;
//    VISArbitraryWaveImpl* aw = dynamic_cast<VISArbitraryWaveImpl*>(getWaveform(wName));
//    if(aw == 0) {
//       return false;
//    }
//    DspWaveform* wave = aw->getWaveformData();
//    wave->minMaxMeas(DspWaveform::wfcValue ,&minVal, &maxVal, (int*)0, (int*)0);
//    if((minVal >= 0.0) && (maxVal <= 1.0)) {
//       wave->mult(65536.0);
//       wave->add(32768.0);
//       DspWaveform* longWave=0;
//       wave->encode(DspWaveform::edcTwosComp, 0, &longWave);
//       int count = longWave->getElementCount();
//       int *data = longWave->getIntDataPtr();
//       // convert into unsigned int values.
//       csc::UINT32 value;
//       std::vector<csc::UINT32>waveData;
//       for(int i = 0;i < count;i++) {
//          value = static_cast<csc::UINT32>(data[i]);
//          waveData.push_back(value);
//       }
//       // now download data to memory.
//       FOR_EACH_CARD(loadWaveform(sigGroupID, aw->getOffset(), waveData));
//       delete longWave;
//    } else  {
//      // error invalid waveform taken, call wave.norm() first
//      // raise exception
//      return false;
//    }
//    return true;
// }



double CSCVIS16Type::getVRangeMaxVal(CSCVIS16CardImp::VRange range)
{
   if(range != CSCVIS16CardImp::InvalidVRng) {
      return s_apiVRanges[range] + getVRangeLSB((CSCVIS16VRange)range);
   } else {
      return 0.0;
   }
}


double CSCVIS16Type::getIRangeMaxVal(CSCVIS16CardImp::IRange range)
{
   if(range != CSCVIS16CardImp::InvalidIRng) {
      return s_apiIRanges[range] + getIRangeLSB((CSCVIS16IRange)range);
   } else {
      return 0.0;
   }
}



   


void CSCVIS16Type::removeWaveform(const std::string& name)
{
   d->m_wMgr->deleteWaveform(name);
}




CSCVIS16Type::SineWave::SineWave() :
   VISSineWaveImpl()
{
}


CSCVIS16Type::SineWave::~SineWave()
{
}

CSCVIS16Type::SineWave& CSCVIS16Type::SineWave::operator=(const VISSineWaveImpl& wave)
{
   return dynamic_cast<CSCVIS16Type::SineWave&>(VISSineWaveImpl::operator=(wave));
}

void CSCVIS16Type::SineWave::applySettings(csc::SignalID sigGroupID) 
{
   double rangeStored=0.0;
   UINT32 amplitudeVal = 0;
   UINT32 frequencyVal=0;
   UINT32 incrementVal=0;
   UINT32 phaseOffsetVal=0;
   UINT32 loopVal=0;
   CSCVIS16Type* vis = m_inst;
   if(!rangeSet()) {
      if(modulationMode() == MODULATION_VOLTAGE) {
         vis->getVRangeStored(sigGroupID, rangeStored);
      } else if(modulationMode() == MODULATION_CURRENT) {
         vis->getIClampRangeStored(sigGroupID, rangeStored);
      }
   } else {
     rangeStored = fabs(getRange());
   }
   if(modulationMode() == MODULATION_VOLTAGE) {
      if (rangeStored > 60.0) {
         CSCErrorInvalidRangeException exc("VIS16Type::SineWave::applySettings() - amplitude out of range");
         exc.setFormattedMessage(exc.getFormat(), "forcing voltage range for VIS16", "2V, 6V, 20V or 60V");
         THROW_FORMAT(exc);
      }

      CSCVIS16CardImp::VRange range;
      if      (rangeStored <= 2.0)
         range = CSCVIS16CardImp::V2;
      else if (rangeStored <= 6.0)
         range = CSCVIS16CardImp::V6;
      else if (rangeStored <= 20.0)
         range = CSCVIS16CardImp::V20;
      else // default
         range = CSCVIS16CardImp::V60;

      // vForce must be within selected vRange
      if (getAmplitude() > rangeStored) {
         CSCErrorServicesVOutOfRngException e("VIS16Type::SineWave::applySettings() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), getAmplitude(), rangeStored);
         THROW_FORMAT(e);
      }
      amplitudeVal = vis->amplitudeToVValue(getAmplitude(), range);
      phaseOffsetVal = vis->sinePhaseToValue(getPhaseOffset());
   } 
   else if(modulationMode() == MODULATION_CURRENT) {
      double mult = vis->getGangModeMult(sigGroupID);
      double rVal = fabs(rangeStored * mult);
      double vrange = 0.0;
      vis->getVRangeStored(sigGroupID, vrange);
      if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
         CSCErrorInvalidRangeException exc("VIS16Type::SineWave::applySettings() - amplitude out of range");
         switch(vis->getGangMode(sigGroupID)) {
         case SingleMode:
            exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                                    "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
            break;
         case DualMode:
            exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                                    "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
            break;
         }
         THROW_FORMAT(exc);
      }

      CSCVIS16CardImp::IRange range;
      if      (rVal <= 300e-9)
          range = CSCVIS16CardImp::I300n;
      else if (rVal <= 3e-6)
          range = CSCVIS16CardImp::I3u;
      else if (rVal <= 300e-6)
          range = CSCVIS16CardImp::I300u;
      else if (rVal <= 0.003)
          range = CSCVIS16CardImp::I3m;
      else if (rVal <= 0.03)
          range = CSCVIS16CardImp::I30m;
      else if (rVal <= 0.1)
          range = CSCVIS16CardImp::I100m;
      else // default
          range = CSCVIS16CardImp::I300m;

      // iClamp must be within selected vRange
      if(getAmplitude()  > rVal) {
         CSCErrorServicesIOutOfRngException e("VIS16Type::SineWave::applySettings() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), getAmplitude(), rVal);
         THROW_FORMAT(e);
      }
      amplitudeVal = vis->amplitudeToIValue(2 * getAmplitude() * mult, range);
      phaseOffsetVal = vis->sinePhaseToValue(getPhaseOffset() + 180);
   }
   vis->sineFrequToValue(getFrequency(), frequencyVal, incrementVal);
   loopVal = getWaveformRepeat() * 0x0400;
   FOR_EACH_CARD_WAVE( setModulationMode(sigGroupID, modulationMode()));
   FOR_EACH_CARD_WAVE( setGeneratorMode(sigGroupID, ::Sine, getSingleStep(), false, true) );
   FOR_EACH_CARD_WAVE( setFrequency(sigGroupID, frequencyVal) );
   FOR_EACH_CARD_WAVE( setIncrement(sigGroupID, incrementVal) );
   FOR_EACH_CARD_WAVE( setInitialValue(sigGroupID, phaseOffsetVal) );
   FOR_EACH_CARD_WAVE( setAmplitude(sigGroupID, amplitudeVal) );
   FOR_EACH_CARD_WAVE( setLoopCount(sigGroupID, loopVal) );
}



CSCVIS16Type::RampWave::RampWave() :
   VISRampWaveImpl()
{
}


CSCVIS16Type::RampWave::~RampWave()
{
}

CSCVIS16Type::RampWave& CSCVIS16Type::RampWave::operator=(const VISRampWaveImpl& wave)
{
   return dynamic_cast<CSCVIS16Type::RampWave&>(VISRampWaveImpl::operator=(wave));
}

void CSCVIS16Type::RampWave::applySettings(csc::SignalID sigGroupID) 
{
   double rangeStored=0.0;
   UINT32 minValueReg=0;
   UINT32 maxValueReg=0;
   UINT32 frequencyReg=0;
   UINT32 incrementReg=0;
   UINT32 loopReg=0;
   CSCVIS16Type* vis = m_inst;
   if(!rangeSet()) {
      if(modulationMode() == MODULATION_VOLTAGE) {
         vis->getVRangeStored(sigGroupID, rangeStored);
      } else if(modulationMode() == MODULATION_CURRENT) {
         vis->getIClampRangeStored(sigGroupID, rangeStored);
      }
   } else {
      rangeStored = fabs(getRange());
   }

   bool forward;

   if(modulationMode() == MODULATION_VOLTAGE) {
      if (rangeStored > 60.0) {
         CSCErrorInvalidRangeException exc("VIS16Type::RampWave::applySettings() - amplitude out of range");
         exc.setFormattedMessage(exc.getFormat(), "forcing voltage range for VIS16", "2V, 6V, 20V or 60V");
         THROW_FORMAT(exc);
      }

      CSCVIS16CardImp::VRange range;
      if      (rangeStored <= 2.0)
         range = CSCVIS16CardImp::V2;
      else if (rangeStored <= 6.0)
         range = CSCVIS16CardImp::V6;
      else if (rangeStored <= 20.0)
         range = CSCVIS16CardImp::V20;
      else // default
         range = CSCVIS16CardImp::V60;

      // vForce must be within selected vRange
      if (fabs(getMinValue()) > rangeStored) {
         CSCErrorServicesVOutOfRngException e("VIS16Type::RampWave::applySettings() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), getMinValue(), rangeStored);
         THROW_FORMAT(e);
      }
      if (fabs(getMaxValue()) > rangeStored) {
         CSCErrorServicesVOutOfRngException e("VIS16Type::RampWave::applySettings() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), getMaxValue(), rangeStored);
         THROW_FORMAT(e);
      }
      if (getMinValue() > getMaxValue()) {
         std::ostringstream str;
         str << "minValue=" << getMinValue() << " maxValue=" << getMaxValue()
             << ", max value must be greater then minValue!";
         CSCErrorInvalidParam exc("VIS16Type::RampWave::applySettings() - minValue is greater than maxValue");
         exc.setFormattedMessage(exc.getFormat(), str.str().c_str());
         THROW_FORMAT(exc);
      }
      minValueReg = vis->minMaxToVValue(getMinValue(), range);
      maxValueReg = vis->minMaxToVValue(getMaxValue(), range);
      vis->rampSlewRateToDac(getSlewRate(), vis->getVRangeLSB((CSCVIS16VRange)range), modulationMode(), frequencyReg, incrementReg );
      forward = getSlewRate() > 0;
   } 
   else if(modulationMode() == MODULATION_CURRENT) {
      double mult = vis->getGangModeMult(sigGroupID);
      double rVal = fabs(rangeStored * mult);
      double vrange = 0.0;
      vis->getVRangeStored(sigGroupID, vrange);
      if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
         CSCErrorInvalidRangeException exc("VIS16Type::RampWave::applySettings() - amplitude out of range");
         switch(vis->getGangMode(sigGroupID)) {
         case SingleMode:
            exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                                    "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
            break;
         case DualMode:
            exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                                    "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
            break;
         }
         THROW_FORMAT(exc);
      }

      CSCVIS16CardImp::IRange range;
      if      (rVal <= 300e-9)
          range = CSCVIS16CardImp::I300n;
      else if (rVal <= 3e-6)
          range = CSCVIS16CardImp::I3u;
      else if (rVal <= 300e-6)
          range = CSCVIS16CardImp::I300u;
      else if (rVal <= 0.003)
          range = CSCVIS16CardImp::I3m;
      else if (rVal <= 0.03)
          range = CSCVIS16CardImp::I30m;
      else if (rVal <= 0.1)
          range = CSCVIS16CardImp::I100m;
      else // default
          range = CSCVIS16CardImp::I300m;

      // iClamp must be within selected vRange
      if (fabs(getMinValue()) > rangeStored) {
         CSCErrorServicesIOutOfRngException e("VIS16Type::RampWave::applySettings() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), getMinValue(), rangeStored);
         THROW_FORMAT(e);
      }
      if (fabs(getMaxValue()) > rangeStored) {
         CSCErrorServicesIOutOfRngException e("VIS16Type::RampWave::applySettings() - amplitude out of range");
         e.setFormattedMessage(e.getFormat(), getMaxValue(), rangeStored);
         THROW_FORMAT(e);
      }
      maxValueReg = vis->minMaxToIValue(-getMinValue() * mult, range);
      minValueReg = vis->minMaxToIValue(-getMaxValue() * mult, range);
      vis->rampSlewRateToDac(-getSlewRate() * mult, vis->getIRangeLSB((CSCVIS16IRange) range), modulationMode(), frequencyReg, incrementReg);
      forward = -getSlewRate() > 0;
   }
   // FIXME recheck this calculation, what happens if the result would a real value e.g. 5.3
   loopReg = getWaveformRepeat() * ((maxValueReg - minValueReg) / (incrementReg+1) + 1) - 2;
   FOR_EACH_CARD_WAVE( setModulationMode(sigGroupID, modulationMode()));
   FOR_EACH_CARD_WAVE( setGeneratorMode(sigGroupID, ::Ramp, getSingleStep(), false, forward) );
   FOR_EACH_CARD_WAVE( setStartValue(sigGroupID, minValueReg) );
   if(forward) {
      FOR_EACH_CARD_WAVE( setInitialValue(sigGroupID, minValueReg) );
   } else  {
      FOR_EACH_CARD_WAVE( setInitialValue(sigGroupID, maxValueReg) );
   }
   FOR_EACH_CARD_WAVE( setStopValue(sigGroupID, maxValueReg) );
   FOR_EACH_CARD_WAVE( setFrequency(sigGroupID, frequencyReg) );
   FOR_EACH_CARD_WAVE( setIncrement(sigGroupID, incrementReg) );
   FOR_EACH_CARD_WAVE( setAmplitude(sigGroupID, 0) );
   FOR_EACH_CARD_WAVE( setLoopCount(sigGroupID, loopReg) );
}



CSCVIS16Type::ArbitraryWave::ArbitraryWave() :
    VISArbitraryWaveImpl()
{
}


CSCVIS16Type::ArbitraryWave::~ArbitraryWave()
{
}


CSCVIS16Type::ArbitraryWave& CSCVIS16Type::ArbitraryWave::operator=(const VISArbitraryWaveImpl& wave)
{
   return dynamic_cast<CSCVIS16Type::ArbitraryWave&>(VISArbitraryWaveImpl::operator=(wave));
}


void CSCVIS16Type::ArbitraryWave::applySettings(csc::SignalID sigGroupID)
{
   double rangeStored=0.0;
   UINT32 amplitudeVal=0;
   UINT32 frequencyVal=0;
   UINT32 incrementVal=0;
   UINT32 loopVal=0;
   CSCVIS16Type* vis = m_inst;
   if(amplitudeSet()) {
      if(!rangeSet()) {
         if(modulationMode() == MODULATION_VOLTAGE) {
            vis->getVRangeStored(sigGroupID, rangeStored);
         } else if(modulationMode() == MODULATION_CURRENT) {
            vis->getIClampRangeStored(sigGroupID, rangeStored);
         }
      } else {
         rangeStored = fabs(getRange());
      }
      if(modulationMode() == MODULATION_VOLTAGE) {
         if (rangeStored > 60.0) {
            CSCErrorInvalidRangeException exc("VIS16Type::ArbitraryWave::applySettings() - amplitude out of range");
            exc.setFormattedMessage(exc.getFormat(), "forcing voltage range for VIS16", "2V, 6V, 20V or 60V");
            THROW_FORMAT(exc);
         }

         CSCVIS16CardImp::VRange range;
         if      (rangeStored <= 2.0)
            range = CSCVIS16CardImp::V2;
         else if (rangeStored <= 6.0)
            range = CSCVIS16CardImp::V6;
         else if (rangeStored <= 20.0)
            range = CSCVIS16CardImp::V20;
         else // default
            range = CSCVIS16CardImp::V60;

         // vForce must be within selected vRange
         if (getAmplitude() > rangeStored) {
            CSCErrorServicesVOutOfRngException e("VIS16Type::ArbitraryWave::applySettings() - amplitude out of range");
            e.setFormattedMessage(e.getFormat(), getAmplitude(), rangeStored);
            THROW_FORMAT(e);
         }
         amplitudeVal = vis->amplitudeToVValue(getAmplitude(), range);
      } 
      else if(modulationMode() == MODULATION_CURRENT) {
         double mult = vis->getGangModeMult(sigGroupID);
         double rVal = fabs(rangeStored * mult);
         double vrange = 0.0;
         vis->getVRangeStored(sigGroupID, vrange);
         if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
            CSCErrorInvalidRangeException exc("VIS16Type::ArbitraryWave::applySettings() - amplitude out of range");
            switch(vis->getGangMode(sigGroupID)) {
            case SingleMode:
               exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                                       "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
               break;
            case DualMode:
               exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                                       "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
               break;
            }
            THROW_FORMAT(exc);
         }

         CSCVIS16CardImp::IRange range;
         if      (rVal <= 300e-9)
             range = CSCVIS16CardImp::I300n;
         else if (rVal <= 3e-6)
             range = CSCVIS16CardImp::I3u;
         else if (rVal <= 300e-6)
             range = CSCVIS16CardImp::I300u;
         else if (rVal <= 0.003)
             range = CSCVIS16CardImp::I3m;
         else if (rVal <= 0.03)
             range = CSCVIS16CardImp::I30m;
         else if (rVal <= 0.1)
             range = CSCVIS16CardImp::I100m;
         else // default
             range = CSCVIS16CardImp::I300m;

         // iClamp must be within selected vRange
         if(getAmplitude()  > rVal) {
            CSCErrorServicesIOutOfRngException e("VIS16Type::ArbitraryWave::applySettings() - amplitude out of range");
            e.setFormattedMessage(e.getFormat(), getAmplitude(), rVal);
            THROW_FORMAT(e);
         }
         amplitudeVal = vis->amplitudeToIValue(getAmplitude(), range);
      }
   }
   // FIXME check of offset, startPos and stopPos is required to detect invalid values
   vis->sampleFrequToValue(getSampleFrequency(), modulationMode(), frequencyVal, incrementVal);
   loopVal = getWaveformRepeat() * (getStopPos() - getStartPos());
   FOR_EACH_CARD_WAVE( setModulationMode(sigGroupID, modulationMode()));
   FOR_EACH_CARD_WAVE( setGeneratorMode(sigGroupID, ::Arbitrary, getSingleStep(), false, true) );
   FOR_EACH_CARD_WAVE( setFrequency(sigGroupID, frequencyVal) );
   FOR_EACH_CARD_WAVE( setIncrement(sigGroupID, incrementVal) );
   FOR_EACH_CARD_WAVE( setStartValue(sigGroupID,(UINT32)(getOffset() + getStartPos()) ));
   FOR_EACH_CARD_WAVE( setStopValue(sigGroupID, (UINT32)(getOffset() + getStopPos()) ));
   FOR_EACH_CARD_WAVE( setInitialValue(sigGroupID, (UINT32)(getOffset() + getStartPos()) ));
   FOR_EACH_CARD_WAVE( setAmplitude(sigGroupID, amplitudeVal) );
   FOR_EACH_CARD_WAVE( setLoopCount(sigGroupID, loopVal) );
}



void CSCVIS16Type::tmsSignalClear(csc::SignalID sigID)
{
}


void CSCVIS16Type::tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
{
   FOR_EACH_CARD(tmsSetStartLine(sigID, line));
}


vis16::CSCVIS16TriggerLine CSCVIS16Type::tmsGetStartLine(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsGetStartLine()", slot, chanNum);
   return cards[slot]->tmsGetStartLine(chanNum);
}


void CSCVIS16Type::tmsSetStopLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
{
   FOR_EACH_CARD(tmsSetStopLine(sigID, line));
}


vis16::CSCVIS16TriggerLine CSCVIS16Type::tmsGetStopLine(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsGetStopLine()", slot, chanNum);
   return cards[slot]->tmsGetStopLine(chanNum);
}


void CSCVIS16Type::tmsFcTrigger(csc::SignalID sigID)
{
   FOR_EACH_CARD(tmsSetMeasMode(sigID, CSCVIS16CardImp::FrequencyCounter));
   FOR_EACH_CARD(tmsStopArmTimer(sigID));
   FOR_EACH_CARD(tmsSetArm(sigID, Timer));
   FOR_EACH_CARD(tmsTriggerArmTimer(sigID));
}



csc::UINT32 CSCVIS16Type::tmsFcGetStatus(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsFcGetStatus()", slot, chanNum);
   return tmsConvertStatus(cards[slot]->tmsFcGetStatus(chanNum));
}



double CSCVIS16Type::tmsFcGetMeasData(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 data;

   sigToBrdChan(sigID, "tmsFcGetMeasData()", slot, chanNum);
   data = cards[slot]->tmsFcGetMeasData(chanNum);
   return tmsFcRegDataToValue(data, tmsFcGetMeasPeriod(sigID)); 
}



void CSCVIS16Type::tmsFcSetMeasPeriod(csc::SignalID sigID, const double period)
{
   FOR_EACH_CARD(tmsSetMeasMode(sigID, CSCVIS16CardImp::FrequencyCounter));
   FOR_EACH_CARD(tmsSetArmTimer(sigID, delayToValue(0.0), delayToValue(period), T_Soft));
}


double CSCVIS16Type::tmsFcGetMeasPeriod(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delay;
   csc::UINT32 duration;
   vis16::CSCVIS16TriggerSource source;
   
   sigToBrdChan(sigID, "tmsFcGetMeasPeriod()", slot, chanNum);
   cards[slot]->tmsGetArmTimer(chanNum, delay, duration, source);
   return valueToDelay(duration);
}



void CSCVIS16Type::tmsIcTrigger(csc::SignalID sigID)
{
   FOR_EACH_CARD(tmsSetMeasMode(sigID, CSCVIS16CardImp::IntervalCounter));
   FOR_EACH_CARD(tmsStopArmTimer(sigID));
   FOR_EACH_CARD(tmsSetArm(sigID, Timer));
   FOR_EACH_CARD(tmsSetArmTimer(sigID, delayToValue(0.0), delayToValue(5.0), T_Soft));
   FOR_EACH_CARD(tmsTriggerArmTimer(sigID));
}



csc::UINT32 CSCVIS16Type::tmsIcGetStatus(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsIcGetStatus()", slot, chanNum);
   return tmsConvertStatus(cards[slot]->tmsIcGetStatus(chanNum));
}



double CSCVIS16Type::tmsIcGetMeasData(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 data;

   sigToBrdChan(sigID, "tmsIcGetMeasData()", slot, chanNum);
   data = cards[slot]->tmsIcGetMeasData(chanNum);
   return tmsIcRegDataToValue(data);
}



void CSCVIS16Type::tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity)
{
   FOR_EACH_CARD(tmsIcSetStartSlope(sigID, polarity));
}



void CSCVIS16Type::tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity)
{
   FOR_EACH_CARD(tmsIcSetStopSlope(sigID, polarity));
}



CSC::DMD::CSCPolarity CSCVIS16Type::tmsIcGetStartSlope(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsIcGetStartSlope()", slot, chanNum);
   return cards[slot]->tmsIcGetStartSlope(chanNum);
}



CSC::DMD::CSCPolarity CSCVIS16Type::tmsIcGetStopSlope(csc::SignalID sigID)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsIcGetStopSlope()", slot, chanNum);
   return cards[slot]->tmsIcGetStopSlope(chanNum);
}


void CSCVIS16Type::tmsIcSetArm(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state)
{
   FOR_EACH_CARD(tmsSetMeasMode(sigGroupID, CSCVIS16CardImp::IntervalCounter));
   FOR_EACH_CARD(tmsSetArm(sigGroupID, state));
}


void CSCVIS16Type::tmsIcGetArm(csc::SignalID sigID, vis16::CSCVIS16GateState &state)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsGetArm()", slot, chanNum);
   cards[slot]->tmsGetArm(chanNum, state);
}


void CSCVIS16Type::tmsIcSetArmTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger)
{
   FOR_EACH_CARD(tmsSetArmTrigger(sigGroupID, trigger));
}


void CSCVIS16Type::tmsIcGetArmTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger)
{
   int slot;
   csc::Channel chanNum;

   sigToBrdChan(sigID, "tmsGetArmTrigger()", slot, chanNum);
   cards[slot]->tmsGetArmTrigger(chanNum, trigger);
}


void CSCVIS16Type::tmsIcSetArmTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source)
{
   FOR_EACH_CARD(tmsStopArmTimer(sigGroupID));
   csc::UINT32 delayVal = delayToValue(delay);
   csc::UINT32 durationVal = delayToValue(duration);
   FOR_EACH_CARD(tmsSetArmTimer(sigGroupID, delayVal, durationVal, source));
}


void CSCVIS16Type::tmsIcGetArmTimer(csc::SignalID sigGroupID,  double& delay, double& duration, vis16::CSCVIS16TriggerSource& source)
{
   int slot;
   csc::Channel chanNum;
   csc::UINT32 delayVal, durationVal;

   sigToBrdChan(sigGroupID, "tmsGetArmTimer()", slot, chanNum);
   cards[slot]->tmsGetArmTimer(chanNum, delayVal, durationVal, source);
   delay = valueToDelay(delayVal);
   duration = valueToDelay(durationVal);
}


bool CSCVIS16Type::getVRangeStored(csc::SignalID sigID, double &vRange)
{
  int slot;
  csc::Channel chanNum;
  sigToBrdChan(sigID, "getVRangeStored()", slot, chanNum);

  CSCVIS16CardImp::VRange range = CSCVIS16CardImp::V60;
  cards[slot]->getVRangeStored(chanNum, range);
  vRange = vRangeToValue(range);
  return true;
}

void CSCVIS16Type::getIClampRangeStored(csc::SignalID sigID, double &iRange)
{
  int slot;
  csc::Channel chanNum;
  sigToBrdChan(sigID, "getIClampRangeStored()", slot, chanNum);

  CSCVIS16CardImp::IRange range = CSCVIS16CardImp::I300m;
  cards[slot]->getIClampRangeStored(chanNum, range);
  iRange = iRangeToValue(range) / getGangModeMult(sigID);
}

void CSCVIS16Type::getMeasModeStored(csc::SignalID sigID, vis16::CSCVIS16MeasMode &mode)
{
  int slot;
  csc::Channel chanNum;
  sigToBrdChan(sigID, "getMeasModeStored()", slot, chanNum);
  cards[slot]->getMeasModeStored(chanNum, mode);
}

void CSCVIS16Type::routeEvents(csc::Slot const slot, std::map<const CSCEvent, csc::RouteID, CSCEvent> const &mapEvents, std::set<csc::UINT32> const &setEventLines, std::multimap<csc::UINT32, CSCEvent const *> &mapConnections)
{
  if (cards[slot])
    cards[slot]->routeEvents(mapEvents, setEventLines, mapConnections);
}

void CSCVIS16Type::clearRoutes(const Slot slot)
{
  if (cards[slot])
    cards[slot]->clearRoutes();
}

void CSCVIS16Type::connectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "connectSyncEvent()", slot, chanNum);

  cards[slot]->connectSyncEvent(chanNum, eventType, syncLine);
}

void CSCVIS16Type::disconnectSyncEvent(SignalID sigID, Site site, CSCEventType eventType, int syncLine)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "disconnectSyncEvent()", slot, chanNum);

  cards[slot]->disconnectSyncEvent(chanNum, eventType, syncLine);
}

void CSCVIS16Type::disconnectAllSyncEvents()
{
  FOR_EACH_CARD(disconnectAllSyncEvents());
}


void 
CSCVIS16Type::visSetGenModulationMode(csc::SignalID sigGroupID, CSC::DMD::CSCModulationMode mode)
{
  FOR_EACH_CARD( setModulationMode(sigGroupID, mode) );
}

void
CSCVIS16Type::visGetGenModulationMode(csc::SignalID sigID, 
                                      csc::Site     site,
                                      CSC::DMD::CSCModulationMode &mode)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getModulationMode()", slot, chanNum);
  cards[slot]->getModulationMode(chanNum, mode);
}


void 
CSCVIS16Type::visSetGeneratorMode(csc::SignalID sigGroupID, vis16::CSCVIS16Waveforms waveform, bool extStep, bool extDir, bool forward)
{
  FOR_EACH_CARD( setGeneratorMode(sigGroupID, 
                                  waveform, 
                                  extStep, 
                                  extDir, 
                                  forward) );
}

void
CSCVIS16Type::visGetGeneratorStepMode( csc::SignalID sigID, 
                                       csc::Site site,
                                       bool& useStepMode)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getGeneratorStepMode()", slot, chanNum);
  cards[slot]->getGeneratorStepMode(chanNum, useStepMode);

}

void 
CSCVIS16Type::visGetGenDirectionForward(csc::SignalID sigID, 
                                        csc::Site site,
                                        bool& useForward)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getDirectionForward()", slot, chanNum);
  cards[slot]->getDirectionForward( chanNum, useForward ); 
}

void 
CSCVIS16Type::visSetGenFrequency(csc::SignalID sigGroupID, csc::UINT32 frequ)
{
  FOR_EACH_CARD( setFrequency(sigGroupID, frequ) );
}

void
CSCVIS16Type::visGetGenFrequency(csc::SignalID sigID, 
                                 csc::Site     site,
                                 csc::UINT32 &frequ)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getFrequency()", slot, chanNum);
  cards[slot]->getFrequency(chanNum, frequ );
}

void 
CSCVIS16Type::visSetGenIncrement(csc::SignalID sigGroupID, csc::UINT32 increment)
{
  FOR_EACH_CARD( setIncrement(sigGroupID, increment) );
}

void 
CSCVIS16Type::visGetGenIncrement(csc::SignalID sigID, 
                                 csc::Site     site,
                                 csc::UINT32 &increment)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getIncrement()", slot, chanNum);
  cards[slot]->getIncrement(chanNum, increment);
}

void 
CSCVIS16Type::visSetGenStartValue(csc::SignalID sigGroupID, csc::UINT32 value)
{
  FOR_EACH_CARD( setStartValue(sigGroupID, value) );
}

void 
CSCVIS16Type::visGetGenStartValue(csc::SignalID sigID, 
                                  csc::Site     site,
                                  csc::UINT32 &value)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getStartValue()", slot, chanNum);
  cards[slot]->getStartValue(chanNum, value);
}

void 
CSCVIS16Type::visSetGenStopValue(csc::SignalID sigGroupID, csc::UINT32 value)
{
  FOR_EACH_CARD( setStopValue(sigGroupID, value));
}

void 
CSCVIS16Type::visGetGenStopValue(csc::SignalID sigID, 
                                 csc::Site     site,
                                 csc::UINT32 &value)
{
  int slot;
  csc::Channel chanNum;
  sigToBrdChan(sigID, "getStopValue()", slot, chanNum);
  sigSiteToBrdChan(sigID, site, "getStopValue()", slot, chanNum);
  cards[slot]->getStopValue(chanNum, value);
}

void 
CSCVIS16Type::visSetGenInitialValue(csc::SignalID sigGroupID, csc::UINT32 phase)
{
  FOR_EACH_CARD( setInitialValue(sigGroupID, phase) );
}

void 
CSCVIS16Type::visGetGenInitialValue(csc::SignalID sigID, 
                                    csc::Site     site,
                                    csc::UINT32 &phase)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getInitialValue()", slot, chanNum);
  cards[slot]->getInitialValue(chanNum, phase);
}

void 
CSCVIS16Type::visSetGenAmplitude(csc::SignalID sigGroupID, csc::UINT32 amplitude)
{
  FOR_EACH_CARD( setAmplitude(sigGroupID, amplitude) );
}

void 
CSCVIS16Type::visGetGenAmplitude(csc::SignalID sigID, 
                                 csc::Site     site,
                                 csc::UINT32 &amplitude)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getAmplitude()", slot, chanNum);
  cards[slot]->getAmplitude(chanNum, amplitude);
}

void
CSCVIS16Type::visSetGenLoopCount(csc::SignalID sigGroupID, csc::UINT32 count)
{
  FOR_EACH_CARD( setLoopCount(sigGroupID, count) );
}

void 
CSCVIS16Type::visGetGenLoopCount(csc::SignalID sigID, 
                                 csc::Site     site, 
                                 csc::UINT32 &count)
{
  int slot;
  csc::Channel chanNum;
  sigSiteToBrdChan(sigID, site, "getLoopCount()", slot, chanNum);
  cards[slot]->getLoopCount(chanNum, count);
}

void 
CSCVIS16Type::visLoadWaveform(csc::SignalID sigGroupID, 
                              csc::UINT32 offset,
                              CSC::DMD::CSCModulationMode modulationMode,
                              std::vector<double>& waveDoubData)
{
  double rangeStored=0.0;
  double waveMult = 1.0;
  double minVal=0.0, maxVal=0.0;

  findVecMinMaxValue( waveDoubData, minVal, maxVal );
  if (minVal < 0.0)
     minVal = -minVal;
  if (maxVal < 0.0)
     maxVal = -maxVal;
  double maxAmpl = (minVal > maxVal) ? minVal : maxVal;


  if(modulationMode == MODULATION_VOLTAGE) {
    getVRangeStored(sigGroupID, rangeStored);
  } else if( modulationMode == MODULATION_CURRENT) {
    getIClampRangeStored(sigGroupID, rangeStored);
  }


  if( modulationMode == MODULATION_VOLTAGE) {
    // error if m_range == 0 or m_range > MaxVForce
    if (rangeStored > 60.0) {
      CSCErrorInvalidRangeException exc("VIS16Type::visLoadWaveform() - amplitude out of range");
      exc.setFormattedMessage(exc.getFormat(), "forcing voltage range for VIS16", "2V, 6V, 20V or 60V");
      THROW_FORMAT(exc);
    }
    CSCVIS16CardImp::VRange rngVal;
    if      (rangeStored <= 2.0)
      rngVal = CSCVIS16CardImp::V2;
    else if (rangeStored <= 6.0)
      rngVal = CSCVIS16CardImp::V6;
    else if (rangeStored <= 20.0)
      rngVal = CSCVIS16CardImp::V20;
    else // default
      rngVal = CSCVIS16CardImp::V60;

    // all wave values must be within range
    if (maxAmpl > rangeStored) {
      CSCErrorServicesVOutOfRngException e("VIS16Type::visLoadWaveform() - amplitude out of range");
      e.setFormattedMessage(e.getFormat(), maxAmpl, rangeStored);
      THROW_FORMAT(e);
    }
    waveMult = waveToVValueFactor(rngVal);
  } 
  else if( modulationMode == MODULATION_CURRENT) {
    double mult = getGangModeMult(sigGroupID);
    double rVal = fabs(rangeStored * mult);
    double vrange = 0.0;
    getVRangeStored(sigGroupID, vrange);
    if (rVal > 0.3 || (rVal > 0.1 && vrange > 20.0)) {
      CSCErrorInvalidRangeException exc("VIS16Type::visLoadWaveform() - amplitude out of range");
      switch(getGangMode(sigGroupID)) {
      case SingleMode:
        exc.setFormattedMessage(exc.getFormat(), "current range for VIS16",
                                "300mA, 100mA (only with Vrange 60V), 30mA, 3mA, 300uA, 3uA or 300nA");
        break;
      case DualMode:
        exc.setFormattedMessage(exc.getFormat(), "current range for VIS16 in gang mode",
                                "600mA, 200mA (only with Vrange 60V), 60mA, 6mA, 600uA, 6uA or 600nA");
        break;
      }
      THROW_FORMAT(exc);
    }

    CSCVIS16CardImp::IRange rngVal;
    if      (rVal <= 300e-9)
      rngVal = CSCVIS16CardImp::I300n;
    else if (rVal <= 3e-6)
      rngVal = CSCVIS16CardImp::I3u;
    else if (rVal <= 300e-6)
      rngVal = CSCVIS16CardImp::I300u;
    else if (rVal <= 0.003)
      rngVal = CSCVIS16CardImp::I3m;
    else if (rVal <= 0.03)
      rngVal = CSCVIS16CardImp::I30m;
    else if (rVal <= 0.1)
      rngVal = CSCVIS16CardImp::I100m;
    else // default
      rngVal = CSCVIS16CardImp::I300m;

    // all wave values must be within range
    if (maxAmpl > rangeStored) {
      CSCErrorServicesIOutOfRngException e("VIS16Type::visLoadWaveform() - amplitude out of range");
      e.setFormattedMessage(e.getFormat(), maxAmpl, rangeStored);
      THROW_FORMAT(e);
    }
    waveMult = -waveToIValueFactor(rngVal) * mult;
  }

  std::vector<csc::UINT32> waveVecData;
  multVecValue( waveDoubData, waveMult, waveVecData );

  FOR_EACH_CARD( loadWaveform(sigGroupID, offset, waveVecData) );
}


bool CSCVIS16Type::findVecMinMaxValue( const std::vector<double> &waveDoubData, 
                                       double &minVal, 
                                       double &maxVal )
{
  if( waveDoubData.empty() ){
      minVal = 0.0;
      maxVal = 0.0;
      return false;
  }

  std::vector<double>::const_iterator iter;
  for( iter =  waveDoubData.begin();
       iter != waveDoubData.end();
       ++iter ) {
    if( iter == waveDoubData.begin() ){
      minVal = *iter;
      maxVal = *iter;
    } else {

     if( *iter > maxVal ) 
        maxVal = *iter;

     if( *iter < minVal )
        minVal = *iter;

    }
  }

  return true;
}

bool CSCVIS16Type::multVecValue(std::vector<double> &vecDoubData,
                                double multip,
                                std::vector<csc::UINT32>& waveVecData )
{
  if( vecDoubData.empty() ){
      return false;
  }
  waveVecData.clear();

  int tempValue;
  csc::UINT32 value;
  for( unsigned int ii =0; ii < vecDoubData.size(); ii++ ){
    tempValue= static_cast<int> (vecDoubData.at(ii) * multip+ 0.5) ;  
    value = static_cast<csc::UINT32> (tempValue & 0x0000ffff );
    waveVecData.push_back( value );
  } 
  return true;
}

