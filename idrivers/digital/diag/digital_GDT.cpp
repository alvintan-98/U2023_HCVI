//----------------------------------------------------------------------------------
//
//	DIGITAL GDT Instrument Class
//
//----------------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"

#define READ_ONLY       false
#define WRITEABLE       true
#define NO_UNITS        NULL
#define PROP_CHECK_OFF	0
#define PROP_CHECK_ON	1

//----------------------------------------------------------------------------------

int UTL_DIGITAL_GDT_Instrument::Initialize ()	
{
    //                                                                   name as defined
    //                property ID                                        in xml file                                  type     units    editable  tool tip message
    //                --------------------------                         -----------------------  ------------------------  --------  ----------  ------------------------------- 
    // Driver Block         
    RegisterProperty (DIGITAL_GDT_PR_DRIVE_MODE,      new UTL_GDT_PROPERTY ("DriveMode",        GDT_PROPERTY_TYPE_ENUM,  NO_UNITS,  WRITEABLE,  "Drive Mode"                    ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVE_STATE,     new UTL_GDT_PROPERTY ("DriveState",       GDT_PROPERTY_TYPE_ENUM,  NO_UNITS,  WRITEABLE,  "Drive State"                   ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_DATA,     new UTL_GDT_PROPERTY ("DriverData",    	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Current state of the Driver Data"                   ));    
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_IO,       new UTL_GDT_PROPERTY ("DriverOnOff",      GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Current state of the Driver I/O"                    ));    
    RegisterProperty (DIGITAL_GDT_PR_VIL,             new UTL_GDT_PROPERTY ("VIL",              GDT_PROPERTY_TYPE_DOUBLE,      "V",  WRITEABLE,  "Voltage Input Low"             ));
    RegisterProperty (DIGITAL_GDT_PR_VIH,             new UTL_GDT_PROPERTY ("VIH",              GDT_PROPERTY_TYPE_DOUBLE,      "V",  WRITEABLE,  "Voltage Input High"            ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_MUX_MODE, new UTL_GDT_PROPERTY ("DriverMuxMode",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Driver Mux Mode"               ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_DIFF_MODE, new UTL_GDT_PROPERTY ("DriverDiffMode",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Driver Differential Mode"               ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE, new UTL_GDT_PROPERTY ("DriverMasterSlave",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Driver Mux/Diff Pin Association"               ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_MUX_CHANNEL,  new UTL_GDT_PROPERTY ("DriverMuxChannel",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Driver Mux/Diff Pin set"               ));

    RegisterProperty (DIGITAL_GDT_PR_DRIVER_LJC_DDS,       new UTL_GDT_PROPERTY ("LJCDDSFreq",   GDT_PROPERTY_TYPE_STRING,NO_UNITS, WRITEABLE,  "LJC DDS clock generator frequency" ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_LJC_DIV,       new UTL_GDT_PROPERTY ("LJCDivider",   GDT_PROPERTY_TYPE_STRING,NO_UNITS, WRITEABLE,  "LJC clock divider"                 ));
    RegisterProperty (DIGITAL_GDT_PR_MSP_FRAME_LGTH,       new UTL_GDT_PROPERTY ("USEQFrame", GDT_PROPERTY_TYPE_UINT, NO_UNITS,true,"Length of Frame loop, where MSPG exits after N*LGTH cycles" ) );

    // Comparator Block       
    RegisterProperty (DIGITAL_GDT_PR_COMPARE_MODE,    new UTL_GDT_PROPERTY ("CompareMode",      GDT_PROPERTY_TYPE_ENUM,  NO_UNITS,  WRITEABLE,  "Compare Mode"                  ));
    RegisterProperty (DIGITAL_GDT_PR_VOL,             new UTL_GDT_PROPERTY ("VOL",              GDT_PROPERTY_TYPE_DOUBLE,      "V",  WRITEABLE,  "Voltage Output Low"            ));
    RegisterProperty (DIGITAL_GDT_PR_VOH,             new UTL_GDT_PROPERTY ("VOH",              GDT_PROPERTY_TYPE_DOUBLE,      "V",  WRITEABLE,  "Voltage Output High"           ));
    RegisterProperty (DIGITAL_GDT_PR_CMP_MUX_MODE, 	new UTL_GDT_PROPERTY ("CmpMuxMode",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Comparator Mux Mode"               ));
    RegisterProperty (DIGITAL_GDT_PR_CMP_DIFF_MODE, new UTL_GDT_PROPERTY ("CmpDiffMode",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Comparator Differential Mode"               ));
    RegisterProperty (DIGITAL_GDT_PR_CMP_MASTER_SLAVE, new UTL_GDT_PROPERTY ("CmpMasterSlave",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Comparator Mux/Diff Pin Association"               ));
    RegisterProperty (DIGITAL_GDT_PR_CMP_MUX_CHANNEL, new UTL_GDT_PROPERTY ("CmpMuxChannel",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Comparator Mux/Diff Pin set"               ));
    RegisterProperty (DIGITAL_GDT_PR_CMP_DIFF_CHANNEL,      new UTL_GDT_PROPERTY ("CmpDiffChannel",     GDT_PROPERTY_TYPE_STRING,     NO_UNITS,  WRITEABLE,  "Other Channel for Differential Compare"      ));
    RegisterProperty (DIGITAL_GDT_PR_COMPARE_STATE,        new UTL_GDT_PROPERTY ("CompareState",	GDT_PROPERTY_TYPE_ENUM,NO_UNITS,  WRITEABLE,  "Compare State"           ));
    RegisterProperty (DIGITAL_GDT_PR_HIGH_CMP_STATE,   new UTL_GDT_PROPERTY ("HighCmpState",	GDT_PROPERTY_TYPE_ENUM,NO_UNITS,  WRITEABLE,  "Current state of High Comparator"           ));
    RegisterProperty (DIGITAL_GDT_PR_LOW_CMP_STATE,    new UTL_GDT_PROPERTY ("LowCmpState",	GDT_PROPERTY_TYPE_ENUM,NO_UNITS,  WRITEABLE,  "Current state of Low Comparator"           ));

    // Loads Block       
    RegisterProperty (DIGITAL_GDT_PR_LOAD_MODE,       new UTL_GDT_PROPERTY ("LoadMode",         GDT_PROPERTY_TYPE_ENUM,  NO_UNITS,  WRITEABLE,  "Load Mode"                     ));
    RegisterProperty (DIGITAL_GDT_PR_VREF,            new UTL_GDT_PROPERTY ("VREF",             GDT_PROPERTY_TYPE_DOUBLE,      "V",  WRITEABLE,  "Voltage Reference"             ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_VTT,      new UTL_GDT_PROPERTY ("DriverVTTOnOff",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Current state of VTT Driver"             ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_RLOAD,    new UTL_GDT_PROPERTY ("DriverRloadOnOff",	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Current state of Rload Driver"           ));
    RegisterProperty (DIGITAL_GDT_PR_RLV_USER,        new UTL_GDT_PROPERTY ("RloadValue",   	GDT_PROPERTY_TYPE_DOUBLE, "Ohm",  WRITEABLE,  "Driver Resistive Load Value"                     ));
    RegisterProperty (DIGITAL_GDT_PR_IOH,	new UTL_GDT_PROPERTY ("IOH",                    GDT_PROPERTY_TYPE_DOUBLE,        "A",  WRITEABLE,  "Current Output Low"                          ));
    RegisterProperty (DIGITAL_GDT_PR_IOL,	new UTL_GDT_PROPERTY ("IOL",                    GDT_PROPERTY_TYPE_DOUBLE,        "A",  WRITEABLE,  "Current Output High"                         ));
    RegisterProperty (DIGITAL_GDT_PR_VCL,	new UTL_GDT_PROPERTY ("VCL",                    GDT_PROPERTY_TYPE_DOUBLE,        "V",  WRITEABLE,  "Voltage Clamp Low"                           ));
    RegisterProperty (DIGITAL_GDT_PR_VCH,	new UTL_GDT_PROPERTY ("VCH",                    GDT_PROPERTY_TYPE_DOUBLE,        "V",  WRITEABLE,  "Voltage Clamp High"                          ));
    RegisterProperty (DIGITAL_GDT_PR_DRIVER_PGL,      new UTL_GDT_PROPERTY ("PGLOnOff",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Current state of Programmable Load circuit"             ));
    RegisterProperty (DIGITAL_GDT_PR_50_OHM_TERM_MODE,	new UTL_GDT_PROPERTY ("TermMode",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Vtt"             ));
    //RegisterProperty (DIGITAL_GDT_PR_CLAMP_STATUS,	new UTL_GDT_PROPERTY ("ClampStatus",  	GDT_PROPERTY_TYPE_STRING,NO_UNITS,  WRITEABLE,  "Clamps enable/disable"             ));

    // Common Block
    //RegisterProperty (DIGITAL_GDT_PR_DCL_STATE,	 new UTL_GDT_PROPERTY ("DCLState",  	GDT_PROPERTY_TYPE_ENUM,NO_UNITS,  WRITEABLE,  "Current state of DCL"             ));
    //RegisterProperty (DIGITAL_GDT_PR_PPMU_STATE, new UTL_GDT_PROPERTY ("PPMUState",  	GDT_PROPERTY_TYPE_ENUM,NO_UNITS,  WRITEABLE,  "Current state of PPMU"             ));
    RegisterProperty (DIGITAL_GDT_PR_DCL_RELAY,	 new UTL_GDT_PROPERTY ("DCLRelay",  	GDT_PROPERTY_TYPE_BOOLEAN,NO_UNITS,  WRITEABLE,  "DCL Relay Open/Close"             ));
    RegisterProperty (DIGITAL_GDT_PR_COMBO_DCL_RELAY,	 new UTL_GDT_PROPERTY ("ComboDCLRelay",  	GDT_PROPERTY_TYPE_BOOLEAN,NO_UNITS,  WRITEABLE,  "DCL Relay Open/Close"             ));
    RegisterProperty (DIGITAL_GDT_PR_ABUS_RELAY,	 new UTL_GDT_PROPERTY ("ABUSRelay",  	GDT_PROPERTY_TYPE_BOOLEAN,NO_UNITS,  READ_ONLY,  "ABUS Relay Open/Close"             ));
    RegisterProperty (DIGITAL_GDT_PR_PPMU_RELAY,	 new UTL_GDT_PROPERTY ("PPMURelay",  	GDT_PROPERTY_TYPE_BOOLEAN,NO_UNITS,  READ_ONLY,  "PPMU Relay Open/Close"             ));
    RegisterProperty (DIGITAL_GDT_PR_COMBO_PPMU_RELAY,	 new UTL_GDT_PROPERTY ("ComboPPMURelay",  	GDT_PROPERTY_TYPE_BOOLEAN,NO_UNITS,  READ_ONLY,  "PPMU / DCL Force Relay"));
    RegisterProperty (DIGITAL_GDT_PR_DUT_RELAY,          new UTL_GDT_PROPERTY ("DUT Relay",     GDT_PROPERTY_TYPE_BOOLEAN,NO_UNITS,  READ_ONLY,  "ABUS Relay Open/Close"             ));
    RegisterProperty (DIGITAL_GDT_PR_DCL_STATE,          new UTL_GDT_PROPERTY ("DCL State",              GDT_PROPERTY_TYPE_ENUM, NO_UNITS,  WRITEABLE,   "Active:  can change the state of the DUT\nPassive: cannot change the state of the DUT" ) );
    RegisterProperty (DIGITAL_GDT_PR_PPMU_STATE,         new UTL_GDT_PROPERTY ("PPMU State",             GDT_PROPERTY_TYPE_ENUM, NO_UNITS,  WRITEABLE,   "Active:  can change the state of the DUT\nPassive: cannot change the state of the DUT" ) );
    RegisterProperty (DIGITAL_GDT_PR_CONNECT_STATE,     new UTL_GDT_PROPERTY ("ConnectState",   GDT_PROPERTY_TYPE_ENUM,  NO_UNITS,  WRITEABLE,  "Connect State"                   ));
    InitializeSpecific();

	// Create and register an operation. Again, the ID is passed to the constructor.
    RegisterOperation (DIGITAL_GDT_OP_MEASURE_CMPSTATE,		new UTL_GDT_OPERATION ( "Measure Immed" ) );

    return 0;
}


//----------------------------------------------------------------------------------

void UTL_DIGITAL_GDT_Instrument::InitializeSpecific ()
{
    RegisterPanel ("digital", DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL ( "GDT_DIGITAL_Link", "DIGITAL_general.xml", "DIGITAL", GetHardwareType())); 

    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    0,  "DIGITAL_DRV_MODE_PATTERN",  DIGITAL_DRV_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    1,  "DIGITAL_DRV_MODE_LOW",      DIGITAL_DRV_MODE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    2,  "DIGITAL_DRV_MODE_HIGH",     DIGITAL_DRV_MODE_HIGH);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    3,  "DIGITAL_DRV_MODE_OFF",      DIGITAL_DRV_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    4,  "DIGITAL_DRV_MODE_ON",       DIGITAL_DRV_MODE_ON);

    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   0,  "DIGITAL_DRV_STATE_OFF",     DIGITAL_DRV_STATE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   1,  "DIGITAL_DRV_STATE_LOW",     DIGITAL_DRV_STATE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   2,  "DIGITAL_DRV_STATE_HIGH",    DIGITAL_DRV_STATE_HIGH);

    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  0,  "DIGITAL_CMP_MODE_PATTERN",  DIGITAL_CMP_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  1,  "DIGITAL_CMP_MODE_MASK",     DIGITAL_CMP_MODE_MASK);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  2,  "DIGITAL_CMP_MODE_ACTIVE",   DIGITAL_CMP_MODE_ACTIVE);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  3,  "DIGITAL_CMP_MODE_FLOAT",    DIGITAL_CMP_MODE_FLOAT);

    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     0,  "DIGITAL_LD_MODE_ACTIVE_LOAD", DIGITAL_LD_MODE_ACTIVE_LOAD);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     1,  "DIGITAL_LD_MODE_OFF",         DIGITAL_LD_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     2,  "DIGITAL_LD_MODE_VTT",         DIGITAL_LD_MODE_VTT);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     3,  "DIGITAL_LD_MODE_HVTT",        DIGITAL_LD_MODE_HVTT);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     4,  "DIGITAL_LD_MODE_RLOAD",       DIGITAL_LD_MODE_RLOAD);

    LoadEnum (DIGITAL_GDT_PR_CONNECT_STATE,   0,  "CONNECT_ON",     CONNECT_ON);
    LoadEnum (DIGITAL_GDT_PR_CONNECT_STATE,   1,  "CONNECT_OFF",    CONNECT_OFF);
}


UTL_DIGITAL_GDT_Instrument::DRIVER_DATA UTL_DIGITAL_GDT_Instrument::GetDriverData (SITE site, int pin,
                                                       const DigitalDrvModeM1D &drive_mode, const DigitalDrvStateM1D &drive_state, 
                                                       const DigitalPatternStatusM &pattern_status)
{
    DRIVER_DATA data;
    //
    // if the mode is forced, get data and I/O from the mode
    switch (drive_mode[ site ][ pin ])
    {
    case DIGITAL_DRV_MODE_ON:      data = DRIVER_DATA_UNKNOWN; break;
    case DIGITAL_DRV_MODE_OFF:     data = DRIVER_DATA_UNKNOWN; break;
    case DIGITAL_DRV_MODE_LOW:     data = DRIVER_DATA_LOW;     break;
    case DIGITAL_DRV_MODE_HIGH:    data = DRIVER_DATA_HIGH;    break;
    case DIGITAL_DRV_MODE_PATTERN: 
        //
        // if the mode is pattern controlled, check to see if a pattern is running
        switch (pattern_status[site])
        {
        case DIGITAL_PATTERN_RUNNING: 
        case DIGITAL_PATTERN_KAP:     data = DRIVER_DATA_BUSY;    break;
      	// value -1 is unreachable, and GCC 4.3 and higher barks on it 
	 //case -1:                      data = DRIVER_DATA_UNKNOWN; break;
        default:
            // if the pattern is not running, get the drive state
            {
                switch (drive_state[ site ][ pin ])
                {
                case DIGITAL_DRV_STATE_OFF:  data = DRIVER_DATA_UNKNOWN; break;
                case DIGITAL_DRV_STATE_LOW:  data = DRIVER_DATA_LOW;     break;
                case DIGITAL_DRV_STATE_HIGH: data = DRIVER_DATA_HIGH;    break;
                default:                     data = DRIVER_DATA_UNKNOWN; break;
                }
            }
        }
    }
    return data;
}


UTL_DIGITAL_GDT_Instrument::DRIVER_IO UTL_DIGITAL_GDT_Instrument::GetDriverIo (SITE site, int pin, 
                                                       const DigitalDrvModeM1D &drive_mode, const DigitalDrvStateM1D &drive_state, 
                                                       const DigitalPatternStatusM &pattern_status)
{
    DRIVER_IO io;
    //
    // if the mode is forced, get io and I/O from the mode
    switch (drive_mode[ site ][ pin ])
    {
    case DIGITAL_DRV_MODE_ON:      io = DRIVER_IO_ON;  break;
    case DIGITAL_DRV_MODE_OFF:     io = DRIVER_IO_OFF; break;
    case DIGITAL_DRV_MODE_LOW:     io = DRIVER_IO_ON;  break;
    case DIGITAL_DRV_MODE_HIGH:    io = DRIVER_IO_ON;  break;
    case DIGITAL_DRV_MODE_PATTERN: 
        //
        // if the mode is pattern controlled, check to see if a pattern is running
        switch (pattern_status[site])
        {
        case DIGITAL_PATTERN_RUNNING: 
        case DIGITAL_PATTERN_KAP:     io = DRIVER_IO_BUSY;    break;
       // Value -1 is unreachable so GCC 4.3 and higher barks on it 
	//case -1:                      io = DRIVER_IO_UNKNOWN; break;
        default:
            // if the pattern is not running, get the drive state
            {
                switch (drive_state[ site ][ pin ])
                {
                case DIGITAL_DRV_STATE_OFF:  io = DRIVER_IO_OFF;     break;
                case DIGITAL_DRV_STATE_LOW:  io = DRIVER_IO_ON;      break;
                case DIGITAL_DRV_STATE_HIGH: io = DRIVER_IO_ON;      break;
                default:                     io = DRIVER_IO_UNKNOWN; break;
                }
            }
        }
    }
    return io;
}


//----------------------------------------------------------------------------------

void UTL_DIGITAL_GDT_Instrument::GetProperties (const PinML& pins)
{

    // DCL Levels
    if (PropertyExists (DIGITAL_GDT_PR_VIL))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_VIL, pins, UTL::DIGITAL.GetVil (pins));
    if (PropertyExists (DIGITAL_GDT_PR_VIH))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_VIH, pins, UTL::DIGITAL.GetVih (pins));
    if (PropertyExists (DIGITAL_GDT_PR_VOL))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_VOL, pins, UTL::DIGITAL.GetVol (pins));
    if (PropertyExists (DIGITAL_GDT_PR_VOH))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_VOH, pins, UTL::DIGITAL.GetVoh (pins));
    if (PropertyExists (DIGITAL_GDT_PR_VREF))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_VREF, pins, UTL::DIGITAL.GetVref (pins));
    if (PropertyExists (DIGITAL_GDT_PR_RLV_USER))
        SetPropertyValueFloatM1D (DIGITAL_GDT_PR_RLV_USER, pins, UTL::DIGITAL.GetRlv (pins));
    if (PropertyExists (DIGITAL_GDT_PR_IOL))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_IOL, pins, UTL::DIGITAL.GetIol (pins));
    if (PropertyExists (DIGITAL_GDT_PR_IOH))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_IOH, pins, UTL::DIGITAL.GetIoh (pins));
    if (PropertyExists (DIGITAL_GDT_PR_VCL))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_VCL, pins, UTL::DIGITAL.GetVcl (pins));
    if (PropertyExists (DIGITAL_GDT_PR_VCH))
	SetPropertyValueFloatM1D (DIGITAL_GDT_PR_VCH, pins, UTL::DIGITAL.GetVch (pins));

    if (PropertyExists(DIGITAL_GDT_PR_DRIVER_MUX_MODE) 	    	|| PropertyExists(DIGITAL_GDT_PR_DRIVER_DIFF_MODE) || 
        PropertyExists(DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE)	|| PropertyExists(DIGITAL_GDT_PR_DRIVER_MUX_CHANNEL) ||
        PropertyExists(DIGITAL_GDT_PR_CMP_MUX_MODE) 		|| PropertyExists(DIGITAL_GDT_PR_CMP_DIFF_MODE) ||
	PropertyExists(DIGITAL_GDT_PR_CMP_MASTER_SLAVE) 	|| PropertyExists(DIGITAL_GDT_PR_CMP_MUX_CHANNEL) ||
	PropertyExists(DIGITAL_GDT_PR_CMP_DIFF_CHANNEL))
    {
        //
        // calculate MuxMode, DiffMode and Pin Association per pin
	PatternSetup patternSetup = RunTime.GetActivePatternSetup();
	PinML	patternPins;
	
	if (patternSetup.Valid()){
		patternPins = patternSetup.GetPatternPins();
	}

	utl_IPinML utlPins = UTL_GetInternalPinML(pins);
        int npins = pins.GetNumPins();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
		PinML   primaryPin;
		std::string partnerPinName;
		std::string diffPinName;
		utl_PinSRec pinRec = utlPins.GetPinRec(*siter, pIdx);
		const LTXC::Core::ResourceItem& resourceItem = pinRec.GetTesterBusResourceItem();
		const std::set<std::string>& isPrimaryStringSet = resourceItem.getAttribute("pinIsPrimary");
		const std::set<std::string>& partnerPinStringSet = resourceItem.getAttribute("partnerPin");
		bool isPrimary = (*(isPrimaryStringSet.begin()) == "true");

		// find partner pin info.
		std::string partnerPinString = *(partnerPinStringSet.begin());
		bool valid = false;
		// lookup partner resource by name
		LTXC::Core::Resource partnerResource(partnerPinString, &valid);
		if (valid && !partnerResource.empty()) {
                    const LTXC::Core::ResourceItem& partnerResourceItem = partnerResource.getFirstResourceItem();
                    std::string resName = partnerResourceItem.getName();
                    int pos = resName.rfind('.');
                    partnerPinName = resName.substr(0, pos);

                }
		if( !isPrimary ) {
                    primaryPin = PinML(partnerPinName.c_str());
		    diffPinName = pinRec.GetPinName();
                }
                else  {
		    primaryPin = PinML(pins[pIdx]);
		    diffPinName = partnerPinName;
                }

		PinModeInfo pmInfo;
		PinmodeMuxS  mux_mode(PMMUX_NOT_DEFINED);
		PinmodeDiffS diff_mode(PMDIF_NOT_DEFINED);

   		if (patternPins.ValidGroup()){
		    if ( primaryPin <= patternPins) {
                        pmInfo = patternSetup.GetPinmodeInfo(primaryPin);
				mux_mode = pmInfo.Mux[*siter];
				diff_mode = pmInfo.Diff[*siter];
			}
		}
                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_MUX_MODE))
                {
                    switch (mux_mode)
                    {
                    case PMMUX_NONE:           SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MUX_MODE,     pIdx, *siter, "None" ); break;
                    case PMMUX_DUAL:           SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MUX_MODE,     pIdx, *siter, "Dual" ); break;
                    case PMMUX_QUAD: 	       SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MUX_MODE,     pIdx, *siter, "Quad" ); break;
                    case PMMUX_NOT_DEFINED:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MUX_MODE,     pIdx, *siter, "Not Defined" ); break;
                    }
                }
                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_DIFF_MODE))
                {
                    switch (diff_mode)
                    {
                    case PMDIF_NONE:           SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DIFF_MODE,     pIdx, *siter, "Disabled" ); break;
                    case PMDIF_BIDIRECT:       SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DIFF_MODE,     pIdx, *siter, "Enabled" ); break;
                    case PMDIF_IN: 	       SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DIFF_MODE,     pIdx, *siter, "Enabled" ); break;
                    case PMDIF_OUT: 	       SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DIFF_MODE,     pIdx, *siter, "Disabled" ); break;
                    case PMDIF_NOT_DEFINED:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DIFF_MODE,     pIdx, *siter, "Not Defined" ); break;
                    }
                }

                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE))
                {
		    if ( mux_mode==PMMUX_QUAD || mux_mode==PMMUX_DUAL || diff_mode==PMDIF_BIDIRECT || diff_mode==PMDIF_IN) {
                        if ( isPrimary ) {
			SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE,     pIdx, *siter, "Master to:" );
		    }
                        else {
			SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE,     pIdx, *siter, "Slave to:" );
		    }
                    }
                    else {
			SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE,     pIdx, *siter, "" );
		    }
                }

                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_MUX_CHANNEL))
                {	
		    char buff[80] = "";
		    if (mux_mode==PMMUX_DUAL || diff_mode==PMDIF_BIDIRECT || diff_mode==PMDIF_IN){
			if ( !partnerPinName.empty()) {
			    sprintf(buff, "%s", partnerPinName.c_str());
			}
		    }

		    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_MUX_CHANNEL,     pIdx, *siter, buff );
                }

                if (PropertyExists(DIGITAL_GDT_PR_CMP_MUX_MODE))
                {
                    switch (mux_mode)
                    {
                    case PMMUX_NONE:           SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MUX_MODE,     pIdx, *siter, "None" ); break;
                    case PMMUX_DUAL:           SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MUX_MODE,     pIdx, *siter, "Dual" ); break;
                    case PMMUX_QUAD: 	       SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MUX_MODE,     pIdx, *siter, "Quad" ); break;
                    case PMMUX_NOT_DEFINED:    SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MUX_MODE,     pIdx, *siter, "Not Defined" ); break;
                    }
                }

                if (PropertyExists(DIGITAL_GDT_PR_CMP_DIFF_MODE))
                {
                    switch (diff_mode)
                    {
                    case PMDIF_NONE:           SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_DIFF_MODE,     pIdx, *siter, "Disabled" ); break;
                    case PMDIF_BIDIRECT:       SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_DIFF_MODE,     pIdx, *siter, "Enabled" ); break;
                    case PMDIF_IN: 	       SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_DIFF_MODE,     pIdx, *siter, "Disabled" ); break;
                    case PMDIF_OUT: 	       SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_DIFF_MODE,     pIdx, *siter, "Enabled" ); break;
                    case PMDIF_NOT_DEFINED:    SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_DIFF_MODE,     pIdx, *siter, "Not Defined" ); break;
                    }
                }

                if (PropertyExists(DIGITAL_GDT_PR_CMP_MASTER_SLAVE))
                {
		    if ( mux_mode==PMMUX_QUAD || mux_mode==PMMUX_DUAL || diff_mode==PMDIF_BIDIRECT || diff_mode==PMDIF_OUT) {
			if ( isPrimary ) {
			SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MASTER_SLAVE,     pIdx, *siter, "Master to:" );
		    }
			else {
			SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MASTER_SLAVE,     pIdx, *siter, "Slave to:" );
		    }
		    }
		    else {
			SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MASTER_SLAVE,     pIdx, *siter, "");
		    }
                }

                if (PropertyExists(DIGITAL_GDT_PR_CMP_MUX_CHANNEL))
                {	
		    char buff[80] = "";

		    if (mux_mode==PMMUX_DUAL || diff_mode==PMDIF_BIDIRECT || diff_mode==PMDIF_OUT){
			if ( !partnerPinName.empty()) {
				sprintf(buff, "%s", partnerPinName.c_str());
			}
		    }

		    SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_MUX_CHANNEL,     pIdx, *siter, buff );
                }

                if (PropertyExists(DIGITAL_GDT_PR_CMP_DIFF_CHANNEL))
                {	
		    char buff[80] = "";

		    if (diff_mode==PMDIF_BIDIRECT || diff_mode==PMDIF_OUT){
			if ( !diffPinName.empty()) {
			    sprintf(buff, "%s", diffPinName.c_str());
			}
		    }

		    SetPropertyValueStringS (DIGITAL_GDT_PR_CMP_DIFF_CHANNEL,     pIdx, *siter, buff );
                }

            }	// pins
        }	// site
    }

    // LJC mode for GX instrument
    
    if (PropertyExists(DIGITAL_GDT_PR_DRIVER_LJC_DDS) || PropertyExists(DIGITAL_GDT_PR_DRIVER_LJC_DIV))
    {
        int npins = pins.GetNumPins();
        FloatM1D LJCDDS(npins);
        UnsignedM1D LJCclockDiv(npins);
        BoolM1D LJCConnect(npins);
        UTL_DigitalLJCModeStruct LJCStruct(LJCDDS, LJCclockDiv, LJCConnect);
        UTL_PROPERTY_MANAGER *DigPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
        DigPropMan->GetProperty(DIGITAL_PR_LJC_MODE, pins, LJCStruct);

        char buff[80] = "";
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
          for (int pIdx = 0; pIdx < npins; pIdx++)
          {
            bool ljcCon = LJCConnect[*siter][pIdx]; 
            if (ljcCon) { 
              double ddsfreq = LJCDDS[*siter][pIdx]/1e6;
              sprintf(buff, "LJC DDS Freq: %3.0fMhz",ddsfreq);
              SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_LJC_DDS,pIdx, *siter, buff);
              sprintf(buff, "LJC  Divider: %d",LJCclockDiv[*siter][pIdx]);
              SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_LJC_DIV,pIdx, *siter, buff);
            }
            else
            {
              SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_LJC_DDS,pIdx, *siter, "");
              SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_LJC_DIV,pIdx, *siter, "");
            }
          }
      }
    }

    if (PropertyExists(DIGITAL_GDT_PR_MSP_FRAME_LGTH) )
    {
        int npins = pins.GetNumPins();
        UnsignedM1D FrameLength(npins);
        UTL_PROPERTY_MANAGER *DigPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
        DigPropMan->GetProperty(DIGITAL_PR_MSP_FRAME_LGTH, pins, FrameLength);
        SetPropertyValueUnsignedM1D (DIGITAL_GDT_PR_MSP_FRAME_LGTH, pins, FrameLength);
    }
 
    // DCL Modes
    DigitalDrvStateM1D drive_state;
    DigitalDrvModeM1D drive_mode;
    DigitalLoadModeM1D load_mode;
    DigitalPatternStatusM pattern_status;
    if (PropertyExists(DIGITAL_GDT_PR_DRIVE_STATE) || PropertyExists(DIGITAL_GDT_PR_DRIVER_DATA) || 
        PropertyExists(DIGITAL_GDT_PR_DRIVER_IO) || PropertyExists(DIGITAL_GDT_PR_DRIVER_RLOAD) ||
	PropertyExists(DIGITAL_GDT_PR_DRIVER_VTT) || PropertyExists(DIGITAL_GDT_PR_DRIVER_PGL))
    {
        drive_state = UTL::DIGITAL.GetDriveState(pins);
    }
    if (PropertyExists(DIGITAL_GDT_PR_DRIVE_MODE) || PropertyExists(DIGITAL_GDT_PR_DRIVER_DATA) || 
        PropertyExists(DIGITAL_GDT_PR_DRIVER_IO) || PropertyExists(DIGITAL_GDT_PR_DRIVER_RLOAD) ||
	PropertyExists(DIGITAL_GDT_PR_DRIVER_VTT) || PropertyExists(DIGITAL_GDT_PR_DRIVER_PGL))
    {
        drive_mode = UTL::DIGITAL.GetDriveMode(pins);
    }
    if (PropertyExists(DIGITAL_GDT_PR_LOAD_MODE) || PropertyExists(DIGITAL_GDT_PR_DRIVER_VTT) ||
        PropertyExists(DIGITAL_GDT_PR_DRIVER_RLOAD) || PropertyExists(DIGITAL_GDT_PR_50_OHM_TERM_MODE) || 
        PropertyExists(DIGITAL_GDT_PR_DRIVER_PGL ))
    {
        load_mode = UTL::DIGITAL.GetLoadMode(pins);
    }
    if (PropertyExists(DIGITAL_GDT_PR_DRIVER_DATA) || PropertyExists(DIGITAL_GDT_PR_DRIVER_IO) || 
        PropertyExists(DIGITAL_GDT_PR_DRIVER_RLOAD))
    {
        UTL::DIGITAL.ReadPatternStatus (pattern_status, (UTL::DIGITAL_PATTERN_STATUS)-1); // -1 so we know we're in simulation mode
    }
    if (PropertyExists(DIGITAL_GDT_PR_DRIVE_MODE)) {
	SetPropertyValueIntM1D (DIGITAL_GDT_PR_DRIVE_MODE, pins, drive_mode);
    }
    if (PropertyExists(DIGITAL_GDT_PR_DRIVE_STATE)) {
	SetPropertyValueIntM1D (DIGITAL_GDT_PR_DRIVE_STATE, pins, drive_state);
    }
    if (PropertyExists(DIGITAL_GDT_PR_COMPARE_MODE)) {
	DigitalCmpModeM1D compare_mode = UTL::DIGITAL.GetCompareMode(pins);
	SetPropertyValueIntM1D (DIGITAL_GDT_PR_COMPARE_MODE, pins, compare_mode);
    }   
    if (PropertyExists(DIGITAL_GDT_PR_COMPARE_STATE) || PropertyExists(DIGITAL_GDT_PR_HIGH_CMP_STATE) || PropertyExists(DIGITAL_GDT_PR_LOW_CMP_STATE))
    {        
        UTL_PROPERTY_MANAGER *DigPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);

        DigitalCmpStateM1D cmpState(pins.GetNumPins());
        UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> highCmpState(pins.GetNumPins());
        UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> lowCmpState(pins.GetNumPins()); 
        UTL_MEAS_CMP_STATE_STRUCT measCmpState(cmpState, highCmpState, lowCmpState); 
        DigPropMan->ReadProperty(DIGITAL_PR_MEAS_CMP_STATE, pins, measCmpState);

        if (PropertyExists(DIGITAL_GDT_PR_COMPARE_STATE))
            SetPropertyValueIntM1D (DIGITAL_GDT_PR_COMPARE_STATE, pins, cmpState);
        if (PropertyExists(DIGITAL_GDT_PR_HIGH_CMP_STATE))
            SetPropertyValueIntM1D (DIGITAL_GDT_PR_HIGH_CMP_STATE, pins, highCmpState);
        if (PropertyExists(DIGITAL_GDT_PR_LOW_CMP_STATE))            
            SetPropertyValueIntM1D (DIGITAL_GDT_PR_LOW_CMP_STATE,  pins, lowCmpState);        
    }    

    if (PropertyExists(DIGITAL_GDT_PR_LOAD_MODE)) {
	SetPropertyValueIntM1D (DIGITAL_GDT_PR_LOAD_MODE, pins, load_mode);
    }
    if (PropertyExists(DIGITAL_GDT_PR_DRIVER_DATA) || PropertyExists(DIGITAL_GDT_PR_DRIVER_IO) || 
        PropertyExists(DIGITAL_GDT_PR_DRIVER_VTT)  || PropertyExists(DIGITAL_GDT_PR_DRIVER_RLOAD) ||
        PropertyExists(DIGITAL_GDT_PR_50_OHM_TERM_MODE)    || PropertyExists(DIGITAL_GDT_PR_DRIVER_PGL))
    {
        //
        // calculate the driver data, io, VTT, HVTT and rload state per pin
        int npins = pins.GetNumPins();
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                DRIVER_DATA data = GetDriverData(*siter, pIdx,drive_mode,  drive_state, pattern_status);
                DRIVER_IO io = GetDriverIo(*siter, pIdx,drive_mode,  drive_state, pattern_status);
                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_DATA))
                {
                    switch (data)
                    {
                    case DRIVER_DATA_LOW:     SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DATA,     pIdx, *siter, "Low" ); break;
                    case DRIVER_DATA_HIGH:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DATA,     pIdx, *siter, "High" ); break;
                    case DRIVER_DATA_UNKNOWN: SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DATA,     pIdx, *siter, "Unknown" ); break;
                    case DRIVER_DATA_BUSY:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_DATA,     pIdx, *siter, "Busy" ); break;
                    }
                }
                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_IO))
                {
                    switch (io)
                    {
                    case DRIVER_IO_OFF:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_IO,     pIdx, *siter, "Off" ); break;
                    case DRIVER_IO_ON:      SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_IO,     pIdx, *siter, "On" ); break;
                    case DRIVER_IO_UNKNOWN: SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_IO,     pIdx, *siter, "Unknown" ); break;
                    case DRIVER_IO_BUSY:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_IO,     pIdx, *siter, "Busy" ); break;
                    }
                }
                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_VTT))
                {
                    if (load_mode[ *siter ][ pIdx ] == DIGITAL_LD_MODE_VTT)
                        switch (io)
                        {
                        case DRIVER_IO_OFF:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_VTT,     pIdx, *siter, "On" ); break;
                        case DRIVER_IO_ON:      SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_VTT,     pIdx, *siter, "Off" ); break;
                        case DRIVER_IO_UNKNOWN: SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_VTT,     pIdx, *siter, "Unknown" ); break;
                        case DRIVER_IO_BUSY:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_VTT,     pIdx, *siter, "Busy" ); break;
                        }
                    else
                        SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_VTT, pIdx, *siter, "Off"); 

                }
                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_RLOAD))
                {
                    if (load_mode[ *siter ][ pIdx ] == DIGITAL_LD_MODE_RLOAD)
                    {
                        switch (io)
                        {
                        case DRIVER_IO_OFF:     SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_RLOAD,     pIdx, *siter, "On" ); break;
                        case DRIVER_IO_ON:      SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_RLOAD,     pIdx, *siter, "Off" ); break;
                        case DRIVER_IO_UNKNOWN: SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_RLOAD,     pIdx, *siter, "Unknown" ); break;
                        case DRIVER_IO_BUSY:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_RLOAD,     pIdx, *siter, "Busy" ); break;
                        }
                    }
                    else
                    {
                        SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_RLOAD, pIdx, *siter, "Off");
                    }            
                }
                if (PropertyExists(DIGITAL_GDT_PR_DRIVER_PGL))
                {
                    if (load_mode[ *siter ][ pIdx ] == DIGITAL_LD_MODE_ACTIVE_LOAD)
                        switch (io)
                        {
                        case DRIVER_IO_OFF:     SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_PGL,     pIdx, *siter, "On" ); break;
                        case DRIVER_IO_ON:      SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_PGL,     pIdx, *siter, "Off" ); break;
                        case DRIVER_IO_UNKNOWN: SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_PGL,     pIdx, *siter, "Unknown" ); break;
                        case DRIVER_IO_BUSY:    SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_PGL,     pIdx, *siter, "Busy" ); break;
                        }
                    else
		    {
                        SetPropertyValueStringS (DIGITAL_GDT_PR_DRIVER_PGL, pIdx, *siter, "Off"); 
		    }
                }

                if (PropertyExists(DIGITAL_GDT_PR_50_OHM_TERM_MODE))
                {
		    if (load_mode[ *siter ][ pIdx ] == DIGITAL_LD_MODE_HVTT)
			SetPropertyValueStringS (DIGITAL_GDT_PR_50_OHM_TERM_MODE, pIdx, *siter, "HVtt"); 
                    else
                        SetPropertyValueStringS (DIGITAL_GDT_PR_50_OHM_TERM_MODE, pIdx, *siter, "Vtt"); 
                }
            }
        }
    }
    if (PropertyExists(DIGITAL_GDT_PR_DCL_RELAY)) 
    {
	ConnectStateM1D relayState = DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT);
        int npins = pins.GetNumPins();
	BoolM1D relayStateBool(npins);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
		if (relayState[siter.GetValue()][pIdx] == CONNECT_ON)
		   relayStateBool[siter.GetValue()][pIdx] = true;
		else
		   relayStateBool[siter.GetValue()][pIdx] = false;
            }
        }
	SetPropertyValueBoolM1D (DIGITAL_GDT_PR_DCL_RELAY, pins, relayStateBool);
    }
    if (PropertyExists(DIGITAL_GDT_PR_COMBO_DCL_RELAY)) 
    {

        int npins = pins.GetNumPins();

	UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	BoolM1D relayStateBool(npins);
	VIPropMan->GetProperty(VI_PR_COMBO_DCL_PPMU_RELAY,  pins,  relayStateBool);

	SetPropertyValueBoolM1D (DIGITAL_GDT_PR_COMBO_DCL_RELAY, pins, relayStateBool);
    }
    if (PropertyExists(DIGITAL_GDT_PR_DCL_STATE))
    {
        int npins = pins.GetNumPins();
	UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	EnumM1D<UTL_VI_DCL_PPMU_STATE> dclStates = EnumM1D<UTL_VI_DCL_PPMU_STATE>(npins);
	// is the HW filter already set for pins?
	VIPropMan->GetProperty(VI_PR_DCL_STATE, pins, dclStates);
	SetPropertyValueIntM1D (DIGITAL_GDT_PR_DCL_STATE, pins, dclStates);
    }
    if (PropertyExists(DIGITAL_GDT_PR_PPMU_STATE))
    {
        int npins = pins.GetNumPins();
	UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	EnumM1D<UTL_VI_DCL_PPMU_STATE> ppmuStates = EnumM1D<UTL_VI_DCL_PPMU_STATE>(npins);
	// is the HW filter already set for pins?
	VIPropMan->GetProperty(VI_PR_PPMU_STATE, pins, ppmuStates);
	SetPropertyValueIntM1D (DIGITAL_GDT_PR_PPMU_STATE, pins, ppmuStates);
    }
    if (PropertyExists(DIGITAL_GDT_PR_ABUS_RELAY)) 
    {
	ConnectStateM1D relayState = DIGITAL.GetConnectState(pins, DIGITAL_ABUS_TO_DUT);
        int npins = pins.GetNumPins();
	BoolM1D relayStateBool(npins);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
		if (relayState[siter.GetValue()][pIdx] == CONNECT_ON)
		   relayStateBool[siter.GetValue()][pIdx] = true;
		else
		   relayStateBool[siter.GetValue()][pIdx] = false;
            }
        }
	SetPropertyValueBoolM1D (DIGITAL_GDT_PR_ABUS_RELAY, pins, relayStateBool);
    }
    if (PropertyExists(DIGITAL_GDT_PR_PPMU_RELAY)) 
    {
        int npins = pins.GetNumPins();

	UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	VIConnectPathM1D connectPathM1D  (pins.GetNumPins());
	VIPropMan->GetProperty(VI_PR_CONNECT_PATH,  pins,  connectPathM1D);

 	BoolM1D relayStateBool(npins);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
		if (connectPathM1D[siter.GetValue()][pIdx] == VI_TO_DUT)
		   relayStateBool[siter.GetValue()][pIdx] = true;
		else
		   relayStateBool[siter.GetValue()][pIdx] = false;
            }
        }
	SetPropertyValueBoolM1D (DIGITAL_GDT_PR_PPMU_RELAY, pins, relayStateBool);
    }
    if (PropertyExists(DIGITAL_GDT_PR_COMBO_PPMU_RELAY)) 
    {
        int npins = pins.GetNumPins();

	UTL_PROPERTY_MANAGER *VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
	VIConnectModeM1D connectModeM1D  (pins.GetNumPins());
	VIPropMan->GetProperty(VI_PR_HS_CONNECT_MODE,  pins,  connectModeM1D);

 	BoolM1D relayStateBool(npins);
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
		if (connectModeM1D[siter.GetValue()][pIdx] == VI_MODE_VM)
		   relayStateBool[siter.GetValue()][pIdx] = true;
		else
		   relayStateBool[siter.GetValue()][pIdx] = false;
            }
        }
	SetPropertyValueBoolM1D (DIGITAL_GDT_PR_COMBO_PPMU_RELAY, pins, relayStateBool);
    }
    if (PropertyExists(DIGITAL_GDT_PR_DUT_RELAY))
    {
        UTL_PROPERTY_MANAGER* VIPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(VI_NAME);
        BoolM1D               relayStateBool(pins.GetNumPins(), false);

        VIPropMan->GetProperty(VI_PR_DUT_RELAY,  pins,  relayStateBool);
        SetPropertyValueBoolM1D (DIGITAL_GDT_PR_DUT_RELAY, pins, relayStateBool);
    }

    if (PropertyExists(DIGITAL_GDT_PR_CONNECT_STATE)) {
	ConnectStateM1D connect_state = UTL::DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT);
	SetPropertyValueIntM1D (DIGITAL_GDT_PR_CONNECT_STATE, pins, connect_state);
    }
}
//----------------------------------------------------------------------------------

void UTL_DIGITAL_GDT_Instrument::CheckProperties (const PinM& pins)
{
}

//----------------------------------------------------------------------------------

void UTL_DIGITAL_GDT_Instrument::ApplyProperties (const PinM& pin)
{
    // DCL Levels
    if ((PropertyExists (DIGITAL_GDT_PR_VIL)) && (PropertyHasNewValue (DIGITAL_GDT_PR_VIL, pin)))
	UTL::DIGITAL.SetVil (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_VIL, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_VIH)) && (PropertyHasNewValue (DIGITAL_GDT_PR_VIH, pin)))
	UTL::DIGITAL.SetVih (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_VIH, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_VOL)) && (PropertyHasNewValue (DIGITAL_GDT_PR_VOL, pin)))
	UTL::DIGITAL.SetVol (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_VOL, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_VOH)) && (PropertyHasNewValue (DIGITAL_GDT_PR_VOH, pin)))
	UTL::DIGITAL.SetVoh (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_VOH, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_VREF)) && (PropertyHasNewValue (DIGITAL_GDT_PR_VREF, pin)))
	UTL::DIGITAL.SetVref (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_VREF, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_RLV_USER)) && (PropertyHasNewValue (DIGITAL_GDT_PR_RLV_USER, pin)))
         UTL::DIGITAL.SetRlv (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_RLV_USER, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_IOL)) && (PropertyHasNewValue (DIGITAL_GDT_PR_IOL, pin)))
	UTL::DIGITAL.SetIol (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_IOL, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_IOH)) && (PropertyHasNewValue (DIGITAL_GDT_PR_IOH, pin)))
	UTL::DIGITAL.SetIoh (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_IOH, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_VCL)) && (PropertyHasNewValue (DIGITAL_GDT_PR_VCL, pin)))
	UTL::DIGITAL.SetVcl (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_VCL, pin));
    if ((PropertyExists (DIGITAL_GDT_PR_VCH)) && (PropertyHasNewValue (DIGITAL_GDT_PR_VCH, pin)))
	UTL::DIGITAL.SetVch (pin, GetPropertyValueFloatM1D (DIGITAL_GDT_PR_VCH, pin));

    // DCL Modes
    if ((PropertyExists (DIGITAL_GDT_PR_DRIVE_MODE)) && (PropertyHasNewValue (DIGITAL_GDT_PR_DRIVE_MODE, pin))) {
	DIGITAL_DRV_MODE drive_mode = (DIGITAL_DRV_MODE)GetPropertyValueIntS (DIGITAL_GDT_PR_DRIVE_MODE, pin);
	UTL::DIGITAL.SetDriveMode (pin, drive_mode);
    }
    if ((PropertyExists(DIGITAL_GDT_PR_DRIVE_STATE)) && (PropertyHasNewValue (DIGITAL_GDT_PR_DRIVE_STATE, pin))) {
	DIGITAL_DRV_STATE drive_state = (DIGITAL_DRV_STATE) GetPropertyValueIntS (DIGITAL_GDT_PR_DRIVE_STATE, pin);
	UTL::DIGITAL.SetDriveState (pin, drive_state);
    }
    if ((PropertyExists(DIGITAL_GDT_PR_COMPARE_MODE)) && (PropertyHasNewValue (DIGITAL_GDT_PR_COMPARE_MODE, pin))) {
	DIGITAL_CMP_MODE compare_mode = (DIGITAL_CMP_MODE) GetPropertyValueIntS (DIGITAL_GDT_PR_COMPARE_MODE, pin);
	UTL::DIGITAL.SetCompareMode (pin, compare_mode);
    }
    if ((PropertyExists(DIGITAL_GDT_PR_LOAD_MODE)) && (PropertyHasNewValue (DIGITAL_GDT_PR_LOAD_MODE, pin))) {
 	DIGITAL_LOAD_MODE load_mode = (DIGITAL_LOAD_MODE) GetPropertyValueIntS (DIGITAL_GDT_PR_LOAD_MODE, pin);
	UTL::DIGITAL.SetLoadMode (pin, load_mode);
    }

    if ((PropertyExists (DIGITAL_GDT_PR_DCL_RELAY)) && (PropertyHasNewValue (DIGITAL_GDT_PR_DCL_RELAY, pin))) {
	BoolS relayState = GetPropertyValueBoolS (DIGITAL_GDT_PR_DCL_RELAY, pin);
	if (relayState == true)
		UTL::DIGITAL.Connect(pin, DIGITAL_DCL_TO_DUT);
	else
		UTL::DIGITAL.Disconnect(pin, DIGITAL_DCL_TO_DUT);
    }
    if ((PropertyExists (DIGITAL_GDT_PR_COMBO_DCL_RELAY)) && (PropertyHasNewValue (DIGITAL_GDT_PR_COMBO_DCL_RELAY, pin))) {
	BoolS relayState = GetPropertyValueBoolS (DIGITAL_GDT_PR_COMBO_DCL_RELAY, pin);
	if (relayState == true)
		UTL::DIGITAL.Connect(pin, DIGITAL_DCL_TO_DUT);
	else
		UTL::DIGITAL.Disconnect(pin, DIGITAL_DCL_TO_DUT);
    }
    if ((PropertyExists(DIGITAL_GDT_PR_CONNECT_STATE)) && (PropertyHasNewValue (DIGITAL_GDT_PR_CONNECT_STATE, pin))) {
	CONNECT_STATE connect_state = (CONNECT_STATE) GetPropertyValueIntS (DIGITAL_GDT_PR_CONNECT_STATE, pin);
	if (connect_state == CONNECT_ON)
		UTL::DIGITAL.Connect (pin, DIGITAL_DCL_TO_DUT);
	else
		UTL::DIGITAL.Disconnect(pin, DIGITAL_DCL_TO_DUT);
    }
}


//----------------------------------------------------------------------------------
//////////////////////////////////////////////////////////////////////////////////
//
// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation
// buttons are only available in the diagrams and those are hardware type
// specific.
//
void UTL_DIGITAL_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
    switch (operation)
    {
    case	DIGITAL_GDT_OP_MEASURE_CMPSTATE:
    {
        if (PropertyExists(DIGITAL_GDT_PR_COMPARE_STATE) || PropertyExists(DIGITAL_GDT_PR_HIGH_CMP_STATE) || 
            PropertyExists(DIGITAL_GDT_PR_LOW_CMP_STATE)) 
        {
            UTL_PROPERTY_MANAGER *DigPropMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);

            DigitalCmpStateM1D cmpState(pins.GetNumPins());
            UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> highCmpState(pins.GetNumPins());
            UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE> lowCmpState(pins.GetNumPins());        
            UTL_MEAS_CMP_STATE_STRUCT measCmpState(cmpState, highCmpState, lowCmpState); 
            DigPropMan->ReadProperty(DIGITAL_PR_MEAS_CMP_STATE, pins, measCmpState);

            if (PropertyExists(DIGITAL_GDT_PR_COMPARE_STATE))
                SetPropertyValueIntM1D (DIGITAL_GDT_PR_COMPARE_STATE, pins, cmpState);
            if (PropertyExists(DIGITAL_GDT_PR_HIGH_CMP_STATE))
                SetPropertyValueIntM1D (DIGITAL_GDT_PR_HIGH_CMP_STATE, pins, highCmpState);
            if (PropertyExists(DIGITAL_GDT_PR_LOW_CMP_STATE))            
                SetPropertyValueIntM1D (DIGITAL_GDT_PR_LOW_CMP_STATE,  pins, lowCmpState);   
        } // property
        break;
    } // DIGITAL_GDT_OP_MEASURE_CMPSTATE
    default:
        break;
    } // switch operation
}

//----------------------------------------------------------------------------------

