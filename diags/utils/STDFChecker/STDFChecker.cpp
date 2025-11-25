#include <iostream>
#include <iomanip>
#include <fstream>

#include <vector>
#include <list>
#include <sstream>
#include <map>
#include <algorithm>
#include <math.h>

using namespace std;
#include "STDF4.h"

const bool c_printAllTests = true;
const float c_fepsilon = 10e-8;

// key -> slot number, value -> run count
typedef map<int,int> LoopMapType;

// Allowed number of differences in the same test comments
int commentErrs = 0;

struct DCV_data
{
    unsigned long test_num;
    int site_num;
    int pin_num;
    string test_txt;
    float lo_limit;
    float hi_limit;

    void print()
    {
        cout    << "ID " << setw(10) << test_num
                << " | S " << setw(2) << site_num
                << " | P " << setw(3) << pin_num
                << " | LL " << setw(14) << lo_limit
                << " | HL " << setw(14) << hi_limit
                << " | " << test_txt.c_str()
                << endl;

    }
};

void printHelp()
{
    cout << endl;
    cout << "Version: 1.1.5" << endl;
    cout << endl;
    cout << "Run checker by command like following:" << endl;
    cout << "STDFChecker diag_test.std 2 > diag_test.txt" << endl;
    cout << endl;
    cout << "The first parameter is the input file name." << endl;
    cout << "The second parameter is the allowed number of differences in the same test comments. It is 0 by default, if omitted." << endl;
    cout << endl;
    cout << "Generated file will contain the list of all tests processed to ensure that all run test are in that file and help to analize errors." << endl;
    cout << endl;
    cout << "Then it will list found problems of 4 types." << endl;
    cout << endl;
    cout << "1. Low limit and high limit should not vary for a given test ID." << endl;
    cout << endl;
    cout << "    ERROR: Limits change for TestID = 540004000" << endl;
    cout << "    ID 540004000 | S 5 | P 13 | LL -0.0002694 | HL  9.06e-05 | Current Range Calibration" << endl;
    cout << "    ID 540004000 | S 5 | P 13 | LL  -9.06e-05 | HL 0.0002694 | Current Range Calibration" << endl;
    cout << endl;
    cout << "2. Comment text should not vary for a given test ID." << endl;
    cout << endl;
    cout << "    WARNING: Comment change for TestID = 540004000" << endl;
    cout << "    ID 540004000 | S 5 | P 13 | LL 0.1 | HL 0.9 | Uncal -lowCurrent  3mA Calibration" << endl;
    cout << "    ID 540004000 | S 5 | P 13 | LL 0.1 | HL 0.9 | Uncal +lowCurrent  3mA Calibration" << endl;
    cout << endl;
    cout << "3. Any cases where a given combination of test ID, slot, and pin are repeated.  Repetition is okay if the diag was run in a loop, but not for a single run.  " << endl;
    cout << endl;
    cout << "    ERROR: Test TestID = 540003285 is run 3 times, while loop count is 1" << endl;
    cout << "    ID 540003285 | S 5 | P 2 | LL 0.1 | HL 0.9 | Current Range Calibration Internal" << endl;
    cout << endl;
    cout << "4. If low limit, high limit, and comment are constant (not varying), then the test ID should also be constant.  This condition is a possible indication of blindly auto-incrementing test ID numbers in the diag." << endl;
    cout << endl;
    cout << "    WARNING: Possible auto-increment of TestID 480001000 to 480002000" << endl;
    cout << "    ID 480001000 | S 5 | P 0 | LL 0.1 | HL 0.9 | Voltage Range Calibration/0:5" << endl;
    cout << "    ID 480002000 | S 5 | P 0 | LL 0.1 | HL 0.9 | Voltage Range Calibration/0:5" << endl;
    cout << endl;
}

void addDataPTR( ptr4_data &rec, vector<DCV_data> &tests )
{
    DCV_data test;
    test.test_num = rec.get_test_num();
    test.site_num = rec.get_site_num();
    test.pin_num = -1;
    test.test_txt = rec.get_test_txt().operator char*();
    test.lo_limit = rec.get_lo_limit();
    test.hi_limit = rec.get_hi_limit();

    tests.push_back( test );
}

void addDataMPR( mpr4_data &rec, vector<DCV_data> &tests )
{
    for(int i=0; i<rec.get_rtn_icnt(); i++)
    {
        DCV_data test;
        test.test_num = rec.get_test_num();
        test.site_num = rec.get_site_num();
        test.pin_num = rec.get_rtn_indx( i );
        test.test_txt = rec.get_test_txt().operator char*();
        test.lo_limit = rec.get_lo_limit();
        test.hi_limit = rec.get_hi_limit();

        tests.push_back( test );
    }
}

void addPIR( pir4_data &rec, LoopMapType &loops )
{
    int slot = rec.get_site_num();

    LoopMapType::iterator pos = loops.find( slot );
    if( pos == loops.end() ) 
        loops.insert( LoopMapType::value_type( slot, 1 ));
    else
        pos->second++;// increment run count
}

inline bool isFloatEqual( float a, float b )
{
    return fabs(a - b) < c_fepsilon;
}

bool compareDCVDataTestID(const DCV_data& t1, const DCV_data& t2)
{
    if( t1.test_num != t2.test_num )
        return t1.test_num < t2.test_num;
    else if( t1.site_num != t2.site_num )
        return t1.site_num < t2.site_num;
    else if( t1.pin_num != t2.pin_num )
        return t1.pin_num < t2.pin_num;
    else if( t1.lo_limit != t2.lo_limit )
        return t1.lo_limit < t2.lo_limit;
    else if( t1.hi_limit != t2.hi_limit )
        return t1.hi_limit < t2.hi_limit;
    else
        return t1.test_txt.compare( t2.test_txt ) < 0;
}

bool compareDCVDataPin(const DCV_data& t1, const DCV_data& t2)
{
    if( t1.pin_num != t2.pin_num )
        return t1.pin_num < t2.pin_num;
    else if( t1.site_num != t2.site_num )
        return t1.site_num < t2.site_num;
    else if( t1.lo_limit != t2.lo_limit )
        return t1.lo_limit < t2.lo_limit;
    else if( t1.hi_limit != t2.hi_limit )
        return t1.hi_limit < t2.hi_limit;
    else if( t1.test_num != t2.test_num )
        return t1.test_num < t2.test_num;
    else
        return t1.test_txt.compare( t2.test_txt ) < 0;
}

bool readSTDF( fstream &inf, vector<DCV_data> &tests, LoopMapType &loops )
{
    int l = 0;
    unsigned int t = 0;

    rec_header rech;

    far_data rec;
    inf >> rech;
    inf >> rec;
    if( rec.get_cpu_type() != TARGET_CPU_TYPE 
        || rec.get_stdf_ver() != STDF4_VERSION )
    {
        cout << "File is not valid STDF4!" << endl;
        return false;
    }

    while( inf>>rech && inf.good() ) 
    {
        l = rech.get_len();
        t = REC_GEN_MASK(((unsigned int)rech.get_type()),((unsigned int)rech.get_sub()));
        switch (t) 
        {
        case  REC_PIR :
        {
            pir4_data rec;
            inf >> rec;
            addPIR( rec, loops );
            break;
        }
        case  REC_PTR :
        {
            ptr4_data rec;
            inf >> rec;
            addDataPTR( rec, tests );
            break;
        }
        case  REC_MPR :
        {
            mpr4_data rec;
            inf >> rec;
            addDataMPR( rec, tests );
            break;
        }
        default:
            inf.seekg(l, ios_base::cur );
        
        }
    }

    return true;
}

void printAllTests( vector<DCV_data> &tests )
{
    cout << "Number of tests read: " << tests.size() << endl;
    if( c_printAllTests )
    {
        vector<DCV_data>::iterator b = tests.begin(), e = tests.end();
        while( b != e )
        {
            (*b).print();
            ++b;
        }
        cout << endl << endl;
    }
}

// Split string to word list
void split( const string &str, char delim, list<string> &elems ) 
{
    stringstream ss( str );
    string item;
    while( std::getline( ss, item, delim ) ) 
    {
        elems.push_back( item );
    }
}

bool areCommentsIdentical( const string &test_txt1, const string &test_txt2 )
{
    // Get test names. Should be exactly same.
    string testName1( test_txt1.substr( 0, test_txt1.find('/') ));
    string testName2( test_txt2.substr( 0, test_txt2.find('/') ));

    if( testName1.compare( testName2 ) != 0 )
        return false;

    // Get comments and split to words.
    string comment1( test_txt1.substr( test_txt1.find('/') + 1 ));
    string comment2( test_txt2.substr( test_txt2.find('/') + 1 ));

    list<string> words1;
    split( comment1, ' ', words1 );

    list<string> words2;
    split( comment2, ' ', words2 );

    // Number of words should be same. Difference in no more than commentErrs words.
    if( words1.size() != words2.size() )
        return false;

    int err = 0;
    list<string>::iterator pos1 = words1.begin();
    list<string>::iterator pos2 = words2.begin();
    while( (pos1 != words1.end()) && (pos2 != words2.end()) )
    {
        if( *pos1 != *pos2 )
            err++;

        ++pos1;
        ++pos2;
    }

    return err <= commentErrs;
}

// If low limit, high limit, and comment are constant (not varying), then the test ID should also be constant.
bool checkForTestIDAutoincrement( vector<DCV_data> &tests )
{
    if( tests.size() < 2 )
        return true;

    bool pass = true;
    vector<DCV_data>::iterator b = tests.begin(), e = tests.end() - 1;
    while( b != e )
    {
        DCV_data &t1 = *b;
        DCV_data &t2 = *(b+1);

        if( isFloatEqual( t1.lo_limit, t2.lo_limit ) && 
            isFloatEqual( t1.hi_limit, t2.hi_limit ) &&
            areCommentsIdentical( t1.test_txt, t2.test_txt ) )
        {
            if( t1.test_num != t2.test_num )
            {
                cout << endl << "WARNING: Possible auto-increment of TestID " << t1.test_num << " to " << t2.test_num << endl;
                t1.print();
                t2.print();
                pass = false;
            }
        }

        ++b;
    }

    return pass;
}

// Low limit and high limit should not vary for a given test ID.
// Comment text should not vary for a given test ID.
bool checkForSetupChanges( vector<DCV_data> &tests )
{
    if( tests.size() < 2 )
        return true;

    bool pass = true;
    vector<DCV_data>::iterator b = tests.begin(), e = tests.end() - 1;
    while( b != e )
    {
        DCV_data &t1 = *b;
        DCV_data &t2 = *(b+1);

        if( t1.test_num == t2.test_num )
        {
            if( !isFloatEqual( t1.lo_limit, t2.lo_limit ) ||
                !isFloatEqual( t1.hi_limit, t2.hi_limit ) )
            {
                cout << endl << "ERROR: Limits change for TestID = " << t1.test_num << endl;
                t1.print();
                t2.print();
                pass = false;
            }

            if( !areCommentsIdentical( t1.test_txt, t2.test_txt ) )
            {
                cout << endl << "WARNING: Comment change for TestID = " << t1.test_num << endl;
                t1.print();
                t2.print();
                pass = false;
            }
        }

        ++b;
    }

    return pass;
}

// Report any cases where a given combination of test ID, slot, and pin are repeated. 
// Repetition is okay if the diag was run in a loop, but not for a single run.
bool checkForTestRepeat( vector<DCV_data> &tests, LoopMapType &loops )
{
    if( tests.size() < 2 )
        return true;

    bool pass = true;
    vector<DCV_data>::iterator b = tests.begin(), e = tests.end() - 1;
    while( b != e )
    {
        DCV_data &t1 = *b;
        DCV_data &t2 = *(b+1);
        int slot = t1.site_num;

        // Get number of same test runs
        int runCount = 1;
        while( b != e &&
            t1.test_num == t2.test_num && 
            t1.site_num == t2.site_num && 
            t1.pin_num == t2.pin_num &&
            isFloatEqual( t1.lo_limit, t2.lo_limit ) &&
            isFloatEqual( t1.hi_limit, t2.hi_limit ) &&
            t1.test_txt.compare( t2.test_txt ) == 0 )
        {
            runCount++;

            slot = t1.site_num;

            ++b;

            t1 = *b;
            if( b != e )
                t2 = *(b+1);
        }

        if( runCount > 1 )
        {
            // Get number of test loops
            int loopCount = 0;
            LoopMapType::iterator pos = loops.find( slot );
            if( pos != loops.end() ) 
                loopCount = pos->second;

            if( runCount > loopCount )
            {
                cout << endl << "ERROR: Test TestID = " << t1.test_num << " is run " << runCount 
                                                       << " times, while loop count is "  << loopCount << endl;
                t1.print();
                pass = false;
            }
        }

        if( b != e )
            ++b;
    }

    return pass;
}

int main(int argc, char* argv[])
{
    fstream inf;
    
    if (argc > 1)
        inf.open(argv[1], ios::in | ios::binary);
    if (!inf.is_open()) 
    {
        printHelp();
        return 1;
    }

    if (argc > 2)
        commentErrs = atoi( argv[2] );

    vector<DCV_data> tests;
    LoopMapType loops;

    if( !readSTDF( inf, tests, loops ) )
        return 1;

    inf.close();
    
    printAllTests( tests );

    bool pass = true;
    bool warn = false;

    if( !checkForTestIDAutoincrement( tests ) )
        warn = true;

    sort(tests.begin(), tests.end(), compareDCVDataPin);

    if( !checkForTestIDAutoincrement( tests ) )
        warn = true;

    sort(tests.begin(), tests.end(), compareDCVDataTestID);

    if( !checkForSetupChanges( tests ) )
        pass = false;

    if( !checkForTestRepeat( tests, loops ) )
        pass = false;

    if( pass )
    {
        if( warn )
            cout << "WARNINGS - ";
        cout << endl << "File check passed!" << endl;
    }
    else
    {
        cout << endl << "ERRORS/WARNINGS - File check failed!" << endl;
    }


    return 0;
}

