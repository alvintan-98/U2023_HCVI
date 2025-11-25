#ifdef PHASE_EXEC_LIB
#include "RunTimeData.hxx"
#endif

bool VerifyPinGroup(int pgid)
{
#ifdef PHASE_EXEC_LIB
//    extern bool LtxSoftwareUnitTest, tr_sw_test_program;
//    if (tr_sw_test_program || LtxSoftwareUnitTest)
//        return false;
    return ev_RunTime.VerifyPinGroup (pgid);
#else
    return false;
#endif
}
