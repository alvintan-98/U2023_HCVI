/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIGetPinInstrument.cpp            ***/
/***                    Description: TIGetPinInstrument source file  ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>

StringS TIGetPinInstrument(PinM pin)
{
//    StringS pin_name = pin.GetName();
    StringS channel_name = pin.GetChannelName(SITE_1);

//    std::cout << "PinName = " << pin_name << std::endl;
//    std::cout << "ChannelName = " << channel_name << std::endl;
//    PinType pt = FindObject(pin.GetPinType());
//    PintypeTypeS ft = pt.GetBasicType();
//    std::cout << "Pintypetype = " << ft << std::endl;
    if (channel_name[0] >= '0' && channel_name[0] <= '9') return ("DP");
    else if (!strncmp ("OVI", channel_name, 3)) return ("OVI");
    else if (!strncmp ("HCOVI", channel_name, 5)) return ("HCOVI");
    else if (!strncmp ("VI16", channel_name, 4)) return ("VI16");
    else if (!strncmp ("VI16B", channel_name, 5)) return ("VI16B");
    else if (!strncmp ("QFVI", channel_name, 4)) return ("QFVI");

    return ("");
}


