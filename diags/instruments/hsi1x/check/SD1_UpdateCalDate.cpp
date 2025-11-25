//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_UpdateCalDate.cpp
// Description:
//   Implementation of cal date in the EEPROM for cal validation check
//
//////////////////////////////////////////////////////////////////////////////////////
#include <time.h>
#include <stdio.h>

#include "SD1_UpdateCalDate.h"
#include "SD1_Check_TestID_Registry.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable

#include "dev/PinGroupFilter.h"

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"

#include "support_lib/helios_sv3/manageHwRuntime.h"  // check dual firmware version

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::Core;

#define DEBUG_ENABLE            0
#define WIPE_OFF_EEPROM_DATA    0   // Clean up EEPROM for debug mode

namespace
{
    const char signature[] = "AaBbCcDdZz";  // String to identify the board has been calibrated.
}

LTXC::DCVAPI::DiagStatus SD1_UpdateCalDate::Execute(const utl_IPinML &iPins)
{
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Update Calibration Date");

    int  cal_interval = 0;
    char buff1[64];
    char comments1[128];
    char comments2[128];

    time_t currentTime;
    time_t expiredTime;
    time(&currentTime);

    bool    outOfCalDate= false;
    bool    warningCalDate= false;
    DiagSupportAPI::GetCharParameter("OutOfCalDate", outOfCalDate);
    DiagSupportAPI::GetCharParameter("WarningCalDate", warningCalDate);
    DiagSupportAPI::GetCharParameter("Interval", cal_interval);
    if (outOfCalDate)
    {
        currentTime = currentTime - (cal_interval + 350) * 3600;
    }
    if (warningCalDate)
    {
        currentTime = currentTime - (cal_interval - 350) * 3600;
    }

    // The unit of cal_interval is hour 
    expiredTime = currentTime + cal_interval * 3600;

    sprintf(buff1, "%10s %ld  %ld", signature, currentTime, expiredTime);

#   if (WIPE_OFF_EEPROM_DATA)
    for (int m = 0; m < 64; m++) buff1[m] = 0x45;
#   endif

    sprintf(comments1, "Calibration date is %s", ctime(&currentTime));
    sprintf(comments2, "Cal data expiration date is %s", ctime(&expiredTime));

    // PinGroupFilter filtGrp(iPins, 128);
    PinGroupFilter    filtGrp(iPins, 1);
    SlotIPinMLMap     slotPinGrpMap(filtGrp.SlotPinMLGroupMap());

    SlotIPinMLMap::iterator slotItr;

    for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
    {
        HWContext   hwc;
        int         thisSlot = (*slotItr).first;
        utl_IPinML  iPinsOfSlot =((*slotItr).second); // this contains all the pins for this slot 

        const Core::Resource & slotrsrc(iPinsOfSlot.GetFilteredTesterBusResource());
        Core::HWContext::ResourcePusher pusher(hwc, slotrsrc);

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
        // Core::Instrument &myInstr(mySlotRsrc.getInstrument());

        Core::Eeprom &calEep(myInstr->getEeprom("SV3_CALINFO"));
        calEep.write(hwc, 0, (unsigned char *)buff1, 64);

#       if (DEBUG_ENABLE)
        {
            char buff2[64];
            char sig[11];
            int  readback_current = 0;
            int  readback_expire  = 0;

            calEep.read( hwc, 0, (unsigned char *)buff2, 64);

            sscanf(buff2, "%s %d  %d", sig, &readback_current, &readback_expire);
            printf("After %d  %d\n", readback_current, readback_expire);
        }
#       endif

        std::cout << std::endl;
        std::cout << "Slot=" << thisSlot << " : " << comments1;
        std::cout << "          " << comments2;
        // DCV::GenericDlog::DLogPassMessage(thisSlot, TR_NO_INT, 0, comments1, "");
        // DCV::GenericDlog::DLogPassMessage(thisSlot, TR_NO_INT, 0, comments2, "");
        DCV::GenericDlog::DLogPassMessage(thisSlot, TR_NO_INT, 0, NULL, NULL);
    }

    return  DCVAPI::DIAGSTATUS_PASS;
}

LTXC::DCVAPI::DiagStatus SD1_CalValidityChk::Execute(const utl_IPinML &iPins)
{
    
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    int  cal_interval   = 0;
    int verHsixInstrument = 0;

    char buff2[64];
    
    time_t currentTime;
    time(&currentTime);

    PinGroupFilter filtGrp(iPins, 1);
    SlotIPinMLMap  slotPinGrpMap(filtGrp.SlotPinMLGroupMap());

    SlotIPinMLMap::iterator slotItr;

    bool is_sim     = LTXC::Core::TesterBusIf().isSimMode();

    DiagSupportAPI::GetTaskParameter("CalInterval", cal_interval, 0/*default*/);
    DiagSupportAPI::GetCharParameter("HsixInstrumentVer", verHsixInstrument);

    for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
    {
        HWContext   hwc;
        int         thisSlot = (*slotItr).first;
        utl_IPinML  iPinsOfSlot =((*slotItr).second); // this contains all the pins for this slot 
        int         readback_current = 0;
        int         readback_expire  = 0;
        char        sig[11];

        const Core::Resource slotrsrc(iPinsOfSlot.GetFilteredTesterBusResource());
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, slotrsrc);

        Core::Instrument *myInstr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
        // Core::Instrument &myInstr(mySlotRsrc.getInstrument());

        if (verHsixInstrument == 1) {

            Core::Eeprom &calEep(myInstr->getEeprom("SV3_CALINFO"));

            if (!is_sim)
            {
                calEep.read( hwc, 0, (unsigned char *)buff2, 64);
            }

            buff2[10] = ' ';  // inject a space character to prevent over read signature data
            sscanf(buff2, "%s %d  %d", sig, &readback_current, &readback_expire);

            if (strncmp(sig, signature, sizeof(signature)))
            {
                DCV::GenericDlog::DLog(0, thisSlot, TR_NO_INT, 0,
                                       1, 1, 1, 
                                       DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, 
                                       "The board has not been calibrated.");
            }
            else
            {
                time_t cal_date    = readback_current;

                if (readback_expire < currentTime)
                {
                    char comments[128];
    
                    sprintf(comments, "Calibration has expired, last cal was %s", ctime(&cal_date)); 
                    DCV::GenericDlog::DLog(1, thisSlot, TR_NO_INT, 0,
                                           1, 1, 1, 
                                           DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, 
                                           comments);
                }
                else
                {
                    // Calculate how much time available.
                    unsigned buflen=256;
                    char comments[buflen];
                    time_t diff = readback_expire - currentTime;
                    int day    = 0;
                    int hour   = 0;
                    int minute = 0;
                    int remain = 0;

                    day     = diff / (3600 * 24);
                    remain  = diff - (3600 * 24 *day);
                    hour    = remain / 3600;
                    remain -= (3600 * hour);
                    minute  = remain / 60;

                    sprintf(comments, "Calibration is current, remaining calibration period:");
                    if (day != 0)
                    {
                        char tmp[buflen];
                        snprintf(tmp, buflen, "%s %d day(s)", comments, day);
                        strncpy(comments, tmp, buflen);
                    }
                    if (hour != 0)
                    {
                        char tmp[buflen];
                        snprintf(tmp, buflen, "%s %d hour(s)", comments, hour);
                        strncpy(comments, tmp, buflen);
                    }
                    if (minute != 0)
                    {
                        char tmp[buflen];
                        snprintf(tmp, buflen, "%s %d minute(s)", comments, minute);
                        strncpy(comments, tmp, buflen);
                    }

                    DCV::GenericDlog::DLog(2, thisSlot, TR_NO_INT, 1,
                                           1, 1, 1, 
                                           DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, 
                                           comments);

                    DCV::GenericDlog::setResultTime(DiagSupportAPI::GetInternalName(), thisSlot,
                                                readback_current);
                }

            }
        }

        else if (verHsixInstrument == 2) {

            bool snStatus = true;
            std::stringstream  dlogSNMsg;
            std::string moduleName(Helios::UTL_HSI_PATTERN_GENERATOR);
            Core::InstrumentModule &module(myInstr->getModule(moduleName));
            std::string moduleHwSN(module.getId().serialNum());

            std::string moduleCalSN("0");
            const Cosmos::KeyNameToken &tPatGenSN(Cosmos::KeyNameToken::get("PatGenSN", true));
            Helios::HSI2xCalData *calData = &Helios::HSI2xCalData::reference(myInstr->getInstrInfo());
            Core::CalData::Attribute attriPatGenSN = calData->factoryCal.FineAdjust.getElement().getAttribute(tPatGenSN);
            if (!attriPatGenSN.empty()) {
                std::string strPatGenSN(attriPatGenSN.value());
                moduleCalSN = strPatGenSN;
                snStatus &=  (moduleHwSN.compare(moduleCalSN) == 0) ? true : false;
            } else {
                snStatus &= false;
            }
            
            dlogSNMsg << " Module SN is " <<  moduleHwSN << ". Calibration file TXRX expects Module SN " << moduleCalSN  << "."; 
            
            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());

            moduleCalSN = "0";
            bool dual_fw = rMngr.containsComboFirmware();
            if (dual_fw){
                attriPatGenSN = calData->factoryCal.FineAdjust2.getElement().getAttribute(tPatGenSN);
                if (!attriPatGenSN.empty()) {
                    std::string strPatGenSN(attriPatGenSN.value());
                    moduleCalSN = strPatGenSN;
                    snStatus &=  (moduleHwSN.compare(moduleCalSN) == 0) ? true : false;
                } else {
                    snStatus &= false;
                }
                dlogSNMsg << " Module SN is " <<  moduleHwSN << ". Calibration file TX Only expects Module SN " << moduleCalSN  << "."; 

            }

            DCV::GenericDlog::DLog(
                3,
                thisSlot,
                TR_NO_INT,
                ((snStatus) ? 1 : 0 ),
                1,
                1,
                1, 
                DCV::DLOG_SCALE_NONE,
                DCV::DLOG_UNIT_INT, 
                dlogSNMsg.str().c_str());
        }
    }

    return  DCVAPI::DIAGSTATUS_PASS;
}
