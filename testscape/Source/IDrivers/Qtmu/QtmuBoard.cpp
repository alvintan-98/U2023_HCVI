//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Qtmu board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "QtmuBoard.h"

#define QTMU_BOARD_VERSION 1

QtmuShadow::QtmuShadow ()
{
  m_hs = NULL;
  m_altHs = new QtmuHardwareStatus;
  m_altHs->m_key = QTMU_HS_KEY;
  // Initialize hardware status stucture in m_altHs.
}

QtmuShadow::QtmuShadow (QtmuShadow& source)
{
  *this = source;
}

QtmuShadow& QtmuShadow::operator = (QtmuShadow& source)
{
  //     memcpy(&m_altHs, &source->m_altHs, sizeof(QtmuHardwareStatus));
  return *this;
}

QtmuShadow::~QtmuShadow ()
{
	delete m_altHs;
}

QtmuHardwareStatus* QtmuShadow::GetHs (void) 
{    
  if (m_hs)
    return m_hs;
  else
    return m_altHs;
}

BOOL QtmuShadow::HardwareStatusValid()
{
  BOOL valid = FALSE;
  if (m_hs)
    if (m_hs->m_key == QTMU_HS_KEY)
      valid = TRUE;
  return valid;
}

void QtmuShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
  //---------------------------------------------------------------------------
  // ptr is an address in a shared memory mapped file.
  //---------------------------------------------------------------------------
  m_hs = (QtmuHardwareStatus *)ptr;
  if (initialize)
    {
      ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
      memset(ptr, 0, SLOT_SHADOW_SIZE);
      memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

//---------------------------------------------------------------------------

eQtmuMeasurementMode QtmuShadow::MeasurementMode(UINT pin)
{
  if (GetInputState(pin)->InputType == SignalInput)
    return GetInputState(pin)->InputState.SignalState.MeasurementMode;
  else
    return InvalidMode;
}

QtmuCalFactors::QtmuCalFactors ()
{
  int pin, chan, mux_input, acam;
  eQtmuPath path;
  eQtmuFilter filter;
  eQtmuLevelDAC DAC;

  for (chan = 0; chan < QTMU_CHANNELS_PER_BOARD; chan++) 
  {
    for (DAC = InputA_Start; DAC < InvalidDAC; DAC++) 
    {
     for (path = DirectPath; path < InvalidPath; path++) 
     {
        for (filter = Filter100KHz; filter < InvalidFilter; filter++) 
        {
          SetLevelGain  (chan, path, filter, DAC, QTMU_NOMINAL_LEVEL_GAIN);
          SetLevelOffset(chan, path, filter, DAC, QTMU_NOMINAL_LEVEL_OFFSET);
          SetHystGain  (chan, path, filter, DAC, QTMU_NOMINAL_HYST_GAIN);
          SetHystOffset(chan, path, filter, DAC, QTMU_NOMINAL_CAL_VALUE);          
          
        }
      }
    }
    SetDirectInputSkew(chan, QTMU_NOMINAL_CAL_VALUE);
    SetTriggerSkew(chan, QTMU_NOMINAL_CAL_VALUE);     
  }

  for (pin = 0; pin < QTMU_TOTAL_INPUTS_PER_BOARD; pin++) 
  {    
    SetTrimpot25VCal(pin, QTMU_BUFFERED_PATH_25V_NOM_TRIM );
    SetTrimpot100VCal(pin, QTMU_BUFFERED_PATH_100V_NOM_TRIM ); 
  }         
   for (mux_input = 0; mux_input < QMTU_TED_MUX_INPUTS; mux_input++)
   {
      for (QtmuTedCalibrationEdge edge = First_Rising_Rising; edge <= First_Falling_Falling; edge++)
      { 
        for (acam = 0; acam < QMTU_ACAMS; acam++)
        {  
          SetTed160Offset(mux_input, edge, acam, QTMU_NOMINAL_CAL_VALUE);
        }
      }
    }
    
}

QtmuCalFactors::QtmuCalFactors (QtmuCalFactors& source)
{
  *this = source;
}

QtmuCalFactors& QtmuCalFactors::operator = (QtmuCalFactors& source)
{
  int chan;
  eQtmuPath path;
  eQtmuFilter filter;
  eQtmuLevelDAC DAC;

   for (chan = 0; chan < QTMU_CHANNELS_PER_BOARD; chan++) {
    for (DAC = InputA_Start; DAC < InvalidDAC; DAC++) {
     for (path = DirectPath; path < InvalidPath; path++) {
        for (filter = Filter100KHz; filter < InvalidFilter; filter++) {
          SetLevelGain  (chan, path, filter, DAC, source.GetLevelGain  (chan, path, filter, DAC));
          SetLevelOffset(chan, path, filter, DAC, source.GetLevelOffset(chan, path, filter, DAC));
       }
      }
    }
  }         
        
        
  return *this;
}

double QtmuCalFactors::GetLevelGain(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC)
{

    return Level_gain[chan][DAC][path][filter];
    //printf("get Level gain [%d][%d][%d][%d] = %f\n", chan, DAC, path, filter, Level_gain[chan][DAC][path][filter]);

}

double QtmuCalFactors::GetLevelOffset(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC)
{
    return Level_offset[chan][DAC][path][filter];
    //printf("get Level offset [%d][%d][%d][%d] = %f\n", chan, DAC, path, filter, Level_offset[chan][DAC][path][filter]);    
   
}

void  QtmuCalFactors::SetLevelGain(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double gain)
{
    Level_gain[chan][DAC][path][filter] = gain;
    //printf("set Level gain [%d][%d][%d][%d] = %f\n", chan, DAC, path, filter, gain);

}

void  QtmuCalFactors::SetLevelOffset(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double offset)
{
    Level_offset[chan][DAC][path][filter] = offset;
     //printf("set Level offset [%d][%d][%d][%d] = %f\n", chan, DAC, path, filter, offset);
}

double QtmuCalFactors::GetHystGain(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC)
{
  
    return Hysteresis_gain[chan][DAC][path][filter];

}

double QtmuCalFactors::GetHystOffset(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC)
{

    return Hysteresis_offset[chan][DAC][path][filter];
  
}

void  QtmuCalFactors::SetHystGain(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double gain)
{
    Hysteresis_gain[chan][DAC][path][filter] = gain;
}

void  QtmuCalFactors::SetHystOffset(UINT chan, eQtmuPath path, eQtmuFilter filter, eQtmuLevelDAC DAC, double offset)
{
    Hysteresis_offset[chan][DAC][path][filter] = offset;
}

void  QtmuCalFactors::SetTrimpot25VCal(UINT pin, int value)
{    
        Trimpot_25V[pin] = value;   
}

void  QtmuCalFactors::SetTrimpot100VCal(UINT pin, int value)
{    
        Trimpot_100V[pin] = value;   
}

int  QtmuCalFactors::GetTrimpot25VCal(UINT pin)
{
        return Trimpot_25V[pin];      
}

int  QtmuCalFactors::GetTrimpot100VCal(UINT pin)
{
        return Trimpot_100V[pin];      
}

void  QtmuCalFactors::SetDirectInputSkew(UINT chan, double value)
{  
    DirectInpuSkew[chan]  = value;  
}       
        
double  QtmuCalFactors::GetDirectInputSkew(UINT chan)
{   
    return DirectInpuSkew[chan];  
}   

void  QtmuCalFactors::SetTriggerSkew(UINT chan, double value)
{   
    TriggerSkew[chan]  = value;  
}       
        
double  QtmuCalFactors::GetTriggerSkew(UINT chan)
{   
    return TriggerSkew[chan];  
}  

void  QtmuCalFactors::SetTedOffset(UINT chan, QtmuTedCalibrationEdge edge, double value)
{
    TED_offset[chan][edge]  = value; 
}       
        
double  QtmuCalFactors::GetTedOffset(UINT chan, QtmuTedCalibrationEdge edge)
{   
    return TED_offset[chan][edge];  
} 

void  QtmuCalFactors::SetTed160Offset(UINT mux_input, QtmuTedCalibrationEdge edge, UINT acam, double value)
{
    TED160_offset[mux_input][edge][acam]  = value; 
}       
        
double  QtmuCalFactors::GetTed160Offset(UINT mux_input, QtmuTedCalibrationEdge edge, UINT acam)
{   
    return TED160_offset[mux_input][edge][acam];  
}          


QtmuCalFactors::~QtmuCalFactors ()
{
}

void QtmuCalFactors::Serialize(CArchive& ar)
{
  int pin, chan, mux_input, acam;
  eQtmuPath path;
  eQtmuFilter filter;
  eQtmuLevelDAC DAC;
  double cal_factor;
  int trimpot_cal;

  if (ar.IsStoring()) 
  {
    ar << OEMTESTER_VERSION + QTMU_BOARD_VERSION;
    for (chan = 0; chan < QTMU_CHANNELS_PER_BOARD; chan++) 
    {  
      for (DAC = InputA_Start; DAC < InvalidDAC; DAC++) 
      {
        for (path = DirectPath; path < InvalidPath; path++) 
        {
          for (filter = Filter100KHz; filter < InvalidFilter; filter++) 
          {       
            ar << GetLevelGain  (chan, path, filter, DAC);
            ar << GetLevelOffset(chan, path, filter, DAC);
            ar << GetHystGain  (chan, path, filter, DAC);           
            ar << GetHystOffset(chan, path, filter, DAC);
               
          }
        }
      } 
      ar << GetDirectInputSkew(chan);
      ar << GetTriggerSkew(chan);
      for (QtmuTedCalibrationEdge edge = First_Rising_Rising; edge < InvalidEdge; edge++)
      {                        
           ar << GetTedOffset(chan, edge);
      }      
     }

   for (pin = 0; pin < QTMU_TOTAL_INPUTS_PER_BOARD; pin++) 
   {        
      ar << GetTrimpot25VCal(pin);
      ar << GetTrimpot100VCal(pin);
   }
              
   for (mux_input = 0; mux_input < QMTU_TED_MUX_INPUTS; mux_input++)
   {
      for (QtmuTedCalibrationEdge  edge = First_Rising_Rising; edge < InvalidEdge; edge++)
      { 
        for (acam = 0; acam < QMTU_ACAMS; acam++)
        { 
          ar << GetTed160Offset(mux_input, edge, acam);
        }
      }
   }
} 
 
  else {
    int version;
    ar >> version;
    if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > QTMU_BOARD_VERSION)
      MakeFileError ("Qtmu Board Calibration", OEMTESTER_VERSION + QTMU_BOARD_VERSION, version); 
    
    for (chan = 0; chan < QTMU_CHANNELS_PER_BOARD; chan++) 
    {  
      for (DAC = InputA_Start; DAC < InvalidDAC; DAC++) 
      {
        for (path = DirectPath; path < InvalidPath; path++) 
        {
          for (filter = Filter100KHz; filter < InvalidFilter; filter++) 
          {       
            ar >> cal_factor;
            SetLevelGain  (chan, path, filter, DAC, cal_factor );
            ar >> cal_factor;
            SetLevelOffset(chan, path, filter, DAC, cal_factor );
            ar >> cal_factor;
            SetHystGain  (chan, path, filter, DAC, cal_factor );           
            ar >> cal_factor;
            SetHystOffset(chan, path, filter, DAC, cal_factor );  
            //printf("                         arrays out [%d][%d][%d][%d]  " , chan, DAC, path, filter);           
          }
        }
      } 
      ar >> cal_factor;
      SetDirectInputSkew(chan, cal_factor );
      ar >> cal_factor;
      SetTriggerSkew(chan, cal_factor );
      
      for (QtmuTedCalibrationEdge edge = First_Rising_Rising; edge < InvalidEdge; edge++)
      {                        
          ar >> cal_factor; 
          SetTedOffset(chan, edge, cal_factor );
      }      
    }

   for (pin = 0; pin < QTMU_TOTAL_INPUTS_PER_BOARD; pin++) 
   { 
      ar >> trimpot_cal;        
      SetTrimpot25VCal(pin, trimpot_cal );
      ar >> trimpot_cal;
      SetTrimpot100VCal(pin, trimpot_cal );
   }
              
   for (mux_input = 0; mux_input < QMTU_TED_MUX_INPUTS; mux_input++)
   {
      for (QtmuTedCalibrationEdge edge = First_Rising_Rising; edge < InvalidEdge; edge++)
      { 
        for (acam = 0; acam < QMTU_ACAMS; acam++)
        { 
          ar >> cal_factor;  
          SetTed160Offset(mux_input, edge, acam, cal_factor );
        }
      }
    }

  }
}

// These string constants are used for displaying the cal data in a
// human-readable format.
const char *DACNames[] = {
    "AStart",
    "AStartHy",
    "AStop",
    "AStopHy",
    "BStart",
    "BStartHy",
    "BStop",
    "BStopHy",
    "Trg",
    "TrgHy",
    "Invalid",
};
const unsigned int numDACNames = sizeof(DACNames) / sizeof(DACNames[0]);

const char *pathNames[] = {
    "Direct",
    "Indir",
    "25V",
    "100V",
    "TimeBus",
    "Buffered",
    "Discon",
    "Invalid"
};
const unsigned int numPathNames = sizeof(pathNames) / sizeof(pathNames[0]);

const char *filterNames[] = {
    "100KHz",
    "1MHz",
    "10MHz",
    "FiltOpen",
    "NoFilt",
    "Invalid"
};
const unsigned int numFilterNames = sizeof(filterNames)/sizeof(filterNames[0]);

const char *TEDedgeNames[] = {
    "First_Rising_Rising",
    "First_Rising_Falling",
    "First_Falling_Rising",
    "First_Falling_Falling",
    "InvalidEdge"
};
const unsigned int numTEDedgeNames =
  sizeof(TEDedgeNames) / sizeof(TEDedgeNames[0]);


// this function is used by the caldump utility program.
void QtmuCalFactors::SerializeTextOut(CStdioFile& outFile)
{
  int pin, chan, mux_input, acam;
  eQtmuPath path;
  eQtmuFilter filter;
  eQtmuLevelDAC DAC;
  char tmp[1024];
  char header[1024];

    outFile.WriteString(
      "\nDC Levels\n\n");
    snprintf(header, sizeof(header),
      "%8s %8s %8s %8s %12s %12s %12s %12s\n",
      "Chan","DAC","Path","Filter","Lvl Gn", "Lvl Ofs", "Hyst Gn", "Hyst Ofs");
    outFile.WriteString(header);

    // Levels are stored per logical channel (i.e. 0 to 3), and DAC
    // is used to differentiate between start, stop, trig, etc.
    for (chan = 0; chan < QTMU_CHANNELS_PER_BOARD; chan++)
    {
      for (DAC = InputA_Start; DAC < InvalidDAC; DAC++)
      {
        for (path = DirectPath; path < InvalidPath; path++)
        {
          for (filter = Filter100KHz; filter < InvalidFilter; filter++)
          {
            snprintf(tmp, sizeof(tmp), "%8d %8s %8s %8s %12g %12g %12g %12g\n",
              chan, DACNames[DAC], pathNames[path], filterNames[filter],
              GetLevelGain  (chan, path, filter, DAC),
              GetLevelOffset(chan, path, filter, DAC),
              GetHystGain  (chan, path, filter, DAC),
              GetHystOffset(chan, path, filter, DAC)
              );
            outFile.WriteString(tmp);

          }  // for filter
        }  // for path
      }  // for DAC
    }  // for chan

   snprintf(header, sizeof(header), "\nAC Compensation\n\n");
   outFile.WriteString(header);

   // Now, loop over signal/trigger pins (0 ... 11).
   snprintf(header, sizeof(header),
     "%8s %8s %9s\n",
     "Pin","Trim 25V","Trim 100V");
   outFile.WriteString(header);
   for (pin = 0; pin < QTMU_TOTAL_INPUTS_PER_BOARD; pin++)
   {
      snprintf(tmp, sizeof(tmp), "%8d %8d %9d\n",
        pin,
        GetTrimpot25VCal(pin),
        GetTrimpot100VCal(pin)
        );
      outFile.WriteString(tmp);
   }

   snprintf(header, sizeof(header), "\nSkew\n\n");
   outFile.WriteString(header);

    // We don't currently calibrate skew, but we print out all cal values
    // regardless.
    snprintf(header, sizeof(header),
      "%8s %17s %12s\n",
      "Chan","Direct Input Skew","Trigger Skew");
    outFile.WriteString(header);
    for (chan = 0; chan < QTMU_CHANNELS_PER_BOARD; chan++)
    {
      snprintf(tmp, sizeof(tmp), "%8d %17g %12g\n",
        chan,
        GetDirectInputSkew(chan),
        GetTriggerSkew(chan)
        );
      outFile.WriteString(tmp);
    }  // for chan

    // We don't currently calibrate TED skew, but we print out all cal values
    // regardless.
    snprintf(header, sizeof(header),
      "\n%8s %21s %12s\n",
      "Chan","Edge","TED Offset");
    outFile.WriteString(header);
    for (chan = 0; chan < QTMU_CHANNELS_PER_BOARD; chan++)
    {
      for (QtmuTedCalibrationEdge edge = First_Rising_Rising; edge < InvalidEdge; edge++)
      {
        snprintf(tmp, sizeof(tmp), "%8d %21s %12g\n",
          chan, TEDedgeNames[edge],
          GetTedOffset(chan, edge)
          );
        outFile.WriteString(tmp);
      }  // for edge
    }  // for chan


   // Loop over mux inputs for TED mode.  We don't currently calibrate TED
   // skew, but we print out all cal values regardless.
   snprintf(header, sizeof(header),
     "\n%8s %21s %8s %12s\n",
     "Mux","Edge","ACAM","TED Offset");
   outFile.WriteString(header);
   for (mux_input = 0; mux_input < QMTU_TED_MUX_INPUTS; mux_input++)
   {
      for (QtmuTedCalibrationEdge  edge = First_Rising_Rising; edge < InvalidEdge; edge++)
      {
        for (acam = 0; acam < QMTU_ACAMS; acam++)
        {
          snprintf(tmp, sizeof(tmp), "%8d %21s %8d %12g\n",
            mux_input, TEDedgeNames[edge], acam,
            GetTed160Offset(mux_input, edge, acam)
            );
          outFile.WriteString(tmp);
        }  // for acam
      }  // for edge
   }  // for mux_input

}   // end QtmuCalFactors::SerializeTextOut

int QtmuCalFactors::SerializeTextIn(CStdioFile& inFile)
{
  /*
    return values 
    0 - success
    1 - error while reading file
  */

  return 0;
}

//---------------------------------------------------------------------------

QtmuBoard::QtmuBoard ()
{
  UINT i;
  for (i = 0 ; i < 2 ; i++)
  {
    SetRiderPresent(i, FALSE);
    SetRiderFPGARev(i, 0);
  }
}

QtmuBoard::QtmuBoard (QtmuBoard& source)
{
  *this = source;
}

QtmuBoard& QtmuBoard::operator = (QtmuBoard& source)
{
  UINT i;
  m_shadow = source.m_shadow;
  m_calfactors = source.m_calfactors;
  for (i = 0 ; i < 2 ; i++)
  {
    SetRiderPresent(i, source.IsRiderPresent(i));
    SetRiderFPGARev(i, source.GetRiderFPGARev(i));
    SetRiderEEProm (i, source.GetRiderEEProm(i));
  }
  return *this;
}

QtmuBoard::~QtmuBoard ()
{
}

void QtmuBoard::CopyCalFactors (StiTestHeadBoard* source)
{
  StiTestHeadBoard::CopyCalFactors(source);
  m_calfactors = ((QtmuBoard*) source)->m_calfactors;
}

//IMPLEMENT_SERIAL (QtmuBoard, CObject, 0x0001)
void QtmuBoard::Serialize(CArchive& ar)
{
    
   int i;
   StiTestHeadBoard::Serialize(ar);
   if (ar.IsStoring())
     {
       ar << OEMTESTER_VERSION + QTMU_BOARD_VERSION;
     }
   else
     {
       int version;
       ar >> version;
       if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > QTMU_BOARD_VERSION)
         MakeFileError ("Qtmu Board", OEMTESTER_VERSION + QTMU_BOARD_VERSION, version); 
     }

     for (i = 0 ; i < 2 ; i++)
         m_riderEEProm[i].Serialize(ar);
 	if (ar.IsStoring())
     {
         for (i = 0 ; i < 2 ; i++)
         {
             ar << m_riderPresent[i];
             ar << m_riderFPGARev[i];
         }
     }
     else
     {
         for (i = 0 ; i < 2 ; i++)
         {
             ar >> m_riderPresent[i];
             ar >> m_riderFPGARev[i];
         }
     }
   m_calfactors.Serialize (ar);
   
}

void QtmuBoard::SerializeCal(CArchive& ar)
{
  m_calfactors.Serialize(ar);
}

int QtmuBoard::SerializeCalTextIn(CStdioFile& inFile)
{
  StiTestHeadBoard::SerializeCalTextIn(inFile);
  return m_calfactors.SerializeTextIn(inFile);
}

void QtmuBoard::SerializeCalTextOut(CStdioFile& outFile)
{
  StiTestHeadBoard::SerializeCalTextOut(outFile);
  m_calfactors.SerializeTextOut(outFile);
}

void QtmuBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
  StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
  m_shadow.SetupHardwareStatus (ptr, initialize);
}
/*
eQtmuPath& operator ++(eQtmuPath& path, int)
{
  switch (path) {
  case PathDisconnected:
    path =  DirectPath;
    break;
  case DirectPath:
    path = IndirectPath;
    break;
  case IndirectPath:
    path =  BufferedPath_25V;
    break;
  case BufferedPath_25V:
    path = BufferedPath_100V;
    break;
  case BufferedPath_100V:
    path = TimeBusPath;
    break;
  case TimeBusPath:
  case BufferedPath:
  case InvalidPath:
    path =  InvalidPath;
    break;
  }

  return path;
}

eQtmuLevelDAC& operator++(eQtmuLevelDAC& DAC, int)
{
  switch (DAC) {
  case StartDAC:
    DAC = StartHystDAC;
    break;
  case StartHystDAC:
    DAC = StopDAC;
    break;
  case StopDAC:
    DAC = StopHystDAC;
    break;
  case StopHystDAC:
    DAC = TriggerDAC;
    break;
  case TriggerDAC:
    DAC = TriggerHystDAC;
    break;
  case TriggerHystDAC:
  case InvalidDAC:
    DAC = InvalidDAC;
    break;
  }

  return DAC;
}

eQtmuFilter& operator++(eQtmuFilter& filter, int)
{
  switch (filter) {
  case Filter100KHz:
    filter = Filter1MHz;
    break;
  case Filter1MHz:
    filter = Filter10MHz;
    break;
  case Filter10MHz:
  case FilterOpen:
  case FilterNotSpecified:
  case InvalidFilter:
    filter = InvalidFilter;
    break;
  }

  return filter;
}
*/

//  Register code N
UINT t_notLegalMask[REGISTER_SIZE / 32] =
  {   // Table addressing right to left withing word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
  };


//  Register codes S, M, or N
static UINT t_noShadowMask[REGISTER_SIZE / 32] =
  {   // Table addressing right to left withing word, left to right within array.
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
  };

//  S   = STATUS       = NO SHADOW
//  R/W = READ & WRITE = SHADOW
//  M   = MEMORY       = NO SHADOW (NOT RESETABLE)
//  W   = WRITE ONLY   = MUST SHADOW
//  N   = NOT USED     = ERROR IF ACCESSED

static STEPREG t_resetRegisters[REGISTER_SIZE] = 
{
    0x0415,     //   0 0X0000   S   QTMU_BDID
    0x0000,     //   1 0X0001   S   QTMU_BDEEPROM   
    0x0000,     //   2 0X0002   N   QTMU_BDINTENB
    0x0000,     //   3 0X0003   N   QTMU_BDINT
    0x0000,     //   4 0X0004   N   RESERVED 
    0x0000,     //   5 0X0005   N   RESERVED 
    0x0000,     //   6 0X0006   N   RESERVED 
    0x0000,     //   7 0X0007   N   RESERVED 
    0x0487,     //   8 0X0008   S   QTMU_TMREV
    0x0004,     //   9 0X0009   S   QTMU_JTAGPROM
    0x00FF,     //  10 0X000A   R/W QTMU_HIHALF
    0x0000,     //  11 0X000B   R/W QTMU_BDCTRL
    0x0000,     //  12 0X000C   N   QTMU_SYNC_MODE
    0x0000,     //  13 0X000D   N   QTMU_SYNC_BUS_EN
    0x0000,     //  14 0X000E   N   QTMU_SYNC_READ
    0x0000,     //  15 0X000F   N   QTMU_SYNC_TEST
    0x0000,     //  16 0X0010   N   QTMU_TRG_SEL
    0x0000,     //  17 0x0011   N   QTMU_BUS_TRG_SEL
    0x0000,     //  18 0X0012   N   QTMU_MISC_RLYS
    0x0000,     //  19 0X0013   N   QTMU_SELF_TEST
    0x4B4B,     //  20 0X0014   N   QTMU_STRT_0
    0xFC00,     //  21 0X0015   N   QTMU_STOP_0
    0xFFFF,     //  22 0X0016   N   QTMU_TRIG_0
    0x000F,     //  23 0X0017   N   QTMU_STRT_1
    0x0000,     //  24 0X0018   N   QTMU_STOP_1
    0x0000,     //  25 0X0019   N   QTMU_TRIG_1
    0x0000,     //  26 0X001A   N   QTMU_STRT_2
    0x0000,     //  27 0X001B   N   QTMU_STOP_2
    0x0000,     //  28 0X001C   N   QTMU_TRIG_2
    0x0000,     //  29 0X001D   N   QTMU_STRT_3
    0x0000,     //  30 0X001E   N   QTMU_STOP_3
    0x0000,     //  31 0X001F   N   QTMU_TRIG_3 
    0x0000,     //  32 0X0020   N   QTMU_RLY_STRT01
    0x0000,     //  33 0X0021   N   QTMU_RLY_STOP01
    0x0000,     //  34 0X0022   N   QTMU_RLY_TRIG01
    0x0000,     //  35 0X0023   N   QTMU_RLY_INP01
    0x0000,     //  36 0X0024   N   QTMU_RLY_STRT23
    0x0000,     //  37 0X0025   N   QTMU_RLY_STOP23
    0x0000,     //  38 0X0026   N   QTMU_RLY_TRIG23
    0x0000,     //  39 0X0027   N   QTMU_RLY_INP23
    0x0000,     //  40 0X0028   N   QTMU_RLY_C    
    0x0000,     //  41 0X0029   N   RESERVED 
    0x0000,     //  42 0X002A   N   RESERVED 
    0x0000,     //  43 0X002B   N   RESERVED 
    0x0000,     //  44 0X002C   N   RESERVED 
    0x0000,     //  45 0X002D   N   RESERVED 
    0x0000,     //  46 0X002E   N   RESERVED 
    0x0000,     //  47 0X002F   N   RESERVED 
    0x0000,     //  48 0X0030   N   QTMU_POT_STRT0_WP
    0x0000,     //  49 0X0031   N   QTMU_POT_STRT0_NV
    0x0000,     //  50 0X0032   N   QTMU_POT_STOP0_WP
    0x0000,     //  51 0X0033   N   QTMU_POT_STOP0_NV
    0x0000,     //  52 0X0034   N   QTMU_POT_TRIG0_WP
    0x0000,     //  53 0X0035   N   QTMU_POT_TRIG0_NV
    0x0000,     //  54 0X0036   N   QTMU_POT_STRT1_WP
    0x0000,     //  55 0X0037   N   QTMU_POT_STRT1_NV
    0x0000,     //  56 0X0038   N   QTMU_POT_STOP1_WP
    0x0000,     //  57 0X0039   N   QTMU_POT_STOP1_NV
    0x0000,     //  58 0X003A   N   QTMU_POT_TRIG1_WP
    0x0000,     //  59 0X003B   N   QTMU_POT_TRIG1_NV
    0x0000,     //  60 0X003C   N   QTMU_POT_STRT2_WP
    0x0000,     //  61 0X003D   N   QTMU_POT_STRT2_NV
    0x0000,     //  62 0X003E   N   QTMU_POT_STOP2_WP
    0x0000,     //  63 0X003F   N   QTMU_POT_STOP2_NV
    0x0000,     //  64 0X0040   N   QTMU_POT_TRIG2_WP
    0x0000,     //  65 0X0041   N   QTMU_POT_TRIG2_NV
    0x0000,     //  66 0X0042   N   QTMU_POT_STRT3_WP
    0x0000,     //  67 0X0043   N   QTMU_POT_STRT3_NV
    0x0000,     //  68 0X0044   N   QTMU_POT_STOP3_WP
    0x0000,     //  69 0X0045   N   QTMU_POT_STOP3_NV
    0x0000,     //  70 0X0046   N   QTMU_POT_TRIG3_WP
    0x0000,     //  71 0X0047   N   QTMU_POT_TRIG3_NV
    0x0000,     //  72 0X0048   N   RESERVED 
    0x0000,     //  73 0X0049   N   RESERVED 
    0x0000,     //  74 0X004A   N   RESERVED 
    0x0000,     //  75 0X004B   N   RESERVED 
    0x0000,     //  76 0X004C   N   RESERVED 
    0x0000,     //  77 0X004D   N   RESERVED 
    0x0000,     //  78 0X004E   N   QTMU_HUGADDR_LO
    0x0000,     //  79 0X004F   N   QTMU_HUGADDR_HI
    0x0000,     //  80 0X0050   N   TMUA_TUBDID
    0x0000,     //  81 0X0051   N   TMUA_TUBDEEPRM
    0x0000,     //  82 0X0052   N   TMUA_TUIRQENB
    0x0000,     //  83 0X0053   N   TMUA_TUIRQ
    0x0000,     //  84 0X0054   N   TMUA_TUREV
    0x0000,     //  85 0X0055   N   TMUA_TUJTAG
    0x0000,     //  86 0X0056   N   TMUA_TUTEST
    0x0000,     //  87 0X0057   N   TMUA_TUTSTBRST
    0x0000,     //  88 0X0058   N   TMUA_TUTSTCNT
    0x0000,     //  89 0X0059   N   TMUA_TULED
    0x0000,     //  90 0X005A   N   TMUA_TUVADDR
    0x0000,     //  91 0X005B   N   TMUA_RESET
    0x0000,     //  92 0X005C   N   TMUA_TURESET
    0x0000,     //  93 0X005D   S   TMUA_TUCH0MEAS
    0x0000,     //  94 0X005E   S   TMUA_TUCH0TISKP
    0x0000,     //  95 0X005F   S   TMUA_TUCH0EVSKP
    0x0000,     //  96 0X0060   S   TMUA_TUCH0STDLY
    0x0000,     //  97 0X0061   S   TMUA_TUCH0SPDLY
    0x0000,     //  98 0X0062   S   TMUA_TUCH0TRDLY
    0x0000,     //  99 0X0063   S   TMUA_TUCH0STAT
    0x0000,     // 100 0X0064   S   TMUA_TUCH0EVCNT
    0x0000,     // 101 0X0065   S   TMUA_TUCH0SSAVG
    0x0000,     // 102 0X0066   S   TMUA_TUCH0DEVT
    0x0000,     // 103 0X0067   S   TMUA_TUCH0INDIS
    0x0000,     // 104 0X0068   S   TMUA_TUCH0CTRL
    0x0000,     // 105 0X0069   S   TMUA_TUCH0STTHD
    0x0000,     // 106 0X006A   S   TMUA_TUCH0HYA
    0x0000,     // 107 0X006B   S   TMUA_TUCH0HYB
    0x0000,     // 108 0X006C   S   TMUA_TUCH0SPTHD
    0x0000,     // 109 0X006D   S   TMUA_TUCH0HYA
    0x0000,     // 110 0X006E   S   TMUA_TUCH0HB
    0x0000,     // 111 0X006F   S   TMUA_TUCH0TRTHD
    0x0000,     // 112 0X0070   S   TMUA_TUCH0TRHYS
    0x0000,     // 113 0X0071   S   TMUA_TUCH0TDCTL
    0x0000,     // 114 0X0072   S   TMUA_TUCH1MEAS
    0x0000,     // 115 0X0073   S   TMUA_TUCH1TISKP
    0x0000,     // 116 0X0074   S   TMUA_TUCH1EVSKP
    0x0000,     // 117 0X0075   S   TMUA_TUCH1STDLY
    0x0000,     // 118 0X0076   S   TMUA_TUCH1SPDLY
    0x0000,     // 119 0X0077   S   TMUA_TUCH1TRDLY
    0x0000,     // 120 0X0078   S   TMUA_TUCH1STAT
    0x0000,     // 121 0X0079   S   TMUA_TUCH1EVCNT
    0x0000,     // 122 0X007A   S   TMUA_TUCH1SSAVG
    0x0000,     // 123 0X007B   S   TMUA_TUCH1DEVT
    0x0000,     // 124 0X007C   S   TMUA_TUCH1INDIS
    0x0000,     // 125 0X007D   S   TMUA_TUCH1CTRL
    0x0000,     // 126 0X007E   S   TMUA_TUCH1STTHD
    0x0000,     // 127 0X007F   S   TMUA_TUCH1HYA
    0x0000,     // 128 0X0080   S   TMUA_TUCH1HYB
    0x0000,     // 129 0X0081   S   TMUA_TUCH1SPTHD
    0x0000,     // 130 0X0082   S   TMUA_TUCH1HYA
    0x0000,     // 131 0X0083   S   TMUA_TUCH1HYB
    0x0000,     // 132 0X0084   S   TMUA_TUCH1TRTHD
    0x0000,     // 133 0X0085   S   TMUA_TUCH1TRHYS
    0x0000,     // 134 0X0086   S   TMUA_TUCPUMEMDA
    0x0000,     // 135 0X0087   N   TMUA_TUCPUMEMAD
    0x0000,     // 136 0X0088   N   TMUA_TUDC0MEST
    0x0000,     // 137 0X0089   N   TMUA_TUDC1MEST
    0x0000,     // 138 0X008A   N   TMUA_TUDC2MEST
    0x0000,     // 139 0X008B   N   TMUA_TUDC3MEST
    0x0000,     // 140 0X008C   N   TMUA_TYDC1ST
    0x0000,     // 141 0X008D   N   TMUA_TYDC1SP
    0x0000,     // 142 0X008E   N   TMUA_TYDC2ST
    0x0000,     // 143 0X008F   N   TMUA_TYDC2SP
    0x0000,     // 144 0X0090   N   TMUA_TUDCNT
    0x0000,     // 145 0X0091   N   TMUA_TPTDC0EVSK
    0x0000,     // 146 0X0092   N   TMUA_TPTDC0EVT
    0x0000,     // 147 0X0093   N   TMUA_TPTDC0EVCT
    0x0000,     // 148 0X0094   N   TMUA_TPTDC1EVSK
    0x0000,     // 149 0X0095   N   TMUA_TPTDC1EVT
    0x0000,     // 150 0X0096   N   TMUA_TPTDC1EVCT
    0x0000,     // 151 0X0097   N   TMUA_TPTDC2EVSK
    0x0000,     // 152 0X0098   N   TMUA_TPTDC2EVT
    0x0000,     // 153 0X0099   N   TMUA_TPTDC2EVCT
    0x0000,     // 154 0X009A   N   TMUA_TPTDC3EVSK
    0x0000,     // 155 0X009B   N   TMUA_TPTDC3EVT
    0x0000,     // 156 0X009C   N   TMUA_TPTDC3EVCT
    0x0000,     // 157 0X009D   N   TMUA_TUDC0AD0
    0x0000,     // 158 0X009E   N   TMUA_TUDC0AD1
    0x0000,     // 159 0X009F   N   TMUA_TUDC0AD2
    0x0000,     // 160 0X00A0   N   TMUA_TUDC0AD3
    0x0000,     // 161 0X00A1   N   TMUA_TUDC0AD4
    0x0000,     // 162 0X00A2   N   TMUA_TUDC0AD5
    0x0000,     // 163 0X00A3   N   TMUA_TUDC0AD6
    0x0000,     // 164 0X00A4   N   TMUA_TUDC0AD7
    0x0000,     // 165 0X00A5   N   TMUA_TUDC0AD8R
    0x0000,     // 166 0X00A6   N   TMUA_TUDC0AD8I
    0x0000,     // 167 0X00A7   N   TMUA_TUDC0AD9R
    0x0000,     // 168 0X00A8   N   TMUA_TUDC0AD9I
    0x0000,     // 169 0X00A9   N   TMUA_TUDC0AD10  
    0x0000,     // 170 0X00AA   N   TMUA_TUDC0AD11
    0x0000,     // 171 0X00AB   N   TMUA_TUDC0AD12
    0x0000,     // 172 0X00AC   N   TMUA_TUDC0AD14
    0x0000,     // 173 0X00AD   N   TMUA_TUDC1AD0
    0x0000,     // 174 0X00AE   N   TMUA_TUDC1AD1
    0x0000,     // 175 0X00AF   N   TMUA_TUDC1AD2
    0x0000,     // 176 0X00B0   N   TMUA_TUDC1AD3
    0x0000,     // 177 0X00B1   N   TMUA_TUDC1AD4
    0x0000,     // 178 0X00B2   N   TMUA_TUDC1AD5
    0x0000,     // 179 0X00B3   N   TMUA_TUDC1AD6
    0x0000,     // 180 0X00B4   N   TMUA_TUDC1AD7
    0x0000,     // 181 0X00B5   N   TMUA_TUDC1AD8R
    0x0000,     // 182 0X00B6   N   TMUA_TUDC1AD8I
    0x0000,     // 183 0X00B7   N   TMUA_TUDC1AD9R
    0x0000,     // 184 0X00B8   N   TMUA_TUDC1AD9I
    0x0000,     // 185 0X00B9   N   TMUA_TUDC1AD10  
    0x0000,     // 186 0X00BA   N   TMUA_TUDC1AD11
    0x0000,     // 187 0X00BB   N   TMUA_TUDC1AD12
    0x0000,     // 188 0X00BC   N   TMUA_TUDC1AD14
    0x0000,     // 189 0X00BD   N   TMUA_TUDC2AD0
    0x0000,     // 190 0X00BE   N   TMUA_TUDC2AD1
    0x0000,     // 191 0X00BF   N   TMUA_TUDC2AD2
    0x0000,     // 192 0X00C0   N   TMUA_TUDC2AD3
    0x0000,     // 193 0X00C1   N   TMUA_TUDC2AD4
    0x0000,     // 194 0X00C2   N   TMUA_TUDC2AD5
    0x0000,     // 195 0X00C3   N   TMUA_TUDC2AD6
    0x0000,     // 196 0X00C4   N   TMUA_TUDC2AD7
    0x0000,     // 197 0X00C5   N   TMUA_TUDC2AD8R
    0x0000,     // 198 0X00C6   N   TMUA_TUDC2AD8I
    0x0000,     // 199 0X00C7   N   TMUA_TUDC2AD9R
    0x0000,     // 200 0X00C8   N   TMUA_TUDC2AD9I
    0x0000,     // 201 0X00C9   N   TMUA_TUDC2AD10  
    0x0000,     // 202 0X00CA   N   TMUA_TUDC2AD11
    0x0000,     // 203 0X00CB   N   TMUA_TUDC2AD12
    0x0000,     // 204 0X00CC   N   TMUA_TUDC2AD14
    0x0000,     // 205 0X00CD   N   TMUA_TUDC3AD0
    0x0000,     // 206 0X00CE   N   TMUA_TUDC3AD1
    0x0000,     // 207 0X00CF   N   TMUA_TUDC3AD2
    0x0000,     // 208 0X00D0   N   TMUA_TUDC3AD3
    0x0000,     // 209 0X00D1   N   TMUA_TUDC3AD4
    0x0000,     // 210 0X00D2   N   TMUA_TUDC3AD5
    0x0000,     // 211 0X00D3   N   TMUA_TUDC3AD6
    0x0000,     // 212 0X00D4   N   TMUA_TUDC3AD7
    0x0000,     // 213 0X00D5   N   TMUA_TUDC3AD8R
    0x0000,     // 214 0X00D6   N   TMUA_TUDC3AD8I
    0x0000,     // 215 0X00D7   N   TMUA_TUDC3AD9R
    0x0000,     // 216 0X00D8   N   TMUA_TUDC3AD9I
    0x0000,     // 217 0X00D9   N   TMUA_TUDC3AD10  
    0x0000,     // 218 0X00DA   N   TMUA_TUDC3AD11
    0x0000,     // 219 0X00DB   N   TMUA_TUDC3AD12
    0x0000,     // 220 0X00DC   N   TMUA_TUDC3AD14
    0x0000,     // 221 0X00DD   N   RESERVED 
    0x0000,     // 222 0X00DE   N   RESERVED 
    0x0000,     // 223 0X00DF   N   RESERVED 
    0x0000,     // 224 0X00E0   N   RESERVED 
    0x0000,     // 225 0X00E1   N   RESERVED 
    0x0000,     // 226 0X00E2   N   RESERVED 
    0x0000,     // 227 0X00E3   N   RESERVED 
    0x0000,     // 228 0X00E4   N   RESERVED 
    0x0000,     // 229 0X00E5   N   RESERVED 
    0x0000,     // 230 0X00E6   N   RESERVED 
    0x0000,     // 231 0X00E7   N   RESERVED 
    0x0000,     // 232 0X00E8   N   RESERVED 
    0x0000,     // 233 0X00E9   N   RESERVED 
    0x0000,     // 234 0X00EA   N   RESERVED 
    0x0000,     // 235 0X00EB   N   RESERVED 
    0x0000,     // 236 0X00EC   N   RESERVED 
    0x0000,     // 237 0X00ED   N   RESERVED 
    0x0000,     // 238 0X00EE   N   RESERVED 
    0x0000,     // 239 0X00EF   N   RESERVED 
    0x0000,     // 240 0X00F0   N   RESERVED 
    0x0000,     // 241 0X00F1   N   RESERVED 
    0x0000,     // 242 0X00F2   N   RESERVED 
    0x0000,     // 243 0X00F3   N   RESERVED 
    0x0000,     // 244 0X00F4   N   RESERVED 
    0x0000,     // 245 0X00F5   N   RESERVED 
    0x0000,     // 246 0X00F6   N   RESERVED 
    0x0000,     // 247 0X00F7   N   RESERVED 
    0x0000,     // 248 0X00F8   N   RESERVED 
    0x0000,     // 249 0X00F9   N   RESERVED 
    0x0000,     // 250 0X00FA   N   RESERVED 
    0x0000,     // 251 0X00FB   N   RESERVED 
    0x0000,     // 252 0X00FC   N   RESERVED 
    0x0000,     // 253 0X00FD   N   RESERVED 
    0x0000,     // 254 0X00FE   N   RESERVED 
    0x0000,     // 255 0X00FF   N   RESERVED 
    0x0000,     // 256 0X0100   N   RESERVED 
    0x0000,     // 257 0X0101   N   RESERVED 
    0x0000,     // 258 0X0102   N   RESERVED 
    0x0000,     // 259 0X0103   N   RESERVED 
    0x0000,     // 260 0X0104   N   RESERVED 
    0x0000,     // 261 0X0105   N   RESERVED 
    0x0000,     // 262 0X0106   N   RESERVED 
    0x0000,     // 263 0X0107   N   RESERVED 
    0x0000,     // 264 0X0108   N   RESERVED 
    0x0000,     // 265 0X0109   N   RESERVED 
    0x0000,     // 266 0X010A   N   RESERVED 
    0x0000,     // 267 0X010B   N   RESERVED 
    0x0000,     // 268 0X010C   N   RESERVED 
    0x0000,     // 269 0X010D   N   RESERVED 
    0x0000,     // 270 0X010E   N   RESERVED 
    0x0000,     // 271 0X010F   N   RESERVED 
    0x0000,     // 272 0X0110   N   RESERVED 
    0x0000,     // 273 0X0111   N   RESERVED 
    0x0000,     // 274 0X0112   N   RESERVED 
    0x0000,     // 275 0X0113   N   RESERVED 
    0x0000,     // 276 0X0114   N   RESERVED 
    0x0000,     // 277 0X0115   N   RESERVED 
    0x0000,     // 278 0X0116   N   RESERVED 
    0x0000,     // 279 0X0117   N   RESERVED 
    0x0000,     // 280 0X0118   N   RESERVED 
    0x0000,     // 281 0X0119   N   RESERVED 
    0x0000,     // 282 0X011A   N   RESERVED 
    0x0000,     // 283 0X011B   N   RESERVED 
    0x0000,     // 284 0X011C   N   RESERVED 
    0x0000,     // 285 0X011D   N   RESERVED 
    0x0000,     // 286 0X011E   N   RESERVED 
    0x0000,     // 287 0X011F   N   RESERVED 
    0x0000,     // 288 0X0120   N   RESERVED 
    0x0000,     // 289 0X0121   N   RESERVED 
    0x0000,     // 290 0X0122   N   RESERVED 
    0x0000,     // 291 0X0123   N   RESERVED 
    0x0000,     // 292 0X0124   N   RESERVED 
    0x0000,     // 293 0X0125   N   RESERVED 
    0x0000,     // 294 0X0126   N   RESERVED 
    0x0000,     // 295 0X0127   N   RESERVED 
    0x0000,     // 296 0X0128   N   RESERVED 
    0x0000,     // 297 0X0129   N   RESERVED 
    0x0000,     // 298 0X012A   N   RESERVED 
    0x0000,     // 299 0X012B   N   RESERVED 
    0x0000,     // 300 0X012C   N   RESERVED 
    0x0000,     // 301 0X012D   N   RESERVED 
    0x0000,     // 302 0X012E   N   RESERVED 
    0x0000,     // 303 0X012F   N   RESERVED 
    0x0000,     // 304 0X0130   N   RESERVED 
    0x0000,     // 305 0X0131   N   RESERVED 
    0x0000,     // 306 0X0132   N   RESERVED 
    0x0000,     // 307 0X0133   N   RESERVED 
    0x0000,     // 308 0X0134   N   RESERVED 
    0x0000,     // 309 0X0135   N   RESERVED 
    0x0000,     // 310 0X0136   N   RESERVED 
    0x0000,     // 311 0X0137   N   RESERVED 
    0x0000,     // 312 0X0138   N   RESERVED 
    0x0000,     // 313 0X0139   N   RESERVED 
    0x0000,     // 314 0X013A   N   RESERVED 
    0x0000,     // 315 0X013B   N   RESERVED 
    0x0000,     // 316 0X013C   N   RESERVED 
    0x0000,     // 317 0X013D   N   RESERVED 
    0x0000,     // 318 0X013E   N   RESERVED 
    0x0000,     // 319 0X013F   N   RESERVED 
    0x0000,     // 320 0X0140   N   RESERVED 
    0x0000,     // 321 0X0141   N   RESERVED 
    0x0000,     // 322 0X0142   N   RESERVED 
    0x0000,     // 323 0X0143   N   RESERVED 
    0x0000,     // 324 0X0144   N   RESERVED 
    0x0000,     // 325 0X0145   N   RESERVED 
    0x0000,     // 326 0X0146   N   RESERVED 
    0x0000,     // 327 0X0147   N   RESERVED 
    0x0000,     // 328 0X0148   N   RESERVED 
    0x0000,     // 329 0X0149   N   RESERVED 
    0x0000,     // 330 0X014A   N   RESERVED 
    0x0000,     // 331 0X014B   N   RESERVED 
    0x0000,     // 332 0X014C   N   RESERVED 
    0x0000,     // 333 0X014D   N   RESERVED 
    0x0000,     // 334 0X014E   N   RESERVED 
    0x0000,     // 335 0X014F   N   RESERVED 
    0x0000,     // 336 0X0150   N   TMUB_TUBDID
    0x0000,     // 337 0X0151   N   TMUB_TUBDEEPRM
    0x0000,     // 338 0X0152   N   TMUB_TUIRQENB
    0x0000,     // 339 0X0153   N   TMUB_TUIRQ
    0x0000,     // 340 0X0154   N   TMUB_TUREV
    0x0000,     // 341 0X0155   N   TMUB_TUJTAG
    0x0000,     // 342 0X0156   N   TMUB_TUTEST
    0x0000,     // 343 0X0157   N   TMUB_TUTSTBRST
    0x0000,     // 344 0X0158   N   TMUB_TUTSTCNT
    0x0000,     // 345 0X0159   N   TMUB_TULED
    0x0000,     // 346 0X015A   N   TMUB_TUVADDR
    0x0000,     // 347 0X015B   N   TMUB_RESET
    0x0000,     // 348 0X015C   N   TMUB_TURESET
    0x0000,     // 349 0X015D   S   TMUB_TUCH0MEAS
    0x0000,     // 350 0X015E   S   TMUB_TUCH0TISKP
    0x0000,     // 351 0X015F   S   TMUB_TUCH0EVSKP
    0x0000,     // 352 0X0160   S   TMUB_TUCH0STDLY
    0x0000,     // 353 0X0161   S   TMUB_TUCH0SPDLY
    0x0000,     // 354 0X0162   S   TMUB_TUCH0TRDLY
    0x0000,     // 355 0X0163   S   TMUB_TUCH0STAT
    0x0000,     // 356 0X0164   S   TMUB_TUCH0EVCNT
    0x0000,     // 357 0X0165   S   TMUB_TUCH0SSAVG
    0x0000,     // 358 0X0166   S   TMUB_TUCH0DEVT
    0x0000,     // 359 0X0167   S   TMUB_TUCH0INDIS
    0x0000,     // 360 0X0168   S   TMUB_TUCH0CTRL
    0x0000,     // 361 0X0169   S   TMUB_TUCH0STTHD
    0x0000,     // 362 0X016A   S   TMUB_TUCH0STHYA
    0x0000,     // 363 0X016B   S   TMUB_TUCH0STHYB
    0x0000,     // 364 0X016C   S   TMUB_TUCH0SPTHD
    0x0000,     // 365 0X016D   S   TMUB_TUCH0SPHYA
    0x0000,     // 366 0X016E   S   TMUB_TUCH0SPHB
    0x0000,     // 367 0X016F   S   TMUB_TUCH0TRTHD
    0x0000,     // 368 0X0170   S   TMUB_TUCH0TRHYS
    0x0000,     // 369 0X0171   S   TMUB_TUCH0TDCTL
    0x0000,     // 370 0X0172   S   TMUB_TUCH1MEAS
    0x0000,     // 371 0X0173   S   TMUB_TUCH1TISKP
    0x0000,     // 372 0X0174   S   TMUB_TUCH1EVSKP
    0x0000,     // 373 0X0175   S   TMUB_TUCH1STDLY
    0x0000,     // 374 0X0176   S   TMUB_TUCH1SPDLY
    0x0000,     // 375 0X0177   S   TMUB_TUCH1TRDLY
    0x0000,     // 376 0X0178   S   TMUB_TUCH1STAT
    0x0000,     // 377 0X0179   S   TMUB_TUCH1EVCNT
    0x0000,     // 378 0X017A   S   TMUB_TUCH1SSAVG
    0x0000,     // 379 0X017B   S   TMUB_TUCH1DEVT
    0x0000,     // 380 0X017C   S   TMUB_TUCH1INDIS
    0x0000,     // 381 0X017D   S   TMUB_TUCH1CTRL
    0x0000,     // 382 0X017E   S   TMUB_TUCH1STTHD
    0x0000,     // 383 0X017F   S   TMUB_TUCH1STHYA
    0x0000,     // 384 0X0180   S   TMUB_TUCH1STHYB
    0x0000,     // 385 0X0181   S   TMUB_TUCH1SPTHD
    0x0000,     // 386 0X0182   S   TMUB_TUCH1SPHYA
    0x0000,     // 387 0X0183   S   TMUB_TUCH1SPHYB
    0x0000,     // 388 0X0184   S   TMUB_TUCH1TRTHD
    0x0000,     // 389 0X0185   S   TMUB_TUCH1TRHYS
    0x0000,     // 390 0X0186   S   TMUB_TUCPUMEMDA
    0x0000,     // 391 0X0187   N   TMUB_TUCPUMEMAD
    0x0000,     // 392 0X0188   N   TMUB_TUDC0MEST
    0x0000,     // 393 0X0189   N   TMUB_TUDC1MEST
    0x0000,     // 394 0X018A   N   TMUB_TUDC2MEST
    0x0000,     // 395 0X018B   N   TMUB_TUDC3MEST
    0x0000,     // 396 0X018C   N   TMUB_TYDC1ST
    0x0000,     // 397 0X018D   N   TMUB_TYDC1SP
    0x0000,     // 398 0X018E   N   TMUB_TYDC2ST
    0x0000,     // 399 0X018F   N   TMUB_TYDC2SP
    0x0000,     // 400 0X0190   N   TMUB_TUDCNT
    0x0000,     // 401 0X0191   N   TMUB_TPTDC0EVSK
    0x0000,     // 402 0X0192   N   TMUB_TPTDC0EVT
    0x0000,     // 403 0X0193   N   TMUB_TPTDC0EVCT
    0x0000,     // 404 0X0194   N   TMUB_TPTDC1EVSK
    0x0000,     // 405 0X0195   N   TMUB_TPTDC1EVT
    0x0000,     // 406 0X0196   N   TMUB_TPTDC1EVCT
    0x0000,     // 407 0X0197   N   TMUB_TPTDC2EVSK
    0x0000,     // 408 0X0198   N   TMUB_TPTDC2EVT
    0x0000,     // 409 0X0199   N   TMUB_TPTDC2EVCT
    0x0000,     // 410 0X019A   N   TMUB_TPTDC3EVSK
    0x0000,     // 411 0X019B   N   TMUB_TPTDC3EVT
    0x0000,     // 412 0X019C   N   TMUB_TPTDC3EVCT
    0x0000,     // 413 0X019D   N   TMUB_TUDC0AD0
    0x0000,     // 414 0X019E   N   TMUB_TUDC0AD1
    0x0000,     // 415 0X019F   N   TMUB_TUDC0AD2
    0x0000,     // 416 0X01A0   N   TMUB_TUDC0AD3
    0x0000,     // 417 0X01A1   N   TMUB_TUDC0AD4
    0x0000,     // 418 0X01A2   N   TMUB_TUDC0AD5
    0x0000,     // 419 0X01A3   N   TMUB_TUDC0AD6
    0x0000,     // 420 0X01A4   N   TMUB_TUDC0AD7
    0x0000,     // 421 0X01A5   N   TMUB_TUDC0AD8R
    0x0000,     // 422 0X01A6   N   TMUB_TUDC0AD8I
    0x0000,     // 423 0X01A7   N   TMUB_TUDC0AD9R
    0x0000,     // 424 0X01A8   N   TMUB_TUDC0AD9I
    0x0000,     // 425 0X01A9   N   TMUB_TUDC0AD10  
    0x0000,     // 426 0X01AA   N   TMUB_TUDC0AD11
    0x0000,     // 427 0X01AB   N   TMUB_TUDC0AD12
    0x0000,     // 428 0X01AC   N   TMUB_TUDC0AD14
    0x0000,     // 429 0X01AD   N   TMUB_TUDC1AD0
    0x0000,     // 430 0X01AE   N   TMUB_TUDC1AD1
    0x0000,     // 431 0X01AF   N   TMUB_TUDC1AD2
    0x0000,     // 432 0X01B0   N   TMUB_TUDC1AD3
    0x0000,     // 433 0X01B1   N   TMUB_TUDC1AD4
    0x0000,     // 434 0X01B2   N   TMUB_TUDC1AD5
    0x0000,     // 435 0X01B3   N   TMUB_TUDC1AD6
    0x0000,     // 436 0X01B4   N   TMUB_TUDC1AD7
    0x0000,     // 437 0X01B5   N   TMUB_TUDC1AD8R
    0x0000,     // 438 0X01B6   N   TMUB_TUDC1AD8I
    0x0000,     // 439 0X01B7   N   TMUB_TUDC1AD9R
    0x0000,     // 440 0X01B8   N   TMUB_TUDC1AD9I
    0x0000,     // 441 0X01B9   N   TMUB_TUDC1AD10  
    0x0000,     // 442 0X01BA   N   TMUB_TUDC1AD11
    0x0000,     // 443 0X01BB   N   TMUB_TUDC1AD12
    0x0000,     // 444 0X01BC   N   TMUB_TUDC1AD14
    0x0000,     // 445 0X01BD   N   TMUB_TUDC2AD0
    0x0000,     // 446 0X01BE   N   TMUB_TUDC2AD1
    0x0000,     // 447 0X01BF   N   TMUB_TUDC2AD2
    0x0000,     // 448 0X01C0   N   TMUB_TUDC2AD3
    0x0000,     // 449 0X01C1   N   TMUB_TUDC2AD4
    0x0000,     // 450 0X01C2   N   TMUB_TUDC2AD5
    0x0000,     // 451 0X01C3   N   TMUB_TUDC2AD6
    0x0000,     // 452 0X01C4   N   TMUB_TUDC2AD7
    0x0000,     // 453 0X01C5   N   TMUB_TUDC2AD8R
    0x0000,     // 454 0X01C6   N   TMUB_TUDC2AD8I
    0x0000,     // 455 0X01C7   N   TMUB_TUDC2AD9R
    0x0000,     // 456 0X01C8   N   TMUB_TUDC2AD9I
    0x0000,     // 457 0X01C9   N   TMUB_TUDC2AD10  
    0x0000,     // 458 0X01CA   N   TMUB_TUDC2AD11
    0x0000,     // 459 0X01CB   N   TMUB_TUDC2AD12
    0x0000,     // 460 0X01CC   N   TMUB_TUDC2AD14
    0x0000,     // 461 0X01CD   N   TMUB_TUDC3AD0
    0x0000,     // 462 0X01CE   N   TMUB_TUDC3AD1
    0x0000,     // 463 0X01CF   N   TMUB_TUDC3AD2
    0x0000,     // 464 0X01D0   N   TMUB_TUDC3AD3
    0x0000,     // 465 0X01D1   N   TMUB_TUDC3AD4
    0x0000,     // 466 0X01D2   N   TMUB_TUDC3AD5
    0x0000,     // 467 0X01D3   N   TMUB_TUDC3AD6
    0x0000,     // 468 0X01D4   N   TMUB_TUDC3AD7
    0x0000,     // 469 0X01D5   N   TMUB_TUDC3AD8R
    0x0000,     // 470 0X01D6   N   TMUB_TUDC3AD8I
    0x0000,     // 471 0X01D7   N   TMUB_TUDC3AD9R
    0x0000,     // 472 0X01D8   N   TMUB_TUDC3AD9I
    0x0000,     // 473 0X01D9   N   TMUB_TUDC3AD10  
    0x0000,     // 474 0X01DA   N   TMUB_TUDC3AD11
    0x0000,     // 475 0X01DB   N   TMUB_TUDC3AD12
    0x0000,     // 476 0X01DC   N   TMUB_TUDC3AD14
    0x0000,     // 477 0X01DD   N   RESERVED 
    0x0000,     // 478 0X01DE   N   RESERVED 
    0x0000,     // 479 0X01DF   N   RESERVED 
    0x0000,     // 480 0X01E0   N   RESERVED 
    0x0000,     // 481 0X01E1   N   RESERVED 
    0x0000,     // 482 0X01E2   N   RESERVED 
    0x0000,     // 483 0X01E3   N   RESERVED 
    0x0000,     // 484 0X01E4   N   RESERVED 
    0x0000,     // 485 0X01E5   N   RESERVED 
    0x0000,     // 486 0X01E6   N   RESERVED 
    0x0000,     // 487 0X01E7   N   RESERVED 
    0x0000,     // 488 0X01E8   N   RESERVED 
    0x0000,     // 489 0X01E9   N   RESERVED 
    0x0000,     // 490 0X01EA   N   RESERVED 
    0x0000,     // 491 0X01EB   N   RESERVED 
    0x0000,     // 492 0X01EC   N   RESERVED 
    0x0000,     // 493 0X01ED   N   RESERVED 
    0x0000,     // 494 0X01EE   N   RESERVED 
    0x0000,     // 495 0X01EF   N   RESERVED 
    0x0000,     // 496 0X01F0   N   RESERVED 
    0x0000,     // 497 0X01F1   N   RESERVED 
    0x0000,     // 498 0X01F2   N   RESERVED 
    0x0000,     // 499 0X01F3   N   RESERVED 
    0x0000,     // 500 0X01F4   N   RESERVED 
    0x0000,     // 501 0X01F5   N   RESERVED 
    0x0000,     // 502 0X01F6   N   RESERVED 
    0x0000,     // 503 0X01F7   N   RESERVED 
    0x0000,     // 504 0X01F8   N   RESERVED 
    0x0000,     // 505 0X01F9   N   RESERVED 
    0x0000,     // 506 0X01FA   N   RESERVED 
    0x0000,     // 507 0X01FB   N   RESERVED 
    0x0000,     // 508 0X01FC   N   RESERVED 
    0x0000,     // 509 0X01FD   N   RESERVED 
    0x0000,     // 510 0X01FE   N   RESERVED 
    0x0000,     // 511 0X01FF   N   RESERVED 
};

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL QtmuBoard::IsRegisterIllegal (UINT regAddress)
{
  UINT registerMask = 1;
  registerMask <<= (regAddress % 32);
  if (regAddress < REGISTER_SIZE)
    return t_notLegalMask[regAddress / 32] & registerMask;
  return FALSE;
}
BOOL QtmuBoard::IsRegisterNoShadow (UINT regAddress)
{
  UINT registerMask = 1;
  registerMask <<= (regAddress % 32);
  if (regAddress < REGISTER_SIZE)
    return t_noShadowMask[regAddress / 32] & registerMask;
  return FALSE;
}

BOOL QtmuBoard::IsRegisterMustShadow (UINT regAddress)
{
  UINT registerMask = 1;
  registerMask <<= (regAddress % 32);
  if (regAddress < REGISTER_SIZE)
    return t_mustShadowMask[regAddress / 32] & registerMask;
  return FALSE;
}


void QtmuBoard::ResetRegisterShadow()
{
  STEPREG* rs = GetRegShadowPtr();
  memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}


// Not a class member function
eQtmuFilter& operator++(eQtmuFilter& filter, int)
{
  switch (filter) {
  case Filter100KHz:
    filter = Filter1MHz;
    break;
  case Filter1MHz:
    filter = Filter10MHz;
    break;
  case Filter10MHz:
    filter = FilterOpen;
    break;  
  case FilterOpen:
    filter = FilterNotSpecified;
    break;  
  case FilterNotSpecified:
    filter = InvalidFilter;
    break;   
  case InvalidFilter:
    filter = InvalidFilter;
    break;
  }

  return filter;
}

// Not a class member function
eQtmuLevelDAC& operator++(eQtmuLevelDAC& DAC, int)
{
  switch (DAC) {
  case InputA_Start:
    DAC = InputA_StartHyst;
    break;
   case InputA_StartHyst:
    DAC = InputA_Stop;
    break;   
  case InputA_Stop:
    DAC = InputA_StopHyst;
    break;  
  case InputA_StopHyst:
    DAC = InputB_Start;
    break;  
  case InputB_Start:
    DAC = InputB_StartHyst;
    break;      
  case InputB_StartHyst:
    DAC = InputB_Stop;
    break;      
  case InputB_Stop:
    DAC = InputB_StopHyst;
    break;      
  case InputB_StopHyst:
    DAC = Trigger;
    break;
  case Trigger:
    DAC = TriggerHyst;
    break;    
  case TriggerHyst:
    DAC = InvalidDAC;
    break;            
  case InvalidDAC:
    DAC = InvalidDAC;
    break;
  }

  return DAC;
}

// Not a class member function
QtmuTedCalibrationEdge& operator++(QtmuTedCalibrationEdge& edge, int)
{
  switch (edge) {
  case First_Rising_Rising:
    edge = First_Rising_Falling;
    break;
  case First_Rising_Falling:
    edge = First_Falling_Rising;
    break;
  case First_Falling_Rising:
    edge = First_Falling_Falling;
    break;  
  case First_Falling_Falling:
    edge = InvalidEdge;
    break; 
  case InvalidEdge:
    edge = InvalidEdge;
    break;     

  }
  return edge;
}

// Not a class member function
eQtmuPath& operator++(eQtmuPath& path, int)
{
  switch (path) {

  case DirectPath:
    path = IndirectPath;
    break;
  case IndirectPath:
    path =  BufferedPath_25V;
    break;
  case BufferedPath_25V:
    path = BufferedPath_100V;
    break;
  case BufferedPath_100V:
    path = TimeBusPath;
    break;
  case TimeBusPath:
     path = BufferedPath;
    break; 
  case BufferedPath:
     path = PathDisconnected;
    break; 
  case PathDisconnected:
    path =  InvalidPath;
    break;
  case InvalidPath:
    path =  InvalidPath;
    break;
  }

  return path;
}
