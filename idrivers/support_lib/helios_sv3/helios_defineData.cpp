// *****************************************************************************
// helios_dataset.cpp
// This is the physical driver dataset syntax of the HELIOS.
// *****************************************************************************
#include "manageUserData.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include "manageHwRuntime.h"
#include "config/xseries_hsio/HSIOGlobals.h"

using namespace LTXC;
//-------------------------------------------------------------------------------
namespace {
    // -------------------------------------------------------------
    class HELIOS_PR_DEFINE_DATASET : public UTL_PROPERTY_STRUCT_PINML {
    public:
        HELIOS_PR_DEFINE_DATASET (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_DEFINE_DATASET,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                   UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        // Verify Symbol instructions not used.

        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    // -------------------------------------------------------------
    class HELIOS_PR_DEFINE_SEND_WF : public UTL_PROPERTY_STRUCT_PINML {
    public:
        HELIOS_PR_DEFINE_SEND_WF (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_DEFINE_SEND_WF,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                   UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    // -------------------------------------------------------------
    class HELIOS_PR_SEQUENCE_DEFINE : public UTL_PROPERTY_STRUCT_PINML {
    public:
        HELIOS_PR_SEQUENCE_DEFINE (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_SEQUENCE_DEFINE,
                                       (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                   UTL_PROPERTY_WITHOUT_CACHE |
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    // -------------------------------------------------------------
    class HELIOS_PR_WAVEFORM_CONTROL : public UTL_PROPERTY_STRUCT {
    public:
        HELIOS_PR_WAVEFORM_CONTROL (HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT (UTL_SERDES_PR_WAVEFORM_CONTROL,
                                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY  |
                                                             UTL_PROPERTY_WITHOUT_CACHE |
                                                             UTL_PROPERTY_WITHOUT_VALIDATE |
                                                             UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                             UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        void Write (const UTL_GENERIC_STRUCT&);
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    // -------------------------------------------------------------
    class HELIOS_PR_DATASET_CONTROL : public UTL_PROPERTY_STRUCT {
    public:
        HELIOS_PR_DATASET_CONTROL(HELIOS_DRIVER * heliosDrv) :
            UTL_PROPERTY_STRUCT (UTL_SERDES_PR_DATASET_CONTROL,
                                 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY  |
                                                             UTL_PROPERTY_WITHOUT_CACHE |
                                                             UTL_PROPERTY_WITHOUT_VALIDATE |
                                                             UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                             UTL_PROPERTY_WITHOUT_LOCAL_SS)),
            heliosDriver(heliosDrv)
        {
        }
        void Write (const UTL_GENERIC_STRUCT&);
    private:
        HELIOS_DRIVER *heliosDriver;
    };
}

// ---------------------------------------------------------------------------
namespace {
    bool checkMode(const char *mode, std::ostream &detail) {
        if ((mode == 0) || (mode[0] == 0)) detail<<" No Mode value given.";
        else {
            if (strcasecmp(mode, "Drive")   == 0) return false;
            if (strcasecmp(mode, "Compare") == 0) return false;
            detail<<" Unsupported Mode value: '"<<mode<<"'.";
        }
        detail<<" Mode must be one of: 'Drive, Compare'.";
        return true;
    }

    bool checkLocation(const char *loc, std::ostream &detail) {
        if ((loc == 0) || (loc[0] == 0)) return false; // Defaults to SRam.
        if (strcasecmp(loc, "SRAM") == 0) return false;
        detail<<" Unsupported Location value: '"<<loc<<"'.";
        detail<<" Location must be one of: '<UTL_VOID>, SRAM'.";
        return true;
    }
    bool checkBuiltIn(const char *bltIn, std::ostream &detail) {
        if ((bltIn == 0) || (bltIn[0] == 0)) return false; // Not builtIn 
        if ( (strcasecmp (bltIn, "PRBS5") == 0)    || (strcasecmp (bltIn, "PRBS5_INV") == 0)  ||
             (strcasecmp (bltIn, "PRBS7") == 0)    || (strcasecmp (bltIn, "PRBS7_INV") == 0)  ||
             (strcasecmp (bltIn, "PRBS9") == 0)    || (strcasecmp (bltIn, "PRBS9_INV") == 0)  ||
             (strcasecmp (bltIn, "PRBS11") == 0)   || (strcasecmp (bltIn, "PRBS11_INV") == 0) ||
             (strcasecmp (bltIn, "PRBS13") == 0)   || (strcasecmp (bltIn, "PRBS13_INV") == 0) ||
             (strcasecmp (bltIn, "PRBS15") == 0)   || (strcasecmp (bltIn, "PRBS15_INV") == 0) ||
             (strcasecmp (bltIn, "PRBS21") == 0)   || (strcasecmp (bltIn, "PRBS21_INV") == 0) ||
             (strcasecmp (bltIn, "PRBS23") == 0)   || (strcasecmp (bltIn, "PRBS23_INV") == 0) ||
             (strcasecmp (bltIn, "PRBS31") == 0)   || (strcasecmp (bltIn, "PRBS31_INV") == 0) ||
             (strcasecmp (bltIn, "TOGGLE") == 0)   || (strcasecmp (bltIn, "ALL_ONE") == 0)    ||
             (strcasecmp (bltIn, "ALL_ZERO") == 0) || (strcasecmp (bltIn, "K28_5") == 0) ) {                
            return (false);
        }
        detail<<" Unsupported BuiltIn value: '"<<bltIn<<"'.";
        detail<<" BuiltIn must be one of: 'PRBS5, PRBS7, PRBS9, PRBS11, PRBS13, PRBS15, PRBS21, PRBS23, PRBS31, PRBS5_INV, PRBS7_INV, PRBS9_INV, PRBS11_INV, PRBS13_INV, PRBS15_INV, PRBS21_INV, PRBS23_INV, PRBS31_INV, TOGGLE, ALL_ONE, ALL_ZERO, K28_5'.";
        return true;
    }

    bool checkMultiInstrument(const char* datasetName, const utl_IPinML& pins, std::ostream &detail) {
        bool error = false;
        Helios::DataManager &mgr(Helios::DataManager::Reference());
        Helios::UserWaveform* existingWaveform = mgr.findWaveform(datasetName);
        if (existingWaveform != NULL) {
            // same dataset name exists, check to see if the pins use different instruments types
            utl_IPinML existingPins = existingWaveform->getPins();

            const utl_HWAttr newPinAttr(pins.GetHWTypes());
            const utl_HWAttr existingPinAttr(existingPins.GetHWTypes());
            
            if (newPinAttr != existingPinAttr) {
                detail<<" Mixed instrument resources found in the Dataset. The Dataset pins must all be the same instrument type.\n";
                utl_IPinMLIter pinItr;
                std::map<int, std::vector<std::string>> hwtypeToPins;
                std::map<int, std::vector<std::string>>::iterator hwtypeIter;
                for ( pinItr = pins.Begin(NO_SITES); !pinItr.End() ; pinItr++ ) {
                    StringS pinNameS = pinItr->GetPinName();
                    const char* pinName = (const char*)pinNameS;
                    int hwtype = pinItr->GetHardwareType();
                    hwtypeIter = hwtypeToPins.find(hwtype);
                    if (hwtypeIter == hwtypeToPins.end()) {
                        std::vector<std::string> pinNames;
                        pinNames.push_back(pinName);
                        hwtypeToPins[hwtype] = pinNames;
                    }
                    else {
                        std::vector<std::string>& pinNames  = hwtypeIter->second;
                        pinNames.push_back(pinName);
                    }
                }
                
                for ( pinItr = existingPins.Begin(NO_SITES); !pinItr.End() ; pinItr++ ) {
                    StringS pinNameS = pinItr->GetPinName();
                    const char* pinName = (const char*)pinNameS;
                    int hwtype = pinItr->GetHardwareType();
                    hwtypeIter = hwtypeToPins.find(hwtype);
                    if (hwtypeIter == hwtypeToPins.end()) {
                        std::vector<std::string> pinNames;
                        pinNames.push_back(std::string(pinName));
                        hwtypeToPins[hwtype] = pinNames;
                    }
                    else {
                        std::vector<std::string>& pinNames  = hwtypeIter->second;
                        pinNames.push_back(pinName);
                    }
                }

                UTL_RESOURCE_MANAGER* utl_rs_mgr = UTL_RESOURCE_MANAGER::instance();
                if (utl_rs_mgr != NULL) {
                    for (hwtypeIter = hwtypeToPins.begin(); hwtypeIter != hwtypeToPins.end(); hwtypeIter++) {
                        int hwtype = hwtypeIter->first;
                        std::vector<std::string>& pinNames = hwtypeIter->second;
                        const char* instTypeName = utl_rs_mgr->GetHardwareTypeName(hwtype);
                        detail << "Pins assigned to " << instTypeName << ": ";
                        int pinIndex = 0;
                        for (std::vector<std::string>::iterator pinNameIter = pinNames.begin(); pinNameIter != pinNames.end(); pinNameIter++) {
                            if (pinIndex > 0)
                                detail << ", ";
                            detail << *pinNameIter;
                            pinIndex++;
                        }
                        detail << "\n";
                    }
                }

                return true; // Cannot change / update an existing entry.
            }
        }
        return error;
    }
        

    static void Tokenize(const string& str, vector<string>& tokens, const string& delimiters = " ")
    {
        // Skip delimiters at beginning.
        string::size_type lastPos = str.find_first_not_of(delimiters, 0);
        // Find first "non-delimiter".
        string::size_type pos     = str.find_first_of(delimiters, lastPos);
        // Clear the tokens before filling it
        tokens.clear();

        while ((string::npos != pos) || (string::npos != lastPos)) {
            // Found a token, add it to the vector.
            tokens.push_back(str.substr(lastPos, pos - lastPos));
            // Skip delimiters.  Note the "not_of"
            lastPos = str.find_first_not_of(delimiters, pos);
            // Find next "non-delimiter"
            pos = str.find_first_of(delimiters, lastPos);
        } // while ((string::npos != pos) || ...)
    } // Tokenize ()

    bool checkDatasetInstruct(const char *iList, bool isTx, std::ostream &detail) {
        bool errs(false);

        SerdesWaveletControlSettingsStruct tempSettings;
        SetWaveletSettingsDefaults(tempSettings);

        std::string instructionString ((const char *)iList);
        vector<std::string> tokens;
        Tokenize (instructionString, tokens, " ,"); // Take space and comma as token separator

        int numTokens = tokens.size();
        if (numTokens == 0)
            return errs; // empty instruction set

        for (int ii = 0; ii < numTokens; ii++) {
            const char *tokens_ii_cstr = tokens[ii].c_str();
            const char *tokens_ii_plus_1_cstr = (ii < (numTokens - 1)) ? tokens[ii + 1].c_str() : NULL;
            ii++;

            if (index( tokens_ii_cstr, ':') != NULL) {
                ii--; // no operand to process
            }
            else if ( (strcasecmp (tokens_ii_cstr, "RPT") == 0) || 
                      (strcasecmp (tokens_ii_cstr, "COUNT") == 0) ) {
                errs = false;
            } 
            else if ( (strcasecmp (tokens_ii_cstr, "JITTER") == 0) || 
                      (strcasecmp (tokens_ii_cstr, "TRACK") == 0)  || 
                      (strcasecmp (tokens_ii_cstr, "EYEMASK") == 0) ) {
                if ( (strcasecmp (tokens_ii_plus_1_cstr, "ON") == 0) || (strcasecmp (tokens_ii_cstr, "TRACK") == 0) ) {
                    errs = false; // Track supports On/Off, Jitter & EyeMask only support ON.
                }
                else {
                    detail<<"Unsupported operand '"<<tokens_ii_plus_1_cstr<<"' detected. <JITTER, EYEMASK> only support <ON> operand. Error detected while parsing instruction '"<<iList<<"'.";
                    errs = true;
                }
            }
            else {
                ii--; // no operand to process
                detail<<"Unsupported token '"<<tokens_ii_cstr<<"' detected. Supported instructions are <RPT, JITTER, TRACK, EYEMASK, COUNT>. Error detected while parsing instruction '"<<iList<<"'.";
                errs = true;
                break;
            }
        } // for (int ii = 0; ...)

        return errs;
    }

    bool checkSymbolInstruct(const StringS1D& symbolInstr, std::ostream &detail) {
        if (symbolInstr == UTL_VOID) return false;
        if (symbolInstr.GetSize() == 0) return false;
        if (! symbolInstr.AllNotEqual("")) return false;
        detail<<" Unsupported Symbol Instruction value.  Must be empty string.";
        return true;
    }

    bool isDrive(const DatasetStruct &config) {
        const char *mode(config.Mode);
        return strcasecmp(mode, "Drive") == 0;
    }

    Helios::DataManager::HeliosMemType getMemType(const DatasetStruct &config) {
        const char *bltIn(config.BuiltIn);
        if ((bltIn != 0) && (bltIn[0] != 0)) return Helios::DataManager::BuiltIn;
        const char *loc(config.Location);
        if (strcasecmp(loc, "DRAM") == 0) return Helios::DataManager::DRam;
        return Helios::DataManager::SRam;
    }
}

// ---------------------------------------------------------------------------
bool HELIOS_PR_DEFINE_DATASET::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    std::stringstream errDetail;
    const UTL_SERDES_DEFINE_DATASET_STRUCT& st = (const UTL_SERDES_DEFINE_DATASET_STRUCT&) value;
    const Core::Resource &pRsrc(pins.GetFilteredTesterBusResource());
    bool isTx(pRsrc.hasIntersect(heliosDriver->getHWAttrTX().getTesterBusResource()));
    bool errs(false);
    errs |= checkMode    (st.Config.Mode,     errDetail);
    errs |= checkLocation(st.Config.Location, errDetail);
    errs |= checkBuiltIn (st.Config.BuiltIn,  errDetail);
    errs |= checkDatasetInstruct(st.Config.Instr, isTx, errDetail);
    errs |= checkSymbolInstruct(st.SymbolInstruction,    errDetail);
    if (!errs) { // Do not add more errors if a config error exists.
        if (isDrive(st.Config)) {
            if (pRsrc.hasIntersect(heliosDriver->getHWAttrRX().getTesterBusResource())) { // Rx pins in Drive dataset. 
                errs = true;
                errDetail<<" Only TX pin resources are allowed for a Dataset with the DatasetStruct Mode set to 'Drive'. Dataset pins contains one or more RX pin resource.";
                
            }
            if (!pRsrc.hasIntersect(heliosDriver->getHWAttrTX().getTesterBusResource())) { // No drive pins for Drive dataset.
                errs = true;
                errDetail<<" Dataset does not contain any TX resource with the DatasetStruct Mode set to 'Drive'. Dataset needs pin with TX resource.";
            }
        }
        else {
            if (pRsrc.hasIntersect(heliosDriver->getHWAttrTX().getTesterBusResource())) { // Tx pins in Rx related dataset. 
                errs = true;
                errDetail<<" Only RX pin resources are allowed for a Dataset with the DatasetStruct Mode set to 'Acquire, Compare, or Mask'. Dataset pins contains one or more TX pin resource.";
            }
            if (!pRsrc.hasIntersect(heliosDriver->getHWAttrRX().getTesterBusResource())) { // No Rx pins for Rx related dataset.
                errs = true;
                errDetail<<" Dataset does not contain any RX resource with the DatasetStruct Mode set to 'Compare'. Dataset needs pin with RX resource.";
            }
        }
    }

    errs |= checkMultiInstrument((const char *) (st.DatasetName), pins, errDetail);

//     UTL_RESOURCE_MANAGER* utl_rs_mgr = UTL_RESOURCE_MANAGER::instance();
//    std::cout << "###### Dataset = " << (const char *) (st.DatasetName) << ". pins = ";
//     utl_IPinMLIter        piter;
//     for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) {
//         for(piter = pins.Begin(*siter); !piter.End(); ++piter) {
//             std::cout << piter->GetPinName() << "( " <<  utl_rs_mgr->GetHardwareTypeName(piter->GetHardwareType()) << "), ";
//         }
//     }
//    std::cout << std::endl;
    if (errs) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes dataset '%s'.%s", 
                          (const char *) (st.DatasetName), errDetail.str().c_str());
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return false;
    }
    return true;
}

bool HELIOS_PR_DEFINE_DATASET::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_DATASET_STRUCT& st = (const UTL_SERDES_DEFINE_DATASET_STRUCT&) value;

    utl_IPinML pins; // Get the pins for the defined waveform. This ensures the dataset exists.
    UTL_SERDES_DATASET *dataset(FindSerdesDataset(UTL_WAVEFORM_MANAGER::GetSERDESInstance(), st.DatasetName));
    if (dataset) pins = UTL_GetInternalPinML(dataset -> GetPins());

    // Validate the DatasetStruct setting to be valid with these pins.  The Dataset Struct has been
    // parsed by the time it gets to here.
    return Validate(pins, value);
}

// ---------------------------------------------------------------------------
void HELIOS_PR_DEFINE_DATASET::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_DEFINE_DATASET_STRUCT& st = (const UTL_SERDES_DEFINE_DATASET_STRUCT&) value;
    // Passed validation, add the dataset to the dataManager

    bool ok = false;
    UTL_SERDES_DATATYPE_ENUM dataType = st.dataType;
    switch (dataType) {
    case UTL_SERDES_S1D_DATA:
        ok = (Helios::DataManager::Reference().addWaveform(st.DatasetName, true, getMemType(st.Config), pins, st.SymbolDataS1D));
        break;
    case UTL_SERDES_M1D_DATA:
        ok = (Helios::DataManager::Reference().addWaveform(st.DatasetName, true, getMemType(st.Config), pins, st.SymbolDataM1D));
        break;
    case UTL_SERDES_S2D_DATA:
        ok = (Helios::DataManager::Reference().addWaveform(st.DatasetName, true, getMemType(st.Config), pins, st.SymbolDataS2D));
        break;
    case UTL_SERDES_M2D_DATA:
        ok = (Helios::DataManager::Reference().addWaveform(st.DatasetName, true, getMemType(st.Config), pins, st.SymbolDataM2D));
        break;
    case UTL_SERDES_NO_DATA:
        {
            UnsignedS1D symbolData;
            ok = (Helios::DataManager::Reference().addWaveform(st.DatasetName, true, getMemType(st.Config), pins, symbolData));
            break;
        }
    }

    if (!ok) {
        EV_String errorStr;
        errorStr.sprintf ("Failed to create Dataset '%s' waveform in %s Data Manager.",
                          static_cast<const char*>(st.DatasetName),
                          heliosDriver->GetDriverName());

        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(),
                         UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

// ---------------------------------------------------------------------------
//---------------------------------------------------------------------------
bool HELIOS_PR_DEFINE_SEND_WF::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    bool errs(false);
    std::stringstream errDetail;
    const UTL_SERDES_DEFINE_SEND_WF_STRUCT& st = (const UTL_SERDES_DEFINE_SEND_WF_STRUCT&) value;

    const Core::Resource &pRsrc(pins.GetFilteredTesterBusResource());
    if (pRsrc.hasIntersect(heliosDriver->getHWAttrRX().getTesterBusResource())) { // Rx pins in Tx related transaction.
        errs = true;
        errDetail<<" Only TX pin resources are allowed for send waveform. Send pins contains one or more RX pin resource.";
    }
    if (!pRsrc.hasIntersect(heliosDriver->getHWAttrTX().getTesterBusResource())) { // No Tx pins for Tx related transaction.
        errs = true;
        errDetail<<" No TX resource for the send waveform. Send needs pin with TX resource.";
    }
    if (errs) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes send waveform '%s'.%s", 
                          (const char *) (st.WaveformName), errDetail.str().c_str());
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return false;
    }
    return true;
}

//---------------------------------------------------------------------------
bool HELIOS_PR_DEFINE_SEND_WF::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_SEND_WF_STRUCT& st = (const UTL_SERDES_DEFINE_SEND_WF_STRUCT&) value;

    utl_IPinML pins; // Get the pins for the defined waveform. This ensures the dataset exists.
    UTL_SERDES_WAVEFORM *waveform(FindSerdesWaveform(UTL_WAVEFORM_MANAGER::GetSERDESInstance(), st.WaveformName));
    if (waveform) pins = UTL_GetInternalPinML(waveform -> GetPins());

    // Validate the Waveform to be valid with these pins.
    return Validate(pins, value);
}

//---------------------------------------------------------------------------
void HELIOS_PR_DEFINE_SEND_WF::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_DEFINE_SEND_WF_STRUCT& st = (const UTL_SERDES_DEFINE_SEND_WF_STRUCT&) value;

    // Passed validation, add the waveform to the dataManager
    bool ok(Helios::DataManager::Reference()
            .addWaveform(st.WaveformName, false, Helios::DataManager::SRam, pins, st.DataArray));
    if (!ok) {
        EV_String errorStr;
        errorStr.sprintf ("Failed to create Send waveform '%s' in %s Data Manager.",
                          static_cast<const char*>(st.WaveformName),
                          heliosDriver->GetDriverName());

        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(),
                         UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
bool HELIOS_PR_SEQUENCE_DEFINE::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_SEQUENCE_DEFINE_STRUCT& st = (const UTL_SERDES_SEQUENCE_DEFINE_STRUCT&) value;

    // Validate only HSI pins in parent PinML.  Cannot have mix of instrument pins in same sequence.
    // Get the parent PinML and then get the IPinML of that.
    // Then filter out NULL pins and verify parent IPinML doesn't contain HSIO pins.
    PinML parentPins(UTL_GetPinMLFromPgid(pins.GetPgid()));
    utl_IPinML parentIpins(UTL_GetInternalPinML(parentPins));
    parentIpins.DisableInvalidPins(); // Filter out NULL PinType
    UTL_RESOURCE_MANAGER* resourceManager(UTL_RESOURCE_MANAGER::instance());
    int hsioTxType(resourceManager->GetHardwareType( LTXC::UTL_HWTYPE_HSIO_TX ));
    int hsioRxType(resourceManager->GetHardwareType( LTXC::UTL_HWTYPE_HSIO_RX ));
    const utl_HWAttr parentHWatt(parentIpins.GetHWTypes());
    if((parentHWatt.Contains(hsioTxType)) || (parentHWatt.Contains(hsioRxType))) {
	char buff[1024];
	    sprintf(buff, "Unable to Define Sequence \"%s\". The %s driver does not support a mixture of different instrument types for a given sequence.\nOne or more non %s pins are detected in the following pin list:\n", 
		    static_cast<const char*>(st.SequenceName),  heliosDriver->GetDriverName(), heliosDriver->GetDriverName());
	std::string eBuff(buff);
	int firstSite = 0;
	for (utl_IPinMLIter piter = parentIpins.Begin(); !piter.End(); piter++) {
	    if (piter ==  parentIpins.Begin()) {
		firstSite = piter->GetSite();
	    }
	    if (firstSite ==  piter->GetSite()) {
		if (piter != parentIpins.Begin()) {
		    eBuff.append( ", ");
		}
		eBuff.append( piter->GetPinName());
	    }
	}

	UTL_ReportFatalError(eBuff.c_str()); // Force the user to deal with this situation immediately.  Do not continue.
        return false;
    }

    if (st.Disparity != SERDES_DISPARITY_NONE) { // Validate NO Disparity
        EV_String errorStr;
        errorStr.sprintf ("Invalid DISPARITY setting detected. Supported DISPARITY values is SERDES_DISPARITY_NONE.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return false;
    }

    // Validate that there is no mix of TX and RX pins for sequence definition
    const Core::Resource &pRsrc(pins.GetFilteredTesterBusResource());
    if (pRsrc.hasIntersect(heliosDriver->getHWAttrRX().getTesterBusResource()) && 
        pRsrc.hasIntersect(heliosDriver->getHWAttrTX().getTesterBusResource())) { 
        EV_String errorStr;
        errorStr.sprintf ("Invalid pins usage for DefineSequence detected. All the pins have to be either TX or RX for given sequence. Combination of TX and RX pins is not allowed.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return false;
    }
    return true;
}

//---------------------------------------------------------------------------
bool HELIOS_PR_SEQUENCE_DEFINE::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_SEQUENCE_DEFINE_STRUCT& st = (const UTL_SERDES_SEQUENCE_DEFINE_STRUCT&) value;

    utl_IPinML pins; // Get the pins for the defined sequence. This ensures the sequence exists.
    UTL_SERDES_SEQUENCE *sequence(FindSerdesSequence(UTL_WAVEFORM_MANAGER::GetSERDESInstance(), st.SequenceName));
    if (sequence) pins = UTL_GetInternalPinML(sequence->GetPins());

    // Validate the Sequence to be valid with these pins.
    return Validate(pins, value);
}

//---------------------------------------------------------------------------
void HELIOS_PR_SEQUENCE_DEFINE::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_SEQUENCE_DEFINE_STRUCT& st = (const UTL_SERDES_SEQUENCE_DEFINE_STRUCT&) value;

    // Passed validation, add the sequence to the dataManager
    bool ok(Helios::DataManager::Reference().addSequence(st.SequenceName, pins)); 
    if (!ok) {
        EV_String errorStr;
        errorStr.sprintf ("Failed to create sequence '%s' in %s Data Manager.",
                          static_cast<const char*>(st.SequenceName),
                          heliosDriver->GetDriverName());

        UTL_ReportError (UTL_ERR_INTERNAL, errorStr.getString(),
                         UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void HELIOS_PR_WAVEFORM_CONTROL::Write (const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_WAVEFORM_CONTROL_STRUCT& st = (const UTL_SERDES_WAVEFORM_CONTROL_STRUCT&) value;

    // Check if any Pins valid for this property
    UTL_WAVEFORM_MANAGER *serdesWMPtr(UTL_WAVEFORM_MANAGER::GetSERDESInstance());
    UTL_WAVEFORM *uwav(serdesWMPtr->FindWaveform(st.WaveformName));
    if (uwav != NULL) {
	utl_IPinML uipins(UTL_GetInternalPinML(uwav->GetPins()));
	uipins.SetFilter(heliosDriver->getHWAttrAll());
	LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
	if (res.any() == false)
	    return ;  // nothing for this driver.
    }

    Helios::DataManager &mgr(Helios::DataManager::Reference());
    switch (st.Task) {
    case UTL_SERDES_WAVEFORM_DELETE_TASK:
        mgr.deleteWaveform(st.WaveformName);
        break;
    case UTL_SERDES_WAVEFORM_DELETE_ALL_TASK:
        mgr.deleteAllWaveforms();
        mgr.deleteAllSequences();
        break;

    default:
        // Unknown task. Ignore it.
        break;
    }
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void HELIOS_PR_DATASET_CONTROL::Write (const UTL_GENERIC_STRUCT& value)
{
    const UTL_SERDES_DATASET_CONTROL_STRUCT& st = (const UTL_SERDES_DATASET_CONTROL_STRUCT&) value;

    // Check if any Pins valid for this property
    UTL_WAVEFORM_MANAGER *serdesWMPtr(UTL_WAVEFORM_MANAGER::GetSERDESInstance());
    UTL_SERDES_DATASET *dataset(FindSerdesDataset (serdesWMPtr, st.DatasetName));
    if (dataset != NULL) {
	utl_IPinML uipins(UTL_GetInternalPinML(dataset->GetPins()));
	uipins.SetFilter(heliosDriver->getHWAttrAll());
	LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
	if (res.any() == false)
	    return ;  // nothing for this driver.
    }

    // Only task to handle is delete.  Ignore all others.
    if (st.Task == UTL_SERDES_DATASET_DELETE_TASK)
        Helios::DataManager::Reference().deleteWaveform(st.DatasetName);
}

//---------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HELIOS_DRIVER::InitializeDefineData()
{
    RegisterProperty (new HELIOS_PR_DEFINE_DATASET (this));
    RegisterProperty (new HELIOS_PR_DEFINE_SEND_WF (this));
    RegisterProperty (new HELIOS_PR_SEQUENCE_DEFINE(this));
    RegisterProperty (new HELIOS_PR_WAVEFORM_CONTROL (this));
    RegisterProperty (new HELIOS_PR_DATASET_CONTROL(this));
}

//-------------------------------------------------------------------------------
