//################################################################################
//
//   Copyright  (C) LTX San Jose Digital Division 2001. All rights reserved.
//
//   Module :   diagPinInfo
//   Created:   R. R. Van Tuyl
//
//   Purpose:   To contain a Pin Group Identifier and derived information, specifically
//              the number of pins in the pin group, an array that contains a list of pins
//              in the group terminated by a negative number, and a list of pin group
//              identifiers, one for each pin.
//
//   History:
//
//   10/15/01   Initial version
//
//################################################################################


#include "diagPinInfo.hxx"

#include "support_lib/include/xs/XS_Utilities.h"  // For XS_VerifyPinGroup

// Local Files
extern "C"
{
   static int  cmpInt(const void* left, const void* right);
}
static void sendWarning(int maxPins, int lineNo);

DiagPinInfo::DiagPinInfo(int head, evc_Pgid PinGroup)
{

   ValidPins   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPins = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPins  = ev_PG_Allocate(BASE_SHMINFO);

   ValidPinsFX   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPinsFX = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPinsFX  = ev_PG_Allocate(BASE_SHMINFO);

   ValidPinsFXHV   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPinsFXHV = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPinsFXHV  = ev_PG_Allocate(BASE_SHMINFO);

   ValidPinsHV   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPinsHV = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPinsHV  = ev_PG_Allocate(BASE_SHMINFO);

   ValidPinsFXHS   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPinsFXHS = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPinsFXHS  = ev_PG_Allocate(BASE_SHMINFO);

   ValidPinsHS   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPinsHS = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPinsHS  = ev_PG_Allocate(BASE_SHMINFO);

   ValidPinsFX2   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPinsFX2 = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPinsFX2  = ev_PG_Allocate(BASE_SHMINFO);

   ValidPinsPEC16   = ev_PG_Allocate(BASE_SHMINFO);
   AllEvenPinsPEC16 = ev_PG_Allocate(BASE_SHMINFO);
   AllOddPinsPEC16  = ev_PG_Allocate(BASE_SHMINFO);
   //initialize arrays
   for (int board = 0; board < (MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE); board++)
   {
      pins_for_board[board]        = ev_PG_Allocate(BASE_SHMINFO);
      pins_for_boardFX[board]      = ev_PG_Allocate(BASE_SHMINFO);
      pins_for_boardFXHV[board]    = ev_PG_Allocate(BASE_SHMINFO);
      pins_for_boardHV[board]      = ev_PG_Allocate(BASE_SHMINFO);
      pins_for_boardFXHS[board]    = ev_PG_Allocate(BASE_SHMINFO);
      pins_for_boardHS[board]      = ev_PG_Allocate(BASE_SHMINFO);
      pins_for_boardFX2[board]     = ev_PG_Allocate(BASE_SHMINFO);
      pins_for_boardPEC16[board]   = ev_PG_Allocate(BASE_SHMINFO);
   }

   for (int xx = 0; xx < PINS_PER_PE; xx++){
      ChannelPins[xx]      = ev_PG_Allocate(BASE_SHMINFO);
      ChannelPinsFX[xx]    = ev_PG_Allocate(BASE_SHMINFO);
      ChannelPinsFXHV[xx]  = ev_PG_Allocate(BASE_SHMINFO);
      ChannelPinsHV[xx]    = ev_PG_Allocate(BASE_SHMINFO);
      ChannelPinsFXHS[xx]  = ev_PG_Allocate(BASE_SHMINFO);
      ChannelPinsHS[xx]    = ev_PG_Allocate(BASE_SHMINFO);
      ChannelPinsFX2[xx]   = ev_PG_Allocate(BASE_SHMINFO);
      ChannelPinsPEC16[xx] = ev_PG_Allocate(BASE_SHMINFO);
   }
  initPinInfo(head, PinGroup);
}

void DiagPinInfo::initPinInfo(int head, evc_Pgid PinGroup)
{
   int       maxPins;
   int       i;
   evc_Pgid  pgId;
   int       pinNo;
   int       board     = -1;
   int       channel   = -1;
   int       xx        = -1;

   pinGroup = PinGroup;
   noEntries = noFXEntries = noFXHVEntries = noFXHSEntries= noHVEntries = noHSEntries = noFX2Entries = noPEC16Entries = 0;
   availPins[0] = pinPgids[0] = availFXPins[0] = pinFXPgids[0] = availHVPins[0] = pinHVPgids[0] = availHSPins[0] = pinHSPgids[0] = availFX2Pins[0] = pinFX2Pgids[0] = availPEC16Pins[0] =pinPEC16Pgids[0]-1;
   rover = 0;


   if (!PinGroup.Valid()) return;

   maxPins = PinGroup.NumPins();

   if (!PinGroup.IsGroup())
   {                                                // a single pin?
      availPins[0]     = PinGroup.GetTCNum();
      availFXPins[0]   = PinGroup.GetTCNum();
      availHSPins[0]   = PinGroup.GetTCNum();
      availFXHSPins[0] = PinGroup.GetTCNum();
      availHVPins[0]   = PinGroup.GetTCNum();
      availFXHVPins[0] = PinGroup.GetTCNum();
      availFX2Pins[0]  = PinGroup.GetTCNum();
      availPEC16Pins[0]  = PinGroup.GetTCNum();
      pinPgids[0] = PinGroup;
      pinFXPgids[0] = PinGroup;
      pinHSPgids[0] = PinGroup;
      pinFXHSPgids[0] = PinGroup;
      pinHVPgids[0] = PinGroup;
      pinFXHVPgids[0] = PinGroup;
      pinFX2Pgids[0] = PinGroup;
      pinPEC16Pgids[0] = PinGroup;
      availPins[1] = -1;
      availFXPins[1] = -1;
      availHSPins[1] = -1;
      availFXHSPins[1] = -1;
      availHVPins[1] = -1;
      availFXHVPins[1] = -1;
      availFX2Pins[1] = -1;
      availPEC16Pins[1] = -1;
      pinPgids[1] = -1;
      pinFXPgids[1] = -1;
      pinHSPgids[1] = -1;
      pinFXHSPgids[1] = -1;
      pinHVPgids[1] = -1;
      pinFXHVPgids[1] = -1;
      pinFX2Pgids[1] = -1;
      pinPEC16Pgids[1] = -1;
      return;
   }

   if (maxPins > PINS_PER_TPA)
   {
      sendWarning(maxPins, __LINE__);
      maxPins = PINS_PER_TPA;
   }

   //initialixe pin header array
   for (i = 0, noEntries = 0, noFXEntries = 0, noHVEntries = 0, noHSEntries = 0, noFX2Entries = 0, noFXHVEntries = 0, noFXHSEntries = 0, noPEC16Entries = 0;
        i < maxPins; i++)
   {
      pgId = PinGroup.GetPgid(i);
      pinNo = pgId.GetTCNum();
      if ( pinNo > -1 )
      {
          board   = (int)(pinNo/PINS_PER_PE);
          channel = pinNo%PINS_PER_PE;

          switch(ev_ts->UserConfig.FX_BoardChan_Map[pinNo]){
             case EVb_PECFX:
             {
                availFXPins[noFXEntries] = pinNo;
                pinFXPgids[noFXEntries] = pgId;
                noFXEntries++;
                pins_for_boardFX[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsFX.UnionEquals(pgId);
                ChannelPinsFX[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsFX.UnionEquals(pgId);
                else                   AllOddPinsFX.UnionEquals(pgId);

                availFXHSPins[noFXHSEntries] = pinNo;
                pinFXHSPgids[noFXHSEntries] = pgId;
                noFXHSEntries++;
                pins_for_boardFXHS[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsFXHS.UnionEquals(pgId);
                ChannelPinsFXHS[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsFXHS.UnionEquals(pgId);
                else                   AllOddPinsFXHS.UnionEquals(pgId);

                availFXHVPins[noFXHVEntries] = pinNo;
                pinFXHVPgids[noFXHVEntries] = pgId;
                noFXHVEntries++;
                pins_for_boardFXHV[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsFXHV.UnionEquals(pgId);
                ChannelPinsFXHV[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsFXHV.UnionEquals(pgId);
                else                   AllOddPinsFXHV.UnionEquals(pgId);

                availPEC16Pins[noPEC16Entries] = pinNo;
                pinPEC16Pgids[noPEC16Entries] = pgId;
                noPEC16Entries++;
                pins_for_boardPEC16[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsPEC16.UnionEquals(pgId);
                ChannelPinsPEC16[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsPEC16.UnionEquals(pgId);
                else                   AllOddPinsPEC16.UnionEquals(pgId);

                availPins[noEntries] = pinNo;
                pinPgids[noEntries] = pgId;
                noEntries++;
                pins_for_board[board].UnionEquals(pgId);//make pin group for each card
                ValidPins.UnionEquals(pgId);
                ChannelPins[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPins.UnionEquals(pgId);
                else                   AllOddPins.UnionEquals(pgId);
                break;
             }
             case EVb_PECFXHV:
             {
                availHVPins[noHVEntries] = pinNo;
                pinHVPgids[noHVEntries] = pgId;
                noHVEntries++;
                pins_for_boardHV[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsHV.UnionEquals(pgId);
                ChannelPinsHV[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsHV.UnionEquals(pgId);
                else                   AllOddPinsHV.UnionEquals(pgId);

                availFXHVPins[noFXHVEntries] = pinNo;
                pinFXHVPgids[noFXHVEntries] = pgId;
                noFXHVEntries++;
                pins_for_boardFXHV[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsFXHV.UnionEquals(pgId);
                ChannelPinsFXHV[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsFXHV.UnionEquals(pgId);
                else                   AllOddPinsFXHV.UnionEquals(pgId);

                availPEC16Pins[noPEC16Entries] = pinNo;
                pinPEC16Pgids[noPEC16Entries] = pgId;
                noPEC16Entries++;
                pins_for_boardPEC16[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsPEC16.UnionEquals(pgId);
                ChannelPinsPEC16[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsPEC16.UnionEquals(pgId);
                else                   AllOddPinsPEC16.UnionEquals(pgId);

                availPins[noEntries] = pinNo;
                pinPgids[noEntries] = pgId;
                noEntries++;
                pins_for_board[board].UnionEquals(pgId);//make pin group for each card
                ValidPins.UnionEquals(pgId);
                ChannelPins[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPins.UnionEquals(pgId);
                else                   AllOddPins.UnionEquals(pgId);
                break;
             }
             case EVb_PECHS:
             {
                availHSPins[noHSEntries] = pinNo;
                pinHSPgids[noHSEntries] = pgId;
                noHSEntries++;
                pins_for_boardHS[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsHS.UnionEquals(pgId);
                ChannelPinsHS[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsHS.UnionEquals(pgId);
                else                   AllOddPinsHS.UnionEquals(pgId);

                availFXHSPins[noFXHSEntries] = pinNo;
                pinFXHSPgids[noFXHSEntries] = pgId;
                noFXHSEntries++;
                pins_for_boardFXHS[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsFXHS.UnionEquals(pgId);
                ChannelPinsFXHS[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsFXHS.UnionEquals(pgId);
                else                   AllOddPinsFXHS.UnionEquals(pgId);

                availPEC16Pins[noPEC16Entries] = pinNo;
                pinPEC16Pgids[noPEC16Entries] = pgId;
                noPEC16Entries++;
                pins_for_boardPEC16[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsPEC16.UnionEquals(pgId);
                ChannelPinsPEC16[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsPEC16.UnionEquals(pgId);
                else                   AllOddPinsPEC16.UnionEquals(pgId);

                availPins[noEntries] = pinNo;
                pinPgids[noEntries] = pgId;
                noEntries++;
                pins_for_board[board].UnionEquals(pgId);//make pin group for each card
                ValidPins.UnionEquals(pgId);
                ChannelPins[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPins.UnionEquals(pgId);
                else                   AllOddPins.UnionEquals(pgId);
                break;
             }
             case EVb_PECFX2:
             {
                availFX2Pins[noFX2Entries] = pinNo;
                pinFX2Pgids[noFX2Entries] = pgId;
                noFX2Entries++;
                pins_for_boardFX2[board].UnionEquals(pgId);//make pin group for each card
                ValidPinsFX2.UnionEquals(pgId);
                ChannelPinsFX2[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPinsFX2.UnionEquals(pgId);
                else                   AllOddPinsFX2.UnionEquals(pgId);

                availPins[noEntries] = pinNo;
                pinPgids[noEntries] = pgId;
                noEntries++;
                pins_for_board[board].UnionEquals(pgId);//make pin group for each card
                ValidPins.UnionEquals(pgId);
                ChannelPins[channel].UnionEquals(pgId);
                if ( pinNo % 2 == 0 )  AllEvenPins.UnionEquals(pgId);
                else                   AllOddPins.UnionEquals(pgId);
                break;
             }

          }
      }
   }

   availPins[noEntries] = -1;
   availFXPins[noFXEntries] = -1;
   availHVPins[noHVEntries] = -1;
   availFXHVPins[noFXHVEntries] = -1;
   availHSPins[noHSEntries] = -1;
   availFXHSPins[noFXHSEntries] = -1;
   availFX2Pins[noFX2Entries] = -1;
   availPEC16Pins[noPEC16Entries] = -1;
   pinPgids[noEntries] = -1;
   pinFXPgids[noFXEntries] = -1;
   pinHVPgids[noHVEntries] = -1;
   pinFXHVPgids[noFXHVEntries] = -1;
   pinHSPgids[noHSEntries] = -1;
   pinFXHSPgids[noFXHSEntries] = -1;
   pinFX2Pgids[noFX2Entries] = -1;
   pinPEC16Pgids[noPEC16Entries] = -1;

   qsort(availPins, noEntries, sizeof(int32), cmpInt);
   qsort(availFXPins, noFXEntries, sizeof(int32), cmpInt);
   qsort(availHVPins, noHVEntries, sizeof(int32), cmpInt);
   qsort(availFXHVPins, noFXHVEntries, sizeof(int32), cmpInt);
   qsort(availHSPins, noHSEntries, sizeof(int32), cmpInt);
   qsort(availFXHSPins, noFXHSEntries, sizeof(int32), cmpInt);
   qsort(availFX2Pins, noFX2Entries, sizeof(int32), cmpInt);
   qsort(availPEC16Pins, noPEC16Entries, sizeof(int32), cmpInt);

   XS_VerifyPinGroup(ValidPins);
   XS_VerifyPinGroup(AllEvenPins);
   XS_VerifyPinGroup(AllOddPins);
   XS_VerifyPinGroup(ValidPinsFX);
   XS_VerifyPinGroup(AllEvenPinsFX);
   XS_VerifyPinGroup(AllOddPinsFX);
   XS_VerifyPinGroup(ValidPinsFXHV);
   XS_VerifyPinGroup(AllEvenPinsHV);
   XS_VerifyPinGroup(AllOddPinsHV);
   XS_VerifyPinGroup(ValidPinsFXHS);
   XS_VerifyPinGroup(AllEvenPinsFXHS);
   XS_VerifyPinGroup(AllOddPinsFXHS);
   XS_VerifyPinGroup(ValidPinsFX2);
   XS_VerifyPinGroup(AllEvenPinsFX2);
   XS_VerifyPinGroup(AllOddPinsFX2);
   XS_VerifyPinGroup(ValidPinsPEC16);
   XS_VerifyPinGroup(AllEvenPinsPEC16);
   XS_VerifyPinGroup(AllOddPinsPEC16);
}
DiagPinInfo::~DiagPinInfo()
{
   ev_PG_Deallocate((int) ValidPins);
   ev_PG_Deallocate((int) AllEvenPins);
   ev_PG_Deallocate((int) AllOddPins);

   ev_PG_Deallocate((int) ValidPinsFX);
   ev_PG_Deallocate((int) AllEvenPinsFX);
   ev_PG_Deallocate((int) AllOddPinsFX);

   ev_PG_Deallocate((int) ValidPinsFXHV);
   ev_PG_Deallocate((int) AllEvenPinsFXHV);
   ev_PG_Deallocate((int) AllOddPinsFXHV);

   ev_PG_Deallocate((int) ValidPinsHV);
   ev_PG_Deallocate((int) AllEvenPinsHV);
   ev_PG_Deallocate((int) AllOddPinsHV);

   ev_PG_Deallocate((int) ValidPinsFXHS);
   ev_PG_Deallocate((int) AllEvenPinsFXHS);
   ev_PG_Deallocate((int) AllOddPinsFXHS);

   ev_PG_Deallocate((int) ValidPinsHS);
   ev_PG_Deallocate((int) AllEvenPinsHS);
   ev_PG_Deallocate((int) AllOddPinsHS);

   ev_PG_Deallocate((int) ValidPinsFX2);
   ev_PG_Deallocate((int) AllEvenPinsFX2);
   ev_PG_Deallocate((int) AllOddPinsFX2);

   ev_PG_Deallocate((int) ValidPinsPEC16);
   ev_PG_Deallocate((int) AllEvenPinsPEC16);
   ev_PG_Deallocate((int) AllOddPinsPEC16);

   for( int board = 0; board < (MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE); board++ )
   {
      ev_PG_Deallocate((int) pins_for_board[board]);
      ev_PG_Deallocate((int) pins_for_boardFX[board]);
      ev_PG_Deallocate((int) pins_for_boardFXHV[board]);
      ev_PG_Deallocate((int) pins_for_boardHV[board]);
      ev_PG_Deallocate((int) pins_for_boardFXHS[board]);
      ev_PG_Deallocate((int) pins_for_boardHS[board]);
      ev_PG_Deallocate((int) pins_for_boardFX2[board]);
      ev_PG_Deallocate((int) pins_for_boardPEC16[board]);
   }

   for( int xx = 0; xx < PINS_PER_PE; xx++ ) {
      ev_PG_Deallocate((int) ChannelPins[xx]);
      ev_PG_Deallocate((int) ChannelPinsFX[xx]);
      ev_PG_Deallocate((int) ChannelPinsFXHV[xx]);
      ev_PG_Deallocate((int) ChannelPinsHV[xx]);
      ev_PG_Deallocate((int) ChannelPinsFXHS[xx]);
      ev_PG_Deallocate((int) ChannelPinsHS[xx]);
      ev_PG_Deallocate((int) ChannelPinsFX2[xx]);
      ev_PG_Deallocate((int) ChannelPinsPEC16[xx]);
   }
}

// Compare two integers
extern "C"
{
static int cmpInt(const void* left, const void* right)
 {return *(int32*) left < *(int32*) right ? -1 : *(int32*) left == *(int32*) right ? 0 : 1;}
}

// Send warning -- A beep is output and a warning is sent to the error tool, but the user
// is not required to give a response.

static void sendWarning(int maxPins, int lineNo) {
   char stg[512];

   sprintf(stg, "Pin Group contains %i, pins, reducing to %i", maxPins, PINS_PER_TPA);

   tr_error_handler(ERR_ADVISORY, LOAD_PATTERN, ERR_TR,
                    "!ERROR_1_STR", 0, __FILE__, lineNo, stg);
}


// Search for pin in pin list.
// This algorithm depends on the list being sorted to terminate before the entire list
// is searched.  Furthermore, it uses a rover, assuming that the pins are searched in a
// sequential manner, to reduce the search time.  Searching in a random manner will work.

boolean DiagPinInfo::isAvailable(int pin) {
int increment;
int curPin;

  if (pin < 0) return FALSE;

  if (rover >= noEntries)    rover = noEntries - 1;

  if (rover < 0 || pin == 0) rover = 0;

  increment = pin >= availPins[rover] ? 1 : -1;

  for (; 0 <= rover && rover < noEntries; rover += increment) {

    curPin = availPins[rover];

    if (pin == curPin) return TRUE;

    if (increment > 0 && pin < curPin) return FALSE;
    if (increment < 0 && pin > curPin) return FALSE;
    }
  return FALSE;
  }

boolean DiagPinInfo::isFXAvailable(int pin) {
int increment;
int curPin;

  if (rover >= noFXEntries)    rover = noFXEntries - 1;

  if (rover < 0 || pin == 0) rover = 0;

  increment = pin >= availFXPins[rover] ? 1 : -1;

  for (; 0 <= rover && rover < noFXEntries; rover += increment) {

    curPin = availFXPins[rover];

    if (pin == curPin) return TRUE;

    if (increment > 0 && pin < curPin) return FALSE;
    if (increment < 0 && pin > curPin) return FALSE;
    }
  return FALSE;
  }

boolean DiagPinInfo::isHVAvailable(int pin) {
int increment;
int curPin;

  if (rover >= noHVEntries)    rover = noHVEntries - 1;

  if (rover < 0 || pin == 0) rover = 0;

  increment = pin >= availHVPins[rover] ? 1 : -1;

  for (; 0 <= rover && rover < noHVEntries; rover += increment) {

    curPin = availHVPins[rover];

    if (pin == curPin) return TRUE;

    if (increment > 0 && pin < curPin) return FALSE;
    if (increment < 0 && pin > curPin) return FALSE;
    }
  return FALSE;
  }
boolean DiagPinInfo::isFXHVAvailable(int pin) {
int increment;
int curPin;

  if (rover >= noFXHVEntries)    rover = noFXHVEntries - 1;

  if (rover < 0 || pin == 0) rover = 0;

  increment = pin >= availFXHVPins[rover] ? 1 : -1;

  for (; 0 <= rover && rover < noFXHVEntries; rover += increment) {

    curPin = availFXHVPins[rover];

    if (pin == curPin) return TRUE;

    if (increment > 0 && pin < curPin) return FALSE;
    if (increment < 0 && pin > curPin) return FALSE;
    }
  return FALSE;
  }

boolean DiagPinInfo::isHSAvailable(int pin) {
int increment;
int curPin;

  if (rover >= noHSEntries)    rover = noHSEntries - 1;

  if (rover < 0 || pin == 0) rover = 0;

  increment = pin >= availHSPins[rover] ? 1 : -1;

  for (; 0 <= rover && rover < noHSEntries; rover += increment) {

    curPin = availHSPins[rover];

    if (pin == curPin) return TRUE;

    if (increment > 0 && pin < curPin) return FALSE;
    if (increment < 0 && pin > curPin) return FALSE;
    }
  return FALSE;
  }


boolean DiagPinInfo::isFX2Available(int pin) {
int increment;
int curPin;

  if (rover >= noFX2Entries)    rover = noFX2Entries - 1;

  if (rover < 0 || pin == 0) rover = 0;

  increment = pin >= availFX2Pins[rover] ? 1 : -1;

  for (; 0 <= rover && rover < noFX2Entries; rover += increment) {

    curPin = availFX2Pins[rover];

    if (pin == curPin) return TRUE;

    if (increment > 0 && pin < curPin) return FALSE;
    if (increment < 0 && pin > curPin) return FALSE;
    }
  return FALSE;
  }

boolean DiagPinInfo::isPEC16Available(int pin) {
int increment;
int curPin;

  if (rover >= noPEC16Entries)    rover = noPEC16Entries - 1;

  if (rover < 0 || pin == 0) rover = 0;

  increment = pin >= availPEC16Pins[rover] ? 1 : -1;

  for (; 0 <= rover && rover < noPEC16Entries; rover += increment) {

    curPin = availPEC16Pins[rover];

    if (pin == curPin) return TRUE;

    if (increment > 0 && pin < curPin) return FALSE;
    if (increment < 0 && pin > curPin) return FALSE;
    }
  return FALSE;
  }

int Entries(DiagPinInfo& pinInfo, int bd)
{
   switch (bd)
   {
      case 0: return pinInfo.noEntries;
      case 1: return pinInfo.noFXEntries;
      case 2: return pinInfo.noHVEntries;
      case 3: return pinInfo.noHSEntries;
      case 4: return pinInfo.noFX2Entries;
      case 8: return pinInfo.noPEC16Entries;
      default: return pinInfo.noEntries;
   }
}

int pinAvailable(DiagPinInfo& pinInfo, int pin, int bd)
{
   switch (bd)
   {
      case 0: return pinInfo.availPins[pin];
      case 1: return pinInfo.availFXPins[pin];
      case 2: return pinInfo.availHVPins[pin];
      case 3: return pinInfo.availHSPins[pin];
      case 4: return pinInfo.availFX2Pins[pin];
      case 8: return pinInfo.availPEC16Pins[pin];
      default: return pinInfo.availPins[pin];
   }
}

boolean IsAvailable(DiagPinInfo& pinInfo, int pin, int bd)
{
   switch (bd)
   {
      case 0: return pinInfo.isAvailable(pin);
      case 1: return pinInfo.isFXAvailable(pin);
      case 2: return pinInfo.isHVAvailable(pin);
      case 3: return pinInfo.isHSAvailable(pin);
      case 4: return pinInfo.isFX2Available(pin);
      case 8: return pinInfo.isPEC16Available(pin);
      default: return pinInfo.isAvailable(pin);
   }
}

EV_Pgid getValidPins(DiagPinInfo& pinInfo, int bd)
{
   switch (bd)
   {
      case 0: return pinInfo.GetValidPins();
      case 1: return pinInfo.GetValidPinsFX();
      case 2: return pinInfo.GetValidPinsHV();
      case 3: return pinInfo.GetValidPinsHS();
      case 4: return pinInfo.GetValidPinsFX2();
      case 8: return pinInfo.GetValidPinsPEC16();
      default: return pinInfo.GetValidPins();
   }
}

int32* PinPgid(DiagPinInfo& pinInfo, int bd)
{
   switch (bd)
   {
      case 0: return pinInfo.pinPgids;
      case 1: return pinInfo.pinFXPgids;
      case 2: return pinInfo.pinHVPgids;
      case 3: return pinInfo.pinHSPgids;
      case 4: return pinInfo.pinFX2Pgids;
      case 8: return pinInfo.pinPEC16Pgids;
      default: return pinInfo.pinPgids;
   }
}

int BdEnumToBd(dcv_Boardtype BdEnum)
{
   switch (BdEnum)
   {
      case dcv_PEC:     return 0;
      case dcv_PECFX:   return 1;
      case dcv_PECFXHV: return 2;
      case dcv_PECHS:   return 3;
      case dcv_PECFX2:  return 4;
      case dcv_PEC16:   return 8;
      default: return 0;
   }
}
