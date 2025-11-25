#include <Unison.h>
#include <iostream>
#include <math.h>
#include <cstdlib>

using namespace std;

TMResultM ReturnValue(TMResultM val)
{
    return val;
}

TMResultM ResetBinValue_func(UnsignedM &BinResetValue)
{
    //        Expr = Expr { String = "Site(111111->BinSelected,222222->BinSelected,333333->BinSelected,444444->BinSelected,555555->BinSelected,666666->BinSelected,777777->BinSelected,888888->BinSelected,999999->BinSelected,101010->BinSelected,1111111->BinSelected,121212->BinSelected,131313->BinSelected,141414->BinSelected,151515->BinSelected,161616->BinSelected)"; }

    Sites SavedSites = ActiveSites;
    SiteIter site_iter = SavedSites.Begin();

    for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
            BinResetValue[*site_iter] = (int(*site_iter) * 111111);
    }
 
    return TM_PASS;
}

TMResultM SetBinValue_func(UnsignedS MaxHardwareBin, UnsignedM &BinSetValue)
{
    //        Expr = Expr { String = "Site(fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected,fmod(fabs(rand()),MaxHardwareBin)->BinSelected)"; }

    Sites SavedSites = ActiveSites;
    SiteIter site_iter = SavedSites.Begin();

    UnsignedS calculated_bin;
    static unsigned int s = time(NULL);
    for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
        calculated_bin = rand_r(&s);
        calculated_bin = (int)fabs((double)calculated_bin);
        calculated_bin = (int)fmod((double)calculated_bin, MaxHardwareBin);
        BinSetValue[*site_iter] = calculated_bin;
    }
 
    return TM_PASS;
}

TMResultM BinCode_test_func(BoolS RandomBinning, UnsignedM BinSelected, UnsignedM ConstantBin, UnsignedS LowLimit, UnsignedS HighLimit, BoolS DisableDatalog)
{
    // This function is used to test the BinCode
    // for Datalog purposes. The Datalog, if enabled,
    // can be compared to the actual BinTool Result.

    TMResultM local_result = TM_PASS;

    UnsignedM test_bin = RandomBinning ? BinSelected : ConstantBin;

    local_result = DLOG.Value(test_bin, LowLimit, HighLimit, 
                   UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, !DisableDatalog);

    return local_result;
}

void onload()
{
    TestProg.SetLotInfo( "Operator", "MyOperator");      
    TestProg.SetLotInfo( "Device", "MyDevice");
    TestProg.SetLotInfo( "LotId", "MyLotId");  
    TestProg.SetLotInfo( "SublotId", "MySublotId");  
    TestProg.SetLotInfo( "WaferId", "10"); 
}

void onunload()
{
    TestProg.SetLotInfo( "Operator", "");      
    TestProg.SetLotInfo( "Device", "");
    TestProg.SetLotInfo( "LotId", "");  
    TestProg.SetLotInfo( "SublotId", "");  
    TestProg.SetLotInfo( "WaferId", "");
}

void onstart()
{
    //TestProg.SetLotInfo( "WaferId", "10");   
}


void SetWaferID_func(StringS WafID)
{
    StringS cur(TestProg.GetLotInfo("WaferId"));
    cur.Print();
    if ( cur == "WaferStart")
        TestProg.SetLotInfo( "WaferId", "10"); 
    else if( cur != "10" && cur != "11" )
        TestProg.SetLotInfo( "WaferId", WafID); 

}
