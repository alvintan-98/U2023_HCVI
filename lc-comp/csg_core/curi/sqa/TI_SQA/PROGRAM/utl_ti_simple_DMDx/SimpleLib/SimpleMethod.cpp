#include <Unison.h>
#include <TMFamily.h>

using namespace std;

    class SimpleMethod : public TMFamily
    {
     public:
        SimpleMethod();
    
        TM_RETURN DoAction(TM_ACTION action);
    
        TM_RETURN Execute();
        BoolM     __ParamCheck();
    
     private:
        PinML     TestPins;
        FloatS    FS_In;
        FloatS1D  FS1D_In;
        FloatM    FM_In;
        FloatM1D  FM1D_In;
    };
    
    TMFAMILY_CLASS(SimpleMethod)
    
    TM_RETURN SimpleMethod::Execute()
    {
        static TMResultM test_result = TM_PASS;

        cout << "Method" << endl;
        cout << "FS_In   Type:" << FS_In.GetType() << "  Config:" << FS_In.GetConfig() << endl;
        cout << "FS1D_In Type:" << FS1D_In.GetType() << "  Config:" << FS1D_In.GetConfig() << endl;
        cout << "FM_In   Type:" << FM_In.GetType() << "  Config:" << FM_In.GetConfig() << endl;
        cout << "FM1D_In Type:" << FM1D_In.GetType() << "  Config:" << FM1D_In.GetConfig() << endl;
        SetResult(test_result);
        return TM_HAS_RESULT;
    }
    
    BoolM SimpleMethod::__ParamCheck()
    {
        return true;
    }
     
    SimpleMethod::SimpleMethod()
    {
        AddInputParameter( TestPins, "TestPins", "");
        AddInputParameter( FS_In, "FS_In", "");
        AddInputParameter( FS1D_In, "FS1D_In", "");
        AddInputParameter( FM_In, "FM_In", "");
        AddInputParameter( FM1D_In, "FM1D_In", "");
    }
    
    TM_RETURN SimpleMethod::DoAction(TM_ACTION action)
    {
        switch (action) {
            case TM_EXECUTE:          { return Execute(); }
            case TM_PARAMETER_CHANGE: { SetValue(__ParamCheck()); 
    	                                return TM_HAS_VALUE; 
                                      }
            case TM_RTV_CHANGE:       { SetValue(BoolM(true)); 
                                        return TM_HAS_VALUE; 
                                      }
            case TM_INITIALIZE:       { SetValue(BoolM(true)); 
                                        return TM_HAS_VALUE; 
                                      }
            default:                  { SetValue(BoolM(false)); 
    	                                return TM_HAS_VALUE; 
                                      }
        }
    }
