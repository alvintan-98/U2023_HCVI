#pragma once

/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/DcvTaskBase.h"
#include "core/testerbus/hwaccess/HWContext.h"	  // for HWContext and Register
#include "utl_PinML.h"                            // for utl_IPinML

class  PSM5_GX1TimingVerifyTest: public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
    bool runtest(const utl_IPinML& allGx1Ipins);
    virtual void setupMode(const utl_IPinML& iPins, LTXC::Core::HWContext &hwc, const utl_IPinML& compPins, int mode
                           , int pwrMode, int point, int direction, std::ostringstream &logMsg, int cmpMode=0);
    virtual void setLimits(const utl_IPinML& iPins);
    virtual void initData(const utl_IPinML& iPins, int slot);
    virtual void dlogEPAOTA(const utl_IPinML& iPins, int slot);
    void getGx1FixtureCalVal(const utl_IPinML& iPins, std::map <std::string,double> &diLengths);
    
    struct rawMeasLimitsStruct{ 
        double exp;
        double lo; 
        double hi; 
    };
    
    // stores the channel number max and min and the  measured max and min.
    struct rawMeasStruct{ 
        double minEarliest;
        double maxLatest; 
        int chanEarliest;
        int chanLatest;
        rawMeasStruct():minEarliest(99999), maxLatest(-99999), chanEarliest(0), chanLatest(0)
        {
        }
    };
    
    // stores the channel number max and min and the  measured max and min for HS, HV and SS
    struct rawMeasEpaStruct{ 
        rawMeasStruct HS;
        rawMeasStruct HV;
        rawMeasStruct SS;
    };
    
    // stores the values from the by8 group verify.
    struct rawBy8GrpStruct{ 
        double val0;
        double val1; 
        double val2;
        double val3; 
    };
    
    // stores the values for the error skew between comparator.
    struct errCmpStruct{ 
        double min;
        double max; 
    };
    
    // DEPA and CEPA and OTA Structs
    // keep track of the Depa data (for normal drive and clock only) per pwr mode.
    rawMeasEpaStruct  DepaData_Norm, DepaData_Clk;  // per board data
    rawMeasEpaStruct  DepaData_VTT, DepaData_VTT_VT_DH, DepaData_VTT_VT_DL, DepaData_VTT_DH_VT, DepaData_VTT_DL_VT;  //per board  data
    
    map<int, rawMeasEpaStruct>  DepaDataMap_Norm, DepaDataMap_Clk;  //per spear, data (int=spear= first channel in a spear: 0,8,16,...)
    map<int, rawMeasEpaStruct>  DepaDataMap_VTT, DepaDataMap_VTT_VT_DH, DepaDataMap_VTT_VT_DL, DepaDataMap_VTT_DH_VT, DepaDataMap_VTT_DL_VT;  //per spear, data (int=spear= first channel in a spear: 0,8,16,...)
    map<int, rawMeasEpaStruct>  DepaPPDataMap_Norm, DepaPPDataMap_Clk;  //per Chan, 
    map<int, rawMeasEpaStruct>  DepaPPDataMap_VTT,DepaPPDataMap_VTT_VT_DH,DepaPPDataMap_VTT_VT_DL,DepaPPDataMap_VTT_DH_VT,DepaPPDataMap_VTT_DL_VT;  //per Chan,
    
    rawMeasStruct CepaData;
    map<int, rawMeasStruct> CepaDataMap; //per spear, data (int=spear= first channel in a spear: 0,8,16,...)
    
    map<int, rawBy8GrpStruct> Driveby8Vrf; //per pin, data 
    map<int, rawBy8GrpStruct> Cmpby8Vrf; //per pin, data 
    map<int, rawBy8GrpStruct> CmpAdjby8Vrf; //per pin, compare adjusted data 
    
    map<int, errCmpStruct> errCmpBy8Map; // stores the values for the error skew between comparator in 8 grp.
    map<int, errCmpStruct> errCmpBy192Map; // stores the values for the error skew between comparator in 192 grp.
    
    virtual bool doRawMeas(std::ostringstream &logMsg, LTXC::Core::HWContext &hwc, const LTXC::Core::Resource &rsrcCompare, rawMeasLimitsStruct& lim, rawMeasLimitsStruct& lim2);

    private:
        bool statusPSM5Cage[2];
        std::string pinListBuff;
        std::set<int> validSlots;
        bool skipPsm5Check;
};
