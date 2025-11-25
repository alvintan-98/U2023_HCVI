using UTL;

void Connect_pin(PinML TestPins) {
{
   if (TestPins.VerifyBasicTypes(PINTYPE_POWER_PIN))
       VI.Connect(TestPins, VI_TO_DUT, VI_MODE_REMOTE);
   else if (TestPins.VerifyBasicTypes(PINTYPE_DIGITAL_PIN))
       DIGITAL.Connect(TestPins, DIGITAL_DCL_TO_DUT);
}
