//################################################################################
//
//   Copyright  (C) LTX San Jose Digital Division 2001. All rights reserved.
//
//   Module :   diagPinInfo
//   Created:   R. R. Van Tuyl
//
//   Purpose:   To contain a Pin Group Identifier and derived information, specifically
//              the number of pins in the pin group, an array that contains a sorted list of
//              pins in the group terminated by a negative number, and a list of pin group
//              identifiers, one for each pin.
//
//   History:
//
//   10/15/01   Initial version
//
//################################################################################


#ifndef diagPinInfo_hxx
#define diagPinInfo_hxx


#include <tm_globals.h>
#include "include/ExprEnums.1"

#include "DiagHwAccess.hxx"


class DiagPinInfo {

    private:
      int cards_in_head;
      EV_Pgid pins_for_board[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPins;
      EV_Pgid AllEvenPins;
      EV_Pgid AllOddPins;
      EV_Pgid ChannelPins[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)

      EV_Pgid pins_for_boardFX[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPinsFX;
      EV_Pgid AllEvenPinsFX;
      EV_Pgid AllOddPinsFX;
      EV_Pgid ChannelPinsFX[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)

      EV_Pgid pins_for_boardFXHV[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPinsFXHV;
      EV_Pgid AllEvenPinsFXHV;
      EV_Pgid AllOddPinsFXHV;
      EV_Pgid ChannelPinsFXHV[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)

      EV_Pgid pins_for_boardHV[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPinsHV;
      EV_Pgid AllEvenPinsHV;
      EV_Pgid AllOddPinsHV;
      EV_Pgid ChannelPinsHV[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)

      EV_Pgid pins_for_boardFXHS[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPinsFXHS;
      EV_Pgid AllEvenPinsFXHS;
      EV_Pgid AllOddPinsFXHS;
      EV_Pgid ChannelPinsFXHS[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)

      EV_Pgid pins_for_boardHS[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPinsHS;
      EV_Pgid AllEvenPinsHS;
      EV_Pgid AllOddPinsHS;
      EV_Pgid ChannelPinsHS[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)


      EV_Pgid pins_for_boardFX2[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPinsFX2;
      EV_Pgid AllEvenPinsFX2;
      EV_Pgid AllOddPinsFX2;
      EV_Pgid ChannelPinsFX2[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)

      EV_Pgid pins_for_boardPEC16[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];
      EV_Pgid ValidPinsPEC16;
      EV_Pgid AllEvenPinsPEC16;
      EV_Pgid AllOddPinsPEC16;
      EV_Pgid ChannelPinsPEC16[PINS_PER_PE];  //channel specific pins(ex. - all channel A's installed)


//       PECBdStatus PECArray[MAX_TESTER_PINS_ARRAYSIZE / PINS_PER_PE];

      int rover;

   public:

      evc_Pgid pinGroup;                                        // Pin Group identifier

      int      noEntries;                                       // Number of entries in pin arrays
      int      noFXEntries;                                     // Number of entries in pin arrays
      int      noFXHVEntries;                                     // Number of entries in pin arrays
      int      noHVEntries;                                     // Number of entries in pin arrays
      int      noHSEntries;                                     // Number of entries in pin arrays
      int      noFXHSEntries;                                     // Number of entries in pin arrays
      int      noFX2Entries;                                    // Number of entries in pin arrays
      int      noPEC16Entries;                                    // Number of entries in pin arrays
      int32    availPins[PinsPerHead + 1];                      // Sorted list of available pins
      int32    availFXPins[PinsPerHead + 1];                    // Sorted list of available pins
      int32    availHVPins[PinsPerHead + 1];                    // Sorted list of available pins
      int32    availFXHVPins[PinsPerHead + 1];                    // Sorted list of available pins
      int32    availHSPins[PinsPerHead + 1];                    // Sorted list of available pins
      int32    availFXHSPins[PinsPerHead + 1];                    // Sorted list of available pins
      int32    availFX2Pins[PinsPerHead + 1];                   // Sorted list of available pins
      int32    availPEC16Pins[PinsPerHead + 1];                   // Sorted list of available pins
      int32    pinPgids[ PinsPerHead + 1];                      // List of pin pgids
      int32    pinFXPgids[ PinsPerHead + 1];                    // List of pin pgids
      int32    pinHVPgids[ PinsPerHead + 1];                    // List of pin pgids
      int32    pinFXHVPgids[ PinsPerHead + 1];                    // List of pin pgids
      int32    pinHSPgids[ PinsPerHead + 1];                    // List of pin pgids
      int32    pinFXHSPgids[ PinsPerHead + 1];                    // List of pin pgids
      int32    pinFX2Pgids[ PinsPerHead + 1];                   // List of pin pgids
      int32    pinPEC16Pgids[ PinsPerHead + 1];                   // List of pin pgids

      DiagPinInfo(int head, evc_Pgid PinGroup);
      ~DiagPinInfo();
      void initPinInfo(int head, evc_Pgid PinGroup);

      // Returns one more than the last pin value or zero.  This is especially useful in loops
      // as it allows "for (pin = 0; pin < myPins.endPin(); pin++) ..." to respond properly to
      // an empty array (i.e. no pins at all) and scan up to but not including the "endPin".

      int     endPin() {return noEntries > 0 ? availPins[noEntries-1] + 1 : 0;}
      int     endFXPin() {return noFXEntries > 0 ? availFXPins[noFXEntries-1] + 1 : 0;}
      int     endHVPin() {return noHVEntries > 0 ? availHVPins[noHVEntries-1] + 1 : 0;}
      int     endFXHVPin() {return noFXHVEntries > 0 ? availFXHVPins[noHVEntries-1] + 1 : 0;}
      int     endHSPin() {return noHSEntries > 0 ? availHSPins[noHSEntries-1] + 1 : 0;}
      int     endFXHSPin() {return noFXHSEntries > 0 ? availFXHSPins[noHSEntries-1] + 1 : 0;}
      int     endFX2Pin() {return noFX2Entries > 0 ? availFX2Pins[noFX2Entries-1] + 1 : 0;}
      int     endPEC16Pin() {return noPEC16Entries > 0 ? availPEC16Pins[noPEC16Entries-1] + 1 : 0;}

      // Returns true if pin is available (i.e. in availPins array).  AvailPins must be sorted
      // for the algorithm to respond correctly.

      boolean isAvailable(int pin);
      boolean isFXAvailable(int pin);
      boolean isHVAvailable(int pin);
      boolean isFXHVAvailable(int pin);
      boolean isHSAvailable(int pin);
      boolean isFX2Available(int pin);
      boolean isPEC16Available(int pin);
      int NumValidPins(int bdtype = 0){
         switch (bdtype)
         {
            case 0: return (ValidPins.NumPins());
            case 1: return (ValidPinsFX.NumPins());
            case 2: return (ValidPinsHV.NumPins());
            case 3: return (ValidPinsHS.NumPins());
            case 4: return (ValidPinsFX2.NumPins());
            case 8: return (ValidPinsPEC16.NumPins());
            default: return (ValidPins.NumPins());
         }
      }

      EV_Pgid GetValidPinsForSlot(int board) {
         return(pins_for_board[board]);
      }
      EV_Pgid GetValidPins() { return(ValidPins); }
      EV_Pgid GetAllEvenPins() { return(AllEvenPins); }
      EV_Pgid GetAllOddPins() { return(AllOddPins); }
      EV_Pgid GetChannelPins(int xx) { return(ChannelPins[xx]); }

      EV_Pgid GetValidPinsFX() { return(ValidPinsFX); }
      EV_Pgid GetAllEvenPinsFX() { return(AllEvenPinsFX); }
      EV_Pgid GetAllOddPinsFX() { return(AllOddPinsFX); }
      EV_Pgid GetChannelPinsFX(int xx) { return(ChannelPinsFX[xx]); }

      EV_Pgid GetValidPinsFXHV() { return(ValidPinsFXHV); }
      EV_Pgid GetAllEvenPinsFXHV() { return(AllEvenPinsFXHV); }
      EV_Pgid GetAllOddPinsFXHV() { return(AllOddPinsFXHV); }
      EV_Pgid GetChannelPinsFXHV(int xx) { return(ChannelPinsFXHV[xx]); }

      EV_Pgid GetValidPinsHV(){ return(ValidPinsHV); }
      EV_Pgid GetAllEvenPinsHV(){ return(AllEvenPinsHV); }
      EV_Pgid GetAllOddPinsHV(){ return(AllOddPinsHV); }
      EV_Pgid GetChannelPinsHV(int xx){ return(ChannelPinsHV[xx]); }

      EV_Pgid GetValidPinsFXHS() { return(ValidPinsFXHS); }
      EV_Pgid GetAllEvenPinsFXHS() { return(AllEvenPinsFXHS); }
      EV_Pgid GetAllOddPinsFXHS() { return(AllOddPinsFXHS); }
      EV_Pgid GetChannelPinsFXHS(int xx) { return(ChannelPinsFXHS[xx]); }

      EV_Pgid GetValidPinsHS(){ return(ValidPinsHS); }
      EV_Pgid GetAllEvenPinsHS(){ return(AllEvenPinsHS); }
      EV_Pgid GetAllOddPinsHS(){ return(AllOddPinsHS); }
      EV_Pgid GetChannelPinsHS(int xx){ return(ChannelPinsHS[xx]); }

      EV_Pgid GetValidPinsFX2(){ return(ValidPinsFX2); }
      EV_Pgid GetAllEvenPinsFX2(){ return(AllEvenPinsFX2); }
      EV_Pgid GetAllOddPinsFX2(){ return(AllOddPinsFX2); }
      EV_Pgid GetChannelPinsFX2(int xx){ return(ChannelPinsFX2[xx]); }

      EV_Pgid GetValidPinsPEC16() { return(ValidPinsPEC16); }
      EV_Pgid GetAllEvenPinsPEC16() { return(AllEvenPinsPEC16); }
      EV_Pgid GetAllOddPinsPEC16() { return(AllOddPinsPEC16); }
      EV_Pgid GetChannelPinsPEC16(int xx) { return(ChannelPinsPEC16[xx]); }
};

int      pinAvailable(DiagPinInfo& pinInfo, int pin, int bd = 0);
int      Entries(DiagPinInfo& pinInfo, int bd = 0);
int32*   PinPgid(DiagPinInfo& pinInfo, int bd = 0);
EV_Pgid  getValidPins(DiagPinInfo& pinInfo, int bd = 0);
boolean  IsAvailable(DiagPinInfo& pinInfo, int pin, int bd = 0);
int      BdEnumToBd(dcv_Boardtype BdEnum);


#endif

