#pragma once
////////////////////////////////////////////////////////////////////////////////
// File:        PinGroupFilter.h
//
// This is a common pin group filter routine that will filter a given list.
//  Here is how to use it:
//
//   //Get all pins that match the Hardware Type Attribute in Task Description
//   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
//
//   This routine will take a pin list as input, and return a new pin list that contains
//   one representative pin out of every "n" pins in the list.  If the input pin list 
//   does not represent every pin on a given board, then the filter will
//   return the first pin from the list that represents the first group of "n" pins,
//   and repeats this process for each group of "n" pins.  If the input pin
//   list does not contain any pins from the first "n" pins on the board, the
//   filter will not return any pins from this group.
//
//  1) The following  method will select the first available pin in the group. ie:
//  int grpBy =12;  (if grpBy == 0 it will pick one pin from every slot)
//  PinGroupFilter filtByGrp12(taskConfiguredIPinML, grpBy ); // filter the pins with group of 12 (ie: 0,12,24,32,..)
//  utl_IPinML pinInfoByGrp12(filtByGrp12.PinMLGroup());
//  If SMC+ selects pins 0,3, 4, 5, 6, 13,14,24,... The filter will have 0, 13, 24,...
//
// 2)The following method will pick a selected pin (zero based) from a group. ie:
//   int grpBy =12;
//   int selPinFromGrp=2; //The pin to select from the group. 
//   PinGroupFilter filtByGrp12P2(taskConfiguredIPinML, 12,  selPinFromGrp);  // filter the pins with group of 12 (ie: 2,14,26,34,..)
//   utl_IPinML pinInfoByGrp12P2(filtByGrp12P2.PinMLGroup());
//    If SMC+ selects pins 0,3, 4, 5, 6, 13,14,24,25, 26... The filter will have 14,24...
//
// Here is how to use the slot map filter:
//
//  PinGroupFilter filtGrpByPE(iPins, MPT_NUM_CHANNELS_PER_PE);
//    SlotIPinMLMap slotPinGrpByPEMap(filtGrpByPE.SlotPinMLGroupMap());
//  TODO:  This does not work properly for THCTL pins -- it finds only a
//  single slot, with slot number -1.
//
// iterate on all the slots and get the internal IPinML per slot
//
//  int chNum, slot= 0;
//  Core::Resource rsrc;
//
//   SlotIPinMLMap::iterator slotItr;
//    for (slotItr = slotPinGrpByPEMap.begin(); slotItr!= slotPinGrpByPEMap.end(); slotItr++ )
//      {
//       int thisSlot = (*slotItr).first;
//        cout<<" Slot = "<<thisSlot<<endl;
//        utl_IPinML ThisSlotPinMl =((*slotItr).second);
//        //this will iterate on all the pins in this slot.
//        for (utl_IPinMLIter pinIter (ThisSlotPinMl.Begin()); !pinIter.End(); ++pinIter){
//          rsrc = pinIter->getTesterBusResourceItem();
//          int  channel = rsrc.getInstrRelativeId();
//             .....
//
// Here is how to use the cage map filter:
//
//
//    CageIPinMLMap cagePinGrpByPEMap(filtGrpByPE.CagePinMLGroupMap());
//    CageIPinMLMap::iterator cageItr;
//
//    Core::Resource rsrc;
//    for (cageItr = cagePinGrpByPEMap.begin(); cageItr!= cagePinGrpByPEMap.end(); cageItr++ )
//      {
//       int thisCage = (*cageItr).first;
//        cout<<" cage = "<<thisCage<<endl;
//        utl_IPinML ThisCagePinMl =((*cageItr).second); // this contains all the pins for this cage
// 
//        //this will iterate on all the pins in this cage.
//        for (utl_IPinMLIter pinIter (ThisCagePinMl.Begin()); !pinIter.End(); ++pinIter){
//          rsrc = pinIter->getTesterBusResourceItem();
//          int  channel = rsrc.getInstrRelativeId();
//          int slot=rsrc.getSlotId();
//          cout<<"slot =" <<slot << "  channel ="<<channel<<endl;
//
//        }
//     }
//
// Here is how to use the partition map filter:
//
//
//  PinGroupFilter filtGrpByNode(iPins, 16 );
//    PartitionIPinMLMap partitionPinGrpByNodeMap(filtGrpByNode.PartitionPinMLGroupMap());
//    PartitionIPinMLMap::iterator partitionItr;

//    Core::Resource rsrc;
//    for (partitionItr = partitionPinGrpByNodeMap.begin(); partitionItr!= partitionPinGrpByNodeMap.end(); partitionItr++ )
//      {
//       int thisPartition = (*partitionItr).first; // partition number index of this group
//        cout<<"thisPartition  = "<<thisPartition<<endl;
//        utl_IPinML ThisPartitionPinMl =((*partitionItr).second); // this contains all the pins for this partition
// 
// 
//        //this will iterate on all the pins in this partition.
//        for (utl_IPinMLIter pinIter (ThisPartitionPinMl.Begin()); !pinIter.End(); ++pinIter){
//          const Core::ResourceItem &rItem(pinIter->GetTesterBusResourceItem());
//           int slot=rItem.getSlotId();
//          int  channel =rItem.getInstrRelativeId();
//          cout<<"slot =" <<slot << "  channel ="<<channel<<endl;
//
//        }
//     }
////////////////////////////////////////////////////////////////////////////////

#include "dev/PinSupport.h"                                     // for utl_IPinML

#include <map>                                                  // for std::map
#include <vector> 

namespace LTXC {
namespace DCVAPI {

/*
    FirstEvenOddPins    NextEvenOddPins
        (dec or binary):    (dec or binary):
    0  = 0000 0000
    1  = 0000 0001
    2  = 0000 0010
    3  = 0000 0011
    4  = 0000 0100
    5  = 0000 0101
    6  = 0000 0110
    7  = 0000 0111
    8  = 0000 1000
    9  = 0000 1001
    10 = 0000 1010
    11 = 0000 1011
    12 = 0000 1100
    13 = 0000 1101
    14 = 0000 1110
    15 = 0000 1111
    ((chan & 0x2)==0x0)
                ((chan & 0x2)==0x2)
*/

enum pinGrpEnum{ EvenPins,         // Even: 0,2,4,6,8,10,12,14, ...
         OddPins,          // Odd:  1,3,5,7,9,11,13,15, ...
         FirstPins,        // First pin of maxPinsPerBd;   0
         FourthPins,       // Fourth pin of maxPinsPerBd:  4
         EighthPins,       // Eighth pin of maxPinsPerBd:  8
         TwelfthPins,      // Twelfth pin of maxPinsPerBd: 12
         FirstEvenOddPins, // First alternate even/odd pairs: 0,1, 4,5, 8,9,   12,13, ...
                 NextEvenOddPins   // Next alternate even/odd pairs:  2,3, 6,7, 10,11, 14,15, ...
};

// Stores slots and corresponding utl_IPinMl 
typedef std::map<int, utl_IPinML> SlotIPinMLMap; // slot, IpinMl
// Stores crate or IMA and corresponding utl_IPinMl 
typedef std::map<int, utl_IPinML> CageIPinMLMap; // cage, IpinMl
// Stores the partition number index (as provided by the constructor parameter "grpBy") and corresponding utl_IPinMl 
typedef std::map<int, utl_IPinML> PartitionIPinMLMap; // partition, IpinMl


class PinGroupFilter
{
  UTL::PinML testPins_PinMl;
  utl_IPinML m_pg;
  typedef std::map<int, UTL::PinML> SlotTestPinsMap_PinML ; // slot, pinML
  SlotTestPinsMap_PinML slotTestPinsMap_PinMl;
  SlotIPinMLMap m_slotIPinMLMap;

  typedef std::map<unsigned int, UTL::PinML> CageTestPinsMap_PinML ; // maps cage number index to a pin list
  CageTestPinsMap_PinML cageTestPinsMap_PinMl;
  CageIPinMLMap m_cageIPinMLMap;

  typedef std::map<unsigned int, UTL::PinML> PartitionTestPinsMap_PinML ; // maps the partition number index to the partition pin list
  PartitionTestPinsMap_PinML partitionTestPinsMap_PinMl;
  PartitionIPinMLMap m_partitionIPinMLMap;
  
  typedef std::map<int, utl_IPinML> pg_map;
  pg_map m_wire;
  static pg_map m_tch;
  
public:
  //by default the filter will choose the first available pin. 
  //selPinFromGrp selects which pin to select from the group (0 <= selPinFromGrpneeds <grpBy).
  PinGroupFilter(utl_IPinML source, int grpBy, int selPinFromGrp=-1);
  PinGroupFilter(utl_IPinML source, pinGrpEnum pinEnum, int maxPinsPerBd = -1);
  PinGroupFilter(utl_IPinML source, utl_IPinML skipPins);
  PinGroupFilter(utl_IPinML source, std::vector <int> pinsToInclude); // takes in a vector of integers of pins to include

  // **************************************************************************************************
  // This routine is used by PIXEL project in general.
  //        chan_per_slot : Total number of channel per target slot
  //        percent       : The percentage of channels will be grabbed into the tested channel basket.
  //        order         : 0 means the first percentage group of channels will be grabbed
  //                    : 1 means the second percentage group of channels will be grabbed.
  //
  // Example: The are 320 channels on PIXEL board. If we want to test channels from channel 80 through
  //          channel 159, we will make the following call statement.
  //          PinGroupFilter    filtGrp(iPins, 320, 0.25, 1);
  // **************************************************************************************************
  PinGroupFilter(utl_IPinML source, int chan_per_slot, double percent, int order);

  ~PinGroupFilter(void);
  utl_IPinML PinMLGroup (void) { return m_pg; }; 
  SlotIPinMLMap SlotPinMLGroupMap (void) { return m_slotIPinMLMap; }; //returns a breakdown perslot map filtered pin.
  CageIPinMLMap CagePinMLGroupMap (void) { return m_cageIPinMLMap; }; //returns a breakdown percage map filtered pin.
  PartitionIPinMLMap PartitionPinMLGroupMap (void) { return m_partitionIPinMLMap; }; //returns a breakdown per partition map filtered pin.

private:
  unsigned int getCageNumFromSlot(int  slot); // given a slot, return a cage number 0,1,..
  
};
};// end namespace DCVAPI
}; // end namespace LTXC

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
