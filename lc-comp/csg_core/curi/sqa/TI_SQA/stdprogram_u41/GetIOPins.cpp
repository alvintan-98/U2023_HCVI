#include <Unison.h>
#include <vector>

using namespace UTL;
using namespace std;


typedef EnumS1D<UTL::PINTYPE_DIRECTION>           PintypeDirectionS1D;

PinML PinGroupFilterByMode(const PintypeDirectionS1D &types, const PinML &pins)
{
     int npins = pins.GetNumPins();
     if ((npins > 0) && (types.GetSize() > 0)) {
          vector<PinM> IncPins;
          vector<bool> Done(npins, false);
          for (int ii = 0; ii < npins; ii++) {
               if (Done[ii] == false) {
                    PinM pin = pins[ii];
                    PinType PT(pin.GetPinType());                         // get PinType for this pin
                    if (PT.Valid()) {
                         bool found = types.AnyEqual(PT.GetDirection());          // direction found in specified array
                         if (found)
                              IncPins.push_back(pin);
                         PinML PTPins = PT.GetPins();
                         for (int zz = ii + 1; zz < npins; zz++) {          // copy forward for other  pins found in same PinType
                              if (PTPins.Find(pins[zz]) >= 0) {
                                   if (found)
                                   	IncPins.push_back(pins[zz]);
                                   Done[zz] = true;
                              }
                         }
                    }
                    Done[ii] = true;
               }
          }
          if (IncPins.size() > 0) {
               PinML temp;
               for (int ii = 0; ii < IncPins.size(); ii++)
                    temp += IncPins[ii];
               return temp;
          }
     }
     PinML null_pg;
     return null_pg;
}

PinML GetIOPins(PinML userpg, StringS out_type )
{
   PinML pg;
   PintypeDirectionS1D pin_direction(1);
   
   if(out_type == "I"){
     pin_direction[0] = PINTYPE_INPUT;
     pg = PinGroupFilterByMode(pin_direction, userpg);
   }
   else if(out_type == "O"){
     pin_direction[0] = PINTYPE_OUTPUT;
     pg = PinGroupFilterByMode(pin_direction, userpg);
   }
   else if(out_type == "IO"){
     pin_direction[0] = PINTYPE_BIDIRECT;  
     pg = PinGroupFilterByMode(pin_direction, userpg);
   }
    
   return(pg); 

} // GetIOPins::Execute */
