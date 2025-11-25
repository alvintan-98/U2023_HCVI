#include <Unison.h>
#include "AppLib.h"


namespace 
{
    //SPR 187392
    class USRGLOBAL
    {
        private:
            OpVar opvar;
        public:
            USRGLOBAL () { opvar = OpVar::Create("MeasurementValidation"); }
    };
    USRGLOBAL UG;
}

IntS FCall1(IntS Arg1, IntS Arg2, IntS Arg3)
{
  return Arg1 + Arg2 + Arg3;
}

IntS FCall2 (ArrayOfIntS Arg)
{
    return 0;
}

TMResultM Func_OS_PS_TEST(StringS testname) { return TM_PASS; }
TMResultM Func_OS_VDD_TEST(StringS testname) { return TM_PASS; }
TMResultM Func_OS_VDD_PPMU_TEST() { return TM_PASS; }
TMResultM Func_OS_VSS_TEST(StringS testname) { return TM_PASS; }
TMResultM Func_OS_VSS_PPMU_TEST() { return TM_PASS; }
TMResultM Func_FC_VIHL_VDDH(StringS testname)  { return TM_PASS; }
TMResultM Func_DC_IIHL_VDDH_NEW() { return TM_PASS; }
TMResultM Func_DC_IOZHL_VDDH_NEW() { return TM_PASS; }
TMResultM Func_FC_VIHL_VDDL(StringS testname) { return TM_PASS; }
TMResultM Func_FC_IOZ() { return TM_PASS; }
TMResultM Func_IDDQ_Bridge1_Test() { return TM_PASS; }
TMResultM Func_IDDQ_Bridge2_Test() { return TM_PASS; }
TMResultM Func_IDDQ_Test() { return TM_PASS; }
TMResultM Func_POST_OS_PS_TEST(StringS testname) { return TM_PASS; }
TMResultM Func_FC_VOHL_VDDL(StringS testname) { return TM_PASS; }
TMResultM Func_FC_JTAG(StringS testname) { return TM_PASS; }
TMResultM Func_FC_CHAIN(StringS testname) { return TM_PASS; }
TMResultM Func_FC_STUCK(StringS testname) { return TM_PASS; }
TMResultM VCOIN_PWR_OFF_CURR_TEST(StringS testname) { return TM_PASS; }
TMResultM OUT_PMUD_VOLT_TEST() { return TM_PASS; }
TMResultM VSYS_PWR_OFF_CURR_INPUT3P8V_TEST(StringS testname) { return TM_PASS; }
TMResultM VSYS_PWR_OFF_CURR_INPUT5V_TEST(StringS testname) { return TM_PASS; }
TMResultM STATIC_CURR_TEST(StringS testname) { return TM_PASS; }
TMResultM CLASSD_THD_TEST_4096_1K() { return TM_PASS; }
TMResultM CLASSD_INPUT_HIGH_THD_TEST_4096_1K(StringS testname) { return TM_PASS; }
TMResultM CLASSD_POP_TEST() { return TM_PASS; }
TMResultM HKADC_DC_TEST_NEW() { return TM_PASS; }
TMResultM HKADC_STATIC_TEST_NEW() { return TM_PASS; }
TMResultM COULOMETER_NOISE_CONV_CURR_TEST() { return TM_PASS; }
TMResultM FREQ_32KHz_DCM_TEST() { return TM_PASS; }
TMResultM NFC_ON_TEST() { return TM_PASS; }
TMResultM PWR_REAPPLY_TEST() { return TM_PASS; }
TMResultM PMUD_PRE_TRIM_TEST_NEW() { return TM_PASS; }
TMResultM VREF_PRE_TRIM_TEST_NEW() { return TM_PASS; }
TMResultM PMUD_TRIMED_TEST() { return TM_PASS; }
TMResultM VREF_BIAS_VOLT_TEST(StringS testname) { return TM_PASS; }
TMResultM BUCK_VOLT_TEST() { return TM_PASS; }
TMResultM BUCK_VOLT_TEST_w_lib() { return TM_PASS; }
TMResultM LDO_PRE_TRIM_TEST() { return TM_PASS; }
TMResultM AUXDAC0_STATIC_TEST_NEW() { return TM_PASS; }
TMResultM AUXDAC1_STATIC_TEST_NEW() { return TM_PASS; }
TMResultM OTP_WRITE_TEST() { return TM_PASS; }
TMResultM FREQ_19M2Hz_DCM_TEST_STRICT(StringS testname) { return TM_PASS; }
TMResultM FREQ_19M2Hz_DCM_TEST_RELAX(StringS testname) { return TM_PASS; }
TMResultM LDO_LINE_CALC_TEST_NEW() { return TM_PASS; }
TMResultM BUCK_LX_FREQ_TEST() { return TM_PASS; }
TMResultM BUCK_VOLT_PRE_RIPPLE_TEST() { return TM_PASS; }
TMResultM CHIP_ID_TEST() { return TM_PASS; }
TMResultM STATIC_CURR_TEST_POST(StringS testname) { return TM_PASS; }
TMResultM COULO_CAL_CODE_CALC_TEST() { return TM_PASS; }
TMResultM READ_COULO_TRIM_ID_TEST() { return TM_PASS; }
TMResultM COULO_CAL_CODE_BURN_TEST() { return TM_PASS; }
TMResultM COULO_VOLT_OFFSET_CURR_TEST() { return TM_PASS; }
TMResultM JITTER_MEAS_1000ns_TEST() { return TM_PASS; }
TMResultM COULO_Initial_TEST() { return TM_PASS; }
TMResultM PWR_ON_CFG_TEST_NEW() { return TM_PASS; }
TMResultM OPTIMIZE_CFG_CHECK_TEST() { return TM_PASS; }
TMResultM OPTIMIZE_CFG_CHECK_TEST_RPT1() { return TM_PASS; }
TMResultM STANDBY_CURR_RESET_TEST() { return TM_PASS; }
TMResultM READ_TRIM_ID_TEST() { return TM_PASS; }
TMResultM CHIP_STATUS_JUDGE_TEST() { return TM_PASS; }
TMResultM LDO_LED_CHARGER_TEST() { return TM_PASS; }
TMResultM ANALOG_LEAKAGE_TEST_NEW() { return TM_PASS; }
TMResultM FREQ_38M4Hz_DCM_TEST_STRICT(StringS testname) { return TM_PASS; }
TMResultM FREQ_38M4Hz_DCM_TEST_RELAX(StringS testname) { return TM_PASS; }
TMResultM STANDBY_CURR_TEST(StringS testname) { return TM_PASS; }
TMResultM OS_PPMU_LARGE_CAP_PINS_TEST() { return TM_PASS; }
TMResultM SIM_HPD_TEST() { return TM_PASS; }
TMResultM TRIM_RESULT_CHECK_TEST() { return TM_PASS; }
TMResultM BUCK_LDO_LEAK_RESISTER_TEST() { return TM_PASS; }

UTL::EnumM<UTL::TM_RESULT> CalcPWRDiff(UTL::PinML const& PWRPins1, UTL::FloatM const& PWRPins1_Meas, UTL::PinML const& PWRPins3, UTL::FloatM const& PWRPins3_Meas)
{
    return TM_PASS;
}

UTL::EnumM<UTL::TM_RESULT> CalcPWROffset(UTL::PinML const& PWRPins3, UTL::FloatM const& PWRPins3_Meas)
{
    return TM_PASS;
}
