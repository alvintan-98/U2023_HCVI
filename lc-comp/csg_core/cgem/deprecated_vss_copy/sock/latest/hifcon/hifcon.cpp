#include "csc_cgem_hif.h"
#include "utils.h"
#include <iostream>
#include <sstream>

namespace 
{
    const char  g_szApp[]        = "hifcon - Credence GEM/SECS Host "
                                   "Interface demo application";

    const char  g_szCopyright[]  = "Copyright (C) 2007, Credence Systems "
                                   "Corporation";
}

int main(int argc, char* argv[])
{
    std::cout << g_szApp << std::endl;
    std::cout << hif_getDesc() << " " << hif_getVersionStr() << std::endl;
    std::cout << g_szCopyright << std::endl;
    std::cout << std::endl;
    
    //create an instance of Host IF
    hifInst inst = NULL;
    e_hifStatus stat = hif_createInst(inst);
    if(stat != hif_STAT_OK)
    {
        std::cerr << hif_getStatusDesc(stat) << std::endl;
        return stat;
    }

    HIFConCB conCB(inst);

    //register callbacks
    hifCB cb = 
    {
        &conCB,
        HIFConCB::onInfoStr,
        HIFConCB::onErrorStr,
        HIFConCB::onConnect,
        HIFConCB::onDisconnect,
        HIFConCB::onCollEvent,
        HIFConCB::onAlarm,
        HIFConCB::onTrace,
        HIFConCB::onSendPP,
        HIFConCB::getPPBodySize,
        HIFConCB::onRequestPP,
        HIFConCB::onTerminalText,
        NULL
    };

    //The following structure is used to provide information for
    //establishing communications with GEM/SECS compliant Equipment.
    //This information is hard-coded for this demo application
    hifEquipInfo equipInfo = 
    { 
        "127.0.0.1",    // Equipment IP
        5012,           // Port number
        0,              // Device ID
        30,             // T3 timeout
        10,             // T5 timeout
        10,             // T6 timeout
        10,             // T8 timeout
        30,             // CA timeout
        16384,          // Max msg size
        128             // Max msg count
    };

    //connect to equipment
    stat = hif_connectEquip(inst, cb, equipInfo);
    if(stat != hif_STAT_OK)
    {
        std::cerr << hif_getStatusDesc(stat) << std::endl;
        return stat;
    }

    do 
    {
        int ch = getchar();

        if(ch == 'q' || ch == 'Q')
        {
            break;
        }
        else if(ch == 'd' || ch == 'D')
        {
            stat = hif_disconnectEquip(inst);
            if(stat != hif_STAT_OK)
            {
                std::cerr << hif_getStatusDesc(stat) << std::endl;
            }
        }
        else if(ch == 'c' || ch == 'C')
        {
            stat = hif_connectEquip(inst, cb, equipInfo);
            if(stat != hif_STAT_OK)
            {
                std::cerr << hif_getStatusDesc(stat) << std::endl;
            }
        }
        else if(ch == 'r' || ch == 'R')
        {
            conCB.sendGO_REMOTE();
        }
        else if(ch == 'l' || ch == 'L')
        {
            conCB.sendGO_LOCAL();
        }
        else if(ch == 'n' || ch == 'N')
        {
            conCB.goOnline();
        }
        else if(ch == 'f' || ch == 'F')
        {
            conCB.goOffline();
        }
        else if(ch == '1')
        {
            conCB.sendSTART_EXEC();
        }
        else if(ch == '2')
        {
            conCB.sendSTOP_EXEC();
        }
        else if(ch == '3')
        {
            conCB.sendPP_SELECT("hifSAMPLE");
        }
        else if(ch == '4')
        {
            conCB.sendSTART();
        }
        else if(ch == '5')
        {
            conCB.sendSTOP();
        }
        else if(ch == '6')
        {
            conCB.sendABORT();
        }
        else if(ch == '7')
        {
            conCB.sendPAUSE();
        }
        else if(ch == '8')
        {
            conCB.sendRESUME();
        }
        else if(ch == '9')
        {
            std::string sRobotType  = "Manual Continuous";
            conCB.sendCLI_SEND("RobotSetType \"" + sRobotType + '"');
        }
        else if(ch == '0')
        {
            std::string sRobotType  = "Unknown";
            conCB.sendCLI_SEND("RobotSetType \"" + sRobotType + '"');
        }
        else if(ch == 'j')
        {
            std::string sJob  = "/home/amargary/test/myMultiTest/prog/example.job";
            conCB.sendCLI_SEND("Load \"" + sJob + '"');
        }
        else if(ch == 'p')
        {
            conCB.sendCLI_SEND("pause fct");
        }
        else if(ch == 'u')
        {
            conCB.sendCLI_SEND("run");
        }
    }while(true);

    //disconnect from equipment
    stat = hif_disconnectEquip(inst);
    if(stat != hif_STAT_OK)
    {
        std::cerr << hif_getStatusDesc(stat) << std::endl;
        return stat;
    }

    //destroy the instance of Host IF
    hif_destroyInst(inst);

	return 0;
}

