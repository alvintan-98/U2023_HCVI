#include <Unison.h>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;
#include <unistd.h>
#include "/vobs/objects/include/dev/SureTestFamily.h"
#include "SureTestDebug.h"


TMResultM DeviceSetupFunctionCall(StringS param)
{
    // cout << __PRETTY_FUNCTION__ << " " << param << endl;
    GetSureTestDebugCache()["DeviceSetupFunctionCall"] = param;
    return TM_PASS;
}

TMResultM MyFunctionCall(FloatM param)
{
    // cout << __PRETTY_FUNCTION__ << " " << param << endl;
    GetSureTestDebugCache()["MyFunctionCallParam"] = param;
    return (param < 1) ? TM_PASS : TM_FAIL;
}


class MyTMExecMethod : public UTL::SureTestFamily
{
public:
    MyTMExecMethod()  {
        AddInputParameter(floatParam, "floatParam");
        AddInputParameter(limitStructParam, "limitStructParam");
        AddOutputParameter(floatOutputParam, "floatOutputParam");
        AddOutputParameter(outputParam, "outputParam");
    }
    virtual ~MyTMExecMethod() {}

    virtual TM_RETURN Execute(const BoolS& isShmoo)
    {
        // cout << __PRETTY_FUNCTION__ << endl;
        int numRows = GetRowCount();
        for (int i = 0; i < numRows; ++i)
        {
            ExecuteRow(i, isShmoo);
            Breakpoint(i);
        }
        return UTL::TM_HAS_VALUE_AND_RESULT;    
    }
    virtual TM_RETURN ExecuteRow(const IntS& rowIndex, const BoolS& IsShmoo) override
    {
        GetSureTestDebugCache()["rowIndex"] = rowIndex;
        GetSureTestDebugCache()["IsShmoo"] = IsShmoo;

        // cout << __PRETTY_FUNCTION__ << " row:" << rowIndex << " float param: " << floatParam[rowIndex] <<  endl;
            floatOutputParam[rowIndex] = floatParam[rowIndex];
            SetRowValue(rowIndex, floatParam[rowIndex]);
            SetRowResult(rowIndex, (floatParam[rowIndex] < 1) ? TM_PASS : TM_FAIL);
            switch(rowIndex)
            {
            case 0: outputParam[rowIndex] = PinM("P000"); break;
            case 1: outputParam[rowIndex] = FloatM(2);  break;
            case 2: outputParam[rowIndex] = BoolM(true);  break;
            case 3: outputParam[rowIndex] = IntM(10);  break;
            case 4: outputParam[rowIndex] = StringM("test");  break;
            case 5: outputParam[rowIndex] = TMResultM(TM_FAIL);  break;
            case 6: outputParam[rowIndex] = UnsignedM(1.0);  break;
            case 7: outputParam[rowIndex] = IntS1D(10, -1);  break;
            case 8: outputParam[rowIndex] = UnsignedS1D(10, 1);  break;
            case 9: outputParam[rowIndex] = FloatM1D(10, 1.0);  break;
            case 10: outputParam[rowIndex] = BoolS1D(10, false);  break;
            }
            return UTL::TM_NO_RETURN;
    }
    virtual StringS DisplayValue(const IntS& rowIndex, const StringS& parameter) const override
    { 
        StringS rval;
        if (parameter == "floatParam")
            rval = __FUNCTION__;
        return rval; 
    }
    virtual BoolM ParamCheck() override
    { 
        cout << __PRETTY_FUNCTION__ << " " << GetRowCount() << endl;
        return BoolM(true); 
    }
    virtual BoolM Initialize() override
    { 
        cout << __PRETTY_FUNCTION__ << " " << GetRowCount() << endl;
        return BoolM(true); 
    }
    virtual void Debug(const IntS& rowIndex, const BoolS& executeRow) override
    {
        if (executeRow)
            ExecuteRow(rowIndex, false);
        GetSureTestDebugCache()["rowIndex"] = rowIndex;
        GetSureTestDebugCache()["executeRow"] = executeRow;
        GetSureTestDebugCache()["floatParam"] = floatParam[rowIndex];
        GetSureTestDebugCache()["floatOutputParam"] = floatOutputParam[rowIndex];
    }


    UTL::ArrayOfFloatM floatParam;
    UTL::ArrayOfFloatM floatOutputParam;
    UTL::ArrayOfBasicVar outputParam;
    UTL::ArrayOfObjectS limitStructParam;
};

SURETEST_CLASS(MyTMExecMethod);
