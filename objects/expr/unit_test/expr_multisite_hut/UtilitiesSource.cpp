#include <Unison.h>
#include <string.h>

using namespace std;

StringS GetTestHeadType()
{
    return(SYS.GetTestHeadType());
}

TMResultM ValidateTestHeadType(StringS &TestHeadTypeFound)
{
    TMResultM local_result = TM_PASS;
    TestHeadTypeFound = GetTestHeadType();
    if (strcmp(TestHeadTypeFound, "DMD") != 0 && strcmp(TestHeadTypeFound, "DMDx") !=0) {
        local_result = TM_FAIL;
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "Based upon the Test Head Type found: " << TestHeadTypeFound << endl;
        cout << "The program is not supported on this Test Head Type." << endl;
        cout << "The program load is not successful." << endl << endl;
        cout << "The problem must be resolved before continuing!!!" << endl << endl;
    }
    
    return(local_result);
}

TMResultM SelectActiveAdapterBoard(StringS &TestHeadTypeFound)
{
    TMResultM local_result = TM_PASS;
    
    local_result = ValidateTestHeadType(TestHeadTypeFound);
    
    if (local_result == TM_PASS) {
        cout << endl << "The Test Head Type is determined to be: " << TestHeadTypeFound << endl;
        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        if (TestHeadTypeFound.Length() > 0) {
            StringS NewAdapterObjectName = "";
            if (strcmp(TestHeadTypeFound, "DMD") == 0) {
                NewAdapterObjectName = "PPMU_Multiboard_DPIN96_JIG_27Site_Slot_0_1_2_3_4_5_6_7_8_9_10_11_12_13_14_15_16_17_18_19_20_21_22_23_24_25_26";
            }
            else if (strcmp(TestHeadTypeFound, "DMDx") == 0) {
                NewAdapterObjectName = "PPMU_Multiboard_DPIN96_JIG_40Site_Slot_0_1_2_3_4_5_6_7_8_9_10_11_12_13_14_15_16_17_18_19_20_21_22_23_24_25_26_27_28_29_30_31_32_33_34_35_36_37_38_39";
            }
            Adapterboard AdapterObject = Adapterboard::Find(NewAdapterObjectName);
            if (AdapterObject.Valid()) {
                TestProg.SetActiveAdapterboard(AdapterObject);
                ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
                cout << "The Active Adapter Board Object is being set to: " << ActiveAdapterName << endl;
                cout << "The program load is successful!!!" << endl << endl;
            }
            else {
                local_result = TM_FAIL;
                cout << endl << "!!! WARNING !!!" << endl;
                cout << "Based upon the Test Head Type found: " << TestHeadTypeFound << endl;
                cout << "The Active Adapter Board Object name \"" << ActiveAdapterName << "\" is not valid or does not exist!!!" << endl;
                cout << "The program load is not successful." << endl << endl;
                cout << "The problem must be resolved before continuing!!!" << endl << endl;
            }
        }
        else
            local_result = TM_FAIL;
    }
    
    return(local_result);
}
