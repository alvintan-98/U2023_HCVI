//---------------------------------------------------------------------------------------------------------------------
// DspHrBoard.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2005-09-14 jvf   SPR 103545 - added waveform support
// 2004-10-25 jvf   SPR  94011 - fixed offset DAC offset calfactor
// 2003-09-12 jvf   SPR  77890 - change status display handling
// 2011-06-27 sboyajya SPR 136066 - AWGHR shared memory usage problem
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "DspHrBoard.h"



//---------------------------------------------------------------------------------------------------------------------
// DEFINES
// These defines represent a combination of the hardware revision and the software class revision.  
//---------------------------------------------------------------------------------------------------------------------
#define DSPHR_BOARD_VERSION             1

// Current version of the AWGHR board/class:
#define AWGHR_BOARD_VERSION             2     // Added SE NEG
#define AWGHR_BOARD_NO_SE_NEG           1

#define DIGHR_BOARD_VERSION             1




//---------------------------------------------------------------------------------------------------------------------
// AWGHR Classes
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// StiAwgHRCalibration
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// constructor
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRCalibration::StiAwgHRCalibration ()
{
  // local variables
  short i, j, k, l;

  for (i = 1 ; i <= AWGHR_CHANS_PER_SLOT ; i++)
  {
    for (j = 0 ; j < AWGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < AWGHR_CAL_FILTERS ; k++)
      {
        for (l = 0; l < AWGHR_CAL_CONNECTIONS; l++)
        {
          SetSourceOffset (i, j, k, l, 0.0); 
          SetSourceGain (i, j, k, l, 1.0); 
          if (j == 0 && k == 0)
          {
            SetOffsetOffset (i, l, 0.0); 
            SetOffsetGain (i, l, 1.0);
          }
        }
      }
    }
  }
}

StiAwgHRCalibration::StiAwgHRCalibration (const StiAwgHRCalibration& source)
{
  *this = source;
}

//---------------------------------------------------------------------------------------------------------------------
// destructor
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRCalibration::~StiAwgHRCalibration ()
{
}

//---------------------------------------------------------------------------------------------------------------------
// operator =
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRCalibration& StiAwgHRCalibration::operator = (const StiAwgHRCalibration& source)
{
  // local variables
  short i, j, k, l;

  for (i = 1 ; i <= AWGHR_CHANS_PER_SLOT ; i++)
  {
    for (j = 0 ; j < AWGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < AWGHR_CAL_FILTERS ; k++)
      {
        for (l = 0; l < AWGHR_CAL_CONNECTIONS; l++)
        {
          SetSourceOffset (i, j, k, l, source.GetSourceOffset (i, j, k, l));
          SetSourceGain (i, j, k, l, source.GetSourceGain (i, j, k, l));
          if (j == 0 && k == 0)
          {
            SetOffsetOffset (i, l, source.GetOffsetOffset (i, l));
            SetOffsetGain (i, l, source.GetOffsetGain (i, l));
          }
        }
      }
    }
  }
  
  return *this;
}


//---------------------------------------------------------------------------------------------------------------------
//  Serial_Write
//
//  Serially write cal factors out to the file for a range of connections, from startConnection to endConnection-1. 
// 
//---------------------------------------------------------------------------------------------------------------------

void StiAwgHRCalibration::Serial_Write (CArchive& ar, short startConnection, short endConnection)
{
  short i, j, k, l;

  for (i = 1 ; i <= AWGHR_CHANS_PER_SLOT ; i++)
  {
    for (j = 0 ; j < AWGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < AWGHR_CAL_FILTERS ; k++)
      {
        for (l = startConnection; l < endConnection; l++)
        {
          ar << GetSourceOffset (i, j, k, l);
          ar << GetSourceGain (i, j, k, l);
          if (j == 0 && k == 0)
          {
            ar << GetOffsetOffset (i, l);
            ar << GetOffsetGain (i, l);
          }
        }
      }
    }
  } //  for (i = 1 ...

}



//---------------------------------------------------------------------------------------------------------------------
//  Serial_Read
//
//  Serially read cal factors in from the file for a range of connections, from startConnection to endConnection-1. 
// 
//---------------------------------------------------------------------------------------------------------------------

void StiAwgHRCalibration::Serial_Read (CArchive& ar, short startConnection, short endConnection)
{

  short i, j, k, l;

  // Read the Pre-SE_NEG cal data:
  for (i = 1 ; i <= AWGHR_CHANS_PER_SLOT ; i++)
  {
    for (j = 0 ; j < AWGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < AWGHR_CAL_FILTERS ; k++)
      {
        for (l = startConnection; l < endConnection; l++)
        {
          ar >> m_source[i-1][j][k][l].offset;
          ar >> m_source[i-1][j][k][l].gain;
          if (j == 0 && k == 0)
          {
            ar >> m_offset[i-1][l].offset;
            ar >> m_offset[i-1][l].gain;
          }
        }
      }
    }
  } // for (i = 1 ...

}


//---------------------------------------------------------------------------------------------------------------------
// Serialize
// Some notes on calibration files:
//
// In Testscape, all cal factors for every board are stored in one binary file in a serially streamed format.  When 
//   Testscape starts up, it reads all of the cal factors and stores them in memory.  When the user runs a cal on one board, 
//   because of the streamed binary format, the system must rewrite the entire cal file.  As with write, the binary file is read back 
//   in a serial format.  If a system is currently running the latest software, and it encounters an earlier format of cal file, 
//   it will read that format and if a calibration is performed, it will write the latest file format.
//
// In Envision, cal factors are stored in individual files segregated board, so each board has its own cal file.  Consequently, 
//   Envision can be made backward compatible.  That is, if an earlier version of code with an old cal file format attempts
//   to read a cal file written by a newer version of code with the new file format, if the update from the old to new is done
//   properly, then the old code will be able to read the new file format (except for any added cal factors of course).
//   The key to this backward compatibility is to maintain commonality with what was done before.  In other words, if 
//   additional cal factors are added to a cal file, they must be APPENDED at the end of the file, so a new cal file format 
//   looks identical to the older format up to the point of the additional cal factors.
//
//---------------------------------------------------------------------------------------------------------------------
//IMPLEMENT_SERIAL (StiAwgHRCalibration, CObject, 0x0001)
void StiAwgHRCalibration::Serialize(CArchive& ar)
{
  // local variables
  int   version;
  
  if (ar.IsStoring())
  {                                     
    // This code segment WRITES cal factors:

    ar << OEMTESTER_VERSION + AWGHR_BOARD_VERSION;

    // For backward compatibility, we first save the "old cal file" and then append the cal factors for SE NEG:

    // Write serially cal data for 3 connection types, Diff, SE POS LOC, SE POS REM
    Serial_Write ( ar, 0, AWGHR_CAL_CONNECTIONS_NO_SE_NEG );  
    
    // Write serially cal data ONLY for SE NEG:
    Serial_Write ( ar, AWGHR_CAL_CONNECTIONS_NO_SE_NEG, AWGHR_CAL_CONNECTIONS_NO_SE_NEG+1 );

  }
  else
  {
    // This code segment READS cal factors:

    ar >> version;

    // Determine if the version is something we recognize:
    if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWGHR_BOARD_VERSION)
      MakeFileError ("AwgHR Board Calibration", OEMTESTER_VERSION + AWGHR_BOARD_VERSION, version);
    
    // Read Serial cal data for 3 connection types, Diff, SE POS LOC, SE POS REM
    Serial_Read ( ar, 0, AWGHR_CAL_CONNECTIONS_NO_SE_NEG );  

    // If there's SE NEG data, then read it up:
    if ( (version & 0x000000FF) == AWGHR_BOARD_NO_SE_NEG+1 )
      Serial_Read ( ar, AWGHR_CAL_CONNECTIONS_NO_SE_NEG, AWGHR_CAL_CONNECTIONS_NO_SE_NEG+1 );  // Read serial  cal data ONLY for SE_NEG:

  }
}


//---------------------------------------------------------------------------------------------------------------------
//  Text_Out
//
//  Selectively stream cal factors out in a text format, from startConnection to endConnection-1.  
// 
//---------------------------------------------------------------------------------------------------------------------

void StiAwgHRCalibration::Text_Out ( CStdioFile& outFile, short startConnection, short endConnection )
{
  char  tmp[512];
  short i, j, k, l;

  // Read the Pre-SE_NEG cal data:
  for (i = 1 ; i <= AWGHR_CHANS_PER_SLOT ; i++)
  {
    for (j = 0 ; j < AWGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < AWGHR_CAL_FILTERS ; k++)
      {
        for (l = startConnection; l < endConnection; l++)
        {
          sprintf (tmp, "%d\t%d\t%d\t%d\t\t%.4lf\t\t%.4lf\n", i, j+1, k+1, l+1, GetSourceOffset(i, j, k, l), 
                   GetSourceGain (i, j, k, l));
          outFile.WriteString(tmp);
          if (j == 0 && k == 0)
          {
            sprintf (tmp, "%d\t%d\t\t%.4lf\t\t%.4lf\n", i, l+1, GetOffsetOffset(i, l), GetOffsetGain(i, l));
            outFile.WriteString(tmp);
          }
        }
      }
    }
  }

}


//---------------------------------------------------------------------------------------------------------------------
// SerializeTextOut
//
// Stream out all cal factors in a text format using the same ordering of elements as used in the binary file format.
//  This text file is used for code test and debug purposes.  This text serialization is not intended to be backward
//  compatible with the prior cal file format (that is, prior to adding SE-NEG).
//
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRCalibration::SerializeTextOut( CStdioFile& outFile )
{

  outFile.WriteString("Pin\tRange\tFilter\tConnection\tSource Offset\tSource Gain\n");

  // Handle cal factors for all connections up to, not including, SE-NEG:
  Text_Out ( outFile, 0, AWGHR_CAL_CONNECTIONS_NO_SE_NEG );

  // Handle the SE-NEG cal factors:
  Text_Out ( outFile, AWGHR_CAL_CONNECTIONS_NO_SE_NEG, AWGHR_CAL_CONNECTIONS_NO_SE_NEG+1 );

}


//---------------------------------------------------------------------------------------------------------------------
// Text_In
//
// Read and parse text from a cal file of text format.  This text serialization is not intended to be backward
//  compatible with the prior cal file format (that is, prior to adding SE-NEG).
//
//---------------------------------------------------------------------------------------------------------------------

int StiAwgHRCalibration::Text_In (CStdioFile& inFile, short startConnection, short endConnection)
{
  // local variables
  double  rOffsetOffset, rOffsetGain, rSourceOffset, rSourceGain;
  short   i, j, k, l;
  int     ri, rj, rk, rl;
  char    tmp[512];

  inFile.ReadString(tmp, 512);
  for (i = 1 ; i <= AWGHR_CHANS_PER_SLOT ; i++)
  {
    for (j = 0 ; j < AWGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < AWGHR_CAL_FILTERS ; k++)
      {
        for (l = startConnection; l < endConnection; l++)
        {
          inFile.ReadString(tmp, 512);
          rSourceOffset = 0;
          rSourceGain = 0;
          ri = 0, rj = 0, rk = 0, rl = 0;
          if (sscanf(tmp, "%d %d %d %d %lf %lf", &ri, &rj, &rk, &rl, &rSourceOffset, &rSourceGain) != 6)
            return 1;
          if ((i != ri) || ((j+1) != rj) || ((k+1) != rk) || ((l+1) != rl))
            return 1;
          SetSourceOffset(i, j, k, l, rSourceOffset);   
          SetSourceGain (i, j, k, l, rSourceGain);
          if (j == 0 && k == 0)
          {
            inFile.ReadString(tmp, 512);
            rOffsetOffset = 0;
            rOffsetGain = 0;
            ri = 0;
            if (sscanf(tmp, "%d %d %lf %lf", &ri, &rl, &rOffsetOffset, &rOffsetGain) != 4)
              return 1;
            if ((i != ri) || ((l+1) != rl))
              return 1;
            SetOffsetOffset(i, l, rOffsetOffset);   
            SetOffsetGain(i, l, rOffsetGain);   
          }
        }
      } // for (k = 0 ...
    } // for (j = 0 ...
  } // for (i = 1 ...

return 0;
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeTextIn
//
// Invoke the Text_In function first for all connections except SE-NEG, then invoke it again only for SE-NEG.  This 
//   is to maintain consistency with what's happening in the binary file format.
//
//---------------------------------------------------------------------------------------------------------------------
int StiAwgHRCalibration::SerializeTextIn(CStdioFile& inFile)
{
  if ( Text_In ( inFile,  0, AWGHR_CAL_CONNECTIONS_NO_SE_NEG ) )
    return 1;

  if ( Text_In ( inFile, AWGHR_CAL_CONNECTIONS_NO_SE_NEG, AWGHR_CAL_CONNECTIONS_NO_SE_NEG+1 ) )
    return 1;

  return 0;
}


//---------------------------------------------------------------------------------------------------------------------
// GetOffsetOffset
//---------------------------------------------------------------------------------------------------------------------
double StiAwgHRCalibration::GetOffsetOffset(UINT pin, UINT connection) const
{
  return m_offset[pin-1][connection].offset;
}


//---------------------------------------------------------------------------------------------------------------------
// GetOffsetOffset
//---------------------------------------------------------------------------------------------------------------------
double StiAwgHRCalibration::GetOffsetGain(UINT pin, UINT connection) const
{ 
  return m_offset[pin-1][connection].gain;
}


//---------------------------------------------------------------------------------------------------------------------
// GetSourceOffset
//---------------------------------------------------------------------------------------------------------------------
double StiAwgHRCalibration::GetSourceOffset(UINT pin, UINT range, UINT filter, UINT connection) const
{ 
  return m_source[pin-1][range][filter][connection].offset;
}


//---------------------------------------------------------------------------------------------------------------------
// GetSourceGain
//---------------------------------------------------------------------------------------------------------------------
double StiAwgHRCalibration::GetSourceGain(UINT pin, UINT range, UINT filter, UINT connection) const
{ 
  return m_source[pin-1][range][filter][connection].gain;
}


//---------------------------------------------------------------------------------------------------------------------
// SetOffsetOffset
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRCalibration::SetOffsetOffset(UINT pin, UINT connection, double value)
{ 
  m_offset[pin-1][connection].offset = value;
}


//---------------------------------------------------------------------------------------------------------------------
// SetOffsetGain
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRCalibration::SetOffsetGain(UINT pin, UINT connection, double value) 
{ 
  m_offset[pin-1][connection].gain = value;
}


//---------------------------------------------------------------------------------------------------------------------
// SetSourceOffset
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRCalibration::SetSourceOffset(UINT pin, UINT range, UINT filter, UINT connection, double value) 
{ 
  m_source[pin-1][range][filter][connection].offset = value;
}


//---------------------------------------------------------------------------------------------------------------------
// SetSourceGain
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRCalibration::SetSourceGain(UINT pin, UINT range, UINT filter, UINT connection, double value) 
{ 
  m_source[pin-1][range][filter][connection].gain = value;
}



//---------------------------------------------------------------------------------------------------------------------
// StiAwgHRShadow
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// constructor
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRShadow::StiAwgHRShadow ()
{
  UINT pin;

  m_hs = NULL;
  memset(&m_altHs, 0, sizeof(m_altHs));
  m_altHs.m_key = AWGHR_HS_KEY;

  m_altHs.frequency[DSPHR_DDS_A] = 0.0;
  m_altHs.frequency[DSPHR_DDS_B] = 0.0;
  m_altHs.frequency[DSPHR_DDS_P] = 0.0;
  m_altHs.mode = DSPHR_PCLOCK_OFF;
  for (pin = 1 ; pin <= AWGHR_CHANS_PER_SLOT ; pin++)
  {
    DSPHR_CLOCKSELECT     clock = (pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
	m_altHs.chanState[ pin - 1 ].gdtClock = DSPHR_GDT_INTERNAL_CLOCK;
	m_altHs.chanState[ pin - 1 ].clockAB  = ( pin == 1 ) ? DSPHR_GDT_CLOCK_A : DSPHR_GDT_CLOCK_B;

    m_altHs.chanState[ pin - 1 ].running		= false;
    m_altHs.chanState[ pin - 1 ].runState		= DSP_STATE_IDLE;
	m_altHs.chanState[ pin - 1 ].relays[ AWGHR_AMP_INPUT ] = AWGHR_RELAY_CLOSE;

    strcpy(m_altHs.chanState[ pin - 1 ].waveform, "");
    m_altHs.chanState[ pin - 1 ].waveformNum	= -1;
    m_altHs.chanState[ pin - 1 ].points			= 0;
    m_altHs.chanState[ pin - 1 ].loop   		= 0;
    m_altHs.chanState[ pin - 1 ].offset 		= 0.0f;
    m_altHs.chanState[ pin - 1 ].gain   		= 1.0f;
    m_altHs.chanState[ pin - 1 ].clock  		= clock;
    m_altHs.chanState[ pin - 1 ].range  		= AWGHR_RANGE_6V;
    m_altHs.chanState[ pin - 1 ].filter 		= AWGHR_FILTER_BYPASS;
    m_altHs.chanState[ pin - 1 ].connection		= AWGHR_CONNECTIONTYPE_MAX;
    m_altHs.chanState[ pin - 1 ].trigger		= DSPHR_TRIGGER_CPU;
    m_altHs.chanState[ pin - 1 ].marker 		= DSPHR_MARKER_NONE;
	m_altHs.chanState[ pin - 1 ].markerSelect 	= DSPHR_MARKER_NONE;
    m_altHs.chanState[ pin - 1 ].marker1Enabled	= FALSE;
    m_altHs.chanState[ pin - 1 ].marker2Enabled	= FALSE;

	for ( int sline = 0; sline < NUM_SYNCBUS_LINES; sline++ )
	{
		m_altHs.chanState[ pin - 1 ].marker1Sync[ sline ] = FALSE;
		m_altHs.chanState[ pin - 1 ].marker2Sync[ sline ] = FALSE;
	}

    strcpy(m_altHs.chanState[ pin - 1 ].markerPattern, "");
    m_altHs.chanState[ pin - 1 ].markerPatternNum	= -1;

    m_altHs.chanState[ pin - 1 ].nominal		= false;

	m_altHs.chanState[ pin - 1 ].dcOutput		= 0.0;
	m_altHs.chanState[ pin - 1 ].relays[ AWGHR_AMP_INPUT ]	= AWGHR_RELAY_OPEN;

	m_altHs.chanState[ pin - 1 ].sampleRate 	= m_altHs.frequency[ clock - 1 ];
    m_altHs.chanState[ pin - 1 ].dutClkMode  	= m_altHs.mode;
	m_altHs.chanState[ pin - 1 ].dutClkRate		= m_altHs.frequency[ DSPHR_DDS_P ];

	memset( m_altHs.chanState[ pin - 1 ].markerPattern, 0, sizeof( m_altHs.chanState[ pin - 1 ].markerPattern ) );

  }
}

StiAwgHRShadow::StiAwgHRShadow (const StiAwgHRShadow& source)
{
  *this = source;
}

//---------------------------------------------------------------------------------------------------------------------
// destructor
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRShadow::~StiAwgHRShadow ()
{
}

//---------------------------------------------------------------------------------------------------------------------
// operator =
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRShadow& StiAwgHRShadow::operator = (const StiAwgHRShadow& source)
{
  memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
  return *this;
}

//sboyajya SPR 136066: The local variable m_hs is removed. It disturbed initialization of m_hs member variable.
//---------------------------------------------------------------------------------------------------------------------
// SetupHardwareStatus
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
  m_hs = (AwgHRHardwareStatus *)ptr;
  if (initialize)
  {
    ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
    memset(ptr, 0, SLOT_SHADOW_SIZE);
    memcpy(m_hs, &m_altHs, sizeof(m_altHs));
  }
}

void StiAwgHRShadow::SetTestState (UINT pin, AwgHRChannelState* testState)
{
    m_testState = testState;
}

//sboyajya SPR 136066: This function needs to initialize hardware status address for AWGHR board.
//---------------------------------------------------------------------------------------------------------------------
// SetHardwareStatusAddress
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
	StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
	m_shadow.SetupHardwareStatus (ptr, initialize);
}

//---------------------------------------------------------------------------------------------------------------------
// GetHS
//---------------------------------------------------------------------------------------------------------------------
AwgHRHardwareStatus* StiAwgHRShadow::GetHs (void) 
{    
  return(m_hs ? m_hs : &m_altHs);
}

//---------------------------------------------------------------------------------------------------------------------
// GetChannel
//---------------------------------------------------------------------------------------------------------------------
const AwgHRChannelState& StiAwgHRShadow::GetChannel(UINT pin) const
{
    if (m_hs)
    {
        if (m_testState /*&& pin == m_testPin*/)
            return *m_testState;
        else
            return m_hs->chanState[pin];
    }
    else 
        return m_altHs.chanState[pin];
}

//---------------------------------------------------------------------------------------------------------------------
// GetChannelStatePtr
//---------------------------------------------------------------------------------------------------------------------
AwgHRChannelState* StiAwgHRShadow::GetChannelStatePtr(UINT pin)
{
    AwgHRChannelState* chs = &m_altHs.chanState[pin];
    if (m_hs)
        chs = &m_hs->chanState[pin];
    return chs;
}

//---------------------------------------------------------------------------------------------------------------------
// SetFrequency
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetFrequency(DSPHR_DDSTYPE dds, double frequency)
{

#if 0
	if ( dds != DSPHR_DDS_P )
	{
		printf( "\tSetFrequency( dds %d, freq %.3f )\n", dds, frequency );
		printf( "\t  DSPHR_CLOCK_%c : Chan 1 : dds %c : freq %.5f :: gdtClock %d <%d> : sampleRate %.5f\n", 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB == 0 ? 'A' : 'B', 
				  dds == 0 ? 'A' : 'B', frequency, 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].gdtClock, 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB, 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].sampleRate );  
		printf( "\t  DSPHR_CLOCK_%c : Chan 2 : dds %c : freq %.5f :: gdtClock %d <%d> : sampleRate %.5f\n", 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].clockAB == 0 ? 'A' : 'B', 
				  dds == 0 ? 'A' : 'B', frequency, 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].gdtClock, 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].clockAB, 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].sampleRate );  
	}
#endif

  GetHs()->frequency[dds] = frequency;
  switch ( GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clock )
  {
	  case DSPHR_CLOCK_A :
		  if ( DSPHR_DDS_A == dds )
		  {
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].sampleRate = frequency;
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].gdtClock   = DSPHR_GDT_INTERNAL_CLOCK;
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB    = DSPHR_GDT_CLOCK_A;
		  }
		  break;
	  case DSPHR_CLOCK_B :
		  if ( DSPHR_DDS_B == dds )
		  {
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].sampleRate = frequency;
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].gdtClock   = DSPHR_GDT_INTERNAL_CLOCK;
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB    = DSPHR_GDT_CLOCK_B;
		  }
		  break;
  }
  switch ( GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].clock )
  {
	  case DSPHR_CLOCK_A :
		  if ( DSPHR_DDS_A == dds )
		  {
			  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].sampleRate = frequency;
			  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].gdtClock   = DSPHR_GDT_INTERNAL_CLOCK;
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB    = DSPHR_GDT_CLOCK_A;
		  }
		  break;
	  case DSPHR_CLOCK_B :
		  if ( DSPHR_DDS_B == dds )
		  {
			  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].sampleRate = frequency;
			  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].gdtClock   = DSPHR_GDT_INTERNAL_CLOCK;
			  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB    = DSPHR_GDT_CLOCK_B;
		  }
		  break;
  }
  if ( DSPHR_DDS_P == dds )
  {
	  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].dutClkRate = frequency;
	  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].dutClkRate = frequency;
  }

#if 0
	if ( dds != DSPHR_DDS_P )
	{
		printf( "\t    DSPHR_CLOCK_%c : Chan 1 : dds %c : freq %.5f :: gdtClock %d <%d> : sampleRate %.5f\n", 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB == 0 ? 'A' : 'B', 
				  dds == 0 ? 'A' : 'B', frequency, 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].gdtClock, 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].clockAB, 
				  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].sampleRate );  
		printf( "\t    DSPHR_CLOCK_%c : Chan 2 : dds %c : freq %.5f :: gdtClock %d <%d> : sampleRate %.5f\n", 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].clockAB == 0 ? 'A' : 'B', 
				  dds == 0 ? 'A' : 'B', frequency, 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].gdtClock, 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].clockAB, 
				  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].sampleRate );  
	}
#endif
}

//---------------------------------------------------------------------------------------------------------------------
// SetMode
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetMode(DSPHR_PCLOCKMODE mode)
{
  GetHs()->mode = mode;
  GetHs()->chanState[ AWGHR_CHAN_1 - 1 ].dutClkMode = mode;
  GetHs()->chanState[ AWGHR_CHAN_2 - 1 ].dutClkMode = mode;
}

//---------------------------------------------------------------------------------------------------------------------
// SetRunning
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetRunning(UINT pin, bool running)
{
  GetHs()->chanState[ pin - 1].running = running;
  if ( running )
  {
	  GetHs()->chanState[ pin - 1 ].runState = DSP_STATE_RUNNING;
	  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AMP_INPUT ] = AWGHR_RELAY_OPEN;
  }
  else
  {
	  GetHs()->chanState[ pin - 1 ].runState = DSP_STATE_IDLE;
  }
}

//---------------------------------------------------------------------------------------------------------------------
// SetWaveform
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetWaveform(UINT pin, const char *waveform)
{
  strcpy(GetHs()->chanState[ pin - 1].waveform, waveform);
}

//---------------------------------------------------------------------------------------------------------------------
// SetWaveformNum
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetWaveformNum(UINT pin, int waveformNum)
{
  GetHs()->chanState[ pin - 1].waveformNum = waveformNum;
}

//---------------------------------------------------------------------------------------------------------------------
// SetPoints
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetPoints(UINT pin, unsigned int points)
{
  GetHs()->chanState[ pin - 1].points = points;
}

//---------------------------------------------------------------------------------------------------------------------
// SetLoop
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetLoop(UINT pin, unsigned short loop)
{
  GetHs()->chanState[ pin - 1].loop = loop;
}

//---------------------------------------------------------------------------------------------------------------------
// SetOffset
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetOffset(UINT pin, float offset)
{
  GetHs()->chanState[ pin - 1].offset = offset;
}

//---------------------------------------------------------------------------------------------------------------------
// SetGain
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetGain(UINT pin, float gain)
{
  GetHs()->chanState[ pin - 1].gain = gain;
}

//---------------------------------------------------------------------------------------------------------------------
// SetDCOutput
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetDCOutput(UINT pin, float dcOutput)
{
  GetHs()->chanState[ pin - 1].dcOutput = dcOutput;
}

//---------------------------------------------------------------------------------------------------------------------
// SetDCOutputRelay
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetDCOutputRelay(UINT pin, bool relayDCOutput)
{
  if ( relayDCOutput )
  {
	  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AMP_INPUT ]	= AWGHR_RELAY_CLOSE;
  }
  else
  {
	  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AMP_INPUT ]	= AWGHR_RELAY_OPEN;
  }
}

//---------------------------------------------------------------------------------------------------------------------
// SetClock
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetClock(UINT pin, DSPHR_CLOCKSELECT clock)
{

#if 0
  printf( "\tSetClock( pin %d, clock %2d ) : freq %.5f  gdt %2d  clockAB %d\n", 
		  pin, clock, GetHs()->chanState[ pin - 1 ].sampleRate, 
		  GetHs()->chanState[ pin - 1 ].gdtClock, GetHs()->chanState[ pin - 1 ].clockAB );
#endif

  GetHs()->chanState[ pin - 1].clock = clock;
  switch ( clock )
  {
	  case	DSPHR_CLOCK_A :
		  GetHs()->chanState[ pin - 1 ].sampleRate = GetHs()->frequency[ clock - 1 ];
		  GetHs()->chanState[ pin - 1 ].gdtClock   = DSPHR_GDT_INTERNAL_CLOCK;
		  GetHs()->chanState[ pin - 1 ].clockAB    = DSPHR_GDT_CLOCK_A;
		  break;
	  case	DSPHR_CLOCK_B :
		  GetHs()->chanState[ pin - 1 ].sampleRate = GetHs()->frequency[ clock - 1 ];
		  GetHs()->chanState[ pin - 1 ].gdtClock   = DSPHR_GDT_INTERNAL_CLOCK;
		  GetHs()->chanState[ pin - 1 ].clockAB    = DSPHR_GDT_CLOCK_B;
		  break;
	  case	DSPHR_CLOCK_SYNC_1 :
	  case	DSPHR_CLOCK_SYNC_2 :
	  case	DSPHR_CLOCK_SYNC_3 :
	  case	DSPHR_CLOCK_SYNC_4 :
	  case	DSPHR_CLOCK_SYNC_5 :
	  case	DSPHR_CLOCK_SYNC_6 :
	  case	DSPHR_CLOCK_SYNC_7 :
	  case	DSPHR_CLOCK_SYNC_8 :
		  //	GetHs()->chanState[ pin - 1 ].sampleRate = 0.0;
		  GetHs()->chanState[ pin - 1 ].gdtClock   = DSPHR_GDT_CLOCK_SELECT( clock - 7 );
		  break;
  }

#if 0
  printf( "\t\tSetClock( pin %d, clock %2d ) : freq %.5f  gdt %2d  clockAB %d\n", 
		  pin, clock, GetHs()->chanState[ pin - 1 ].sampleRate, 
		  GetHs()->chanState[ pin - 1 ].gdtClock, GetHs()->chanState[ pin - 1 ].clockAB );
#endif

}

//---------------------------------------------------------------------------------------------------------------------
// SetRange
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetRange(UINT pin, AWGHR_RANGETYPE range)
{
  GetHs()->chanState[ pin - 1].range = range;
}

//---------------------------------------------------------------------------------------------------------------------
// SetFilter
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetFilter(UINT pin, AWGHR_FILTERTYPE filter)
{
  GetHs()->chanState[ pin - 1 ].filter = filter;
}

//---------------------------------------------------------------------------------------------------------------------
// SetConnection
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetConnection(UINT pin, AWGHR_CONNECTIONTYPE connection)
{
  GetHs()->chanState[ pin - 1 ].connection = connection;

  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_POS ]	= AWGHR_RELAY_OPEN;		//
  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_NEG ]	= AWGHR_RELAY_OPEN;		//

  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_ANALOG1 ]	= AWGHR_RELAY_OPEN;		//
  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_ANALOG2 ]	= AWGHR_RELAY_OPEN;		//

  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_POS ]	= AWGHR_RELAY_OPEN;		//	AWGHR_DUT_P
  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_NEG ]	= AWGHR_RELAY_OPEN;		//	AWGHR_DUT_N

  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_POS ] = AWGHR_RELAY_OPEN;		//	AWGHR_AUX_N
  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_NEG ] = AWGHR_RELAY_OPEN;		//	AWGHR_AUX_N

  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_RTN ]	= AWGHR_RELAY_OPEN;		//	AWGHR_LS_DUT_N
  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_RTN ]	= AWGHR_RELAY_OPEN;		//	AWGHR_LS_AUX_N
  GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ]	= AWGHR_RELAY_OPEN;		//	AWGHR_LS_ON

  switch ( connection )
  {
    case AWGHR_DIFFERENTIAL:					//	AWGHR_DIF				DSPHR_DIFFERENTIAL
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_NEG ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_POS ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_NEG ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_SINGLE_ENDED_POS_LOC:			//	AWGHR_SEP_LS_LOC		DSPHR_SINGLE_ENDED_POS
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_RTN ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_SINGLE_ENDED_POS_REM:			//	AWGHR_SEP_LS_REM		DSPHR_DIFFERENTIAL
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_RTN ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_POS ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_NEG ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_SINGLE_ENDED_NEG:				//	AWGHR_SEN				DSPHR_SINGLE_ENDED_NEG
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_NEG ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_NEG ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;

    case AWGHR_AUX_DIFFERENTIAL:				//	AWGHR_AUX_DIF
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_NEG ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_AUX_SINGLE_ENDED_POS_LOC:		//	AWGHR_AUX_SEP_LS_LOC
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_RTN ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_AUX_SINGLE_ENDED_POS_REM:		//	AWGHR_AUX_SEP_LS_REM
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_RTN ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_AUX_SINGLE_ENDED_NEG:			//	AWGHR_AUX_SEN
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_AUX_NEG ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;

    case AWGHR_ANA_DIFFERENTIAL:  				//	AWGHR_DIF				DSPHR_ABUS_DIFFERENTIAL
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_NEG ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_ANALOG1 ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_ANALOG2 ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_ANA_SINGLE_ENDED_POS_LOC:		//	AWGHR_SEP_LS_LOC		DSPHR_ABUS_SINGLE_ENDED_POS
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_RTN ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_ANALOG1 ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_ANA_SINGLE_ENDED_POS_REM:		//	AWGHR_SEP_LS_REM		DSPHR_ABUS_SINGLE_ENDED_POS
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_POS ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_DUT_RTN ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_ANALOG1 ] = AWGHR_RELAY_CLOSE;
		break;
    case AWGHR_ANA_SINGLE_ENDED_NEG:			//	AWGHR_SEN				DSPHR_ABUS_SINGLE_ENDED_NEG
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_SRC_NEG ] = AWGHR_RELAY_CLOSE;
	  	GetHs()->chanState[ pin - 1 ].relays[ AWGHR_ANALOG2 ] = AWGHR_RELAY_CLOSE;
	    GetHs()->chanState[ pin - 1 ].relays[ AWGHR_GND_RTN ] = AWGHR_RELAY_CLOSE;
		break;

    case AWGHR_CONNECTIONTYPE_MAX:
		break;
  }

}

//---------------------------------------------------------------------------------------------------------------------
// SetTrigger
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetTrigger(UINT pin, DSPHR_TRIGGERSRC trigger)
{
  GetHs()->chanState[ pin - 1 ].trigger = trigger;
}

//---------------------------------------------------------------------------------------------------------------------
// SetMarker
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetMarker(UINT pin, DSPHR_MARKERTYPE marker)
{
  GetHs()->chanState[ pin - 1 ].marker = marker;
  switch ( marker )
  {
	  case	DSPHR_MARKER_NONE	:
		  GetHs()->chanState[ pin - 1 ].marker1Enabled = FALSE;
		  GetHs()->chanState[ pin - 1 ].marker2Enabled = FALSE;
		  break;
	  case	DSPHR_MARKER_1		:
		  GetHs()->chanState[ pin - 1 ].marker1Enabled = TRUE;
		  GetHs()->chanState[ pin - 1 ].marker2Enabled = FALSE;
		  break;
	  case	DSPHR_MARKER_2		:
		  GetHs()->chanState[ pin - 1 ].marker1Enabled = FALSE;
		  GetHs()->chanState[ pin - 1 ].marker2Enabled = TRUE;
		  break;
	  case	DSPHR_MARKER_BOTH	:
		  GetHs()->chanState[ pin - 1 ].marker1Enabled = TRUE;
		  GetHs()->chanState[ pin - 1 ].marker2Enabled = TRUE;
		  break;
  }
}

//---------------------------------------------------------------------------------------------------------------------
// SetMarkerSelect
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetMarkerSelect(UINT pin, DSPHR_MARKERTYPE markerSelect)
{
  GetHs()->chanState[ pin - 1 ].markerSelect = markerSelect;
}

//---------------------------------------------------------------------------------------------------------------------
// SetMarkerSyncConn
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetMarkerSyncConn(UINT pin, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line)
{
	switch( marker )
	{
		case DSPHR_MARKER_1 :
		  GetHs()->chanState[ pin - 1 ].marker1Sync[ line ] = TRUE;
		  if ( GetHs()->chanState[ pin - 1 ].marker2Sync[ line ] )
		  {
			  GetHs()->chanState[ pin - 1 ].marker2Sync[ line ] = FALSE;
		  }
		  break;
		case DSPHR_MARKER_2 :
		  GetHs()->chanState[ pin - 1 ].marker2Sync[ line ] = TRUE;
		  if ( GetHs()->chanState[ pin - 1 ].marker1Sync[ line ] )
		  {
			  GetHs()->chanState[ pin - 1 ].marker1Sync[ line ] = FALSE;
		  }
		  break;
		default :
		  break;
	}
}

//---------------------------------------------------------------------------------------------------------------------
// ClearMarkerSyncConn
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::ClearMarkerSyncConn(UINT pin, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line)
{
	switch( marker )
	{
		case DSPHR_MARKER_1 :
		  GetHs()->chanState[ pin - 1 ].marker1Sync[ line ] = FALSE;
		  break;
		case DSPHR_MARKER_2 :
		  GetHs()->chanState[ pin - 1 ].marker2Sync[ line ] = FALSE;
		  break;
		default :
		  break;
	}
}

//---------------------------------------------------------------------------------------------------------------------
// SetMarkerPattern
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetMarkerPattern(UINT pin, char *markerPattern)
{
  strcpy(GetHs()->chanState[ pin - 1].markerPattern, markerPattern);
}

//---------------------------------------------------------------------------------------------------------------------
// SetMarkerPatternNum
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetMarkerPatternNum(UINT pin, int markerPatternNum)
{
  GetHs()->chanState[ pin - 1].markerPatternNum = markerPatternNum;
}

//---------------------------------------------------------------------------------------------------------------------
// SetNominal
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRShadow::SetNominal(UINT pin, bool nominal)
{
  GetHs()->chanState[ pin - 1 ].nominal = nominal;
}

void StiAwgHRShadow::SetPinNumber (UINT pin, int pinNumber)
{
    GetHs()->chanState[ pin - 1 ].pinNumber = pinNumber;
}

int StiAwgHRShadow::GetPinNumber (UINT pin)
{
    return GetHs()->chanState[ pin - 1 ].pinNumber;
}

//---------------------------------------------------------------------------------------------------------------------
// StiAwgHRBoard
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// constructor
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRBoard::StiAwgHRBoard ()
{
}

StiAwgHRBoard::StiAwgHRBoard (const StiAwgHRBoard& source)
{
  *this = source;
}

//---------------------------------------------------------------------------------------------------------------------
// destructor
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRBoard::~StiAwgHRBoard ()
{
}

//---------------------------------------------------------------------------------------------------------------------
// operator =
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRBoard& StiAwgHRBoard::operator = (const StiAwgHRBoard& source)
{
  m_calibration = source.m_calibration;
  return *this;
}

//---------------------------------------------------------------------------------------------------------------------
// CopyCalFactors
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::CopyCalFactors (StiTestHeadBoard* source)
{
  StiTestHeadBoard::CopyCalFactors(source);
  m_calibration = ((StiAwgHRBoard*) source)->m_calibration;
}

//---------------------------------------------------------------------------------------------------------------------
// Serialize
//---------------------------------------------------------------------------------------------------------------------
//IMPLEMENT_SERIAL (StiAwgHRBoard, CObject, 0x0001)
void StiAwgHRBoard::Serialize(CArchive& ar)
{
  StiTestHeadBoard::Serialize(ar);
  if (ar.IsStoring())
  {
    ar << OEMTESTER_VERSION + AWGHR_BOARD_VERSION;
  }
  else
  {
    int version;
    ar >> version;
    if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWGHR_BOARD_VERSION)
    {
      MakeFileError ("AwgHR Board", OEMTESTER_VERSION + AWGHR_BOARD_VERSION, version); 
    }
  }
  m_calibration.Serialize (ar);
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeCal
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::SerializeCal(CArchive& ar)
{
  m_calibration.Serialize(ar);
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeCalTextIn
//---------------------------------------------------------------------------------------------------------------------
int StiAwgHRBoard::SerializeCalTextIn(CStdioFile& inFile)
{
  StiTestHeadBoard::SerializeCalTextIn(inFile);
  return m_calibration.SerializeTextIn(inFile);
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeCalTextOut
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::SerializeCalTextOut(CStdioFile& outFile)
{
  StiTestHeadBoard::SerializeCalTextOut(outFile);
  m_calibration.SerializeTextOut(outFile);
}

//---------------------------------------------------------------------------------------------------------------------
// GetCalibration
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRCalibration* StiAwgHRBoard::GetCalibration(void)
{ 
  return &m_calibration;
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowFrequency
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowFrequency(DSPHR_DDSTYPE dds, double frequency)
{
  m_shadow.SetFrequency(dds, frequency);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMode
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowMode(DSPHR_PCLOCKMODE mode)
{
  m_shadow.SetMode(mode);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowRunning
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowRunning(UINT pin ,bool running) 
{
  m_shadow.SetRunning(pin, running);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowWaveform
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowWaveform(UINT pin, const char *waveform)
{
  m_shadow.SetWaveform(pin, waveform);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowWaveformNum
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowWaveformNum(UINT pin, int waveformNum)
{
  m_shadow.SetWaveformNum(pin, waveformNum);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowPoints
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowPoints(UINT pin, unsigned int points)
{
  m_shadow.SetPoints(pin, points);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowLoop
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowLoop(UINT pin, unsigned short loop)
{
  m_shadow.SetLoop(pin,loop);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowOffset
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowOffset(UINT pin, float offset)
{
  m_shadow.SetOffset(pin, offset);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowGain
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowGain(UINT pin, float gain)
{
  m_shadow.SetGain(pin,gain);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowDCOutput
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowDCOutput(UINT pin, float dcOutput)
{
  m_shadow.SetDCOutput(pin, dcOutput);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowDCOutputRelay
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowDCOutputRelay(UINT pin, bool relayDCOutput)
{
  m_shadow.SetDCOutputRelay(pin, relayDCOutput );
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowClock
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowClock(UINT pin, DSPHR_CLOCKSELECT clock)
{
  m_shadow.SetClock(pin, clock);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowRange
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowRange(UINT pin, AWGHR_RANGETYPE range)
{
  m_shadow.SetRange(pin, range);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowFilter
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowFilter(UINT pin, AWGHR_FILTERTYPE filter)
{
  m_shadow.SetFilter(pin, filter);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowConnection
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowConnection(UINT pin, AWGHR_CONNECTIONTYPE connection)
{
  m_shadow.SetConnection(pin, connection);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowTrigger
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowTrigger(UINT pin, DSPHR_TRIGGERSRC trigger)
{
  m_shadow.SetTrigger(pin, trigger);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMarker
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowMarker(UINT pin, DSPHR_MARKERTYPE marker)
{
  m_shadow.SetMarker(pin, marker);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMarkerSyncConn
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowMarkerSyncConn(UINT pin, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line)
{
  m_shadow.SetMarkerSyncConn(pin, marker, line);
}

//---------------------------------------------------------------------------------------------------------------------
// ClearMarkerSyncConn
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ClearMarkerSyncConn(UINT pin, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line)
{
  m_shadow.ClearMarkerSyncConn(pin, marker, line);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMarkerSelect
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowMarkerSelect(UINT pin, DSPHR_MARKERTYPE markerSelect)
{
  m_shadow.SetMarkerSelect(pin, markerSelect);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMarkerPattern
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowMarkerPattern(UINT pin, char *waveform)
{
  m_shadow.SetMarkerPattern(pin, waveform);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMarkerPatternNum
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowMarkerPatternNum(UINT pin, int markerPatternNum)
{
  m_shadow.SetMarkerPatternNum(pin, markerPatternNum);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowNominal
//---------------------------------------------------------------------------------------------------------------------
void StiAwgHRBoard::ShadowNominal(UINT pin, bool nominal)
{
  m_shadow.SetNominal(pin, nominal);
}

//---------------------------------------------------------------------------------------------------------------------
// GetFrequency
//---------------------------------------------------------------------------------------------------------------------
double StiAwgHRBoard::GetFrequency(DSPHR_DDSTYPE dds)
{ 
  return m_shadow.GetHs()->frequency[dds];
}

//---------------------------------------------------------------------------------------------------------------------
// GetRunning
//---------------------------------------------------------------------------------------------------------------------
bool StiAwgHRBoard::GetRunning (UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].running;
}

//---------------------------------------------------------------------------------------------------------------------
// GetWaveform
//---------------------------------------------------------------------------------------------------------------------
char* StiAwgHRBoard::GetWaveform(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].waveform;
}

//---------------------------------------------------------------------------------------------------------------------
// GetWaveformNum
//---------------------------------------------------------------------------------------------------------------------
int StiAwgHRBoard::GetWaveformNum(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].waveformNum;
}

//---------------------------------------------------------------------------------------------------------------------
// GetMarkerPatternNum
//---------------------------------------------------------------------------------------------------------------------
int StiAwgHRBoard::GetMarkerPatternNum(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].markerPatternNum;
}

//---------------------------------------------------------------------------------------------------------------------
// GetPoints
//---------------------------------------------------------------------------------------------------------------------
unsigned int StiAwgHRBoard::GetPoints(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].points;
}

//---------------------------------------------------------------------------------------------------------------------
// GetGain
//---------------------------------------------------------------------------------------------------------------------
float StiAwgHRBoard::GetGain(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].gain;
}

//---------------------------------------------------------------------------------------------------------------------
// GetDDSClock
//---------------------------------------------------------------------------------------------------------------------
DSPHR_GDT_INT_CLOCK StiAwgHRBoard::GetDDSClock(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].clockAB;
}

//---------------------------------------------------------------------------------------------------------------------
// GetClock
//---------------------------------------------------------------------------------------------------------------------
DSPHR_CLOCKSELECT StiAwgHRBoard::GetClock(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].clock;
}

//---------------------------------------------------------------------------------------------------------------------
// GetRange
//---------------------------------------------------------------------------------------------------------------------
AWGHR_RANGETYPE StiAwgHRBoard::GetRange(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].range;
}

//---------------------------------------------------------------------------------------------------------------------
// GetFilter
//---------------------------------------------------------------------------------------------------------------------
AWGHR_FILTERTYPE StiAwgHRBoard::GetFilter(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].filter;
}

//---------------------------------------------------------------------------------------------------------------------
// GetConnection
//---------------------------------------------------------------------------------------------------------------------
AWGHR_CONNECTIONTYPE StiAwgHRBoard::GetConnection(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].connection;
}

//---------------------------------------------------------------------------------------------------------------------
// GetMarker
//---------------------------------------------------------------------------------------------------------------------
DSPHR_MARKERTYPE StiAwgHRBoard::GetMarker(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].marker;
}

//---------------------------------------------------------------------------------------------------------------------
// GetNominal
//---------------------------------------------------------------------------------------------------------------------
bool StiAwgHRBoard::GetNominal(UINT pin)
{ 
  return m_shadow.GetHs()->chanState[ pin - 1 ].nominal;
}


//---------------------------------------------------------------------------------------------------------------------
// DIGHR Classes
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// StiDigHRCalibration
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// constructor
//---------------------------------------------------------------------------------------------------------------------
StiDigHRCalibration::StiDigHRCalibration ()
{
  short i, j, k, l;

  for (i = 1 ; i <= DIGHR_CHANS_PER_SLOT ; i++)
  {
    SetOffsetGain (i, 1.0);
    for (j = 0 ; j < DIGHR_CAL_RANGES ; j++)
      for (k = 0 ; k < DIGHR_CAL_FILTERS ; k++)
        for (l = 0; l < DIGHR_CAL_CONNECTIONS; l++)
        {
          SetMeasureOffset (i, j, k, l, 0.0);
          SetMeasureGain (i, j, k, l, 1.0);
        }
  }
}

StiDigHRCalibration::StiDigHRCalibration (const StiDigHRCalibration& source)
{
  *this = source;
}

//---------------------------------------------------------------------------------------------------------------------
// destructor
//---------------------------------------------------------------------------------------------------------------------
StiDigHRCalibration::~StiDigHRCalibration ()
{
}

//---------------------------------------------------------------------------------------------------------------------
// operator =
//---------------------------------------------------------------------------------------------------------------------
StiDigHRCalibration& StiDigHRCalibration::operator = (const StiDigHRCalibration& source)
{
  short i, j, k, l;

  for (i = 1 ; i <= DIGHR_CHANS_PER_SLOT ; i++)
  {
    SetOffsetGain (i, source.GetOffsetGain (i));
    for (j = 0 ; j < DIGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < DIGHR_CAL_FILTERS ; k++)
      {
        for (l = 0; l < DIGHR_CAL_CONNECTIONS; l++)
        {
          SetMeasureOffset (i, j, k, l, source.GetMeasureOffset (i, j, k, l));
          SetMeasureGain (i, j, k, l, source.GetMeasureGain (i, j, k, l));
        }
      }
    }
  }
  return *this;
}

//---------------------------------------------------------------------------------------------------------------------
// Serialize
//---------------------------------------------------------------------------------------------------------------------
//IMPLEMENT_SERIAL (StiDigHRCalibration, CObject, 0x0001)
void StiDigHRCalibration::Serialize(CArchive& ar)
{
  short i, j, k, l;
  int   version;

  if (ar.IsStoring())
  {
    ar << OEMTESTER_VERSION + DIGHR_BOARD_VERSION;
    for (i = 1 ; i <= DIGHR_CHANS_PER_SLOT ; i++)
    {
      ar << GetOffsetGain (i);
      for (j = 0 ; j < DIGHR_CAL_RANGES ; j++)
      {
        for (k = 0 ; k < DIGHR_CAL_FILTERS ; k++)
        {
          for (l = 0; l < DIGHR_CAL_CONNECTIONS; l++)
          {
            ar << GetMeasureOffset (i, j, k, l);
            ar << GetMeasureGain (i, j, k, l);
          }
        }
      }
    }
  }
  else
  {
    ar >> version;
    if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIGHR_BOARD_VERSION)
      MakeFileError ("DigHr Board Calibration", OEMTESTER_VERSION + DIGHR_BOARD_VERSION, version); 
    for (i = 1 ; i <= DIGHR_CHANS_PER_SLOT ; i++)
    {
      ar >> m_offset[i-1].gain;
      for (j = 0 ; j < DIGHR_CAL_RANGES ; j++)
      {
        for (k = 0 ; k < DIGHR_CAL_FILTERS ; k++)
        {
          for (l = 0; l < DIGHR_CAL_CONNECTIONS; l++)
          {
            ar >> m_measure[i-1][j][k][l].offset;
            ar >> m_measure[i-1][j][k][l].gain;
          }
        }
      }
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeTextOut
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRCalibration::SerializeTextOut(CStdioFile& outFile)
{
  short i, j, k, l;
  char  tmp[512];

  outFile.WriteString("Pin\tRange\tFilter\tConnection\tMeasure Gain\n");
  for (i = 1 ; i <= DIGHR_CHANS_PER_SLOT ; i++)
  {
    sprintf (tmp, "%d\t%.4lf\n", i, GetOffsetGain(i));
    outFile.WriteString(tmp);
    for (j = 0 ; j < DIGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < DIGHR_CAL_FILTERS ; k++)
      {
        for (l = 0; l < DIGHR_CAL_CONNECTIONS; l++)
        {
          sprintf (tmp, "%d\t%d\t%d\t%d\t%.4lf\t%.4lf\n", i, j+1, k+1, l+1, GetMeasureOffset(i, j, k, l),
                   GetMeasureGain(i, j, k, l));
          outFile.WriteString(tmp);
        }
      }
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeTextIn
//---------------------------------------------------------------------------------------------------------------------
int StiDigHRCalibration::SerializeTextIn(CStdioFile& inFile)
{
  double  rOffsetGain, rMeasureOffset, rMeasureGain;
  short   i, j, k, l;
  int     ri, rj, rk, rl;
  char    tmp[512];

  inFile.ReadString(tmp, 512);
  for (i = 1; i <= DIGHR_CHANS_PER_SLOT ; i++)
  {
    inFile.ReadString(tmp, 512);
    rOffsetGain = 0;
    ri = 0;
    if (sscanf(tmp,"%d %lf", &ri, &rOffsetGain) != 2)
      return 1;
    if (i != ri)
      return 1;
    SetOffsetGain (i, rOffsetGain);
    for (j = 0 ; j < DIGHR_CAL_RANGES ; j++)
    {
      for (k = 0 ; k < DIGHR_CAL_FILTERS ; k++)
      {
        for (l = 0; l < DIGHR_CAL_CONNECTIONS; l++)
        {
          inFile.ReadString(tmp, 512);
          rMeasureOffset = 0;
          rMeasureGain = 0;
          ri = 0, rj = 0, rk = 0, rl = 0;
          if (sscanf(tmp,"%d %d %d %d %lf %lf", &ri, &rj, &rk, &rl, &rMeasureOffset, &rMeasureGain) != 6)
            return 1;
          if ((i != ri) || ((j+1) != rj) || ((k+1) != rk) || ((l+1) != rl))
            return 1;
          SetMeasureOffset (i, j, k, l, rMeasureOffset);
          SetMeasureGain  (i, j, k, l, rMeasureGain);
        }
      }
    }
  }

  return 0;
}

//---------------------------------------------------------------------------------------------------------------------
// GetOffsetGain
//---------------------------------------------------------------------------------------------------------------------
double StiDigHRCalibration::GetOffsetGain(UINT pin) const
{ 
  return m_offset[pin-1].gain;
}

//---------------------------------------------------------------------------------------------------------------------
// GetMeasureOffset
//---------------------------------------------------------------------------------------------------------------------
double StiDigHRCalibration::GetMeasureOffset(UINT pin, UINT range, UINT filter, UINT connection) const 
{ 
  return m_measure[pin-1][range][filter][connection].offset;
}

//---------------------------------------------------------------------------------------------------------------------
// GetMeasureGain
//---------------------------------------------------------------------------------------------------------------------
double StiDigHRCalibration::GetMeasureGain(UINT pin, UINT range, UINT filter, UINT connection) const 
{ 
  return m_measure[pin-1][range][filter][connection].gain;
}

//---------------------------------------------------------------------------------------------------------------------
// SetOffsetGain
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRCalibration::SetOffsetGain(UINT pin, double value) 
{ 
  m_offset[pin-1].gain = value;
}

//---------------------------------------------------------------------------------------------------------------------
// SetMeasureOffset
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRCalibration::SetMeasureOffset(UINT pin, UINT range, UINT filter, UINT connection, double value)
{ 
  m_measure[pin-1][range][filter][connection].offset = value;
}

//---------------------------------------------------------------------------------------------------------------------
// SetMeasureGain
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRCalibration::SetMeasureGain(UINT pin, UINT range, UINT filter, UINT connection, double value)
{ 
  m_measure[pin-1][range][filter][connection].gain = value;
}



//---------------------------------------------------------------------------------------------------------------------
// StiDigHRShadow
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// constructor
//---------------------------------------------------------------------------------------------------------------------
StiDigHRShadow::StiDigHRShadow ()
{
  UINT pin;

  m_hs = NULL;
  m_testState = NULL;
  memset(&m_altHs, 0, sizeof(m_altHs));
  m_altHs.m_key = DIGHR_HS_KEY;

  m_altHs.frequency[DSPHR_DDS_A] = 0.0;
  m_altHs.frequency[DSPHR_DDS_B] = 0.0;
  m_altHs.frequency[DSPHR_DDS_P] = 0.0;
  m_altHs.mode = DSPHR_PCLOCK_OFF;
  for (pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
    m_altHs.channelStates[pin-1].ddsClock = ( m_altHs.channelStates[pin-1].clock == DSPHR_CLOCK_A ? DSPHR_DDS_A : DSPHR_DDS_B );
    m_altHs.channelStates[pin-1].sampleFrequency = DigHRChannelStateSampleFrequency( m_altHs.channelStates[pin-1].clock, m_altHs.frequency );
    m_altHs.channelStates[pin-1].dutClkMode = m_altHs.mode ;
    m_altHs.channelStates[pin-1].dutClkFrequency = m_altHs.frequency[DSPHR_DDS_P];
    m_altHs.channelStates[pin-1].running = DSP_STATE_IDLE;
    m_altHs.channelStates[pin-1].points = 0;
    m_altHs.channelStates[pin-1].offset = 0.0f;
    
    // change in clock & frequency effects change in sampleFrequency
    m_altHs.channelStates[pin-1].clock =  (pin == 1 ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
    //
    
        
    m_altHs.channelStates[pin-1].range = DIGHR_RANGE_6V;
    m_altHs.channelStates[pin-1].filter = DIGHR_FILTER_LP_BYPASS_BR_BYPASS;
    m_altHs.channelStates[pin-1].lpFilter = DIGHR_LP_FILTER_BYPASS;
    m_altHs.channelStates[pin-1].brFilter = DIGHR_BR_FILTER_BYPASS;
    m_altHs.channelStates[pin-1].trigger = DSPHR_TRIGGER_CPU;
    //m_altHs.channelStates[pin-1].SetConnection( DIGHR_CONNECTIONTYPE_MAX );
    m_altHs.channelStates[pin-1].marker =DSPHR_MARKER_NONE;
    m_altHs.channelStates[pin-1].nominal = false;
    //m_altHs.channelStates[pin-1].start_time = timeval();
    m_altHs.channelStates[pin-1].pinNumber = 0;
    m_altHs.SetConnection( pin-1, DIGHR_CONNECTIONTYPE_MAX );
    m_altHs.channelStates[pin-1].Ana1Switch = false;
    m_altHs.channelStates[pin-1].DutPosSwitch = false;
    m_altHs.channelStates[pin-1].AuxPosSwitch = false;
    m_altHs.channelStates[pin-1].AuxNegSwitch = false;
    m_altHs.channelStates[pin-1].DutNegSwitch = false;
    m_altHs.channelStates[pin-1].Ana2Switch = false;
  }
}

StiDigHRShadow::StiDigHRShadow (const StiDigHRShadow& source)
{
  *this = source;
}

//---------------------------------------------------------------------------------------------------------------------
// destructor
//---------------------------------------------------------------------------------------------------------------------
StiDigHRShadow::~StiDigHRShadow ()
{
}

DIGHR_CONNECTIONTYPE DigHRHardwareStatus::SetSwitches( UINT chan, DIGHR_CONNECTIONTYPE  connection )
{
    switch ( connection ) 
    {
        case DIGHR_SINGLE_ENDED_POS:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = true;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = false;
            break;

        case DIGHR_SINGLE_ENDED_NEG:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = true;
            channelStates[chan].Ana2Switch   = false;
            break;

        case DIGHR_DIFFERENTIAL:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = true;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = true;
            channelStates[chan].Ana2Switch   = false;
            break;

        case DIGHR_AUX_SINGLE_ENDED_POS:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = true;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = false;
            break;

        case DIGHR_AUX_SINGLE_ENDED_NEG:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = true;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = false;
            break;

        case DIGHR_AUX_DIFFERENTIAL:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = true;
            channelStates[chan].AuxNegSwitch = true;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = false;
            break;

        case DIGHR_ANA_SINGLE_ENDED_POS:
            channelStates[chan].Ana1Switch   = true;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = false;
            break;

        case DIGHR_ANA_SINGLE_ENDED_NEG:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = true;
            break;

        case DIGHR_ANA_DIFFERENTIAL:
            channelStates[chan].Ana1Switch   = true;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = true;
            break;

        case DIGHR_CAL_SINGLE_ENDED_POS:
        case DIGHR_CAL_SINGLE_ENDED_NEG:
        case DIGHR_CAL_DIFFERENTIAL:
        case DIGHR_CONNECTIONTYPE_MAX:
            channelStates[chan].Ana1Switch   = false;
            channelStates[chan].DutPosSwitch = false;
            channelStates[chan].AuxPosSwitch = false;
            channelStates[chan].AuxNegSwitch = false;
            channelStates[chan].DutNegSwitch = false;
            channelStates[chan].Ana2Switch   = false;
            break;
  
  }
  
  return connection;
}

DIGHR_CONNECTIONTYPE  DigHRHardwareStatus::SetConnection( UINT chan, DIGHR_CONNECTIONTYPE connection )
{ 
  if (chanOk(chan))
  {
      channelStates[chan].connection = connection;
      SetSwitches( chan, connection );
      return channelStates[chan].connection;
  }
  
  return channelStates[0].connection;
}


//---------------------------------------------------------------------------------------------------------------------
// SetTestState
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetTestState (UINT pin, DigHRChannelState* testState)
{
    m_testState = testState;
    testPin = pin;
}

//---------------------------------------------------------------------------------------------------------------------
// operator =
//---------------------------------------------------------------------------------------------------------------------
StiDigHRShadow& StiDigHRShadow::operator = (const StiDigHRShadow& source)
{
  memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
  return *this;
}

//---------------------------------------------------------------------------------------------------------------------
// SetupHardwareStatus
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
  m_hs = (DigHRHardwareStatus *)ptr;
  if (initialize)
  {
    ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
    memset(ptr, 0, SLOT_SHADOW_SIZE);
    memcpy(m_hs, &m_altHs, sizeof(m_altHs));
  }
}

//---------------------------------------------------------------------------------------------------------------------
// GetHS
//---------------------------------------------------------------------------------------------------------------------
DigHRHardwareStatus* StiDigHRShadow::GetHs (void) 
{    
    return(m_hs ? m_hs : &m_altHs);
}


//---------------------------------------------------------------------------------------------------------------------
// SetFrequency
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetFrequency(DSPHR_DDSTYPE dds, double frequency)
{
    DigHRHardwareStatus* pHs = GetHs();
    pHs->frequency[dds] = frequency; 
    
    if ( dds== DSPHR_DDS_P ) // DUT Clock value same for all channels
    {
        for ( int chan=0; chan<DIGHR_CHANS_PER_SLOT; ++chan )
            pHs->channelStates[chan].dutClkFrequency = frequency ;
    }
    else // Sample clock
    {
        // change in frequency[] effects change in sampleFrequency of channel state if dds == DSPHR_DDS_A || DSPHR_DDS_B
        // find the channels using this dds clock source and update their sample frequency
        for ( int chan=0; chan<DIGHR_CHANS_PER_SLOT; ++chan )
        { 
            if ( pHs->channelStates[chan].clock == DSPHR_CLOCK_A && dds == DSPHR_DDS_A ||      
                 pHs->channelStates[chan].clock == DSPHR_CLOCK_B && dds == DSPHR_DDS_B     )
                pHs->channelStates[chan].sampleFrequency = DigHRChannelStateSampleFrequency( pHs->channelStates[chan].clock, pHs->frequency );
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
// SetMode
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetMode(DSPHR_PCLOCKMODE mode)
{
    DigHRHardwareStatus* pHs = GetHs();
    
    pHs->mode = mode;
    
    // DUT Clock mode value same for all channels
    for ( int chan=0; chan<DIGHR_CHANS_PER_SLOT; ++chan )
        pHs->channelStates[chan].dutClkMode = mode ;

}

//---------------------------------------------------------------------------------------------------------------------
// SetRunning
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetRunning(UINT pin, DSP_RUN_STATE running)
{
    GetHs()->channelStates[pin-1].running = running;
}

//---------------------------------------------------------------------------------------------------------------------
// SetPoints
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetPoints(UINT pin, unsigned int points)
{
    GetHs()->channelStates[pin-1].points = points;
}

//---------------------------------------------------------------------------------------------------------------------
// SetOffset
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetOffset(UINT pin, float offset)
{
    GetHs()->channelStates[pin-1].offset = offset;
}

//---------------------------------------------------------------------------------------------------------------------
// SetClock
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetClock(UINT pin, DSPHR_CLOCKSELECT clock)
{
    DigHRHardwareStatus* pHs = GetHs();  
    // change in clock effects change in sampleFrequency
    pHs->channelStates[pin-1].clock = clock;
    if ( clock == DSPHR_CLOCK_A || clock == DSPHR_CLOCK_B ) 
    {
        pHs->channelStates[pin-1].ddsClock = ( pHs->channelStates[pin-1].clock == DSPHR_CLOCK_A ? DSPHR_DDS_A : DSPHR_DDS_B );
        pHs->channelStates[pin-1].sampleFrequency = DigHRChannelStateSampleFrequency( pHs->channelStates[pin-1].clock, pHs->frequency );
    }
    else
    {
        pHs->channelStates[pin-1].ddsClock = DSPHR_DDS_A;
        pHs->channelStates[pin-1].sampleFrequency = 0.0;
    }
}

//---------------------------------------------------------------------------------------------------------------------
// SetRange
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetRange(UINT pin, DIGHR_RANGETYPE range)
{
    GetHs()->channelStates[pin-1].range = range;
}

//---------------------------------------------------------------------------------------------------------------------
// SetFilter
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetFilter(UINT pin, DIGHR_FILTERTYPE filter)
{
    DigHRHardwareStatus* hs = GetHs();
    hs->channelStates[pin-1].filter = filter;
    
    switch ( hs->channelStates[pin-1].filter )
    {
        case DIGHR_FILTER_LP_BYPASS_BR_BYPASS:
        hs->channelStates[pin-1].lpFilter = DIGHR_LP_FILTER_BYPASS;
        hs->channelStates[pin-1].brFilter = DIGHR_BR_FILTER_BYPASS;
        break;
        
        case DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS:
        hs->channelStates[pin-1].lpFilter = DIGHR_LP_FILTER_ANTIALIAS;
        hs->channelStates[pin-1].brFilter = DIGHR_BR_FILTER_BYPASS;
        break;
        
        case DIGHR_FILTER_LP_NOISE_BR_BYPASS:
        hs->channelStates[pin-1].lpFilter = DIGHR_LP_FILTER_NOISE;
        hs->channelStates[pin-1].brFilter = DIGHR_BR_FILTER_BYPASS;
        break;
        
        case DIGHR_FILTER_LP_BYPASS_BR_NOTCH:
        hs->channelStates[pin-1].lpFilter = DIGHR_LP_FILTER_BYPASS;
        hs->channelStates[pin-1].brFilter = DIGHR_BR_FILTER_NOTCH;
        break;
        
        case DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH:
        hs->channelStates[pin-1].lpFilter = DIGHR_LP_FILTER_ANTIALIAS;
        hs->channelStates[pin-1].brFilter = DIGHR_BR_FILTER_NOTCH;
        break;
        
        case DIGHR_FILTER_LP_NOISE_BR_NOTCH:
        hs->channelStates[pin-1].lpFilter = DIGHR_LP_FILTER_NOISE;
        hs->channelStates[pin-1].brFilter = DIGHR_BR_FILTER_NOTCH;
        break;
        
        default:
        break;
    }
}

//---------------------------------------------------------------------------------------------------------------------
// SetConnection
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetConnection(UINT pin, DIGHR_CONNECTIONTYPE connection)
{
    //GetHs()->channelStates[pin-1].connection = connection;
    GetHs()->SetConnection( pin-1, connection );
}

//---------------------------------------------------------------------------------------------------------------------
// SetTrigger
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetTrigger(UINT pin, DSPHR_TRIGGERSRC trigger)
{
    GetHs()->channelStates[pin-1].trigger = trigger;
}

//---------------------------------------------------------------------------------------------------------------------
// SetMarker
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetMarker(UINT pin, DSPHR_MARKERTYPE marker)
{
    GetHs()->channelStates[pin-1].marker = marker;
}

//---------------------------------------------------------------------------------------------------------------------
// SetNominal
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetNominal(UINT pin, bool nominal)
{
    GetHs()->channelStates[pin-1].nominal = nominal;
}

//---------------------------------------------------------------------------------------------------------------------
// SetStartTime
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetStartTime(UINT pin, timeval start_time)
{
    GetHs()->channelStates[pin-1].start_time = start_time;
}

//---------------------------------------------------------------------------------------------------------------------
// SetPinNumber
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRShadow::SetPinNumber (UINT pin, int pinNumber)
{
    GetHs()->channelStates[pin-1].pinNumber = pinNumber;
}

//---------------------------------------------------------------------------------------------------------------------
// GetPinNumber
//---------------------------------------------------------------------------------------------------------------------
int StiDigHRShadow::GetPinNumber (UINT pin)
{
    return GetHs()->channelStates[pin-1].pinNumber;
}


//---------------------------------------------------------------------------------------------------------------------
// StiDigHRBoard
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// constructor
//---------------------------------------------------------------------------------------------------------------------
StiDigHRBoard::StiDigHRBoard ()
{
  for (UINT pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
    m_waveform[pin-1] = NULL;
    m_waveforms[pin-1] = 0;
    m_waveform_next_address[pin-1] = 0x0000;
  }
}

StiDigHRBoard::StiDigHRBoard (const StiDigHRBoard& source)
{
  for (UINT pin = 1 ; pin <= DIGHR_CHANS_PER_SLOT ; pin++)
  {
    m_waveform[pin-1] = NULL;
    m_waveforms[pin-1] = 0;
    m_waveform_next_address[pin-1] = 0x0000;
  }
  *this = source;
}

//---------------------------------------------------------------------------------------------------------------------
// destructor
//---------------------------------------------------------------------------------------------------------------------
StiDigHRBoard::~StiDigHRBoard ()
{
}

//---------------------------------------------------------------------------------------------------------------------
// operator =
//---------------------------------------------------------------------------------------------------------------------
StiDigHRBoard& StiDigHRBoard::operator = (const StiDigHRBoard& source)
{
  m_calibration = source.m_calibration;
  return *this;
}

//---------------------------------------------------------------------------------------------------------------------
// CopyCalFactors
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::CopyCalFactors (StiTestHeadBoard* source)
{
  StiTestHeadBoard::CopyCalFactors(source);
  m_calibration = ((StiDigHRBoard*) source)->m_calibration;
}

//---------------------------------------------------------------------------------------------------------------------
// Serialize
//---------------------------------------------------------------------------------------------------------------------
//IMPLEMENT_SERIAL (StiDigHRBoard, CObject, 0x0001)
void StiDigHRBoard::Serialize(CArchive& ar)
{
  StiTestHeadBoard::Serialize(ar);
  if (ar.IsStoring())
  {
    ar << OEMTESTER_VERSION + DIGHR_BOARD_VERSION;
  }
  else
  {
    int version;
    ar >> version;
    if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIGHR_BOARD_VERSION)
    {
      MakeFileError ("DigHR Board", OEMTESTER_VERSION + DIGHR_BOARD_VERSION, version); 
    }
  }
  m_calibration.Serialize (ar);
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeCal
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::SerializeCal(CArchive& ar)
{
  m_calibration.Serialize(ar);
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeCalTextIn
//---------------------------------------------------------------------------------------------------------------------
int StiDigHRBoard::SerializeCalTextIn(CStdioFile& inFile)
{
  StiTestHeadBoard::SerializeCalTextIn(inFile);
  return m_calibration.SerializeTextIn(inFile);
}

//---------------------------------------------------------------------------------------------------------------------
// SerializeCalTextOut
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::SerializeCalTextOut(CStdioFile& outFile)
{
  StiTestHeadBoard::SerializeCalTextOut(outFile);
  m_calibration.SerializeTextOut(outFile);
}

//---------------------------------------------------------------------------------------------------------------------
// GetCalibration
//---------------------------------------------------------------------------------------------------------------------
StiDigHRCalibration* StiDigHRBoard::GetCalibration(void)                              
{ 
  return &m_calibration;
}

//---------------------------------------------------------------------------------------------------------------------
// StiDigHRBoard
//---------------------------------------------------------------------------------------------------------------------
DigHRHardwareStatus* StiDigHRBoard::GetHs(void)
{ 
  return m_shadow.GetHs();
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowFrequency
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowFrequency(DSPHR_DDSTYPE dds, double frequency)
{
  m_shadow.SetFrequency(dds, frequency);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMode
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowMode(DSPHR_PCLOCKMODE mode)
{
  m_shadow.SetMode(mode);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowRunning
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowRunning(UINT pin, DSP_RUN_STATE running) 
{
  m_shadow.SetRunning(pin, running);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowPoints
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowPoints(UINT pin, unsigned int points)
{
  m_shadow.SetPoints(pin, points);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowOffset
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowOffset(UINT pin, float offset)
{
  m_shadow.SetOffset(pin, offset);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowClock
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowClock(UINT pin, DSPHR_CLOCKSELECT clock)
{
  m_shadow.SetClock(pin, clock);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowRange
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowRange(UINT pin, DIGHR_RANGETYPE range)
{
  m_shadow.SetRange(pin, range);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowFilter
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowFilter(UINT pin, DIGHR_FILTERTYPE filter)
{
  m_shadow.SetFilter(pin, filter);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowConnection
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowConnection(UINT pin, DIGHR_CONNECTIONTYPE connection)
{
  m_shadow.SetConnection(pin, connection);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowTrigger
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowTrigger(UINT pin, DSPHR_TRIGGERSRC trigger)
{
  m_shadow.SetTrigger(pin, trigger);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowMarker
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowMarker(UINT pin, DSPHR_MARKERTYPE marker)
{
  m_shadow.SetMarker(pin, marker);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowNominal
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowNominal(UINT pin, bool nominal)
{
  m_shadow.SetNominal(pin, nominal);
}

//---------------------------------------------------------------------------------------------------------------------
// ShadowStartTime
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ShadowStartTime(UINT pin, timeval start_time)
{
  m_shadow.SetStartTime(pin, start_time);
}

//---------------------------------------------------------------------------------------------------------------------
// GetChannelFrequency
//---------------------------------------------------------------------------------------------------------------------
double StiDigHRBoard::GetChannelFrequency(UINT pin)
{ 
  if (GetClock(pin) == DSPHR_CLOCK_A || GetClock(pin) == DSPHR_CLOCK_B)
    return m_shadow.GetHs()->frequency[GetClock(pin) == DSPHR_CLOCK_A ? DSPHR_DDS_A : DSPHR_DDS_B];
  return 0.0;
}

//---------------------------------------------------------------------------------------------------------------------
// GetPoints
//---------------------------------------------------------------------------------------------------------------------
unsigned int StiDigHRBoard::GetPoints(UINT pin)
{ 
    return m_shadow.GetHs()->channelStates[pin-1].points;
}

//---------------------------------------------------------------------------------------------------------------------
// GetClock
//---------------------------------------------------------------------------------------------------------------------
DSPHR_CLOCKSELECT StiDigHRBoard::GetClock(UINT pin)
{ 
    return m_shadow.GetHs()->channelStates[pin-1].clock;
}

//---------------------------------------------------------------------------------------------------------------------
// GetRange
//---------------------------------------------------------------------------------------------------------------------
DIGHR_RANGETYPE StiDigHRBoard::GetRange(UINT pin)
{ 
  return m_shadow.GetHs()->channelStates[pin-1].range;
}

//---------------------------------------------------------------------------------------------------------------------
// GetFilter
//---------------------------------------------------------------------------------------------------------------------
DIGHR_FILTERTYPE StiDigHRBoard::GetFilter(UINT pin)
{ 
  return m_shadow.GetHs()->channelStates[pin-1].filter;
}

//---------------------------------------------------------------------------------------------------------------------
// GetConnection
//---------------------------------------------------------------------------------------------------------------------
DIGHR_CONNECTIONTYPE StiDigHRBoard::GetConnection(UINT pin)
{ 
  return m_shadow.GetHs()->channelStates[pin-1].connection; 
}

//---------------------------------------------------------------------------------------------------------------------
// GetNominal
//---------------------------------------------------------------------------------------------------------------------
bool StiDigHRBoard::GetNominal(UINT pin)
{ 
  return m_shadow.GetHs()->channelStates[pin-1].nominal;
}

//---------------------------------------------------------------------------------------------------------------------
// GetStartTime
//---------------------------------------------------------------------------------------------------------------------
timeval StiDigHRBoard::GetStartTime(UINT pin)
{ 
  return m_shadow.GetHs()->channelStates[pin-1].start_time;
}

//---------------------------------------------------------------------------------------------------------------------
// AddWaveform
//---------------------------------------------------------------------------------------------------------------------
ULONG StiDigHRBoard::AddWaveform(UINT pin, const char *name, ULONG points)
{
  // local variables
  DigHrWaveform *waveforms;
  ULONG         address;
  short         index;

  // check for waveforms
  if (m_waveforms[pin-1])
  {
    // look for waveform
    for (index = 0 ; index < m_waveforms[pin-1] ; index++)
      if (!strcmp(m_waveform[pin-1][index].name, name))
        break;

    // check if found
    if (index < m_waveforms[pin-1])
    {
      // update info
      if (m_waveform[pin-1][index].points >= points)
      {
        address = m_waveform[pin-1][index].address;
        m_waveform[pin-1][index].points = points;
      }
      else 
      {
        address = m_waveform_next_address[pin-1];
        m_waveform_next_address[pin-1] += points;
        m_waveform[pin-1][index].address = address;
        m_waveform[pin-1][index].points = points;
      }
    }
    else
    {
      // add a new one
      m_waveforms[pin-1]++;
      waveforms = new DigHrWaveform[m_waveforms[pin-1]];
      memcpy((char *)waveforms, (char *)m_waveform[pin-1], sizeof(DigHrWaveform) * (m_waveforms[pin-1]-1));
      strcpy(waveforms[m_waveforms[pin-1]-1].name, name);
      waveforms[m_waveforms[pin-1]-1].points = points;
      address = m_waveform_next_address[pin-1];
      waveforms[m_waveforms[pin-1]-1].address = address;
      m_waveform_next_address[pin-1] += points;
      delete m_waveform[pin-1];
      m_waveform[pin-1] = waveforms;
    }
  }
  else
  {
    // add the first one
    m_waveform[pin-1] = new DigHrWaveform;
    strcpy(m_waveform[pin-1][0].name, name);
    m_waveform[pin-1][0].points = points;
    address = 0x0000;
    m_waveform[pin-1][0].address = address;
    m_waveforms[pin-1] = 1;
    m_waveform_next_address[pin-1] = points;
  }

  return address;
}

//---------------------------------------------------------------------------------------------------------------------
// ClearWaveforms
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::ClearWaveforms(UINT pin)
{
  if (m_waveforms[pin-1])
  {
    delete m_waveform[pin-1];
    m_waveform[pin-1] = NULL;
    m_waveforms[pin-1] = 0;
    m_waveform_next_address[pin-1] = 0x0000;
  }
}

//---------------------------------------------------------------------------------------------------------------------
// GetWaveform
//---------------------------------------------------------------------------------------------------------------------
short StiDigHRBoard::GetWaveform(UINT pin, const char* name)
{
  // local variables
  short i;

  // look for waveform
  for (i = 0 ; i < m_waveforms[pin-1] ; i++)
    if (!strcmp(m_waveform[pin-1][i].name, name))
      break;

  // return index (or -1 if not found)
  return i == m_waveforms[pin-1] ? -1 : i;
}

//---------------------------------------------------------------------------------------------------------------------
// SetTestState
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::SetTestState (UINT pin, DigHRChannelState* testState )
{
    m_shadow.SetTestState( pin,  testState );
}

//---------------------------------------------------------------------------------------------------------------------
// SetHardwareStatusAddress
//---------------------------------------------------------------------------------------------------------------------
void StiDigHRBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

//---------------------------------------------------------------------------------------------------------------------
// gettimeofday (Windows version)
//---------------------------------------------------------------------------------------------------------------------
#ifdef WIN32
int gettimeofday(struct timeval *tv, struct timezone *tz)
{
  FILETIME ft;
  unsigned __int64 tmpres = 0;
  static int tzflag;

  if (NULL != tv)
  {
    GetSystemTimeAsFileTime(&ft);

    tmpres |= ft.dwHighDateTime;
    tmpres <<= 32;
    tmpres |= ft.dwLowDateTime;

    tmpres -= 11644473600000000ULL;
    tmpres /= 10;
    tv->tv_sec = (long)(tmpres / 1000000UL);
    tv->tv_usec = (long)(tmpres % 1000000UL);
  }

  if (NULL != tz)
  {
    if (!tzflag)
    {
      _tzset();
      tzflag++;
    }
    tz->tz_minuteswest = _timezone / 60;
    tz->tz_dsttime = _daylight;
  }

  return 0;
}
#endif

