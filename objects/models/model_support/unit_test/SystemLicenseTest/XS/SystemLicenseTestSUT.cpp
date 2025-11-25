#include <Unison.h>
#include "unit_test/LtxSutMacros.h"

#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions
#include "UTL_ModelInterface.h"  // for UTL_ProcessEvent

//------------------------------------------------------------------------------
// Test plan for XS System Licenses (DIGITAL)
//------------------------------------------------------------------------------
//
// Create SUT with FX instruments that uses MTO, SCAN, and DSP features.
// Verify that it fails  if the license_restrictions.xml has 0 license for each feature and a license is required.
// Verify that it passes if the license_restrictions.xml has 1 license for each feature.
// Create err file that has the expected error messages
//
//--------------------------------------------------------------
// Instr Key              PatternSetup             Pattern
// ----- ---------------- ------------------------ -------------
// FX    DSP (DspSend)    PatternSetupDspSend      PatDspSend
// FX    DSP (DspCapt)    PatternSetupDspCapt      PatDspCapt
// FX    DSP (RegSend)    PatternSetupRegSend      PatRegSend
// FX    SCAN             PatternSetupScan         PatScan
// FX    MTO              PatternSetupMTO          N/A
//
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
namespace {

    //--------------------------------------------------------------------------
    // Reused constants
    //--------------------------------------------------------------------------

    const DigitalBISTStatusM DigitalBISTStatusDone(DIGITAL_BIST_DONE);
    const UnsignedS DspMaxWords = 100;

    const StringS FrameDescriptorLargeXYMQ = 
        "   X7,   X6,   X5,   X4,   X3,   X2,   X1,   X0,   Y7,   Y6,   Y5,   Y4,   Y3,   Y2,   Y1,   Y0,"
        "   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,   NA,"
        "  M31,  M30,  M29,  M28,  M27,  M26,  M25,  M24,  M23,  M22,  M21,  M20,  M19,  M18,  M17,  M16,"
        "  M15,  M14,  M13,  M12,  M11,  M10,   M9,   M8,   M7,   M6,   M5,   M4,   M3,   M2,   M1,   M0,"
        "   NA  Q254, Q253, Q252, Q251, Q250, Q249, Q248, Q247, Q246, Q245, Q244, Q243, Q242, Q241, Q240,"
        " Q239, Q238, Q237, Q236, Q235, Q234, Q233, Q232, Q231, Q230, Q229, Q228, Q227, Q226, Q225, Q224,"
        " Q223, Q222, Q221, Q220, Q219, Q218, Q217, Q216, Q215, Q214, Q213, Q212, Q211, Q210, Q209, Q208," 
        " Q207, Q206, Q205, Q204, Q203, Q202, Q201, Q200, Q199, Q198, Q197, Q196, Q195, Q194, Q193, Q192,"
        " Q191, Q190, Q189, Q188, Q187, Q186, Q185, Q184, Q183, Q182, Q181, Q180, Q179, Q178, Q177, Q176," 
        " Q175, Q174, Q173, Q172, Q171, Q170, Q169, Q168, Q167, Q166, Q165, Q164, Q163, Q162, Q161, Q160," 
        " Q159, Q158, Q157, Q156, Q155, Q154, Q153, Q152, Q151, Q150, Q149, Q148, Q147, Q146, Q145, Q144," 
        " Q143, Q142, Q141, Q140, Q139, Q138, Q137, Q136, Q135, Q134, Q133, Q132, Q131, Q130, Q129, Q128," 
        " Q127, Q126, Q125, Q124, Q123, Q122, Q121, Q120, Q119, Q118, Q117, Q116, Q115, Q114, Q113, Q112," 
        " Q111, Q110, Q109, Q108, Q107, Q106, Q105, Q104, Q103, Q102, Q101, Q100,  Q99,  Q98,  Q97,  Q96,"  
        "  Q95,  Q94,  Q93,  Q92,  Q91,  Q90,  Q89,  Q88,  Q87,  Q86,  Q85,  Q84,  Q83,  Q82,  Q81,  Q80,"  
        "  Q79,  Q78,  Q77,  Q76,  Q75,  Q74,  Q73,  Q72,  Q71,  Q70,  Q69,  Q68,  Q67,  Q66,  Q65,  Q64,"  
        "  Q63,  Q62,  Q61,  Q60,  Q59,  Q58,  Q57,  Q56,  Q55,  Q54,  Q53,  Q52,  Q51,  Q50,  Q49,  Q48,"  
        "  Q47,  Q46,  Q45,  Q44,  Q43,  Q42,  Q41,  Q40,  Q39,  Q38,  Q37,  Q36,  Q35,  Q34,  Q33,  Q32," 
        "  Q31,  Q30,  Q29,  Q28,  Q27,  Q26,  Q25,  Q24,  Q23,  Q22,  Q21,  Q20,  Q19,  Q18,  Q17,  Q16,"
        "  Q15,  Q14,  Q13,  Q12,  Q11,  Q10,   Q9,   Q8,   Q7,   Q6,   Q5,   Q4,   Q3,   Q2,   Q1,   Q0 ";

    //--------------------------------------------------------------------------
    // Reused variables
    //--------------------------------------------------------------------------
    UnsignedM1D dspData(DspMaxWords, 0);

    //--------------------------------------------------------------------------
    // Reused classes
    //--------------------------------------------------------------------------

    class LicenseRestriction
    {
    public:
        LicenseRestriction(int count)
        {
            IMPORT_UT_CONTEXT();

            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
                fprintf(fp, "  <feature name=\"SCAN\" count=\"%d\"/>\n", count);
                fprintf(fp, "  <feature name=\"MTO\" count=\"%d\"/>\n", count);
                fprintf(fp, "  <feature name=\"DSP\" count=\"%d\"/>\n", count);
                fprintf(fp, "</root>\n");
                fclose(fp);

                // Load the new FNE license restriction file:
                try
                {
                    stgcore::Licensing::LoadLicenseRestrictions("./");
                }
                catch(std::exception &e)
                {
                    std::cout << "Exception for LTXC::Licensing::LoadLicenseRestrictions() " << e.what() << std::endl;
                    CHECK(false);
                }
            }
        }

        ~LicenseRestriction()
        {
            system("/bin/rm -f license_restrictions.xml");
        }
    };

}; // end namespace

//------------------------------------------------------------------------------
TEST(SystemLicenseTest_LicCount_0)
{
    LicenseRestriction licenseRestriction(0);

    //--------------------------------------------------------------------------
    // FX Dsp Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupDspSend");
        CHECK(utso.Valid());

        PinML parSendPins("P19+P18+P17+P16+P03+P02+P01+P00");
        StringS sendName = "parSendRef";
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(parSendPins, sendName, DspMaxWords); // Expect license error message
        DIGITAL.LoadSend(sendName,  dspData);                           // no error message
        DIGITAL.StartSend(sendName);                                    // no error message
        DIGITAL.TestPattern(StringS("PatDspSend"), false, TM_FAIL);
        DIGITAL.ClearAllSends();                                        // no error message
        DIGITAL.ClearAllCaptures();
    }

    //--------------------------------------------------------------------------
    // FX Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupDspCapt");
        CHECK(utso.Valid());

        PinML captPins("P19+P18+P17+P16+P03+P02+P01+P00");
        StringS captName("parCaptRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, DspMaxWords); // Expect license error message
        DIGITAL.StartCapture(captName);                                 // Expect license error message
        DIGITAL.TestPattern(StringS("PatDspCapt"), false, TM_FAIL);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();                                     // Expect license error message
    }

    //--------------------------------------------------------------------------
    // FX Reg Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupRegSend");
        CHECK(utso.Valid());

        PinML regSendPins ("P19+P18+P17+P16+P03+P02+P01+P00");
        StringS regSendName("regSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(regSendPins, regSendName, DspMaxWords); // Expect license error message
        DIGITAL.LoadSend (regSendName, dspData);                           // Expect license error message
        DIGITAL.StartSend(regSendName);                                    // Expect license error message
        DIGITAL.TestPattern(StringS("PatRegSend"), false, TM_FAIL);
        DIGITAL.ClearAllSends();                                           // Expect license error message
        DIGITAL.ClearAllCaptures();
    }

    //--------------------------------------------------------------------------
    // FX Scan
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupScan");
        CHECK(utso.Valid());
        
        DIGITAL.TestPattern(StringS("PatScan"), false, TM_FAIL); // Expect license error message
    }

    //--------------------------------------------------------------------------
    // FX MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupMTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_FX");
        bitMap.Reset();
        DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
        DigitalBISTDataStruct bistDataStruct;
        bistDataStruct.Stat = DigitalBISTStatusDone;

        // Expect license error message
        DIGITAL.ProcessMemoryBISTData (bistDataStruct, bitMap, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0, Result0Fails);
    }
}

//------------------------------------------------------------------------------
TEST(SystemLicenseTest_LicCount_1)
{
    LicenseRestriction licenseRestriction(1);

    //--------------------------------------------------------------------------
    // FX Dsp Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupDspSend");
        CHECK(utso.Valid());

        // Expect no error messages
        PinML parSendPins("P19+P18+P17+P16+P03+P02+P01+P00");
        StringS sendName = "parSendRef";
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(parSendPins, sendName, DspMaxWords);
        DIGITAL.LoadSend(sendName,  dspData);
        DIGITAL.StartSend(sendName);
        DIGITAL.TestPattern(StringS("PatDspSend"), false, TM_FAIL);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    //--------------------------------------------------------------------------
    // FX Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupDspCapt");
        CHECK(utso.Valid());

        // Expect no error messages
        PinML captPins("P19+P18+P17+P16+P03+P02+P01+P00");
        StringS captName("parCaptRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, DspMaxWords);
        DIGITAL.StartCapture(captName);
        DIGITAL.TestPattern(StringS("PatDspCapt"), false, TM_FAIL);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    //--------------------------------------------------------------------------
    // FX Reg Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupRegSend");
        CHECK(utso.Valid());

        // Expect no error messages
        PinML regSendPins ("P19+P18+P17+P16+P03+P02+P01+P00");
        StringS regSendName("regSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(regSendPins, regSendName, DspMaxWords);
        DIGITAL.LoadSend (regSendName, dspData);
        DIGITAL.StartSend(regSendName);
        DIGITAL.TestPattern(StringS("PatRegSend"), false, TM_FAIL);
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    //--------------------------------------------------------------------------
    // FX Scan
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupScan");
        CHECK(utso.Valid());
        
        // Expect no error messages
        DIGITAL.TestPattern(StringS("PatScan"), false, TM_FAIL);
    }

    //--------------------------------------------------------------------------
    // FX MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupMTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_FX");
        bitMap.Reset();
        DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
        DigitalBISTDataStruct bistDataStruct;
        bistDataStruct.Stat = DigitalBISTStatusDone;

        // Expect no error messages
        DIGITAL.ProcessMemoryBISTData (bistDataStruct, bitMap, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0, Result0Fails);
    }
}


//------------------------------------------------------------------------------
bool SetupForTests()
{
    SetUnitTestCheckAdvisory(true);
    UTL_ProcessEvent(UTL_PRE_LOAD_EVENT);
    UTL_ProcessEvent(UTL_START_TEST_EVENT);
    return true;
}

//------------------------------------------------------------------------------
bool PresetupPattern()
{
    CompilePatterns("SystemLicenseTestSUT.una");
    return true;
}

//------------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("SystemLicenseTestSUT.una", PresetupPattern, SetupForTests);

