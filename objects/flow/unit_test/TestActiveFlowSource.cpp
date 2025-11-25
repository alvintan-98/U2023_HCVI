#include <Unison.h>

using namespace std;

TMResultM PrintTestName()

{
    StringS TestName = RunTime.GetActiveTest().GetName()+"."+RunTime.GetActiveTestBlockName();
    std::cout << "Executed " << TestName << std::endl;

    // if MyFlow is the active flow, then change to MyOtherFlow
    // this is to test that when the flow is changed during the OnLoad flow, the
    // OnLoad flow of the new active flow is also then run
    Flow flow = TestProg.GetActiveFlow();
    if (flow.GetName() == "MyFlow") {
      cout << "PrintTestName is changing the active flow to MyOtherFlow " << endl;
      TestProg.SetActiveFlow("MyOtherFlow");
    }

    return TM_PASS;
}


extern int whichFlow;
void ChooseFromFlowList()
{
    StringS1D flows(2);
    flows[0] = "MyFlow";
    flows[1] = "MyOtherFlow";
    
    /*
    IntS which_flow = -1;
    
    while (which_flow < 0 || which_flow > flows.GetSize()) {
            cout << "This program has " << flows.GetSize() << " flows defined." << endl;
            for (IntS x = 0; x < flows.GetSize(); ++x) {
                cout << x << ": " << flows[x] << endl;
            }
            cout << "Enter your desired flow: " << endl;
    
        IO.Scan(IO.Stdin, "%d",which_flow);
    }

    cout << "You chose flow number " << which_flow << ".  Setting it active..." << endl;
    
    TestProg.SetActiveFlow(flows[which_flow]);
    */


    cout << "ChooseFromFlowList is changing the active flow to: " << flows[whichFlow] << endl;
    TestProg.SetActiveFlow(flows[whichFlow]);
}

