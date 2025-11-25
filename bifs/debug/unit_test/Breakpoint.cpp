#include <Unison.h>		// global definitions 
#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>
#include "cosmlib/numeric/Random.h"
#include <EVO_CTest.hxx>
#include <UTL_UTest.h>

using namespace std;

#if defined NEVER
// Breakpoints aren't really meant to exist outside of shared memory, this macro
// hacks them into place.
#define LOCAL_NEW_UTL_BreakpointSet(NAME) \
    ShmP<UTL_BreakpointSet> _shm_##NAME ; \
    _shm_##NAME .malloc( sizeof(UTL_BreakpointSet), BASE_SHMINFO ); \
    UTL_BreakpointSet & NAME = *( _shm_##NAME .dref() ); \
    new(& NAME ) UTL_BreakpointSet

#define LOCAL_DEL_UTL_BreakpointSet(NAME) \
    delete & NAME ; \
    _shm_##NAME .SetNull()

#endif

extern int ev_i_am_utlrt;
extern const char *BreakpointOnFailStr;

UTL_BreakpointList::const_iterator FindInBreakpointList( string name, const UTL_BreakpointList &bp_list ) {
    UTL_BreakpointList::const_iterator iter( bp_list.begin() );

    for( ; iter != bp_list.end(); iter++ ) {
        if( iter->name == name ) {
            return iter;
        }
    }
    return iter;
}

static void DebugDumpBreakpointList (FILE* file, unsigned int indent, UTL_BreakpointList &bplist)
{
    int num_bp;
    num_bp = bplist.size();
    fprintf(file, "%sNumber of breakpoints in list = %d\n", ev_Indent(indent), num_bp);
    if (num_bp > 0)
    {
        fprintf(file, "\n%s%-30s %-10s %-10s\n", ev_Indent(indent), "Breakpoint", "Used", "Selected");
        for(UTL_BreakpointList::iterator iter = bplist.begin(); iter != bplist.end(); iter++)
        {
            fprintf( file, "%s%-30s %-10d %-10d\n", ev_Indent(indent), iter->GetFullName().c_str(), iter->IsUsed(), iter->IsSelected());  //SPR151590 Lidia 06.02.2014
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//                       Read file into char buffer
//      arguments:
// filename - file path and name (input argument)
// buffer   - char buffer pointer, this buffer is created by operator: "buffer = new char [filesize];"
//            and must be removed by operator "delete [] buffer;" (output argument)
// filesize - file and buffer size in bytes (output argument)
//
//		returs: If the operation succeeds the return value is true.
//              Otherwise, it returns false. In this case, the buffer is not created and the size of the file is of uncertain value.
//
// Note: Error reporst are displayed on the output stream cout
////////////////////////////////////////////////////////////////////////////////

static bool ReadFile(const char *filename, char *&buffer, unsigned &filesize)
{
    FILE *fp;
    int result;
    bool retval = false;

    fp = fopen(filename, "rb");
    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_END);
        filesize = ftell (fp);
        rewind(fp);
        buffer = new char [filesize];
        if (filesize > 0)
        {
            result = fread(buffer,1,filesize,fp);
            if (result = filesize)
            	retval = true;
            else
            {
                delete [] buffer;
                cout << "File " << filename << " reading error.\n";
            }
        }
    	fclose(fp);
    }
    else
        cout << "File " << filename << " don't exist or isn't possible to open.\n";
    return retval;
}


TEST(UTL_DynamicBitset)
{
    UTL_DynamicBitset b1;
    UTL_DynamicBitset b2;
    UTL_DynamicBitset b3;
    UTL_DynamicBitset b4;
    UTL_DynamicBitset b5;
    UTL_DynamicBitset b6;

    // Check for off by one errors when testing/sizing internal arrays
    CHECK( b1.IsAnySet() == false );
    CHECK( b1.IsSet( 0 ) == false );
    CHECK( b1.IsAnySet() == false );
    
    // Setup b1
    b1.Set( 1 );
    b1.Set( 7 );
    b1.Set( 52 );

    CHECK( b1.IsSet( 1 ) == true );
    CHECK( b1.IsSet( 7 ) == true );
    CHECK( b1.IsSet( 52 ) == true );
    CHECK( b1.IsSet( 6 ) == false );
    CHECK( b1.IsSet( 8 ) == false );
    CHECK( b1.IsSet( 0 ) == false );
    CHECK( b1.NumBitsSet() == 3 );

    // Setup b2
    b2.Set( 1 );
    b2.Set( 6 );
    b2.Set( 8 );

    CHECK( b2.IsSet( 1 ) == true );
    CHECK( b2.IsSet( 6 ) == true );
    CHECK( b2.IsSet( 8 ) == true );
    CHECK( b2.IsSet( 7 ) == false );
    CHECK( b2.IsSet( 52 ) == false );
    CHECK( b2.IsSet( 0 ) == false );
    CHECK( b2.NumBitsSet() == 3 );

    // Setup b3
    CHECK( b3.IsSet( 52 ) == false );
    b3 = b1;
    CHECK( b1 == b3 );
    CHECK( b3.IsSet( 52 ) == true );
    CHECK( b3.IsSet( 19 ) == false );
    b3.Set( 19, true );
    CHECK( b1 != b3 );
    CHECK( b3.IsSet( 19 ) == true );
    CHECK( b1.NumBitsSet() == 3 );
    CHECK( b3.NumBitsSet() == 4 );

    // Setup b4
    CHECK( b4 != b3 );
    b4 = b3;
    CHECK( b4 == b3 );
    b4 |= b2;
    CHECK( b4.IsSet( 1 ) == true );
    CHECK( b4.IsSet( 6 ) == true );
    CHECK( b4.IsSet( 7 ) == true );
    CHECK( b4.IsSet( 8 ) == true );
    CHECK( b4.IsSet( 19 ) == true );
    CHECK( b4.IsSet( 52 ) == true );
    CHECK( b4.NumBitsSet() == 6 );

    // Set b3 back false
    b3.Set( 19, false );
    CHECK( b3.IsSet( 19 ) == false );
    CHECK( b4.IsSet( 19 ) == true );
    CHECK( b3.NumBitsSet() == 3 );
    CHECK( b4.NumBitsSet() == 6 );

    // Check Clear
    b3.Clear( 52 );
    b4.Set( 64 );
    CHECK( b4 != b3 );
    b3 |= b4;
    CHECK( b3 == b4 );
    b3.Clear();
    CHECK_EQUAL( false, b3.IsAnySet() );

    // Check for proper handling of sparse bitsets
    CHECK_EQUAL( false, b6.IsAnySet() );
    b5.Set( 127, true );
    b5.Set( 279, true );
    CHECK_EQUAL( 2, b5.NumBitsSet() );
    CHECK_EQUAL( 287, b5.MaxBit() );
    b6 |= b5; // () |= (b127|b279) [ (b127|b279) ]
    CHECK( b5 == b6 );
    CHECK_EQUAL( true, b6.IsAnySet() );
    b6.Set( 279, false );
    b6.Set( 130, true );
    CHECK_EQUAL( 2, b6.NumBitsSet() );
    b6 &= b5; // (b127|b130) &= (b127|b279)  [ (b127) ]
    CHECK_EQUAL( 1, b6.NumBitsSet() );
    CHECK_EQUAL( true, b6.IsAnySet() );
    b6 &= b1; // (b127) &= (b1|b7|b58) [ () ]
    CHECK_EQUAL( 0, b6.NumBitsSet() );
    CHECK_EQUAL( false, b6.IsAnySet() );
}


TEST(UTL_BreakpointListEntry)
{
    const char *Name1 = "Breakpoint1";
    const char *Name2 = "Breakpoint2";
    const char *TestgroupName = "Test group 1";
    const char *BlockName = "Block 1";
    const char *CTestName = "Test program";

    // Test UTL_BreakpointFlags
    UTL_BreakpointFlags Flags1, Flags2;

    CHECK_EQUAL(false, Flags1.selected);
    CHECK_EQUAL(false, Flags1.used);
    Flags1.selected = true;
    Flags1.used = true;
    Flags2.used = true;

    // Test UTL_BreakpointListEntry constructors
    UTL_BreakpointListEntry bple1;
    UTL_BreakpointListEntry bple2(Name1, TestgroupName, BlockName, Flags1);
    UTL_BreakpointListEntry bple3(Name2, CTestName, Flags2);
    UTL_BreakpointListEntry bple4(bple2);
    UTL_BreakpointListEntry bple5(bple3);

    CHECK_EQUAL("", bple1.name.c_str());
    CHECK_EQUAL("", bple1.testgroup_name.c_str());
    CHECK_EQUAL("", bple1.block_name.c_str());
    CHECK_EQUAL("", bple1.ctest_name.c_str());
    CHECK_EQUAL(false, bple1.flags.selected);
    CHECK_EQUAL(false, bple1.flags.used);

    CHECK_EQUAL(Name1, bple2.name.c_str());
    CHECK_EQUAL(TestgroupName, bple2.testgroup_name.c_str());
    CHECK_EQUAL(BlockName, bple2.block_name.c_str());
    CHECK_EQUAL("", bple2.ctest_name.c_str());
    CHECK_EQUAL(true, bple2.flags.selected);
    CHECK_EQUAL(true, bple2.flags.used);

    CHECK_EQUAL(Name2, bple3.name.c_str());
    CHECK_EQUAL("", bple3.testgroup_name.c_str());
    CHECK_EQUAL("", bple3.block_name.c_str());
    CHECK_EQUAL(CTestName, bple3.ctest_name.c_str());
    CHECK_EQUAL(false, bple3.flags.selected);
    CHECK_EQUAL(true, bple3.flags.used);

    CHECK_EQUAL(Name1, bple4.name.c_str());
    CHECK_EQUAL(TestgroupName, bple4.testgroup_name.c_str());
    CHECK_EQUAL(BlockName, bple4.block_name.c_str());
    CHECK_EQUAL("", bple4.ctest_name.c_str());
    CHECK_EQUAL(true, bple4.flags.selected);
    CHECK_EQUAL(true, bple4.flags.used);

    CHECK_EQUAL(Name2, bple5.name.c_str());
    CHECK_EQUAL("", bple5.testgroup_name.c_str());
    CHECK_EQUAL("", bple5.block_name.c_str());
    CHECK_EQUAL(CTestName, bple5.ctest_name.c_str());
    CHECK_EQUAL(false, bple5.flags.selected);
    CHECK_EQUAL(true, bple5.flags.used);

    // Test UTL_BreakpointListEntry other functions
    CHECK_EQUAL("", bple1.GetName());
    CHECK_EQUAL(Name2, bple3.GetName());

    CHECK_EQUAL("", bple1.GetFullName());
    CHECK_EQUAL("Test group 1.Block 1.Breakpoint1", bple2.GetFullName());
    CHECK_EQUAL("Test program.Breakpoint2", bple3.GetFullName());

    CHECK_EQUAL(false, bple1.IsSelected());
    CHECK_EQUAL(true, bple2.IsSelected());

    CHECK_EQUAL(false, bple1.IsUsed());
    CHECK_EQUAL(true, bple3.IsUsed());

    CHECK_EQUAL(true, bple2.SetSelected(false));
    CHECK_EQUAL(false, bple2.IsSelected());
    CHECK_EQUAL(true, bple3.SetSelected(true));
    CHECK_EQUAL(true, bple3.IsSelected());
}


TEST(UTL_BreakpointSet_UTL_BreakpointCore)
{
    EVO_CTest *ctest = new(BASE_SHMINFO) EVO_CTest("NewCTest");
    UTL_UTest *utest = new(BASE_SHMINFO) UTL_UTest("NewUTest");
    UTL_BreakpointParentType parent_type;
    UTL_BreakpointList::iterator iter;
    const char *file_bp = "../testfiles/All_Breakpoints.txt";
    const char *file_bpn = "All_Breakpoints.txt";
    const char *file_bps = "../testfiles/Breakpoints_Set.txt";
    const char *file_bpsn = "Breakpoints_Set.txt";
    const char *file_bpl = "../testfiles/Breakpoints_List.txt";
    const char *file_bpln = "Breakpoints_List.txt";
    FILE *fp;
    int num_names;
    unsigned fsize1, fsize2;
    char *buf1, *buf2;
    bool result1, result2;

    // Test UTL_BreakpointSet constructors
	UTL_BreakpointSet *bps0 = EV_CURTP->GetBreakpoints();
    UTL_BreakpointSet* bps1 = new (BASE_SHMINFO) UTL_BreakpointSet();
    UTL_BreakpointSet* bps2 = new (BASE_SHMINFO) UTL_BreakpointSet(ctest);
    UTL_BreakpointSet* bps3 = new (BASE_SHMINFO) UTL_BreakpointSet(utest);
    UTL_BreakpointSet* bps4 = new (BASE_SHMINFO) UTL_BreakpointSet(*bps3);

    CHECK(bps1->GetParentType() == UTL_BPT_None);
    CHECK(bps2->GetParentType() == UTL_BPT_CTest);
    CHECK(bps3->GetParentType() == UTL_BPT_Test);
    CHECK(bps4->GetParentType() == UTL_BPT_Test);
    CHECK(bps1->IsAnySelected() == false);
    CHECK(bps2->IsAnySelected() == false);
    CHECK(bps3->IsAnySelected() == false);
    CHECK(bps4->IsAnySelected() == false);
    CHECK(bps1->IsAnyUsed() == false);
    CHECK(bps2->IsAnyUsed() == false);
    CHECK(bps3->IsAnyUsed() == false);
    CHECK(bps4->IsAnyUsed() == false);

    // Test the assignment operator of UTL_BreakpointSet
    *bps4 = *bps2;
    CHECK(bps4->GetParentType() == UTL_BPT_CTest);
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps4));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4));
    num_names = EV_CURTP->GetBreakpointCore()->GetNumNames();
    bps1->Select("BP 1");
    *bps4 = *bps1;
    CHECK(bps4->GetParentType() == UTL_BPT_None);
    CHECK_EQUAL(true, bps4->IsSelected("BP 1"));
    CHECK_EQUAL(true, bps4->IsUsed("BP 1"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps4));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4));
    *bps4 = *bps1;

    // Test the destructor of UTL_BreakpointSet
    delete bps4;
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps4));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4));

    // Test UTL_BreakpointSet::GetCTestName()
    bps4 = new (BASE_SHMINFO)UTL_BreakpointSet((EVO_CTest *)NULL);
    CHECK(bps4->GetParentType() == UTL_BPT_CTest);
    CHECK_EQUAL("", bps1->GetCTestName().c_str());
    CHECK_EQUAL("", bps4->GetCTestName().c_str());
    CHECK_EQUAL("NONAME", bps2->GetCTestName().c_str());
    delete bps4;

    // Test UTL_BreakpointSet::GetTestGroupName()
    bps4 = new (BASE_SHMINFO)UTL_BreakpointSet((UTL_UTest *)NULL);
    CHECK(bps4->GetParentType() == UTL_BPT_Test);
    CHECK_EQUAL("", bps1->GetTestGroupName().c_str());
    CHECK_EQUAL("", bps4->GetTestGroupName().c_str());
    CHECK_EQUAL("NONAME", bps3->GetTestGroupName().c_str());
    delete bps4;

    // Test UTL_BreakpointSet constructor for UUT_Block
    bps4 = new (BASE_SHMINFO)UTL_BreakpointSet(utest, NULL);
    CHECK(bps4->GetParentType() == UTL_BPT_TestBlock);
    CHECK(bps4->IsAnySelected() == false);
    CHECK(bps4->IsAnyUsed() == false);

    // Test UTL_BreakpointSet::GetBlockName()
    CHECK_EQUAL("", bps1->GetBlockName().c_str());
    CHECK_EQUAL("", bps4->GetBlockName().c_str());

    // Test UTL_BreakpointSet::GetFullParentName()
    CHECK_EQUAL("", bps1->GetFullParentName().c_str());
    CHECK_EQUAL("NONAME", bps2->GetFullParentName().c_str());
    CHECK_EQUAL("NONAME", bps3->GetFullParentName().c_str());
    CHECK_EQUAL("NONAME.", bps4->GetFullParentName().c_str());

    // Test UTL_BreakpointCore methods: GetNumNames(), GetNamesId(...), HasName(...) and UTL_BreakpointSet::Select(...)
    CHECK_EQUAL(num_names + 1, EV_CURTP->GetBreakpointCore()->GetNumNames());
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->HasName("BP 1"));
    bps1->Select("BP 1");
    CHECK_EQUAL(num_names + 1, EV_CURTP->GetBreakpointCore()->GetNumNames());
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->HasName("BP 2"));
    ev_i_am_utlrt = 0;
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->HasName("BP 2"));
    bps2->Select("BP 2");
    CHECK_EQUAL(num_names + 2, EV_CURTP->GetBreakpointCore()->GetNumNames());
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->HasName("BP 2"));
    bps3->Select("BP 3");
    CHECK_EQUAL(num_names + 3, EV_CURTP->GetBreakpointCore()->GetNumNames());
    ev_i_am_utlrt = 1;
    CHECK_EQUAL(true, bps3->IsSelected("BP 3"));
    CHECK_EQUAL(true, bps3->IsUsed("BP 3"));
    bps3->Select("BP 3");
    CHECK_EQUAL(num_names + 3, EV_CURTP->GetBreakpointCore()->GetNumNames());
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->HasName("BP 3"));

    CHECK_EQUAL(true, bps1->IsSelected("BP 1"));
    CHECK_EQUAL(true, bps1->IsUsed("BP 1"));
    CHECK_EQUAL(true, bps2->IsSelected("BP 2"));
    CHECK_EQUAL(true, bps2->IsUsed("BP 2"));
    CHECK_EQUAL(true, bps3->IsSelected("BP 3"));
    CHECK_EQUAL(true, bps3->IsUsed("BP 3"));
    CHECK(bps1->IsAnySelected() == true);
    CHECK(bps2->IsAnySelected() == true);
    CHECK(bps3->IsAnySelected() == true);
    CHECK(bps1->IsAnyUsed() == true);
    CHECK(bps2->IsAnyUsed() == true);
    CHECK(bps3->IsAnyUsed() == true);

    // Test UTL_BreakpointCore methods: RegisterBreakpointSet(...) and UnregisterBreakpointSet(...)
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps1));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps1));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps1));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps1));
    EV_CURTP->GetBreakpointCore()->RegisterBreakpointSet(*bps1);
    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps1);
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps1));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps1));
    EV_CURTP->GetBreakpointCore()->RegisterBreakpointSet(*bps1);
    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps1);

    // Test UTL_BreakpointSet::Deselect(...)
    bps1->Deselect("BP 1");
    CHECK_EQUAL(false, bps1->IsSelected("BP 1"));
    CHECK_EQUAL(true, bps1->IsUsed("BP 1"));
    CHECK(bps1->IsAnySelected() == false);
    CHECK(bps1->IsAnyUsed() == true);
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps1));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps1));
    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps1);

    bps2->Deselect("BP 2");
    CHECK_EQUAL(false, bps2->IsSelected("BP 2"));
    CHECK_EQUAL(true, bps2->IsUsed("BP 2"));
    CHECK(bps2->IsAnySelected() == false);
    CHECK(bps2->IsAnyUsed() == true);
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps2));

    // Test UTL_BreakpointSet::DeselectAll(...)
    bps3->Select("BP 1");
    bps3->Select("BP 2");
    bps3->DeselectAll();
    CHECK_EQUAL(false, bps3->IsSelected("BP 1"));
    CHECK_EQUAL(true, bps3->IsUsed("BP 1"));
    CHECK_EQUAL(false, bps3->IsSelected("BP 2"));
    CHECK_EQUAL(true, bps3->IsUsed("BP 2"));
    CHECK_EQUAL(false, bps3->IsSelected("BP 3"));
    CHECK_EQUAL(true, bps3->IsUsed("BP 3"));
    CHECK(bps3->IsAnySelected() == false);
    CHECK(bps3->IsAnyUsed() == true);
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps3));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps3));
    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps3);

    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps4);
    bps4->DeselectAll();
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4));

    // Test UTL_BreakpointSet::SetFromBreakpointList(...)
    UTL_BreakpointList bpl1 = bps3->GetList(UTL_BPL_Used);
    CHECK_EQUAL(3, bpl1.size());
    iter = bpl1.begin();
    iter->SetSelected(true);
    CHECK_EQUAL("BP 1", iter->name);
    iter++;
    if (iter != bpl1.end())
    {
        iter->SetSelected(true);
        CHECK_EQUAL("BP 2", iter->name);
    }
    bps3->SetFromBreakpointList(bpl1);
    CHECK_EQUAL(true, bps3->IsSelected("BP 1"));
    CHECK_EQUAL(true, bps3->IsSelected("BP 2"));
    CHECK_EQUAL(false, bps3->IsSelected("BP 3"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps3));
    EV_CURTP->GetBreakpointCore()->RegisterBreakpointSet(*bps3);

    if (iter != bpl1.end())
    {
    	iter->SetSelected(false);
    	iter--;
    	iter->SetSelected(false);
    }
    bps3->SetFromBreakpointList(bpl1);
    CHECK_EQUAL(false, bps3->IsSelected("BP 1"));
    CHECK_EQUAL(false, bps3->IsSelected("BP 2"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps3));

    // Test UTL_BreakpointSet::AddNewBreakpoint(...)
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4));
    bps4->AddNewBreakpoint("BP 4", false);
    CHECK_EQUAL(true, bps4->IsUsed("BP 4"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps4));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4));
    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps4);
    CHECK_EQUAL(false, bps4->IsSelected("BP 4"));
    bps4->AddNewBreakpoint("BP 4", true);
    CHECK_EQUAL(true, bps4->IsSelected("BP 4"));

    // Test UTL_BreakpointSet::AddBreakpointSet(...)
    bps3->Select("BP 1");
    bps3->Select("BP 3");
    bps4->ClearBreakpointSet();
    EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps4);
    EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4);
    bps4->AddBreakpointSet(*bps3, false);
    CHECK_EQUAL(true, bps4->IsUsed("BP 1"));
    CHECK_EQUAL(true, bps4->IsUsed("BP 3"));
    CHECK_EQUAL(false, bps4->IsSelected("BP 1"));
    CHECK_EQUAL(false, bps4->IsSelected("BP 3"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4));
    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps4);
    bps4->AddBreakpointSet(*bps3, true);
    CHECK_EQUAL(true, bps4->IsSelected("BP 1"));
    CHECK_EQUAL(true, bps4->IsSelected("BP 3"));

    // Test UTL_BreakpointSet::ClearBreakpointSet()
    bps3->ClearBreakpointSet();
    bps4->ClearBreakpointSet();
    EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps3);
    EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps3);
    EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps4);
    EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps4);
    CHECK(bps3->IsAnySelected() == false);
    CHECK(bps4->IsAnySelected() == false);
    CHECK(bps3->IsAnyUsed() == false);
    CHECK(bps4->IsAnyUsed() == false);

    // Test UTL_BreakpointSet::GetToolString()
    bps1->AddNewBreakpoint("BP 1", true);
    bps2->AddNewBreakpoint("BP 2", false);
    bps3->AddNewBreakpoint("BP 3", true);
    bps3->AddNewBreakpoint("BP 2", false);
    CHECK_EQUAL("None", bps2->GetToolString());
    CHECK_EQUAL("Some", bps3->GetToolString());
    CHECK_EQUAL("All", bps1->GetToolString());

    // Test UTL_BreakpointSet::DebugDump(...)
    bps3->AddNewBreakpoint("BP 1", false);
    fp = fopen(file_bpsn, "w");
    CHECK(fp != NULL);
    bps0->DebugDump(fp, 0);
    bps1->DebugDump(fp, 1);
    bps2->DebugDump(fp, 2);
    bps3->DebugDump(fp, 3);
    bps4->DebugDump(fp, 4);
    fclose(fp);

    result1 = ReadFile(file_bps, buf1, fsize1);
    CHECK_EQUAL(true, result1);
    if (result1)
    {
        result2 = ReadFile(file_bpsn, buf2, fsize2);
        CHECK_EQUAL(true, result2);
        if (result2)
        {
            CHECK_EQUAL(fsize1, fsize2);
            CHECK_ARRAY_EQUAL(buf1, buf2, fsize1);
            delete [] buf2;
        }
        delete [] buf1;
    }

    // Test UTL_BreakpointCore::DebugDump(...)
    fp = fopen(file_bpn,"w");
    CHECK(fp != NULL);
    EV_CURTP->GetBreakpointCore()->DebugDump(fp, 1);

    UTL_BreakpointCore* bpcore = new (BASE_SHMINFO) UTL_BreakpointCore();
    bpcore->DebugDump(fp, 2);
    delete bpcore;
    fclose(fp);

    result1 = ReadFile(file_bp, buf1, fsize1);
    CHECK_EQUAL(true, result1);
    if (result1)
    {
        result2 = ReadFile(file_bpn, buf2, fsize2);
        CHECK_EQUAL(true, result2);
        if (result2)
        {
            CHECK_EQUAL(fsize1, fsize2);
            CHECK_ARRAY_EQUAL(buf1, buf2, fsize1);
            delete [] buf2;
        }
        delete [] buf1;
    }

    // Test UTL_BreakpointCore methods: RegisterLocalBreakpoint()..., IsRegisterLocal(...), GetNamesId and GetIdName(...)
    num_names = EV_CURTP->GetBreakpointCore()->GetNumNames();
    EV_CURTP->GetBreakpointCore()->RegisterLocalBreakpoint("Local BP1");
    CHECK_EQUAL(num_names + 1, EV_CURTP->GetBreakpointCore()->GetNumNames());
    unsigned bp_id = EV_CURTP->GetBreakpointCore()->GetNamesId("Local BP1");
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->IsRegisterLocal(bp_id));
    CHECK_EQUAL("Local BP1", EV_CURTP->GetBreakpointCore()->GetIdName(bp_id));
    CHECK_EQUAL(num_names + 1, EV_CURTP->GetBreakpointCore()->GetNumNames());
    bp_id = num_names + 1;
    const char *name = EV_CURTP->GetBreakpointCore()->GetIdName(bp_id);
    CHECK(!name);
    EV_CURTP->GetBreakpointCore()->RegisterLocalBreakpoint("Local BP2");
    CHECK_EQUAL(num_names + 2, EV_CURTP->GetBreakpointCore()->GetNumNames());

    // Test UTL_BreakpointSet::GetList(...) and UTL_BreakpointCore::GetList(...)
    EV_CURTP->GetBreakpointCore()->RegisterBreakpoint("Global BP2");
    CHECK_EQUAL(num_names + 3, EV_CURTP->GetBreakpointCore()->GetNumNames());
    bps2->AddNewBreakpoint("Local BP1", false);
    bps4->AddNewBreakpoint("Local BP1", true);
    bps4->AddNewBreakpoint("Local BP2", false);
    bps0->AddNewBreakpoint("BP 1", false);
    bps0->AddNewBreakpoint("BP 3", true);
    bps1->AddNewBreakpoint("BP 4", false);
    bps4->AddNewBreakpoint("BP 4", true);

    fp = fopen(file_bpln,"w");
    CHECK(fp != NULL);
    {
        fputs ("-----  UTL_BreakpointSet::GetList(UTL_BPL_Selected) ---4-\n", fp);
        UTL_BreakpointList bplist = bps4->GetList(UTL_BPL_Selected);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(2, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointSet::GetList(UTL_BPL_Used) ---3-\n", fp);
        UTL_BreakpointList bplist = bps3->GetList(UTL_BPL_Used);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(3, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointSet::GetList(UTL_BPL_All) ---2-\n", fp);
        UTL_BreakpointList bplist = bps2->GetList(UTL_BPL_All);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(2, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointSet::GetList(UTL_BPL_Register_Global) ---0-\n", fp);
        UTL_BreakpointList bplist = bps0->GetList(UTL_BPL_Register_Global);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(2, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointSet::GetList(UTL_BPL_Register_Local) ---4-\n", fp);
        UTL_BreakpointList bplist = bps4->GetList(UTL_BPL_Register_Local);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(2, bplist.size());
    }
    {
        UTL_BreakpointList bplist = bps0->GetList(UTL_BPL_RegisterAndUsed);
        CHECK_EQUAL(0, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointCore::GetList(UTL_BPL_Selected) -----\n", fp);
        UTL_BreakpointList bplist = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_Selected);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(5, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointCore::GetList(UTL_BPL_Used) -----\n", fp);
        UTL_BreakpointList bplist = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_Used);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(13, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointCore::GetList(UTL_BPL_All) -----\n", fp);
        UTL_BreakpointList bplist = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_All);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(14, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointCore::GetList(UTL_BPL_Register_Global) -----\n", fp);
        UTL_BreakpointList bplist = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_Register_Global);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(2, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointCore::GetList(UTL_BPL_Register_Local) -----\n", fp);
        UTL_BreakpointList bplist = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_Register_Local);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(3, bplist.size());
    }
    {
        fputs ("-----  UTL_BreakpointCore::GetList(UTL_BPL_RegisterAndUsed) -----\n", fp);
        UTL_BreakpointList bplist = EV_CURTP->GetBreakpointCore()->GetList(UTL_BPL_RegisterAndUsed);
        DebugDumpBreakpointList(fp, 0, bplist);
        CHECK_EQUAL(4, bplist.size());
    }
    fclose(fp);

    result1 = ReadFile(file_bpl, buf1, fsize1);
    CHECK_EQUAL(true, result1);
    if (result1)
    {
        result2 = ReadFile(file_bpln, buf2, fsize2);
        CHECK_EQUAL(true, result2);
        if (result2)
        {
            CHECK_EQUAL(fsize1, fsize2);
            CHECK_ARRAY_EQUAL(buf1, buf2, fsize1);
            delete [] buf2;
        }
        delete [] buf1;
    }

    // Test UTL_BreakpointCore::Select(...)
    {
    	char fname[30];
    	fname[0] = '\0';
        CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Select(NULL));
        CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Select(fname));
        strcpy(fname, "BP 3");
        bps0->Deselect("BP 3");
        CHECK_EQUAL(false, bps0->IsSelected("BP 3"));
        CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Select(fname));
        CHECK_EQUAL(true, bps0->IsSelected("BP 3"));
        strcpy(fname, "CTest.BP 3");
        CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Select(fname));
        strcpy(fname, "TestGr.Block.BP 3");
        CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Select(fname));
        strcpy(fname, "CTest.TestGr.Block.BP 3");
        CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Select(fname));
        strcat(fname, ".BP 2");
        CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Select(fname));
    }

    // Test UTL_BreakpointCore::Deselect(...)
    bps2->Select("BP 2");
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect(NULL, "1", "1"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", "1", "1"));
    CHECK_EQUAL(true, bps0->IsSelected("BP 3"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Deselect("BP 3", "1", "1"));
    CHECK_EQUAL(false, bps0->IsSelected("BP 3"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", NULL, "1"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", "1", NULL, true));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", "NONAME", "1"));
    CHECK_EQUAL(true, bps3->IsSelected("BP 3"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Deselect("BP 3", "NONAME", "1"));
    CHECK_EQUAL(false, bps3->IsSelected("BP 3"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", "NONAME", ""));
    CHECK_EQUAL(true, bps4->IsSelected("BP 4"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Deselect("BP 4", "NONAME", ""));
    CHECK_EQUAL(false, bps4->IsSelected("BP 4"));

    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect(NULL, "1"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", NULL));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", "1"));
    CHECK_EQUAL(true, bps4->IsSelected("Local BP1"));
    bps4->Deselect("Local BP1");
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", "1"));
    CHECK_EQUAL(true, bps1->IsSelected("BP 1"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Deselect("BP 1", "1"));
    CHECK_EQUAL(false, bps1->IsSelected("BP 1"));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Deselect("Global BP2", "NONAME"));
    CHECK_EQUAL(true, bps2->IsSelected("BP 2"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Deselect("BP 2", "NONAME"));
    CHECK_EQUAL(false, bps2->IsSelected("BP 2"));

    // Test UTL_BreakpointCore::DeselectAll(...)
    bps0->Select("BP 3");
    bps1->Select("BP 1");
    bps2->Select("BP 2");
    bps3->Select("BP 3");
    bps4->Select("BP 4");
    EV_CURTP->GetBreakpointCore()->DeselectAll();
    CHECK(bps0->IsAnySelected() == false);
    CHECK(bps1->IsAnySelected() == false);
    CHECK(bps2->IsAnySelected() == false);
    CHECK(bps3->IsAnySelected() == false);
    CHECK(bps4->IsAnySelected() == false);

    // Test UTL_BreakpointCore methods: SetMode(...), GetMode() and GetModeString()
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_Off);
    CHECK_EQUAL(UTL_BPM_Off, EV_CURTP->GetBreakpointCore()->GetMode());
    CHECK_EQUAL("Off", EV_CURTP->GetBreakpointCore()->GetModeString());
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_On);
    CHECK_EQUAL(UTL_BPM_On, EV_CURTP->GetBreakpointCore()->GetMode());
    CHECK_EQUAL("On", EV_CURTP->GetBreakpointCore()->GetModeString());
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_OnFail);
    CHECK_EQUAL(UTL_BPM_OnFail, EV_CURTP->GetBreakpointCore()->GetMode());
    CHECK_EQUAL("OnFail", EV_CURTP->GetBreakpointCore()->GetModeString());
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_On);
    CHECK_EQUAL(UTL_BPM_On, EV_CURTP->GetBreakpointCore()->GetMode());
    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_Off);
    CHECK_EQUAL(UTL_BPM_Off, EV_CURTP->GetBreakpointCore()->GetMode());

    // Test UTL_BreakpointCore methods: IsAtBreakpoint()
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->IsAtBreakpoint());

    // Test UTL_BreakpointCore::Break(...)
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Break(NULL, "123"));

    // Test UTL_BreakpointCore methods: Test, PushContext(...) and PopContext()
    bps1->ClearBreakpointSet();
    bps2->ClearBreakpointSet();
    EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*bps2);
    EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps2);
    bps3->ClearBreakpointSet();
    bps4->ClearBreakpointSet();
    bps1->Select("BP 1");
    bps3->Select("BP 3");
    bps4->Select("BP 4");

    EV_CURTP->GetBreakpointCore()->SetMode(UTL_BPM_On);
    EV_CURTP->GetBreakpointCore()->PushContext(*bps1);
    EV_CURTP->GetBreakpointCore()->PushContext(*bps2);
    EV_CURTP->GetBreakpointCore()->PushContext(*bps3);
    EV_CURTP->GetBreakpointCore()->PushContext(*bps4);

    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Test(NULL));
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Test("Local BP1"));
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Test("BP 4"));

    EV_CURTP->GetBreakpointCore()->PopContext();
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Test("BP 3"));
    EV_CURTP->GetBreakpointCore()->PopContext();
    CHECK_EQUAL(false, EV_CURTP->GetBreakpointCore()->Test("BP 2"));
    EV_CURTP->GetBreakpointCore()->PopContext();
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*bps2));
    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*bps2);
    CHECK_EQUAL(true, EV_CURTP->GetBreakpointCore()->Test("BP 1"));
    EV_CURTP->GetBreakpointCore()->PopContext();
    CHECK_EQUAL(false, bps1->IsUsed("Local BP1"));
    CHECK_EQUAL(true, bps2->IsUsed("Local BP1"));
    CHECK_EQUAL(true, bps3->IsUsed("Local BP1"));
    CHECK_EQUAL(true, bps4->IsUsed("Local BP1"));
    CHECK_EQUAL(false, bps1->IsUsed("BP 2"));
    CHECK_EQUAL(true, bps2->IsUsed("BP 2"));
    CHECK_EQUAL(false, bps1->IsUsed("BP 3"));
    CHECK_EQUAL(true, bps2->IsUsed("BP 3"));
    CHECK_EQUAL(false, bps1->IsUsed("BP 4"));
    CHECK_EQUAL(true, bps2->IsUsed("BP 4"));
    CHECK_EQUAL(true, bps3->IsUsed("BP 4"));

    // Test UTL_BreakpointCore::
    EV_CURTP->GetBreakpointCore()->EmergencyClearContextStack();
    CHECK_EQUAL(UTL_BPM_Off, EV_CURTP->GetBreakpointCore()->GetMode());

    delete bps1;
    delete bps2;
    delete bps3;
    delete bps4;
}


TEST(Breakpoints)
{
#if defined NEVER
    LOCAL_NEW_UTL_BreakpointSet(bps1); 
    LOCAL_NEW_UTL_BreakpointSet(bps2); 
    LOCAL_NEW_UTL_BreakpointSet(bps3); 
    LOCAL_NEW_UTL_BreakpointSet(bps4);
#endif 

    UTL_BreakpointSet* bps1 = new (BASE_SHMINFO)UTL_BreakpointSet;
    UTL_BreakpointSet* bps2 = new (BASE_SHMINFO)UTL_BreakpointSet;
    UTL_BreakpointSet* bps3 = new (BASE_SHMINFO)UTL_BreakpointSet;
    UTL_BreakpointSet* bps4 = new (BASE_SHMINFO)UTL_BreakpointSet;

    // Make sure the sets are clean from the start
    CHECK( bps1->IsAnySelected() == false );
    CHECK( bps2->IsAnySelected() == false );
    CHECK( bps3->IsAnySelected() == false );
    CHECK( bps4->IsAnySelected() == false );
    CHECK( bps1->IsAnyUsed() == false );
    CHECK( bps2->IsAnyUsed() == false );
    CHECK( bps3->IsAnyUsed() == false );
    CHECK( bps4->IsAnyUsed() == false );

    // Check that testing doesn't contaminate
    CHECK( bps1->IsUsed("BPxxx") == false );
    CHECK( bps1->IsUsed("BPxxx") == false );
    CHECK( bps1->IsAnyUsed() == false );
    CHECK( bps1->IsSelected("BPxxx") == false );
    CHECK( bps1->IsSelected("BPxxx") == false );
    CHECK( bps1->IsAnySelected() == false );

    bps1->Select( "BP1" ); 
    bps2->Select( "BP2" ); 
    bps3->Select( "BP3" );

    EV_CURTP->GetBreakpointCore()->SetMode( UTL_BPM_On );

    {
        UTL_BreakpointContext cxt1( *bps1 );

        CHECK( RunTime.BreakpointActive( "BPA" ) == false );
        CHECK( RunTime.BreakpointActive( "BP1" ) == true );
        CHECK( RunTime.BreakpointActive( "BP2" ) == false );
        CHECK( RunTime.BreakpointActive( "BP3" ) == false );

        {
            UTL_BreakpointContext cxt2( *bps2 );

            CHECK( RunTime.BreakpointActive( "BPB" ) == false );
            CHECK( RunTime.BreakpointActive( "BP1" ) == true );
            CHECK( RunTime.BreakpointActive( "BP2" ) == true );
            CHECK( RunTime.BreakpointActive( "BP3" ) == false );
        }
        {
            UTL_BreakpointContext cxt3( *bps3 );

            CHECK( RunTime.BreakpointActive( "BPC" ) == false );
            CHECK( RunTime.BreakpointActive( "BP1" ) == true );
            CHECK( RunTime.BreakpointActive( "BP2" ) == false );
            CHECK( RunTime.BreakpointActive( "BP3" ) == true );
        }
        {
            UTL_BreakpointContext cxt4( *bps4 );
            CHECK( RunTime.BreakpointActive( "BP3" ) == false );

            // Use status only syncs after going out of scope
            CHECK( bps4->IsAnyUsed() == false );
        }
        // The use should now be updated
        CHECK( bps4->IsAnyUsed() == true );
    }

    // Make sure are all now marked as having used breakpoints
    CHECK( bps1->IsAnyUsed() == true );
    CHECK( bps2->IsAnyUsed() == true );
    CHECK( bps3->IsAnyUsed() == true );
    CHECK( bps4->IsAnyUsed() == true );

    // Make sure they still test out properly as having active breakpoints
    CHECK( bps1->IsAnySelected() == true );
    CHECK( bps2->IsAnySelected() == true );
    CHECK( bps3->IsAnySelected() == true );
    CHECK( bps4->IsAnySelected() == false );

    // All breakpoints should be marked as used in the outer scope
    CHECK( bps1->IsUsed("BPA") == true );
    CHECK( bps1->IsUsed("BPB") == false );  // not in bps1 set
    CHECK( bps1->IsUsed("BPC") == false );  // not in bps1 set
    CHECK( bps1->IsUsed("BP1") == true );
    CHECK( bps1->IsUsed("BP2") == true );
    CHECK( bps1->IsUsed("BP3") == true );

    // Some breakpoints are unused in the first sub scope
    CHECK( bps2->IsUsed("BPA") == false );
    CHECK( bps2->IsUsed("BPB") == true );
    CHECK( bps2->IsUsed("BPC") == false );
    CHECK( bps2->IsUsed("BP1") == true );
    CHECK( bps2->IsUsed("BP2") == true );
    CHECK( bps2->IsUsed("BP3") == true );

    // Some breakpoints are unused in the first sub scope
    CHECK( bps3->IsUsed("BPA") == false );
    CHECK( bps3->IsUsed("BPB") == false );
    CHECK( bps3->IsUsed("BPC") == true );
    CHECK( bps3->IsUsed("BP1") == true );
    CHECK( bps3->IsUsed("BP2") == true );
    CHECK( bps3->IsUsed("BP3") == true );

    // Some breakpoints are unused in the first sub scope
    CHECK( bps4->IsUsed("BPA") == false );
    CHECK( bps4->IsUsed("BPB") == false );
    CHECK( bps4->IsUsed("BPC") == false );
    CHECK( bps4->IsUsed("BP1") == false );
    CHECK( bps4->IsUsed("BP2") == false );
    CHECK( bps4->IsUsed("BP3") == true );

    // Get the list
    UTL_BreakpointList bpl1 = EV_CURTP->GetBreakpointCore()->GetList( UTL_BPL_Selected );
    UTL_BreakpointList::const_iterator iter;

    if( ( iter = FindInBreakpointList( "BP1", bpl1 ) ) != bpl1.end() ) {
        CHECK_EQUAL( true, iter->flags.used );
        CHECK_EQUAL( true, iter->flags.selected );
    }
    if( ( iter = FindInBreakpointList( "BP2", bpl1 ) ) != bpl1.end() ) {
        CHECK_EQUAL( true, iter->flags.used );
        CHECK_EQUAL( true, iter->flags.selected );
    }
    if( ( iter = FindInBreakpointList( "BP3", bpl1 ) ) != bpl1.end() ) {
        CHECK_EQUAL( true, iter->flags.used );
        CHECK_EQUAL( true, iter->flags.selected );
    }
    CHECK_EQUAL( 3, bpl1.size() );

    // Get the used breakpoint list
    UTL_BreakpointList bpl4 = bps1->GetList( UTL_BPL_Used );
    if( ( iter = FindInBreakpointList( "BP1", bpl4 ) ) != bpl4.end() ) {
        CHECK_EQUAL( true, iter->flags.used );
        CHECK_EQUAL( true, iter->flags.selected );
    }
    if( ( iter = FindInBreakpointList( "BP2", bpl4 ) ) != bpl4.end() ) {
        CHECK_EQUAL( true, iter->flags.used );
        CHECK_EQUAL( false, iter->flags.selected );
    }
    if( ( iter = FindInBreakpointList( "BP3", bpl4 ) ) != bpl4.end() ) {
        CHECK_EQUAL( true, iter->flags.used );
        CHECK_EQUAL( false, iter->flags.selected );
    }
    if( ( iter = FindInBreakpointList( "BPA", bpl4 ) ) != bpl4.end() ) {
        CHECK_EQUAL( true, iter->flags.used );
        CHECK_EQUAL( false, iter->flags.selected );
    }
    CHECK_EQUAL( 4, bpl4.size() );

    // Check the OnFail behavior
    EV_CURTP->GetBreakpointCore()->SetMode( UTL_BPM_OnFail );

    {
         UTL_BreakpointContext cxt1( *bps1 );
         CHECK( RunTime.BreakpointActive( "OnFail" ) == true );
    }

    // Make sure all breakpoints disable
    EV_CURTP->GetBreakpointCore()->SetMode( UTL_BPM_Off );
    {
         UTL_BreakpointContext cxt1( *bps1 );
         CHECK( RunTime.BreakpointActive( "OnFail" ) == false );
         CHECK( RunTime.BreakpointActive( "BP1" ) == false );
    }

    // Turn the breakpoints back on and make sure OnFail doesn't test positive
    EV_CURTP->GetBreakpointCore()->SetMode( UTL_BPM_On );
    {
         UTL_BreakpointContext cxt1( *bps1 );
         CHECK( RunTime.BreakpointActive( "OnFail" ) == false );
         CHECK( RunTime.BreakpointActive( "BP1" ) == true );
    }

    // Delete a breakpoint BP1 from the core
    EV_CURTP->GetBreakpointCore()->Deselect( "BP1", "", "" );

    // Turn the breakpoints back on and make sure BP1 doesn't test positive
    {
        UTL_BreakpointContext cxt1( *bps1 );
        UTL_BreakpointContext cxt2( *bps2 );
        CHECK( RunTime.BreakpointActive( "BP1" ) == false );
        CHECK( RunTime.BreakpointActive( "BP2" ) == true );
    }

    // Delete all breakpoints from the core
    EV_CURTP->GetBreakpointCore()->DeselectAll();

    // Turn the breakpoints back on and make sure BP1 and BP2 doesn't test positive
    {
        UTL_BreakpointContext cxt1( *bps1 );
        UTL_BreakpointContext cxt2( *bps2 );
        CHECK( RunTime.BreakpointActive( "BP1" ) == false );
        CHECK( RunTime.BreakpointActive( "BP2" ) == false );
    }

    // Remove the breakpoint sets
#if defined NEVER
    LOCAL_DEL_UTL_BreakpointSet(bps1); 
    LOCAL_DEL_UTL_BreakpointSet(bps2); 
    LOCAL_DEL_UTL_BreakpointSet(bps3); 
    LOCAL_DEL_UTL_BreakpointSet(bps4);
#endif
    delete bps1;
    delete bps2;
    delete bps3;
    delete bps4;
    

    // Get the list again, we should be cleaned out with the sets destructed
    UTL_BreakpointList bpl2 = EV_CURTP->GetBreakpointCore()->GetList( UTL_BPL_Selected );
    iter = bpl2.begin();
    CHECK( iter == bpl2.end() );

    // Register a breakpoint
    RunTime.RegisterBreakpoint( "Foom" ); // register now marks the breakpoint as used.

    // Get the list again, we should be cleaned out with the sets destructed
    UTL_BreakpointList bpl3 = EV_CURTP->GetBreakpointCore()->GetList( UTL_BPL_Register_Global );
    CHECK_EQUAL( 3, bpl3.size() );
    iter = bpl3.begin();
    CHECK( iter != bpl3.end() );
    if (iter != bpl3.end())
    {
    iter++; // The first Registered Breakpoint is OnFail so go past it.
        CHECK( iter != bpl3.end() );
        if (iter != bpl3.end())
        {
            iter++; // The second Registered Breakpoint is Global BP2 so go past it.
            CHECK( iter != bpl3.end() );
            if( iter != bpl3.end() )
            {
	CHECK_EQUAL( "Foom", iter->name );
	CHECK_EQUAL( true, iter->flags.used );
	CHECK_EQUAL( false, iter->flags.selected );	
        iter++;	
    }

        }
    }
    CHECK( iter == bpl3.end() );
}

// *****************************************************************************

#define PERFORMANCE_TEST
#ifdef PERFORMANCE_TEST

#include <cxxabi.h>
#include <signal.h>

template<class T>
string getTypeName()
{
    int status;
    char * realname = abi::__cxa_demangle( typeid(T).name(), 0, 0, &status );
    string ret;
    if ( status == 0 )
    {
        ret = realname;
        free (realname);
    }
    return ret;
}

template <class T>
string FormatName(string func)
{
    return func + "  " + getTypeName<T>() + " ";
}

void PrintResult(const char * name, size_t count, double elapsed,double elapsed_gt = 0.0)
{
    printf("%-20s  %10.5fS  %15.5fns each  %zu runs\n",name,elapsed, 1e9 * (elapsed/count),count);
    flush(cout);
}

const char *letters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz_-";

std::string RandomName( const int num_letters) {
    char buf[num_letters+1];
    buf[num_letters] = '\0';

    for( int iter = 0; iter < num_letters; iter++ ) {
      buf[iter] = letters[LTXC::Cosmos::rand_r() % sizeof(letters) ];
    }

    return string( buf );
}

void PerformanceTestB(const char *title, int num, int checks, int name_len, UTL_BreakpointMode mode ) {
    EV_CURTP->GetBreakpointCore()->SetMode( mode );

    //LOCAL_NEW_UTL_BreakpointSet(bps1);
    UTL_BreakpointSet* bps1 = new (BASE_SHMINFO)UTL_BreakpointSet;

    double elapsed = 0, elapsed_gt = 0;
    clock_t start,stop;
    double d_s,d_e;
    size_t count = checks;
    char names_buf[num][name_len+1];
    const char *names[num+1];
	unsigned int s = 1;

    {
        UTL_BreakpointContext cxt1( *bps1 );
        for( int iter = 0; iter < num; iter++ ) {
            strcpy( names_buf[iter], RandomName(name_len).c_str() );
            names[iter] = names_buf[iter];
            RunTime.Breakpoint( names[iter], "Breakpoint" ); 
        }
        names[num] = NULL;
    }

    {
        UTL_BreakpointContext cxt1( *bps1 );
    
        d_s = ev_GetTime();
        start = clock();
        const char **nptr = names;
        for( int check_iter = 0; check_iter < checks; check_iter++ ) {
            if( *nptr == NULL ) nptr = names;
    
            RunTime.Breakpoint( *nptr++, "Breakpoint" ); 
        }
        stop = clock();
        d_e = ev_GetTime();
    }

    elapsed += (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt += (d_e - d_s);

    PrintResult(title,count,elapsed,elapsed_gt);

    //LOCAL_DEL_UTL_BreakpointSet(bps1); 
    delete bps1;
}

void PerformanceTestBC(const char *title, int num, int checks, int name_len, UTL_BreakpointMode mode ) {
    EV_CURTP->GetBreakpointCore()->SetMode( mode );

    //LOCAL_NEW_UTL_BreakpointSet(bps1);
    UTL_BreakpointSet* bps1 = new (BASE_SHMINFO)UTL_BreakpointSet;

	unsigned int s = 42;

    double elapsed = 0, elapsed_gt = 0;
    clock_t start,stop;
    double d_s,d_e;
    size_t count = checks;
    size_t cxt_checks = checks / 100;
    char names_buf[num][name_len+1];
    const char *names[num+1];

    {
        UTL_BreakpointContext cxt1( *bps1 );
        for( int iter = 0; iter < num; ++iter ) {
            strcpy( names_buf[iter], RandomName(name_len).c_str() );
            names[iter] = names_buf[iter];
            RunTime.Breakpoint( names[iter], "Breakpoint" ); 
        }
        names[num] = NULL;
    }

    d_s = ev_GetTime();
    start = clock();

    for( int cxt_iter = 0; cxt_iter < cxt_checks; ++cxt_iter ) {
        UTL_BreakpointContext cxt1( *bps1 );
    
        const char **nptr = names;
        for( int check_iter = 0; check_iter < 100; ++check_iter ) {
            if( *nptr == NULL ) nptr = names;
    
            RunTime.Breakpoint( *nptr++, "Breakpoint" ); 
        }
    }
    stop = clock();
    d_e = ev_GetTime();

    elapsed += (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt += (d_e - d_s);

    PrintResult(title,count,elapsed,elapsed_gt);

    //    LOCAL_DEL_UTL_BreakpointSet(bps1); 
    delete bps1;
}


TEST(PerformanceTesting)
{
    PerformanceTestB( "Breakpoint (Disabled)", 8, 20 * 100000, 8, UTL_BPM_Off );
    PerformanceTestB( "Breakpoint (Enabled)", 8, 20 * 100000, 8, UTL_BPM_On );
    PerformanceTestBC( "Breakpoint with Context (Disabled)", 8, 20 * 100000, 8, UTL_BPM_Off );
    PerformanceTestBC( "Breakpoint with Context (Enabled)", 8, 20 * 100000, 8, UTL_BPM_On );
    PerformanceTestB( "Breakpoint (Disabled)", 200, 20 * 100000, 8, UTL_BPM_Off );
    PerformanceTestB( "Breakpoint (Enabled)", 200, 20 * 100000, 8, UTL_BPM_On );
}

#endif /* PERFORMANCE_TEST */

// *****************************************************************************

bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);

    // Tell the system that we are acting like utlrt so the breakpoints work correctly.
    // This is now deeded because BreakpointTool is an EXEC_TOOL and the breakpoint code
    // can't simply be ifdefed to know that it is a tool or the runtime.
    ev_i_am_utlrt = 1;

    return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

