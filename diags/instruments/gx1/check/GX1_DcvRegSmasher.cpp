////////////////////////////////////////////////////////////////////////////////
// File:        GX1_DcvRegSmasher.cpp
//
//
////////////////////////////////////////////////////////////////////////////////


#include "GX1_DcvRegSmasher.h"
#include "utl_PinML.h"

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h" // For instrument table access.
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"       // Core::Resource::Instrument

#include "genericDlog.h"                  // for GenericDlog::
#include "UDSDiagSupport.h"                                   // for DiagSupportLib:: (in libexec.so)

#include <string>

#define MAX_NUM_OFFAILS 5


using namespace LTXC;
using namespace UTL;
using namespace DCVAPI;
 
// ************************************************************************

dcvRegSmasher::dcvRegSmasher()
{
	// This gets the Verbose parameter from the XML of the calling task
	if ( !DiagSupportLib::GetCharParameter("Verbose", verbose)) {
		verbose = 0;
	}
}

// ************************************************************************
dcvRegSmasher::~dcvRegSmasher()
{
  // Nothing to do here.
}

// ************************************************************************
// this routine will be called many times with different register information.

void dcvRegSmasher::addReg(dcvRegInfoSmasher regInfo){ 

  m_regListCtxt.push_back(regInfo);
}

// ************************************************************************
// this routine will be called to get the reg info for a specific index.

dcvRegInfoSmasher dcvRegSmasher::getReg(int i){ 
  if (i < m_regListCtxt.size())
    return m_regListCtxt[i];
  else
    cout <<" ERROR dcvRegSmasher::getReg index out of reglist requested ="<<i<<" max register list= "<< (m_regListCtxt.size()-1)<<std::endl;

  return m_regListCtxt[0];
}

// ************************************************************************

bool dcvRegSmasher::doWriteRead(Core::Register &reg, Core::HWContext &hwc, int regNum, int slot, int channel, int segNum)
{
  unsigned int dataRead=0;
  unsigned int dataVal=0;
  std::string patNames[] = { "All_Random"};
  char dlogMsg[128];
  bool status=true;
  patToTestEnum patToTest;
  //std::srand(_seed);

  // loop on paterns
  for (int patNum=0; patNum<REGNUMOFPATSmasher; patNum++)
    {
      patToTest=(patToTestEnum)patNum;
      
      switch (patToTest) {
      case  All_Random:
        dataVal=((0xFFFFFFFF & rand()) & m_regListCtxt[regNum].reg_Msk);
        // dataVal=((0xFFFFFFFF) & m_regListCtxt[regNum].reg_Msk);
        break ;
      default:
        dataVal=0;
        break ;
      }  

      reg.write(m_regListCtxt[regNum].regAddress, dataVal | m_regListCtxt[regNum].reg_Wprtct);
      dataRead=reg.read(m_regListCtxt[regNum].regAddress) & m_regListCtxt[regNum].reg_Msk;
      sprintf(dlogMsg, "%s(0x%X) Seg%d  pat= %s seed= %d",  
              m_regListCtxt[regNum].regName.c_str(), m_regListCtxt[regNum].regAddress, segNum, patNames[patNum].c_str(), _seed);

      bool reg_passed = DCV::GenericDlog::DLog(
        /* int testID      */ abs(m_regListCtxt[regNum].testID),
        /* int slot        */ slot,
        /* int channel     */ channel,
        /* double value    */ dataRead,
        /* double expected */ dataVal,
        /* double loLimit  */ dataVal,
        /* double hiLimit  */ dataVal,
        /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
        /* enum baseUnit   */ DCV::DLOG_UNIT_HEX32,
        /* char *comment   */ dlogMsg);

      status &= reg_passed;

      if ( !reg_passed && !hwc.isSimMode())
      {
        recoverReg(slot, reg, hwc);
      }

    } // loop on Pat  

  return status;

}

// read the other registers using Dma read
bool dcvRegSmasher::doReadOtherDma(Core::Register &reg, Core::Resource &rsrc,Core::HWContext &hwc, int regNum, int slot, int channel)
{
  int otherChannel=0;
  unsigned int dataRead=0;
  unsigned int dataVal=0;
  unsigned int expectedData=0;
  char dlogMsg[128];
  bool status=true;
  int numOfFails=0, numOfTests=0, numOfPass=0;

  std::map <int, unsigned> rdMap;
  Core::DmaAccessBuffer dmaBuff(hwc.getRegister(), rsrc.getNumResourceItems());

  //loop on all other instances for this segment and make sure they are still at 0.
  for(Core::RsrcItemIter rItr1(rsrc); !rItr1.atEnd(); ++rItr1)
  {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc,*rItr1 );
    otherChannel = rItr1.getInstrRelativeId();
    if (channel == otherChannel) // skip the tested channel
      continue;

    dmaBuff.setResource(hwc.getResource());
    dmaBuff.postRead(m_regListCtxt[regNum].regAddress, rdMap[otherChannel]);           

  } //loop on all other instances
  dmaBuff.doDma();
  dmaBuff.clear();

  //loop on all other instances for this segment and make sure they are still at 0.
  for(Core::RsrcItemIter rItr1(rsrc); !rItr1.atEnd(); ++rItr1)
  {
    int otherChannel = rItr1.getInstrRelativeId();
    if (channel == otherChannel) // skip the tested channel
      continue;
      
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc,*rItr1 );

	dataRead=rdMap[otherChannel] & m_regListCtxt[regNum].reg_Msk;

	numOfTests++;
	expectedData = _Expected_Participate & m_regListCtxt[regNum].reg_Msk;
	bool reg_failed = (dataRead != expectedData);
	if (reg_failed) {
	  numOfFails++;
	} else {
	  numOfPass++;
	}

	if (hwc.isSimMode()) {
	  continue;
	}

	// Datalog up to MAX_NUM_OFFAILS failures, if it is on HW
	if (reg_failed && numOfFails <= MAX_NUM_OFFAILS)
	{
      sprintf(dlogMsg, "Testing other instances (Using DMA to Read) for %s(0x%X) seed= %d",  m_regListCtxt[regNum].regName.c_str(), m_regListCtxt[regNum].regAddress, _seed);

      status &= DCV::GenericDlog::DLog(
        /* int testID      */ abs(m_regListCtxt[regNum].testID),
        /* int slot        */ slot,
        /* int channel     */ otherChannel,
        /* double value    */ dataRead,
        /* double expected */ expectedData,
        /* double loLimit  */ expectedData,
        /* double hiLimit  */ expectedData,
        /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
        /* enum baseUnit   */ DCV::DLOG_UNIT_HEX32,
        /* char *comment   */ dlogMsg);
    }

	if (reg_failed)
	{
	  recoverReg(slot, reg, hwc);
	}

  } //loop on all other instances

  sprintf(dlogMsg, "Number of other instances passed (Using DMA to Read) for %s(0x%X) seed= %d",  m_regListCtxt[regNum].regName.c_str(), m_regListCtxt[regNum].regAddress, _seed);
  status &= DCV::GenericDlog::DLog(
    /* int testID      */ abs(m_regListCtxt[regNum].testID),
    /* int slot        */ slot,
    /* int channel     */ channel,
    /* double value    */ numOfPass,
    /* double expected */ numOfTests,
    /* double loLimit  */ numOfTests,
    /* double hiLimit  */ numOfTests,
    /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
    /* enum baseUnit   */ DCV::DLOG_UNIT_INT,
    /* char *comment   */ dlogMsg);

  return status;
}

// ************************************************************************
	
// read the other registers
bool dcvRegSmasher::doReadOther(Core::Register &reg, Core::Resource &rsrc,Core::HWContext &hwc, int regNum, int slot, int channel)
{
  char dlogMsg[128];
  bool status=true;
  int numOfFails=0, numOfTests=0, numOfPass=0;

  //loop on all other instances for this segment and make sure they are still at 0.
  for(Core::RsrcItemIter rItr1(rsrc); !rItr1.atEnd(); ++rItr1)
  {
	int otherChannel = rItr1.getInstrRelativeId();
	if (channel == otherChannel) // skip the tested channel
	  continue;

	// Push resource into the context for access.
	Core::HWContext::ResourcePusher pushit(hwc,*rItr1 );

	reg.setResource(hwc.getResource());
	unsigned int dataRead=reg.read(m_regListCtxt[regNum].regAddress)& m_regListCtxt[regNum].reg_Msk;

	numOfTests++;
	unsigned int expectedData=_Expected_Participate & m_regListCtxt[regNum].reg_Msk;
	bool reg_failed = (dataRead != expectedData);
	if (reg_failed) {
	  numOfFails++;
	} else {
	  numOfPass++;
	}

	if (hwc.isSimMode()) {
	  continue;
	}
  
	// Datalog up to MAX_NUM_OFFAILS failures, if it is on HW
	if (reg_failed && (numOfFails <= MAX_NUM_OFFAILS))
	{
      sprintf(dlogMsg, "Testing other instances for %s(0x%X) seed= %d",  m_regListCtxt[regNum].regName.c_str(), m_regListCtxt[regNum].regAddress, _seed);
      status &= DCV::GenericDlog::DLog(
        /* int testID      */ abs(m_regListCtxt[regNum].testID),
        /* int slot        */ slot,
        /* int channel     */ otherChannel,
        /* double value    */ dataRead,
        /* double expected */ expectedData,
        /* double loLimit  */ expectedData,
        /* double hiLimit  */ expectedData,
        /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
        /* enum baseUnit   */ DCV::DLOG_UNIT_HEX32,
        /* char *comment   */ dlogMsg);                             //const char *comment
    }

	if (reg_failed)
	{
	  recoverReg(slot, reg, hwc);
	}

  } //loop on all other instances

  sprintf(dlogMsg, "Number of other instances passed for %s(0x%X) seed= %d",
    m_regListCtxt[regNum].regName.c_str(), m_regListCtxt[regNum].regAddress, _seed);

  status &= DCV::GenericDlog::DLog(
    /* int testID      */ abs(m_regListCtxt[regNum].testID),
    /* int slot        */ slot,
    /* int channel     */ channel,
    /* double value    */ numOfPass,
    /* double expected */ numOfTests,
    /* double loLimit  */ numOfTests,
    /* double hiLimit  */ numOfTests,
    /* enum  scaling   */ DCV::DLOG_SCALE_NONE,
    /* enum baseUnit   */ DCV::DLOG_UNIT_INT,
    /* char *comment   */ dlogMsg);
  
  return status;
}

// ************************************************************************
bool dcvRegSmasher::doRegTest(int seed, testMethodEnumSmasher tMethod)
{
  _seed = seed;
  bool status=true;
  int slot=0;
  int channel=0;
  patToTestEnum patToTest;
  
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc;

  for ( int regNum = 0;  regNum < m_regListCtxt.size(); regNum++ ) // Loop on all registers
    {

      _Expected_Participate= 0xFFFFFFFF & (rand()); // initialize expected with a random number. Each register will be defaulted differently
      // _Expected_Participate= 0x33333333; // initialize expected with a random number. Each register will be defaulted differently

     int segNum=m_regListCtxt[regNum].segNum; // current register segment number;
      std::ostringstream ss;
      ss << segNum; 
      std::string  thisRegSegName="Seg"+ ss.str();

      rsrc = m_regListCtxt[regNum].pinsToTest->GetFilteredTesterBusResource();
     
      if (verbose >= 3) {
          std::cout << "\nregNum " << regNum << " : "
                    << "Pgid=" 
                    << m_regListCtxt[regNum].pinsToTest->GetPgid()
                    << ", numPins=" 
                    <<  m_regListCtxt[regNum].pinsToTest->GetNumPins()
                    << ", rsrc=" << rsrc << "\n";
      }

      if (m_regListCtxt[regNum].regFmt!=0){ // if the fmt is not 0, it is a resourced register.
        for(Core::SegmentRsrcIter segItr(rsrc);!segItr.atEnd();++segItr) {
          // Push resource into the context for access.
          Core::HWContext::ResourcePusher slotPush(hwc, *segItr);          
          reg.setResource(hwc.getResource());
          reg.write(m_regListCtxt[regNum].regAddress,((_Expected_Participate & m_regListCtxt[regNum].reg_Msk)) | m_regListCtxt[regNum].reg_Wprtct); 
        }
        //loop per segment.
        for(Core::SegmentRsrcIter segItr(rsrc);!segItr.atEnd();++segItr) {

          Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
          Core::Resource thisSegRsrc = hwc.getResource();

         //If this register's segment is not in the current rsrc segment then skip this rsrc.
          string rsrcSegName(segItr->currRegisterBus()->getName(false));
          if (verbose >= 3) std::cout<<"thisRegSegName: "<<  thisRegSegName<<"  rsrcSegName: " <<rsrcSegName <<endl;
          if (thisRegSegName != rsrcSegName) // skip this rsrc if the segment is not the same.
            continue;
          
        //loop on all resources (instances) in the segment and test the reg.
        for(Core::RsrcItemIter rItr(thisSegRsrc); !rItr.atEnd(); ++rItr) {           
          slot =rItr.getSlotId();
          channel = rItr.getInstrRelativeId();
                      
          // Push resource into the context for access.
          Core::HWContext::ResourcePusher pushit(hwc,*rItr );
          Core::Resource hwcForThisRsrc = hwc.getResource();
          reg.setResource(hwcForThisRsrc);
          
          if (verbose >= 3) std::cout << hwcForThisRsrc << "\n";
        
          bool reg_passed = doWriteRead(reg, hwc, regNum, slot, channel, segNum);
          status &= reg_passed;
          // Don't check for crosstalk unless the register passed
          if (reg_passed)
          {
          if (tMethod == UseDmaOnOtherPinsSmasher)
            status &= doReadOtherDma(reg, thisSegRsrc, hwc, regNum, slot, channel);
          else if (tMethod == UseSingleReadPerRsrcSmasher)
            status &= doReadOther(reg, thisSegRsrc, hwc, regNum, slot, channel);
          }

        // restore this register.
        reg.setResource(hwcForThisRsrc);
        reg.write(m_regListCtxt[regNum].regAddress,(_Expected_Participate & m_regListCtxt[regNum].reg_Msk) | m_regListCtxt[regNum].reg_Wprtct);
        //hwc.usDelay().wait(reg.getTag(10).get());
        } // end RsrcItemIter
        // restore this register for all resources in this segment to 0.
        //  reg.setResource(thisSegRsrc);
        //  reg.write(m_regListCtxt[regNum].regAddress,0x0 | m_regListCtxt[regNum].reg_Wprtct); //Reset all instances to 0

        

        } // end SegmentRsrcIter
      } // Resourced register
      else
      { // Segment register

        for(Core::SlotRsrcIter slotItr(rsrc);!slotItr.atEnd();++slotItr)
        {
          slot = slotItr.getSlotId();                
          Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

          Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));

          // Lookup the channel number, for datalogging
          channel = 0;
          // Does this segment have resources (e.g. Stinger segments 1-3) ?
          const Core::ResourceId *busRsrcId( &regBus.getRsrcId());
          if (busRsrcId != NULL)
          {
            // Yes, get the first selected channel in the segment
            Core::Resource slotRsrc(*slotItr);
            for(Core::SegmentRsrcIter segItr(slotRsrc);!segItr.atEnd();++segItr)
            {
              std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
              if (thisRegSegName != rsrcSegName) {
                continue; // Not the right segment
              }
              Core::HWContext::ResourcePusher pushit(hwc,*segItr );
              Core::Resource thisSegRsrc = hwc.getResource();
              channel = thisSegRsrc.getFirstResourceItem().getInstrRelativeId(); // for datalog
              break;
            }
          }

          reg.setRegisterBus( regBus  );
          status &= doWriteRead(reg, hwc, regNum, slot, channel, segNum);
          
          // restore this register to 0.
          //  reg.setRegisterBus( regBus  );
          //  reg.write(m_regListCtxt[regNum].regAddress,0x0 | m_regListCtxt[regNum].reg_Wprtct);
        }// loop on slots
      }// if Segment register
      
    }// Loop on all registers
  
  return status;
}
