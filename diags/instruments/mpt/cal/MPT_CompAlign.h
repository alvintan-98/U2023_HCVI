//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2012 - 2014 by LTX-Credence, Milpitas, California.                  //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: MPT_CompAlign.h
// Created: November 13, 2012
// Description:
//             Class defintion for MPT instrument compare strobe alignment.
//
//////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "MPT_TCalBase.h"
#include "phx_mp1/MP1Globals.h"

class MPT_CompAlign : public MPT_TCalBase
{
  public:
   MPT_CompAlign();
   virtual ~MPT_CompAlign() {};

   virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
   virtual void TaskSetup(const utl_IPinML&) {};
   virtual void TaskCleanup(const utl_IPinML&);

  private:
   struct MPT_pinGroupInfoComp
   {
       std::map<int, signed int> clkDly;       //Current RX_PORT2PORT_DELAY values per group
       std::map<int, signed int> initFailCnt;  //Initial fail count values per group
       std::map<int, signed int> failCnt;      //Current fail count per group
       std::map<int, signed int> numPins;      //Number of pins in the current group
       std::map<int, unsigned int> failMask;  //Mask used for fail counter per group
       std::map<int, unsigned int> maxFails;   //Max fails expected per group
       std::map<int, unsigned int> firstTrans; //Port delay where first transition found
       std::map<int, unsigned int> lastTrans; //Port delay where last transition found
       std::map<int, bool> dlogDone; //Has this pin been datalogged?
       std::map<int, bool> portDone; //Is this port done?
       std::map<int, bool> bitCellTweak; //Is this port done?
       utl_IPinML pinSet;
   };

   typedef map <int, MPT_pinGroupInfoComp > sltGrp;
   sltGrp::iterator slotGroupsItr;
   sltGrp slotGroups;
   //This will be used to access pin groups with each
   //group[x] having all group[x] pins for all slots.
   //                     slot  0       1,        etc.
   //   slotGroups[0].pinSet =  0..11,   84..95,  etc.
   //   slotGroups[1].pinSet = 12..23,   96..107, etc.
   //   slotGroups[2].pinSet = 24..35,  108..119, etc.
   //   slotGroups[3].pinSet = 36..47,  120..131, etc.
   //   slotGroups[4].pinSet = 48..59,  132..143, etc.
   //   slotGroups[5].pinSet = 60..71,  144..155, etc.
   //   slotGroups[6].pinSet = 72..83,  156..167, etc.
   //

    struct MPT_pinDlyInfo
    {
	std::map<int, signed int> pathFD;   //Current FD values per pin
	std::map<int, signed int> pathFEA;  //Current FEA values per pin
	std::map<int, signed int> failCnt;  //Current fail count values per pin
	std::map<int, bool> dlogDone; //Has this pin been datalogged?
	std::map<int, bool> pinOK;    //Is pin OK?
 	std::map<int, bool> pinDone;  //Is pin Done?
 	std::map<int, signed int> transPt;  //Transition point
	utl_IPinML pinSet;
    };


   typedef map < int, MPT_pinDlyInfo > pinDat;
   pinDat::iterator pinDataItr;
   pinDat pinDelayData;
   //This will be used to keep track of the fail
   //counts and vernier delay values
   //The pins are in the same groups as
   //slotGroups above.
   //

//   typedef std::map<int, freqInfo> freqList;
//   freqList calFreqs;

   PinML pinDelayGroups_PinMl[LTXC::MAX_PORT_PER_BOARD_MP1];
   PinML slotGroups_PinMl[LTXC::MAX_PORT_PER_BOARD_MP1];

   LTXC::DCVAPI::DiagStatus calCompPins(const utl_IPinML& iPins, int vernType);
   LTXC::DCVAPI::DiagStatus verifyCompPins(const utl_IPinML& iPins, int vernType);

   LTXC::DCVAPI::DiagStatus measPortSkew(const utl_IPinML& iPins);
   LTXC::DCVAPI::DiagStatus verifyPortSkew(const utl_IPinML& iPins);

   LTXC::DCVAPI::DiagStatus charPortSkew(const utl_IPinML& iPins);

   unsigned int portSkewSearch(sltGrp::iterator &slotGrpItr);

   void initPinGroups(const utl_IPinML& iPins);
   void init(const utl_IPinML& iPins, int vernType);
    void loadPat(const utl_IPinML& iPins);

    void startPat(LTXC::Core::HWContext &hwc, char const *seqName);

    bool stopPat(LTXC::Core::HWContext &hwc);

};

