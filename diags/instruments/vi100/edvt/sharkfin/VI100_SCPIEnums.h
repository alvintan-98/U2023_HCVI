enum DataEncoding {
    DATA_ENCODING_ASCII,
    DATA_ENCODING_FASTEST,
    DATA_ENCODING_RIB,
    DATA_ENCODING_RPB,
    DATA_ENCODING_FPB,
    DATA_ENCODING_SRI,
    DATA_ENCODING_SRP,
    DATA_ENCODING_SFP,
    DATA_ENCODING_INVALID
};

enum ChannelSource {
    CHANNEL_SRC_CH1,
    CHANNEL_SRC_CH2,
    CHANNEL_SRC_CH3,
    CHANNEL_SRC_CH4,
    CHANNEL_SRC_INVALID
};

enum ChannelCouplingMode {
    CHANNEL_COUPLING_MODE_AC,
    CHANNEL_COUPLING_MODE_DC,
    CHANNEL_COUPLING_MODE_DCREJECT,
    CHANNEL_COUPLING_MODE_INVALID
};

enum DataWidth {
    DATA_WIDTH_1,
    DATA_WIDTH_2,
    DATA_WIDTH_INVALID
};

enum TriggerMode {
    TRIGGER_MODE_AUTO,
    TRIGGER_MODE_NORMAL,
    TRIGGER_MODE_INVALID
};

enum TriggerType {
    TRIGGER_TYPE_EDGE,
    TRIGGER_TYPE_LOGIC,
    TRIGGER_TYPE_PULSE,
    TRIGGER_TYPE_VIDEO,
    TRIGGER_TYPE_INVALID
};

enum TriggerEdgeSlope {
    TRIGGER_EDGE_SLOPE_RISE,
    TRIGGER_EDGE_SLOPE_FALL,
    TRIGGER_EDGE_SLOPE_EITHER,
    TRIGGER_EDGE_SLOPE_INVALID
};

enum TriggerEdgeCouplingMode {
    TRIGGER_EDGE_COUPLING_MODE_AC,
    TRIGGER_EDGE_COUPLING_MODE_DC,
    TRIGGER_EDGE_COUPLING_MODE_HFREJ,
    TRIGGER_EDGE_COUPLING_MODE_LFREJ,
    TRIGGER_EDGE_COUPLING_MODE_NOISEREJ,
    TRIGGER_EDGE_COUPLING_MODE_INVALID
};

enum ImmediateMeasurementType {
    IMMED_MEAS_TYPE_AMPLITUDE,  // Amplitude
    IMMED_MEAS_TYPE_RISE,       // Rise timing
    IMMED_MEAS_TYPE_FALL,       // Fall timing
    IMMED_MEAS_TYPE_POVERSHOOT, // Positive overshoot
    IMMED_MEAS_TYPE_NOVERSHOOT, // Negative overshoot
    IMMED_MEAS_TYPE_FREQUENCY,  // Frequency
    IMMED_MEAS_TYPE_NDUTY,      // Negative duty
    IMMED_MEAS_TYPE_PDUTY       // Positive duty
};

enum Termination {
    TERMINATION_FIFTY,   // Fifty(50ohm)
    TERMINATION_MEG,     // Meg(1Mohm)
    TERMINATION_INVALID
};

enum AfgArbitraryEmemGenerate {
    AFG_ARBITRARY_EMEM_GENERATE_SINE,   // Sine waveform
    AFG_ARBITRARY_EMEM_GENERATE_SQUARE, // Square waveform
    AFG_ARBITRARY_EMEM_GENERATE_PULSE,  // Pulse waveform
    AFG_ARBITRARY_EMEM_GENERATE_RAMP,   // Ramp waveform
    AFG_ARBITRARY_EMEM_GENERATE_NOISE,  // Noise waveform
    AFG_ARBITRARY_EMEM_GENERATE_INVALID
};

enum AfgOutputLoadImpedance {
    AFG_OUTPUT_LOAD_IMPEDANCE_FIFTY, // Fifty impedance
    AFG_OUTPUT_LOAD_IMPEDANCE_HIGHZ, // HighZ impedance
    AFG_OUTPUT_LOAD_IMPEDANCE_INVALID
};

enum ChannelIndex {
    CHANNEL_IDX_CH1,
    CHANNEL_IDX_CH2,
    CHANNEL_IDX_CH3,
    CHANNEL_IDX_CH4,
    CHANNEL_IDX_INVALID
};

enum AfgOutputState {
    AFG_OUTPUT_STATE_OFF,
    AFG_OUTPUT_STATE_ON,
    AFG_OUTPUT_STATE__INVALID
};


namespace EnumMap {

    static const std::map<std::string, TriggerEdgeSlope> TriggerEdgeSlopeMap =
    {
        {"RISE",   TRIGGER_EDGE_SLOPE_RISE},
        {"FALL",   TRIGGER_EDGE_SLOPE_FALL},
        {"EITHER", TRIGGER_EDGE_SLOPE_EITHER}
    };

    static const std::map<std::string, TriggerEdgeCouplingMode> TriggerEdgeCouplingModeMap =
    {
        {"AC",       TRIGGER_EDGE_COUPLING_MODE_AC},
        {"DC",       TRIGGER_EDGE_COUPLING_MODE_DC},
        {"HFREJ",    TRIGGER_EDGE_COUPLING_MODE_HFREJ},
        {"LFREJ",    TRIGGER_EDGE_COUPLING_MODE_LFREJ},
        {"NOISEREJ", TRIGGER_EDGE_COUPLING_MODE_NOISEREJ}
    };

    static const std::map<std::string, TriggerType> TriggerTypeMap =
    {
        {"EDGE", TRIGGER_TYPE_EDGE},
        {"EDGE", TRIGGER_TYPE_LOGIC},
        {"EDGE", TRIGGER_TYPE_PULSE},
        {"EDGE", TRIGGER_TYPE_VIDEO}
    };

    static const std::map<std::string, TriggerMode> TriggerModeMap =
    {
        {"AUTO", TRIGGER_MODE_AUTO},
        {"NORMAL", TRIGGER_MODE_NORMAL}
    };

    static const std::map<std::string, DataEncoding> EncodingMap = 
    {
        {"ASCII",     DATA_ENCODING_ASCII},
        {"FASTEST",   DATA_ENCODING_FASTEST},
        {"RIBINARY",  DATA_ENCODING_RIB},
        {"RPBINARY",  DATA_ENCODING_RPB},
        {"FPBINARY",  DATA_ENCODING_FPB},
        {"SRIBINARY", DATA_ENCODING_SRI},
        {"SRPBINARY", DATA_ENCODING_SRP},
        {"SFPBINARY", DATA_ENCODING_SFP}
    };

    static const std::map<std::string, ChannelSource> ChannelSrcMap = 
    {
        {"CH1", CHANNEL_SRC_CH1},
        {"CH2", CHANNEL_SRC_CH2},
        {"CH3", CHANNEL_SRC_CH3},
        {"CH4", CHANNEL_SRC_CH4}
    };

    static const std::map<std::string, ChannelCouplingMode> ChannelCouplingModeMap =
    {
        {"AC",       CHANNEL_COUPLING_MODE_AC},
        {"DC",       CHANNEL_COUPLING_MODE_DC},
        {"DCREJECT", CHANNEL_COUPLING_MODE_DCREJECT}
    };

    static const std::map<std::string, DataWidth> DataWidthMap = 
    {
        {"1", DATA_WIDTH_1},
        {"2", DATA_WIDTH_2}
    };

    static const std::map<std::string, ImmediateMeasurementType> ImmedMeasTypeMap = 
    {
        {"AMPLITUDE",  IMMED_MEAS_TYPE_AMPLITUDE},
        {"RISE",       IMMED_MEAS_TYPE_RISE},
        {"FALL",       IMMED_MEAS_TYPE_FALL},
        {"POVERSHOOT", IMMED_MEAS_TYPE_POVERSHOOT},
        {"NOVERSHOOT", IMMED_MEAS_TYPE_NOVERSHOOT},
        {"FREQUENCY",  IMMED_MEAS_TYPE_FREQUENCY},
        {"NDUTY",      IMMED_MEAS_TYPE_NDUTY},
        {"PDUTY",      IMMED_MEAS_TYPE_PDUTY},
    };

    static const std::map<std::string, Termination> TerminationMap = 
    {
        {"FIFty", TERMINATION_FIFTY},
        {"MEG", TERMINATION_MEG}
    };

    static const std::map<std::string, AfgArbitraryEmemGenerate> AfgArbitraryEmemGenerateMap = 
    {
        {"SINE",   AFG_ARBITRARY_EMEM_GENERATE_SINE},
        {"SQUARE", AFG_ARBITRARY_EMEM_GENERATE_SQUARE},
        {"PULSE",  AFG_ARBITRARY_EMEM_GENERATE_PULSE},
        {"RAMP",   AFG_ARBITRARY_EMEM_GENERATE_RAMP},
        {"NOISE",  AFG_ARBITRARY_EMEM_GENERATE_NOISE}
    };

    static const std::map<std::string, AfgOutputLoadImpedance> AfgOutputLoadImpedanceMap = 
    {
        {"FIFTY", AFG_OUTPUT_LOAD_IMPEDANCE_FIFTY},
        {"HIGHZ", AFG_OUTPUT_LOAD_IMPEDANCE_HIGHZ}
    };

    static const std::map<std::string, ChannelIndex> ChannelIndexMap = 
    {
        {"1", CHANNEL_IDX_CH1},
        {"2", CHANNEL_IDX_CH2},
        {"3", CHANNEL_IDX_CH3},
        {"4", CHANNEL_IDX_CH4}
    };

    static const std::map<std::string, AfgOutputState> AfgOutputStateMap = 
    {
        {"OFF", AFG_OUTPUT_STATE_OFF},
        {"ON",  AFG_OUTPUT_STATE_ON},
    };
};
