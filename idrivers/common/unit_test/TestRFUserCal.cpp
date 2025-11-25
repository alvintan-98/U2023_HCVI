////////////////////////////////////////////////////////
// Unit test for RFUserCal Object
///////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include "dev/UTLDriverManager.h"

using namespace UTL; 

bool PreSetup(void)
{
    return true;
}

TEST(Single)
{
    printf("##### Single ##################################################\n");

	system("rm -f RF_*.s2p");
    system("cp RFUserCalSample.s2p RF_5.s2p");
    system("chmod 666 RF_5.s2p");

    PinML su1_rfsrc = "pinsrc12";      // S1= @RF32_1      S2= @RF32_2
    PinM su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6
    
    RFUserCal cal(su1_rfsrc);
    const char * s2pFile(".");
    
    for (int i = 0; i < su1_rfsrc.GetNumPins(); i++)
        {
            for (SiteIter s = ActiveSites.Begin(); ! s.End(); ++s) 
                {
                    int p_index = i;
                    SITE curSite = *s;

                    printf("Site %d  Pin index %d\n", curSite, p_index);
                    
                    double frequency = 5e7;
                    double realSample = 3.0;
                    double imagSample = 4.0;
                    cal.SetReal(curSite, p_index, frequency, RF_S21, realSample);
                    cal.SetImaginary(curSite,p_index, frequency, RF_S21, imagSample);
                    
                    printf("Write in RI format\n");
                    cal.Write(s2pFile, RF_RI);
                    
                    CHECK(realSample == cal.GetReal (curSite, p_index, frequency, RF_S21));
                    CHECK(imagSample == cal.GetImaginary(curSite, p_index, frequency, RF_S21));
                    
                    
                    RFUserCal cal2 (su2_rfmsr);
                    RFUserCal cal3 (su2_rfmsr);
                    RFUserCal cal4 (su2_rfmsr);

                    printf("Load, then write in MA format\n");
                    //loads RF_5.s2p
                    cal2.Load(s2pFile);
                    
                    //re-write RF_5.s2p, but in MA format
                    cal2.Write(s2pFile, RF_MA);

                    printf("Load MA, then write in RF format\n");

                    //load the MA version in cal3
                    cal3.Load(s2pFile);

                    //write back into RI
                    cal3.Write(s2pFile, RF_RI);
                    
                    cal4.Load(s2pFile);

                    //check that the values from the original (cal2) and ma-converted (cal3) objects are the same
                    printf("Check values in original\n");
                    CHECK_CLOSE(cal2.GetAngle(curSite, p_index, frequency, RF_S21), cal3.GetAngle(curSite,p_index, frequency, RF_S21), .1);
                    CHECK_CLOSE(cal2.GetReal(curSite, p_index, frequency, RF_S21), cal3.GetReal(curSite,p_index, frequency, RF_S21), .1);

                    printf("Check MA values\n");
                    CHECK_CLOSE(cal3.GetRIPair(curSite, p_index, frequency, RF_S11), cal4.GetRIPair(curSite, p_index, frequency, RF_S11), .1);
                    CHECK_CLOSE(cal3.GetImaginary(curSite, p_index, frequency, RF_S22), cal4.GetImaginary(curSite,p_index, frequency, RF_S22), .1);

                    printf("Check more RI data\n");
                    FloatS1D riPair = cal2.GetRIPair(curSite,p_index, frequency, RF_S21);
                    FloatS1D maPair = cal2.GetMAPair(curSite, p_index, frequency, RF_S21);
                    
                    CHECK (cal2.GetReal(curSite,p_index,frequency, RF_S21) == riPair[0]);
                    CHECK (cal2.GetImaginary(curSite,p_index,frequency, RF_S21) == riPair[1]);
 
                    CHECK(cal2.GetMagnitude(curSite, p_index, frequency, RF_S21) == maPair[0]);
                    CHECK(cal2.GetAngle(curSite, p_index, frequency, RF_S21) == maPair[1]);

                    break;
                }
        }

		system("rm -f RF_*.s2p");
}

TEST(MuxMode)
{
    printf("##### MuxMode ##################################################\n");

	system("rm -f RF_*.s2p");
    system("cp RFUserCalSample.s2p RF_5_2.s2p");
    system("chmod 666 RF_5_2.s2p");

    PinML su1_rfsrc = "pinsrc12";      // S1= @RF32_1      S2= @RF32_2
    PinM su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6
    
    RFUserCal cal(su1_rfsrc);
    const char * s2pFile(".");
    
    for (int i = 0; i < su1_rfsrc.GetNumPins(); i++)
        {
            for (SiteIter s = ActiveSites.Begin(); ! s.End(); ++s) 
                {
                    int p_index = i;
                    SITE curSite = *s;

                    printf("Site %d  Pin index %d\n", curSite, p_index);
                    
                    double frequency = 5e7;
                    double realSample = 3.0;
                    double imagSample = 4.0;
                    cal.SetReal(curSite, p_index, frequency, RF_S21, realSample);
                    cal.SetImaginary(curSite,p_index, frequency, RF_S21, imagSample);
                    
                    printf("Write in RI format\n");
                    cal.Write(s2pFile, RF_RI);
                    
                    CHECK(realSample == cal.GetReal (curSite, p_index, frequency, RF_S21));
                    CHECK(imagSample == cal.GetImaginary(curSite, p_index, frequency, RF_S21));
                    
                    
                    RFUserCal cal2 (su2_rfmsr, 4);
                    RFUserCal cal3 (su2_rfmsr, 4);
                    RFUserCal cal4 (su2_rfmsr, 4);

                    cal2.SelectMuxLine(2);
                    //FROG don't like this test anymore
                    //cal3.SelectMuxLine(3);
                    cal3.SelectMuxLine(2);
                    //                    cal4.SelectMuxLine(4);
                    cal4.SelectMuxLine(2);

                    printf("Load, then write in MA format\n");
                    //loads RF_5_2.s2p
                    cal2.Load(s2pFile);
                    
                    //re-write RF_5_2.s2p, but in MA format
                    cal2.Write(s2pFile, RF_MA);

                    printf("Load MA, then write in RF format\n");

                    //load the MA version in cal3
                    cal3.Load(s2pFile);

                    //write back into RI
                    cal3.Write(s2pFile, RF_RI);
                    
                    cal4.Load(s2pFile);

                    //check that the values from the original (cal2) and ma-converted (cal3) objects are the same
                    printf("Check values in original\n");
                    CHECK_CLOSE(cal2.GetAngle(curSite, p_index, frequency, RF_S21), cal3.GetAngle(curSite,p_index, frequency, RF_S21), .1);
                    CHECK_CLOSE(cal2.GetReal(curSite, p_index, frequency, RF_S21), cal3.GetReal(curSite,p_index, frequency, RF_S21), .1);

                    // check a different mux line.  should be zero.
                    printf("Check values in different mux line, should error\n");
                    cal2.SelectMuxLine(1);
                    CHECK_CLOSE(cal2.GetAngle(curSite, p_index, frequency, RF_S21), 0.0, .1);
                    CHECK_CLOSE(cal2.GetReal(curSite, p_index, frequency, RF_S21), 0.0, .1);
                    cal2.SelectMuxLine(2);  // put it back

                    // check cal3...
                    printf("Check MA values\n");
                    CHECK_CLOSE(cal3.GetRIPair(curSite, p_index, frequency, RF_S11), cal4.GetRIPair(curSite, p_index, frequency, RF_S11), .1);
                    CHECK_CLOSE(cal3.GetImaginary(curSite, p_index, frequency, RF_S22), cal4.GetImaginary(curSite,p_index, frequency, RF_S22), .1);

                    // cal4 should be 0 with different mux line
                    printf("Another test with different mux line\n");
                    cal4.SelectMuxLine(3);
                    CHECK_CLOSE(0.0, cal4.GetRIPair(curSite, p_index, frequency, RF_S11), .1);
                    CHECK_CLOSE(0.0, cal4.GetImaginary(curSite,p_index, frequency, RF_S22), .1);
                    cal4.SelectMuxLine(2);  //put it back

                    printf("Check more RI data\n");
  
                    FloatS1D riPair = cal2.GetRIPair(curSite,p_index, frequency, RF_S21);
                    FloatS1D maPair = cal2.GetMAPair(curSite, p_index, frequency, RF_S21);
                    
                    CHECK (cal2.GetReal(curSite,p_index,frequency, RF_S21) == riPair[0]);
                    CHECK (cal2.GetImaginary(curSite,p_index,frequency, RF_S21) == riPair[1]);
 
                    CHECK(cal2.GetMagnitude(curSite, p_index, frequency, RF_S21) == maPair[0]);
                    CHECK(cal2.GetAngle(curSite, p_index, frequency, RF_S21) == maPair[1]);

                    break;
                }
        }

		system("rm -f RF_*.s2p");
}

TEST(Errors)
{
    printf("##### Errors ##################################################\n");

    PinML su1_rfsrc = "pinsrc12";      // S1= @RF32_1      S2= @RF32_2
    PinM su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6
    const char * s2pFile(".");
    system("rm -f RF_*.s2p");
    system("cp RFUserCalSample.s2p RF_5.s2p");
    system("chmod 666 RF_5.s2p");
    
    printf("Null pin list\n");
    RFUserCal calErr (UTL_VOID);

    printf("Bogus path for load\n");
    RFUserCal calErr2 (su1_rfsrc);
    calErr2.Load("./randomPathforError/");

    printf("Bogus path for write\n");
    RFUserCal calErr3 (su2_rfmsr);
    calErr3.Load(s2pFile);
    calErr3.Write("./randomPathforError/", RF_MA);

    printf("Invalid index values\n");
    // Bogus index
    //float real1;
    /*real1 =*/ calErr3.GetReal(SITE_1, -5, 5e7, RF_S11);
    /*real1 =*/ calErr3.GetImaginary(SITE_1, 0, 150, RF_S11);

    printf("Invalid mux line, default size\n");
    calErr3.SelectMuxLine(2);

    printf("Invalid mux line, specified size\n");
    // Bogus mux line, specified size
    RFUserCal calErr4(su1_rfsrc, 4);
    calErr3.SelectMuxLine(5);

    printf("Illegal mux line values\n");
    calErr3.SelectMuxLine(0);
    calErr3.SelectMuxLine(-1);
    
    printf("Passing wrong number of bools for facing_rf_port\n");
    //facing_rf_port should be the same number as the pins passed, in this case, 2
    RFUserCal uCalWrongBoolS1D (su2_rfmsr, 1, BoolS1D (4, true));

}

    
TEST(SPR_160160)
{
    printf("##### Frequency Units ##################################################\n");

	system("rm -f RF_*.s2p");
    system("cp RFUserCalSample.s2p RF_5.s2p");
    system("chmod 666 RF_5.s2p");

    PinML su1_rfsrc = "pinsrc12";      // S1= @RF32_1      S2= @RF32_2
    PinM su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6
    
    RFUserCal calHz(su2_rfmsr);
	RFUserCal calKHz(su2_rfmsr);
	RFUserCal calMHz(su2_rfmsr);
	RFUserCal calGHz(su2_rfmsr);
    const char * s2pFile(".");
    
    double frequency = 5e7;
	int p_index =0;

	calHz.Load(s2pFile);
	double realSample = calHz.GetReal (SITE_1, p_index, frequency, RF_S21);
	double imagSample = calHz.GetImaginary(SITE_1, p_index, frequency, RF_S21);
    printf("Read from calfile at 50MHz: S21 Real: %f, S21 Imag: %f \n", realSample, imagSample);
		                	                    		                	                    
    system("rm -f RF_*.s2p");
    system("cp RFUserCalSampleKHz.s2p RF_5.s2p");
    system("chmod 666 RF_5.s2p");
                    
	calKHz.Load(s2pFile);
	double realKHzSample = calKHz.GetReal (SITE_1, p_index, frequency, RF_S21);
	double imagKHzSample = calKHz.GetImaginary(SITE_1, p_index, frequency, RF_S21);
	printf("Read from KHz calfile at 50MHz: S21 Real: %f, S21 Imag: %f \n", realKHzSample, imagKHzSample);

	CHECK(realKHzSample == realSample);
	CHECK(imagKHzSample == imagSample);

	system("rm -f RF_*.s2p");
	system("cp RFUserCalSampleMHz.s2p RF_5.s2p");
	system("chmod 666 RF_5.s2p");

	calMHz.Load(s2pFile);
	double realMHzSample = calMHz.GetReal (SITE_1, p_index, frequency, RF_S21);
	double imagMHzSample = calMHz.GetImaginary(SITE_1, p_index, frequency, RF_S21);
	printf("Read from MHz calfile at 50MHz: S21 Real: %f, S21 Imag: %f \n", realMHzSample, imagMHzSample);

	CHECK(realMHzSample == realSample);
	CHECK(imagMHzSample == imagSample);

	system("rm -f RF_*.s2p");
	system("cp RFUserCalSampleGHz.s2p RF_5.s2p");
	system("chmod 666 RF_5.s2p");

	calGHz.Load(s2pFile);
	double realGHzSample = calGHz.GetReal (SITE_1, p_index, frequency, RF_S21);
	double imagGHzSample = calGHz.GetImaginary(SITE_1, p_index, frequency, RF_S21);
	printf("Read from GHz calfile at 50MHz: S21 Real: %f, S21 Imag: %f \n", realGHzSample, imagGHzSample);

	CHECK(realGHzSample == realSample);
	CHECK(imagGHzSample == imagSample);
	
	system("rm -f RF_*.s2p");
	                    
}

TEST(S2PDIR) //as per SPR168343
{

    printf("##### S2P Direction ####################################################\n");

   //RF_5 and RF_6 files are the exact same to make testing easier
    system("rm -f RF_*.s2p");
    system("cp RFUserCalSample.s2p RF_5.s2p");
    system("chmod 666 RF_5.s2p");
     
    system("cp RFUserCalSample.s2p RF_6.s2p");
    system("chmod 666 RF_5.s2p");

    double frequency = 5e7;
    int p_index =0;

    PinML su1_rfsrc = "pinsrc12";      // S1= @RF32_1      S2= @RF32_2
    PinM su2_rfmsr("pinmsr56");      // S1= @RF32_5      S2= @RF32_6
    
    RFUserCal ucal(su2_rfmsr);
    RFUserCal ucal_inverted (su2_rfmsr, 1, false);
    const char * s2pFile(".");
    
    ucal.Load(s2pFile);
    ucal_inverted.Load (s2pFile);
    
    double realSampleS11 = ucal.GetReal (SITE_1, p_index, frequency, RF_S11);
    double imagSampleS11 = ucal.GetImaginary(SITE_1, p_index, frequency, RF_S11);
    
    double realSample_invS22 = ucal_inverted.GetReal (SITE_1, p_index, frequency, RF_S22);
    double imagSample_invS22 = ucal_inverted.GetImaginary(SITE_1, p_index, frequency, RF_S22);
    
    double realSampleS21 = ucal.GetReal (SITE_1, p_index, frequency, RF_S21);
    double imagSampleS21 = ucal.GetImaginary(SITE_1, p_index, frequency, RF_S21);
    
    double realSample_invS12 = ucal_inverted.GetReal (SITE_1, p_index, frequency, RF_S12);
    double imagSample_invS12 = ucal_inverted.GetImaginary(SITE_1, p_index, frequency, RF_S12);
    

    //we use CHECK_CLOSE to avoid comparing very precise doubles with equals
    CHECK_CLOSE (realSampleS21 , realSample_invS12, .00001);
    CHECK_CLOSE (imagSampleS21, imagSample_invS12, .00001);
    
    CHECK_CLOSE (realSampleS11, realSample_invS22, .00001);
    CHECK_CLOSE (imagSampleS11 , imagSample_invS22, .00001);
    
    
    // Test Set with inverted ucal
    ucal_inverted.SetRIPair(SITE_1, p_index, frequency, RF_S22, .1234, .4321);
     
    double realSample_set_invS22 = ucal_inverted.GetReal (SITE_1, p_index, frequency, RF_S22);
    double imagSample_set_invS22 = ucal_inverted.GetImaginary(SITE_1, p_index, frequency, RF_S22);
     
    CHECK (realSample_set_invS22 == .1234);
    CHECK (imagSample_set_invS22 == .4321);

    
    /////////////////////////////
    // Test multi pin - channel 5 should be normal, 6 inverted
    
    BoolS1D s2pdir (2, true);
    s2pdir[1] = false;
    
    RFUserCal uCalMulti (su2_rfmsr, 1, s2pdir);
    
    uCalMulti.Load(s2pFile);
    
    
    double realSampleS22 = uCalMulti.GetReal (SITE_1, p_index, frequency, RF_S22);
    double imagSampleS22 = uCalMulti.GetImaginary (SITE_1, p_index, frequency, RF_S22);
    
    double realSample_invS11 = uCalMulti.GetReal (SITE_2, p_index, frequency, RF_S11);
    double imagSample_invS11 = uCalMulti.GetImaginary (SITE_2, p_index, frequency, RF_S11);
    
    //both cal files are the same, so a channel 5 S22 parameter should equal a inverted channel 6's S11 parameter of the same frequency
    CHECK_CLOSE (realSampleS22, realSample_invS11, .00001);
    CHECK_CLOSE (imagSampleS22, imagSample_invS11, .00001);
    
    
    /////////////////////////////
    // Check if S2P value is the same in inverted channels after a load and write with no other modifications
    RFUserCal ucal2_inverted (su2_rfmsr, 1, false);
    
    ucal2_inverted.Load(s2pFile);
    
    double invS11 = ucal2_inverted.GetReal (SITE_1, p_index, frequency, RF_S11);
    double invS11i = ucal2_inverted.GetImaginary (SITE_1, p_index, frequency, RF_S11);
    
    system("rm -f RF_*.s2p");
    
    ucal2_inverted.Write (s2pFile, RF_RI);
    
    RFUserCal ucal3_inverted (su2_rfmsr, 1 , false);
    
    ucal3_inverted.Load(s2pFile);
       
    double invS11_2 = ucal3_inverted.GetReal (SITE_1, p_index, frequency, RF_S11);
    double invS11i_2 = ucal3_inverted.GetImaginary (SITE_1, p_index, frequency, RF_S11);
    
    CHECK_CLOSE (invS11, invS11_2, .00001);
    CHECK_CLOSE (invS11i, invS11i_2, .00001);
    
    RFUserCal ucal4_regular (su2_rfmsr);
    
    ucal4_regular.Load(s2pFile);
    
    double S22_reg = ucal4_regular.GetReal (SITE_1, p_index, frequency, RF_S22);
    double S22i_reg = ucal4_regular.GetImaginary (SITE_1, p_index, frequency, RF_S22);
    
    //here we load a non-inverted cal after a default inverted Write, so we get switched values
    CHECK_CLOSE (S22_reg, invS11, .00001);
    CHECK_CLOSE (S22i_reg , invS11i, .00001);
  
    
    ///////////////////////////////
    // Test RF.Write's preserveDir boolean. When set to false, the result s2p files will be written as stored in the internal s2p object.
    // This means inverted channels will return an s2p file inverted from the original, while normal channels will return the same data
    
    RFUserCal ucal5_inverted (su2_rfmsr, 1, false);
    
    ucal5_inverted.Load(s2pFile);
    
    system("rm -f RF_*.s2p");
    
    //new S2p files written with preserveDir set to false
    ucal5_inverted.Write (s2pFile, RF_RI, false);
    
    //we do another inverted cal, but on the preserveDir=false output files. This will cause the values to be inverted again
    RFUserCal calPostWrite (su2_rfmsr, 1, false);
    
    calPostWrite.Load (s2pFile);
    
    double s11_ucal5_inv = ucal5_inverted.GetReal (SITE_1, p_index, frequency, RF_S11);
    double s11i_ucal5_inv = ucal5_inverted.GetImaginary (SITE_1, p_index, frequency, RF_S11);
    
    double s22_postWrite = calPostWrite.GetReal (SITE_1, p_index, frequency, RF_S22);
    double s22i_postWrite = calPostWrite.GetImaginary (SITE_1, p_index, frequency, RF_S22);
    
    
    CHECK_CLOSE (s11_ucal5_inv, s22_postWrite, .00001);
    CHECK_CLOSE (s11i_ucal5_inv, s22i_postWrite, .00001);
    

}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("TestRFUserCal.uno", PreSetup);

