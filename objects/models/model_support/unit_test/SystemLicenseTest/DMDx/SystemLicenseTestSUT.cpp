#include <Unison.h>
#include "unit_test/LtxSutMacros.h"

#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions
#include "UTL_ModelInterface.h"  // for UTL_ProcessEvent

//------------------------------------------------------------------------------
// Test plan for DMDx System Licenses (DIGITAL)
//------------------------------------------------------------------------------
//
// Create DMDx SUT with D96, GX1, and MP1 instruments that uses MTO, SCAN, and DSP features.
// Verify that it fails  if the license_restrictions.xml has 0 license for each feature and a license is required.
// Verify that it passes if the license_restrictions.xml has 0 license for each feature and a license is not required.
// Verify that it passes if the license_restrictions.xml has 1 license for each feature.
// Create err file that has the expected error messages
//
//------------------------------------------------------------------
// Instr Key              Lic PatternSetup             Pattern
// ----- ---------------- --- ------------------------ -------------
// D96   DSP (DspSend)    N   PatternSetupD96DspSend   PatD96DspSend
// D96   DSP (DspCapt)    N   PatternSetupD96DspCapt   PatD96DspCapt
// D96   DSP (RegSend)    N   -- not supported --
// D96   SCAN             N   PatternSetupD96Scan      PatD96Scan   
// D96   MTO              Y   PatternSetupD96MTO       N/A          
//
// GX1   DSP (DspSend)    Y   PatternSetupGX1DspSend   PatGX1DspSend
// GX1   DSP (DspCapt)    Y   PatternSetupGX1DspCapt   PatGX1DspCapt
// GX1   DSP (RegSend)    Y   PatternSetupGX1RegSend   PatGX1RefSend
// GX1   SCAN             Y   PatternSetupGX1Scan      PatGX1Scan   
// GX1   MTO              Y   PatternSetupGX1MTO       N/A          
//
// MP1   DSP (DspSend)    N   -- not supported --
// MP1   DSP (DspCapt)    Y   PatternSetupMP1DspCapt   PatMP1DspCapt
// MP1   DSP (RegSend)    N   -- not supported --
// MP1   SCAN             N   -- not supported --
// MP1   MTO              Y   PatternSetupMP1MTO       N/A          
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
    // D96 Dsp Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96DspSend");
        CHECK(utso.Valid());

        PinML parSendPins ("D96_P11+D96_P12+D96_P13+D96_P14+D96_P15");
        StringS sendName("parSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(parSendPins, sendName, DspMaxWords);
        DIGITAL.LoadSend (sendName, dspData);
        DIGITAL.StartSend(sendName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatD96DspSend"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // D96 Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96DspCapt");
        CHECK(utso.Valid());

        PinML captPins("D96_P27+D96_P28+D96_P29+D96_P30+D96_P31");
        StringS captName("parCaptRef");
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, DspMaxWords);
        DIGITAL.StartCapture(captName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatD96DspCapt"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // D96 Reg Send not supported
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // D96 Scan
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96Scan");
        CHECK(utso.Valid());

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatD96Scan"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // D96 MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96MTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_D96");
        bitMap.Reset();
        DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
        DigitalBISTDataStruct bistDataStruct;
        bistDataStruct.Stat = DigitalBISTStatusDone;

        // Expect license error message
        DIGITAL.ProcessMemoryBISTData (bistDataStruct, bitMap, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0, Result0Fails);
    }

    //--------------------------------------------------------------------------
    // GX1 Dsp Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1DspSend");
        CHECK(utso.Valid());

        PinML parSendPins ("GX1_P11+GX1_P12+GX1_P13+GX1_P14+GX1_P15");
        StringS sendName("parSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(parSendPins, sendName, DspMaxWords);
        DIGITAL.LoadSend (sendName, dspData);
        DIGITAL.StartSend(sendName);

        // Expect license error message
        DIGITAL.TestPattern(StringS("PatGX1DspSend"), false, TM_FAIL);
    }

    //--------------------------------------------------------------------------
    // GX1 Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1DspCapt");
        CHECK(utso.Valid());

        PinML captPins("GX1_P27+GX1_P28+GX1_P29+GX1_P30+GX1_P31");
        StringS captName("parCaptRef");
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, DspMaxWords);
        DIGITAL.StartCapture(captName);

        // Expect license error message
        DIGITAL.TestPattern(StringS("PatGX1DspCapt"), false, TM_FAIL);
    }

    //--------------------------------------------------------------------------
    // GX1 Reg Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1RegSend");
        CHECK(utso.Valid());

        PinML regSendPins ("GX1_P00+GX1_P02+GX1_P04+GX1_P06+GX1_P08+GX1_P10+GX1_P12+GX1_P14");
        StringS regSendName("regSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(regSendPins, regSendName, DspMaxWords);
        DIGITAL.LoadSend (regSendName, dspData);
        DIGITAL.StartSend(regSendName);

        // Expect license error message
        DIGITAL.TestPattern(StringS("PatGX1RegSend"), false, TM_FAIL);
    }

    //--------------------------------------------------------------------------
    // GX1 Scan
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1Scan");
        CHECK(utso.Valid());

        // Expect license error message
        DIGITAL.TestPattern(StringS("PatGX1Scan"), false, TM_FAIL);
    }

    //--------------------------------------------------------------------------
    // GX1 MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1MTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_GX1");
        bitMap.Reset();
        DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
        DigitalBISTDataStruct bistDataStruct;
        bistDataStruct.Stat = DigitalBISTStatusDone;

        // Expect license error message
        DIGITAL.ProcessMemoryBISTData (bistDataStruct, bitMap, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0, Result0Fails);
    }

    //--------------------------------------------------------------------------
    // MP1 Dsp Send not supported
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // MP1 Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupMP1DspCapt");
        CHECK(utso.Valid());

        PinML captPins("PG_A_SE");
        StringS captName("cref0_patA_se");
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, 24);
        DIGITAL.StartCapture(captName);

        // Expect license error message
        DIGITAL.TestPattern(StringS("PatMP1DspCapt"), false, TM_FAIL);
    }

    //--------------------------------------------------------------------------
    // MP1 Reg Send not supported
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // MP1 MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupMP1MTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_MP1");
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
    // D96 Dsp Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96DspSend");
        CHECK(utso.Valid());

        PinML parSendPins ("D96_P11+D96_P12+D96_P13+D96_P14+D96_P15");
        StringS sendName("parSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(parSendPins, sendName, DspMaxWords);
        DIGITAL.LoadSend (sendName, dspData);
        DIGITAL.StartSend(sendName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatD96DspSend"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // D96 Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96DspCapt");
        CHECK(utso.Valid());

        PinML captPins("D96_P27+D96_P28+D96_P29+D96_P30+D96_P31");
        StringS captName("parCaptRef");
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, DspMaxWords);
        DIGITAL.StartCapture(captName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatD96DspCapt"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // D96 Reg Send not supported
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // D96 Scan
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96Scan");
        CHECK(utso.Valid());

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatD96Scan"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // D96 MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupD96MTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_D96");
        bitMap.Reset();
        DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
        DigitalBISTDataStruct bistDataStruct;
        bistDataStruct.Stat = DigitalBISTStatusDone;

        // Expect no license error message
        DIGITAL.ProcessMemoryBISTData (bistDataStruct, bitMap, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0, Result0Fails);
    }

    //--------------------------------------------------------------------------
    // GX1 Dsp Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1DspSend");
        CHECK(utso.Valid());

        PinML parSendPins ("GX1_P11+GX1_P12+GX1_P13+GX1_P14+GX1_P15");
        StringS sendName("parSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(parSendPins, sendName, DspMaxWords);
        DIGITAL.LoadSend (sendName, dspData);
        DIGITAL.StartSend(sendName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatGX1DspSend"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // GX1 Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1DspCapt");
        CHECK(utso.Valid());

        PinML captPins("GX1_P01+GX1_P27+GX1_P28+GX1_P29+GX1_P30+GX1_P31");
        StringS captName("parCaptRef");
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, DspMaxWords);
        DIGITAL.StartCapture(captName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatGX1DspCapt"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // GX1 Reg Send
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1RegSend");
        CHECK(utso.Valid());

        PinML regSendPins ("GX1_P00+GX1_P02+GX1_P04+GX1_P06+GX1_P08+GX1_P10+GX1_P12+GX1_P14");
        StringS regSendName("regSendRef");
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelSend(regSendPins, regSendName, DspMaxWords);
        DIGITAL.LoadSend (regSendName, dspData);
        DIGITAL.StartSend(regSendName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatGX1RegSend"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // GX1 Scan
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1Scan");
        CHECK(utso.Valid());

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatGX1Scan"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // GX1 MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupGX1MTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_GX1");
        bitMap.Reset();
        DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
        DigitalBISTDataStruct bistDataStruct;
        bistDataStruct.Stat = DigitalBISTStatusDone;

        // Expect no license error message
        DIGITAL.ProcessMemoryBISTData (bistDataStruct, bitMap, COLLECT_RESET, FrameDescriptorLargeXYMQ, 0, Result0Fails);
    }

    //--------------------------------------------------------------------------
    // MP1 Dsp Send not supported
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // MP1 Dsp Capt
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupMP1DspCapt");
        CHECK(utso.Valid());

        PinML captPins("PG_A_SE");
        StringS captName("cref0_patA_se");
        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, captName, 24);
        DIGITAL.StartCapture(captName);

        // Expect no license error message
        DIGITAL.TestPattern(StringS("PatMP1DspCapt"), false, TM_PASS);
    }

    //--------------------------------------------------------------------------
    // MP1 Reg Send not supported
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    // MP1 MTO
    //--------------------------------------------------------------------------
    {
        UnitTestSetupObjects utso("PatternSetupMP1MTO");
        CHECK(utso.Valid());

        BitMap bitMap("MemoryBitMap1");
        bitMap.SetMemoryDescriptor("MemoryDescriptor_MP1");
        bitMap.Reset();
        DigitalMemoryResultM Result0Fails = DIGITAL_MEM_PASS;
        DigitalBISTDataStruct bistDataStruct;
        bistDataStruct.Stat = DigitalBISTStatusDone;

        // Expect no license error message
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
