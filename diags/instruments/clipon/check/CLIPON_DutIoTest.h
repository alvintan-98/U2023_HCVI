#pragma once
/*************************************************************************\
* (c) Copyright 2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Anthony Thongkham
// Module: CLIPON_DutIoTest.h
// Created: May 05, 2015
// Description:
//             Definition of class related to CLIPON DUT I/O
//
// History:
//            2015/05/05  -Anthony T. - Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "Unison.h"
#include "dev/DcvTaskBase.h"

class CLIPON_DutIoTest : public LTXC::DCVAPI::DcvTaskBase
{
private:
  std::vector<int> masterClipons;  //Keep track of the master Clipon in each module
  std::map <int, std::string> fbsInstalled;
  std::vector<bool> slotsToTest;

public:
  // ===== Misc. functions

  //Find all finger boards - return false if MainStreet board
  //is not found.
  bool FindFingerBoards(const utl_IPinML& iPins);

  //Check for exsistance of Clipon finger board for slot.
  bool CheckForFingerBoard(int testSlot, std::string &errMsg);

  bool IsMasterClipon(int testSlot);    //Check slot against list of masters


  //Read back finger board GPIO from selectes slot
  //Uses MainStreet I2C bus
  signed int ReadTestGPIO(signed int testSlot, signed int rdMask);
   
  // ===== Test specific functions

  void TestGPIOBus(const utl_IPinML &iPins);  //Test user GPIO bus connectivity

  void TestJTagBus(const utl_IPinML &iPins);  //Test user JTAG bus connectivity

  void TestSPIBus(const utl_IPinML &iPins);  //Test SPI bus connectivity

  void TestCalBus(const utl_IPinML &iPins);  //Test cal bus connectivity

	void TestSegBus(const utl_IPinML &iPins);  // test seg bus loopback connectivity
	void TestEventBus(const utl_IPinML &iPins);  // test event A/B loopback connectivity

  virtual void InitParams(const utl_IPinML& pins) {}; // Used to initialize Task data
  virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
  virtual void TaskSetup(const utl_IPinML&) {};
  virtual void TaskCleanup(const utl_IPinML&) {};
};

