#pragma once

#include <string>

// Forward declarations


class RTSUnitTest
{
private:
    std::string     m_path;                 ///< Directory containing STDF reference files
    std::string     m_stdf_path;
    std::string     m_ref_path;
    std::string     m_output_path;
    bool            m_store_merge_dupes;    ///< Store merge duplicates setting

public:
//    RTSUnitTest(MainWindow *frame, TesterObjectsStruct *evxa, xTestProgram *test_program, RTSPrefs *prefs);
    RTSUnitTest();
   ~RTSUnitTest();

    void TestAllFiles();                        ///< Load and compare results from all STDF files

    bool CompareCSVFiles(const std::string &file_ref, const std::string &file_test, int &fail_loc); ///< Are the results the same? (TRUE)
    void SetFilePath    (const std::string &path) {m_path = path;};
};
