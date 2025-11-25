////////////////////////////////////////////////////////////////////////////////
/*
wrapper class used to datalog results and print dlist to dataViewer in column format.


usage:
    --------------------------------------------------------------
    Requires csv limit table to be loaded such as:
    __LimitTable TestLimits {
        __CSVFile = "./Limits/demo_TestLimits.csv";
        __GBSetting = __Off;
    }
    --------------------------------------------------------------
    add operator variable to .una file to control DlogMod output:

    __OperatorVariable DlogModMode {
        __Comment = "0 off, 1 dlist all tests, 2 fails only, 3 pass/fail only, 4 guCalfactor, 5 benchGU + guCalFactor, 6 Average - benchGU";
        __Expression = __Expression { __String = "6"; }
        __UserMode = Engineering;
    }

       0 => off             prints: nothing
       1 => normal dlist    prints: header, LL, Measured, HL
       2 => fails only      prints: fails only: header, LL, Measured, HL
       3 => run summary     prints: pass/fail only
       4 => GUcalFactor     prints: header, LL, Measured, guCalFactor, HL
       5 => 4 + benchGU     prints: header, LL, Measured, benchGU, guCalFactor, HL
       6 => 5 + averaging   prints: header, LL, Measured, measuredMean, benchGU, measuredMean-benchGU, guCalFactor, HL
                            To initialize the mean calc, set the "DlogModMode" to value other then 6 and run the program;
                            then reset it to 6 to start new mean calc.

    --------------------------------------------------------------
    add to onStart:
    // start DlogMod
    UnsignedS        useMyDlist   ("useMyDlist");  //from optool
    DLOGMOD.DlogOnStart(useMyDlist);
    --------------------------------------------------------------
    add to onStop:
    DLOGMOD.DlogOnStop  (); // print run data to dataviewer
    --------------------------------------------------------------
    example test code:

TMResultM       demoDlog            (){
//--------------------------------------------------------
    TMResultM   localTMResult  (TM_NOTEST);
    IntS        tnum        = 100-1;

    FloatM      debugModeRB     = 0x55f8;
    FloatM      PoutHi    =  10;
    FloatM      PdetHi    = 3.2;
    FloatM      PoutLo    =   0;
    FloatM      PdetLo    = 0.5;

    DLOGMOD.Text("");
    DLOGMOD.ValueLS ( debugModeRB   , ++tnum , localTMResult  ,1 );  // dlog hex value
    DLOGMOD.ValueLS ( PoutHi        , ++tnum , localTMResult   );
    DLOGMOD.ValueLS ( PdetHi        , ++tnum , localTMResult   );
    DLOGMOD.ValueLS ( PoutLo        , ++tnum , localTMResult   );
    DLOGMOD.ValueLS ( PdetLo        , ++tnum , localTMResult   );

    return (localTMResult);
}
    --------------------------------------------------------------

    --------------------------------------------------------------

*/
////////////////////////////////////////////////////////////////////////////////


#pragma once

#include <Unison.h>

using std::map;
using std::vector;

/////////////////////////////////////////////////////////////


class DlogMod
{
    public:

        //---------------------------------------------------------------------------------
        DlogMod();
        ~DlogMod();

        void        UseGU(BoolS  useGUcorrection);
        BoolS       GetUseGU()  { return(m_useGUcorrection);};

        void        DlogOnStart(UnsignedS DlogModMode);

        void        ValueLS(const BasicVar &TestValue, const IntS &TestNum, TMResultM &localTMResult, int base=0);             // allows hex datalog
        void        ValueLS(const int       &TestValue, const IntS &TestNum, TMResultM &localTMResult, int base=0);            // for int test values

        void        Text(const StringS   &Text);

        void        DlogOnStop();

        FloatM      GetDloggedData(const IntS &TestNum);     // returns datalogged value for the TestNum

        void        DlogUpdateVtChar(IntS Vapply_Value, FloatS TotalNumVs_Value);

        //---------------------------------------------------------------------------------
        struct  DlogData
        {
            int         tnum;
            BasicVar    measured;
            int         dlogFormat;         // 0=dec,1=hex
        };

        map     <int,int>       tnumToIndex_dlogDataMap;
        vector  <DlogData>      dlogDataV;  // holds data for one run

        struct  statsData
        {
            int         tnum;
            BasicVar    measuredMean;
            UnsignedM   nRuns;
        };

        map     <int,int>       tnumToIndex_statsDataMap;
        vector  <statsData>     statsDataV;


    private:
        //---------------------------------------------------------------------------------

        FloatM      calcMean(IntS tnum, FloatM measuredMS);
        bool        Prompt_yes_no();

        BoolS       m_useMyDlist;
        BoolS       m_useGUcorrection;
        BoolS       ignoreFails;
        BoolM       GUrunRSLT;
        UnsignedS   m_DlogModMode;
        UnsignedS   m_previousDlogModMode;
        UnsignedS   runNumber;
        UnsignedS   TNUM_FW;
        UnsignedS   VAL_FW;
        UnsignedS   UNIT_FW;
        UnsignedS   TEST_NAME_FW;
        UnsignedS   LIM_SPACE_FW;
        StringS     DSTR;  // delimiter
        IntS        Dlog_Vapply;
        FloatS      Dlog_NumberOfV;

};

extern DlogMod DLOGMOD;  // create global DLOGMOD
