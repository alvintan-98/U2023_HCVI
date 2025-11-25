// IMPORT -- ENVISION LIBRARIES ************************************************
#include <TIPattern.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>

using namespace std;

TEST(ConfigVariableAPITest)
{
    IntS iSectionNm = TestProg.GetNumberOfConfigSections();
    StringS sectionName;

    for (IntS ii = 0; ii < iSectionNm; ++ii)
    {
        StringS SecNm = TestProg.GetConfigSectionName(ii);;
        if (SecNm != "datalog")	 	//omit other sections
            continue;
        sectionName = SecNm;
        IntS iConfVarNm = TestProg.GetNumberOfConfigVariables(sectionName);
        for (IntS jj = 0; jj < iConfVarNm; ++jj) {
            StringS varName = TestProg.GetConfigVariableName(sectionName, jj);
            StringS varType = TestProg.GetConfigVariableType(sectionName, varName);
            if (strncmp((const char *)varName, "datalog_", strlen("datalog_")))
                continue;
            CHECK_EQUAL( "datalog", sectionName );

            bool varValBoolTmp;
            IntS varValIntTmp;
            StringS varValStrTmp;
            if (varType == "string") {
                if (TestProg.GetConfigVariableValue(sectionName, varName, varValStrTmp)) {
                    static const char *str_names[] = { "datalog_str1", "datalog_str2" };
                    int found = -1;
                    for (int zz = 0; zz < sizeof(str_names)/sizeof(str_names[0]); zz++)
                        if (varName == str_names[zz])
                            found = zz;
                    CHECK(found >= 0);
                    if (found >= 0) {
                        static const char *str_vals[] = { "Hello", "abcdefg" };
                        CHECK(varValStrTmp == str_vals[found]);
                    }
                }
            }
            else if (varType == "int") {
                if (TestProg.GetConfigVariableValue(sectionName, varName, varValIntTmp)) {
                    static const char *int_names[] = { "datalog_int1", "datalog_int2" };
                    int found = -1;
                    for (int zz = 0; zz < sizeof(int_names)/sizeof(int_names[0]); zz++)
                        if (varName == int_names[zz])
                            found = zz;
                    CHECK(found >= 0);
                    if (found >= 0) {
                        static int int_vals[] = { 103, 18333 };
                        CHECK(varValIntTmp == int_vals[found]);
                    }
                }
            }
            else if (varType == "bool") {
                if (TestProg.GetConfigVariableValue(sectionName, varName, varValBoolTmp)) {
                    static const char *bool_names[] = { "datalog_bool1", "datalog_bool2" };
                    int found = -1;
                    for (int zz = 0; zz < sizeof(bool_names)/sizeof(bool_names[0]); zz++)
                        if (varName == bool_names[zz])
                            found = zz;
                    CHECK(found >= 0);
                    if (found >= 0) {
                        static bool bool_vals[] = { true, false };
                        CHECK(varValBoolTmp == bool_vals[found]);
                    }
                }
            }
        }
    }
}




// ***************************************************************************** 
LOAD_OBJECTS_RUN_ALL("CfgVarAPITest.uno")

