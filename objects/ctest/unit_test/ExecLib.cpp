#include <iomanip>
#include <Unison.h>
#include <TMFamily.h>

using namespace std;

static bool printExec = false;

//-----------------------------------------------------------------------------
class CTestWait3TM : public TMFamily 
{
public:
    CTestWait3TM();
    CTestWait3TM(StringS delay, FloatS p1, FloatS p2, FloatS p3)
        : DelayName(delay), P1Duration(p1), P2Wait(p2), P3Duration(p3) {}
    virtual ~CTestWait3TM() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT> Execute();
    const EnumM<TM_RESULT> ExecutePhase(int phase);
    const BoolM            ParamCheck() { return true; }

private:
    StringS DelayName;
    FloatS  P1Duration;
    FloatS  P2Wait;
    FloatS  P3Duration;
};

TMFAMILY_CLASS(CTestWait3TM)

TM_RETURN CTestWait3TM::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch(action) {
    case TM_INITIALIZE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;

    case TM_EXECUTE:
        actionReturn = TM_HAS_RESULT;
        if (printExec) cerr << "Execute " << DelayName << endl;
        SetResult(Execute());
        break;

    case TM_EXECUTE_PHASE1:
        if (printExec) cerr << "Execute " << setw(20) << left << DelayName << " Phase 1 " << endl;
        ExecutePhase(1);
        break;

    case TM_EXECUTE_PHASE3:
        actionReturn = TM_HAS_VALUE_AND_RESULT;
        if (printExec) cerr << "Execute " << setw(20) << left << DelayName << " Phase 3 " << endl;
        SetResult(ExecutePhase(3));
        break;

    case TM_PARAMETER_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(ParamCheck());
        break;

    case TM_RTV_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    
    return actionReturn;
}

const EnumM<TM_RESULT> CTestWait3TM::Execute()
{
    TIME.Wait(P1Duration);
    TIME.QueueDelay(DelayName, P2Wait);
    TIME.Wait(DelayName);
    TIME.Wait(P3Duration);
    return EnumM<TM_RESULT>(TM_PASS);
}

const EnumM<TM_RESULT> CTestWait3TM::ExecutePhase(int phase)
{
    if (phase == 1) {
        TIME.Wait(P1Duration);
        TIME.QueueDelay(DelayName, P2Wait);
    }
    else if (phase == 3) {
        TIME.Wait(DelayName);
        TIME.Wait(P3Duration);
    }
    return EnumM<TM_RESULT>(TM_PASS);
}

CTestWait3TM::CTestWait3TM()
{
    SetNumPhases(3);

    AddInputParameter(DelayName,   "DelayName");
    AddInputParameter(P1Duration,  "P1Duration");
    AddInputParameter(P2Wait,      "P2Wait");
    AddInputParameter(P3Duration,  "P3Duration");
}


//-----------------------------------------------------------------------------
TMResultM CTestWait0TM(FloatS P0Duration, StringS Func)
{
    if (printExec) cerr << "Execute " << Func << endl;
    TIME.Wait(P0Duration);
    return EnumM<TM_RESULT>(TM_PASS);
}

//-----------------------------------------------------------------------------
TMResultM SetupPrint(BoolS Enable)
{
    printExec = Enable;
    return EnumM<TM_RESULT>(TM_PASS);
}


//-----------------------------------------------------------------------------
class MultiSiteTest : public TMFamily 
{
public:
    MultiSiteTest();
    MultiSiteTest(StringS name, IntS site)
            : TestName(name), FailSiteNum(site) {}
    virtual ~MultiSiteTest() {}

    TM_RETURN DoAction(TM_ACTION action);
    const EnumM<TM_RESULT> Execute()    { return TM_PASS; }
    const EnumM<TM_RESULT> ExecutePhase(int phase);
    const BoolM            ParamCheck() { return true; }

private:
    StringS TestName;
    IntS    FailSiteNum;
};

TMFAMILY_CLASS(MultiSiteTest)

TM_RETURN MultiSiteTest::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch(action) {
    case TM_INITIALIZE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;

    case TM_EXECUTE:
        actionReturn = TM_HAS_RESULT;
        SetResult(Execute());
        break;

    case TM_EXECUTE_PHASE1:
        ExecutePhase(1);
        break;

    case TM_EXECUTE_PHASE3:
        actionReturn = TM_HAS_VALUE_AND_RESULT;
        SetResult(ExecutePhase(3));
        break;

    case TM_PARAMETER_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(ParamCheck());
        break;

    case TM_RTV_CHANGE:
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    
    return actionReturn;
}

const EnumM<TM_RESULT> MultiSiteTest::ExecutePhase(int phase)
{
    int wid = 5;
    if (TestName[0] == 'C' && TestName[1] == 'o') {
        wid = 6;
        cerr << "         ";
    }
    cerr << TestName << " Phase " << setw(wid) << left << phase
         << ": ActiveSites = " << ActiveSites;

    EnumM<TM_RESULT> res(TM_PASS);
    if (phase == 3 && FailSiteNum > 0) {
        cerr << "  <Failed SITE_" << FailSiteNum << ">";
        switch (FailSiteNum) {
            case 1: res[SITE_1] = TM_FAIL; break;
            case 2: res[SITE_2] = TM_FAIL; break;
            case 3: res[SITE_3] = TM_FAIL; break;
            case 4: res[SITE_4] = TM_FAIL; break;
            default: break;
        }
    }
    else if (phase == 3 && FailSiteNum < 0) {
        cerr << "  <Failed All Sites>";
        res = TM_FAIL;
    }
    cerr << endl;

    return res;
}

MultiSiteTest::MultiSiteTest()
{
    SetNumPhases(3);

    AddInputParameter(TestName, "TestName");
    AddInputParameter(FailSiteNum, "FailSiteNum");
}


//-----------------------------------------------------------------------------
BoolS EntryExitFunc(StringS str)
{
    if (str[0] == 'C' && str[1] == 'o')
        cerr << "         ";
    cerr << setw(20) << left << str << ": ActiveSites = " << ActiveSites << endl;
    return true;
}
