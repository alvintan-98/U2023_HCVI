#include "unit_test.h"
#include <dirent.h>
#include <fstream>
#include "rts_fileio.h"
#include "rts_stdf_file.h"

using namespace std;

RTSUnitTest::RTSUnitTest()
{
    system("clear");        //clears the screen
    cout << "RUNNING UNIT TESTS" << endl;
//  SetFilePath("/vobs/src/tools/rts");
    m_path        = "/u/rmancuso/workspace/UNIT_TEST/";
    m_stdf_path   = m_path + "STDF_FILES/";
    m_ref_path    = m_path + "REF_DATA/";
    m_output_path = m_path + "TEST_OUTPUT/";

    TestAllFiles();
}

RTSUnitTest::~RTSUnitTest()
{

}


void RTSUnitTest::TestAllFiles()
{
    DIR *stdfDir;
    bool testPassed = true;
    string stdfFile;
    string csvFile;
    string filePrefix;
    string fileSuffix;
    struct dirent *ent;
    xStdfFile test_program;
    size_t pos;

    if ((stdfDir = opendir (m_stdf_path.c_str())) != NULL)
    {
        // Load each file and create stats for comparison
        while ((ent = readdir (stdfDir)) != NULL)
        {
//            printf ("Full path: %s\n", ent->d_name);

            // Extract just the prefix
            stdfFile = ent->d_name;
            pos      = stdfFile.find_last_of('.');
            if (pos != string::npos)
            {
                filePrefix = stdfFile.substr(0, pos);
                fileSuffix = stdfFile.substr(pos);

                // Process only the stdf files
                if (fileSuffix == ".std" || fileSuffix == ".stdf")
                {
                    csvFile    = m_output_path + filePrefix + ".csv";

                    // Clear current data and process the STDF file
                    test_program.Cleanup();
                    test_program.SetMergeDupes(false);
                    test_program.ReadFullFile(m_stdf_path + ent->d_name);

                    RTSFile file_writer(&test_program);
                    file_writer.WriteStatsCSV(csvFile);

                    int fail_loc;
                    bool files_same = CompareCSVFiles(m_ref_path+filePrefix+".csv", csvFile, fail_loc);

                    if (files_same)
                        cout << "PASS    " << filePrefix << endl;
                    else
                    {
                        testPassed = false;
                        if (fail_loc)
                            cout << "*FAIL*  " << filePrefix << "   Line num: " << fail_loc << endl;
                        else
                            cout << "*FAIL*  " << filePrefix << endl;
                    }
                }
            }
        }
        if (testPassed)
            cout << "\nALL TESTS PASSED!" << endl;
        else
            cout << "\n*** TESTS FAILED ***" << endl;
        closedir (stdfDir);
    }
    else
    {
        // Could not open directory
        perror ("*** Couldn't open STDF directory ***");
        perror (m_stdf_path.c_str());
    }

    // Restore merge_duplicates setting
//    m_test_program->SetMergeDupes(m_store_merge_dupes);
}


// Compares two CSV files line-by-line, string-wise looking for any differences.
// @fail_loc:  line number of difference
// Returns:   TRUE    for pass
//            FALSE   for fail
bool RTSUnitTest::CompareCSVFiles(const std::string &file_ref, const std::string &file_test, int &fail_loc)
{
//    cout << "Comparing: " << file_ref << " " << file_test << endl;
    string refLine;
    string testLine;
    size_t refDataStart, refTotalSize;
    size_t testDataStart, testTotalSize;
    bool testPassed = true;
    signed int lineCount = 0;
    fail_loc = 0;

    // Open both files and put the indicator at the end so we can get a size
    ifstream inputRef (file_ref.c_str());
    ifstream inputTest(file_test.c_str());

    // Check if files were opened and readable
    if (!inputRef.good() || !inputTest.good())
        return (false);

    // Reference file (fast forward past header)
    while (!inputRef.eof())
    {
        ++lineCount;
        getline(inputRef, refLine);
        if (refLine == "---")
            break;
    }

    // Test file (fast forward past header)
    while (!inputTest.eof())
    {
        getline(inputTest, testLine);
        if (testLine == "---")
            break;
    }

    // Compare file sizes (quick check!)
    refDataStart  = inputRef.tellg();
    testDataStart = inputTest.tellg();

    inputRef.seekg (0, ios::end);
    inputTest.seekg(0, ios::end);

    refTotalSize  = inputRef.tellg();
    testTotalSize = inputTest.tellg();

    // Check for matching filesizes
    if (refTotalSize - refDataStart != testTotalSize - testDataStart)
        testPassed = false;

    // Rewind the files
    inputRef.seekg(refDataStart);
    inputTest.seekg(testDataStart);

    // Compare files line-by-line
    while (testPassed && !inputRef.eof() && !inputTest.eof())
    {
        getline(inputRef,  refLine);
        getline(inputTest, testLine);
        ++lineCount;

        // If line doesn't match: FAIL
        if (testLine != refLine)
        {
            fail_loc = lineCount;
            testPassed = false;
        }
    }

    // Close files
    inputRef.close();
    inputTest.close();

    // Return pass/fail status
    return (testPassed);
}
