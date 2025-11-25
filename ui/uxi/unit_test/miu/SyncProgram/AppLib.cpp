#include <Unison.h>
#include <unistd.h>

using namespace std;

void SetAdapterBoard(const StringS board)
{
    Adapterboard AdapterObject = Adapterboard::Find(board);
    if (AdapterObject.Valid()) {
        TestProg.SetActiveAdapterboard(AdapterObject);
    }

    INSTANCE.SetTimeout(4.0);

    // Put an OwnershipContext call in the OnLoad flow
    OwnershipContext myContext(OwnershipResourceSDUPower);
}

void SerialExecution()
{
    INSTANCE.SetTimeout(4.0);
    string inst("Instance ");
    inst += to_string((int)SYS.GetInstanceNumber());
    cout << inst << " executing " << __FUNCTION__ << endl;

    INSTANCE.BeginSerialization("Serialization");
    {
        cout << "Serialization code on " << inst << endl;
        usleep(10000);
    }
    INSTANCE.EndSerialization("Serialization");
    
    cout << "Post Serialization on " << inst << endl;
}

void SerialExecutionWithMap(const StringS &serialMap)
{
    INSTANCE.SetTimeout(4.0);
    string inst("Instance ");
    inst += to_string((int)SYS.GetInstanceNumber());
    cout << inst << " executing " << __FUNCTION__ << " with SerialMap " << (const char*)serialMap << endl;

    INSTANCE.BeginSerialization("Serialization", serialMap);
    {
        cout << "Serialization (" << (const char*)serialMap << ") code on " << inst << endl;
        cout << "Begin MapIter loop (should be data below)..." << endl;
        SerMapIter MapIter((const char*)serialMap);
        if (RunTime.GetCurrentExecutionMode() == NORMAL_EXECUTION)
        {
            for (MapIter.Begin(); !MapIter.End(); ++MapIter) 
            {
                cout << "    ActiveSites for Serialization code on " << inst << " " << (const char*)serialMap << "(" 
                    << *MapIter << ") = [";
                int i = -1;
                for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
                    cout << (++i ? ", " : "") << (int)(*si);
                cout << "]" << endl;
            }
        }
        else
        {
            cout << "    ActiveSites may vary in ILQA mode as site chosen at random." << endl;
        }
        cout << "End MapIter loop..." << endl;
        usleep(10000);
    }
    INSTANCE.EndSerialization("Serialization");
    
    cout << "Post Serialization(" << (const char*)serialMap << ") on " << inst << endl;
}
void SingleExecution()
{
    INSTANCE.SetTimeout(4.0);
    string inst("Instance ");
    inst += to_string((int)SYS.GetInstanceNumber());
    cout << inst << " executing " << __FUNCTION__ << endl;
    
    if (INSTANCE.BeginSingleExecution("SingleExecution"))
    {
        cout << "Executing INSTANCE SingleExecution code on " << inst << endl;
        usleep(20000);
        INSTANCE.EndSingleExecution("SingleExecution");
    }
    cout << "Post SingleExecution on " << inst << endl;
}
void Align(const StringS& pointName, const IntS& sleepTime)
{
    INSTANCE.SetTimeout(4.0);
    string inst("Instance ");
    inst += to_string((int)SYS.GetInstanceNumber());
    cout << inst << " executing " << __FUNCTION__ << " with pointName " << pointName << endl;
    cout << "ILQA is" << (RunTime.GetCurrentExecutionMode() == NORMAL_EXECUTION ? " NOT " : " ") << "running" << endl;
    if (inst == "Instance 0")
    {
        cout << inst << " sleeping for " << sleepTime << endl;
        sleep((int)sleepTime);
    }
    cout << "Executing INSTANCE.Align on " << inst << endl;
    
    INSTANCE.Align(pointName);
    
    cout << "Done Aligning " << inst << endl;
    if (inst == "Instance 2")
    {
        cout << inst << " sleeping for 500ms to get out of alignment" << endl;
        usleep(500000);
    }
    if (inst == "Instance 3")
    {
        cout << inst << " sleeping for 100ms to get out of alignment" << endl;
        usleep(100000);
    }
}
void Context(const IntS& sleepTime)
{
    INSTANCE.SetTimeout(4.0);
    string inst("Instance ");
    inst += to_string((int)SYS.GetInstanceNumber());
    // make sure instance 0 gets the OwnershipContext first
    if (inst != "Instance 0")
        sleep(1);

    cout << "Requesting OwnershipContext on " << inst << endl;
    {    
        OwnershipContext myContext(OwnershipResourceSDUPower);
        cout << "Got OwnershipContext on " << inst << " sleeping for " << sleepTime << endl;
        sleep((int)sleepTime);
        cout << "Releasing OwnershipContext on " << inst << endl;
    }
    cout << "Released OwnershipContext on " << inst << endl;
}
BoolS ShouldInstanceContinue()
{
    return (SYS.GetInstanceNumber() != 1);
}
BoolS IsInstanceTwo()
{
    return (SYS.GetInstanceNumber() == 2);
}
void Delay(FloatS delay)
{
    string inst("Instance ");
    inst += to_string((int)SYS.GetInstanceNumber());
    cout << inst << " executing " << __FUNCTION__ << " with delay of " << delay << endl;
    TIME.Wait(delay);
}

