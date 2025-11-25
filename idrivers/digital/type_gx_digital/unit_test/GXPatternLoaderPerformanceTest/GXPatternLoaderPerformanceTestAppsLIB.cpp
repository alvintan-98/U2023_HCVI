#include <Unison.h>

using namespace std;

TMResultM SelectActiveAdapterBoard()
{
    TMResultM local_result = TM_PASS;
    std::cout << "OnLoadFlow executed!!!" << std::endl;

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    std::cout << "The default Adapter Board: " << ActiveAdapterName << endl;  

    char* NewAdapterObjectName = getenv("SET_ADAPTER_BOARD");
    
    if (NewAdapterObjectName != NULL) {
        Adapterboard AdapterObject = Adapterboard::Find(StringS(NewAdapterObjectName));
        if (AdapterObject.Valid()) {
            TestProg.SetActiveAdapterboard(AdapterObject);
            ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
            cout << "The Adapter Board Object is being set to: " << ActiveAdapterName << endl;
            cout << "The program load is successful!!!" << endl << endl;
        }
        else {
            local_result = TM_FAIL;
            cout << endl << "!!! WARNING !!!" << endl;
            cout << "The New Adapter Board Object name \"" << NewAdapterObjectName << "\" is not valid or does not exist!!!" << endl;
            cout << "The program load is not successful." << endl << endl;
            cout << "The problem must be resolved before continuing!!!" << endl << endl;
        }
    }
    else {
            cout << endl << "Using default Adapter Board: " << ActiveAdapterName << endl;
    }
    
    return(local_result);
}

