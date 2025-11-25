////////////////////////////////////////////////////////////////////////////////
// File:        PinGroupFilter.cpp
//
//
////////////////////////////////////////////////////////////////////////////////

#include "dev/PinGroupFilter.h"                                 // Class definition must be the first #include
#include "utl_PinML.h"                                          // for utl_IPinML and utl_PinMCast


using namespace LTXC;
using namespace UTL;
using namespace DCVAPI;

namespace /*unnamed*/ {
    int verbose = 0;
}

// given a slot, return a cage number 0,1
unsigned int PinGroupFilter::getCageNumFromSlot(int slot)
{  
  const int NumslotsPerCages = UTL_RESOURCE_MANAGER::instance () -> GetSlotsPerCage ();
  unsigned int cage=0;
  cage = slot/NumslotsPerCages; 
  return cage;
}

// generate a utl_IPinML list of grpBy n. 
PinGroupFilter::PinGroupFilter(utl_IPinML source, int grpBy, int selPinFromGrp)
{  

  //by default (if the third param is not passed in) selPinFromGrp is -1.
  // If it is passed-in it should be between -1 and (grpBy-1).
  if ((selPinFromGrp < (-1))|| (selPinFromGrp >= grpBy)){
    std::ostringstream buff;
    buff << "Illegal selPinFromGrp (" << selPinFromGrp <<
      ") requested -- valid int number= -1 to " << (grpBy-1) ;

    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    buff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return ;
  }

  int chNum, slot, grpNum = 0, cageNum=0, thisPartitionNum=-1;
  std::set<int> chSlotSet;
  
  if (verbose) {
      std::cout << "grpBy  : " << grpBy << "\n";
  }
  //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter tempIter (source.Begin()); !tempIter.End(); ++tempIter){
    const Core::ResourceItem &rItem(tempIter->GetTesterBusResourceItem());
    slot  =rItem.getSlotId();
    chNum =rItem.getInstrRelativeId();

    if (selPinFromGrp!=(-1)){ // if it is not default.
      int chnMod = chNum % grpBy; // get the channel num in the group based 0. (remainder)
      if ( chnMod != selPinFromGrp) // if the channel num in the group is not the selected ch from the group skip it.
        continue; 
    }
    
    if (grpBy != 0) {
      grpNum = chNum / grpBy;
    }

    int slotGrpNum= (slot<<16) | ( grpNum); // grp by is the first 16 bits and should be < 64k which is a lot
    if (chSlotSet.find(slotGrpNum) == chSlotSet.end()){ // we don't want to add the channel if it has been added before
      thisPartitionNum++; // save the partition number index. 0,1,2,3.., Only increment for the next group.
      PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
        cageNum = getCageNumFromSlot( slot); //get cage number for this slot. ie: for Phx we have 2 Ima's (0, 1)
        cageTestPinsMap_PinMl[cageNum]+=tempPinM; //Add this to the cage map
      }
      
      if (verbose) {
        std::cout << "rsrcItem   : " << rItem 
                  << ", chNum  : " << chNum
                  << ", grpNum : " << grpNum << "\n";
      }
    }

    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
    if (tempPinM.ValidPin()) {
      partitionTestPinsMap_PinMl[thisPartitionNum]+=tempPinM; //Add this to the partition map
    }
 
    chSlotSet.insert(slotGrpNum);
  }
  
  m_pg= UTL_GetInternalPinML(testPins_PinMl);

  //iterate on all the slots and get the internal IPinML per slot
  SlotTestPinsMap_PinML::iterator slotItr;
  for (slotItr =slotTestPinsMap_PinMl.begin(); slotItr!= slotTestPinsMap_PinMl.end(); slotItr++ )
    {
      int thisSlot = (*slotItr).first;
      m_slotIPinMLMap[thisSlot]= UTL_GetInternalPinML((*slotItr).second);
    }

  //iterate on all cages and get the internal IPinML per cage
  CageTestPinsMap_PinML::iterator cageItr;
  for (cageItr =cageTestPinsMap_PinMl.begin(); cageItr!= cageTestPinsMap_PinMl.end(); cageItr++ )
    {
      int thisCage = (*cageItr).first;
      m_cageIPinMLMap[thisCage]= UTL_GetInternalPinML((*cageItr).second);
    }

  //iterate on all partitions and get the internal IPinML per partition
  PartitionTestPinsMap_PinML::iterator partitionItr;
  for (partitionItr =partitionTestPinsMap_PinMl.begin(); partitionItr!= partitionTestPinsMap_PinMl.end(); partitionItr++ )
    {
      int thisPartition = (*partitionItr).first;
      m_partitionIPinMLMap[thisPartition]= UTL_GetInternalPinML((*partitionItr).second);
    }

}

// **************************************************************************************************
// This routine is used by PIXEL project in general.
//      chan_per_slot : Total number of channel per target slot
//      percent       : The percentage of channels will be grabbed into the tested channel basket.
//      order         : 0 means the first percentage group of channels will be grabbed
//                    : 1 means the second percentage group of channels will be grabbed.
//
// Example: The are 320 channels on PIXEL board. If we want to test channels from channel 80 through
//          channel 159, we will make the following call statement.
//          PinGroupFilter  filtGrp(iPins, 320, 0.25, 1);
// **************************************************************************************************
PinGroupFilter::PinGroupFilter(utl_IPinML source, int chan_per_slot, double percent, int order)
{
  int chNum, slot, grpNum = 0, cageNum=0, thisPartitionNum=-1;
  std::set<int> chSlotSet;
  
  int start_chan = chan_per_slot * percent * order;
  int end_chan   = start_chan + (chan_per_slot * percent) - 1;

  //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter tempIter (source.Begin()); !tempIter.End(); ++tempIter){
    const Core::ResourceItem &rItem(tempIter->GetTesterBusResourceItem());
    slot            =rItem.getSlotId();
    chNum           =rItem.getInstrRelativeId();
    int slotGrpNum  = (slot<<16) | ( chNum); 

    if ((chNum >= start_chan) && (chNum <= end_chan))
    {
        if (chSlotSet.find(slotGrpNum) == chSlotSet.end())
        {
            thisPartitionNum++; // save the partition number index. 0,1,2,3.., Only increment for the next group.
            PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
            if (tempPinM.ValidPin())
            {
                testPins_PinMl+= tempPinM; //  Add this pin to the list
                slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
                cageNum = getCageNumFromSlot( slot); //get cage number for this slot. ie: for Phx we have 2 Ima's (0, 1)
                cageTestPinsMap_PinMl[cageNum]+=tempPinM; //Add this to the cage map
            }
      
            if (verbose) {
                std::cout << "rsrcItem   : " << rItem 
                          << ", chNum  : " << chNum << "\n";
            }
        }
    }

    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
    if (tempPinM.ValidPin()) {
      partitionTestPinsMap_PinMl[thisPartitionNum]+=tempPinM; //Add this to the partition map
    }
 
    chSlotSet.insert(slotGrpNum);
  }
  
  m_pg= UTL_GetInternalPinML(testPins_PinMl);

  //iterate on all the slots and get the internal IPinML per slot
  SlotTestPinsMap_PinML::iterator slotItr;
  for (slotItr =slotTestPinsMap_PinMl.begin(); slotItr!= slotTestPinsMap_PinMl.end(); slotItr++ )
    {
      int thisSlot = (*slotItr).first;
      m_slotIPinMLMap[thisSlot]= UTL_GetInternalPinML((*slotItr).second);
    }

  //iterate on all cages and get the internal IPinML per cage
  CageTestPinsMap_PinML::iterator cageItr;
  for (cageItr =cageTestPinsMap_PinMl.begin(); cageItr!= cageTestPinsMap_PinMl.end(); cageItr++ )
    {
      int thisCage = (*cageItr).first;
      m_cageIPinMLMap[thisCage]= UTL_GetInternalPinML((*cageItr).second);
    }

  //iterate on all partitions and get the internal IPinML per partition
  PartitionTestPinsMap_PinML::iterator partitionItr;
  for (partitionItr =partitionTestPinsMap_PinMl.begin(); partitionItr!= partitionTestPinsMap_PinMl.end(); partitionItr++ )
    {
      int thisPartition = (*partitionItr).first;
      m_partitionIPinMLMap[thisPartition]= UTL_GetInternalPinML((*partitionItr).second);
    }

}

// generate a utl_IPinML list of grp enum {EvenPins, OddPins}. 
PinGroupFilter::PinGroupFilter(utl_IPinML source, pinGrpEnum grpEnum, int maxPinsPerBd)
{  
  //cout << "PinGroupFilter constructor - grpEnum = " << grpEnum << endl;
  int chNum, slot;

  //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter tempIter (source.Begin()); !tempIter.End(); ++tempIter){
    const Core::ResourceItem &rItem(tempIter->GetTesterBusResourceItem());
    slot  =rItem.getSlotId();
    chNum =rItem.getInstrRelativeId();

    if ((grpEnum==EvenPins)&& ((chNum & 0x1) == 0x0)){  // if the request is Even number and the channel is even then add the pin
      PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
      }
    }
    if ((grpEnum==OddPins)&& ((chNum & 0x1) == 0x1)){  // if the request is Odd number and the channel is Odd then add the pin
      PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
      }
    }
    if ((grpEnum==FirstEvenOddPins)&& ((chNum & 0x2) == 0x0)){  // First alternate even/odd pairs: 0,1, 4,5, 8,9,   12,13, ... 
      PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
      }
    }
    if ((grpEnum==NextEvenOddPins)&& ((chNum & 0x2) == 0x2)){ // Next alternate even/odd pairs:  2,3, 6,7, 10,11, 14,15, ...
      PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
      }
    }
    if (maxPinsPerBd != -1)
    {
    if ((grpEnum == FirstPins) && ((chNum % maxPinsPerBd) == 0x0 )){  // if the request is  then add the pin
        PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
        if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
        }
    }

    if ((grpEnum == FourthPins) && ((chNum % maxPinsPerBd) == 0x4 )){  // if the request is  then add the pin
        PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
        if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
        }
    }

    if ((grpEnum == EighthPins) && ((chNum % maxPinsPerBd) == 8)){  // if the request is  then add the pin
        PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
        if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
        }
    }

    if ((grpEnum == TwelfthPins) && ((chNum % maxPinsPerBd) == 12)){  // if the request is  then add the pin
        PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
        if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
        }
    }
    }
  }
  
  m_pg= UTL_GetInternalPinML(testPins_PinMl);

  //iterate on all the slots and get the internal IPinML per slot
  SlotTestPinsMap_PinML::iterator slotItr;
  for (slotItr =slotTestPinsMap_PinMl.begin(); slotItr!= slotTestPinsMap_PinMl.end(); slotItr++ )
    {
      int thisSlot = (*slotItr).first;
      m_slotIPinMLMap[thisSlot]= UTL_GetInternalPinML((*slotItr).second);
    }
  
}

// generate a utl_IPinML list of source - skipPins. 
PinGroupFilter::PinGroupFilter(utl_IPinML source, utl_IPinML skipPins)
{  
  int chNum, slot, chNumSkip, slotSkip;

  //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter pIter (source.Begin()); !pIter.End(); ++pIter){
    //const Core::ResourceItem &rItem(tempIter->GetTesterBusResourceItem());
    //slot  =rItem.getSlotId();
    // chNum =rItem.getInstrRelativeId();
    slot   = (*pIter).GetBoardSlot();
    chNum   = (*pIter).GetBoardChannel();
    bool skipPin=false;

    for (utl_IPinMLIter pSkipIter (skipPins.Begin()); !pSkipIter.End(); ++pSkipIter){
      slotSkip   = (*pSkipIter).GetBoardSlot();
      chNumSkip   = (*pSkipIter).GetBoardChannel();

      if ((slotSkip==slot) && (chNumSkip ==chNum)){ // if found any intersected pin then mark it DoNotAdd.
        skipPin=true;
        break;  
      }
    }
    
    if (!skipPin){  // if the source pin is not in the skip pin list then add it.
      PinM tempPinM(utl_PinMCast((*pIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
      }
    }
  }
  
  m_pg= UTL_GetInternalPinML(testPins_PinMl);
  
  //iterate on all the slots and get the internal IPinML per slot
  SlotTestPinsMap_PinML::iterator slotItr;
  for (slotItr =slotTestPinsMap_PinMl.begin(); slotItr!= slotTestPinsMap_PinMl.end(); slotItr++ )
    {
      int thisSlot = (*slotItr).first;
      m_slotIPinMLMap[thisSlot]= UTL_GetInternalPinML((*slotItr).second);
    }
  
}

// generate a utl_IPinML list from the channles in the vector given. 
PinGroupFilter::PinGroupFilter(utl_IPinML source, std::vector <int> pinsToInclude)
{
  int chNum, slot, cageNum=0, thisPartitionNum=-1;
  std::set<int> chSlotSet;
  int numOfPinsToInclude = pinsToInclude.size() ; 

  if (verbose) {
     cout << "Size : " << pinsToInclude.size(); 
     std::cout << " numOfPinsToInclude: " <<  numOfPinsToInclude<< std::endl;
     for (auto it = pinsToInclude.begin(); it != pinsToInclude.end(); it++) 
        std::cout << "pinsToInclude : " << *it << std::endl;
     }

  //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter tempIter (source.Begin()); !tempIter.End(); ++tempIter){
    const Core::ResourceItem &rItem(tempIter->GetTesterBusResourceItem());
    slot  =rItem.getSlotId();
    chNum =rItem.getInstrRelativeId();

    bool pinFound(false);
    for (auto it = pinsToInclude.begin(); it != pinsToInclude.end(); it++) {
      if (chNum==*it){
        pinFound=true;
        break; // when a pin is found, stop searching
      }
    }
    
    if (!pinFound)
      continue;

    int slotGrpNum= (slot<<16) | ( chNum); // grp by is the first 16 bits and should be < 64k which is a lot
    if (chSlotSet.find(slotGrpNum) == chSlotSet.end()){ // we don't want to add the channel if it has been added before
      thisPartitionNum++; // save the partition number index. 0,1,2,3.., Only increment for the next group.
      PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
      if (tempPinM.ValidPin()) {
        testPins_PinMl+= tempPinM; //  Add this pin to the list
        slotTestPinsMap_PinMl[slot]+=tempPinM; //Add this to the slot map
        cageNum = getCageNumFromSlot( slot); //get cage number for this slot. ie: for Phx we have 2 Ima's (0, 1)
        cageTestPinsMap_PinMl[cageNum]+=tempPinM; //Add this to the cage map
      }
      
      if (verbose) {
        std::cout << "rsrcItem   : " << rItem 
                  << ", chNum  : " << chNum << std::endl;
      }
    }

    PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
    if (tempPinM.ValidPin()) {
      partitionTestPinsMap_PinMl[thisPartitionNum]+=tempPinM; //Add this to the partition map
    }
 
    chSlotSet.insert(slotGrpNum);
  }
  
  m_pg= UTL_GetInternalPinML(testPins_PinMl);

  //iterate on all the slots and get the internal IPinML per slot
  SlotTestPinsMap_PinML::iterator slotItr;
  for (slotItr =slotTestPinsMap_PinMl.begin(); slotItr!= slotTestPinsMap_PinMl.end(); slotItr++ )
    {
      int thisSlot = (*slotItr).first;
      m_slotIPinMLMap[thisSlot]= UTL_GetInternalPinML((*slotItr).second);
    }

  //iterate on all cages and get the internal IPinML per cage
  CageTestPinsMap_PinML::iterator cageItr;
  for (cageItr =cageTestPinsMap_PinMl.begin(); cageItr!= cageTestPinsMap_PinMl.end(); cageItr++ )
    {
      int thisCage = (*cageItr).first;
      m_cageIPinMLMap[thisCage]= UTL_GetInternalPinML((*cageItr).second);
    }

  //iterate on all partitions and get the internal IPinML per partition
  PartitionTestPinsMap_PinML::iterator partitionItr;
  for (partitionItr =partitionTestPinsMap_PinMl.begin(); partitionItr!= partitionTestPinsMap_PinMl.end(); partitionItr++ )
    {
      int thisPartition = (*partitionItr).first;
      m_partitionIPinMLMap[thisPartition]= UTL_GetInternalPinML((*partitionItr).second);
    }

}

// **************************************************************************************************

PinGroupFilter::~PinGroupFilter(){
}


