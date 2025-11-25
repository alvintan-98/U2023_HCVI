//-----------------------------------------------------------------------------
// TestHsioDatasetLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>  // Needed for TR_FindSymbol
#endif


#include <unit_test/LtxUtso.h>
#include "hsio_sequence_manager.h"

//   Set the environment variable LTX_UT_ERROR_HANDLER Learn
//   Run the UT - this records any error in the .err file

#define NEEDS_HELP                      0
#define EXCEPTION_TESTS_ENABLED         1
#define ENABLE_DATASET_STRUCT_TEST      1
#define ENABLE_DEFINE_DATASET_TEST      1
#define ENABLE_SEQUENCE_TEST            1
#define ENABLE_DATASET_SYMBOL_INSTR     1
#define ENABLE_SEQ_ENTRY_SETTINGS_TEST  1
#define ENABLE_SPR144041_TEST           1

HSIO_SEQUENCE_MANAGER *hsioSMPtr = NULL;   // Defined / initialized in hsio_driver.cpp

using namespace std;
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

#define RX_KIND 1
#define TX_KIND 2
#define MODE_DRV 1
#define MODE_ACQ 2
#define MODE_CMP 3
#define MODE_ALL 4
#define LOC_DRAM 1
#define LOC_SRAM 2

    bool isVerbose = false; // for debug verbose mode
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager ();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager ("serdes");

    void printDatasetNames (StringS message, StringS1D names)
    {
        RStringS1DIter name_iter = names.Begin ();
        std::cout << "  --- Dataset names: ---------------------" << std::endl;
        for (name_iter.Begin (); !name_iter.End (); ++name_iter) {
            std::cout << message << *name_iter << std::endl;
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
        std::cout << std::endl;
    } // printDatasetNames ()

    int getExpectedNameIndex(StringS1D expectedNames, StringS name)
    {
        int i = 0;
        RStringS1DIter name_iter = expectedNames.Begin ();
	for (name_iter.Begin (); !name_iter.End (); ++name_iter, ++i) {
		if(*name_iter == name) 
			return i;
	}
	return -1;
    }

    void checkDatasetNames (UnitTest::TestResults& testResults_,
                             const UnitTest::TestDetails& m_details,
                             PinM pin,
                             StringS1D expectedDatasetNames,
                             bool printEnable = false)
    {
        StringS1D datasetNames;
        datasetNames = SERDES.GetWaveformNames (pin);

        if (datasetNames.GetSize () < 1) {
            // There's nothing to see...
            return;
        }

        if (printEnable == true) {
            printDatasetNames ("****Dataset name: ", datasetNames);
            printDatasetNames ("    Expected Dataset name: ", expectedDatasetNames);
        }

        RStringS1DIter name_iter = datasetNames.Begin ();
        for (name_iter.Begin (); !name_iter.End (); ++name_iter) {
		int i = getExpectedNameIndex(expectedDatasetNames, *name_iter);
		CHECK (i != -1);
		if (i == -1) {
			std::cout << "  Error Checking defined Datasets ..." << std::endl;
			std::cout << "    Dataset name = " << *name_iter << "is not found expected Dataset Names" << std::endl;
		}
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
    }

    void PrintWaveformNames (StringS message, StringS1D names)
    {
        RStringS1DIter name_iter = names.Begin ();
        std::cout << "  --- Waveform names: ---------------------" << std::endl;
        for (name_iter.Begin (); !name_iter.End (); ++name_iter) {
            std::cout << message << *name_iter << std::endl;
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
        std::cout << std::endl;
    } // PrintWaveformNames ()

    void checkWaveformNames (UnitTest::TestResults& testResults_,
                             const UnitTest::TestDetails& m_details,
                             PinM pin,
                             StringS1D expectedWaveformNames,
                             bool printEnable = false)
    {
        StringS1D waveformNames;
        waveformNames = SERDES.GetWaveformNames (pin);
        if (waveformNames.GetSize () < 1) {
            // There's nothing to see...
            return;
        }

        if (printEnable == true) {
            PrintWaveformNames ("    Waveform name: ", waveformNames); // Should be empty
            PrintWaveformNames ("    Expected Name: ", expectedWaveformNames);
        }

        RStringS1DIter name_iter = waveformNames.Begin ();
        for (name_iter.Begin (); !name_iter.End (); ++name_iter) {
	    int i = getExpectedNameIndex(expectedWaveformNames, *name_iter);
	    CHECK (i != -1);
	    if (i == -1) {
		std::cout << "  Error Checking defined waveforms ..." << std::endl;
		std::cout << "    Waveform name = " << *name_iter << "is not found expected waveforms Names" << std::endl;
	    }
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
    }

    void PrintSequenceNamesAndWaveletCount (StringS message, StringS1D names)
    {
        RStringS1DIter name_iter = names.Begin ();
        std::cout << "  --- Sequence names and Wavelet count: ---" << std::endl;
        for (name_iter.Begin (); !name_iter.End (); ++name_iter) {
            UnsignedS waveletCount = SERDES.GetSeqEntryCount (*name_iter);
            std::cout << message << *name_iter << "  Wavelet count: " << waveletCount << std::endl;
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
        std::cout << std::endl;
    } // PrintSequenceNamesAndWaveletCount ()

    void checkSequenceNamesAndWaveletCount (UnitTest::TestResults& testResults_,
                                            const UnitTest::TestDetails& m_details,
                                            PinM pin,
                                            StringS1D expectedSequenceNames,
                                            UnsignedS1D expectedWaveletCount,
                                            bool printEnable = false)
    {
        StringS1D sequenceNames;
        sequenceNames = SERDES.GetSequenceNames (pin);
        if (sequenceNames.GetSize () < 1) {
            // There's nothing to see...
            return;
        }

        if (printEnable == true) {
            PrintSequenceNamesAndWaveletCount ("    Sequence name: ", sequenceNames);
            PrintSequenceNamesAndWaveletCount ("    Expected Sequence name: ", expectedSequenceNames);
        }

        int i = 0;
        StringS1D seqNames = sequenceNames;
        RStringS1DIter name_iter = seqNames.Begin ();
        for (name_iter.Begin (); !name_iter.End (); ++name_iter) {
	    int i = getExpectedNameIndex(expectedSequenceNames, *name_iter);
	    CHECK (i != -1);
	    if (i == -1) {
		std::cout << "  Error Checking sequence waveforms ..." << std::endl;
		std::cout << "    Sequence name = " << *name_iter << "is not found expected Sequence Names" << std::endl;
	    }
	    else
	    {
            	UnsignedS waveletCount = SERDES.GetSeqEntryCount (*name_iter);
            	CHECK(waveletCount == expectedWaveletCount[i]);
            	if (waveletCount != expectedWaveletCount[i]) {
                    std::cout << "  Error Checking wavelet counts ..." << std::endl;
                    std::cout << "    Wavelet count = " << waveletCount << ", expected " << expectedWaveletCount[i] << std::endl;
		}
            }
            i++;
        } // for (name_iter.Begin(); !name_iter.End(); name_iter++)
    }

    void createDatasets (PinML Pins, int whichKind, int whichLoc, int whichMode, bool builtIn)
    {
#if 0
        std::cout << "***** createDatasets ... *****" << std::endl;
        std::cout << "  whichKind -> " << whichKind
                  << ", whichLoc -> "  << whichLoc
                  << ", whichMode -> " << whichMode
                  << ", builtIn -> "   << builtIn
                  << std::endl;
        std::cout << "******************************" << std::endl;
#endif
        UnsignedM1D Toggle_10_1k   ((1024 * 1) / 2, 0x02AA02AA);
        UnsignedM1D Toggle_01_2k   ((1024 * 2) / 2, 0x01550155);
        UnsignedM1D Toggle_0011_2k ((1024 * 2) / 2, 0x01330133);
        UnsignedM1D K28_5_1k ((1024 * 1) / 2, 0x0283017C);

        if (whichKind == RX_KIND) {
//            std::cout << "Define Capture Datasets ..." << std::endl;
            StringS1D AllRxSymbolInstr (Pins.GetNumPins(), "");  // Empty

            DatasetStruct RxTrack           ("Mask",    "",     "",       "TRACK ON, COUNT 8192");
            DatasetStruct RxSync            ("Mask",    "",     "",       "TRACK ON, SYNC ON, COUNT 1024");
            DatasetStruct RxMatch           ("Mask",    "",     "",       "TRACK ON, MATCH1 ON, COUNT 256");
            SERDES.DefineDataset ("DatasetRxTrack", Pins, RxTrack);
            SERDES.DefineDataset ("DatasetRxSync",  Pins, RxSync);
            SERDES.DefineDataset ("DatasetRxMatch", Pins, RxMatch);
            if (whichMode == MODE_ACQ) {
                if (whichLoc == LOC_DRAM) {
                    DatasetStruct DramRxMatchAcq    ("Acquire", "DRAM", "",       "TRACK ON, COUNT 512");
                    SERDES.DefineDataset ("DatasetRx1DramAcq",   "SerdesRxLane1P", DramRxMatchAcq);
                    SERDES.DefineDataset ("DatasetRx2DramAcq",   "SerdesRxLane2P", DramRxMatchAcq);
                    SERDES.DefineDataset ("DatasetAllRxDramAcq", Pins,             DramRxMatchAcq);
                } else if (whichLoc == LOC_SRAM) {
                    DatasetStruct SramRxMatchAcq    ("Acquire", "SRAM", "",       "TRACK ON, COUNT 512");
                    SERDES.DefineDataset ("DatasetRx1SramAcq",   "SerdesRxLane1P", SramRxMatchAcq);
                    SERDES.DefineDataset ("DatasetRx2SramAcq",   "SerdesRxLane2P", SramRxMatchAcq);
                    SERDES.DefineDataset ("DatasetAllRxSramAcq", Pins,             SramRxMatchAcq);
                }
            } else if (whichMode == MODE_CMP) {
                if (whichLoc == LOC_DRAM) {
                    DatasetStruct DramRxMatchComp   ("Compare", "DRAM", "",       "TRACK ON, MATCH1 ON");
                    SERDES.DefineDataset ("DatasetAllRxDramCompare",  Pins,            DramRxMatchComp, Toggle_10_1k,   AllRxSymbolInstr);
                    SERDES.DefineDataset ("DatasetRx1DramCompare",   "SerdesRxLane1P", DramRxMatchComp, Toggle_10_1k,   AllRxSymbolInstr);
                    SERDES.DefineDataset ("DatasetRx2DramCompare",   "SerdesRxLane2P", DramRxMatchComp, Toggle_10_1k,   AllRxSymbolInstr);
                } else if (whichLoc == LOC_SRAM) {
                    DatasetStruct SramRxMatchComp   ("Compare", "SRAM", "",       "TRACK ON, MATCH1 ON");
                    SERDES.DefineDataset ("DatasetAllRxSramCompare", Pins,             SramRxMatchComp, Toggle_01_2k,   AllRxSymbolInstr);
                    SERDES.DefineDataset ("DatasetRx1SramCompare",   "SerdesRxLane1P", SramRxMatchComp, Toggle_01_2k,   AllRxSymbolInstr);
                    SERDES.DefineDataset ("DatasetRx2SramCompare",   "SerdesRxLane2P", SramRxMatchComp, Toggle_01_2k,   AllRxSymbolInstr);
                }
            }
            if (builtIn == true) {
                DatasetStruct BiToggle_1   ("Compare", "", "TOGGLE", "COUNT 2048");
                DatasetStruct BiPrbs7      ("Compare", "", "PRBS7",    "INIT 1,  COUNT 0x1000");
                DatasetStruct BiPrbs15     ("Compare", "", "PRBS15",   "INIT 16, COUNT 0x1000");
                DatasetStruct BiPrbs23     ("Compare", "", "PRBS23",   "INIT 32,  COUNT 0x1000");
                DatasetStruct BiPrbs31     ("Compare", "", "PRBS31",   "INIT 64, COUNT 0x1000");
                DatasetStruct BiPrbs7Inv   ("Compare", "", "PRBS7_INV",   "INIT 1,  COUNT 0x1000");
                DatasetStruct BiPrbs15Inv  ("Compare", "", "PRBS15_INV",  "INIT 16, COUNT 0x1000");
                DatasetStruct BiPrbs23Inv  ("Compare", "", "PRBS23_INV",  "INIT 32,  COUNT 0x1000");
                DatasetStruct BiPrbs31Inv  ("Compare", "", "PRBS31_INV",  "INIT 64, COUNT 0x1000");
                DatasetStruct BiAllZero    ("Compare", "", "ALL_ZERO", "COUNT 1024");
                DatasetStruct BiAllOne     ("Compare", "", "ALL_ONE",  "COUNT 1024");
                DatasetStruct BiK28_5      ("Compare", "", "K28_5",    "COUNT 0x400");

                SERDES.DefineDataset ("DatasetRxBiToggle1", Pins, BiToggle_1);
                SERDES.DefineDataset ("DatasetRxBiPrbs7",   Pins, BiPrbs7);
                SERDES.DefineDataset ("DatasetRxBiPrbs15",  Pins, BiPrbs15);
                SERDES.DefineDataset ("DatasetRxBiPrbs23",  Pins, BiPrbs23);
                SERDES.DefineDataset ("DatasetRxBiPrbs31",  Pins, BiPrbs31);
                SERDES.DefineDataset ("DatasetRxBiPrbs7Inv",   Pins, BiPrbs7Inv);
                SERDES.DefineDataset ("DatasetRxBiPrbs15Inv",  Pins, BiPrbs15Inv);
                SERDES.DefineDataset ("DatasetRxBiPrbs23Inv",  Pins, BiPrbs23Inv);
                SERDES.DefineDataset ("DatasetRxBiPrbs31Inv",  Pins, BiPrbs31Inv);
                SERDES.DefineDataset ("DatasetRxBiAllZero", Pins, BiAllZero);
                SERDES.DefineDataset ("DatasetRxBiAllOne",  Pins, BiAllOne);
                SERDES.DefineDataset ("DatasetRxBiK28_5",   Pins, BiK28_5);
            }
        }
        else {
            StringS1D AllTxSymbolInstr (Pins.GetNumPins(), "");  // Empty
//            std::cout << "Define Send Datasets ..." << std::endl;
//            std::cout << "Define Send Datasets ..." << std::endl;
            if (whichLoc == LOC_DRAM) {
                // Define Send Datasets -- DRAM
                DatasetStruct DramRpt8 ("Drive", "DRAM", "", "RPT 8");
                DatasetStruct DramRpt4 ("Drive", "DRAM", "", "RPT 4");
                DatasetStruct DramRpt2 ("Drive", "DRAM", "", "RPT 2");
                DatasetStruct DramWave ("Drive", "DRAM", "", "");
                SERDES.DefineDataset ("DatasetTxDram1", Pins, DramRpt8, Toggle_10_1k, AllTxSymbolInstr);
                SERDES.DefineDataset ("DatasetTxDram2", Pins, DramRpt4, Toggle_01_2k, AllTxSymbolInstr);
                SERDES.DefineDataset ("DatasetTxDram3", Pins, DramRpt2, Toggle_10_1k, AllTxSymbolInstr);
                SERDES.DefineDataset ("DatasetTxDram4", Pins, DramWave, Toggle_01_2k, AllTxSymbolInstr);
            } else if (whichLoc == LOC_SRAM) {
                // Define Send Datasets -- SRAM
                DatasetStruct SramRpt8   ("Drive", "SRAM", "", "RPT 8");
                DatasetStruct SramRpt4   ("Drive", "SRAM", "", "RPT 4");
                DatasetStruct SramRpt2   ("Drive", "SRAM", "", "RPT 2");
                DatasetStruct SramWave   ("Drive", "SRAM", "", "");
                SERDES.DefineDataset ("DatasetTxSram1", Pins, SramRpt8, Toggle_10_1k, AllTxSymbolInstr);
                SERDES.DefineDataset ("DatasetTxSram2", Pins, SramRpt4, Toggle_01_2k, AllTxSymbolInstr);
                SERDES.DefineDataset ("DatasetTxSram3", Pins, SramRpt2, Toggle_10_1k, AllTxSymbolInstr);
                SERDES.DefineDataset ("DatasetTxSram4", Pins, SramWave, Toggle_01_2k, AllTxSymbolInstr);
            }
            if (builtIn == true) {
                // Define Send Datasets -- Built-in
                DatasetStruct BiToggle_1   ("Drive", "", "TOGGLE",   "COUNT 2048");
                DatasetStruct BiPrbs7      ("Drive", "", "PRBS7",    "INIT 1,  COUNT 0x1000");
                DatasetStruct BiPrbs15     ("Drive", "", "PRBS15",   "INIT 16, COUNT 0x1000");
                DatasetStruct BiPrbs23     ("Drive", "", "PRBS23",   "INIT 32,  COUNT 0x1000");
                DatasetStruct BiPrbs31     ("Drive", "", "PRBS31",   "INIT 64, COUNT 0x1000");
                DatasetStruct BiPrbs7Inv      ("Drive", "", "PRBS7_INV",    "INIT 1,  COUNT 0x1000");
                DatasetStruct BiPrbs15Inv     ("Drive", "", "PRBS15_INV",   "INIT 16, COUNT 0x1000");
                DatasetStruct BiPrbs23Inv     ("Drive", "", "PRBS23_INV",   "INIT 32,  COUNT 0x1000");
                DatasetStruct BiPrbs31Inv     ("Drive", "", "PRBS31_INV",   "INIT 64, COUNT 0x1000");
                DatasetStruct BiAllZero    ("Drive", "", "ALL_ZERO", "COUNT 1024");
                DatasetStruct BiAllOne     ("Drive", "", "ALL_ONE",  "COUNT 1024");
                DatasetStruct BiK28_5      ("Drive", "", "K28_5",    "COUNT 0x400");

                SERDES.DefineDataset ("DatasetTxBiToggle1", Pins, BiToggle_1);
                SERDES.DefineDataset ("DatasetTxBiPrbs7",   Pins, BiPrbs7);
                SERDES.DefineDataset ("DatasetTxBiPrbs15",  Pins, BiPrbs15);
                SERDES.DefineDataset ("DatasetTxBiPrbs23",  Pins, BiPrbs23);
                SERDES.DefineDataset ("DatasetTxBiPrbs31",  Pins, BiPrbs31);
                SERDES.DefineDataset ("DatasetTxBiPrbs7Inv",   Pins, BiPrbs7Inv);
                SERDES.DefineDataset ("DatasetTxBiPrbs15Inv",  Pins, BiPrbs15Inv);
                SERDES.DefineDataset ("DatasetTxBiPrbs23Inv",  Pins, BiPrbs23Inv);
                SERDES.DefineDataset ("DatasetTxBiPrbs31Inv",  Pins, BiPrbs31Inv);
                SERDES.DefineDataset ("DatasetTxBiAllZero", Pins, BiAllZero);
                SERDES.DefineDataset ("DatasetTxBiAllOne",  Pins, BiAllOne);
                SERDES.DefineDataset ("DatasetTxBiK28_5",   Pins, BiK28_5);
            }
        }
    }
} // namespace


// API's
//   DatasetStruct
//      1. Create empty DatasetStruct
//      2. Create valid DatasetStruct with different parameters ("","","","")
//   DefineDataset
//      1. Valid name
//     -1. Invalid name (Empty, Null)
//      2. Valid pins (Pin (RxP+N, TxP+N)) with Valid DatasetStruct (mode)
//     -2. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, MixOfTxRxSerdesPins, ...)
//      3. Valid DatasetStruct (Valid mode, location, builtIn, instruction)
//     -3. Invalid DatasetStruct (mode w/pins, location w/builtIn, builtIn, instructions)
//      4. Redefinintion of Dataset
//      6. Valid Symbol Data (UnsignedS1D, M1D, S2D, M2D) - TBD
//      7. Valid Symbol Instructions (Instr, Operand, Multiple Instr, Symbol number, Multiple number) - TBD
//     -7. Invalid Symbol Instructions (Instr, Instr Operand, Symbol numbers boundry, pin types) - TBD
//   DeleteWaveform
//  *   1. Delete valid Dataset (multiple dataset, out-of-order deletion)
//  *  -1. Delete non-existing dataset
//   GetWaveformNames
//  *   1. Pins = Tx Pin (2 Datasets), Rx Pin (1 Dataset), No Datasets
//   AddDataset
//  *   1. Valid Sequence, Valid Dataset (Seq1, Dataset1) All TX and RX Setting needs checking
//  *   2. Valid set of Pins (pins for defined dataset is subset of pins for defined sequence)
//     -2. Invalid set of Pins (defined dataset is larger than defined sequence,
//           dataset pins not part of defined sequence, not all pins defined in sequence have dataset)
//     -2. Invalid Sequence name
//     -3. Invalid Dataset (e.g., Use TX setting for RX Seq and Use RX setting for TX Seq)
//   DefineSequence
//      1. Add mix of Wavelets and Datasets
//     -1. Add mix of invalid wavelet and datasets
//   DeleteAllSequences
//  *   1. Delete when > 2 datasets are defined
//      2. Delete when mix of datasets and wavelets are defined
//   GetSeqEntryCount
//  *   1. Valid Sequence (1 dataset, > 1 dataset, mix of wavelets and datasets)
//   GetSeqEntrySettings
//  *   1. Valid Sequence, Valid Index (1 dataset, > 1 dataset, mix of wavelets and datasets)
//   DeleteAllWaveforms (Ensure GetSequenceNames () and GetWaveformNames () is empty)
//  *   1. Delete Datasets > 2, Datasets = 0
//  *   2. Delete when at least one dataset is used in a Sequence
//  *   3. Delete mix of waveforms and datasets

// HELP, Jeff : How do we test a condition that will cause a UTL_ReportError ?
//   Set the environment variable LTX_UT_ERROR_HANDLER Learn
//   Run the UT - this records any error in the .err file
//   When done unset the environment variable.
//   Check in the .err file

#if ENABLE_SEQ_ENTRY_SETTINGS_TEST
TEST(TestGetSeqEntrySettings)
{
    std::cout << "=== Start GetSeqEntrySettings and GetSeqEntryCount Test ===" << std::endl;
    SERDES.DeleteAllWaveforms ();

    StringS SeqEntrySettings;
    UnsignedS SeqEntryCount;
    UnsignedM1D waveformData ((1024 * 1) / 2, 0x02AA02AA);
    UnsignedM1D symbolData;
    PinML SerdesTxPins = "SerdesTxLane1+SerdesTxLane2";
    PinML SerdesRxPins = "SerdesRxLane1+SerdesRxLane2";
    int index;

    // No defined sequence
    cout << "... No defined sequence" << endl;
    SeqEntryCount = SERDES.GetSeqEntryCount("SerdesTxSequence");
    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 0, true);

    // Empty Sequence
    cout << "... Empty sequence" << endl;
    SERDES.DefineSequence("SerdesTxSequence", SerdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.EndSequence("SerdesTxSequence");
    SeqEntryCount = SERDES.GetSeqEntryCount("SerdesTxSequence");
    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 0, true);

    SERDES.DeleteAllWaveforms ();
    // Send Sequence and waveforms
    cout << "... Send Sequence and waveforms" << std::endl;
    DatasetStruct configTx ("Drive", "DRAM", "", "RPT 3");
    StringS1D TxSymbolInstr (2," ");
    TxSymbolInstr[0] = "0: OOB ON, JITTER ON";
    TxSymbolInstr[1] = "256: OOB OFF";

    SERDES.DefineSendWaveform ("SerdesSendWaveform", SerdesTxPins, waveformData);
    SERDES.DefineDataset ("SerdesTxDataset",  SerdesTxPins, configTx, waveformData, TxSymbolInstr);

    SERDES.DefineSequence("SerdesTxSequence", SerdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset("SerdesTxSequence","SerdesTxDataset");
        SERDES.AddWavelet("SerdesTxSequence", "SerdesSendWaveform", "JITTER ON, OOB OFF");
        SERDES.AddDataset("SerdesTxSequence","SerdesTxDataset");
        SERDES.AddWavelet("SerdesTxSequence", "SerdesSendWaveform", "JITTER ON");
    SERDES.EndSequence("SerdesTxSequence");

    SeqEntryCount = SERDES.GetSeqEntryCount("SerdesTxSequence");
    CHECK( SeqEntryCount == 4 );

    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 0, false);
    StringS TxSeqEntrySetting1("RPT 3");
    CHECK(SeqEntrySettings == TxSeqEntrySetting1);
//    cout << "Wavelet Settings 1: " << SeqEntrySettings << endl;

    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 0, true);
    StringS TxSeqEntrySetting2( "RPT 3, JITTER OFF, OOB OFF" );
    CHECK(SeqEntrySettings == TxSeqEntrySetting2);
//    cout << "Wavelet Settings all 1: " << SeqEntrySettings << endl;

    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 1, false);
    StringS TxSeqEntrySetting3( "JITTER ON, OOB OFF" );
    CHECK(SeqEntrySettings == TxSeqEntrySetting3);
//    cout << "Wavelet Settings 2: " << SeqEntrySettings << endl;

    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 1, true);
    StringS TxSeqEntrySetting4( "RPT 1, JITTER ON, OOB OFF" );
    CHECK(SeqEntrySettings == TxSeqEntrySetting4);
//    cout << "Wavelet Settings all 2: " << SeqEntrySettings << endl;

    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 3, false);
    StringS TxSeqEntrySetting5( "JITTER ON" );
    CHECK(SeqEntrySettings == TxSeqEntrySetting5);
//    cout << "Wavelet Settings 4: " << SeqEntrySettings << endl;

    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 3, true);
    StringS TxSeqEntrySetting6( "RPT 1, JITTER ON, OOB OFF" );
    CHECK(SeqEntrySettings == TxSeqEntrySetting6);
//    cout << "Wavelet Settings all 4: " << SeqEntrySettings << endl;

    // Invalid index
    SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesTxSequence", 4, true);

    //*************************************************
    // Capture sequences and waveforms
    cout << "... Capture Sequence and waveforms" << std::endl;
   UnsignedM1D rxDataM1D(1024);

    StringS1D WaveletRxInstr(10,"");
    StringS1D WaveletRxMatch(10,"");
    StringS1D SerdesRxDataset(10,"");

    // Help - how to test COUNT, should this be returned in GetSeqEntrySettings() ?
    // Help - same with INIT
    // Help - same with KA
    // Help - same with SUB

    // Step 1. add new Datastruct segment instructions pattern
    WaveletRxInstr[0] = "";
    WaveletRxInstr[1] = "TRACK OFF, MATCH1 ON";
    WaveletRxInstr[2] = "RPT 2, SUB 2, TRACK ON, MATCH2 ON";
    WaveletRxInstr[3] = "SUB 0x2, TRACK OFF, MATCH3 ON";
    WaveletRxInstr[4] = "RPT 0x3, TRACK ON, MATCH4 ON, EYEMASK ON";
    WaveletRxInstr[5] = "TRACK ON, MATCH4 ON, EYEMASK ON";
    WaveletRxInstr[6] = "SYNC ON, TRACK OFF, EYEMASK ON";

    // Step 2. add expected result
    WaveletRxMatch[0] = "RPT 1, SUB 1, TRACK ON, CMODE ACQ, SYNC OFF, MATCH1 OFF, MATCH2 OFF, MATCH3 OFF, MATCH4 OFF, EYEMASK OFF";
    WaveletRxMatch[1] = "RPT 1, SUB 1, TRACK OFF, CMODE ACQ, SYNC OFF, MATCH1 ON, MATCH2 OFF, MATCH3 OFF, MATCH4 OFF, EYEMASK OFF";
    WaveletRxMatch[2] = "RPT 2, SUB 2, TRACK ON, CMODE ACQ, SYNC OFF, MATCH1 OFF, MATCH2 ON, MATCH3 OFF, MATCH4 OFF, EYEMASK OFF";
    WaveletRxMatch[3] = "RPT 1, SUB 2, TRACK OFF, CMODE ACQ, SYNC OFF, MATCH1 OFF, MATCH2 OFF, MATCH3 ON, MATCH4 OFF, EYEMASK OFF";
    WaveletRxMatch[4] = "RPT 3, SUB 1, TRACK ON, CMODE ACQ, SYNC OFF, MATCH1 OFF, MATCH2 OFF, MATCH3 OFF, MATCH4 ON, EYEMASK ON";
    WaveletRxMatch[5] = "RPT 1, SUB 1, TRACK ON, CMODE ACQ, SYNC OFF, MATCH1 OFF, MATCH2 OFF, MATCH3 OFF, MATCH4 ON, EYEMASK ON";
    WaveletRxMatch[6] = "RPT 1, SUB 1, TRACK OFF, CMODE ACQ, SYNC ON, MATCH1 OFF, MATCH2 OFF, MATCH3 OFF, MATCH4 OFF, EYEMASK ON";

    // Step 3. add correspondig dataset names
    SerdesRxDataset[0] = "SerdesRxDataset_0";
    SerdesRxDataset[1] = "SerdesRxDataset_1";
    SerdesRxDataset[2] = "SerdesRxDataset_2";
    SerdesRxDataset[3] = "SerdesRxDataset_3";
    SerdesRxDataset[4] = "SerdesRxDataset_4";
    SerdesRxDataset[5] = "SerdesRxDataset_5";
    SerdesRxDataset[6] = "SerdesRxDataset_6";

    // Step 4. update dataset counts
    int datasetCount = 7;
    int waveletCount = 1;

    const DatasetStruct configRx[] = { DatasetStruct("Acquire", "SRAM", "", WaveletRxInstr[0]),
                                 DatasetStruct("Acquire", "SRAM", "", WaveletRxInstr[1]),
                                 DatasetStruct("Acquire", "SRAM", "", WaveletRxInstr[2]),
                                 DatasetStruct("Acquire", "SRAM", "", WaveletRxInstr[3]),
                                 DatasetStruct("Acquire", "SRAM", "", WaveletRxInstr[4]),
                                 DatasetStruct("Acquire", "SRAM", "", WaveletRxInstr[5]),
                                 DatasetStruct("Acquire", "SRAM", "", WaveletRxInstr[6])
                                };

    // Define datasets
    for (index = 0; index < datasetCount; index++) {
        SERDES.DefineDataset (SerdesRxDataset[index], SerdesRxPins, configRx[index], rxDataM1D, UTL_VOID);
    }

    // Define waveforms
    SERDES.DefineCaptureWaveform ("SerdesCaptureWaveform", SerdesRxPins, 1024 * 8);

    // Define Sequence
    SERDES.DefineSequence("SerdesRxSequence", SerdesRxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddMatchWord   ("SerdesRxSequence", SerdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
        SERDES.AddMatchWord   ("SerdesRxSequence", SerdesRxPins, "1010101010 1010101010 1010101010 1010101010", 2);
        SERDES.AddMatchWord   ("SerdesRxSequence", SerdesRxPins, "1010101010 1010101010 1010101010 1010101010", 3);
        SERDES.AddMatchWord   ("SerdesRxSequence", SerdesRxPins, "1010101010 1010101010 1010101010 1010101010", 4);
        for (index = 0; index < datasetCount; index++) {
            SERDES.AddDataset ("SerdesRxSequence", SerdesRxDataset[index]);
        }
        SERDES.AddWavelet("SerdesRxSequence", "SerdesCaptureWaveform", "TRACK ON, EYEMASK ON");
    SERDES.EndSequence("SerdesRxSequence");

    // Verify number of datasets and waveforms defined in sequence
    SeqEntryCount = SERDES.GetSeqEntryCount("SerdesRxSequence");
    CHECK( SeqEntryCount == datasetCount + waveletCount );

    // Verify GetSeqEntrySettings for each dataset
    for ( index = 0; index < datasetCount; index++ ) {
        SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesRxSequence", index, false);
        CHECK(SeqEntrySettings == WaveletRxInstr[index] );

        SeqEntrySettings = SERDES.GetSeqEntrySettings("SerdesRxSequence", index, true);
        CHECK(SeqEntrySettings == WaveletRxMatch[index] );
    }

    std::cout << "=== End GetSeqEntrySettings and GetSeqEntryCount Test ===" << std::endl;
}
#endif // ENABLE_SEQ_ENTRY_SETTINGS_TEST

#if ENABLE_DATASET_STRUCT_TEST
TEST(TestHsioDatasetStruct)
{
    std::cout << std::endl << "=== Start of TestHsioDatasetStruct test ===" << std::endl;

    //  API's Tested with TestHsioDatasetStruct
    //   DatasetStruct
    //      1. Create empty DatasetStruct
    //      2. Create valid DatasetStruct with different parameters ("","","","")

    // Create with different parameters
    DatasetStruct config;
    DatasetStruct config1  ("Drive");
    DatasetStruct config1a ("Drive", "");
    DatasetStruct config2  ("", "SRAM");
    DatasetStruct config2a ("", "SRAM", "");
    DatasetStruct config3  ("", "", "TOGGLE");
    DatasetStruct config3a ("", "", "TOGGLE", "");
    DatasetStruct config4  ("", "", "", "RPT 4");

    std::cout << "=== End of TestHsioDatasetStruct test ===" << std::endl;
}
#endif

#if ENABLE_DEFINE_DATASET_TEST
TEST(TestHsioDefineDataset)
{
    std::cout << std::endl << "=== Start of TestHsioDefineDataset test ===" << std::endl;

    //  API's Tested with TestHsioDataset
    //    DefineDataset
    //         [x] 1. Valid name
    //         [x] 2. Valid pins
    //                [x] a. Valid pins (Pin TxP+N) with Valid DatasetStruct Mode (Default/Drive)
    //                [x] b. Valid pins (Pin RxP+N) with Valid DatasetStruct Mode (Acquire/Compare/Mask)
    //         [x] 3. Valid DatasetStruct
    //                [x] a. Valid DatasetStruct (Valid location)
    //                [x] b. Valid DatasetStruct (Valid builtIn)
    //                [x] c. Valid DatasetStruct (Valid instruction)
    //         [x] 4. Redefinition of Dataset
    //         [ ] 5. Valid Symbol Data
    //                [x] a.  UnsignedS1D
    //                [x] b.  UnsignedM1D
    //                [ ] c.  UnsignedS2D
    //                [x] d.  UnsignedM2D
    //         [ ] 6. Valid Symbol Instructions (Instr, Operand, Multiple Instr, Symbol number, Multiple number)
    //
    //         [ ] -1. Invalid name (Empty, Null)
    //         [ ] -2. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, MixOfTxRxSerdesPins, ...)
    //         [ ] -3. Invalid DatasetStruct (mode w/pins, location w/builtIn, builtIn, instructions)
    //         [ ] -7. Invalid Symbol Instructions (Instr, Instr Operand, Symbol numbers boundry, pin types)
    //
    //    DeleteWaveform
    //         [x] 1. Delete valid Dataset (multiple dataset, out-of-order deletion)
    //         [ ] -1. Delete non-existing dataset
    //
    //    GetWaveformNames
    //         [x] 1a. Pin (Tx and Rx) with multiple Datasets
    //         [x] 1b. Pin (Tx and Rx) with 1 Dataset
    //         [x] 1c. Pin (Tx and Rx) No Datasets
    //         [ ] 1d. Mix of Datasets and Waveforms
    //
    //    DeleteAllWaveforms
    //         [x] 1.  Delete Datasets - Ensure GetWaveformNames () is empty
    //             [x] a. Delete Datasets > 2
    //             [x] b. Datasets = 0
    //         [x] 2. Delete mix of waveforms and datasets - Ensure GetWaveformNames () is empty

    SERDES.DeleteAllWaveforms();

    PinM singlePin;
    PinML serdesPin;

    StringS1D expectDatasetNames (4);
    expectDatasetNames[0] = "";
    expectDatasetNames[1] = "";
    expectDatasetNames[2] = "";
    expectDatasetNames[3] = "";

    // GetWaveformNames
    // 1c.  No Datasets (Tx and Rx)
    cout << "Get Waveform Names" << endl;
    singlePin = "SerdesTxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // DefineDataset
    // 1. Valid name
    // 2a. Valid pins - Tx, Valid Mode (Default to Drive)
    PinML TxLane1Pins = "SerdesTxLane1";
    PinML AllTxPins   = "AllSerdesTxLanes";
    UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
    StringS1D TxSymbolInstr (TxLane1Pins.GetNumPins(), "");  // Empty
    StringS1D AllTxSymbolInstr (AllTxPins.GetNumPins(), "");  // Empty

    DatasetStruct configTx1; // Default to 'Drive'
    std::cout << "Defining 'Drive' Serdes Dataset with Tx pins ..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", TxLane1Pins, configTx1, Toggle_10_1k, TxSymbolInstr);

    // GetWaveformNames
    // 1b.  1 Datasets - Tx
    expectDatasetNames[0] = "SerdesTxDatasetLane1";
    singlePin = "SerdesTxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    expectDatasetNames[0] = "";
    singlePin = "SerdesTxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // DefineDataset
    // 1. Valid name
    // 2b. Valid pins - Rx, Valid Mode - Acquire
    PinML AllRxPins = "AllSerdesRxLanes";
    UnsignedM1D AllRxLanesWF ((1024 * 1) / 2, 0);
    StringS1D AllRxSymbolInstr (AllRxPins.GetNumPins(), "");  // Empty

    DatasetStruct configRx1 ("Acquire", "SRAM", "", "COUNT 32");
    std::cout << "Defining 'Acquire' Serdes Dataset with Rx pins ..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", configRx1);

    // GetWaveformNames
    // 1b.  1 Datasets - Rx
    expectDatasetNames[0] = "SerdesRxDatasetLane1";
    singlePin = "SerdesRxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    expectDatasetNames[0] = "SerdesTxDatasetLane1";
    singlePin = "SerdesTxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // DefineDataset
    // 4. Redefine Dataset
    // 1. Valid name,
    // 2b. Valid pins - Rx, Valid Mode - Compare
    DatasetStruct configRx2 ("Compare");
    std::cout << "Re-Defining Serdes Dataset with Rx pins, mode 'Compare' ..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", configRx2, AllRxLanesWF, AllRxSymbolInstr);

    expectDatasetNames[0] = "SerdesRxDatasetLane1";
    singlePin = "SerdesRxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    expectDatasetNames[0] = "SerdesTxDatasetLane1";
    singlePin = "SerdesTxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // DefineDataset
    // 4. Redefine Dataset
    // 1. Valid name,
    // 2b. Valid pins - Rx, Valid Mode - Mask
    DatasetStruct configRx3 ("Mask", "", "", "COUNT 32");
    std::cout << "Re-Defining Serdes Dataset with Rx pins, mode 'Mask' ..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", configRx3);

    expectDatasetNames[0] = "SerdesRxDatasetLane1";
    singlePin = "SerdesRxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // DeleteWaveform
    // 1. With multiple datasets, out-of-order delete
    expectDatasetNames[0] = "";
    std::cout << "Delete Serdes Dataset 'SerdesRxDatasetLane1' ..." << std::endl;
    SERDES.DeleteWaveform ("SerdesRxDatasetLane1");
    singlePin = "SerdesRxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // DeleteWaveform
    // 1. Single dataset
    expectDatasetNames[0] = "";
    std::cout << "Delete Serdes Dataset 'SerdesTxDatasetLane1' ..." << std::endl;
    SERDES.DeleteWaveform ("SerdesTxDatasetLane1");
    singlePin = "SerdesTxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // DefineDataset
    // 1. Valid name
    // 2a. Valid pins - Tx, Valid Mode (Default/Drive)
    std::cout << "Defining multiple Datasets, 2 'Drive' and 1 'Acquire' ..." << std::endl;
    DatasetStruct configTx2;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configTx2, Toggle_10_1k, AllTxSymbolInstr);
    DatasetStruct configTx2a ("Drive");
    SERDES.DefineDataset ("SerdesTxDataset2Lane1", "AllSerdesTxLanes", configTx2a, Toggle_10_1k, AllTxSymbolInstr);
    DatasetStruct configRx4 ("Acquire", "SRAM", "", "COUNT 32");
    SERDES.DefineDataset ("SerdesRxDatasetLane1",  "AllSerdesRxLanes", configRx4);

    // GetWaveformNames
    // 1c.  2 Datasets - Tx
    std::cout << "GetWaveformNames for Tx pin ..." << std::endl;
    singlePin = "SerdesTxLane1P";
    // The Names will come out in the opposite order that they were defined
    expectDatasetNames[1] = "SerdesTxDatasetLane1";
    expectDatasetNames[0] = "SerdesTxDataset2Lane1";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // 1b.  1 Datasets - Rx
    std::cout << "GetWaveformNames for Rx pin ..." << std::endl;
    singlePin = "SerdesRxLane1P";
    expectDatasetNames[0] = "SerdesRxDatasetLane1";
    expectDatasetNames[1] = "";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // 1c.  2 Datasets - Rx
    std::cout << "Adding a second 'Acquire' Dataset and GetWaveformNames for Rx pin..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDataset2Lane1",  "AllSerdesRxLanes", configRx4);
    // The Names will come out in the opposite order that they were defined
    expectDatasetNames[1] = "SerdesRxDatasetLane1";
    expectDatasetNames[0] = "SerdesRxDataset2Lane1";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    std::cout << "Adding a SendWaveform, CaptureWaveform the GetWaveformNames for Rx pin..." << std::endl;
    SERDES.DefineSendWaveform ("SendToggle_10_1k", "AllSerdesTxLanes", Toggle_10_1k);
    SERDES.DefineCaptureWaveform ("CaptureRxTrack_8k", "AllSerdesRxLanes", 1024 * 8);
    // The dataset names should still be the same
    singlePin = "SerdesTxLane1P";
    expectDatasetNames[0] = "SerdesTxDataset2Lane1";
    expectDatasetNames[1] = "SendToggle_10_1k";
    expectDatasetNames[2] = "SerdesTxDatasetLane1";

    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    std::cout << "GetWaveformNames for Tx pin..." << std::endl;
    singlePin = "SerdesTxLane1P";
    // The Names will come out in the opposite order that they were defined
    expectDatasetNames[0] = "SerdesTxDataset2Lane1";
    expectDatasetNames[1] = "SendToggle_10_1k";
    expectDatasetNames[2] = "SerdesTxDatasetLane1";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // Delete all datasets - using DeleteAllWaveforms
    // 1a. Delete more than 2 Datasets
    std::cout << "Delete All Serdes Datasets > 2 defined..." << std::endl;
    SERDES.DeleteAllWaveforms ();
    expectDatasetNames[0] = "";
    singlePin = "SerdesTxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesTxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane1N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2P";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);
    singlePin = "SerdesRxLane2N";
    checkDatasetNames (testResults_, m_details, singlePin, expectDatasetNames);

    // Delete all datasets - using DeleteAllWaveforms
    // 1b. 0 Datasets
    std::cout << "Delete All Serdes Datasets, 0 defined..." << std::endl;
    SERDES.DeleteAllWaveforms ();


    // DefineDataset
    // 3a.  Valid DatasetStruct Location (SRAM/DRAM)
    std::cout << "Define Datasets with Valid DatasetStruct Location..." << std::endl;
    {
        DatasetStruct configLocation1 ("Drive",   "SRAM", "", "");
        DatasetStruct configLocation2 ("Drive",   "DRAM", "", "");
        DatasetStruct configLocation3 ("Acquire", "SRAM", "", "COUNT 32");
        DatasetStruct configLocation4 ("Acquire", "DRAM", "", "COUNT 32");
        DatasetStruct configLocation5 ("Compare", "SRAM", "", "");
        DatasetStruct configLocation6 ("Compare", "DRAM", "", "");
        DatasetStruct configLocation7 ("Mask",    "SRAM", "", "COUNT 1024"); // Mask should be a NOP for Location
        DatasetStruct configLocation8 ("Mask",    "DRAM", "", "COUNT 1024");
        SERDES.DefineDataset ("SerdesTxDatasetLoc1", "AllSerdesTxLanes", configLocation1, Toggle_10_1k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesTxDatasetLoc2", "AllSerdesTxLanes", configLocation2, Toggle_10_1k, AllTxSymbolInstr);
        SERDES.DefineDataset ("SerdesRxDatasetLoc1", "AllSerdesRxLanes", configLocation3);
        SERDES.DefineDataset ("SerdesRxDatasetLoc2", "AllSerdesRxLanes", configLocation4);
        SERDES.DefineDataset ("SerdesRxDatasetLoc3", "AllSerdesRxLanes", configLocation5, AllRxLanesWF, AllRxSymbolInstr);
        SERDES.DefineDataset ("SerdesRxDatasetLoc4", "AllSerdesRxLanes", configLocation6, AllRxLanesWF, AllRxSymbolInstr);
        SERDES.DefineDataset ("SerdesRxDatasetLoc5", "AllSerdesRxLanes", configLocation7);
        SERDES.DefineDataset ("SerdesRxDatasetLoc6", "AllSerdesRxLanes", configLocation8);
        SERDES.DeleteAllWaveforms ();
    }
    // DefineDataset
    // 3b.  Valid DatasetStruct BuiltIn ()
    std::cout << "Define Datasets with Valid DatasetStruct BuiltIns..." << std::endl;
    {
        DatasetStruct configBuiltIn1 ("Drive", "", "PRBS7",    "COUNT 256, INIT 1");  // PRBS requires a initial seed value
        DatasetStruct configBuiltIn2 ("Drive", "", "PRBS15",   "COUNT 256, INIT -2"); // negative number is a valid seed
        DatasetStruct configBuiltIn3 ("Drive", "", "PRBS23",   "COUNT 256, INIT 3");
        DatasetStruct configBuiltIn4 ("Drive", "", "PRBS31",   "COUNT 256, INIT 4");
        DatasetStruct configBuiltIn1_Inv ("Drive", "", "PRBS7_INV",    "COUNT 256, INIT 1"); // PRBS requires a initial seed value
        DatasetStruct configBuiltIn2_Inv ("Drive", "", "PRBS15_INV",   "COUNT 256, INIT 2");
        DatasetStruct configBuiltIn3_Inv ("Drive", "", "PRBS23_INV",   "COUNT 256, INIT 3");
        DatasetStruct configBuiltIn4_Inv ("Drive", "", "PRBS31_INV",   "COUNT 256, INIT 4");
        DatasetStruct configBuiltIn5 ("Drive", "", "TOGGLE",   "COUNT 256");
        DatasetStruct configBuiltIn6 ("Drive", "", "ALL_ONE",  "COUNT 256");
        DatasetStruct configBuiltIn7 ("Drive", "", "ALL_ZERO", "COUNT 256");
        DatasetStruct configBuiltIn8 ("Drive", "", "K28_5",    "COUNT 256");
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn1", "AllSerdesTxLanes", configBuiltIn1);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn2", "AllSerdesTxLanes", configBuiltIn2);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn3", "AllSerdesTxLanes", configBuiltIn3);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn4", "AllSerdesTxLanes", configBuiltIn4);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn1_Inv", "AllSerdesTxLanes", configBuiltIn1_Inv);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn2_Inv", "AllSerdesTxLanes", configBuiltIn2_Inv);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn3_Inv", "AllSerdesTxLanes", configBuiltIn3_Inv);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn4_Inv", "AllSerdesTxLanes", configBuiltIn4_Inv);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn5", "AllSerdesTxLanes", configBuiltIn5);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn6", "AllSerdesTxLanes", configBuiltIn6);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn7", "AllSerdesTxLanes", configBuiltIn7);
        SERDES.DefineDataset ("SerdesTxDatasetBuiltIn8", "AllSerdesTxLanes", configBuiltIn8);
        SERDES.DeleteAllWaveforms ();
    }

    {
        DatasetStruct configBuiltIn9  ("Compare", "", "PRBS7",    "COUNT 256, INIT 1"); // PRBS requires a initial seed value
        DatasetStruct configBuiltIn10 ("Compare", "", "PRBS15",   "COUNT 256, INIT 2");
        DatasetStruct configBuiltIn11 ("Compare", "", "PRBS23",   "COUNT 256, INIT 3");
        DatasetStruct configBuiltIn12 ("Compare", "", "PRBS31",   "COUNT 256, INIT 4");
        DatasetStruct configBuiltIn9_Inv  ("Compare", "", "PRBS7_INV",    "COUNT 256, INIT 1"); // PRBS requires a initial seed value
        DatasetStruct configBuiltIn10_Inv ("Compare", "", "PRBS15_INV",   "COUNT 256, INIT 2");
        DatasetStruct configBuiltIn11_Inv ("Compare", "", "PRBS23_INV",   "COUNT 256, INIT 3");
        DatasetStruct configBuiltIn12_Inv ("Compare", "", "PRBS31_INV",   "COUNT 256, INIT 4");
        DatasetStruct configBuiltIn13 ("Compare", "", "TOGGLE",   "COUNT 256");
        DatasetStruct configBuiltIn14 ("Compare", "", "ALL_ONE",  "COUNT 256");
        DatasetStruct configBuiltIn15 ("Compare", "", "ALL_ZERO", "COUNT 256");
        DatasetStruct configBuiltIn16 ("Compare", "", "K28_5",    "COUNT 256");
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn1", "AllSerdesRxLanes", configBuiltIn9);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn2", "AllSerdesRxLanes", configBuiltIn10);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn3", "AllSerdesRxLanes", configBuiltIn11);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn4", "AllSerdesRxLanes", configBuiltIn12);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn1_Inv", "AllSerdesRxLanes", configBuiltIn9_Inv);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn2_Inv", "AllSerdesRxLanes", configBuiltIn10_Inv);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn3_Inv", "AllSerdesRxLanes", configBuiltIn11_Inv);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn4_Inv", "AllSerdesRxLanes", configBuiltIn12_Inv);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn5", "AllSerdesRxLanes", configBuiltIn13);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn6", "AllSerdesRxLanes", configBuiltIn14);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn7", "AllSerdesRxLanes", configBuiltIn15);
        SERDES.DefineDataset ("SerdesRxDatasetBuiltIn8", "AllSerdesRxLanes", configBuiltIn16);
        SERDES.DeleteAllWaveforms ();
    }

    // DefineDataset
    // 3c.  Valid DatasetStruct Instructions
    std::cout << "Define Datasets with Valid DatasetStruct Instructions..." << std::endl;
    {
        DatasetStruct config5 ("Drive", "", "", "RPT 0x0F");
        SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config5, Toggle_10_1k, AllTxSymbolInstr);
        DatasetStruct config6 ("Drive", "", "", "COUNT 0x1000");
        SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config6, Toggle_10_1k, AllTxSymbolInstr);
        DatasetStruct config7 ("Drive", "", "", "INIT 2");
        SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config7, Toggle_10_1k, AllTxSymbolInstr);
        DatasetStruct config8 ("Drive", "", "", "KA");
        SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config8, Toggle_10_1k, AllTxSymbolInstr);
        DatasetStruct config9 ("Drive", "", "", "SUB 4");
        SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config9, Toggle_10_1k, AllTxSymbolInstr);
        DatasetStruct config10 ("Drive", "", "", "OOB ON");
        SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config10, Toggle_10_1k, AllTxSymbolInstr);
        DatasetStruct config11 ("Drive", "", "", "JITTER ON");
        SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config11, Toggle_10_1k, AllTxSymbolInstr);

        DatasetStruct config12 ("Acquire", "", "", "RPT 35");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config12, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config13 ("Compare", "", "", "COUNT 16");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config13, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config14 ("Mask", "", "", "INIT 4");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config14, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config15 ("Acquire", "", "", "KA");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config15, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config16 ("Acquire", "", "", "SUB 16");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config16, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config17 ("Acquire", "", "", "TRACK ON");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config17, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config18 ("Acquire", "", "", "SYNC ON");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config18, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config19 ("Acquire", "", "", "MATCH1 ON");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config19, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config20 ("Acquire", "", "", "MATCH2 ON");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config20, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config21 ("Acquire", "", "", "MATCH3 ON");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config21, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config22 ("Acquire", "", "", "MATCH4 ON");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config22, AllRxLanesWF, AllRxSymbolInstr);
        DatasetStruct config23 ("Acquire", "", "", "EYEMASK ON");
        SERDES.DefineDataset ("SerdesRxDatasetLane1", "AllSerdesRxLanes", config23, AllRxLanesWF, AllRxSymbolInstr);
        // Define with SDRAM Symbol data
        SERDES.DeleteAllWaveforms ();
    }

    std::cout << "Define Datasets with symbol data..." << std::endl;
    UnsignedS1D Toggle_1100_1k ((1024 * 1) / 2, 0x00CC00CC);
    UnsignedS2D PerPinToggle_1k (AllTxPins.GetNumPins(), (1024 * 1) / 2, 0x01550155);
    UnsignedM2D PerSitePerPinToggle_0011_1k (AllTxPins.GetNumPins(), (1024 * 1) / 2, 0x03330333);

    // DefineDataset
    // 5a.  Valid Symbol Data UnsignedS1D
    // 5c.  Valid Symbol Data UnsignedS2D
    // 5d.  Valid Symbol Data UnsignedM2D
    DatasetStruct config24  ("Drive", "DRAM", "", "");
    std::cout << "  Define Datasets with UnsignedS1D symbol data..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config24, Toggle_1100_1k, AllTxSymbolInstr);
    std::cout << "  Define Datasets with UnsignedS2D symbol data..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config24, PerPinToggle_1k, AllTxSymbolInstr);
    std::cout << "  Define Datasets with UnsignedM2D symbol data..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", config24, PerSitePerPinToggle_0011_1k, AllTxSymbolInstr);
    SERDES.DeleteAllWaveforms ();


    // Exception Tests
#if EXCEPTION_TESTS_ENABLED
    // Invalid DatasetStruct ... Invalid BuiltIn

    DatasetStruct configBuiltIn1 ("Drive", "", "PRBS5",    "COUNT 256, INIT 1");  // PRBS requires a initial seed value
    DatasetStruct configBuiltIn2  ("Compare", "", "PRBS17_INV",    "COUNT 256, INIT 1"); // PRBS requires a initial seed value
    SERDES.DefineDataset ("SerdesTxDatasetBuiltIn1", "AllSerdesTxLanes", configBuiltIn1);
    SERDES.DefineDataset ("SerdesRxDatasetBuiltIn1", "AllSerdesRxLanes", configBuiltIn2);

    // Invalid DatasetStruct ... Mode vs. Instructions
    std::cout << "Exception testing of DatasetStruct ..." << std::endl;
    DatasetStruct configExecption1("Drive", "", "", "TRACK ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configExecption1);
    DatasetStruct configExecption2 ("Drive", "", "", "SYNC ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configExecption2);
    DatasetStruct configExecption3 ("Drive", "", "", "MATCH1 ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configExecption3);
    DatasetStruct configExecption4 ("Drive", "", "", "MATCH2 ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configExecption4);
    DatasetStruct configExecption5 ("Drive", "", "", "MATCH3 ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configExecption5);
    DatasetStruct configExecption6 ("Drive", "", "", "MATCH4 ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configExecption6);
    DatasetStruct configExecption7 ("Drive", "", "", "EYEMASK ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configExecption7);

    // Illegal segment instructions for capture dataset -
    DatasetStruct configExecption8 ("Acquire", "", "", "OOB ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesRxLanes", configExecption8);
    DatasetStruct configExecption9 ("Mask"   , "", "", "JITTER ON");
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesRxLanes", configExecption9);

    std::cout << "Exception testing of Dataset ..." << std::endl;
    //     -1. Invalid name (Empty, Null)
    //     -2. Invalid pins (..., NonSerdesPin, NonSerdesPinsWithSerdesPins, MixOfTxRxSerdesPins, ...)
    //     -3. Invalid DatasetStruct (mode w/pins, location w/builtIn, builtIn, instructions)
    DatasetStruct configExecption10 ("Drive", "", "TOGGLE", "COUNT 32");
    std::cout << "  Defining 'Drive' Serdes Dataset with non-serdes pin ..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "CPU_trig1", configExecption10);

    std::cout << "  Defining 'Drive' Serdes Dataset with Rx pins..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "SerdesRxLane1", configExecption10);

    std::cout << "  Defining 'Drive' Serdes Dataset with mix of Tx pins and non-serdes pin ..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "SerdesTxLane1+CPU_trig1", configExecption10);

    std::cout << "  Defining 'Drive' Serdes Dataset with mix of Tx and Rx pins ..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "SerdesTxLane1+SerdesRxLane1", configExecption10);

    DatasetStruct configExecption11 ("Acquire", "SRAM", "", "COUNT 32");
    std::cout << "  Defining 'Acquire' Serdes Dataset with non-serdes pin ..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane1", "CPU_trig1", configExecption11);

    std::cout << "  Defining 'Acquire' Serdes Dataset with Tx pins..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane1", "SerdesTxLane1", configExecption11);

    std::cout << "  Defining 'Acquire' Serdes Dataset with mix of Rx pins and non-serdes pin ..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane1", "SerdesRxLane1+CPU_trig1", configExecption11);

    std::cout << "  Defining 'Acquire' Serdes Dataset with mix of Tx and Rx pins ..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane1", "SerdesTxLane1+SerdesRxLane1", configExecption11);

    DatasetStruct configInvalidBuiltIn ("Drive", "ALL_1", "COUNT 64");
    std::cout << "  Defining Invalid 'BuiltIn'..." << std::endl;
    SERDES.DefineDataset ("SerdesTxDatasetLane1", "AllSerdesTxLanes", configInvalidBuiltIn);

    DatasetStruct configInvalidBuiltIn2 ("Compare", "", "TOGGLE", "INIT 0, COUNT 2048");
    std::cout << "  Defining Invalid INIT value for BuiltIn waveform..." << std::endl;
    SERDES.DefineDataset ("SerdesRxDatasetLane2", "SerdesRxLane2", configInvalidBuiltIn2);
#endif


    std::cout << "Cleaning up ..." << std::endl;
    SERDES.DeleteAllWaveforms ();

    std::cout << "=== End of TestHsioDefineDataset test ===" << std::endl;
}
#endif

#if ENABLE_SEQUENCE_TEST
TEST(TestHsioSequence)
{
    bool enableDebugPrint = false;

    std::cout << std::endl << "=== Start of TestHsioSequence test ===" << std::endl;

    //   AddDataset
    //  *   1. Valid Sequence, Valid Dataset (Seq1, Dataset1) All TX and RX Setting needs checking
    //  *   2. Valid set of Pins (pins for defined dataset is subset of pins for defined sequence)
    //     -2. Invalid set of Pins (defined dataset is larger than defined sequence,
    //           dataset pins not part of defined sequence, not all pins defined in sequence have dataset)
    //     -2. Invalid Sequence name
    //     -3. Invalid Dataset (e.g., Use TX setting for RX Seq and Use RX setting for TX Seq)

    PinM singlePin;
    PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
    PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
    PinML serdesAllPins = serdesRxPins + serdesTxPins;

//    StringS1D txExpectWaveformNames (8);
//    StringS1D rxExpectWaveformNames (8);
//    UnsignedS1D txExpectWaveletCount (5);
//    UnsignedS1D rxExpectWaveletCount (5);
//    StringS1D txExpectSequenceNames (5);
//    StringS1D rxExpectSequenceNames (5);
    StringS1D txExpectWaveformNames;
    StringS1D rxExpectWaveformNames;
    UnsignedS1D txExpectWaveletCount;
    UnsignedS1D rxExpectWaveletCount;
    StringS1D txExpectSequenceNames;
    StringS1D rxExpectSequenceNames;

    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();


    UnsignedS1D Toggle_10_1k   ((1024 * 1) / 2, 0x02AA02AA);
    UnsignedS1D Toggle_01_2k   ((1024 * 2) / 2, 0x01550155);
    UnsignedS1D Toggle_0011_2k ((1024 * 2) / 2, 0x01330133);
    UnsignedS1D K28_5_1k ((1024 * 1) / 2, 0x0283017C);
    StringS1D AllTxSymbolInstr (serdesTxPins.GetNumPins(), "");  // Empty
    StringS1D AllRxSymbolInstr (serdesRxPins.GetNumPins(), "");  // Empty

    // Define a small set capture datasets
    std::cout << "Define Capture Datasets ..." << std::endl;
    DatasetStruct RxTrack_8k  ("Mask", "", "", "TRACK ON, COUNT 8192");
    DatasetStruct RxSync_1k   ("Mask", "", "", "TRACK ON, SYNC ON, COUNT 1024");
    DatasetStruct RxMatch_256 ("Mask", "", "", "TRACK ON, MATCH1 ON, COUNT 256");
    SERDES.DefineDataset ("Rx1", serdesRxPins, RxTrack_8k);
    SERDES.DefineDataset ("Rx2", serdesRxPins, RxSync_1k);
    SERDES.DefineDataset ("Rx3", serdesRxPins, RxMatch_256);

    // Define a small set of Send Datasets -- DRAM
    std::cout << "Define Send Datasets ..." << std::endl;
    DatasetStruct DramToggle_10_8k ("Drive", "DRAM", "", "RPT 8");
    DatasetStruct DramToggle_01_8k ("Drive", "DRAM", "", "RPT 4");
    DatasetStruct DramToggle_10_2k ("Drive", "DRAM", "", "RPT 2");
    DatasetStruct DramToggle_01_2k ("Drive", "DRAM", "", "");
    DatasetStruct DramK28_5_1k     ("Drive", "DRAM", "", "");
    SERDES.DefineDataset ("Tx1",  serdesTxPins,    DramToggle_10_8k, Toggle_10_1k, AllTxSymbolInstr);
    SERDES.DefineDataset ("Tx2a", "SerdesTxLane1", DramToggle_10_2k, Toggle_10_1k, AllTxSymbolInstr);
    SERDES.DefineDataset ("Tx2b", "SerdesTxLane2", DramToggle_10_2k, Toggle_10_1k, AllTxSymbolInstr);
    SERDES.DefineDataset ("Tx3",  serdesTxPins,    DramK28_5_1k, K28_5_1k, AllTxSymbolInstr);
    SERDES.DefineDataset ("Tx4",  serdesTxPins,    DramToggle_01_8k, Toggle_01_2k, AllTxSymbolInstr);

    // Define Sequences
    std::cout << "Define Send Sequences...Single Dataset" << std::endl;
    SERDES.DefineSequence ("SerdesSendSeqSingleDataset", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSendSeqSingleDataset", "Tx3");
    SERDES.EndSequence    ("SerdesSendSeqSingleDataset");

    std::cout << "Define Send Sequences...Mulitple Datasets" << std::endl;
    SERDES.DefineSequence ("SerdesSendSeqMultiDataset", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSendSeqMultiDataset", "Tx1");
      SERDES.AddDataset   ("SerdesSendSeqMultiDataset", "Tx3");
      SERDES.AddDataset   ("SerdesSendSeqMultiDataset", "Tx2a");
      SERDES.AddDataset   ("SerdesSendSeqMultiDataset", "Tx2b");
      SERDES.AddDataset   ("SerdesSendSeqMultiDataset", "Tx4");
    SERDES.EndSequence    ("SerdesSendSeqMultiDataset");

    std::cout << "Define Send Sequences...Mix of Datasets and Wavelets" << std::endl;
    SERDES.DefineSendWaveform ("TxWavelet1", serdesTxPins, Toggle_10_1k);
    SERDES.DefineSequence ("SerdesSendSeqMix", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx1");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx3");
      SERDES.AddWavelet   ("SerdesSendSeqMix", "TxWavelet1", "");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx2a");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx2b");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx4");
    SERDES.EndSequence    ("SerdesSendSeqMix");

    std::cout << "Define Capture Sequences...Multiple Datasets" << std::endl;
    SERDES.DefineSequence ("SerdesCaptureSeqMultiDataset", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddMatchWord   ("SerdesCaptureSeqMultiDataset", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqMultiDataset", "Rx1");
      SERDES.AddDataset   ("SerdesCaptureSeqMultiDataset", "Rx2");
      SERDES.AddDataset   ("SerdesCaptureSeqMultiDataset", "Rx3");
    SERDES.EndSequence    ("SerdesCaptureSeqMultiDataset");

    std::cout << "Define Capture Sequences...Mix of Datasets and Wavelets" << std::endl;
    SERDES.DefineCaptureWaveform ("RxWavelet1", serdesRxPins, 1024 * 8);
    SERDES.DefineSequence ("SerdesCaptureSeqMix", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddMatchWord   ("SerdesCaptureSeqMix", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx1");
      SERDES.AddWavelet   ("SerdesCaptureSeqMix", "RxWavelet1", "TRACK ON");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx2");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx3");
    SERDES.EndSequence    ("SerdesCaptureSeqMix");

    std::cout << "Define Capture Sequences...Single Dataset" << std::endl;
    SERDES.DefineSequence ("SerdesCaptureSeqSingleDataset", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesCaptureSeqSingleDataset", "Rx1");
    SERDES.EndSequence    ("SerdesCaptureSeqSingleDataset");

    txExpectWaveformNames.Resize (5);
    txExpectWaveformNames[0] = "Tx2a";
    txExpectWaveformNames[1] = "Tx1";
    txExpectWaveformNames[2] = "Tx3";
    txExpectWaveformNames[3] = "Tx4";
    txExpectWaveformNames[4] = "TxWavelet1";

    std::cout << "Check all the defined waveforms for Tx1P" << std::endl;
    singlePin = "SerdesTxLane1P";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames, enableDebugPrint);

    std::cout << "Check all the defined waveforms for Tx2P" << std::endl;
    singlePin = "SerdesTxLane2P";
    txExpectWaveformNames[0] = "Tx2b";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames, enableDebugPrint);

    std::cout << "Check all the defined Sequences and Wavelet counts for Tx1P" << std::endl;
    singlePin = "SerdesTxLane1P";

    txExpectWaveletCount.Resize (3);
    txExpectWaveletCount[0] = 5; // There should only be 5 wavelets in first sequence
    txExpectWaveletCount[1] = 1;
    txExpectWaveletCount[2] = 6;

    // Testing SERDES.GetEntryCount()
    txExpectSequenceNames.Resize (3);
    txExpectSequenceNames[0] = "SerdesSendSeqMultiDataset";
    txExpectSequenceNames[1] = "SerdesSendSeqSingleDataset";
    txExpectSequenceNames[2] = "SerdesSendSeqMix";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    rxExpectWaveformNames.Resize (4);
    rxExpectWaveformNames[0] = "Rx1";
    rxExpectWaveformNames[1] = "Rx2";
    rxExpectWaveformNames[2] = "Rx3";
    rxExpectWaveformNames[3] = "RxWavelet1";

    std::cout << "Check all the defined waveforms for Rx1P" << std::endl;
    singlePin = "SerdesRxLane1P";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames, enableDebugPrint);

    std::cout << "Check all the defined waveforms for Rx2P" << std::endl;
    singlePin = "SerdesRxLane2P";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames, enableDebugPrint);

    std::cout << "Check all the defined Sequences and Wavelet counts for Rx1P" << std::endl;
    singlePin = "SerdesRxLane1P";

    rxExpectWaveletCount.Resize (3);
    rxExpectWaveletCount[0] = 1; // There should only be 3 wavelets in first sequence
    rxExpectWaveletCount[1] = 4;
    rxExpectWaveletCount[2] = 3;

    rxExpectSequenceNames.Resize (3);
    rxExpectSequenceNames[0] = "SerdesCaptureSeqSingleDataset";
    rxExpectSequenceNames[1] = "SerdesCaptureSeqMix";
    rxExpectSequenceNames[2] = "SerdesCaptureSeqMultiDataset";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, rxExpectSequenceNames, rxExpectWaveletCount);

    // Todo: Delete middle sequences and verify

    std::cout << "Delete all sequences ..." << std::endl;
    SERDES.DeleteAllSequences ();
    singlePin = "SerdesTxLane1P";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesRxLane1P";
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, rxExpectSequenceNames, rxExpectWaveletCount);

    SERDES.DefineSequence ("SerdesCaptureSeqMix", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.AddMatchWord   ("SerdesCaptureSeqMix", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx1");
      SERDES.AddWavelet   ("SerdesCaptureSeqMix", "RxWavelet1", "TRACK ON");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx2");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx3");
    SERDES.EndSequence    ("SerdesCaptureSeqMix");

    SERDES.DefineSequence ("SerdesSendSeqMix", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx1");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx3");
      SERDES.AddWavelet   ("SerdesSendSeqMix", "TxWavelet1", "");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx2a");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx2b");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx4");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx1");
      SERDES.AddWavelet   ("SerdesCaptureSeqMix", "RxWavelet1", "TRACK ON");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx2");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "Rx3");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx1");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx3");
      SERDES.AddWavelet   ("SerdesSendSeqMix", "TxWavelet1", "");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx2a");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx2b");
      SERDES.AddDataset   ("SerdesSendSeqMix", "Tx4");
    SERDES.EndSequence    ("SerdesSendSeqMix");

    // Delete all waveforms...this also deletes all sequences
    std::cout << "Delete all waveforms ..." << std::endl;
    SERDES.DeleteAllWaveforms ();

    singlePin = "SerdesTxLane1P";
    checkWaveformNames (testResults_, m_details, singlePin, txExpectWaveformNames);
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, txExpectSequenceNames, txExpectWaveletCount);

    singlePin = "SerdesRxLane1P";
    checkWaveformNames (testResults_, m_details, singlePin, rxExpectWaveformNames);
    checkSequenceNamesAndWaveletCount (testResults_, m_details, singlePin, rxExpectSequenceNames, rxExpectWaveletCount);

    std::cout << "Create Capture Sequence - Dram/Cmp ..." << std::endl;
    createDatasets (serdesRxPins, RX_KIND, LOC_DRAM, MODE_CMP, false);
    SERDES.DefineSequence ("SerdesCaptureSeqDramCmp", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCaptureSeqDramCmp", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "DatasetRxTrack");
      SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "DatasetRxSync");
      SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "DatasetRxMatch");
      SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "DatasetRx1DramCompare");
      SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "DatasetRx2DramCompare");
      SERDES.AddDataset   ("SerdesCaptureSeqDramCmp", "DatasetAllRxDramCompare");
    SERDES.EndSequence    ("SerdesCaptureSeqDramCmp");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Send Sequence - Sram ..." << std::endl;
    createDatasets (serdesTxPins, TX_KIND, LOC_SRAM, MODE_DRV, false);
    SERDES.DefineSequence ("SerdesSendSeqSram", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSendSeqSram", "DatasetTxSram1");
      SERDES.AddDataset   ("SerdesSendSeqSram", "DatasetTxSram2");
      SERDES.AddDataset   ("SerdesSendSeqSram", "DatasetTxSram3");
      SERDES.AddDataset   ("SerdesSendSeqSram", "DatasetTxSram4");
      SERDES.AddDataset   ("SerdesSendSeqSram", "DatasetTxSram1");
    SERDES.EndSequence    ("SerdesSendSeqSram");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Capture Sequence - Sram/Acq ..." << std::endl;
    createDatasets (serdesRxPins, RX_KIND, LOC_SRAM, MODE_ACQ, false);
    SERDES.DefineSequence ("SerdesCaptureSeqSram", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCaptureSeqSram", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRxTrack");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRxSync");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRxMatch");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRx1SramAcq");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRx2SramAcq");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetAllRxSramAcq");
    SERDES.EndSequence   ("SerdesCaptureSeqSram");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Capture Sequence - Sram/Cmp ..." << std::endl;
    createDatasets (serdesRxPins, RX_KIND, LOC_SRAM, MODE_CMP, false);
    SERDES.DefineSequence ("SerdesCaptureSeqSramCmp", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCaptureSeqSramCmp", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqSramCmp", "DatasetRxTrack");
      SERDES.AddDataset   ("SerdesCaptureSeqSramCmp", "DatasetRxSync");
      SERDES.AddDataset   ("SerdesCaptureSeqSramCmp", "DatasetRxMatch");
      SERDES.AddDataset   ("SerdesCaptureSeqSramCmp", "DatasetRx1SramCompare");
      SERDES.AddDataset   ("SerdesCaptureSeqSramCmp", "DatasetRx2SramCompare");
      SERDES.AddDataset   ("SerdesCaptureSeqSramCmp", "DatasetAllRxSramCompare");
    SERDES.EndSequence    ("SerdesCaptureSeqSramCmp");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Send Sequence - Mix Dram, Sram ..." << std::endl;
    createDatasets (serdesTxPins, TX_KIND, LOC_SRAM, MODE_DRV, false);
    createDatasets (serdesTxPins, TX_KIND, LOC_DRAM, MODE_DRV, false);
    SERDES.DefineSequence ("SerdesSendSeqMix", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSendSeqMix", "DatasetTxSram1");
      SERDES.AddDataset   ("SerdesSendSeqMix", "DatasetTxSram2");
      SERDES.AddDataset   ("SerdesSendSeqMix", "DatasetTxDram3");
      SERDES.AddDataset   ("SerdesSendSeqMix", "DatasetTxDram4");
      SERDES.AddDataset   ("SerdesSendSeqMix", "DatasetTxSram1");
    SERDES.EndSequence    ("SerdesSendSeqMix");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Capture Sequence - Mix Dram/Cmp, Sram/Cmp ..." << std::endl;
    createDatasets (serdesRxPins, RX_KIND, LOC_SRAM, MODE_CMP, false);
    createDatasets (serdesRxPins, RX_KIND, LOC_DRAM, MODE_CMP, false);
    SERDES.DefineSequence ("SerdesCaptureSeqMix", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCaptureSeqMix", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRxTrack");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRxSync");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRxMatch");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRx1DramCompare");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRx2DramCompare");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetAllRxSramCompare");
    SERDES.EndSequence   ("SerdesCaptureSeqMix");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Multiple Send Sequence - Built Ins ..." << std::endl;
    createDatasets (serdesTxPins, TX_KIND, 0, 0, true);
    SERDES.DefineSequence ("SerdesSend1SeqBuiltIns", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSend1SeqBuiltIns", "DatasetTxBiPrbs7");    // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesSend1SeqBuiltIns", "DatasetTxBiAllZero");
      SERDES.AddDataset   ("SerdesSend1SeqBuiltIns", "DatasetTxBiAllOne");
      SERDES.AddDataset   ("SerdesSend1SeqBuiltIns", "DatasetTxBiK28_5");
    SERDES.EndSequence    ("SerdesSend1SeqBuiltIns");

    SERDES.DefineSequence ("SerdesSend2SeqBuiltIns", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiToggle1");
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiPrbs15");    // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiAllZero");
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiAllOne");
    SERDES.EndSequence    ("SerdesSend2SeqBuiltIns");

    SERDES.DefineSequence ("SerdesSend3SeqBuiltIns", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSend3SeqBuiltIns", "DatasetTxBiPrbs23");   // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesSend3SeqBuiltIns", "DatasetTxBiAllOne");
    SERDES.EndSequence    ("SerdesSend3SeqBuiltIns");

    SERDES.DefineSequence ("SerdesSend4SeqBuiltIns", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSend4SeqBuiltIns", "DatasetTxBiPrbs31");   // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesSend4SeqBuiltIns", "DatasetTxBiK28_5");
    SERDES.EndSequence    ("SerdesSend4SeqBuiltIns");

    // Built In with Repeat Infinite and symbol length > 4096 ... now valid
    DatasetStruct TxBiToggle_Inf ("Drive", "",     "TOGGLE", "COUNT 8192, RPT INF");
    SERDES.DefineDataset ("DatasetTxBiToggle_Inf", serdesTxPins, TxBiToggle_Inf);
    SERDES.DefineSequence ("SerdesSend5SeqBuiltIns", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSend5SeqBuiltIns", "DatasetTxBiToggle_Inf");   // Built In, Rpt Inf, symbol length > 4096
      SERDES.AddDataset   ("SerdesSend5SeqBuiltIns", "DatasetTxBiToggle1");
    SERDES.EndSequence    ("SerdesSend5SeqBuiltIns");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Multiple Capture Sequence - Built Ins ..." << std::endl;
    createDatasets (serdesRxPins, RX_KIND, 0, 0, true);
    SERDES.DefineSequence ("SerdesCapture1SeqBuiltIns", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCapture1SeqBuiltIns", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCapture1SeqBuiltIns", "DatasetRxBiPrbs7");    // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesCapture1SeqBuiltIns", "DatasetRxBiAllZero");
      SERDES.AddDataset   ("SerdesCapture1SeqBuiltIns", "DatasetRxBiAllOne");
      SERDES.AddDataset   ("SerdesCapture1SeqBuiltIns", "DatasetRxBiK28_5");
    SERDES.EndSequence    ("SerdesCapture1SeqBuiltIns");

    SERDES.DefineSequence ("SerdesCapture2SeqBuiltIns", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCapture2SeqBuiltIns", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiToggle1");
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiPrbs15");    // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiAllZero");
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiAllOne");
    SERDES.EndSequence    ("SerdesCapture2SeqBuiltIns");

    SERDES.DefineSequence ("SerdesCapture3SeqBuiltIns", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCapture3SeqBuiltIns", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCapture3SeqBuiltIns", "DatasetRxBiPrbs23");   // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesCapture3SeqBuiltIns", "DatasetRxBiAllOne");
    SERDES.EndSequence    ("SerdesCapture3SeqBuiltIns");

    SERDES.DefineSequence ("SerdesCapture4SeqBuiltIns", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCapture4SeqBuiltIns", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCapture4SeqBuiltIns", "DatasetRxBiPrbs31");   // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesCapture4SeqBuiltIns", "DatasetRxBiK28_5");
    SERDES.EndSequence    ("SerdesCapture4SeqBuiltIns");

    // Built In with Repeat Infinite and symbol length > 4096 ... now valid
    DatasetStruct RxBiToggle_Inf ("Mask", "",     "TOGGLE", "COUNT 8192, RPT INF");
    SERDES.DefineDataset ("DatasetRxBiToggle_Inf", serdesRxPins, RxBiToggle_Inf);
    SERDES.DefineSequence ("SerdesCapture5SeqBuiltIns", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCapture5SeqBuiltIns", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCapture5SeqBuiltIns", "DatasetRxBiToggle_Inf");
      SERDES.AddDataset   ("SerdesCapture5SeqBuiltIns", "DatasetRxBiPrbs31");
      SERDES.AddDataset   ("SerdesCapture5SeqBuiltIns", "DatasetRxBiK28_5");
    SERDES.EndSequence    ("SerdesCapture5SeqBuiltIns");
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Multiple Sequences - Send, Capture Acq, Capture Cmp ..." << std::endl;
    createDatasets (serdesTxPins, TX_KIND, 0, 0, true);
    createDatasets (serdesRxPins, RX_KIND, 0, 0, true);
    createDatasets (serdesRxPins, RX_KIND, LOC_SRAM, MODE_ACQ, false);
    SERDES.DefineSequence ("SerdesSend2SeqBuiltIns", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiToggle1");
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiPrbs15");    // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiAllZero");
      SERDES.AddDataset   ("SerdesSend2SeqBuiltIns", "DatasetTxBiAllOne");
    SERDES.EndSequence    ("SerdesSend2SeqBuiltIns");

    SERDES.DefineSequence ("SerdesCapture2SeqBuiltIns", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCapture2SeqBuiltIns", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiToggle1");
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiPrbs15");    // Can't mix Prbs types
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiAllZero");
      SERDES.AddDataset   ("SerdesCapture2SeqBuiltIns", "DatasetRxBiAllOne");
    SERDES.EndSequence    ("SerdesCapture2SeqBuiltIns");

    SERDES.DefineSequence ("SerdesCaptureSeqSram", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCaptureSeqSram", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRxTrack");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRxSync");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRxMatch");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRx1SramAcq");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetRx2SramAcq");
      SERDES.AddDataset   ("SerdesCaptureSeqSram", "DatasetAllRxSramAcq");
    SERDES.EndSequence   ("SerdesCaptureSeqSram");
    SERDES.DeleteAllWaveforms ();
    SERDES.DeleteAllSequences ();

    // Exception Tests

    std::cout << "Exception testing of AddDataset ..." << std::endl;
    std::cout << "Define Sequences with no datasets ..." << std::endl;
    SERDES.DefineSequence ("SerdesSendNoDatasets", serdesTxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.EndSequence ("SerdesSendNoDatasets");

    SERDES.DefineSequence ("SerdesCaptureNoDatasets", serdesRxPins, SERDES_DISPARITY_NONE, 10);
    SERDES.EndSequence ("SerdesCaptureNoDatasets");

    // Add datasets with invalid sequence
    createDatasets (serdesTxPins, TX_KIND, LOC_SRAM, MODE_DRV, false);
    createDatasets (serdesRxPins, RX_KIND, LOC_SRAM, MODE_ACQ, false);

    cout << "Add dataset to non-existing sequence..." << endl;
    SERDES.AddDataset ("NotDefinedSequence", "DatasetTxBiToggle1");

    cout << "Add not defined Dataset to sequence..." << endl;
    SERDES.DefineSequence ("SerdesTxSequence", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesTxSequence", "NotDefinedDataset");
    SERDES.EndSequence ("SerdesTxSequence");

    cout << "Using TX settings for an RX sequence..." << endl;
    SERDES.DefineSequence ("SerdesRxSequence", serdesRxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesRxSequence", "DatasetTxBiToggle1");
    SERDES.EndSequence ("SerdesRxSequence");

    cout << "Using RX settings for an TX sequence..." << endl;
    SERDES.DefineSequence ("SerdesTxSequence", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset   ("SerdesTxSequence", "DatasetRxBiToggle1");  // Can't mix Toggle 0 and Toggle 1
    SERDES.EndSequence ("SerdesTxSequence");

    cout << "Adding Dataset containing more pins than what is defined in sequence..." << endl;
    SERDES.DefineSequence ("SerdesTxSequence", "SerdesTxLane1", SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesTxSequence", "DatasetTxBiToggle1");
    SERDES.EndSequence ("SerdesTxSequence");

    SERDES.DefineSequence ("SerdesRxSequence", "SerdesRxLane1", SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesRxSequence", "DatasetRxBiToggle1");
    SERDES.EndSequence ("SerdesRxSequence");

    cout << "Adding Dataset containing pins not defined in send sequence..." << endl;
    DatasetStruct DatasetStruct1 ("Drive", "", "", "JITTER ON");
    SERDES.DefineDataset ("DatasetTxLane2", "SerdesTxLane2", DatasetStruct1);
    SERDES.DefineSequence ("SerdesTxSequence", "SerdesTxLane1", SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesTxSequence", "DatasetTxLane2");
    SERDES.EndSequence ("SerdesTxSequence");

    cout << "Adding Dataset containing pins not defined in acquire sequence..." << endl;
    DatasetStruct DatasetStruct2 ("Acquire", "", "", "TRACK ON");
    SERDES.DefineDataset ("DatasetRxLane2", "SerdesRxLane2", DatasetStruct2);
    SERDES.DefineSequence ("SerdesRxSequence", "SerdesRxLane1", SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesRxSequence", "DatasetRxLane2");
    SERDES.EndSequence ("SerdesRxSequence");

    cout << "Creating send sequence where not all pins have datasets or wavelets defined..." << endl;
    SERDES.DefineSequence ("SerdesTxSequence", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesTxSequence", "DatasetTxLane2");
    SERDES.EndSequence ("SerdesTxSequence");

    cout << "Creating acquire sequence where not all pins have datasets or wavelets defined..." << endl;
    DatasetStruct DatasetStruct3 ("Acquire", "DRAM", "", "COUNT 32");
    SERDES.DefineDataset ("DatasetRxLane2only", "SerdesRxLane2", DatasetStruct3);
    SERDES.DefineSequence ("SerdesRxSequence2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesRxSequence2", "DatasetRxLane2only");
    SERDES.EndSequence ("SerdesRxSequence2");
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    cout << "Creating sequence with datasets with more than one type of PRBS built-ins..." << endl;
    createDatasets (serdesTxPins, TX_KIND, 0, 0, true);
    SERDES.DefineSequence ("SerdesBuiltInSequence1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesBuiltInSequence1", "DatasetTxBiPrbs7");
        SERDES.AddDataset ("SerdesBuiltInSequence1", "DatasetTxBiPrbs15");
    SERDES.EndSequence ("SerdesBuiltInSequence1");

    SERDES.DefineSequence ("SerdesBuiltInSequence2", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesBuiltInSequence2", "DatasetTxBiPrbs7");
        SERDES.AddDataset ("SerdesBuiltInSequence2", "DatasetTxBiPrbs7Inv");
    SERDES.EndSequence ("SerdesBuiltInSequence2");

    SERDES.DefineSequence ("SerdesBuiltInSequence3", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesBuiltInSequence3", "DatasetTxBiPrbs15Inv");
        SERDES.AddDataset ("SerdesBuiltInSequence3", "DatasetTxBiPrbs23Inv");
    SERDES.EndSequence ("SerdesBuiltInSequence3");

    SERDES.DefineSequence ("SerdesBuiltInSequence4", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesBuiltInSequence4", "DatasetTxBiAllOne");
        SERDES.AddDataset ("SerdesBuiltInSequence4", "DatasetTxBiPrbs15Inv");
        SERDES.AddDataset ("SerdesBuiltInSequence4", "DatasetTxBiPrbs23Inv");
    SERDES.EndSequence ("SerdesBuiltInSequence4");

    SERDES.DefineSequence ("SerdesBuiltInSequence5", serdesTxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddDataset ("SerdesBuiltInSequence5", "DatasetTxBiPrbs15Inv");
        SERDES.AddDataset ("SerdesBuiltInSequence5", "DatasetTxBiK28_5");
        SERDES.AddDataset ("SerdesBuiltInSequence5", "DatasetTxBiPrbs23Inv");
    SERDES.EndSequence ("SerdesBuiltInSequence5");
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    // Can not mix Acquire Locations
    // Todo:  Not getting the error message that I expect...Jeff - 06/05
    std::cout << "Create Capture Sequence - with Mix Dram/Acq, Sram/Acq ..." << std::endl;

    DatasetStruct DramRxMatchAcq    ("Acquire", "DRAM", "",       "TRACK ON, COUNT 512");
    createDatasets (serdesRxPins, RX_KIND, LOC_SRAM, MODE_ACQ, false);
    createDatasets (serdesRxPins, RX_KIND, LOC_DRAM, MODE_ACQ, false);
    SERDES.DefineSequence ("SerdesCaptureSeqMix", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCaptureSeqMix", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRxTrack");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRxSync");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRxMatch");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRx1SramAcq");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetRx2SramAcq");
      SERDES.AddDataset   ("SerdesCaptureSeqMix", "DatasetAllRxDramAcq");
    SERDES.EndSequence   ("SerdesCaptureSeqMix");
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Compare Sequence - with Mix Dram/Acq, Sram/Acq ..." << std::endl;
    createDatasets (serdesRxPins, RX_KIND, LOC_SRAM, MODE_CMP, false);
    createDatasets (serdesRxPins, RX_KIND, LOC_DRAM, MODE_CMP, false);
    SERDES.DefineSequence ("SerdesCompareSeqMix", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesCompareSeqMix", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesCompareSeqMix", "DatasetRxTrack");
      SERDES.AddDataset   ("SerdesCompareSeqMix", "DatasetRxMatch");
      SERDES.AddDataset   ("SerdesCompareSeqMix", "DatasetRx2SramCompare");
      SERDES.AddDataset   ("SerdesCompareSeqMix", "DatasetRx1DramCompare");
    SERDES.EndSequence   ("SerdesCompareSeqMix");
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    std::cout << "Create Send Sequence - with Mix Dram/Acq, Sram/Acq ..." << std::endl;
    createDatasets (serdesTxPins, TX_KIND, LOC_SRAM, MODE_DRV, false);
    createDatasets (serdesTxPins, TX_KIND, LOC_DRAM, MODE_DRV, false);
    SERDES.DefineSequence ("SerdesSendSeqMix", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset   ("SerdesSendSeqMix", "DatasetTxDram1");
      SERDES.AddDataset   ("SerdesSendSeqMix", "DatasetTxSram3");
    SERDES.EndSequence   ("SerdesSendSeqMix");
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    std::cout << endl << endl << "Sequence containing Datasets with mixed modes ..." << std::endl;
    createDatasets (serdesRxPins, RX_KIND, LOC_DRAM, MODE_CMP, false);
    createDatasets (serdesRxPins, RX_KIND, LOC_DRAM, MODE_ACQ, false);

    SERDES.DefineSequence ("SerdesMixedModes", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord ("SerdesMixedModes", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddDataset   ("SerdesMixedModes", "DatasetAllRxDramAcq");
      SERDES.AddDataset   ("SerdesMixedModes", "DatasetAllRxDramCompare");
    SERDES.EndSequence   ("SerdesMixedModes");

    std::cout << "Cleaning up ..." << std::endl;
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();
    std::cout << "=== End of TestHsioSequence test ===" << std::endl;
} // (TestHsioSequence)
#endif

#if ENABLE_DATASET_SYMBOL_INSTR
TEST(TestDatasetSymbolInstr)
{
    UTL_WAVEFORM_MANAGER *serdesWMPtr = UTL_WAVEFORM_MANAGER::GetSERDESInstance ();
    UTL_SERDES_SEQUENCE *sequence = FindSerdesSequence (serdesWMPtr, "SequenceName", false);

    std::cout << std::endl << "=== Start of TestDatasetSymbolInstr test ===" << std::endl;

    //  DefineDataSet
    //    StringS Name
    //    DatasetStruct Config
    //    UnsignedM1D/UnsignedM2D Symbols
    //    StringS1D DatasetInstr - SUB,OOB,TRACK,JITTER,SYNC,MATCH#,LOOP,ENDLOOP
    //
    //  DatasetStruct
    //    StringS Mode;                       /** */
    //    StringS Location;                   /** */
    //    StringS BuiltIn;                    /** */
    //    StringS SegmmentInstr - RPT,COUNT,INIT,KA,SUB,OOB,TRACK,JITTER,SYNC,MATCH#,EYEMASK

    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

//    extern UTL_WAVEFORM_MANAGER *serdesWMPtr;  // Defined / initialized in serdes_driver.cpp
//    UTL_SERDES_SEQUENCE* FindSerdesSequence (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Sequence, bool ReportError)

    PinML serdesRxPins = "SerdesRxLane1+SerdesRxLane2";
    PinML serdesTxPins = "SerdesTxLane1+SerdesTxLane2";
    PinML serdesAllPins = serdesRxPins + serdesTxPins;

    // Define Datasets
    DatasetStruct TxDatasetStruct ("Drive", "DRAM", "", "RPT 2");
    UnsignedM1D Toggle_10_1k ((1024 * 1) / 2, 0x02AA02AA);
    StringS1D AllTxSymbolInstr (10, "");  // Empty

    AllTxSymbolInstr[0] = "16: SUB 1, JITTER ON";
    AllTxSymbolInstr[1] = "64: SUB 1, JITTER OFF";
    AllTxSymbolInstr[2] = "128: SUB 2, JITTER ON";
    AllTxSymbolInstr[3] = "144: OOB ON, LOOP 5";
    AllTxSymbolInstr[4] = "255: ENDLOOP";
    AllTxSymbolInstr[5] = "512: OOB OFF";
    AllTxSymbolInstr[6] = "640: JITTER ON, RPT INF";
    AllTxSymbolInstr[7] = "800: JITTER OFF";
    AllTxSymbolInstr[8] = "864: SUB 1, JITTER ON";
    AllTxSymbolInstr[9] = "960: JITTER OFF";

    std::cout << "  Test valid TX Dataset Symbol Instruction set 1..." << std::endl;
    SERDES.DefineDataset ("TxDataset_1", serdesTxPins, TxDatasetStruct, Toggle_10_1k, AllTxSymbolInstr);
    SERDES.DefineSequence ("TxSequence_1", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset ("TxSequence_1", "TxDataset_1");
    SERDES.EndSequence ("TxSequence_1");

//    hsioSMPtr = HSIO_SEQUENCE_MANAGER::getInstance();
//    const StringS sequenceTx("TxSequence_1");
//    int numSeq = hsioSMPtr->getNumSequences();
//    hsioSMPtr->removeAllSequences();
//    HSIO_SEQUENCE *sequencePtr = hsioSMPtr->findSequence(sequenceTx);

    StringS1D AllTxSymbolInstr2 (1024, "");  // Empty

    AllTxSymbolInstr2[0]   = "LOOP 2, SUB 1, JITTER ON";
    AllTxSymbolInstr2[15]  = "ENDLOOP";
    AllTxSymbolInstr2[16]  = "SUB 1, JITTER OFF";
    AllTxSymbolInstr2[32]  = "LOOP 5, OOB OFF";
    AllTxSymbolInstr2[63]  = "ENDLOOP";
    AllTxSymbolInstr2[128] = "SUB 2, JITTER ON";
    AllTxSymbolInstr2[144] = "OOB ON, LOOP 5";
    AllTxSymbolInstr2[255] = "ENDLOOP";
    AllTxSymbolInstr2[256] = "JITTER OFF";

    std::cout << "  Test valid TX Dataset Symbol Instruction set 2..." << std::endl;
    SERDES.DefineDataset ("TxDataset_2", serdesTxPins, TxDatasetStruct, Toggle_10_1k, AllTxSymbolInstr2);
    SERDES.DefineSequence ("TxSequence_2", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset ("TxSequence_2", "TxDataset_2");
    SERDES.EndSequence ("TxSequence_2");

    StringS1D EmptyTxSymbolInstr;  // Empty - no instr at all

    std::cout << "  Test valid TX Dataset Symbol Instruction - empty instruction set..." << std::endl;
    SERDES.DefineDataset ("TxDataset_3", serdesTxPins, TxDatasetStruct, Toggle_10_1k, EmptyTxSymbolInstr);
    SERDES.DefineSequence ("TxSequence_3", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset ("TxSequence_3", "TxDataset_3");
    SERDES.EndSequence ("TxSequence_3");
    //****************************************************************
    //*****************************************************************

    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    DatasetStruct RxDatasetStruct ("Acquire", "DRAM", "", "RPT 4");
    DatasetStruct RxDatasetStruct2 ("Acquire", "DRAM", "", "RPT 5, SYNC OFF, TRACK OFF");
    StringS1D AllRxSymbolInstr (10, "");  // Empty

    AllRxSymbolInstr[0] = "32: LOOP 2,SUB 1, TRACK ON";
    AllRxSymbolInstr[1] = "63: ENDLOOP";
    AllRxSymbolInstr[2] = "128: SUB 2";
    AllRxSymbolInstr[3] = "144: LOOP 5";
    AllRxSymbolInstr[4] = "255: ENDLOOP";
    AllRxSymbolInstr[5] = "256: SYNC ON";
    AllRxSymbolInstr[6] = "640: SYNC OFF, MATCH1 ON";
    AllRxSymbolInstr[7] = "800: MATCH1 OFF";
    AllRxSymbolInstr[8] = "864: TRACK ON";
    AllRxSymbolInstr[9] = "960: TRACK OFF";

    std::cout << "  Test valid RX Dataset Symbol Instruction set 1..." << std::endl;
    SERDES.DefineDataset ("RxDataset_1", serdesRxPins, RxDatasetStruct, Toggle_10_1k, AllRxSymbolInstr);
    SERDES.DefineDataset ("RxDataset_2", serdesRxPins, RxDatasetStruct2, Toggle_10_1k, AllRxSymbolInstr);
    SERDES.DefineCaptureWaveform ("RxWavelet1", serdesRxPins, 1024 * 8);
    SERDES.DefineSequence ("RxSequence_1", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord   ("RxSequence_1", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddMatchWord   ("RxSequence_1", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 2);
      SERDES.AddWavelet   ("RxSequence_1", "RxWavelet1", "TRACK OFF");
      SERDES.AddWavelet   ("RxSequence_1", "RxWavelet1", "RPT 2, TRACK OFF");
      SERDES.AddWavelet   ("RxSequence_1", "RxWavelet1", "RPT 3, TRACK OFF");
      SERDES.AddDataset ("RxSequence_1", "RxDataset_1");
      SERDES.AddDataset ("RxSequence_1", "RxDataset_2");
    SERDES.EndSequence ("RxSequence_1");

    //************************************************************************
    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    StringS1D AllRxSymbolInstr2 (1024, "");  // Empty

    AllRxSymbolInstr2[0]   = "SUB 1, TRACK OFF";
    AllRxSymbolInstr2[64]   = "LOOP 2 SUB 1, TRACK ON";
    AllRxSymbolInstr2[127]  = "ENDLOOP";
    AllRxSymbolInstr2[128]  = "SUB 2, TRACK OFF";
    AllRxSymbolInstr2[144] = "TRACK ON, LOOP 5";
    AllRxSymbolInstr2[255] = "ENDLOOP";
    AllRxSymbolInstr2[384] = "TRACK ON";
    AllRxSymbolInstr2[512] = "TRACK ON, SYNC ON";
    AllRxSymbolInstr2[768] = "TRACK ON, SYNC OFF, MATCH1 ON";

    std::cout << "  Test valid RX Dataset Symbol Instruction set 2..." << std::endl;
    SERDES.DefineDataset ("RxDataset_2", serdesRxPins, RxDatasetStruct, Toggle_10_1k, AllRxSymbolInstr2);
    SERDES.DefineSequence ("RxSequence_2", serdesRxPins, SERDES_DISPARITY_NONE, 10);
        SERDES.AddMatchWord ("RxSequence_2", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
        SERDES.AddMatchWord ("RxSequence_2", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 2);
      SERDES.AddDataset ("RxSequence_2", "RxDataset_2");
    SERDES.EndSequence ("RxSequence_2");

    //*************************************************************************
    // =========================================================================
    //              Tx                        Rx
    //     Pin 1        Pin 2         Pin 1       Pin 2
    //      Bi            Bi           Mask        Mask       - Track on
    //      Bi            Bi           Mask        Mask       - Track on, Sync on
    //  Sram(patAll) Sram(patAll)      Mask        Mask       - Track on, Match on          Offset   Pin1     Pin2
    //  Sram(pat1_1) Dram(pat2_1)      Cmp/Sram    Cmp/Sram  1024 symbols (512 * 2 Repeats)    0    xxxxx    pat2_1  1024
    //  Dram(pat1_2) Sram(pat2_2)      Cmp/Sram    Cmp/Sram  512 symbols                     1024   pat1_2    xxxx    512
    // =========================================================================
    std::cout <<  std::endl << "Define Datasets for Mixed Pins sources ..." << std::endl;

    UnsignedS1D patAll  (64,  0x01550155); // 128 symbols
    UnsignedS1D pat1_1  (256, 0x01330133); // 512 symbols
    UnsignedS1D pat1_2  (256, 0x02CC02CC); // 512 symbols
    UnsignedS1D pat2_1  (256, 0x02540254); // 512 symbols
    UnsignedS1D pat2_2  (256, 0x02C402C4); // 512 symbols
    StringS1D TxSymbolInstr (serdesTxPins.GetNumPins(), "");  // Empty

    // Define Send Datasets
    DatasetStruct BiToggle_10_8k    ("Drive", "",     "TOGGLE", "COUNT 8192");
    DatasetStruct BiK28_5_256       ("Drive", "",     "K28_5",  "COUNT 256");
    DatasetStruct SramTxSymbols     ("Drive", "SRAM", "", "");
    DatasetStruct SramTxSymbolsRpt2 ("Drive", "SRAM", "", "RPT 2");
    DatasetStruct DramTxSymbols     ("Drive", "DRAM", "", "");
    DatasetStruct DramTxSymbolsRpt2 ("Drive", "DRAM", "", "RPT 2");
    SERDES.DefineDataset ("TxBiToggle_8k",     serdesTxPins, BiToggle_10_8k);
    SERDES.DefineDataset ("TxBiK28_5_256",     serdesTxPins, BiK28_5_256);
    SERDES.DefineDataset ("TxSymbols_all_128", serdesTxPins,   SramTxSymbols,     patAll, TxSymbolInstr);
    SERDES.DefineDataset ("Tx1Symbols1_512",  "SerdesTxLane1", SramTxSymbolsRpt2, pat1_1, TxSymbolInstr);
#if 0 // Uses Sram until code is implemented
    SERDES.DefineDataset ("Tx1Symbols2_512",  "SerdesTxLane1", SramTxSymbols,     pat1_2, TxSymbolInstr);
    SERDES.DefineDataset ("Tx2Symbols1_512",  "SerdesTxLane2", SramTxSymbolsRpt2, pat2_1, TxSymbolInstr);
#endif

#if 1 // Uses Dram when code is implemented
    SERDES.DefineDataset ("Tx1Symbols2_512",  "SerdesTxLane1", DramTxSymbols,     pat1_2, TxSymbolInstr);
    SERDES.DefineDataset ("Tx2Symbols1_512",  "SerdesTxLane2", DramTxSymbolsRpt2, pat2_1, TxSymbolInstr);
#endif

    SERDES.DefineDataset ("Tx2Symbols2_512",  "SerdesTxLane2", SramTxSymbols,     pat2_2, TxSymbolInstr);

    DatasetStruct RxTrack       ("Mask",    "",     "", "TRACK ON, COUNT 8192");
    DatasetStruct RxSync        ("Mask",    "",     "", "TRACK ON, SYNC ON, COUNT 256");
    DatasetStruct SramRxMatch   ("Mask",    "SRAM", "", "TRACK ON, MATCH1 ON, COUNT 128");
    DatasetStruct SramRxCmp     ("Compare", "SRAM", "", "TRACK ON");
    DatasetStruct SramRxCmpRpt2 ("Compare", "SRAM", "", "TRACK ON, RPT 2");
    DatasetStruct DramRxCmp     ("Compare", "DRAM", "", "TRACK ON");
    SERDES.DefineDataset ("RxTrack",         serdesRxPins,     RxTrack);
    SERDES.DefineDataset ("RxSync",          serdesRxPins,     RxSync);
    SERDES.DefineDataset ("RxSramMatch",     serdesRxPins,     SramRxMatch);
    SERDES.DefineDataset ("Rx1SramCompare1", "SerdesRxLane1",  SramRxCmpRpt2, pat1_1, TxSymbolInstr);
    SERDES.DefineDataset ("Rx1SramCompare2", "SerdesRxLane1",  SramRxCmp,     pat1_2, TxSymbolInstr);
    SERDES.DefineDataset ("Rx2SramCompare1", "SerdesRxLane2",  SramRxCmpRpt2, pat2_1, TxSymbolInstr);
    SERDES.DefineDataset ("Rx2SramCompare2", "SerdesRxLane2",  SramRxCmp,     pat2_2, TxSymbolInstr);

    std::cout << "  Define Sequences..." << std::endl;
    SERDES.DefineSequence ("SerdesSendSeqMix", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset ("SerdesSendSeqMix", "TxBiToggle_8k");       // 8K symbols
      SERDES.AddDataset ("SerdesSendSeqMix", "TxBiK28_5_256");        // 1K symbols
      SERDES.AddDataset ("SerdesSendSeqMix", "TxSymbols_all_128");    // 1K symbols
      SERDES.AddDataset ("SerdesSendSeqMix", "Tx1Symbols1_512");  // 1K symbols
      SERDES.AddDataset ("SerdesSendSeqMix", "Tx1Symbols2_512");  // 1K symbols
      SERDES.AddDataset ("SerdesSendSeqMix", "Tx2Symbols1_512");  // 1K symbols
      SERDES.AddDataset ("SerdesSendSeqMix", "Tx2Symbols2_512");  // 1K symbols
    SERDES.EndSequence ("SerdesSendSeqMix");


    //*************************************************************************
    std::cout <<  std::endl << "Test invalid TX Dataset Symbol Instructions ..." << std::endl;

    DatasetStruct DatasetConfigErr ("Drive", "DRAM", "", "RPT 2");

    // LOOP with no ENDLOOP
    std::cout << "  Test invalid TX Dataset Symbol Instructions: LOOP with no ENDLOOP..." << std::endl;
    StringS1D ErrTxSymbolInstr1 (3, "");
    ErrTxSymbolInstr1[0] = "0: SUB 1, JITTER ON";
    ErrTxSymbolInstr1[1] = "64: LOOP 2, SUB 1, JITTER OFF";
    ErrTxSymbolInstr1[2] = "128: SUB 2, JITTER ON";

    // ENDLOOP with no LOOP

    StringS1D ErrTxSymbolInstr2 (3, "");  // Empty
    ErrTxSymbolInstr2[0] = "0: SUB 1, JITTER ON";
    ErrTxSymbolInstr2[1] = "80: ENDLOOP, SUB 1, JITTER OFF";
    ErrTxSymbolInstr2[2] = "128: SUB 2, JITTER ON";

    // LOOP and LOOP without ENDLOOP
    std::cout << "  Test invalid TX Dataset Symbol Instructions: LOOP and LOOP with no ENDLOOP..." << std::endl;
    StringS1D ErrTxSymbolInstr3 (3, "");  // Empty
    ErrTxSymbolInstr3[0] = "0: SUB 1, JITTER ON";
    ErrTxSymbolInstr3[1] = "128: LOOP 2, SUB 1, JITTER OFF";
    ErrTxSymbolInstr3[2] = "256: LOOP 1, SUB 2, JITTER ON";

    // Symbol address exceed symbol table size
    std::cout << "  Test invalid TX Dataset Symbol Instructions: symbol address exceed table size..." << std::endl;
    StringS1D ErrTxSymbolInstr4 (3, "");  // Empty
    ErrTxSymbolInstr4[0] = "0: SUB 1, JITTER ON";
    ErrTxSymbolInstr4[1] = "256: SUB 1, JITTER OFF";
    ErrTxSymbolInstr4[2] = "1020: SUB 2, JITTER ON";

    // Symbol address out of order
    std::cout << "  Test invalid TX Dataset Symbol Instructions: symbol address out of order..." << std::endl;
    StringS1D ErrTxSymbolInstr5 (3, "");  // Empty
    ErrTxSymbolInstr5[0] = "0: SUB 1, JITTER ON";
    ErrTxSymbolInstr5[1] = "512: SUB 1, JITTER OFF";
    ErrTxSymbolInstr5[2] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: number of symbols between instructions is less than 16 or not modulo 4..." << std::endl;
    StringS1D ErrTxSymbolInstr6 (3, "");  // Empty
    ErrTxSymbolInstr6[0] = "0:SUB 1, JITTER ON";
    ErrTxSymbolInstr6[1] = "64: SUB 1, JITTER OFF";
    ErrTxSymbolInstr6[2] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: invalid instructions..." << std::endl;
    StringS1D ErrTxSymbolInstr7 (3, "");  // Empty
    ErrTxSymbolInstr7[0] = "0: SUB 1, TRACK ON";
    ErrTxSymbolInstr7[1] = "64: SUB 1, SYNC OFF";
    ErrTxSymbolInstr7[2] = "128: SUB 2, OOB ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: invalid starting address label..." << std::endl;
    StringS1D ErrTxSymbolInstr8 (3, "");  // Empty
    ErrTxSymbolInstr8[0] = "8: SUB 1, JITTER ON";
    ErrTxSymbolInstr8[1] = "64: SUB 1, JITTER OFF";
    ErrTxSymbolInstr8[2] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: mix use of labeled instructions and non-labeled instructions ..." << std::endl;
    StringS1D ErrTxSymbolInstr9 (1024, "");  // Empty
    ErrTxSymbolInstr9[0] = "SUB 1, JITTER ON";
    ErrTxSymbolInstr9[16] = "SUB 1, JITTER OFF";
    ErrTxSymbolInstr9[17] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: SUB with missing operand ..." << std::endl;
    StringS1D ErrTxSymbolInstr10 (3, "");  // Empty
    ErrTxSymbolInstr10[0] = "0: SUB, JITTER ON";
    ErrTxSymbolInstr10[1] = "64: SUB 1, JITTER OFF";
    ErrTxSymbolInstr10[2] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: JITTER with missing operand ..." << std::endl;
    StringS1D ErrTxSymbolInstr11 (3, "");  // Empty
    ErrTxSymbolInstr11[0] = "0: SUB 1, JITTER";
    ErrTxSymbolInstr11[1] = "64: SUB 1, JITTER OFF";
    ErrTxSymbolInstr11[2] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: OOB with missing operand ..." << std::endl;
    StringS1D ErrTxSymbolInstr12 (3, "");  // Empty
    ErrTxSymbolInstr12[0] = "0: SUB 1, OOB ON";
    ErrTxSymbolInstr12[1] = "64: OOB JITTER OFF";
    ErrTxSymbolInstr12[2] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: RPT 0 ..." << std::endl;
    StringS1D ErrTxSymbolInstr13 (3, "");  // Empty
    ErrTxSymbolInstr13[0] = "0: SUB 1, OOB ON";
    ErrTxSymbolInstr13[1] = "64: JITTER OFF, RPT 0";
    ErrTxSymbolInstr13[2] = "128: SUB 2, JITTER ON";

    std::cout << "  Test invalid TX Dataset Symbol Instructions: RPT INF on last segment ..." << std::endl;
    StringS1D ErrTxSymbolInstr14 (3, "");  // Empty
    ErrTxSymbolInstr14[0] = "0: SUB 1, OOB ON";
    ErrTxSymbolInstr14[1] = "64: JITTER OFF";
    ErrTxSymbolInstr14[2] = "128: SUB 2, JITTER ON, RPT INF";

    SERDES.DefineDataset ("ErrorTxDataset_1", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr1);
    SERDES.DefineDataset ("ErrorTxDataset_2", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr2);
    SERDES.DefineDataset ("ErrorTxDataset_3", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr3);
    SERDES.DefineDataset ("ErrorTxDataset_4", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr4);
    SERDES.DefineDataset ("ErrorTxDataset_5", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr5);
    SERDES.DefineDataset ("ErrorTxDataset_6", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr6);
    SERDES.DefineDataset ("ErrorTxDataset_7", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr7);
    SERDES.DefineDataset ("ErrorTxDataset_8", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr8);
    SERDES.DefineDataset ("ErrorTxDataset_9", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr9);
    SERDES.DefineDataset ("ErrorTxDataset_10", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr10);
    SERDES.DefineDataset ("ErrorTxDataset_11", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr11);
    SERDES.DefineDataset ("ErrorTxDataset_12", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr12);
    SERDES.DefineDataset ("ErrorTxDataset_13", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr13);
    SERDES.DefineDataset ("ErrorTxDataset_14", serdesTxPins, DatasetConfigErr, Toggle_10_1k, ErrTxSymbolInstr14);

    SERDES.DefineSequence ("SerdesSendSeqErr", serdesTxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_1");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_2");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_3");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_4");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_5");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_6");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_7");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_8");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_9");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_10");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_11");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_12");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_13");
      SERDES.AddDataset ("SerdesSendSeqErr", "ErrorTxDataset_14");
    SERDES.EndSequence ("SerdesSendSeqErr");

    //*************************************************************************
    std::cout << std::endl << "Test invalid RX Dataset Symbol Instructions ..." << std::endl;

    DatasetStruct RxDatasetConfigErr ("Acquire", "DRAM", "", "RPT 2");

    // LOOP with no ENDLOOP
    std::cout << "  Test invalid RX Dataset Symbol Instructions: LOOP with no ENDLOOP..." << std::endl;
    StringS1D ErrRxSymbolInstr1 (3, "");
    ErrRxSymbolInstr1[0] = "0: SUB 1, TRACK ON";
    ErrRxSymbolInstr1[1] = "64: LOOP  2, SUB 1, TRACK OFF";
    ErrRxSymbolInstr1[2] = "128: SUB 2, OOB ON";

    // ENDLOOP with no LOOP

    StringS1D ErrRxSymbolInstr2 (3, "");  // Empty
    ErrRxSymbolInstr2[0] = "0: SUB 1, SYNC ON";
    ErrRxSymbolInstr2[1] = "80: ENDLOOP, SUB 1, TRACK OFF";
    ErrRxSymbolInstr2[2] = "128: SUB 2, TRACK ON";

    // LOOP and LOOP without ENDLOOP
    std::cout << "  Test invalid RX Dataset Symbol Instructions: LOOP and LOOP with no ENDLOOP..." << std::endl;
    StringS1D ErrRxSymbolInstr3 (3, "");  // Empty
    ErrRxSymbolInstr3[0] = "64: SUB 1, TRACK ON";
    ErrRxSymbolInstr3[1] = "128: LOOP 2, SUB 1, TRACK OFF";
    ErrRxSymbolInstr3[2] = "256: LOOP 1, SUB 2, SYNC ON";

    // Symbol address exceed symbol table size
    std::cout << "  Test invalid RX Dataset Symbol Instructions: symbol address exceed table size..." << std::endl;
    StringS1D ErrRxSymbolInstr4 (3, "");  // Empty
    ErrRxSymbolInstr4[0] = "0: SUB 1, TRACK ON";
    ErrRxSymbolInstr4[1] = "256: SUB 1, SYNC OFF";
    ErrRxSymbolInstr4[2] = "1020: SUB 2, SYNC ON";

    // Symbol address out of order
    std::cout << "  Test invalid RX Dataset Symbol Instructions: symbol address out of order..." << std::endl;
    StringS1D ErrRxSymbolInstr5 (3, "");  // Empty
    ErrRxSymbolInstr5[0] = "0: SUB 1, TRACK ON";
    ErrRxSymbolInstr5[1] = "512: SUB 1, TRACK OFF";
    ErrRxSymbolInstr5[2] = "128: SUB 2, TRACK ON";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: number of symbols between instructions is less than 16 or not modulo 4..." << std::endl;
    StringS1D ErrRxSymbolInstr6 (3, "");  // Empty
    ErrRxSymbolInstr6[0] = "0: SUB 1, SYNC ON";
    ErrRxSymbolInstr6[1] = "14: SUB 1, SYNC OFF";
    ErrRxSymbolInstr6[2] = "128: SUB 2, TRACK ON";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: invalid instruction JITTER..." << std::endl;
    StringS1D ErrRxSymbolInstr7 (3, "");  // Empty
    ErrRxSymbolInstr7[0] = "16: SUB 1, JITTER ON";
    ErrRxSymbolInstr7[1] = "64: SUB 1, OOB OFF";
    ErrRxSymbolInstr7[2] = "128: SUB 2, OOB ON";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: invalid starting address label..." << std::endl;
    StringS1D ErrRxSymbolInstr8 (3, "");  // Empty
    ErrRxSymbolInstr8[0] = "4: SUB 1, TRACK ON";
    ErrRxSymbolInstr8[1] = "512: SUB 1, TRACK OFF";
    ErrRxSymbolInstr8[2] = "128: SUB 2, TRACK ON";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: invalid instruction OOB..." << std::endl;
    StringS1D ErrRxSymbolInstr9 (3, "");  // Empty
    ErrRxSymbolInstr9[0] = "16: SUB 1, OOB ON";
    ErrRxSymbolInstr9[1] = "64: SUB 1, OOB OFF";
    ErrRxSymbolInstr9[2] = "128: SUB 2, TRACK ON";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: instructions between SYNC ON and OFF..." << std::endl;
    StringS1D ErrRxSymbolInstr10 (3, "");  // Empty
    ErrRxSymbolInstr10[0] = "16: SUB 1, SYNC ON";
    ErrRxSymbolInstr10[1] = "64: TRACK OFF";
    ErrRxSymbolInstr10[2] = "128: SUB 2, SYNC OFF";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: instructions between MATCH ON and OFF..." << std::endl;
    StringS1D ErrRxSymbolInstr11 (3, "");  // Empty
    ErrRxSymbolInstr11[0] = "16: SUB 2, MATCH1 ON";
    ErrRxSymbolInstr11[1] = "64: TRACK OFF";
    ErrRxSymbolInstr11[2] = "128: SUB 2, MATCH1 OFF";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: MATCH and SYNC ON at the same time..." << std::endl;
    StringS1D ErrRxSymbolInstr12 (3, "");  // Empty
    ErrRxSymbolInstr12[0] = "16: SYNC ON, MATCH1 ON";
    ErrRxSymbolInstr12[1] = "64: SYNC OFF, MATCH1 OFF";
    ErrRxSymbolInstr12[2] = "128: SUB 2, TRACK ON";

    std::cout << "  Test invalid RX Dataset Symbol Instructions: instructions between SYNC ON and OFF...." << std::endl;
    StringS1D ErrRxSymbolInstr13 (3, "");  // Empty
    ErrRxSymbolInstr13[0] = "16: TRACK ON";
    ErrRxSymbolInstr13[1] = "64: SYNC ON";
    ErrRxSymbolInstr13[2] = "128: TRACK OFF";

    SERDES.DefineDataset ("ErrorRxDataset_1", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr1);
    SERDES.DefineDataset ("ErrorRxDataset_2", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr2);
    SERDES.DefineDataset ("ErrorRxDataset_3", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr3);
    SERDES.DefineDataset ("ErrorRxDataset_4", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr4);
    SERDES.DefineDataset ("ErrorRxDataset_5", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr5);
    SERDES.DefineDataset ("ErrorRxDataset_6", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr6);
    SERDES.DefineDataset ("ErrorRxDataset_7", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr7);
    SERDES.DefineDataset ("ErrorRxDataset_8", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr8);
    SERDES.DefineDataset ("ErrorRxDataset_9", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr9);
    SERDES.DefineDataset ("ErrorRxDataset_10", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr10);
    SERDES.DefineDataset ("ErrorRxDataset_11", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr11);
    SERDES.DefineDataset ("ErrorRxDataset_12", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr12);
    SERDES.DefineDataset ("ErrorRxDataset_13", serdesRxPins, RxDatasetConfigErr, Toggle_10_1k, ErrRxSymbolInstr13);

    SERDES.DefineSequence ("SerdesCaptureSeqErr", serdesRxPins, SERDES_DISPARITY_NONE, 10);
      SERDES.AddMatchWord   ("SerdesCaptureSeqErr", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 1);
      SERDES.AddMatchWord   ("SerdesCaptureSeqErr", serdesRxPins, "1010101010 1010101010 1010101010 1010101010", 2);
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_1");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_2");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_3");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_4");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_5");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_6");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_7");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_8");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_9");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_10");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_11");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_12");
      SERDES.AddDataset ("SerdesCaptureSeqErr", "ErrorRxDataset_13");
    SERDES.EndSequence ("SerdesCaptureSeqErr");

    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();
    std::cout << "=== End of TestDatasetSymbolInstr test ===" << std::endl;

}// (TestDatasetSymbolInstr)
#endif

#if ENABLE_SPR144041_TEST
TEST(TestHsioSpr144041)
{
	// This test deliberately tries to fill up memory to check that the
	// memory allocator can handle it (an exception will be thrown by new).
	// However, valgrind cannot throw exceptions and instead just causes the
	// process to immediately exit. We need to continue on, so therefore don't
	// try to execute this test when running under valgrind.

	if (getenv("DO_VALGRIND"))
	{
		// Fake out the error log to keep it consistent
		// even if we don't run the test.

		EV_String errorStr;
		errorStr.sprintf ("Failed to allocate memory of size %d for waveform '%s'. Possible cause is memory full. Try to remove unused waveform / patterns to free up pattern memory.", 16, "Rx1_DS_1");
		UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString (), NO_SITES, UTL_VOID, __FILE__, __LINE__);

		return;
	}

    std::cout << std::endl << "=== Start of TestHsioSpr144041 test ===" << std::endl;


    //
    // SPR 144041 - Memory Allocator treats SRAM as shared between Rx and Tx on the same lane
    //                and shouldn't.
    //   There is another EUT that will test the limits of the RAM and the Allocator.
    //
    //   The DRAM memory is shared between the Rx and Tx on the same lane.
    //

    // Pick from the same lane
    PinML TxLane1 = "SerdesTxLane1";
    PinML TxLane2 = "SerdesTxLane2";
    PinML RxLane1 = "SerdesRxLane5";
    PinML RxLane2 = "SerdesRxLane6";

    printf ("  Define TxLane1 SRAM ...\n");
    UnsignedM1D SymbolData (16384/2, 0);
    DatasetStruct Tx_Struct ("Drive", "SRAM");
    StringS1D SymbolInstr (1, "");
    SERDES.DefineDataset ("Tx_DS", TxLane1, Tx_Struct, SymbolData, SymbolInstr);
    SERDES.DefineSequence ("TxSeq", TxLane1, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("TxSeq", "Tx_DS");
    SERDES.EndSequence ("TxSeq");

    DatasetStruct Rx_Struct ("Compare", "SRAM", "", "TRACK ON");
    SERDES.DefineDataset ("Rx_DS", RxLane1, Rx_Struct, SymbolData, SymbolInstr);
    printf ("  Define RxLane1 SRAM ... \n");
    SERDES.DefineSequence ("RxSeq", RxLane1, SERDES_DISPARITY_NONE, 10);
    SERDES.AddDataset ("RxSeq", "Rx_DS");
    SERDES.EndSequence ("RxSeq");

    SERDES.DeleteAllSequences ();
    SERDES.DeleteAllWaveforms ();

    // Now try the DRAM...The memory IS shared between the Rx and Tx resource on the same lane.
    UnsignedM1D MaxSymbolData ((1024 * 1024)/2, 0);  // 1M
    DatasetStruct Tx_MaxStruct ("Drive",   "DRAM");
    DatasetStruct Rx_MaxStruct ("Compare", "DRAM");
    printf ("  Test the limit on the DRAM.  This may take a while ...\n");
    printf ("  Defining TxLane1 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Tx1_Max_DS_"+CONV.UnsignedToString(i)+"", TxLane1, Tx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("  Defining TxLane2 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Tx2_Max_DS_"+CONV.UnsignedToString(i)+"", TxLane2, Tx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("    Delete all waveforms ...\n");
    SERDES.DeleteAllWaveforms ();

    printf ("  Defining RxLane1 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Rx1_Max_DS_"+CONV.UnsignedToString(i)+"", RxLane1, Rx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("  Defining RxLane2 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Rx2_Max_DS_"+CONV.UnsignedToString(i)+"", RxLane2, Rx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("    Delete all waveforms ...\n");
    SERDES.DeleteAllWaveforms ();

    printf ("  Defining TxLane1 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Tx1_Max_DS_"+CONV.UnsignedToString(i)+"", TxLane1, Tx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("  Defining RxLane2 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Rx2_Max_DS_"+CONV.UnsignedToString(i)+"", RxLane2, Rx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("    Delete all waveforms ...\n");
    SERDES.DeleteAllWaveforms ();

    printf ("  Defining RxLane1 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Rx1_Max_DS_"+CONV.UnsignedToString(i)+"", RxLane1, Rx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("  Defining TxLane2 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Tx2_Max_DS_"+CONV.UnsignedToString(i)+"", TxLane2, Tx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("    Delete all waveforms ...\n");
    SERDES.DeleteAllWaveforms ();

    printf ("  Defining TxLane1 Datasets totaling 128M of DRAM ...\n");
    for (UnsignedS i = 1; i <= 128; ++i) {
        SERDES.DefineDataset ("Tx1_Max_DS_"+CONV.UnsignedToString(i)+"", TxLane1, Tx_MaxStruct, MaxSymbolData, SymbolInstr);
    }
    printf ("  Defining RxLane1 Datasets totaling 16 of DRAM ...\n");  // Error:  Shared memory totaling more than 128M
    UnsignedM1D SmallSymbolData ((16)/2, 0);  // 16
    SERDES.DefineDataset ("Rx1_DS_1", RxLane1, Rx_MaxStruct, SmallSymbolData, SymbolInstr);
    printf ("    Delete all waveforms ...\n");
    SERDES.DeleteAllWaveforms ();

    std::cout << "=== End of TestHsioSpr144041 test ===" << std::endl;
}
#endif


