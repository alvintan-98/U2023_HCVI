#include <Unison.h>
#include <TMFamily.h>

TMResultM Check_CHIP_ID()
{
    std::cout << "*** Check_CHIP_ID: " << ActiveSites << std::endl;

    TMResultM Result(TM_PASS);
  
    UnsignedM device_type_M(1);
    device_type_M[SITE_3] = 2;
    
    Parameter device_type_saved ("device_type_saved");
    device_type_saved.SetMeasureValue( device_type_M );

    return Result;
}

class SimpleTest : public TMFamily
{
public:
    SimpleTest();
    virtual TM_RETURN DoAction(TM_ACTION action);
};

TMFAMILY_CLASS(SimpleTest);

SimpleTest::SimpleTest()
{
}

TM_RETURN SimpleTest::DoAction(TM_ACTION action)
{
    TM_RETURN actionReturn = TM_NO_RETURN;

    switch (action)
    {
    case TM_INITIALIZE:
    {
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    case TM_EXECUTE: 
    {
        actionReturn = TM_HAS_RESULT;
        SetResult(TM_PASS);
        break;
    }
    case TM_PARAMETER_CHANGE:
    {
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    case TM_RTV_CHANGE:
    {
        actionReturn = TM_HAS_VALUE;
        SetValue(BoolM(true));
        break;
    }
    }

    return actionReturn;
}
