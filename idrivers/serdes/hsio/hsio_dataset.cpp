// *****************************************************************************
// hsio_dataset.cpp
// This is the physical driver dataset syntax of the HSIO.
// *****************************************************************************

#include "hsio.h"
#include "include/primitives.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "hsio_waveform_manager.h"
#include "HsioIterator.h"

// ---------------------------------------------------------------------------
// Static pointers to manager instances
// ---------------------------------------------------------------------------
extern HSIO_WAVEFORM_MANAGER *hsioWMPtr;  // Defined / initialized in hsio_driver.cpp
extern HSIO_SEQUENCE_MANAGER *hsioSMPtr;  // Defined / initialized in hsio_driver.cpp
extern UTL_WAVEFORM_MANAGER *serdesWMPtr; // Defined / initialized in hsio_driver.cpp

// *****************************************************************************
// Properties classes

//-------------------------------------------------------------------------------
// I.  Structure Properties
//

//-------------------------------------------------------------------------------
// HSIO_PR_DEFINE_DATASET ()
class HSIO_PR_DEFINE_DATASET : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSIO_PR_DEFINE_DATASET (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_DEFINE_DATASET,
                                   (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                               UTL_PROPERTY_WITHOUT_CACHE |
                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                               UTL_PROPERTY_WITHOUT_LOCAL_SS))
    {
        // Intentionally left blank
    }

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
}; // class HSIO_PR_DEFINE_DATASET

// ---------------------------------------------------------------------------

bool HSIO_PR_DEFINE_DATASET::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_DATASET_STRUCT& st = (const UTL_SERDES_DEFINE_DATASET_STRUCT&) value;
    int numElements = 0;
    switch(st.dataType) {
    case UTL_SERDES_S1D_DATA:
        numElements = st.SymbolDataS1D.GetSize();
        break;
    case UTL_SERDES_M1D_DATA:
        numElements = st.SymbolDataM1D.GetSize();
        break;
    case UTL_SERDES_S2D_DATA:
        numElements = st.SymbolDataS2D.GetSize(1);
        break;
    case UTL_SERDES_M2D_DATA:
        numElements = st.SymbolDataM2D.GetSize(1);
        break;
    }


    int num_symbols = numElements * 2;  // There are 2 10-bit symbols per DataArray
    DatasetStruct config = st.Config;
    const char *locSetting = config.Location;
    const char *modeSetting = config.Mode;
    const char *builtInSetting = config.BuiltIn;
    if ( (strcasecmp (locSetting, "SRAM") == 0) ||
         (strcasecmp (locSetting, "DRAM") == 0) )  {
        if (strcasecmp (modeSetting, "Drive") == 0) {
            // The source is to be from Pattern memory or Block memory, there also needs to be symbol data with it.
            if ((num_symbols < 16) || ((num_symbols % 4) != 0)) {
                EV_String errorStr;
                errorStr.sprintf ("Error detected in definition of serdes define dataset '%s'. Number of symbols %d (length of send data symbol array) is not valid. Number of symbols must be greater or equal to 16 and multiples of 4.", (const char *)(st.DatasetName), num_symbols);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
                return (false);
            } // if ((num_symbols < 16) || ...)
        } // if (strcasecmp (modeSetting, "Drive") == 0)
    } // if ( (strcasecmp (modeSetting, "SRAM") == 0) ...

    // Validate BuiltIn settings supported by HSIO
    if ( ( (int)strlen (builtInSetting) > 0 ) && 
         !( (strcasecmp (builtInSetting, "PRBS7") == 0)    || (strcasecmp (builtInSetting, "PRBS7_INV") == 0)  ||
            (strcasecmp (builtInSetting, "PRBS15") == 0)   || (strcasecmp (builtInSetting, "PRBS15_INV") == 0) ||
            (strcasecmp (builtInSetting, "PRBS23") == 0)   || (strcasecmp (builtInSetting, "PRBS23_INV") == 0) ||
            (strcasecmp (builtInSetting, "PRBS31") == 0)   || (strcasecmp (builtInSetting, "PRBS31_INV") == 0) ||
            (strcasecmp (builtInSetting, "TOGGLE") == 0)   || (strcasecmp (builtInSetting, "ALL_ONE") == 0)    ||
            (strcasecmp (builtInSetting, "ALL_ZERO") == 0) || (strcasecmp (builtInSetting, "K28_5") == 0) ) ) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes define dataset '%s'. Unsupported DatasetStruct setting '%s' for BuiltIn. Valid settings are <PRBS7, PRBS15, PRBS23, PRBS31, PRBS7_INV, PRBS15_INV, PRBS23_INV, PRBS31_INV, TOGGLE, ALL_ONE, ALL_ZERO, K28_5>..", (const char *)(st.DatasetName), builtInSetting);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    }

    // Validate the DatasetStruct setting to be valid with these pins.  The Dataset Struct settings has been
    // parsed and validated by the time it gets to here.  But now we need to validate the usage of the Dataset
    // Struct with the pins.
    HsioIterator txIter (pins, HsioIterator::hsio_resource_grp_2_tx);
    HsioIterator rxIter (pins, HsioIterator::hsio_resource_grp_2_rx);
    if (strcasecmp (modeSetting, "Drive") == 0) {
        // Validate that only TX pins are supplied
        if (rxIter.NumResources () != 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Only TX pin resources are allowed for a Dataset with the DatasetStruct Mode set to 'Drive'. Dataset pins contains one or more RX pin resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (rxIter.NumResources () != 0)
        // Validate that at least single TX pins is supplied
        if (txIter.NumResources () == 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Dataset does not contain any TX resource with the DatasetStruct Mode set to 'Drive'. Dataset needs pin with TX resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (txIter.NumResources () == 0)
    }
    else {
        // Validate that only RX pins are supplied
        if (txIter.NumResources () != 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Only RX pin resources are allowed for a Dataset with the DatasetStruct Mode set to 'Acquire, Compare, or Mask'. Dataset pins contains one or more TX pin resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (txIter.NumResources () != 0)
        // Validate that at least single RX pins is supplied
        if (rxIter.NumResources () == 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Dataset does not contain any RX resource with the DatasetStruct Mode set to 'Acquire, Compare, or Mask'. Dataset needs pin with RX resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (rxIter.NumResources () == 0)
   }
    return (true);
} // HSIO_PR_DEFINE_DATASET::Validate ()

// ---------------------------------------------------------------------------

bool HSIO_PR_DEFINE_DATASET::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_SERDES_DEFINE_DATASET_STRUCT& st = (const UTL_SERDES_DEFINE_DATASET_STRUCT&) value;
    int numElements = 0;
    switch(st.dataType) {
    case UTL_SERDES_S1D_DATA:
        numElements = st.SymbolDataS1D.GetSize();
        break;
    case UTL_SERDES_M1D_DATA:
        numElements = st.SymbolDataM1D.GetSize();
        break;
    case UTL_SERDES_S2D_DATA:
        numElements = st.SymbolDataS2D.GetSize(1);
        break;
    case UTL_SERDES_M2D_DATA:
        numElements = st.SymbolDataM2D.GetSize(1);
        break;
    }


    int num_symbols = numElements * 2;  // There are 2 10-bit symbols per DataArray
    DatasetStruct config = st.Config;
    const char *locSetting = config.Location;
    const char *modeSetting = config.Mode;
    const char *builtInSetting = config.BuiltIn;
    if ( (strcasecmp (locSetting, "SRAM") == 0) ||
         (strcasecmp (locSetting, "DRAM") == 0) )  {
        if (strcasecmp (modeSetting, "Drive") == 0) {
            // The source is to be from Pattern memory or Block memory, there also needs to be symbol data with it.
            if ((num_symbols < 16) || ((num_symbols % 4) != 0)) {
                EV_String errorStr;
                errorStr.sprintf ("Error detected in definition of serdes define dataset '%s'. Number of symbols %d (length of send data symbol array) is not valid. Number of symbols must be greater or equal to 16 and multiples of 4.", (const char *)(st.DatasetName), num_symbols);
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
                return (false);
            } // if ((num_symbols < 16) || ...)
        } // if (strcasecmp (modeSetting, "Drive") == 0)
    } // if ( (strcasecmp (modeSetting, "SRAM") == 0) ...

    // Validate BuiltIn settings supported by HSIO
    if ( ( (int)strlen (builtInSetting) > 0 ) && 
         !( (strcasecmp (builtInSetting, "PRBS7") == 0)    || (strcasecmp (builtInSetting, "PRBS7_INV") == 0)  ||
            (strcasecmp (builtInSetting, "PRBS15") == 0)   || (strcasecmp (builtInSetting, "PRBS15_INV") == 0) ||
            (strcasecmp (builtInSetting, "PRBS23") == 0)   || (strcasecmp (builtInSetting, "PRBS23_INV") == 0) ||
            (strcasecmp (builtInSetting, "PRBS31") == 0)   || (strcasecmp (builtInSetting, "PRBS31_INV") == 0) ||
            (strcasecmp (builtInSetting, "TOGGLE") == 0)   || (strcasecmp (builtInSetting, "ALL_ONE") == 0)    ||
            (strcasecmp (builtInSetting, "ALL_ZERO") == 0) || (strcasecmp (builtInSetting, "K28_5") == 0) ) ) {
        EV_String errorStr;
        errorStr.sprintf ("Error detected in definition of serdes define dataset '%s'. Unsupported DatasetStruct setting '%s' for BuiltIn. Valid settings are <PRBS7, PRBS15, PRBS23, PRBS31, PRBS7_INV, PRBS15_INV, PRBS23_INV, PRBS31_INV, TOGGLE, ALL_ONE, ALL_ZERO, K28_5>..", (const char *)(st.DatasetName), builtInSetting);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return (false);
    }

    // Validate the DatasetStruct setting to be valid with these pins.  The Dataset Struct has been
    // parsed and the settings have been validated for proper settings by the time it gets to here.
    // Ensure the dataset exists.  If not give an error.
    UTL_SERDES_DATASET *dataset = FindSerdesDataset (serdesWMPtr, st.DatasetName);
    // Get the pins for the defined waveform
    const utl_IPinML pins = UTL_GetInternalPinML(dataset -> GetPins());
    HsioIterator txIter (pins, HsioIterator::hsio_resource_grp_2_tx, pinIndex);
    HsioIterator rxIter (pins, HsioIterator::hsio_resource_grp_2_rx, pinIndex);
    if (strcasecmp (modeSetting, "Drive") == 0) {
        // Validate that only TX pins are supplied
        if (rxIter.NumResources () != 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Only TX pin resources are allowed for a Dataset with the DatasetStruct Mode set to 'Drive'. Dataset pins contains one or more RX pin resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (rxIter.NumResources () != 0)
        // Validate that at least single TX pins is supplied
        if (txIter.NumResources () == 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Dataset does not contain any TX resource with the DatasetStruct Mode set to 'Drive'. Dataset needs pin with TX resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (txIter.NumResources () == 0)
    }
    else {
        // Validate that only RX pins are supplied
        if (txIter.NumResources () != 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Only RX pin resources are allowed for a Dataset with the DatasetStruct Mode set to 'Acquire, Compare, or Mask'. Dataset pins contains one or more TX pin resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (txIter.NumResources () != 0)
        // Validate that at least single RX pins is supplied
        if (rxIter.NumResources () == 0) {
            EV_String errorStr;
            errorStr.sprintf ("Error detected in definition of serdes dataset '%s'. Dataset does not contain any RX resource with the DatasetStruct Mode set to 'Acquire, Compare, or Mask'. Dataset needs pin with RX resource.", (const char *) (st.DatasetName));
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
            return (false);
        } // if (rxIter.NumResources () == 0)
    }
    return (true);
} // HSIO_PR_DEFINE_DATASET::Validate ()

// ---------------------------------------------------------------------------

void HSIO_PR_DEFINE_DATASET::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_PR_DEFINE_DATASET::Write (...)");
    const UTL_SERDES_DEFINE_DATASET_STRUCT& st = (const UTL_SERDES_DEFINE_DATASET_STRUCT&) value;

    // create the UnsignedM2D array from the symbolData passed in based on the dataType;
    UnsignedM2D SymbolData;
    int numElements;
    int numPins = pins.GetNumPins();
    switch(st.dataType) {
    case UTL_SERDES_S1D_DATA: 
        {
            numElements = st.SymbolDataS1D.GetSize();
            if (numElements > 0) {
                SymbolData.Resize(numPins, numElements);
                for (SiteIter s1 = ActiveSites.Begin (); !s1.End (); ++s1) {
                    UTL::SITE siteIndex = *s1;
                    for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
                        // Copy the symbol data to each pin's symbol data
                        SymbolData[siteIndex][pinIndex] = st.SymbolDataS1D;
                    }
                }
            }
        }
        break;
    case UTL_SERDES_M1D_DATA:
        {
            numElements = st.SymbolDataM1D.GetSize();
            if (numElements > 0) {
                SymbolData.Resize(numPins, numElements);
                for (SiteIter s1 = ActiveSites.Begin (); !s1.End (); ++s1) {
                    UTL::SITE siteIndex = *s1;
                    for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
                        // Copy the symbol data to each pin's symbol data
                        SymbolData[siteIndex][pinIndex] = st.SymbolDataM1D[siteIndex];
                    }
                }
            }
        }
        break;
    case UTL_SERDES_S2D_DATA:
        {
            numElements = st.SymbolDataS2D.GetSize(1);
            if (numElements > 0) {
                SymbolData.Resize(numPins, numElements);
                for (SiteIter s1 = ActiveSites.Begin (); !s1.End (); ++s1) {
                    UTL::SITE siteIndex = *s1;
                    for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
                        // Copy the symbol data to each pin's symbol data
                        SymbolData[siteIndex][pinIndex] = st.SymbolDataS2D[pinIndex];
                    }
                }
            }
        }
        break;
    case UTL_SERDES_M2D_DATA:
        {
            SymbolData = st.SymbolDataM2D;
        }
        break;
    }


    // Passed the validation stage, add the dataset to the HSIO waveform manager
    DatasetStruct config       = st.Config;
    const char *modeSetting    = config.Mode;      // Mode = Drive/Acquire/Compare/Mask
    const char *locSetting     = config.Location;  // Location = SRAM/DRAM (Symbol Data to follow)
    const char *builtInSetting = config.BuiltIn;   // BuiltIn = PRBSx/Toggle/AllOnes/AllZero/K285
//    std::cout << "HSIO_PR_DEFINE_DATASET::Write () - configMode = " << modeSetting << ", configLocation = " << locSetting << ", configBuiltIn = " << builtInSetting << std::endl;
    if (strcasecmp (modeSetting, "Drive") == 0) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Mode -> 'Drive'");
        if ( (strcasecmp (builtInSetting, "") == 0) || (config.BuiltIn == UTL_VOID) ) {
            // The data will be supplied by the SymbolData field
            if ( (strcasecmp (locSetting, "") == 0) || (config.Location == UTL_VOID) )  {
                // Should have been caught in the validation stage.
                return;
            } // if ( (strcasecmp (locSetting, "") == 0) ...
            if (strcasecmp (locSetting, "DRAM") == 0) {
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Location -> 'DRAM'");
                // DRAM is the Deep Pattern memory
//                std::cout << "HSIO_PR_DEFINE_DATASET::Write () - TX, DRAM" << std::endl;
                hsioWMPtr -> addSendWaveform (st.DatasetName, SymbolData, HSIO_TX_SDRAM_PIN_MEMORY_MANAGER);
                return;
            } // if (strcasecmp (locSetting, "DRAM") == 0)
            else {
                // We are writting to the Block RAM
//                std::cout << "HSIO_PR_DEFINE_DATASET::Write () - TX, SRAM" << std::endl;
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Location -> 'SRAM'");
                hsioWMPtr -> addSendWaveform (st.DatasetName, SymbolData, HSIO_TX_BRAM_PIN_MEMORY_MANAGER);
                return;
            } // if (strcasecmp (locSetting, "SRAM") == 0)
        } // if ( (strcasecmp (builtInSetting, "") == 0) ...
        else {
//            std::cout << "HSIO_PR_DEFINE_DATASET::Write () - TX, BuiltIn" << std::endl;
            hsioWMPtr -> addSendWaveform (st.DatasetName, SymbolData, HSIO_MAX_MEMORY_MANAGER);
            return;
        } // else
    } // if (strcasecmp (modeSetting, "Drive") == 0)
    else if (strcasecmp (modeSetting, "Compare") == 0) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Mode -> 'Compare'");
        // We are loading the RX resources.
        if ( (strcasecmp (builtInSetting, "") == 0) || (config.BuiltIn == UTL_VOID) ) {
            // The data will be supplied by the SymbolData field
            if ( (strcasecmp (locSetting, "") == 0) || (config.Location == UTL_VOID) )  {
                // Should have been caught in the validation stage.
                return;
            } // if ( (strcasecmp (locSetting, "") == 0) ...
            if (strcasecmp (locSetting, "DRAM") == 0) {
                // DRAM is the Deep Pattern memory
//                std::cout << "HSIO_PR_DEFINE_DATASET::Write () - RX Compare, DRAM" << std::endl;
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Location -> 'DRAM'");
                hsioWMPtr -> addCaptureWaveform (st.DatasetName, SymbolData, HSIO_RX_SDRAM_PIN_MEMORY_MANAGER);
                return;
            } //     if (strcasecmp (locSetting, "DRAM") == 0)
            else {
                // We are writting to the Block RAM
//                std::cout << "HSIO_PR_DEFINE_DATASET::Write () - RX Compare, SRAM" << std::endl;
                TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Location -> 'SRAM'");
                hsioWMPtr -> addCaptureWaveform (st.DatasetName, SymbolData, HSIO_RX_BRAM_PIN_MEMORY_MANAGER);
                return;
            } // if (strcasecmp (locSetting, "SRAM") == 0)
        } // if ( (strcasecmp (builtInSetting, "") == 0) ...
        else {
//            std::cout << "HSIO_PR_DEFINE_DATASET::Write () - RX Compare, BuiltIn" << std::endl;
            hsioWMPtr -> addCaptureWaveform (st.DatasetName);
            return;
        } // else
    } // if (strcasecmp (modeSetting, "Compare") == 0)
    else if (strcasecmp (modeSetting, "Acquire") == 0) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Mode -> 'Acquire'");
        // We are loading the RX resources.
        if ( (strcasecmp (locSetting, "") == 0) || (config.Location == UTL_VOID) )  {
            // Should have been caught in the validation stage.
            return;
        } // if ( (strcasecmp (locSetting, "") == 0) ...
        if (strcasecmp (locSetting, "DRAM") == 0) {
            // DRAM is the Deep Pattern memory
//                std::cout << "HSIO_PR_DEFINE_DATASET::Write () - RX Acquire, DRAM" << std::endl;
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Location -> 'DRAM'");
            hsioWMPtr -> addCaptureWaveform (st.DatasetName, HSIO_RX_SDRAM_PIN_MEMORY_MANAGER);
            return;
        } //     if (strcasecmp (locSetting, "DRAM") == 0)
        else {
            // We are writting to the Block RAM
//                std::cout << "HSIO_PR_DEFINE_DATASET::Write () - RX Compare, SRAM" << std::endl;
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Location -> 'SRAM'");
            hsioWMPtr -> addCaptureWaveform (st.DatasetName, HSIO_RX_BRAM_PIN_MEMORY_MANAGER);
            return;
        } // if (strcasecmp (locSetting, "SRAM") == 0)
    }
    else {
        // We are Mask
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_PR_DEFINE_DATASET::Write () - Config.Mode -> 'Mask'");
        hsioWMPtr -> addCaptureWaveform (st.DatasetName);
    } // if (strcasecmp (modeSetting, "Acquire/Mask") == 0)
} // HSIO_PR_DEFINE_DATASET::Write ()

// ---------------------------------------------------------------------------
//----------------------------------------------------------------------------
// HSIO_PR_DATASET_CONTROL()
class HSIO_PR_DATASET_CONTROL : public UTL_PROPERTY_STRUCT
{
public:
    HSIO_PR_DATASET_CONTROL (int /* maxResourcesPerModule */) :
        UTL_PROPERTY_STRUCT (UTL_SERDES_PR_DATASET_CONTROL,
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY  |
                                                         UTL_PROPERTY_WITHOUT_CACHE |
                                                         UTL_PROPERTY_WITHOUT_VALIDATE |
                                                         UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                         UTL_PROPERTY_WITHOUT_LOCAL_SS))

    {
        // Intentionally left blank
    }

    void Write (const UTL_GENERIC_STRUCT& value);
}; // class HSIO_PR_DATASET_CONTROL

// ---------------------------------------------------------------------------

void HSIO_PR_DATASET_CONTROL::Write (const UTL_GENERIC_STRUCT& value)
{
    // get reference to struct
    //
    const UTL_SERDES_DATASET_CONTROL_STRUCT& st = (const UTL_SERDES_DATASET_CONTROL_STRUCT&) value;

    // Check if any Pins valid for this property
    UTL_SERDES_DATASET *dataset(FindSerdesDataset (serdesWMPtr, st.DatasetName));
    if (dataset != NULL) {
	utl_IPinML uipins(UTL_GetInternalPinML(dataset->GetPins()));
	uipins.SetFilter(utl_HWAttr (HSIO_DRIVER::GetHSIOHWTypes ()));
	LTXC::Core::Resource res(uipins.GetFilteredTesterBusResource());
	if (res.any() == false)
	    return ;  // nothing for this driver.
    }

    // No validation stage, delete the dataset From the HSIO waveform manager
    switch (st.Task) {
    case UTL_SERDES_DATASET_DELETE_TASK:
        // Delete st.DatasetName
        hsioWMPtr -> removeWaveform (st.DatasetName);
        break;
    case UTL_SERDES_DATASET_DELETE_ALL_TASK:
        // Delete all datasets
        // hsioWMPtr -> removeAllWaveforms ();
        break;
    default:
        // Unknown task. Ignore it.
        break;
    } // switch (st.Task)
} // HSIO_PR_DATASET_CONTROL::Write ()


//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// II. Individual Properties
//

// ---------------------------------------------------------------------------
//----------------------------------------------------------------------------

void HSIO_DRIVER::InitializeDataset ()
{
    // I.  Structure Proporties
    RegisterProperty (new HSIO_PR_DEFINE_DATASET (maxResourcesPerModule));
    RegisterProperty (new HSIO_PR_DATASET_CONTROL (maxResourcesPerModule));
} // HSIO_DRIVER::InitializeDataset ()

//-------------------------------------------------------------------------------
