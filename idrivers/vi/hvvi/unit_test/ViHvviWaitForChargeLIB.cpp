/*****************************************************************
**                                                              **
**        LTX-Credence 2016                                     **
**        HUT for the HVVI driver                               **
**        This HUT used for both PHX and Xseries testers        **
**                                                              **
*****************************************************************/

#include <RunTimeData.hxx>
#include "Pca9501.h"
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "manager/TesterBusIf.h"

//////////////////////////////////////////////
//                                          //
//    CONTROL MACROS FOR TESTING OPTIONS    //
//                                          //
//////////////////////////////////////////////

#define         WaitForChargeTesting

namespace {

  enum SystemTypes {UNKNOWN_SYS = 0, PHX_SYS, XSERIES_SYS};

  SystemTypes getSystemType () {

    SystemTypes systemType = UNKNOWN_SYS;
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if (testerType.empty())                     // No tester type found (when no user_config)
      return systemType;

    if (!testerType.compare("PHX")) {           // PHX tester
      systemType = PHX_SYS;
    } else if (!testerType.compare("Xseries")) { // Xseries tester
      systemType = XSERIES_SYS;
    }
    return systemType;
  }

  void Breakpoint (const char* BPName) {
    if (RunTime.BreakpointActive(BPName)) {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }
}

/**********************************************************************************
** WaitForCharge Test                                                            **
** This test executed manualy using scope and ViHvviWaitForCharge.una            **
** Needs to use scope on the first or third channel of the first HVVI slot.      **
** Select the ViHvviWaitForCharge.una from OpTool and execute the Start button.  **
**********************************************************************************/

#ifdef  WaitForChargeTesting

TEST(WaitForCharge)
{
    printf(" WaitForCharge Test...\n\n");
    Breakpoint("BeginOfWaitForCharge");
    
    PinM BAT_HVVI;
    if (getSystemType() == PHX_SYS) {
      BAT_HVVI = "pin1_c";
    } else { // systemType = XSERIES_SYS
      BAT_HVVI = "pin1";
    }

    FloatS IRANGE = 500e-3; // 500mA or 50mA

    VI.SetBandwidth ( BAT_HVVI , 80e3 ); // 88KHz

    VI.SetTimeout ( 1 );
    SEQ.BeginRecording("StartupTestmode_WT");
    VI.Force (
        BAT_HVVI,
        VI_FORCE_V,
        13,
        25,
        IRANGE,
        ((IRANGE > 50e-3) ? 200e-3 : 50e-3),
        ((IRANGE > 50e-3) ? -200e-3 : -50e-3),
        UTL_VOID);
    SEQ.Wait (5e-3);
    VI.Force (BAT_HVVI, VI_FORCE_V, 13, 25, 50e-3, 50e-3, -50e-3, UTL_VOID);
    SEQ.EndRecording();
    SEQ.SetTimeout (1.0);

    /// -------------- PULSE 1 --------------
    VI.Force(BAT_HVVI, VI_FORCE_V, 0, 25, 50e-3, 50e-3, -50e-3, UTL_VOID);
    VI.Connect(BAT_HVVI, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(BAT_HVVI, VI_GATE_ON);
    TIME.Wait (1e-3);

    if (VI.WaitForCharge ( BAT_HVVI ) == true)
    {
        std::cout << "Pin BAT_HVVI timed out waiting for charge" << endl;
    }
    SEQ.Start ( "StartupTestmode_WT" );
    if ( SEQ.Wait() )
    {
        SEQ.Stop();
    }

    TIME.Wait ( 1e-3 );
    VI.ForceV ( BAT_HVVI , 0 );
    VI.Gate ( BAT_HVVI , VI_GATE_OFF_LOZ );
    TIME.Wait ( 500e-6 );
    VI.Disconnect ( BAT_HVVI );

    /// -------------- PULSE 2 --------------
    VI.Force (BAT_HVVI, VI_FORCE_V, 0, 25, 50e-3, 50e-3, -50e-3, UTL_VOID );
    VI.Connect (BAT_HVVI, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate ( BAT_HVVI , VI_GATE_ON );
    TIME.Wait ( 1e-3 );

    if ( VI.WaitForCharge ( BAT_HVVI ) == true )
    {
        cout << "Pin BAT_HVVI timed out waiting for charge" << endl;
    }
    SEQ.Start ( "StartupTestmode_WT" );
    if ( SEQ.Wait() )
    {
        SEQ.Stop();
    }

    TIME.Wait ( 1e-3 );
    VI.ForceV ( BAT_HVVI , 0 );
    VI.Gate ( BAT_HVVI , VI_GATE_OFF_LOZ );
    TIME.Wait ( 500e-6 );
    VI.Disconnect ( BAT_HVVI );

    Breakpoint("EndOfWaitForCharge");
} // end of TEST(WaitForCharge)
#endif
