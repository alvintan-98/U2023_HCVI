#include "RF32CheckMuxGain.h"
#include "RF32CheckTestIDRegistry.h" 

using namespace DCV;

void RF32CheckMuxGain::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RF32CheckMuxGain::TaskSetup() // Hardware setup
{
  if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CheckMuxGain::CheckDSA() // Used to initialize Task data
{

  StringS rfTitle = "RF32CheckMuxGain";
  pDatalogger->DLogTestTitle( rfTitle );
  StringS commentString;
  UnsignedS testID;
  PinM datalogpin;
  
  int    numDigits = 2;
  double limitlow  = 0;
  double limithigh = 7;
  int    numdsa    = 4;
  int    dsasize   = 160;

  for(UnsignedS brickIndex = 1; brickIndex <= RFDIAG.GetNumBricks(); ++brickIndex)
  {
    //for datalogging only
    if (brickIndex ==1 )
      datalogpin = GetGabPin(1);
    else
      datalogpin = GetGabPin(2);

    for(UnsignedS muxIndex = 0; muxIndex < 3; ++muxIndex)//SrcMuxA, SrcMuxB, LOMux
    {       
	  UnsignedS2D     DSA_Codes_AmpOff_ReadBack(4,160,8);
	  UnsignedS2D     DSA_Codes_AmpOn_ReadBack(4,160,8); 
	  RFDIAG.ReadMuxDSACalFactors(brickIndex, muxIndex+1, DSA_Codes_AmpOff_ReadBack, DSA_Codes_AmpOn_ReadBack);

      for(int dsa=0; dsa<numdsa; ++dsa)
      {
        for(int amp=0; amp<2; ++amp)
        {
          for(int freq=0; freq<dsasize; ++freq)
          {
	        testID = brickIndex*100000 + (muxIndex+1)*10000 + dsa*1000 + amp*dsasize + freq;
	        IO.Print( commentString,  "RF32CheckMuxGain Brick %d,Module %d DSA %d Amp %d freqindex %d",  brickIndex, muxIndex+1, (UnsignedS)dsa, (UnsignedS)amp, (UnsignedS)freq );
	        if(amp)
	          pDatalogger->DLog( testID, datalogpin, DSA_Codes_AmpOn_ReadBack[dsa][freq], DSA_Codes_AmpOn_ReadBack[dsa][freq], limitlow, limithigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );
            else
              pDatalogger->DLog( testID, datalogpin, DSA_Codes_AmpOff_ReadBack[dsa][freq], DSA_Codes_AmpOff_ReadBack[dsa][freq], limitlow, limithigh, DLOG_SCALE_NONE, DLOG_UNIT_NONE, commentString, numDigits );
          }
        }
      }	  
	}
  }
}


void RF32CheckMuxGain::DCVTaskExecute() // Used to execute a Task
{
    if( !(TaskSetupPassed==true || ContinueOnCheckSetupFail==true) ) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    CheckDSA();
    
}

void RF32CheckMuxGain::UpdateCharParams() // Used to update Char parameters
{
  if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

void RF32CheckMuxGain::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
  if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

UDSTASK_CLASS(RF32CheckMuxGain)

