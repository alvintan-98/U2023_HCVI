#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "UTLDriver.h"

#undef  ENABLE_GX1
#undef  ENABLE_MP1
// ENABLE_GX1 and ENABLE_MP1 is a temporary control,
// allow cross-merge between UDIG, MPT, and STINGER,
// until they are officially combined. - Lew

#define ENABLE_GX1 1 // FUTURE_GX1 - Set to 1 in Stinger branch only
#define ENABLE_MP1 1 // FUTURE_MP1 - Set to 1 in MPT branch only

///////////////////////////////////////////////////////
// Global driver for all digital flavors on Phoenix.
// It has to respond to all corresponding hardware types.
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.


class DIGITAL_PHX_DRIVER : public UTL_DRIVER
{
public:
  DIGITAL_PHX_DRIVER();

  void Initialize(UTL_DRIVER_MODE mode);
  void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
  void ProcessEvent(UTL_DRIVER_EVENT event);
  static int Get_DD1096_32_HWType() { return hwTypeDD1096_32; }
  static int Get_DD1096_64_HWType() { return hwTypeDD1096_64; }
#if       ENABLE_MP1
  static int GetHWTypeMP1() 		{ return hwTypeMP1; }
#endif /* ENABLE_MP1 */
#if       ENABLE_GX1
  static int GetHWTypeGX1()           { return hwTypeGX1; }
  static int GetHWTypeGX1_256()       { return hwTypeGX1_256; }
  static int GetHWTypeGX1_SPEARLET()  { return hwTypeGX1_SPEARLET; }
#endif /* ENABLE_GX1 */
  static int GetHWTypeHSI2x_TX()           { return hwTypeHSI2x_TX; }
  static int GetHWTypePD3x()           { return hwTypePD3x; }
  static int GetHWTypePD3x_32()           { return hwTypePD3x_32; }
  static int GetHWTypePD3x_80()           { return hwTypePD3x_80; }
  static UTL_PROPERTY_MANAGER* GetPropManager();

private:
  static int hwTypeDD1096_32;
  static int hwTypeDD1096_64;
#if       ENABLE_MP1
  static int hwTypeMP1;
  static int NumMP1Boards;
#endif /* ENABLE_MP1 */
#if       ENABLE_GX1
  static int hwTypeGX1;
  static int hwTypeGX1_256;
  static int hwTypeGX1_SPEARLET;
  static int NumGX1Boards;
  static int NumGX1_256_Boards;
  static int NumGX1SpearletBoards;
#endif /* ENABLE_GX1 */
  static int hwTypeHSI2x_TX;
  static int NumHSI2xBoards;
  static int hwTypePD3x;
  static int hwTypePD3x_32; // TODO
  static int hwTypePD3x_80; // TODO

  static int NumPD3xBoards;

  static int Num32MBoards;
  static int Num64MBoards;

  void InitializeBurst();
  void InitializeFlags();
  void InitializeFailLog();
  void InitializeSync();
  void InitializeCapture();
  void InitializeDSPSend();
  void InitializeDSPCapt();
  void InitializeMisc();
};
