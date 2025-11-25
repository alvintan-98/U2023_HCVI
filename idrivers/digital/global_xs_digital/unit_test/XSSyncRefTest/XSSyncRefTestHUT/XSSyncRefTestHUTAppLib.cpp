#include <Unison.h>

//------------------------------------------------------------------------------
class EntryExitMsg
{
public:
    EntryExitMsg(const std::string &method) : _method(method)
    {
        std::cout << "------------------------------" << std::endl;
        std::cout << "Entering AppLib " << _method << std::endl;
    }

    ~EntryExitMsg()
    {
        std::cout << "Exiting  AppLib " << _method << std::endl;
        std::cout << "------------------------------" << std::endl;
    }

private:
    std::string _method;
};

//------------------------------------------------------------------------------
BoolS CheckValidAdapterboard(Adapterboard board)
{
    if (board.Valid())
        return (true);
    else {
        StringS errmsg;
        StringS boardstring = board.GetName();
        IO.Print(errmsg,"Adapterboard %s not valid.",boardstring);
        ERR.ReportError(ERR_INVALID_PARAMETER,errmsg,UTL_VOID,NO_SITES,UTL_VOID);
        return(false);
    }
}

//------------------------------------------------------------------------------
TMResultM InitializeAdapterBoard()
{
    EntryExitMsg msg("InitializeAdapterBoard");

    static bool DBDone = false;
    static int dig_slots[] = { 13, 14, 15, 16, 18, 19, 20, 21, 45, 46, 47, 48, 50, 51, 52, 53,
                               77, 78, 79, 80, 82, 83, 84, 85, 109, 110, 111, 112, 114, 115, 116, 117 };

    if (DBDone == false) {
        BoolS slot_valid;
        StringS DB = "Site1_____";
        for (int ii = 0; ii < sizeof(dig_slots)/sizeof(dig_slots[0]); ii++) {
            BoardInfoStruct bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, dig_slots[ii], slot_valid);
            if (slot_valid == true) {
                if      (bd.PartName == "TH_PECFX")  { DB[6] = '1'; }
                else if (bd.PartName == "TH_PECFX2") { DB[7] = '2'; }
                else if (bd.PartName == "TH_PECHV")  { DB[8] = 'V'; }
                else if (bd.PartName == "TH_PECHS")  { DB[9] = 'S'; }
            }
        }
        Adapterboard AB(DB);
        if (CheckValidAdapterboard(AB)) {
            TestProg.SetActiveAdapterboard(AB);
            std::cout << "  Setting Adapterboard to " << DB << std::endl;
            DBDone = true;
            return TM_PASS;
        }
    }
    return TM_FAIL;
}

//------------------------------------------------------------------------------
IntS SetInitialFlow_2()
{
    EntryExitMsg msg("SetInitialFlow_2");

    std::cout << "  Entry: TestProg.GetActiveFlow().GetName() = " << TestProg.GetActiveFlow().GetName() << std::endl;
    TestProg.SetActiveFlow("InitialFlow_2");
    std::cout << "  Exit:  TestProg.GetActiveFlow().GetName() = " << TestProg.GetActiveFlow().GetName() << std::endl;
    return 0;
}

//------------------------------------------------------------------------------
IntS SetSyncBusFlow()
{
    EntryExitMsg msg("SetSyncBusFlow");

    std::cout << "  Entry: TestProg.GetActiveFlow().GetName() = " << TestProg.GetActiveFlow().GetName() << std::endl;
    TestProg.SetActiveFlow("SyncBusFlow");
    std::cout << "  Exit:  TestProg.GetActiveFlow().GetName() = " << TestProg.GetActiveFlow().GetName() << std::endl;

    return 0;
}

