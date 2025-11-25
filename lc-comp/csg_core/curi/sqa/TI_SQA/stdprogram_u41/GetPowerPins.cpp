#include <Unison.h>
#include <vector>

using namespace UTL;
using namespace std;

PinML PinGroupFilterByType(const PintypeTypeS1D &types, const PinML &pins)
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
                         bool found = types.AnyEqual(PT.GetBasicType());          // type found in specified array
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

PinML GetPowerPins()
{
     PinML allpg =  TestProg.GetActiveAdapterboard().GetPinList();
     SiteIter site_iter = ActiveSites.Begin();
     SITE EVs_site = site_iter.GetValue();	       

   
     PinMLIter pin_iter(allpg.Begin());
     int pin_counter = 0;
     for (; !pin_iter.End(); pin_iter++,pin_counter++){
          PinM pin_test = *pin_iter;	 
          if (pin_test == UTL_VOID)
	      break;
	  if (pin_test.GetChannelName(EVs_site) == "GND")
	      allpg -= pin_test;
	
     }	    
     PintypeTypeS1D pwr_pin_types(1);
     pwr_pin_types[0] = PINTYPE_POWER_PIN;
     PinML pwr_pg = PinGroupFilterByType(pwr_pin_types, allpg);
     return(pwr_pg); 

} 
