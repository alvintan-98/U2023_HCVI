#include <Unison.h>
#include <string>
#include <iostream>
#include <list>
#include <math.h>
#include <fstream>
#include <sstream>
#include <time.h>
using namespace std;
typedef unsigned int WORD;

// this can be compiled with coding error warnings enabled or with it turned off once verified
#define ERROR_ENABLE true
#define ADVISORY_ENABLE false

PinML GetMiniDiagPins_ALLINS() {
    
    Adapterboard adapter1 = TestProg.GetActiveAdapterboard();
    PinML all_pins = adapter1.GetPinList();

    PintypeDirectionS input_pin_types, out_pin_types, inout_pin_types;
    input_pin_types = PINTYPE_INPUT;
    inout_pin_types = PINTYPE_BIDIRECT;
    out_pin_types = PINTYPE_OUTPUT;
    PinML in_pins, out_pins, inout_pins;
       for (PinMLIter pin = all_pins.Begin();!pin.End();++pin) {
           PinML ppin = *pin;
           AdapterPinInfo pininfo = adapter1.GetPinInfo(*pin);
           cout << *pin << pininfo.Type.GetDirection() << endl;
           
           if (pininfo.Type.GetDirection() == (input_pin_types)) {
           in_pins = (in_pins + *pin);
           }
           if (pininfo.Type.GetDirection() == (inout_pin_types)) {
           inout_pins = (inout_pins + *pin);
           }
           if (pininfo.Type.GetDirection() == (out_pin_types)) {
           out_pins = (out_pins + *pin);
           }
       } // for PinMLIter pin

      PinML ALLINS = in_pins + inout_pins;
      Parameter md_allins("MINIDIAGALLINS");
      md_allins.SetMeasureValue(ALLINS);
      Parameter md_dclins("MINIDIAGDCLINS");
      md_dclins.SetMeasureValue(ALLINS);

      return(ALLINS);
}
PinML GetMiniDiagPins_ALLOUTS() {
    
    Adapterboard adapter1 = TestProg.GetActiveAdapterboard();
    PinML all_pins = adapter1.GetPinList();

    PintypeDirectionS input_pin_types, out_pin_types, inout_pin_types;
    input_pin_types = PINTYPE_INPUT;
    inout_pin_types = PINTYPE_BIDIRECT;
    out_pin_types = PINTYPE_OUTPUT;
    PinML in_pins, out_pins, inout_pins;
       for (PinMLIter pin = all_pins.Begin();!pin.End();++pin) {
           PinML ppin = *pin;
           AdapterPinInfo pininfo = adapter1.GetPinInfo(*pin);
           cout << *pin << pininfo.Type.GetDirection() << endl;
           
           if (pininfo.Type.GetDirection() == (input_pin_types)) {
           in_pins = (in_pins + *pin);
           }
           if (pininfo.Type.GetDirection() == (inout_pin_types)) {
           inout_pins = (inout_pins + *pin);
           }
           if (pininfo.Type.GetDirection() == (out_pin_types)) {
           out_pins = (out_pins + *pin);
           }
       } // for PinMLIter pin

      PinML ALLOUTS = out_pins + inout_pins;
      Parameter md_allouts("MINIDIAGALLOUTS");
      md_allouts.SetMeasureValue(ALLOUTS);
      Parameter md_dclouts("MINIDIAGDCLOUTS");
      md_dclouts.SetMeasureValue(ALLOUTS);
      return(ALLOUTS);
}
PinML GetMiniDiagPins_ALLIOS() {
    
    Adapterboard adapter1 = TestProg.GetActiveAdapterboard();
    PinML all_pins = adapter1.GetPinList();

    PintypeDirectionS input_pin_types, out_pin_types, inout_pin_types;
    input_pin_types = PINTYPE_INPUT;
    inout_pin_types = PINTYPE_BIDIRECT;
    out_pin_types = PINTYPE_OUTPUT;
    PinML in_pins, out_pins, inout_pins;
       for (PinMLIter pin = all_pins.Begin();!pin.End();++pin) {
           PinML ppin = *pin;
           AdapterPinInfo pininfo = adapter1.GetPinInfo(*pin);
           cout << *pin << pininfo.Type.GetDirection() << endl;
           
           if (pininfo.Type.GetDirection() == (input_pin_types)) {
           in_pins = (in_pins + *pin);
           }
           if (pininfo.Type.GetDirection() == (inout_pin_types)) {
           inout_pins = (inout_pins + *pin);
           }
           if (pininfo.Type.GetDirection() == (out_pin_types)) {
           out_pins = (out_pins + *pin);
           }
       } // for PinMLIter pin

      PinML ALLIOS = inout_pins;
      Parameter md_allios("MINIDIAGALLIOS");
      md_allios.SetMeasureValue(ALLIOS);      
      Parameter md_dclios("MINIDIAGDCLIOS");
      md_dclios.SetMeasureValue(ALLIOS);
      return(ALLIOS);
}

PinML GetMiniDiagSupply() {

    Adapterboard adapter1 = TestProg.GetActiveAdapterboard();
    PinML all_pins = adapter1.GetPinList();
           PintypeTypeS supply_pin_types;
       supply_pin_types = PINTYPE_VI_PIN;
       PinML supplypins;
       
       for (PinMLIter pin = all_pins.Begin();!pin.End();++pin) {
           PinML ppin = *pin;
           if (ppin.VerifyBasicTypes(supply_pin_types)) {
           supplypins = (supplypins + *pin);
           } //if *pin          
       } // for PinMLIter pin
       Parameter allsupplypins("TIALLSUPPLIES");
       allsupplypins.SetMeasureValue(supplypins);
    return (supplypins);
}
