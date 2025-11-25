/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	SERDES GDT Instrument Class
//
//
/////////////////////////////////////////////////////////////////////////////////////////////////

#include "dev/UnisonDriver.h"

#include <sstream>

#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define PROP_CHECK_OFF		0
#define PROP_CHECK_ON		1

////////////////////////////////////////////////////////////////////////////////
//
uint32_t verboseLevel()
{
#if 0
    static char *tmp = getenv("VERBOSE");
    int verboseLevel = 0;
    if (tmp)
        verboseLevel = strtol(tmp, 0, 10);
    return verboseLevel;
#else
    return 0;
#endif
}

#define dname if (verboseLevel() >= 1) std::cout<<__FILE__ << ":" << __LINE__ <<":" <<__FUNCTION__  << " "

// The syntax generation macros were moved to UnisonGDTSupport.h

//extern UTL_WAVEFORM_MANAGER* serdesWaveformManager;
extern UTL_WAVEFORM_MANAGER* serdesWMPtr;
extern UTL_PROPERTY_MANAGER *serdesPM;     // Defined / initialized in serdes_driver.cpp

//-------------------------------------------------------------------------------------------------
// UTL_SERDES_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Creates the GDT properties. The enumerated lists are supposed to be loaded by the GDT infrastructure
// from the physical drivers that will be responsible for the XML files when such a file is selected.
// Registration of GDT properties requires an ID, name, type, units, editable flag and optional tool
// tip and property check flags.
//
//	Note that registering a GDT property here determines if it appears in the spreadsheet but the order is set by the GDT property enum
//
int UTL_SERDES_GDT_Instrument::Initialize ()
{

#if 0
	printf( "\n *****     Calling  UTL_SERDES_GDT_Instrument::Initialize ()\n" );
#endif


	//
	//	NOTE : below is the effective constructor used for UTL_GDT_PROPERTY. Note the last argument indicated whether to call CheckProperties or not. It is defaulted to not.
	//
	//	UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
	//
	// Create and register properties by specifying an ID, name, type,
	// units, editable flag and optional tool tip and property check flags.
	//
//TXRX %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //                                                                            name as defined
    //                property ID                                                 in xml file                   type                            units           editable        tool tip message                CheckProp flag
    //                --------------------------                                  -----------------------       ------------------------        --------        ----------      -------------------------       -----
    // Driver Block
	RegisterProperty (SERDES_GDT_PR_ACDC_COUP_RELEY_P_TXRX,		new UTL_GDT_PROPERTY ("TXRX_AcDcCoupRelP",		GDT_PROPERTY_TYPE_BOOLEAN,		NO_UNITS,		READ_ONLY,		"Coupling Relay P",				true                     ));
    RegisterProperty (SERDES_GDT_PR_ACDC_COUP_RELEY_N_TXRX,		new UTL_GDT_PROPERTY ("TXRX_AcDcCoupRelN",		GDT_PROPERTY_TYPE_BOOLEAN,		NO_UNITS,		READ_ONLY,		"Coupling Relay N",				true                     ));
	RegisterProperty (SERDES_GDT_PR_ACDC_COUP_STATUS_P_TXRX,	new UTL_GDT_PROPERTY ("TXRX_AcDcCoupStatusP",	GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"Coupling Status P",			true                     ));
    RegisterProperty (SERDES_GDT_PR_ACDC_COUP_STATUS_N_TXRX,	new UTL_GDT_PROPERTY ("TXRX_AcDcCoupStatusN",	GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"Coupling Status N",			true                     ));
    RegisterProperty (SERDES_GDT_PR_CONNECT_STATE_TXRX,      			new UTL_GDT_PROPERTY ("TXRX_ConnectState",					GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Connect State",							true			));
//TRIGGER
    RegisterProperty (SERDES_GDT_PR_TRIGGER_STATE_TXRX,			new UTL_GDT_PROPERTY ("TXRX_TriggerState",		GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"Trigger State",				true                     ));
    RegisterProperty (SERDES_GDT_PR_TRIGGER_SYNCREF_TXRX,		new UTL_GDT_PROPERTY ("TXRX_TriggerSyncref",	GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"SyncRef",						true                     ));
//SEQUENCE
	RegisterProperty (SERDES_GDT_PR_SEQ_NAME_TXRX,				new UTL_GDT_PROPERTY ("TXRX_SeqName",    		GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"Sequence Name",				true                     ));
    RegisterProperty (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,		new UTL_GDT_PROPERTY ("TXRX_SeqExecStatus",  	GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"Sequence Execution Status",	true                     ));
//PPMU
    RegisterProperty (SERDES_GDT_PR_VCOM_TXRX,	 				new UTL_GDT_PROPERTY ("TXRX_Vcom",    			GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vcom",							true                     ));
	RegisterProperty (SERDES_GDT_PR_PPMU_RELEY_P_TXRX,			new UTL_GDT_PROPERTY ("TXRX_RelPpmuP",    		GDT_PROPERTY_TYPE_BOOLEAN,		NO_UNITS,		READ_ONLY,		"Relay PPMU P",					true                     ));
    RegisterProperty (SERDES_GDT_PR_PPMU_RELEY_N_TXRX,			new UTL_GDT_PROPERTY ("TXRX_RelPpmuN",    		GDT_PROPERTY_TYPE_BOOLEAN,		NO_UNITS,		READ_ONLY,		"Relay PPMU N",					true                     ));
	RegisterProperty (SERDES_GDT_PR_PPMU_STATUS_TXRX,			new UTL_GDT_PROPERTY ("TXRX_PpmuStatus",		GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"PPMU Status",					true                     ));
    RegisterProperty (SERDES_GDT_PR_VCOM_STATUS_TXRX,			new UTL_GDT_PROPERTY ("TXRX_VcomStatus",		GDT_PROPERTY_TYPE_STRING,		NO_UNITS,		READ_ONLY,		"VCOM Status",					true                     ));
//ALARMS
    RegisterProperty (SERDES_GDT_PR_ALARM_OVER_VOLTAGE_TXRX,	new UTL_GDT_PROPERTY ("TXRX_OverVoltage",		GDT_PROPERTY_TYPE_BOOLEAN,		NO_UNITS,		READ_ONLY,		"Over Voltage",					true                     ));

//TX %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //                                                                            name as defined
    //                property ID                                                 in xml file                   type                            units           editable        tool tip message                CheckProp flag
    //                --------------------------                                  -----------------------       ------------------------        --------        ----------      -------------------------       -----
    // Driver Block
    RegisterProperty (SERDES_GDT_PR_DRIVER_TX,      		new UTL_GDT_PROPERTY ("TX_Driver",					GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Driver",						true			));
    RegisterProperty (SERDES_GDT_PR_COMMON_MODE_TX,   		new UTL_GDT_PROPERTY ("TX_CommonMode",    			GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Common Mode",                  true                     ));
    RegisterProperty (SERDES_GDT_PR_EMPHASIS_TX,	 		new UTL_GDT_PROPERTY ("TX_Emphasis",    			GDT_PROPERTY_TYPE_FLOAT,		NO_UNITS,		WRITEABLE,		"Emphasis",                     true                     ));
    RegisterProperty (SERDES_GDT_PR_POST_TAP1_TX,	 		new UTL_GDT_PROPERTY ("TX_PostTap1",    			GDT_PROPERTY_TYPE_FLOAT,		NO_UNITS,		WRITEABLE,		"PostTap1",                     true                     ));
    RegisterProperty (SERDES_GDT_PR_POST_TAP2_TX,	 		new UTL_GDT_PROPERTY ("TX_PostTap2",    			GDT_PROPERTY_TYPE_FLOAT,		NO_UNITS,		WRITEABLE,		"PostTap2",                     true                     ));

	RegisterProperty (SERDES_GDT_PR_VSWING_TX,	 			new UTL_GDT_PROPERTY ("TX_Vswing",    				GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vswing",						true                     ));
	RegisterProperty (SERDES_GDT_PR_VIH_TX,	 				new UTL_GDT_PROPERTY ("TX_Vih",    					GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vih",							true                     ));
    RegisterProperty (SERDES_GDT_PR_VIL_TX,	 				new UTL_GDT_PROPERTY ("TX_Vil",    					GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vil",							true                     ));
    RegisterProperty (SERDES_GDT_PR_VOB_TX,	 				new UTL_GDT_PROPERTY ("TX_Vob",    					GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vob",							true                     ));
    RegisterProperty (SERDES_GDT_PR_VCOM_TX,	 				new UTL_GDT_PROPERTY ("TX_Vcom",    					GDT_PROPERTY_TYPE_FLOAT,		"V",			READ_ONLY,		"Vcom",							true                     ));
//JITTER
	RegisterProperty (SERDES_GDT_PR_JITTER_MODE_TX,      	new UTL_GDT_PROPERTY ("TX_JitterMode",				GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Jitter Mode",					true			));
	RegisterProperty (SERDES_GDT_PR_DJ_ENABLE_TX,      	new UTL_GDT_PROPERTY ("TX_DJEnable",				GDT_PROPERTY_TYPE_BOOLEAN,			NO_UNITS,		WRITEABLE,		"DJ Enable",					true			));
	RegisterProperty (SERDES_GDT_PR_RJ_ENABLE_TX,      	new UTL_GDT_PROPERTY ("TX_RJEnable",				GDT_PROPERTY_TYPE_BOOLEAN,			NO_UNITS,		WRITEABLE,		"RJ Enable",					true			));
    RegisterProperty (SERDES_GDT_PR_WAVEFORM_TYPE_TX,      	new UTL_GDT_PROPERTY ("TX_JitterWaveformType",		GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Waveform Type",				true					));
    RegisterProperty (SERDES_GDT_PR_JITTER_AMPLITUDE_TX,	new UTL_GDT_PROPERTY ("TX_JitterAmplitude",			GDT_PROPERTY_TYPE_FLOAT,		NO_UNITS,		WRITEABLE,		"Jitter Amplitude",				true                     ));
    RegisterProperty (SERDES_GDT_PR_JITTER_FREQUENCY_TX,	new UTL_GDT_PROPERTY ("TX_JitterFrequency",			GDT_PROPERTY_TYPE_FLOAT,		"Hz",			WRITEABLE,		"Jitter Frequency",				true                     ));
    RegisterProperty (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX,	new UTL_GDT_PROPERTY ("TX_RandomJitterAmplitude",			GDT_PROPERTY_TYPE_FLOAT,		NO_UNITS,		WRITEABLE,		"Random Jitter Amplitude",				true                     ));

//SEQUENCE WAVEFORM  PANEL
	RegisterProperty (SERDES_GDT_PR_SEQWAVE_TX, 			new UTL_GDT_PROPERTY ("tableSeqWaveTx", 			GDT_PROPERTY_TYPE_TABLE,		NO_UNITS,		WRITEABLE,		"SeqWaveTx",					true                    ));
	RegisterProperty (SERDES_GDT_PR_SEQWAVE_TX_oldStyle, 			new UTL_GDT_PROPERTY ("tableSeqWaveTx_oldStyle", 			GDT_PROPERTY_TYPE_TABLE,		NO_UNITS,		WRITEABLE,		"SeqWaveTx",					true                    ));


//RX %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
    //                                                                            name as defined
    //                property ID                                                 in xml file                   type                            units           editable        tool tip message                CheckProp flag
    //                --------------------------                                  -----------------------       ------------------------        --------        ----------      -------------------------       -----
    // Driver Block
    RegisterProperty (SERDES_GDT_PR_LOAD_RX,      			new UTL_GDT_PROPERTY ("RX_Load",					GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Load",							true			));
    RegisterProperty (SERDES_GDT_PR_CMP_MODE_RX,      			new UTL_GDT_PROPERTY ("RX_CmpMode",					GDT_PROPERTY_TYPE_ENUM,			NO_UNITS,		WRITEABLE,		"Cmp Mode",							true			));
    RegisterProperty (SERDES_GDT_PR_EQUALIZATION_RX,      	new UTL_GDT_PROPERTY ("RX_Equalization",			GDT_PROPERTY_TYPE_FLOAT,		NO_UNITS,		WRITEABLE,		"Equalization",							true			));
    RegisterProperty (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX,      	new UTL_GDT_PROPERTY ("RX_Equalization_DCGain",			GDT_PROPERTY_TYPE_FLOAT,		NO_UNITS,		WRITEABLE,		"DCGain",							true			));
    RegisterProperty (SERDES_GDT_PR_VOD_RX,      			new UTL_GDT_PROPERTY ("RX_Vod",						GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vod",							true			));
    RegisterProperty (SERDES_GDT_PR_VREF_RX,      			new UTL_GDT_PROPERTY ("RX_Vref",					GDT_PROPERTY_TYPE_FLOAT,		"V",			WRITEABLE,		"Vref",							true			));
    RegisterProperty (SERDES_GDT_PR_FAILCOUNT_RX,  			new UTL_GDT_PROPERTY ("RX_FailCount",				GDT_PROPERTY_TYPE_UINT, 		NO_UNITS,		READ_ONLY,		"Fail Count",					false			));
//SEQUENCE WAVEFORM  PANEL
	RegisterProperty (SERDES_GDT_PR_SEQWAVE_RX, 			new UTL_GDT_PROPERTY ("tableSeqWaveRx", 			GDT_PROPERTY_TYPE_TABLE,		NO_UNITS,		WRITEABLE,		"SeqWaveRx",					true                    ));
	RegisterProperty (SERDES_GDT_PR_SEQWAVE_RX_oldStyle, 			new UTL_GDT_PROPERTY ("tableSeqWaveRx_oldStyle", 			GDT_PROPERTY_TYPE_TABLE,		NO_UNITS,		WRITEABLE,		"SeqWaveRx",					true                    ));
//EYEMEASURE  PANEL
	EyeMeasureRegisterProperties();

	InitializeSpecific();		//	defined by each physical driver GDT instrument

	return 0;
}

//////////////////////////////////////////////////////////////////////////////////
//
//	Following is not intended to be instantiated or used as this is a generic instrument and
//	GDT instruments are created from physical instruments. This is here as an example only.
//
//	Note : Call to GetHardwareType() should fail as generic drivers do not have hardware types.
//
void UTL_SERDES_GDT_Instrument::InitializeSpecific( void )
{
	InsertAllEnums();
}

void UTL_SERDES_GDT_Instrument::InsertAllEnums()
{
//TXRX
	//CONNECT_STATE
	LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     0,  "OFF",  CONNECT_OFF);
	LoadEnum (SERDES_GDT_PR_CONNECT_STATE_TXRX,     1,  "ON",  CONNECT_ON);

//TX only -----------------------------------------------------------

	//DRIVER
	LoadEnum (SERDES_GDT_PR_DRIVER_TX,     0,  "PATTERN",   SERDES_TX_DRIVER_PATTERN);
	LoadEnum (SERDES_GDT_PR_DRIVER_TX,     1,  "LOW",       SERDES_TX_DRIVER_LOW);
	LoadEnum (SERDES_GDT_PR_DRIVER_TX,     2,  "HIGH",      SERDES_TX_DRIVER_HIGH);
        LoadEnum (SERDES_GDT_PR_DRIVER_TX,     3,  "LOOPBACK",  SERDES_TX_DRIVER_LOOPBACK);

	//COMMON_MODE
	LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX,     0,  "OFF",  SERDES_TX_COMMON_MODE_OFF);
	LoadEnum (SERDES_GDT_PR_COMMON_MODE_TX,     1,  "ON",   SERDES_TX_COMMON_MODE_ON);

	//JITTER MODE
	LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     0,  "OFF",  		SERDES_TX_JT_MODE_OFF);
	LoadEnum (SERDES_GDT_PR_JITTER_MODE_TX,     1,  "PATTERN",		SERDES_TX_JT_MODE_PATTERN);

	//WAVEFORM TYPE
	LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     0,  "SINE_WAVE",  	SERDES_TX_JT_SINE_WAVE);
	LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     1,  "TRIANGLE_WAVE",	SERDES_TX_JT_TRIANGLE_WAVE);
	LoadEnum (SERDES_GDT_PR_WAVEFORM_TYPE_TX,     2,  "SQUARE_WAVE",	SERDES_TX_JT_SQUARE_WAVE);


//RX only -----------------------------------------------------------
	//LOAD
	LoadEnum (SERDES_GDT_PR_LOAD_RX,     0,  "OFF",  SERDES_RX_LOAD_OFF);
	LoadEnum (SERDES_GDT_PR_LOAD_RX,     1,  "VTT",  SERDES_RX_LOAD_VTT);

	//CMP_MODE
	LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     0,  "PATTERN",  SERDES_CMP_MODE_PATTERN);
	LoadEnum (SERDES_GDT_PR_CMP_MODE_RX,     1,  "OFF",  SERDES_CMP_MODE_OFF);
}

void UTL_SERDES_GDT_Instrument::CreateSequencesContainer(const PinM& pin,
                                                         const UTL_WAVEFORM_MANAGER* serdesWMPtr,
                                                         std::vector<UTL_SERDES_SEQUENCE*>& SequencesContainer)
{
    SequencesContainer.clear();
    
    StringS1D str_SeqNames = UTL::SERDES.GetSequenceNames(pin.GetName());
    int iSeqSize = str_SeqNames.GetSize();
    
    for(int seq=0 ; seq < iSeqSize; ++seq)
    {
        StringS SequenceNameS = str_SeqNames[seq];
        UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, SequenceNameS, false);
        
        if (sequence == NULL)
            continue;
        
        SequencesContainer.push_back(sequence);
    }
}

void UTL_SERDES_GDT_Instrument::CreateDatasetsAndWaveformsContainer(const PinM& pin,
                                                                    const UTL_WAVEFORM_MANAGER* serdesWMPtr,
                                                                    std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                                                    std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer,
                                                                    std::set<const char *>& SeqWaveformsContainer)

{
    AllDatasetsContainer.clear();
    AllWaveformsContainer.clear();
    
    StringS1D str_WaveformNames = UTL::SERDES.GetWaveformNames(pin);
    int iWaveformsSize = str_WaveformNames.GetSize();
    
    for(int waveid = 0 ; waveid < iWaveformsSize; ++waveid)
    {
        UTL_WAVEFORM* waveform = serdesWMPtr->FindWaveform((const char *)str_WaveformNames[waveid]);
        
        if(waveform == NULL)
            continue;

        if (SeqWaveformsContainer.find(waveform->GetName()) != SeqWaveformsContainer.end())
            continue;
        
        if (UTL_SERDES_DATASET *ds = dynamic_cast<UTL_SERDES_DATASET*>(waveform))
        {
            AllDatasetsContainer.push_back(ds);
        }
        else if(UTL_SERDES_WAVEFORM* wf =  dynamic_cast<UTL_SERDES_WAVEFORM*>(waveform))
        {
            AllWaveformsContainer.push_back(wf);
        }
    }
};

void UTL_SERDES_GDT_Instrument::CreateDatasetsAndWaveformsContainer_oldStyle(const PinM& pin,
                                                                    const UTL_WAVEFORM_MANAGER* serdesWMPtr,
                                                                    std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                                                    std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer)
{
    AllDatasetsContainer.clear();
    AllWaveformsContainer.clear();
    
    StringS1D str_WaveformNames = UTL::SERDES.GetWaveformNames(pin);
    int iWaveformsSize = str_WaveformNames.GetSize();
    
    for(int waveid = 0 ; waveid < iWaveformsSize; ++waveid)
    {
        UTL_WAVEFORM* waveform = serdesWMPtr->FindWaveform((const char *)str_WaveformNames[waveid]);
        
        if(waveform == NULL)
            continue;
        
        if (UTL_SERDES_DATASET *ds = dynamic_cast<UTL_SERDES_DATASET*>(waveform))
        {
            AllDatasetsContainer.push_back(ds);
        }
        else if(UTL_SERDES_WAVEFORM* wf =  dynamic_cast<UTL_SERDES_WAVEFORM*>(waveform))
        {
            AllWaveformsContainer.push_back(wf);
        }
    }
};

// Fill name and Segment instruction of dataset in the section of Sequence started from rowIndex row
void UTL_SERDES_GDT_Instrument::FillDatasetDataInSeqSection(const UTL_SERDES_DATASET* dataset,
                                                            EVD_GDTProperty* propx,
                                                            int pinIndex,
                                                            int& rowIndex,
                                                            int iNumColumns)
{
    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
    {
        std::string data = "" ;

        if(columnIndex == 3) //Type
        {
            data = "Dataset";
        }           
        else if(columnIndex == 4) //Name
        {
            data = dataset->GetName();
        }
        else if(columnIndex == 5) //Mode
        {
            data = (const char*)(dataset->GetMode());
        }
        else if(columnIndex == 6) //Num Symbols
        {
            int symbolLength = dataset->GetNumSymbols();
            std::stringstream data_stream;
            data_stream << symbolLength;
            data = data_stream.str();
        }
        else if(columnIndex == 7) //Built_in
        {
            data = (const char*)(dataset->GetBuiltInPattern());
        }
        else if(columnIndex == 8) //Instructions
        {
            data = (const char*)(dataset->GetSegmentInstruction());
        }
        
        SetCellData(propx, pinIndex, rowIndex, columnIndex, data.c_str());
    }
};

// Fill name and Segment instruction of dataset in the section of Sequence started from rowIndex row
void UTL_SERDES_GDT_Instrument::FillDatasetDataInSeqSection_oldStyle(const UTL_SERDES_DATASET* dataset,
                                                                     EVD_GDTProperty* propx,
                                                                     int pinIndex,
                                                                     int& rowIndex,
                                                                     int iNumColumns)
{
    //next row
    ++rowIndex;

    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
    {
        std::string data = "" ;

        if(columnIndex == 2) //name
        {
            data = dataset->GetName();
        }
        else if(columnIndex == 3) //Instructions
        {
            data = (const char*)dataset->GetSegmentInstruction();
        }

        SetCellData_oldStyle(propx, pinIndex, rowIndex, columnIndex, data.c_str());
    }
};

// Fills the name and instructions of  wavelet in the section of Sequence started from rowIndex row
void UTL_SERDES_GDT_Instrument::FillWaveletDataInSeqSection(UTL_SERDES_WAVELET* wavelet,
                                                            EVD_GDTProperty* propx,
                                                            int pinIndex,
                                                            int& rowIndex,
                                                            int iNumColumns)
{  
    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
    {
        std::string data = "";
        
        if(columnIndex == 3) 
        {
            data = "Wavelet";
        }
        else if(columnIndex == 4) //name
        {
            data = wavelet->GetWaveform()->GetName();
        }
        else if(columnIndex == 7) //Instructions
        {
            data = (const char*)(wavelet->GetInstructions());
        }
        
        SetCellData(propx, pinIndex, rowIndex, columnIndex, data.c_str());
    }
};

// Fills the name and instructions of  wavelet in the section of Sequence started from rowIndex row
void UTL_SERDES_GDT_Instrument::FillWaveletDataInSeqSection_oldStyle(UTL_SERDES_WAVELET* wavelet,
                                                            EVD_GDTProperty* propx,
                                                            int pinIndex,
                                                            int& rowIndex,
                                                            int iNumColumns)
{
    //next row
    ++rowIndex;
    
    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
    {
        std::string data = "";
        
        if(columnIndex == 2) //name
        {
            data = wavelet->GetWaveform()->GetName();
        }
        else if(columnIndex == 3) //Instructions
        {
            data = (const char*)(wavelet->GetInstructions());
        }
        
        SetCellData_oldStyle(propx, pinIndex, rowIndex, columnIndex, data.c_str());
    }
};

// Fill all datasets and wavelets of the sequence in the sequence section
void UTL_SERDES_GDT_Instrument::FillAllDatasetsAndWaveletsDataInSeqSection(const UTL_SERDES_SEQUENCE* sequence,
                                                                           const PinM& pin,
                                                                           EVD_GDTProperty* propx,
                                                                           int pinIndex,
                                                                           int& rowIndex,
                                                                           int iNumColumns,
                                                                           std::set<const char *>& SeqWaveformsContainer)
{
    int num_wavelets = sequence->GetWaveletCount ();
    
    for (int ii = 0; ii < num_wavelets; ++ii,++rowIndex) 
    {
        UTL_WAVELET* wavelet_ii = sequence->GetWavelet (ii);
        
        if (wavelet_ii == NULL)
            continue;
        
        UTL_WAVEFORM *genericWaveformPtr = wavelet_ii -> GetWaveform ();
        UTL_WAVEFORM_TYPE wfType = genericWaveformPtr -> GetType ();

        if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET) 
        {
            
            UTL_SERDES_DATASET_WAVELET* serdes_wavelet_ii = dynamic_cast<UTL_SERDES_DATASET_WAVELET*>(wavelet_ii);
            if (serdes_wavelet_ii != NULL) 
            {
                UTL_SERDES_DATASET *ds = serdes_wavelet_ii -> GetDataset ();
                if (ds->GetPins().Find(pin) != -1)
                {
                    // Only pin specific Dadasets
                    FillDatasetDataInSeqSection(ds, propx, pinIndex, rowIndex, iNumColumns);
                    // Keep track of Waveform already displayed
                    SeqWaveformsContainer.insert(genericWaveformPtr -> GetName());

                }
            }
        }
        else
        {
            UTL_SERDES_WAVELET* serdes_wavelet_ii = dynamic_cast<UTL_SERDES_WAVELET*>(wavelet_ii);
            if (serdes_wavelet_ii != NULL) 
            {
                if (serdes_wavelet_ii->GetWaveform()->GetPins().Find(pin) != -1)
                {
                    // Only pin specific wavelets
                    FillWaveletDataInSeqSection(serdes_wavelet_ii, propx, pinIndex, rowIndex, iNumColumns);
                    // Keep track of Waveform already displayed
                    SeqWaveformsContainer.insert(genericWaveformPtr -> GetName());
                }
            }
        }
    }
}

// Fill all datasets and wavelets of the sequence in the sequence section
void UTL_SERDES_GDT_Instrument::FillAllDatasetsAndWaveletsDataInSeqSection_oldStyle(const UTL_SERDES_SEQUENCE* sequence,
                                                                                    const PinM& pin,
                                                                                    EVD_GDTProperty* propx,
                                                                                    int pinIndex,
                                                                                    int& rowIndex,
                                                                                    int iNumColumns)
{
    int num_wavelets = sequence->GetWaveletCount ();
    
    for (int ii = 0; ii < num_wavelets; ++ii) 
    {
        UTL_WAVELET* wavelet_ii = sequence->GetWavelet (ii);
        
        if (wavelet_ii == NULL)
            continue;
        
        UTL_WAVEFORM *genericWaveformPtr = wavelet_ii -> GetWaveform ();
        UTL_WAVEFORM_TYPE wfType = genericWaveformPtr -> GetType ();
        
        if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET) 
        {
            
            UTL_SERDES_DATASET_WAVELET* serdes_wavelet_ii = dynamic_cast<UTL_SERDES_DATASET_WAVELET*>(wavelet_ii);
            if (serdes_wavelet_ii != NULL) 
            {
                UTL_SERDES_DATASET *ds = serdes_wavelet_ii -> GetDataset ();
                if (ds->GetPins().Find(pin) != -1)
                {
                    // Only pin specific Dadasets
                    FillDatasetDataInSeqSection_oldStyle(ds, propx, pinIndex, rowIndex, iNumColumns);
                }
            }
        }
        else
        {
            UTL_SERDES_WAVELET* serdes_wavelet_ii = dynamic_cast<UTL_SERDES_WAVELET*>(wavelet_ii);
            if (serdes_wavelet_ii != NULL) 
            {
                if (serdes_wavelet_ii->GetWaveform()->GetPins().Find(pin) != -1)
                {
                    // Only pin specific wavelets
                    FillWaveletDataInSeqSection_oldStyle(serdes_wavelet_ii, propx, pinIndex, rowIndex, iNumColumns);
                }
            }
        }
    }
}

// Fills MatchWordDef params in the section of Sequence started from rowIndex row
// Note: this function is called only for RX pins
void UTL_SERDES_GDT_Instrument::FillOneMatchWordDefDataInSeqSection(const UTL_SERDES_SEQUENCE::MatchWordDefs * MatchWordDef,
                                                                    EVD_GDTProperty* propx,
                                                                    int pinIndex,
                                                                    int& rowIndex,
                                                                    int iNumColumns)
{
    //next row
    ++rowIndex;

    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
    {
        std::string data = "";
        
        if(columnIndex == 2) //Key#
        {
            int index = MatchWordDef->MatchWordIndex;
            std::stringstream data_stream;
            data_stream << index;
            data = std::string("MATCH") + data_stream.str();
        }
        else if(columnIndex == 3) //Key Value
        {
            data = (const char*)MatchWordDef->MatchWord;
        }
        
        SetCellData_oldStyle(propx, pinIndex, rowIndex, columnIndex, data.c_str());
    }
};

void UTL_SERDES_GDT_Instrument::FillAllMatchWordDefsDataInSeqSection(const UTL_SERDES_SEQUENCE* sequence,
                                                                     const PinM& pin,
                                                                     EVD_GDTProperty* propx,
                                                                     int pinIndex,
                                                                     int& rowIndex,
                                                                     int iNumColumns)
{
    for (int i=0 ; i< 4; ++i)
    {
        UTL_SERDES_SEQUENCE::MatchWordDefs * df = sequence->FindMatchWordDef(pin, i + 1);
        if (df)
        {
            FillOneMatchWordDefDataInSeqSection(df , propx, pinIndex, rowIndex, iNumColumns);
        }
    }
}

// Fills Sequence Data, Dataset and Wavelet data connected with this sequence
void UTL_SERDES_GDT_Instrument::FillSequenceDataSection(const UTL_SERDES_SEQUENCE * sequence,
                                                        const PinM& pin,
                                                        bool RX,
                                                        EVD_GDTProperty* propx,
                                                        int pinIndex,
                                                        int& rowIndex,
                                                        int iNumColumns,
                                                        std::string* str_SeqHeader,
                                                        std::string* str_SeqSubHeader,
                                                        std::set<const char *>& SeqWaveformsContainer)
{
    if(RX)
        str_SeqHeader[0] = "RX Sequence";
    else
        str_SeqHeader[0] = "TX Sequence";
    
    if (rowIndex == 0) {
        //Yellow header of Sequence
        SetRowHeader(propx, pinIndex, rowIndex, iNumColumns, str_SeqHeader);
        ++rowIndex;

        SetRowHeader(propx, pinIndex, rowIndex, iNumColumns, str_SeqSubHeader);
        ++rowIndex;
    }

    //Print Sequence name, Disparity, Symbol Length
    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
    {
        std::string data = "";
        
        if( columnIndex == 0 ) //name
        {
            data = sequence->GetName();

        }
        else if(columnIndex == 1) //Symbol Length
        {
            int symbolLength = sequence -> GetSymbolLength ();     

            std::stringstream data_stream;
            data_stream << symbolLength;
            data = data_stream.str();
        }
        else if(columnIndex == 2) //Disparity
        {
            SERDES_DISPARITY disparity = sequence -> GetDisparity ();
            switch(disparity)
            {
                case SERDES_DISPARITY_NONE: //			disabled
                    data = "NONE";
                    break;
                case SERDES_DISPARITY_8B10B://			 standard 8bit/10bit encoding
                    data = "8B10B";
                    break;
                default:
                    data = "????";
                    break;
            }
        }
        SetCellData_oldStyle(propx, pinIndex, rowIndex, columnIndex, data.c_str());
        SetCellColor(propx, pinIndex, rowIndex, columnIndex, -1);

    }
    ++rowIndex;

    FillAllDatasetsAndWaveletsDataInSeqSection(sequence, pin, propx, pinIndex, rowIndex, iNumColumns, SeqWaveformsContainer);

};

// Fills Sequence Data, Dataset and Wavelet data connected with this sequence
void UTL_SERDES_GDT_Instrument::FillSequenceDataSection_oldStyle(const UTL_SERDES_SEQUENCE * sequence,
                                                                 const PinM& pin,
                                                                 bool RX,
                                                                 EVD_GDTProperty* propx,
                                                                 int pinIndex,
                                                                 int& rowIndex,
                                                                 int iNumColumns,
                                                                 std::string* str_SeqHeader,
                                                                 std::string* str_WaveletHeader,
                                                                 std::string* str_MatchKeysHeader)
{
    if(RX) //Only RX pins have "Sync Key" field  (SPR 154016)
        str_SeqHeader[4] = "Sync Key";

    //Yellow header of Sequence
    SetRowHeader_oldStyle(propx, pinIndex, rowIndex, iNumColumns, str_SeqHeader);

    ++rowIndex;

    //Print Sequence name, Disparity, Symbol Length and ("Sync Key" only for RX pins)
    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
    {
        std::string data = "";
        
        if( columnIndex == 0 ) //name
        {
            data = sequence->GetName();

        }
        else if(columnIndex == 2) //Disparity
        {
            SERDES_DISPARITY disparity = sequence -> GetDisparity ();
            switch(disparity)
            {
                case SERDES_DISPARITY_NONE: //			disabled
                    data = "NONE";
                    break;
                case SERDES_DISPARITY_8B10B://			 standard 8bit/10bit encoding
                    data = "8B10B";
                    break;
                default:
                    data = "????";
                    break;
            }
        }
        else if(columnIndex == 3) //Symbol Length
        {
            int symbolLength = sequence -> GetSymbolLength ();     

            std::stringstream data_stream;
            data_stream << symbolLength;
            data = data_stream.str();
        }
        else if( RX && (columnIndex == 4) ) //update "Sync Key" field only for RX pins  (SPR 154016)
        {
            UTL_SERDES_SEQUENCE::SyncWordDefs * df  = sequence->FindSyncWordDef(pin);
            StringS SyncKey = " ";
            if(df != NULL)
                SyncKey = df->SyncWord;     

            std::stringstream data_stream;
            data_stream << SyncKey;
            data = data_stream.str();
        }

        SetCellData_oldStyle(propx, pinIndex, rowIndex, columnIndex, data.c_str());
    }

    //Print WaveletHeader header
    //Gray color
    SetRowSubHeader(propx, pinIndex, rowIndex, iNumColumns, str_WaveletHeader);

    FillAllDatasetsAndWaveletsDataInSeqSection_oldStyle(sequence, pin, propx, pinIndex, rowIndex, iNumColumns);

    //White color footer
    SetRowFooter(propx, pinIndex, rowIndex, iNumColumns);

    if(RX) // only RX has Match keys
    {
        SetRowSubHeader(propx, pinIndex, rowIndex, iNumColumns, str_MatchKeysHeader);
        FillAllMatchWordDefsDataInSeqSection(sequence, pin, propx, pinIndex, rowIndex, iNumColumns);
        //White color footer
        SetRowFooter(propx, pinIndex, rowIndex, iNumColumns);
    }
};

void UTL_SERDES_GDT_Instrument::FillDatasetDataWithHeader(const std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                                          EVD_GDTProperty* propx,
                                                          int pinIndex,
                                                          int& rowIndex,
                                                          int iNumColumns,
                                                          std::string *str_DatasetHeader)
{
    SetRowHeader(propx, pinIndex, rowIndex, iNumColumns, str_DatasetHeader);
    ++rowIndex;

    for (size_t i =0 ; i< AllDatasetsContainer.size(); ++i,++rowIndex)
    {
        for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
        {
            std::string data = "" ;
            
            if(columnIndex == 0) //Name
            {
                data = AllDatasetsContainer[i]->GetName();
            }
            else if(columnIndex == 1) //Mode
            {
                data = (const char*)(AllDatasetsContainer[i]->GetMode());
            }
            else if(columnIndex == 2) //Num Symbols
            {
                int symbolLength = AllDatasetsContainer[i]->GetNumSymbols();
                std::stringstream data_stream;
                data_stream << symbolLength;
                data = data_stream.str();
            }
            else if(columnIndex == 3) //Built in
            {
                data = (const char*)(AllDatasetsContainer[i]->GetBuiltInPattern());
            }
            else if(columnIndex == 4) //Instructions
            {
                data = (const char*)(AllDatasetsContainer[i]->GetSegmentInstruction());
            }
            
            SetCellData(propx, pinIndex, rowIndex, columnIndex, data.c_str());
        }
    }
}

void UTL_SERDES_GDT_Instrument::FillDatasetDataWithHeader_oldStyle(const std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                                                   EVD_GDTProperty* propx,
                                                                   int pinIndex,
                                                                   int& rowIndex,
                                                                   int iNumColumns,
                                                                   std::string *str_DatasetHeader)
{
    SetRowHeader_oldStyle(propx, pinIndex, rowIndex, iNumColumns, str_DatasetHeader);

    for (size_t i =0 ; i< AllDatasetsContainer.size(); ++i)
    {
        ++rowIndex;
        for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
        {
            std::string data = "" ;
            
            if(columnIndex == 0) //Name
            {
                data = AllDatasetsContainer[i]->GetName();
            }
            else if(columnIndex == 2) //Mode
            {
                data = (const char*)(AllDatasetsContainer[i]->GetMode());
            }
            else if(columnIndex == 3) //Instructions
            {
                data = (const char*)(AllDatasetsContainer[i]->GetSegmentInstruction());
            }
            else if(columnIndex == 4) //Num Symbols
            {
                int symbolLength = AllDatasetsContainer[i]->GetNumSymbols();
                std::stringstream data_stream;
                data_stream << symbolLength;
                data = data_stream.str();
            }
            else if(columnIndex == 5) //Location
            {
                data = (const char*)(AllDatasetsContainer[i]->GetLocation());
            }
            else if(columnIndex == 6) //Built in
            {
                data = (const char*)(AllDatasetsContainer[i]->GetBuiltInPattern());
            }
            
            SetCellData_oldStyle(propx, pinIndex, rowIndex, columnIndex, data.c_str());
        }
    }
    //White color footer
    SetRowFooter(propx, pinIndex, rowIndex, iNumColumns);
}

void UTL_SERDES_GDT_Instrument::FillWaveformDataWithHeader(const std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer,
                                                           EVD_GDTProperty* propx,
                                                           int pinIndex,
                                                           int& rowIndex,
                                                           int iNumColumns,
                                                           std::string* str_WaveformHeader)
{
    SetRowHeader(propx, pinIndex, rowIndex, iNumColumns, str_WaveformHeader);
    ++rowIndex;

    for (size_t i = 0; i< AllWaveformsContainer.size(); ++i,++rowIndex)
    {
        for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
        {
            std::string data = "" ;
            
            if(columnIndex == 0) //Name
            {
                data = AllWaveformsContainer[i]->GetName();
            }
            else if(columnIndex == 1) //Mode
            {
                data = "";
            }
            else if(columnIndex == 2) //Num Symbols
            {
                int symbolLength = AllWaveformsContainer[i]->GetNumSymbols();
                std::stringstream data_stream;
                data_stream << symbolLength;
                data = data_stream.str();
            }
            else if(columnIndex == 3) //Built in
            {
                data = "";
            }
            else if(columnIndex == 4) //Instructions
            {
                data = "";
            }
            
            SetCellData(propx, pinIndex, rowIndex, columnIndex, data.c_str());
        }
    }
};

void UTL_SERDES_GDT_Instrument::FillWaveformDataWithHeader_oldStyle(const std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer,
                                                                    EVD_GDTProperty* propx,
                                                                    int pinIndex,
                                                                    int& rowIndex,
                                                                    int iNumColumns,
                                                                    std::string* str_WaveformHeader)
{
    SetRowHeader_oldStyle(propx, pinIndex, rowIndex, iNumColumns, str_WaveformHeader);

    for (size_t i = 0; i< AllWaveformsContainer.size(); ++i)
    {
        ++rowIndex;
        for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex)
        {
            std::string data = "" ;
            
            if(columnIndex == 0) //Name
            {
                data = AllWaveformsContainer[i]->GetName();
            }
            else if(columnIndex == 2) //Mode
            {
                data = "";
            }
            else if(columnIndex == 3) //Instructions
            {
                data = "";
            }
            else if(columnIndex == 4) //Num Symbols
            {
                int symbolLength = AllWaveformsContainer[i]->GetNumSymbols();
                std::stringstream data_stream;
                data_stream << symbolLength;
                data = data_stream.str();
            }
            else if(columnIndex == 5) //Location
            {
                data = "DRAM";
            }
            else if(columnIndex == 6) //Built in
            {
                data = "";
            }
            
            SetCellData_oldStyle(propx, pinIndex, rowIndex, columnIndex, data.c_str());
        }
    }
    //White color
    SetRowFooter(propx, pinIndex, rowIndex, iNumColumns);
};

// Fills data in (rowIndex, columnIndex) cell of propx
void UTL_SERDES_GDT_Instrument::SetCellData(EVD_GDTProperty* propx, int pinIndex,
                                            int rowIndex, int columnIndex, const char *data)
{
    propx->change_property_tableall(pinIndex, data, 0/*attribute[rowIndex]*/, rowIndex, columnIndex);
    // blue color
    EVD_GDTPropertyData* p_PData = propx->get_property_data (pinIndex);
    GdtTableCell* pCell = p_PData->GetCell(rowIndex, columnIndex);
    pCell->SetReadOnly(false);
    pCell->SetHeader(true);
    pCell->SetBackground(0);
};

// Fills data in (rowIndex, columnIndex) cell of propx
void UTL_SERDES_GDT_Instrument::SetCellData_oldStyle(EVD_GDTProperty* propx, int pinIndex,
                                            int rowIndex, int columnIndex, const char *data)
{
    propx->change_property_tableall(pinIndex, data, 0/*attribute[rowIndex]*/, rowIndex, columnIndex);
    // blue color
    EVD_GDTPropertyData* p_PData = propx->get_property_data (pinIndex);
    GdtTableCell* pCell = p_PData->GetCell(rowIndex, columnIndex);
    pCell->SetReadOnly(false);
    pCell->SetHeader(true);
    pCell->SetBackground(6);
};

// Sets cell with "color" color
void UTL_SERDES_GDT_Instrument::SetCellColor(EVD_GDTProperty* propx, int pinIndex,
                                            int rowIndex, int columnIndex, int color)
{
    EVD_GDTPropertyData* p_PData = propx->get_property_data (pinIndex);
    GdtTableCell* pCell = p_PData->GetCell(rowIndex, columnIndex);
    pCell->SetReadOnly(false);
    pCell->SetBackground(color);
};


// Fills str_Header in rowIndex row and paint with "color" color
void UTL_SERDES_GDT_Instrument::SetRowTitleColor(EVD_GDTProperty* propx,
                                                 int pinIndex,
                                                 int rowIndex,
                                                 int iNumColumns,
                                                 std::string *str_Header,
                                                 int color,
                                                 bool SubHeader)
{
    for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex) //set Waveforms Header names
    {
        propx->change_property_tableall(pinIndex, str_Header ? str_Header[columnIndex].c_str() : "" , SubHeader ? GDT_TCELL_READONLY : 0/*attribute[rowIndex]*/, rowIndex, columnIndex);
        
        EVD_GDTPropertyData* p_PData = propx->get_property_data (pinIndex);
        GdtTableCell* pCell = p_PData->GetCell(rowIndex, columnIndex);
        // If SubHeader  == true that means Gray( default) color and no header
        if (!SubHeader)
        {
            pCell->SetReadOnly(false);
            pCell->SetHeader(true);
            pCell->SetBackground(color);
        }
    }
}
// Fills Header in yellow color
void UTL_SERDES_GDT_Instrument::SetRowHeader(EVD_GDTProperty* propx,
                                             int pinIndex,
                                             int &rowIndex,
                                             int iNumColumns,
                                             std::string *str_Header)
{
    SetRowTitleColor(propx, pinIndex, rowIndex, iNumColumns, str_Header, 2 /* Yellow */);
};

// Fills Header in yellow color
void UTL_SERDES_GDT_Instrument::SetRowHeader_oldStyle(EVD_GDTProperty* propx,
                                                      int pinIndex,
                                                      int &rowIndex,
                                                      int iNumColumns,
                                                      std::string *str_Header)
{
    if(rowIndex)
        ++rowIndex; //next row
    SetRowTitleColor(propx, pinIndex, rowIndex, iNumColumns, str_Header, 2 /* Yellow */);
};

// Fills footer with white color
void UTL_SERDES_GDT_Instrument::SetRowFooter(EVD_GDTProperty* propx,
                                             int pinIndex,
                                             int &rowIndex,
                                             int iNumColumns)
{
    ++rowIndex; //next row
    SetRowTitleColor(propx, pinIndex, rowIndex, iNumColumns, NULL, 0 /* White */);
};

// Gray colored Sub header
void UTL_SERDES_GDT_Instrument::SetRowSubHeader(EVD_GDTProperty* propx,
                                                int pinIndex,
                                                int &rowIndex,
                                                int iNumColumns,
                                                std::string *str_Header)
{
    ++rowIndex; //next row
    // Gray color, no header
    SetRowTitleColor(propx, pinIndex, rowIndex, iNumColumns, str_Header, -1, true);
};

void UTL_SERDES_GDT_Instrument::ZapAllRows(EVD_GDTProperty* propx, int pinIndex, int iNumColumns)
{
    int rnun = propx->num_property_table_rows(pinIndex);

    for (int rn = 0; rn < rnun; ++rn)
    {
        for (int columnIndex = 0; columnIndex < iNumColumns; ++columnIndex) //set Sequence Header names
        {
            propx->change_property_tableall(pinIndex, "", 0/*attribute[rowIndex]*/, rn, columnIndex);
            
            EVD_GDTPropertyData* p_PData = propx->get_property_data (pinIndex);
            GdtTableCell* pCell = p_PData->GetCell(rn, columnIndex);
            pCell->Zap();
            pCell->SetReadOnly(true);
        }
    }
};

//////////////////////////////////////////////////////////////////////////////////
//
// Pass the instrument state to the GDT properties.
// The PinML that the GDT passes is created at run time out of the
// channels it is interested in. They are typically stored in the first
// active site, but we do not want to impose such a limitation.
// There is a serserdesce that can create such a PinML out of an
// array of tester resources. The pin and data iterators used by the
// driver infrastructure know how to handle such PinMLs.
// All pin-based instrument Get APIs return M1D types and the GDT
// property Set APIs should accept PinML and M1D types or single-site
// types along with a pin index and a site. The latter can be used also
// for non-pin-based instruments.
// Note that such a call will be made for each hardware type of the pins of
// interest. This is because each hardware type may imply a different set of
// properties to get. The GDT infrastructure must provide a way for this code
// to find out if a given property is applicable to the hardware type and its
// XML respectively and only then the corresponding instrument APIs should be
// called.
//
void UTL_SERDES_GDT_Instrument::GetProperties (const PinML& pins)
{
    dname << pins.GetName() << std::endl;
    int npins = pins.GetNumPins();

    int i_ResInst;

	//BoolM1D Coupling(npins);
	//BoolM1D VComActive(npins);
	//BoolM1D PpmuActive(npins);
	//StringM1D SequenceExecuted(npins);
	BoolM1D Coupling;
	BoolM1D VComActive;
	BoolM1D PpmuActive;
	StringM1D SequenceExecuted;
	SerdesStatusM1D SerdesStatus;
	SerdesStatusM1D SimSerdesStatus (pins.GetNumPins(), SERDES_STATUS_IDLE);
	UTL_SERDES_PIN_STATUS_STRUCT p_pinStatus(pins, Coupling, VComActive, PpmuActive, SequenceExecuted);
	if (serdesPM != NULL)
		serdesPM->ReadProperty(UTL_SERDES_PR_RD_PIN_STATUS, pins, p_pinStatus);

        VIConnectPathM1D viConnectPath  (pins.GetNumPins());
        if (PropertyExists(SERDES_GDT_PR_PPMU_RELEY_P_TXRX)) {
            UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
            if (VIPropMan != NULL)
                    VIPropMan->GetProperty(VI_PR_CONNECT_PATH,  pins,  viConnectPath);
        }

	TiePins(pins);

	//CONNECT_STATE_TXRX
    if (PropertyExists (		SERDES_GDT_PR_CONNECT_STATE_TXRX))
		SetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX, pins, UTL::SERDES.GetConnectState(pins, SERDES_DCL_TO_DUT));

	//DRIVER_TX
    if (PropertyExists (		SERDES_GDT_PR_DRIVER_TX))
		SetPropertyValueIntM1D (SERDES_GDT_PR_DRIVER_TX, pins, UTL::SERDES.GetDriveMode(pins));
	//COMMON_MODE_TX
    if (PropertyExists (		SERDES_GDT_PR_COMMON_MODE_TX))
		SetPropertyValueIntM1D (SERDES_GDT_PR_COMMON_MODE_TX, pins, UTL::SERDES.GetCommonMode(pins));
	//EMPHASIS_TX
    if (PropertyExists (			SERDES_GDT_PR_EMPHASIS_TX))
	{
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_EMPHASIS_TX, pins, UTL::SERDES.GetEmphasis (pins));
		bEmphasisNew = false;

	}
	//POST_TAP1_TX
    if (PropertyExists (			SERDES_GDT_PR_POST_TAP1_TX))
	{
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_POST_TAP1_TX, pins, UTL::SERDES.GetEmphasis (pins, SERDES_EMPHASIS_POST_TAP1));
		bEmphasisNew = false;

	}
	//POST_TAP2_TX
    if (PropertyExists (			SERDES_GDT_PR_POST_TAP2_TX))
	{
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_POST_TAP2_TX, pins, UTL::SERDES.GetEmphasis (pins, SERDES_EMPHASIS_POST_TAP2));
		bEmphasisNew = false;

	}
	//VSWING_TX
    if (PropertyExists (			SERDES_GDT_PR_VSWING_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VSWING_TX, pins, UTL::SERDES.GetVswing (pins));
	//VIH_TX
    if (PropertyExists (			SERDES_GDT_PR_VIH_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VIH_TX, pins, UTL::SERDES.GetVih (pins));
	//VIL_TX
    if (PropertyExists (			SERDES_GDT_PR_VIL_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VIL_TX, pins, UTL::SERDES.GetVil (pins));
	//VOB_TX
    if (PropertyExists (			SERDES_GDT_PR_VOB_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VOB_TX, pins, UTL::SERDES.GetVob (pins));
	//VCOM_TX
    if (PropertyExists (			SERDES_GDT_PR_VCOM_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VCOM_TX, pins, UTL::SERDES.GetVcom (pins));
//JITTER
	//JITTER_MODE_TX
	if (PropertyExists (		SERDES_GDT_PR_JITTER_MODE_TX))
		SetPropertyValueIntM1D (SERDES_GDT_PR_JITTER_MODE_TX, pins, UTL::SERDES.GetJitterMode(pins));

	StringM1D jitterControl;
        SerdesJitterModeM1D jitterMode;
	//JITTER_DJ_ENABLE_TX
	if (PropertyExists (		SERDES_GDT_PR_DJ_ENABLE_TX))
        {
                jitterMode = UTL::SERDES.GetJitterMode(pins, jitterControl);
        }
	//JITTER_RJ_ENABLE_TX
	if (PropertyExists (		SERDES_GDT_PR_RJ_ENABLE_TX))
        {
                jitterMode = UTL::SERDES.GetJitterMode(pins, jitterControl);
        }

	//WAVEFORM_TYPE_TX
    if (PropertyExists (		SERDES_GDT_PR_WAVEFORM_TYPE_TX))
		SetPropertyValueIntM1D (SERDES_GDT_PR_WAVEFORM_TYPE_TX, pins, UTL::SERDES.GetJitterWaveform(pins));
	//JITTER_AMPLITUDE_TX
    if (PropertyExists (			SERDES_GDT_PR_JITTER_AMPLITUDE_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_JITTER_AMPLITUDE_TX, pins, UTL::SERDES.GetJitterAmplitude (pins));
	//JITTER_FREQUENCY_TX
    if (PropertyExists (			SERDES_GDT_PR_JITTER_FREQUENCY_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_JITTER_FREQUENCY_TX, pins, UTL::SERDES.GetJitterFrequency (pins));
	//RANDOM_JITTER_AMPLITUDE_TX
    if (PropertyExists (			SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX, pins, UTL::SERDES.GetRandomJitterAmplitude (pins));
//TRIGGER
	//TRIGGER_STATE_TX
    ConnectStateM1D trigger_connect_state;
	if (PropertyExists (			SERDES_GDT_PR_TRIGGER_STATE_TXRX))
		trigger_connect_state = UTL::SERDES.GetTriggerConnectState (pins);
	//TRIGGER_SYNCREF_TX
	StringS1D trigger_syncref;
	if (PropertyExists (			SERDES_GDT_PR_TRIGGER_SYNCREF_TXRX))
		trigger_syncref = UTL::SERDES.GetTriggerSyncRef (pins);
//SEQUENCE
	//SEQ_NAME_TX
    if (PropertyExists (			SERDES_GDT_PR_SEQ_NAME_TXRX))
		;
	//SEQ_EXEC_STATUS_TX
    if (PropertyExists (			SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX))
		SerdesStatus = UTL::SERDES.ReadStatus( pins , SimSerdesStatus );
//PPMU
	//VCOM_TX
	if (PropertyExists (			SERDES_GDT_PR_VCOM_TXRX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VCOM_TXRX, pins, UTL::SERDES.GetVcom (pins));
//ALARMS
	//ALARM_OVER_VOLTAGE_TX
	SerdesAlarmsM1D over_voltage;
    if (PropertyExists (			SERDES_GDT_PR_ALARM_OVER_VOLTAGE_TXRX))
		over_voltage = UTL::SERDES.ReadAlarms (pins);

//RX %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//EYEMEASURE

	if (PropertyExists (SERDES_GDT_PR_EYEMEASURE_RESULT_RX))
	{ // Check only one eye measure property. If it exists other eye measure properties should exist.
		EyeMeasureSetProperties(pins);
	}
	
//LOAD_RX
	if (PropertyExists (			SERDES_GDT_PR_LOAD_RX))
		SetPropertyValueIntM1D (SERDES_GDT_PR_LOAD_RX, pins, UTL::SERDES.GetLoadMode(pins));
//CMP_MODE_RX
	if (PropertyExists (			SERDES_GDT_PR_CMP_MODE_RX))
		SetPropertyValueIntM1D (SERDES_GDT_PR_CMP_MODE_RX, pins, UTL::SERDES.GetCompareMode(pins));
//EQUALIZATION_RX
	if (PropertyExists (			SERDES_GDT_PR_EQUALIZATION_RX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_EQUALIZATION_RX, pins, UTL::SERDES.GetEqualization (pins));
//EQUALIZATION_DCGAIN_RX
	if (PropertyExists (			SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX))
        {
		FloatM1D DCGainValue(pins.GetNumPins(), 0);
		UTL::SERDES.GetEqualization(pins, DCGainValue);
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX, pins, DCGainValue);
        }
//VOD_RX
	if (PropertyExists (			SERDES_GDT_PR_VOD_RX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VOD_RX, pins, UTL::SERDES.GetVod (pins));
//VREF_RX
	if (PropertyExists (			SERDES_GDT_PR_VREF_RX))
		SetPropertyValueFloatM1D (	SERDES_GDT_PR_VREF_RX, pins, UTL::SERDES.GetVref (pins));
//FAILCOUNT_RX
	if (PropertyExists (			SERDES_GDT_PR_FAILCOUNT_RX))
	{
		UnsignedM1D FailCountValue(pins.GetNumPins(), 0);
		UTL::SERDES.ReadCounter(pins, SERDES_FAIL_COUNTER, FailCountValue, UTL_VOID);
		SetPropertyValueUnsignedM1D (SERDES_GDT_PR_FAILCOUNT_RX, pins, FailCountValue);
	}

//STRINGS-----------------------------------------
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		for (int pIdx = 0; pIdx < npins; pIdx++)
		{
			if (PropertyExists(SERDES_GDT_PR_TRIGGER_STATE_TXRX))
			{
				switch (trigger_connect_state[pIdx][*siter])
				{
                    case CONNECT_OFF:	SetPropertyValueStringS (SERDES_GDT_PR_TRIGGER_STATE_TXRX,     pIdx, *siter, "OFF" ); break;
                    case CONNECT_ON:	SetPropertyValueStringS (SERDES_GDT_PR_TRIGGER_STATE_TXRX,     pIdx, *siter, "ON" ); break;
				}
			}
			if (PropertyExists(SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX))
			{
				switch (SerdesStatus[pIdx][*siter])
				{
					case SERDES_STATUS_NO_ERROR:                 SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "No error detected" ); break;
					case SERDES_STATUS_SIGNAL_DETECT:            SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "No signal detected" ); break;
					case SERDES_STATUS_CLOCK_DATA_RECOVERY:      SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "CDR failed" ); break;
					case SERDES_STATUS_SYNC_KEY_TIMEOUT:         SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Sync Key not found" ); break;
					case SERDES_STATUS_MATCH_KEY_TIMEOUT:        SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "One or more Match Key failed" ); break;
					case SERDES_STATUS_ACQUISITION_UNDERFLOW:    SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Acquisition underflow detected" ); break;
					case SERDES_STATUS_ACQUIRE_COUNT:            SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Actual acquire count less than expected" ); break;
					case SERDES_STATUS_ALARM:                    SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Over-voltage or Power fault detected" ); break;
					case SERDES_STATUS_MEMORY_INTERFACE:         SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Memory interface error detected" ); break;
					case SERDES_STATUS_TRACKING:                 SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Tracking error detected" ); break;
					case SERDES_STATUS_PERIOD_LOCK:              SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Period/Frequency setup lock failed" ); break;
					case SERDES_STATUS_COMPARE_FAILURES:         SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Compare failures detected" ); break;
					case SERDES_STATUS_COMPARE_OVERFLOW:         SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Compare overflow detected" ); break;
					case SERDES_STATUS_IDLE:                     SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Sequencer is Idle" ); break;
					case SERDES_STATUS_RUNNING:                  SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Sequencer is Running" ); break;
					case SERDES_STATUS_INFINITE_REPEAT:          SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Sequencer is in Infinite Repeat" ); break;
					case SERDES_STATUS_USER_KEEP_ALIVE:          SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Sequencer is in User Keep Alive" ); break;
					case SERDES_STATUS_HOME_KEEP_ALIVE:          SetPropertyValueStringS (SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,     pIdx, *siter, "Sequencer is in Home Keep Alive" ); break;
				}
			}
			if (PropertyExists(SERDES_GDT_PR_TRIGGER_SYNCREF_TXRX))
			{
				//trigger_syncref[pIdx] = "ASDFG";
				SetPropertyValueStringS (SERDES_GDT_PR_TRIGGER_SYNCREF_TXRX,     pIdx, *siter, trigger_syncref[pIdx] );
			}
			if (PropertyExists(SERDES_GDT_PR_DJ_ENABLE_TX))
			{
                                if (jitterControl[pIdx][*siter].RFind("DJ") < 0)
                                    SetPropertyValueBoolS (SERDES_GDT_PR_DJ_ENABLE_TX,     pIdx, *siter, false );
                                else
                                    SetPropertyValueBoolS (SERDES_GDT_PR_DJ_ENABLE_TX,     pIdx, *siter, true );   

                                if (jitterMode[pIdx][*siter]==SERDES_JT_MODE_ON)
                                    SetEditableStateOfProperty("SERDES_GDT_PR_DJ_ENABLE_TX", WRITEABLE); 
                                else
                                    SetEditableStateOfProperty("SERDES_GDT_PR_DJ_ENABLE_TX", READ_ONLY);      
			}
			if (PropertyExists(SERDES_GDT_PR_RJ_ENABLE_TX))
			{
                                if (jitterControl[pIdx][*siter].RFind("RJ") < 0)
                                    SetPropertyValueBoolS (SERDES_GDT_PR_RJ_ENABLE_TX,     pIdx, *siter, false );
                                else
                                    SetPropertyValueBoolS (SERDES_GDT_PR_RJ_ENABLE_TX,     pIdx, *siter, true );  

                                if (jitterMode[pIdx][*siter]==SERDES_JT_MODE_ON)
                                    SetEditableStateOfProperty("SERDES_GDT_PR_DJ_ENABLE_RX", WRITEABLE); 
                                else
                                    SetEditableStateOfProperty("SERDES_GDT_PR_DJ_ENABLE_RX", READ_ONLY);       
			}
			if (PropertyExists(SERDES_GDT_PR_ALARM_OVER_VOLTAGE_TXRX))
			{
				switch (over_voltage[pIdx][*siter])
				{
                    case SERDES_ALARM_NONE:     SetPropertyValueBoolS (SERDES_GDT_PR_ALARM_OVER_VOLTAGE_TXRX,     pIdx, *siter, false ); break;
                    default:    				SetPropertyValueBoolS (SERDES_GDT_PR_ALARM_OVER_VOLTAGE_TXRX,     pIdx, *siter, true ); break;
				}
			}
			if (PropertyExists(SERDES_GDT_PR_PPMU_STATUS_TXRX))
			{
				if(PpmuActive[pIdx][*siter])
					SetPropertyValueStringS (SERDES_GDT_PR_PPMU_STATUS_TXRX,     pIdx, *siter, "Active" );
				else
					SetPropertyValueStringS (SERDES_GDT_PR_PPMU_STATUS_TXRX,     pIdx, *siter, "Passive" );
			}
			if (PropertyExists(SERDES_GDT_PR_VCOM_STATUS_TXRX))
			{
				if(VComActive[pIdx][*siter])
					SetPropertyValueStringS (SERDES_GDT_PR_VCOM_STATUS_TXRX,     pIdx, *siter, "Active" );
				else
					SetPropertyValueStringS (SERDES_GDT_PR_VCOM_STATUS_TXRX,     pIdx, *siter, "Passive" );
			}
			if (PropertyExists(SERDES_GDT_PR_PPMU_RELEY_P_TXRX))
			{
				bool b_ppmuRelayON;
				if(viConnectPath[pIdx][*siter] == VI_TO_DUT)
					b_ppmuRelayON = true;
				else //VI_DISCONNECTED  VI_TO_ABUS  VI_LOOPBACK
					b_ppmuRelayON = false;

				i_ResInst = (pins[pIdx].GetResourceInstance())[*siter];
				
				int i_hsioID = i_ResInst >> 2;
				int i_pinIdxTxP = mapPinPairs[i_hsioID].i_idxPinP;
				int i_pinIdxTxN = mapPinPairs[i_hsioID].i_idxPinN;

				if(i_pinIdxTxP != -1)
				{
					b_ppmuRelayON = (viConnectPath[i_pinIdxTxP][*siter] == VI_TO_DUT) ? true : false;
					SetPropertyValueBoolS (SERDES_GDT_PR_PPMU_RELEY_P_TXRX,     pIdx, *siter, b_ppmuRelayON );
				}
				if(i_pinIdxTxN != -1)
				{
					b_ppmuRelayON = (viConnectPath[i_pinIdxTxN][*siter] == VI_TO_DUT) ? true : false;
					SetPropertyValueBoolS (SERDES_GDT_PR_PPMU_RELEY_N_TXRX,     pIdx, *siter, b_ppmuRelayON );
				}
			}
			if (PropertyExists(SERDES_GDT_PR_SEQ_NAME_TXRX))
			{
				//trigger_syncref[pIdx] = "ASDFG";
				SetPropertyValueStringS (SERDES_GDT_PR_SEQ_NAME_TXRX,     pIdx, *siter, SequenceExecuted[pIdx][*siter] );
			}
			if (PropertyExists (SERDES_GDT_PR_ACDC_COUP_RELEY_P_TXRX))
			{
				i_ResInst = (pins[pIdx].GetResourceInstance())[*siter];
				const char* ch;
				char buffer [50];
				char strOut [80];

				int i_hsioID = i_ResInst >> 2;
				int i_pinIdxTxP = mapPinPairs[i_hsioID].i_idxPinP;
				int i_pinIdxTxN = mapPinPairs[i_hsioID].i_idxPinN;

				//if(!(i_ResInst & 1) && !(i_ResInst & 2)) // P TX
				if(i_pinIdxTxP != -1)
					SetPropertyValueBoolS (SERDES_GDT_PR_ACDC_COUP_RELEY_P_TXRX,     pIdx, *siter, Coupling[i_pinIdxTxP][*siter] );
				if(i_pinIdxTxN != -1)
					SetPropertyValueBoolS (SERDES_GDT_PR_ACDC_COUP_RELEY_N_TXRX,     pIdx, *siter, Coupling[i_pinIdxTxN][*siter] );
				if (PropertyExists (SERDES_GDT_PR_ACDC_COUP_STATUS_P_TXRX))
				{
					if(i_pinIdxTxP != -1)
					{
						ch = pins[i_pinIdxTxP].GetName();

						sprintf (buffer, "%s", "\0");
						if(i_pinIdxTxP != pIdx)
						{
							ch = pins[i_pinIdxTxP].GetName();
							sprintf (buffer, "( %s )", ch);
						}

						if(Coupling[i_pinIdxTxP][*siter])
							sprintf (strOut, "DC Coupled %s", buffer);
						else
							sprintf (strOut, "AC Coupled %s", buffer);

						SetPropertyValueStringS (SERDES_GDT_PR_ACDC_COUP_STATUS_P_TXRX,     pIdx, *siter, strOut );
					}
					else
						SetPropertyValueStringS (SERDES_GDT_PR_ACDC_COUP_STATUS_P_TXRX,     pIdx, *siter, "    X    " );
					if(i_pinIdxTxN != -1)
					{
						ch = pins[i_pinIdxTxN].GetName();

						sprintf (buffer, "%s", "\0");
						if(i_pinIdxTxN != pIdx)
						{
							ch = pins[i_pinIdxTxN].GetName();
							sprintf (buffer, "( %s )", ch);
						}

						if(Coupling[i_pinIdxTxN][*siter])
							sprintf (strOut, "DC Coupled %s", buffer);
						else
							sprintf (strOut, "AC Coupled %s", buffer);

						SetPropertyValueStringS (SERDES_GDT_PR_ACDC_COUP_STATUS_N_TXRX,     pIdx, *siter, strOut );
					}
					else
						SetPropertyValueStringS (SERDES_GDT_PR_ACDC_COUP_STATUS_N_TXRX,     pIdx, *siter, "    X    " );
				}
			}
		}
	}
//SEQUENCE WAVEFORM  PANEL
    { // 
            StringS1D str_SeqNames;
            int iSeqSize;
            std::string str_SeqHeader[]=
            {
                    "Sequence",
                    " ",
                    " ",
                    "Dataset/Waveform",
                    " ",
                    " ",
                    " ",
                    " ",
                    " "
            };
            std::string str_SeqSubHeader[]=
            {
                    "Name",
                    "Symbol Length",
                    "Disparity",
                    "Type",
                    "Name",
                    "Mode",
                    "Num Symbols",
                    "Built in",
                    "Instruction"
            };
            std::string str_DatasetHeader[]=
            {
                    "Dataset Name",
                    "Mode",
                    "Num Symbols",
                    "Built in",
                    "Instruction",
                    " ",
                    " ",
                    " ",
                    " "
            };
            std::string str_WaveformHeader[]=
            {
                    "Waveform Name",
                    " ",
                    "Num Symbols",
                    " ",
                    " ",
                    " ",
                    " ",
                    " ",
                    " "
            };


        bool RX;
        if (PropertyExists (SERDES_GDT_PR_SEQWAVE_TX) ||
                PropertyExists (SERDES_GDT_PR_SEQWAVE_RX))
            {
                    EVD_GDTProperty* propx;

                    int iNumColumns = 9;
                    if (PropertyExists (SERDES_GDT_PR_SEQWAVE_TX))
                    {
                            propx = get_property ("tableSeqWaveTx");
                            RX = false;
                    }
                    else //if (PropertyExists (SERDES_GDT_PR_SEQWAVE_RX))
                    {
                            propx = get_property ("tableSeqWaveRx");
                            RX = true;
                    }
                    if (propx)
                    {
                            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                            {
                                    for (int pinIndex = 0; pinIndex < npins; pinIndex++)
                                    {
                                            ZapAllRows(propx, pinIndex, iNumColumns);
                                            
                                            std::vector<UTL_SERDES_SEQUENCE*> SequencesContainer;

                                            CreateSequencesContainer(pins[pinIndex],
                                                                                              serdesWMPtr,
                                                                                              SequencesContainer);

                                            std::set<const char *> SeqWaveformsContainer;
                                            int rowIndex=0;
                                            for (size_t seqid = 0; seqid < SequencesContainer.size(); ++seqid)
                                            {
                                                    FillSequenceDataSection(SequencesContainer[seqid],
                                                                                                    pins[pinIndex],
                                                                                                    RX,
                                                                                                    propx,
                                                                                                    pinIndex,
                                                                                                    rowIndex,
                                                                                                    iNumColumns,
                                                                                                    str_SeqHeader,
                                                                                                    str_SeqSubHeader,
                                                                                                    SeqWaveformsContainer);
                                            }

                                            std::vector<UTL_SERDES_DATASET*> AllDatasetsContainer;
                                            std::vector<UTL_SERDES_WAVEFORM*> AllWaveformsContainer;

                                            CreateDatasetsAndWaveformsContainer(pins[pinIndex],
                                                                                                                    serdesWMPtr,
                                                                                                                    AllDatasetsContainer,
                                                                                                                    AllWaveformsContainer,
                                                                                                                    SeqWaveformsContainer);

                                            if ( AllDatasetsContainer.size() > 0 ) {
                                                FillDatasetDataWithHeader(AllDatasetsContainer,
                                                                                                  propx,
                                                                                                  pinIndex,
                                                                                                  rowIndex,
                                                                                                  iNumColumns,
                                                                                                  str_DatasetHeader);
                                            }
                                            if ( AllWaveformsContainer.size() > 0 ) {
                                                FillWaveformDataWithHeader(AllWaveformsContainer,
                                                                                                   propx,
                                                                                                   pinIndex,
                                                                                                   rowIndex,
                                                                                                   iNumColumns,
                                                                                                   str_WaveformHeader);
                                            }


                                    }
                            }
                            //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
                    }
            }
    } // 


    { // old Style
            StringS1D str_SeqNames;
            int iSeqSize;
            //std::string seqName;
            //char drv_buffer[128];
            std::string str_SeqHeader[]=
            {
                    "Sequence Name",
                    "Sequence Params",
                    "Disparity",
                    "Symbol Length",
                    " ", //for RX pins this field will be initialised as "Sync Key" in FillSequenceDataSection() function. (SPR 154016)
                    " ",
                    " "
            };
            std::string str_WaveletHeader[]=
            {
                    " ",
                    "Params",
                    "Name",
                    "Instruction",
                    " ",
                    " ",
                    " "
            };
            std::string str_DatasetHeader[]=
            {
                    "Dataset Name",
                    "Dataset Param",
                    "Mode",
                    "Instruction",
                    "Num Symbols",
                    "Location",
                    "Built in"
            };
            std::string str_WaveformHeader[]=
            {
                    "Waveform Name",
                    "Waveform Param",
                    "  ",
                    "",
                    "Num Symbols",
                    "Location",
                    " "
            };
            std::string str_MatchKeysHeader[]=
            {
                    " ",
                    "Match Keys",
                    "Key#",
                    "Key Value",
                    " ",
                    " ",
                    " "
            };

        bool RX;
        if (PropertyExists (SERDES_GDT_PR_SEQWAVE_TX_oldStyle) ||
                PropertyExists (SERDES_GDT_PR_SEQWAVE_RX_oldStyle))
            {
                    // old stype sequence table
                    EVD_GDTProperty* propx;

                    int iNumColumns = 7;
                    if (PropertyExists (SERDES_GDT_PR_SEQWAVE_TX_oldStyle))
                    {
                            propx = get_property ("tableSeqWaveTx_oldStyle");
                            RX = false;
                    }
                    else //if (PropertyExists (SERDES_GDT_PR_SEQWAVE_RX_oldStyle))
                    {
                            propx = get_property ("tableSeqWaveRx_oldStyle");
                            RX = true;
                    }
                    if (propx)
                    {
                            //propx->property_table_presize (0, 20, iNumColumns);
                            for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                            {
                                    for (int pinIndex = 0; pinIndex < npins; pinIndex++)
                                    {
                                            ZapAllRows(propx, pinIndex, iNumColumns);
                                            
                                            std::vector<UTL_SERDES_SEQUENCE*> SequencesContainer;

                                            CreateSequencesContainer(pins[pinIndex],
                                                                                              serdesWMPtr,
                                                                                              SequencesContainer);

                                            int rowIndex=0;

                                            for (size_t seqid = 0; seqid < SequencesContainer.size(); ++seqid)
                                            {
                                                    FillSequenceDataSection_oldStyle(SequencesContainer[seqid],
                                                                                                    pins[pinIndex],
                                                                                                    RX,
                                                                                                    propx,
                                                                                                    pinIndex,
                                                                                                    rowIndex,
                                                                                                    iNumColumns,
                                                                                                    str_SeqHeader,
                                                                                                    str_WaveletHeader,
                                                                                                    str_MatchKeysHeader);
                                            }

                                            std::vector<UTL_SERDES_DATASET*> AllDatasetsContainer;
                                            std::vector<UTL_SERDES_WAVEFORM*> AllWaveformsContainer;

                                            CreateDatasetsAndWaveformsContainer_oldStyle(pins[pinIndex],
                                                                                                                    serdesWMPtr,
                                                                                                                    AllDatasetsContainer,
                                                                                                                    AllWaveformsContainer);

                                            FillDatasetDataWithHeader_oldStyle(AllDatasetsContainer,
                                                                                              propx,
                                                                                              pinIndex,
                                                                                              rowIndex,
                                                                                              iNumColumns,
                                                                                              str_DatasetHeader);

                                            FillWaveformDataWithHeader_oldStyle(AllWaveformsContainer,
                                                                                               propx,
                                                                                               pinIndex,
                                                                                               rowIndex,
                                                                                               iNumColumns,
                                                                                               str_WaveformHeader);
                                    }
                            }
                            //%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
                    }
            }
    } // old Style
	//if(p_pinStatus != NULL)
	//	delete p_pinStatus;
}

//-------------------------------------------------------------------------------------------------
// Gets properties related to waveforms
//-------------------------------------------------------------------------------------------------
void UTL_SERDES_GDT_Instrument::GetWaveformProperties(const PinML& pins)
{
}


bool UTL_SERDES_GDT_Instrument::GetTiedPin( const char* strPin,  const char*& strTiedPin, bool& bpPinType)
{
    dname << "strPin = " << strPin << std::endl;
	bool retValue = false;
	std::map<int,serdesPinPair>::iterator itS;
	for( itS=mapPinPairs.begin() ; itS != mapPinPairs.end(); itS++ )
    {
		int i_hsioID = (*itS).first;
		//if(mapPinPairs[i_hsioID].str_pinNameP == strPin)
		if( !mapPinPairs[i_hsioID].str_pinNameP.compare(strPin) )
		{
			bpPinType = true; //P
			if(mapPinPairs[i_hsioID].i_idxPinN != -1)
			{
				strTiedPin = mapPinPairs[i_hsioID].str_pinNameN.c_str();
                dname << "strPin = " << strPin << " strTiedPin = " << strTiedPin << std::endl;				
				retValue =  true;
				break;
			}
		}
		//else if(mapPinPairs[i_hsioID].str_pinNameN == strPin)
		if( !mapPinPairs[i_hsioID].str_pinNameN.compare(strPin) )
		{
			bpPinType = false; //N
			if(mapPinPairs[i_hsioID].i_idxPinP != -1)
			{
				strTiedPin = mapPinPairs[i_hsioID].str_pinNameP.c_str();
                dname << "strPin = " << strPin << " strTiedPin = " << strTiedPin << std::endl;								
				retValue =  true;
				break;
			}
		}

	}
	return retValue;
}
bool UTL_SERDES_GDT_Instrument::GetTiedPin( const char* strPin,  const char*& strTiedPin)
{
        // This is a hack to quickly find out if we are in HSI1x GDT Panel.
        // This funciton is HSIO specific, not applicable to HSI1x.
        // To minimise risk, this hack is put in.  This function needs to be refactored.
        // Refer to SPR169528 for further details.
        if (! PropertyExists(SERDES_GDT_PR_PPMU_RELEY_P_TXRX))
            return false;


	bool retValue = false;
	std::map<int,serdesPinPair>::iterator itS;

	for( itS=mapPinPairs.begin() ; itS != mapPinPairs.end(); itS++ )
    {
		int i_hsioID = (*itS).first;
		//if(mapPinPairs[i_hsioID].str_pinNameP == strPin)
//fprintf(out, "compareP strPinP = %s strPin = %s\n", mapPinPairs[i_hsioID].str_pinNameP.c_str(), strPin);
//fprintf(out, "compareN strPinN = %s strPin = %s\n", mapPinPairs[i_hsioID].str_pinNameN.c_str(), strPin);
		if( !mapPinPairs[i_hsioID].str_pinNameP.compare(strPin) )
		{
//fprintf(out, "compareP = OK\n");
			if(mapPinPairs[i_hsioID].i_idxPinN != -1)
			{
				strTiedPin = mapPinPairs[i_hsioID].str_pinNameN.c_str();
//fprintf(out, "compareP = OK  pinN = %s\n", strTiedPin);
				retValue =  true;
				break;
			}
		}
		//else if(mapPinPairs[i_hsioID].str_pinNameN == strPin)
		else if( !mapPinPairs[i_hsioID].str_pinNameN.compare(strPin) )
		{
//fprintf(out, "compareN = OK\n");
			if(mapPinPairs[i_hsioID].i_idxPinP != -1)
			{
				strTiedPin = mapPinPairs[i_hsioID].str_pinNameP.c_str();
//fprintf(out, "compareN = OK  pinN = %s\n", strTiedPin);
				retValue =  true;
				break;
			}
		}

//fprintf(out, " hsioID = %d    i_idxPinP = %d    i_idxPinN = %d    str_pinNameP = %s    str_pinNameN = %s\n", i_hsioID, mapPinPairs[i_hsioID].i_idxPinP, mapPinPairs[i_hsioID].i_idxPinN, mapPinPairs[i_hsioID].str_pinNameP.c_str(), mapPinPairs[i_hsioID].str_pinNameN.c_str());
	}

	return retValue;
}
//////////////////////////////////////////////////////////////////////////////////
//
// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which
// are not applied yet and modify them in the GDT. This method does not
// interact with the hardware.
//
void UTL_SERDES_GDT_Instrument::CheckProperties (const PinM& pin)
{
    dname << pin.GetName() << std::endl;
	FloatM1D fValue;
	const char* strTiedPin = "";
	bool bSetTied=false;
    PinM pinTied;
	if( GetTiedPin( pin.GetName(), strTiedPin) ) {
		bSetTied=true;       
        pinTied = strTiedPin;
    }

	if ((PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX)) && (PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX, pin)))
	{
		IntM1D connect_state = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_CONNECT_STATE_TXRX, pin);
		if( bSetTied )
			SetPropertyValueIntM1D ( SERDES_GDT_PR_CONNECT_STATE_TXRX, pinTied, connect_state);
	}
	if ((PropertyExists (SERDES_GDT_PR_EMPHASIS_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_EMPHASIS_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_EMPHASIS_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D (	SERDES_GDT_PR_EMPHASIS_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VSWING_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VSWING_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VSWING_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D (	SERDES_GDT_PR_VSWING_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VIH_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VIH_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VIH_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D (	SERDES_GDT_PR_VIH_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VIL_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VIL_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VIL_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D (	SERDES_GDT_PR_VIL_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VOB_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VOB_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VOB_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D (	SERDES_GDT_PR_VOB_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VCOM_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VCOM_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VCOM_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D (	SERDES_GDT_PR_VCOM_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_JITTER_AMPLITUDE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_JITTER_AMPLITUDE_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_JITTER_AMPLITUDE_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_JITTER_AMPLITUDE_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_JITTER_FREQUENCY_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_JITTER_FREQUENCY_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_JITTER_FREQUENCY_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_JITTER_FREQUENCY_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VCOM_TXRX)) && (PropertyHasNewValue (SERDES_GDT_PR_VCOM_TXRX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VCOM_TXRX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_VCOM_TXRX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_DRIVER_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_DRIVER_TX, pin)))
	{
		IntM1D drive_mode = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_DRIVER_TX, pin);
		if( bSetTied )
			SetPropertyValueIntM1D ( SERDES_GDT_PR_DRIVER_TX, pinTied, drive_mode);
	}
	if ((PropertyExists (SERDES_GDT_PR_COMMON_MODE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_COMMON_MODE_TX, pin)))
	{
		IntM1D common_mode = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_COMMON_MODE_TX, pin);
		if( bSetTied )
			SetPropertyValueIntM1D ( SERDES_GDT_PR_COMMON_MODE_TX, pinTied, common_mode);
	}
	if ((PropertyExists (SERDES_GDT_PR_JITTER_MODE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_JITTER_MODE_TX, pin)))
	{
		IntM1D jitter_mode = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_JITTER_MODE_TX, pin);
		if( bSetTied )
			SetPropertyValueIntM1D ( SERDES_GDT_PR_JITTER_MODE_TX, pinTied, jitter_mode);
	}
	if ((PropertyExists (SERDES_GDT_PR_DJ_ENABLE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_DJ_ENABLE_TX, pin)))
	{
		BoolM1D dj_enable = (BoolM1D)GetPropertyValueBoolM1D (SERDES_GDT_PR_DJ_ENABLE_TX, pin);
		if( bSetTied )
			SetPropertyValueBoolM1D ( SERDES_GDT_PR_DJ_ENABLE_TX, pinTied, dj_enable);
	}
	if ((PropertyExists (SERDES_GDT_PR_RJ_ENABLE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_RJ_ENABLE_TX, pin)))
	{
		BoolM1D rj_enable = (BoolM1D)GetPropertyValueBoolM1D (SERDES_GDT_PR_RJ_ENABLE_TX, pin);
		if( bSetTied )
			SetPropertyValueBoolM1D ( SERDES_GDT_PR_RJ_ENABLE_TX, pinTied, rj_enable);
	}
	if ((PropertyExists (SERDES_GDT_PR_WAVEFORM_TYPE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_WAVEFORM_TYPE_TX, pin)))
	{
		IntM1D waveform_type = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_WAVEFORM_TYPE_TX, pin);
		if( bSetTied )
			SetPropertyValueIntM1D ( SERDES_GDT_PR_WAVEFORM_TYPE_TX, pinTied, waveform_type);
	}
	if ((PropertyExists (SERDES_GDT_PR_LOAD_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_LOAD_RX, pin)))
	{
		IntM1D load_mode = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_LOAD_RX, pin);
		if( bSetTied )
			SetPropertyValueIntM1D ( SERDES_GDT_PR_LOAD_RX, pinTied, load_mode);
	}
	if ((PropertyExists (SERDES_GDT_PR_CMP_MODE_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_CMP_MODE_RX, pin)))
	{
		IntM1D cmp_mode = (IntM1D)GetPropertyValueIntM1D (SERDES_GDT_PR_CMP_MODE_RX, pin);
		if( bSetTied )
			SetPropertyValueIntM1D ( SERDES_GDT_PR_CMP_MODE_RX, pinTied, cmp_mode);
	}
	if ((PropertyExists (SERDES_GDT_PR_EQUALIZATION_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_EQUALIZATION_RX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_RX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_EQUALIZATION_RX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VOD_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_VOD_RX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VOD_RX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_VOD_RX, pinTied, fValue);
	}
	if ((PropertyExists (SERDES_GDT_PR_VREF_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_VREF_RX, pin)))
	{
		fValue = GetPropertyValueFloatM1D (SERDES_GDT_PR_VREF_RX, pin);
		if( bSetTied )
			SetPropertyValueFloatM1D ( SERDES_GDT_PR_VREF_RX, pinTied, fValue);
	}

	if (PropertyExists (SERDES_GDT_PR_EYEMEASURE_RESULT_RX))
	{ // Check only one eye measure property. If it exists other eye measure properties should exist.
		EyeMeasureSetProperties((const PinML&)pin, true);
	}
}

void UTL_SERDES_GDT_Instrument::ApplyProperties (const PinM& pin)
{
    dname << pin.GetName() << std::endl;
	const char* strTiedPin = "";
	bool bSetTied=false;
        PinM pinTied;
	if( GetTiedPin( pin.GetName(), strTiedPin) ) {
		bSetTied=true;
                pinTied = strTiedPin;
        }

    if ((PropertyExists (SERDES_GDT_PR_CONNECT_STATE_TXRX)) && (PropertyHasNewValue (SERDES_GDT_PR_CONNECT_STATE_TXRX, pin)))
	{
		CONNECT_STATE connect_state = (CONNECT_STATE)GetPropertyValueIntS (SERDES_GDT_PR_CONNECT_STATE_TXRX, pin);
                if (connect_state == CONNECT_ON)
                        UTL::SERDES.Connect (pin, SERDES_DCL_TO_DUT);
                else
                        UTL::SERDES.Disconnect(pin, SERDES_DCL_TO_DUT);

		if( bSetTied ) {
                        if (connect_state == CONNECT_ON)
                                UTL::SERDES.Connect (pinTied, SERDES_DCL_TO_DUT);
                        else
                                UTL::SERDES.Disconnect(pinTied, SERDES_DCL_TO_DUT);
                }
	}
    if ((PropertyExists (SERDES_GDT_PR_EMPHASIS_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_EMPHASIS_TX, pin)))
	{
		UTL::SERDES.SetEmphasis (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_EMPHASIS_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetEmphasis (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_EMPHASIS_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_POST_TAP1_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_POST_TAP1_TX, pin)))
	{
		UTL::SERDES.SetEmphasis (pin, SERDES_EMPHASIS_POST_TAP1, GetPropertyValueFloatM1D (SERDES_GDT_PR_POST_TAP1_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetEmphasis (pinTied, SERDES_EMPHASIS_POST_TAP1, GetPropertyValueFloatM1D (SERDES_GDT_PR_POST_TAP1_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_POST_TAP2_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_POST_TAP2_TX, pin)))
	{
		UTL::SERDES.SetEmphasis (pin, SERDES_EMPHASIS_POST_TAP2, GetPropertyValueFloatM1D (SERDES_GDT_PR_POST_TAP2_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetEmphasis (pinTied, SERDES_EMPHASIS_POST_TAP2, GetPropertyValueFloatM1D (SERDES_GDT_PR_POST_TAP2_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_VSWING_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VSWING_TX, pin)))
	{
		UTL::SERDES.SetVswing (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_VSWING_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetVswing (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_VSWING_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_VIH_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VIH_TX, pin)))
	{
		UTL::SERDES.SetVih (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_VIH_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetVih (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_VIH_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_VIL_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VIL_TX, pin)))
	{
		UTL::SERDES.SetVil (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_VIL_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetVil (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_VIL_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_VOB_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_VOB_TX, pin)))
	{
		UTL::SERDES.SetVob (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_VOB_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetVob (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_VOB_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_JITTER_AMPLITUDE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_JITTER_AMPLITUDE_TX, pin)))
	{
		UTL::SERDES.SetJitterAmplitude (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_JITTER_AMPLITUDE_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetJitterAmplitude (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_JITTER_AMPLITUDE_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_JITTER_FREQUENCY_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_JITTER_FREQUENCY_TX, pin)))
	{
		UTL::SERDES.SetJitterFrequency (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_JITTER_FREQUENCY_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetJitterFrequency (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_JITTER_FREQUENCY_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX, pin)))
	{
		UTL::SERDES.SetRandomJitterAmplitude (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX, pin));
		if( bSetTied )
			UTL::SERDES.SetRandomJitterAmplitude (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_VCOM_TXRX)) && (PropertyHasNewValue (SERDES_GDT_PR_VCOM_TXRX, pin)))
	{
		UTL::SERDES.SetVcom (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_VCOM_TXRX, pin));
		if( bSetTied )
			UTL::SERDES.SetVcom (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_VCOM_TXRX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_EQUALIZATION_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_EQUALIZATION_RX, pin)))
	{
		UTL::SERDES.SetEqualization (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_RX, pin));
		if( bSetTied )
			UTL::SERDES.SetEqualization (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_RX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX, pin)))
	{
		UTL::SERDES.SetEqualization (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_RX, pin), GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX, pin));
		if( bSetTied )
			UTL::SERDES.SetEqualization (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_RX, pin), GetPropertyValueFloatM1D (SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_VOD_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_VOD_RX, pin)))
	{
		UTL::SERDES.SetVod (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_VOD_RX, pin));
		if( bSetTied )
			UTL::SERDES.SetVod (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_VOD_RX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_VREF_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_VREF_RX, pin)))
	{
		UTL::SERDES.SetVref (pin, GetPropertyValueFloatM1D (SERDES_GDT_PR_VREF_RX, pin));
		if( bSetTied )
			UTL::SERDES.SetVref (pinTied, GetPropertyValueFloatM1D (SERDES_GDT_PR_VREF_RX, pin));
	}
    if ((PropertyExists (SERDES_GDT_PR_DRIVER_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_DRIVER_TX, pin)))
	{
		SERDES_DRV_MODE drive_mode = (SERDES_DRV_MODE)GetPropertyValueIntS (SERDES_GDT_PR_DRIVER_TX, pin);
		UTL::SERDES.SetDriveMode (pin, drive_mode);
		if( bSetTied )
			UTL::SERDES.SetDriveMode (pinTied, drive_mode);
	}
    if ((PropertyExists (SERDES_GDT_PR_COMMON_MODE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_COMMON_MODE_TX, pin)))
	{
		SERDES_COMMON_MODE common_mode = (SERDES_COMMON_MODE)GetPropertyValueIntS (SERDES_GDT_PR_COMMON_MODE_TX, pin);
		UTL::SERDES.SetCommonMode (pin, common_mode);
		if( bSetTied )
			UTL::SERDES.SetCommonMode (pinTied, common_mode);
	}
    if (  (PropertyExists (SERDES_GDT_PR_JITTER_MODE_TX)  && PropertyHasNewValue (SERDES_GDT_PR_JITTER_MODE_TX, pin)) ||
          (PropertyExists (SERDES_GDT_PR_DJ_ENABLE_TX)   && PropertyHasNewValue (SERDES_GDT_PR_DJ_ENABLE_TX, pin))   || 
          (PropertyExists (SERDES_GDT_PR_RJ_ENABLE_TX)   && PropertyHasNewValue (SERDES_GDT_PR_RJ_ENABLE_TX, pin))   )
	{

                if ( !(PropertyExists (SERDES_GDT_PR_DJ_ENABLE_TX)) &&  !(PropertyExists (SERDES_GDT_PR_RJ_ENABLE_TX)) ) {
                    SERDES_JITTER_MODE jitter_mode = (SERDES_JITTER_MODE)GetPropertyValueIntS (SERDES_GDT_PR_JITTER_MODE_TX, pin);
                    UTL::SERDES.SetJitterMode (pin, jitter_mode);
                    if( bSetTied )
                            UTL::SERDES.SetJitterMode (pinTied, jitter_mode);
                }
                else { // instruments (API) with control
                    bool jitter_mode_changed = false;
                    SERDES_JITTER_MODE jitter_mode = (SERDES_JITTER_MODE)GetPropertyValueIntS (SERDES_GDT_PR_JITTER_MODE_TX, pin);
                    if (PropertyExists (SERDES_GDT_PR_JITTER_MODE_TX)  && PropertyHasNewValue (SERDES_GDT_PR_JITTER_MODE_TX, pin)) {
                         jitter_mode_changed = true;
                    }

                    bool dj_enable(false);
                    if (PropertyExists (SERDES_GDT_PR_DJ_ENABLE_TX))
                        dj_enable = GetPropertyValueBoolS (SERDES_GDT_PR_DJ_ENABLE_TX, pin);
                    bool rj_enable(false);
                    if (PropertyExists (SERDES_GDT_PR_RJ_ENABLE_TX))
                        rj_enable = GetPropertyValueBoolS (SERDES_GDT_PR_RJ_ENABLE_TX, pin);                  

                    StringS jitter_control;
                    if (jitter_mode_changed) {
                        UTL::SERDES.SetJitterMode (pin, jitter_mode, jitter_control);
                        if( bSetTied )
                                UTL::SERDES.SetJitterMode (pinTied, jitter_mode, jitter_control);
                    }  
                    else if (jitter_mode_changed == false && dj_enable==false && rj_enable==false) {
                        // No-op
                    } 
                    else {
                        if (dj_enable && rj_enable) { jitter_control = "DJ,RJ"; }                        
                        else if (dj_enable) { jitter_control = "DJ"; }
                        else if (rj_enable) { jitter_control = "RJ"; }

                        UTL::SERDES.SetJitterMode (pin, jitter_mode, jitter_control);
                        if( bSetTied )
                                UTL::SERDES.SetJitterMode (pinTied, jitter_mode, jitter_control);
                    }
                }
	}
    if ((PropertyExists (SERDES_GDT_PR_WAVEFORM_TYPE_TX)) && (PropertyHasNewValue (SERDES_GDT_PR_WAVEFORM_TYPE_TX, pin)))
	{
		SERDES_JITTER_WF_TYPE waveform_type = (SERDES_JITTER_WF_TYPE)GetPropertyValueIntS (SERDES_GDT_PR_WAVEFORM_TYPE_TX, pin);
		UTL::SERDES.SetJitterWaveform (pin, waveform_type);
		if( bSetTied )
			UTL::SERDES.SetJitterWaveform (pinTied, waveform_type);
	}
    if ((PropertyExists (SERDES_GDT_PR_LOAD_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_LOAD_RX, pin)))
	{
		SERDES_LOAD_MODE load_mode = (SERDES_LOAD_MODE)GetPropertyValueIntS (SERDES_GDT_PR_LOAD_RX, pin);
		UTL::SERDES.SetLoadMode (pin, load_mode);
		if( bSetTied )
			UTL::SERDES.SetLoadMode (pinTied, load_mode);
	}
    if ((PropertyExists (SERDES_GDT_PR_CMP_MODE_RX)) && (PropertyHasNewValue (SERDES_GDT_PR_CMP_MODE_RX, pin)))
	{
		SERDES_CMP_MODE cmp_mode = (SERDES_CMP_MODE)GetPropertyValueIntS (SERDES_GDT_PR_CMP_MODE_RX, pin);
		UTL::SERDES.SetCompareMode (pin, cmp_mode);
		if( bSetTied )
			UTL::SERDES.SetCompareMode (pinTied, cmp_mode);
	}
}

//////////////////////////////////////////////////////////////////////////////////
//
// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation
// buttons are only available in the diagrams and those are hardware type
// specific.
//
void UTL_SERDES_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
}


// TiePins() fills the mapPinPair array where each 4 records define one HSIO instance (line).
//mapPinPair[0]-mapPinPair[3] the pinIndexes connected to the same HSIO instance
//mapPinPair[4]-mapPinPair[7] the pinIndexes connected to the another HSIO instance
//etc.
//For example:
//mapPinPair[0] = 0		//HSIO_1 TxP	pinIndex = 0 connected to TxP channel of HSIO_1 (for example HSIOTX3P)
//mapPinPair[1] = -1	//HSIO_1 TxN	there is no connection to TxN channel of HSIO_1
//mapPinPair[2] = 1		//HSIO_1 RxP	pinIndex = 1 connected to RxP channel of HSIO_1 (for example HSIORX3P)
//mapPinPair[3] = 2		//HSIO_1 RxN	pinIndex = 2 connected to RxN channel of HSIO_1 (for example HSIORX3N)
//mapPinPair[4] = -1	//HSIO_2 TxP	there is no connection to TxP channel of HSIO_2
//mapPinPair[5] = -1	//HSIO_2 TxN	there is no connection to TxN channel of HSIO_2
//mapPinPair[6] = 3		//HSIO_2 RxP	pinIndex = 3 connected to RxP channel of HSIO_2 (for example HSIOTX5P)
//mapPinPair[7] = 4		//HSIO_2 RxN	pinIndex = 4 connected to RxN channel of HSIO_2 (for example HSIOTX5P)
//void XHsioTxInstrument::TiePins(const EVD_GDTPinIdArray &pins)
void UTL_SERDES_GDT_Instrument::TiePins(const PinML& pins)
{
    dname << pins.GetName() << std::endl;
	int npins = pins.GetNumPins();
	const char* ch;
	std::string str;
	std::string str1;
	std::string str2;
	int i1, i2, i3, i4;
	double vih;


	int i_ResInst;
	int i_hsioID;
	int i_Temp, i_TempIdx;
	int i_Buf, i_BufIdx;
	std::map<int,int>::iterator it;
	std::map<int,serdesPinPair>::iterator itS;
	mapPinPair.clear();
	mapPinIdPair.clear();
	mapPinPairs.clear();

    // This is a hack to quickly find out if we are in HSI1x GDT Panel.
    // This funciton is HSIO specific, not applicable to HSI1x.
    // To minimise risk, this hack is put in.  This function needs to be refactored.
    // Refer to SPR169528 for further details.
    if (! PropertyExists(SERDES_GDT_PR_PPMU_RELEY_P_TXRX))
        return;


	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		for (int pIdx = 0; pIdx < npins; pIdx++)
		{
            i_ResInst = (pins[pIdx].GetResourceInstance())[*siter];
            i_hsioID = i_ResInst >> 2;
            if(mapPinPair.find(i_hsioID) == mapPinPair.end())
			{
				mapPinPair[i_hsioID] = 0;
				mapPinIdPair[i_hsioID] = 0;
				mapPinPairs[i_hsioID] =  serdesPinPair();
			}
			i_Buf = mapPinPair[i_hsioID];
			i_BufIdx = mapPinIdPair[i_hsioID];
			i_Temp = i_ResInst+1;
			i_TempIdx = pIdx+1;
			if(i_ResInst & 1) // N
			{
				mapPinPairs[i_hsioID].i_idxPinN = pIdx;
				mapPinPairs[i_hsioID].str_pinNameN = pins[pIdx].GetName();
				;//do nothing
			}
			else              // P
			{
				mapPinPairs[i_hsioID].i_idxPinP = pIdx;
				mapPinPairs[i_hsioID].str_pinNameP = pins[pIdx].GetName();
				i_Temp = i_Temp << 16;
				i_TempIdx = i_TempIdx << 16;
			}
			int i_Pins = i_Buf | i_Temp;
			int i_PinsIdx = i_BufIdx | i_TempIdx;
			mapPinPair[i_hsioID] = i_Pins;
			mapPinIdPair[i_hsioID] = i_PinsIdx;
		}
	}
}

//EYEMEASURE Properties functions
void UTL_SERDES_GDT_Instrument::EyeMeasureRegisterProperties()
{
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_CE", GDT_PROPERTY_TYPE_FLOAT, "V", READ_ONLY, "Voltage CE", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_AB", GDT_PROPERTY_TYPE_FLOAT, "V", READ_ONLY, "Voltage AB", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_DF", GDT_PROPERTY_TYPE_FLOAT, "V", READ_ONLY, "Voltage DF", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_CE_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_AB_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_DF_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_A_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_A", GDT_PROPERTY_TYPE_FLOAT, NO_UNITS, READ_ONLY, "Time A", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_CD_6PT", GDT_PROPERTY_TYPE_FLOAT, NO_UNITS, READ_ONLY, "Time CD for 6 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_CD_4PT", GDT_PROPERTY_TYPE_FLOAT, NO_UNITS, READ_ONLY, "Time CD for 4 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_EF_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_EF", GDT_PROPERTY_TYPE_FLOAT, NO_UNITS, READ_ONLY, "Time EF", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_B_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_B", GDT_PROPERTY_TYPE_FLOAT, NO_UNITS, READ_ONLY, "Time B", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_A_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_A_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_6PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_CD_LBL_6PT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_4PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_CD_LBL_4PT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_EF_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_B_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_B_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_6PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_C_6PT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData C for 6 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_4PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_C_4PT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData C for 4 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_E_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_E", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData E", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_A_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_A", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData A", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_B_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_B", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData B", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_6PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_D_6PT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData D for 6 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_4PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_D_4PT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData D for 4 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_FAILDATA_F_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_FAILDATA_F", GDT_PROPERTY_TYPE_UINT, NO_UNITS, READ_ONLY, "FailData F", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_CE_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_AB_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_VOLT_DF_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_A_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_A_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_CD_6PT_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_CD_4PT_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_EF_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_TIME_B_LINE_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_TIME_B_LINE", GDT_PROPERTY_TYPE_BOOLEAN, NULL, true, "", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_C_6PT_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_C_6PT_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, "C Point pass/fail status for 6 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_C_4PT_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_C_4PT_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, "C Point pass/fail status for 4 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_E_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_E_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, "E Point pass/fail status", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_A_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, " A Point pass/fail status", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_B_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, "B Point pass/fail status", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_D_6PT_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_D_6PT_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, "D Point pass/fail status for 6 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_D_4PT_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_D_4PT_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, "D Point pass/fail status for 4 points", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_F_POINT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_F_POINT", GDT_PROPERTY_TYPE_UINT, NO_UNITS, true, "F Point pass/fail status", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_OFF_TESTPOINT_COUNT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_OFF_TESTPOINT_COUNT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "eye measure enable status", false));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_RESULT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_RESULT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "eyemeasure result", true));

	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_A_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_A_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_C_LBL_6PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_C_LBL_6PT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_D_LBL_6PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_D_LBL_6PT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_C_LBL_4PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_C_LBL_4PT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_D_LBL_4PT_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_D_LBL_4PT", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_E_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_E_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_F_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_F_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
	RegisterProperty (SERDES_GDT_PR_EYEMEASURE_B_LBL_RX, new UTL_GDT_PROPERTY ("EYEMEASURE_B_LBL", GDT_PROPERTY_TYPE_STRING, NO_UNITS, true, "", true));
}

// In GetProperties call mapPinPairs map filled, that contains PinName and pin index information.
// EyeMeasureGetPinIndexInArrayFromName function returns Pin Index from Name.
int UTL_SERDES_GDT_Instrument::EyeMeasureGetPinIndexInArrayFromName(const char * pinName)
{

	std::map<int,serdesPinPair>::const_iterator itS;

	for( itS = mapPinPairs.begin() ; itS != mapPinPairs.end(); ++itS )
	{
		if( !((*itS).second.str_pinNameP).compare(pinName) )
		{
			if ((*itS).second.i_idxPinP != -1)
				return  (*itS).second.i_idxPinP;
		}
		else if ( !(*itS).second.str_pinNameN.compare(pinName) )
		{
			if ((*itS).second.i_idxPinN != -1)
				return  (*itS).second.i_idxPinN;
		}
	}
	// not found
	return -1;
}
// if this function will be called from CheckProperties function , we should pass callFromCheckProperties value
//true.
void UTL_SERDES_GDT_Instrument::EyeMeasureSetProperties(const PinML& pins, bool callFromCheckProperties)
{
	char off_or_count_buff[30];

	FloatM2D TestPointTimeArray(pins.GetNumPins(), 6, 0.0);
	UnsignedM1D TimeSize(pins.GetNumPins(), 0);

	FloatM2D TestPointLevelArray(pins.GetNumPins(), 6, 0.0);
	UnsignedM1D LevelSize(pins.GetNumPins(), 0);

	UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager ();
	UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager ("serdes");

	UTL_SERDES_EYE_MEASURE_RESULT_STRUCT eyeMeasureResult(UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK, UTL_VOID, UTL_VOID, TestPointTimeArray, TimeSize, TestPointLevelArray, LevelSize );
	//Getting Time and Level array
	serdesPM->ReadProperty(UTL_SERDES_PR_EYE_MEASURE_READ_RESULT, pins, eyeMeasureResult);

	UnsignedM2D FailData;
	TMResultM result = UTL::SERDES.ReadEyeMeasureResult(pins, FailData);

	const char *result_string;
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		for (int pIdx = 0; pIdx < pins.GetNumPins(); ++pIdx)
		{
			int gdt_pIdx = pIdx ;
			// if callFromCheckProperties = true; that means pins contains only 1 element (pins.GetNumPins() == 1),
			// and with EyeMeasureGetPinIndexInArrayFromName function we find
			// pin index(gdt_pIdx) in PinML array that was passed in GetProperties function to
			// draw elements correct in GDT
			if (callFromCheckProperties)
				gdt_pIdx = EyeMeasureGetPinIndexInArrayFromName(pins[pIdx].GetName());

			if (gdt_pIdx == -1) // not found
				return;

			int point_count = TimeSize[*siter][pIdx]; // the same as LevelSize[*siter][pIdx]

			if (!point_count)
				snprintf(off_or_count_buff, sizeof(off_or_count_buff), "OFF");
			else
				snprintf(off_or_count_buff, sizeof(off_or_count_buff), "%d points", point_count);

			SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_OFF_TESTPOINT_COUNT_RX, gdt_pIdx, *siter, off_or_count_buff);

                        if (eyeMeasureResult.eyeScan) { // GDT does not support EyeScan, only support display of EyeMask(2/4/6)
                            EyeMeasureDisable(siter, gdt_pIdx);
                        }
                        else {
                            switch(point_count)
                            {
                                    case 0:
                                            EyeMeasureDisable(siter, gdt_pIdx);
                                            break;
                                    case 2:
                                            EyeMeasure2Points(siter, gdt_pIdx, pIdx, result, FailData, TestPointTimeArray, TestPointLevelArray);
                                            break;
                                    case 4:
                                            EyeMeasure4Points(siter, gdt_pIdx, pIdx, result, FailData, TestPointTimeArray, TestPointLevelArray);
                                            break;
                                    case 6:
                                            EyeMeasure6Points(siter, gdt_pIdx, pIdx, result, FailData, TestPointTimeArray, TestPointLevelArray);
                                            break;
                            }
                        } 

                        if (eyeMeasureResult.eyeScan) { // GDT does not support EyeScan, only support display of EyeMask(2/4/6)
                            SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_RESULT_RX, gdt_pIdx, *siter, "");
                        }
                        else {
                            switch(result[*siter])
                            {
                                    case TM_PASS:
                                            result_string = "Passed";
                                            break;
                                    case TM_FAIL:
                                            result_string = "failed";
                                            break;
                                    default:
                                            result_string = "";
                                            break;
                            }
                            SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_RESULT_RX, gdt_pIdx, *siter, point_count ? result_string : "");
                        } 
		}
	}
}

void UTL_SERDES_GDT_Instrument::SetEditableStateOfProperty(const char * PropertyXmlName, bool state)
{
	EVD_GDTProperty* propx = get_property (PropertyXmlName);
	if (propx)
	{
		propx->set_read_only(state == 0);
		
		propx->set_editable(state);
	}
}

void UTL_SERDES_GDT_Instrument::EyeMeasureResetAllValues(const SiteIter& siter, int pIdx_gdt)
{
	//Levels
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_RX, pIdx_gdt, *siter, 0);

        //Levels Labels
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LBL_RX, pIdx_gdt, *siter, "");        

	//Time
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_A_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_B_RX, pIdx_gdt, *siter, 0);

	//Time Labels
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LBL_RX, pIdx_gdt, *siter, "");        

	//Faildata
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_6PT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_4PT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_E_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_A_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_B_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_6PT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_4PT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_F_RX, pIdx_gdt, *siter, 0);

	//Dots
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_C_6PT_POINT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_C_4PT_POINT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_E_POINT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_D_6PT_POINT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_D_4PT_POINT_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_F_POINT_RX, pIdx_gdt, *siter, 0);

	//Hide all lines
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LINE_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LINE_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LINE_RX, pIdx_gdt, *siter, 0);
	
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LINE_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_LINE_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_LINE_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LINE_RX, pIdx_gdt, *siter, 0);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LINE_RX, pIdx_gdt, *siter, 0);

	// make time and level edit boxes read_only
	SetEditableStateOfProperty("EYEMEASURE_VOLT_CE", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_VOLT_AB", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_VOLT_DF", READ_ONLY);

	SetEditableStateOfProperty("EYEMEASURE_TIME_A", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_TIME_CD_6PT", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_TIME_CD_4PT", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_TIME_EF", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_TIME_B", READ_ONLY);

	// make Faildata boxes read_only
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_C_6PT", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_C_4PT", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_E", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_A", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_B", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_D_6PT", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_D_4PT", READ_ONLY);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_F", READ_ONLY);

        // labels
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_A_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_E_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_F_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_B_LBL_RX, pIdx_gdt, *siter, "");        
        
}

void UTL_SERDES_GDT_Instrument::EyeMeasureDisable(const SiteIter& siter, int pIdx_gdt)
{
	EyeMeasureResetAllValues(siter, pIdx_gdt);
}

void UTL_SERDES_GDT_Instrument::EyeMeasure2Points(const SiteIter& siter, int pIdx_gdt, int pIdx, const TMResultM& result, const UnsignedM2D& FailData, const FloatM2D& TestPointTimeArray, const FloatM2D& TestPointLevelArray)
{
	EyeMeasureResetAllValues(siter, pIdx_gdt);

	//Show only lines that specific for only 2 points
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LINE_RX, pIdx_gdt, *siter, 1);

	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LINE_RX, pIdx_gdt, *siter, 1);

	// make writable only level and time boxes specific for only 2 points
	SetEditableStateOfProperty("EYEMEASURE_VOLT_AB", WRITEABLE);

	SetEditableStateOfProperty("EYEMEASURE_TIME_A", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_TIME_B", WRITEABLE);

        // reset Labels
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LBL_RX, pIdx_gdt, *siter, "AB");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LBL_RX, pIdx_gdt, *siter, "");        

        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LBL_RX, pIdx_gdt, *siter, "A");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LBL_RX, pIdx_gdt, *siter, "B");        

        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_A_LBL_RX, pIdx_gdt, *siter, "A");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_E_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_F_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_B_LBL_RX, pIdx_gdt, *siter, "B");        

	// make writable only Faildata boxes specific for only 2 points
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_A", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_B", WRITEABLE);

	//Level
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_RX, pIdx_gdt, *siter, TestPointLevelArray[*siter][pIdx][0]);
	
	//Time
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_A_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][0]);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_B_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][1]);

	if ((result[*siter] == TM_PASS ) || (result[*siter] == TM_FAIL ))
	{
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_A_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][0]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_B_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][1]);

		if (FailData[*siter][pIdx][0] == 0) // A point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, pIdx_gdt, *siter, 2);
		}

		if (FailData[*siter][pIdx][1] == 0) // B point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, pIdx_gdt, *siter, 2);
		}
	}
}

void UTL_SERDES_GDT_Instrument::EyeMeasure4Points(const SiteIter& siter, int pIdx_gdt, int pIdx, const TMResultM& result, const UnsignedM2D& FailData, const FloatM2D& TestPointTimeArray, const FloatM2D& TestPointLevelArray)
{
	EyeMeasureResetAllValues(siter, pIdx_gdt);

	//Show only lines that specific for only 4 points
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LINE_RX, pIdx_gdt, *siter, 1);
	
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LINE_RX, pIdx_gdt, *siter, 1);

	//Make editable level and time boxes specific for only 4 points
	SetEditableStateOfProperty("EYEMEASURE_VOLT_CE", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_VOLT_AB", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_VOLT_DF", WRITEABLE);
	
	SetEditableStateOfProperty("EYEMEASURE_TIME_A", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_TIME_CD_4PT", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_TIME_B", WRITEABLE);

        // reset Labels
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LBL_RX, pIdx_gdt, *siter, "C");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LBL_RX, pIdx_gdt, *siter, "AB");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LBL_RX, pIdx_gdt, *siter, "D");        

        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LBL_RX, pIdx_gdt, *siter, "A");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_4PT_RX, pIdx_gdt, *siter, "CD");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LBL_RX, pIdx_gdt, *siter, "B");        

        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_A_LBL_RX, pIdx_gdt, *siter, "A");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_6PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_4PT_RX, pIdx_gdt, *siter, "C");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_4PT_RX, pIdx_gdt, *siter, "D");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_E_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_F_LBL_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_B_LBL_RX, pIdx_gdt, *siter, "B");        

	// make Faildata boxes writeable specific for only 4 points
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_C_4PT", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_A", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_B", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_D_4PT", WRITEABLE);

	//Level
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_RX, pIdx_gdt, *siter, TestPointLevelArray[*siter][pIdx][0]); //[0] -> A [1] -> B
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_RX, pIdx_gdt, *siter, TestPointLevelArray[*siter][pIdx][2]); // [2]->C
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_RX, pIdx_gdt, *siter, TestPointLevelArray[*siter][pIdx][3]); // [3]->D
	
	//Time
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_A_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][0]);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_B_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][1]);
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][2]);

	if ((result[*siter] == TM_PASS ) || (result[*siter] == TM_FAIL ))
	{
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_A_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][0]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_B_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][1]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_4PT_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][2]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_4PT_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][3]);

		if (FailData[*siter][pIdx][0] == 0) // A point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][1] == 0) // B point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][2] == 0) // C point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_C_4PT_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_C_4PT_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][3] == 0) // D point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_D_4PT_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_D_4PT_POINT_RX, pIdx_gdt, *siter, 2);
		}
	}
}

void UTL_SERDES_GDT_Instrument::EyeMeasure6Points(const SiteIter& siter, int pIdx_gdt, int pIdx, const TMResultM& result, const UnsignedM2D& FailData, const FloatM2D& TestPointTimeArray, const FloatM2D& TestPointLevelArray)
{
	EyeMeasureResetAllValues(siter, pIdx_gdt);

	//Show only lines that specific for only 4 points
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LINE_RX, pIdx_gdt, *siter, 1);
	
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LINE_RX, pIdx_gdt, *siter, 1);
	SetPropertyValueBoolS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LINE_RX, pIdx_gdt, *siter, 1);

	
	//Make editable level and time boxes specific for only 6 points
	SetEditableStateOfProperty("EYEMEASURE_VOLT_CE", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_VOLT_AB", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_VOLT_DF", WRITEABLE);
	
	SetEditableStateOfProperty("EYEMEASURE_TIME_A", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_TIME_CD_6PT", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_TIME_EF", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_TIME_B", WRITEABLE);

	// make Faildata boxes writeable specific for only 6 points
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_C_6PT", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_E", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_A", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_B", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_D_6PT", WRITEABLE);
	SetEditableStateOfProperty("EYEMEASURE_FAILDATA_F", WRITEABLE);

        // reset Labels
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LBL_RX, pIdx_gdt, *siter, "CE");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LBL_RX, pIdx_gdt, *siter, "AB");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LBL_RX, pIdx_gdt, *siter, "DF");        

        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_A_LBL_RX, pIdx_gdt, *siter, "A");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_6PT_RX, pIdx_gdt, *siter, "CD");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_LBL_RX, pIdx_gdt, *siter, "EF");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_TIME_B_LBL_RX, pIdx_gdt, *siter, "B");        

        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_A_LBL_RX, pIdx_gdt, *siter, "A");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_6PT_RX, pIdx_gdt, *siter, "C");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_6PT_RX, pIdx_gdt, *siter, "D");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_C_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_D_LBL_4PT_RX, pIdx_gdt, *siter, "");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_E_LBL_RX, pIdx_gdt, *siter, "E");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_F_LBL_RX, pIdx_gdt, *siter, "F");        
        SetPropertyValueStringS (SERDES_GDT_PR_EYEMEASURE_B_LBL_RX, pIdx_gdt, *siter, "B");        

	//Level
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_AB_RX, pIdx_gdt, *siter, TestPointLevelArray[*siter][pIdx][0]); // [0] -> A, [1] -> B
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_CE_RX, pIdx_gdt, *siter, TestPointLevelArray[*siter][pIdx][2]); // [2]-> C, [4] ->E
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_VOLT_DF_RX, pIdx_gdt, *siter, TestPointLevelArray[*siter][pIdx][3]); // [3]-> D, [5] ->F
	
	//Time
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_A_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][0]); // [0] -> A
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_B_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][1]); // [1] -> B
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][2]); // [2] -> C, [3] -> D
	SetPropertyValueFloatS (SERDES_GDT_PR_EYEMEASURE_TIME_EF_RX, pIdx_gdt, *siter, TestPointTimeArray[*siter][pIdx][4]); // [4] -> E,  [5] -> F 

	if ((result[*siter] == TM_PASS ) || (result[*siter] == TM_FAIL ))
	{
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_A_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][0]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_B_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][1]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_6PT_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][2]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_6PT_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][3]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_E_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][4]);
		SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_FAILDATA_F_RX, pIdx_gdt, *siter, FailData[*siter][pIdx][5]);
		
		if (FailData[*siter][pIdx][0] == 0) // A point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_A_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][1] == 0) // B point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_B_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][2] == 0) // C point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_C_6PT_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_C_6PT_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][3] == 0) // D point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_D_6PT_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_D_6PT_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][4] == 0) // E point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_E_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_E_POINT_RX, pIdx_gdt, *siter, 2);
		}
		
		if (FailData[*siter][pIdx][5] == 0) // F point passed
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_F_POINT_RX, pIdx_gdt, *siter, 1);
		}
		else
		{
			SetPropertyValueUnsignedS (SERDES_GDT_PR_EYEMEASURE_F_POINT_RX, pIdx_gdt, *siter, 2);
		}
	}
}
