#pragma once
/*************************************************************************\
* (c) Copyright 2011-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: SDU_DUT_IO.h
// Created: September 26, 2011
// Description:
//             Definition of class related to SDU DUT board I/O testing.
//
// History:
//            2011/09/26  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "DCVBase.h"
#include "DcvPmu.h"
#include "Unison.h"

class SDU_DUT_IO_Test : public DCVBase
{
  private:
   std::vector<int> masterSDUs;  //Keep track of the master SDU in each module
   std::vector<bool> slotsToTest;

  public:
   // ====== Standard class functions
   virtual void InitParams();               // Used to initialize Task data
   virtual void TaskSetup();                // Hardware setup
   virtual void TaskCleanup(bool is_reset); // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams();         // Used to update Char parameter

   // ===== Misc. functions

   //Find all finger boards - return false if MainStreet board
   //is not found.  Also checks SDU finger cards to see if they
   //are providing the interface to MainStreet (i.e. master SDU).
   bool FindFingerBoards(std::string &errMsg);

   //Check for exsistance of SDU finger board for slot.
   bool CheckForFingerBoard(int testSlot, std::string &errMsg);

   bool IsMasterSDU(int testSlot);    //Check slot against list of masters

   signed int FindMasterSDU(int testSlot);  //Find master SDU for a given slot

   //Select finger board I2C bus on MainStreet
   void SelectFingerBoard(int testSlot);

   //Measure power monitor MUX on SDU finger board
   double MeasPMonMUX(int testSlot, int muxSel);

   //Read back finger board GPIO from selectes slot
   //Uses MainStreet I2C bus
   signed int ReadTestGPIO(signed int testSlot, signed int rdMask);
   
   // ===== Test specific functions
   void TestCBITs(int testSlot);   //Test CBIT connectivity

   void TestRegBus(int testSlot);  //Test user Register bus connectivity

   void TestSPIBus(int testSlot);  //Test SPI bus connectivity

   void TestABus(int testSlot);    //Test analog bus connectivity

   void TestCalBus(int testSlot);  //Test cal bus connectivity

   void TestMisc(int testSlot);    //Test misc. signal connectivity

   void TestDUTPower(int testSlot);    //Test DUT power connectivity

};

UDSTASK_CLASS(SDU_DUT_IO_Test)

