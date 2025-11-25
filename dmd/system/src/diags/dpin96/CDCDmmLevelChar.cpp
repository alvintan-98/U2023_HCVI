
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCDmmLevelChar.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describes Vref calibration for DPIN128 board
//             
//
// 07/01/04 EG: Created
//

#include "CDCDmmLevelChar.h"
#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <cmath>

using namespace std;
using namespace pate;

const double test_point = 3.0;

//---------------------------------------------------------------------------
// class CDCDmmLevelChar
//---------------------------------------------------------------------------
//##ModelId=4106A4420122
void CSCDCDmmLevelChar::Create(TDpinCard* _dpin, CSCHP34401AMeter *_extDMM, CTaskBase *dcInterface)
{
    //set_name("DCDmmLevelChar");
    //set_desc("Do VIH characterization using the external DMM.");
	
    f_delete_extDMM     = false;
    dpin                = _dpin;
	m_dcInterface = dcInterface;
    extDMM              = _extDMM;
    if (!previewOnly())
        f_dmdInitOK = extDMM->dmdInit();  
    num_ch      = CSCDCCalCommon::getNumCh();
    num_pate    = num_ch / 2;
    ALL_CH      = RT_VP_ALL_CH;
    numPEGrpCh  = dpin->getNumPEGrpCh();
    //x_data      = new double [num_ch];
    //y_data      = new double [num_ch];
}

//---------------------------------------------------------------------------
//##ModelId=4106A44200F1

CSCDCDmmLevelChar::CSCDCDmmLevelChar(TDpinCard* _dpin, CTaskBase *dcInterface)

{
    dpin                = _dpin;
    if (!previewOnly())
        extDMM              = new CSCHP34401AMeter(); 
    Create( _dpin, extDMM, dcInterface);
    f_delete_extDMM     = true; // MUST BE AFTER Create() !!!
}

//---------------------------------------------------------------------------
//##ModelId=4106A44200D2
CSCDCDmmLevelChar::CSCDCDmmLevelChar(TDpinCard* _dpin, CSCHP34401AMeter *_extDMM, CTaskBase *dcInterface)

{
    Create(_dpin, _extDMM, dcInterface);
}

//---------------------------------------------------------------------------
//##ModelId=4106A4420104
CSCDCDmmLevelChar::~CSCDCDmmLevelChar()
{
    if (f_delete_extDMM)   delete extDMM;
    //delete [] x_data;
    //delete [] y_data;
}

//---------------------------------------------------------------------------
//##ModelId=4106A442010E
//int CSCDCDmmLevelChar::Run(double * DUT_GND)
bool CSCDCDmmLevelChar::Run()
{
static Level_Type volt_type, DCDrvLevels[] = 
{Level_VIH/*, Level_VIL, Level_V_VForce, Level_VTT, Level_V_ClampLo, Level_V_ClampHi*/};
const char *comment2[] = 
{" Level_VIH"/*, " Level_VIL", " Level_V_VForce", " Level_VTT", " Level_V_ClampLo", " Level_V_ClampHi"*/};
int startTestID[] = 
{0/*, 10, 20, 30, 40, 50*/}; // Uncomment this array elements if you going to use more volt types!

    //double stdv_, gnd_avg=0, s1=0, s2=0, _min=100, _max=-100;
    
    //cout << "CDCDmmLevelChar: Measure DUT_GND per pin (using ExtDMM)..." << endl;
    if (previewOnly())    return 0;
    
    //set_test_mode(VER);
    dpin->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
    dpin->setCalBusFS(ALL_CH, false);       // disconnect all ch from calBus
    dpin->setCalResRelays(false, 0xFF);     // disconnect all res from calBus
    adcDisconnect();
    adcToCalBusSHigh(true);                 // connect ADC to CalBus SH  
    dpin->setBPCalBusRelay(true);      // connect CalBus to DmdCalBus (i.e. to ext DMM)
    sleep(1);
    extDMM->dmdVoltConfig();
    bool retVal = true;
    for (unsigned int j = 0;
       j < sizeof(DCDrvLevels)/sizeof(DCDrvLevels[0]); j++) {
        volt_type = DCDrvLevels[j];
        //set_details(Levels[volt_type].name);
        //if (!execute(this))        continue;
        dpin->doLevelTypeSetup(volt_type);
        dpin->setVolt(ALL_CH, volt_type, VR_range[VRangeSelect_VR1], test_point);
        REAL_TIME_SET_VOLT();  // wait 300us
        FOR_EACH_CH {
            if(ch%numPEGrpCh==0) {
                int a = 1<<(ch/numPEGrpCh);
                dpin->setPPmuBankRelays(true, a);
                dpin->setPPmuBankRelays(false, a>>1);
                REAL_TIME_SET_VOLT();  // wait 300us
                TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
            }
            dpin->setCalBusFS(ch, true);
            REAL_TIME_SET_VOLT();  // wait 300us
            double mm, mm_adc = adcMeasVolt();//-3.0;
            mm = extDMM->measVoltFH();//-3.0;
/*            mm = mm_adc;*/
/**/{ static double mm25; if (ch==26) mm25=mm; if (ch==28||ch==29) mm=mm25;}
            dpin->setCalBusFS(ch, false);

            TLimits limits; 
            dpin->getNvm()->get_limits((TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type), limits);
            
            retVal &= m_dcInterface->m_dlog->DLog(
                startTestID[j],
                "DMM ",
                mm,
                test_point + limits.min,// Expecting 3V - 20mV for Level_VIH
                test_point + limits.max,// Expecting 3V + 20mV for Level_VIH
                U_V,
                comment2[j],
                DiagSupportLib::GetSlotNumber(),
                ch
                );

            retVal &= m_dcInterface->m_dlog->DLog(
                startTestID[j] + 1,
                "ADC ",
                mm_adc,
                test_point + limits.min,// Expecting 3V - 20mV for Level_VIH
                test_point + limits.max,// Expecting 3V + 20mV for Level_VIH
                U_V,
                comment2[j],
                DiagSupportLib::GetSlotNumber(),
                ch
                );
            
            retVal &= m_dcInterface->m_dlog->DLog(
                startTestID[j] + 2,
                "Diff ",
                mm - mm_adc,
                -(limits.max - limits.min),// Expecting -40mV for Level_VIH
                 (limits.max - limits.min),// Expecting 40mv for Level_VIH
                U_V,
                comment2[j],
                DiagSupportLib::GetSlotNumber(),
                ch
                );
        }

        dpin->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
        adcDisconnect();
        dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
    }
    return retVal;
}
