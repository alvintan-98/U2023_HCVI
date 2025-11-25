//******************************************************************************
//
//  Module : DcvInitialization.cxx
//  Purpose: Source file for DcvInitialization
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "DcvInitialization.hxx"

#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "InitTester.h"                   // For GetIDriverPointer
#include "Chicklet.h"                     // For Chicklet

//------------------------------------------------------------------------------

#define LOADBOARD_SLOT                           (0)
#define DCVINIT_TMU_CHICKLET_PART_NUMBER_STRING  "974-1022"

using namespace LTXC;

//---------------------------------------------------------------------
// Local (static) functions
//------------------------------------------------------------------------------
// private_strncpy()
//   Same as strncpy(), but changes unprintable characters to '?'
//   Saves room for the string terminator '\0'.
//   Returns true if bufsize is too small.
static bool private_strncpy(char *p1_buf, const char *p2_src, int bufsize)
{
  ASSERT(p1_buf != NULL);
  ASSERT(p2_src != NULL);
  if (bufsize <= 0)
    return true; // buffer size is zero or less
  char thisChar = *p2_src++;
  while (thisChar && (--bufsize > 0))
  {
    *p1_buf++ = (isprint(thisChar)) ? thisChar : '?';
    thisChar = *p2_src++;
  }
  *p1_buf = '\0';
  return (bufsize == 0); // string was truncated

} // end private_strncpy()

//------------------------------------------------------------------------------
// CHICKLET FUNCTIONS
//------------------------------------------------------------------------------
#if 0
///////////////////////////////////////////////////////////////////////
// Dcv_Chicklet_SetPort(slot, val)
//   Raw write to any chicklet type or version:
void DcvInitialization::Dcv_Chicklet_SetPort(unsigned int slot, UCHAR portVal)
{
  Chicklet Ilbtm(slot);
  Ilbtm.WritePort(portVal);

} // end Dcv_Chicklet_SetPort(slot, val)
#endif /* 0 */


///////////////////////////////////////////////////////////////////////
// It is intended that the Chicklet LED will be turned ON
// whenever the chicklet is not in the "reset" (all open) state.
//
// If left in a non-open state, the chicklet is likely to interfere
// with other tests which are trying to use the OVI.
// There should not be more than one tmu chicklet with the LED on.
///////////////////////////////////////////////////////////////////////


//------------------------------------------------------------------------------
// LOADBOARD FUNCTIONS
//------------------------------------------------------------------------------

//---------------------------------------------------------------------
// Dcv_Loadboard_ReadId()
//   Generic function to read the loadboard eeprom.
//   partNumber will be (for example) 974-0267-00
//   version (same example) will be 2 ("02" treated as decimal)
//---------------------------------------------------------------------

bool DcvInitialization::Dcv_Loadboard_ReadId(
  char         *partNumber,
  unsigned int &version
)
{
  bool retVal = true;
  STISTATUS StiRetVal = STISTATUS_OK;
  char partNum_String[32];
  char versNum_String[32] = "";

  if (Core::TesterBusIf().isSimMode())
  {
    strcpy(partNum_String, "974-1064-00");
    strcpy(versNum_String, "00");
  }
  else
  {
    StiFlashHeader eeprom;
    StiSba* sba_p = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
    StiRetVal = sba_p->ReadEEPromHeader(LOADBOARD_SLOT, eeprom, INV_EEPROM_DUT_MAIN);

    if (StiRetVal != STISTATUS_OK)
    {
      strncpy(partNum_String, "Could not read EEPROM", 32);
      retVal = false;
    }
    else
    {
      private_strncpy(partNum_String, eeprom.GetPartNumber(), 32);
      private_strncpy(versNum_String, eeprom.GetBoardVersion(), 32);
    }
  }

  snprintf(partNumber, 64, "%s-%s", partNum_String, versNum_String);
  version = strtol(versNum_String, NULL, 10);

  return retVal;

} // end Dcv_Loadboard_ReadId()


//---------------------------------------------------------------------
// Dcv_Chicklet_ReadId()
//   Generic function to read the chicklet eeprom.
//   partNumber will be (for example) 956-1067-02
//   version (same example) will be 2 ("02" treated as decimal)
// Return Values:
//   STISTATUS_OK (good chicklet)
//     Sets partNumber         e.g. "957-1067-02"
//     Sets version              e.g. 2
//     Sets isTmuChicklet based on partNumber
//   otherwise:
//     Sets partNumber       to "Could not read EEPROM"
//     Sets isTmuChicklet  = false
// Simulation:
//     Sets partNumber      = "957-1067-00"
//     Sets version         = 0
//     Sets isTmuChicklet  = true
//---------------------------------------------------------------------

bool DcvInitialization::Dcv_Chicklet_ReadId(
  unsigned int  slot,
  char         *partNumber,
  int          &version,
  bool         &isTmuChicklet
)
{
  bool retVal = true;
  STISTATUS StiRetVal = STISTATUS_OK;
  char partNum_String[32];
  char versNum_String[32];

  if (Core::TesterBusIf().isSimMode())
  {
    strcpy(partNum_String, DCVINIT_TMU_CHICKLET_PART_NUMBER_STRING);
    strcpy(versNum_String, "00");
  }
  else
  {
    StiFlashHeader eeprom;
    Chicklet Ilbtm(slot);
    StiRetVal = Ilbtm.ReadId(eeprom);
    if (StiRetVal != STISTATUS_OK)
    {
      strncpy(partNum_String, "Could not read EEPROM", 32);
      sprintf(versNum_String, "error %d", retVal);
      retVal = false;
    }
    else
    {
      private_strncpy(partNum_String, eeprom.GetPartNumber(), 32);
      private_strncpy(versNum_String, eeprom.GetBoardVersion(), 32);
    }
  }
  snprintf(partNumber, 64, "%s-%s", partNum_String, versNum_String);

  // Compare up to and including the "_", i.e. "123-4567-"
  isTmuChicklet = !strncmp(
    partNumber, DCVINIT_TMU_CHICKLET_PART_NUMBER_STRING, 9);

  version = strtol(versNum_String, NULL, 10);

  return retVal;

} // end Dcv_Chicklet_ReadId()


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// class DcvLoadboard

#if 0
//   Raw write to the loadboard (chicklet 0)
void DcvLoadboard::SetPort(UCHAR portVal)
{
  // Chicklet 0 == the PCA9501 on the loadboard
  Chicklet Ilbtm(0);
  Ilbtm.WritePort(portVal);

} // end DcvLoadboard::SetPort(portVal)
#endif /* 0 */


//---------------------------------------------------------------------
// DcvLoadBoard::ConnectAnalog3()
//   Connect DUT_Analog 3/4 to the ANLGF2 and ANLGS2 signals
//   for all chicklets in the specified crate (0..3).
//   (No side effect on other crates)
// Specifying an illegal crate produces an error message.
//---------------------------------------------------------------------
void DcvLoadboard::ConnectAnalog3(int crate)
{
  if ((crate < 0) || (crate > 3))
  {
    printf("Invalid parameter in %s (crate=%d)"
      "; legal crates are (%d) to (%d)\n",
      "DcvLoadboard::ConnectAnalog3", crate, 0, 3);
    return;
  }

  // Note "portVal" signal is inverted, 0 = closed
  UCHAR portVal;
  Chicklet Ilbtm(0); // Chicklet 0 == the PCA9501 on the loadboard

  UCHAR cageBit = 1 << (IO_BIT_4 + crate);
  const UCHAR allCagesOpen = 0x0f << IO_BIT_4;

  Ilbtm.ReadPort(&portVal);
  portVal &= ~cageBit;
  Ilbtm.WritePort(portVal);

}; // end DcvLoadBoard::ConnectAnalog3(slot)


//---------------------------------------------------------------------
// DcvLoadBoard::DisconnectAnalog3()
//   Disconnect DUT_Analog 3/4 from the ANLGF2 and ANLGS2 signals
//   from all chicklets in the specified crate (0..3).
//  The default (call with no parameters) disconnects all cages.
//
void DcvLoadboard::DisconnectAnalog3(int crate)
{
  if ((crate < -1) || (crate > 3))
  {
    printf("Invalid parameter in %s (crate=%d)"
      "; legal crates are (%d) to (%d) or all()\n",
      "DcvLoadboard::DisconnectAnalog3", crate, 0, 3);
    return;
  }

  // Note "portVal" signal is inverted, 0 = closed
  UCHAR portVal;
  Chicklet Ilbtm(0);

  Ilbtm.ReadPort(&portVal);
  if (crate <= 3) {
    UCHAR cageBit = 0x01 << (IO_BIT_4 + crate);
    portVal |= cageBit;
  }
  else
  {
    UCHAR allCagesOpen = 0x0f << IO_BIT_4;
    portVal |= allCagesOpen;
  }
  Ilbtm.WritePort(portVal);

}; // end DcvLoadboard::DisconnectAnalog3(slot);

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// class DcvChicklet


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//   Raw write to any chicklet(1..128), or loadboard (chicklet 0)
void DcvChicklet::SetPort(
  int   slot,
  UCHAR portVal
)
{
  Chicklet Ilbtm(slot);
  Ilbtm.WritePort(portVal);

}; // end DcvChicklet::SetPort(slot, portVal)

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


#if 0
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//   Start pattern execution for PECFX digital
void DcvInitialization::StartPattern()
{
   int32 trycnt = 1;
   int32 rdval;
   int32 errval, *errptr = &errval;

   do
   {
      rdval = tr_read_int(TPA_0, TSSMODE, -1, errptr) & 0x1;  //look for DOIT bit to be still set
      if (rdval == 1)
      {
//         printf("DOIT bit not clear on try #%d\n", trycnt);
         TR_DEBUG1(TIMING_CAL, BIT_4, FALSE, "DOIT bit not clear on try #%d\n", trycnt);
         tr_write_int(TSSMODE, -1, 0x2, 0);  //Attempt to clear DOIT bit
      }
      trycnt++;
   } while ((trycnt < 5) && (rdval == 1));

   if (rdval == 1)
      printf("*****ERROR***** DOIT bit won't go away!!!!!\n");

   tr_write_int(TSSMODE, -1, 3, 0);
   EVt_delay(2e-6, NULL, __FILE__, __LINE__);  //LTXun23733 2uS delay after pattern start to allow for new PEBIB

} // end DcvInitialization::StartPattern()

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#endif /* 0 */


#if 0
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//   Stop pattern execution for PECFX digital
void DcvInitialization::StopPattern()
{
   const int32 Pattern_Poll_Count = 50;
   int32 clock = 0, busy_status;
   int32 errval, *errptr = &errval;

   busy_status = tr_read_int(TPA_0, TSSMODE, -1, errptr);
   busy_status = tr_read_int(TPA_0, TSSMODE, -1, errptr);

   if (Core::TesterBusIf().isSimMode())
      busy_status = 0x0;

   while ((busy_status & EVr_AC_BUSY_BIT) && (clock <= Pattern_Poll_Count))
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      busy_status = tr_read_int(TPA_0, TSSMODE, -1, errptr);
      ++clock;
   }

   EVt_delay(0.1e-3, NULL, __FILE__, __LINE__);
   if (clock > Pattern_Poll_Count)
   {
      printf("**FAIL** - Pattern Timed Out!!!. \n");
      tr_write_int(TSSMODE, -1, 0x00A0A00A, 0);
   }
} // end DcvInitialization::StopPattern()


#endif /* 0 */
