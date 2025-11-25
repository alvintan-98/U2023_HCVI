#include <Unison.h>
#include <stdio.h>
#include <string.h>
#include <iomanip>                                      // add options for printing to cout (as setw())
#include <fstream>

static StringS ActiveBurst;
const double InvalidFloat = -1.0;

TMResultM ExecBurst ()
{
    return TM_PASS; //DIGITAL.TestPattern (ActiveBurst);
}

TMResultM UnderTest()
{
    FloatM myvoh = Expression("FuncLevels.Voh.InPins").GetFloatValue();
    // std::cout << __PRETTY_FUNCTION__ << " " << myvoh << std::endl;
    TMResultM retval = (myvoh < 3.25) ? TM_FAIL : TM_PASS;
    return retval;
}

TMResultM OverTest()
{
    FloatM myvoh = Expression("FuncLevels.Voh.InPins").GetFloatValue();
    // std::cout << __PRETTY_FUNCTION__ << " " << myvoh << std::endl;
    TMResultM retval = (myvoh > 3.75) ? TM_FAIL : TM_PASS;
    return retval;
}

TMResultM Shmoo_Trial () {
    TMResultM ret = TM_PASS;
      Shmoo shmoo ("voh_plot");
      shmoo.SetTestGroup("TG_Test1");
      shmoo.SetExecType(SHMOO_TESTGROUP);
//    shmoo.SetShmooByPin(true);
    // std::cout << __PRETTY_FUNCTION__ << " Type: " << shmoo.GetExecType() <<" TG:" << shmoo.GetTestGroup() <<  std::endl;
    bool done = shmoo.Execute();
    // std::cout << __PRETTY_FUNCTION__ << " after shmoo" << std::endl;
    return ret;
}


