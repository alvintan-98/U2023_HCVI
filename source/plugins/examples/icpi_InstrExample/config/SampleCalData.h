#pragma once
/*******************************************************************\
* (c) Copyright 2011-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
// The classes declared here provide access to the calibration data
// for one SampleBoard instance through the Unison XML infrastructure
//
// Example calData file structure:
// <?xml version="1.0"?>
// <PHX_SampleCpi SN='0' Slot='3'>
//   <FactoryCal>
//     <Date>2013-05-01 22:52:03 UTC</Date>
//     ** Various FactoryCal Items ** Data stored on Disk and in eeprom.
//   </FactoryCal>
//   <AdcTransfer>
//     <Date>2013-05-01 22:52:03 UTC</Date>
//     ** ResistorTree: perIRange load resistors
//     ** Adc - Coeff cal data.
//   </AdcTransfer>
//   <Ppmu>
//     <Date>2013-05-01 22:52:03 UTC</Date>
//     ** I:F/M perRange / perPin data.
//     ** V:F/M perPin data.
//   </Ppmu>
//   <Levels>
//     <Date>2013-05-01 22:52:03 UTC</Date>
//     ** DriveH / L perPin data.
//     ** Compare perPin data.
//   </Levels>
//   <Timing>
//     <Date>2013-05-01 22:52:03 UTC</Date>
//     ** Deskew Drive/Compare - perPin data.
//     ** Vernier A/B perPin data.
//     <DeskewSlotOffset DVal='1' Slot='4' RefSlot='5' SlotsUsed='3-5'>0.1</DeskewSlotOffset>
//   </Timing>
// </PHX_SampleCpi>
//
//-------------------------
//  Runtime Driver usage example:  ** Data is read-only.  Write access will issue exception
//
//   #include "SampleBoardCalData.h"
//   {
//     const Core::Resource &rsrc(hwc.getResource());  // Obtain resource as you typically would.
//     // Focus resource to a individual instrument and reference CalData for instrument.
//     SampleBoardCalData &calData(SampleBoardCalData::reference(rsrc.getInstrInfo()));
//
//     double valCalData_pin5 = calData.timing.deskew.getElement()[5].getD();
//
//     const Cosmos::ConstArrayOfDouble &if_40ua_pin23 = 
//       calData.ppmu.mi.getElement()[RANGEI_40_uA][23].getDArray();
//   }
// 
//-------------------------
//  Calibration usage example:  
//
//   #include "SampleBoardCalData.h"
//   {
//     const Core::Resource &rsrc(hwc.getResource());  // Obtain resource as you typically would.
//     // Focus resource to a individual instrument and reference CalData for instrument.
//     //  Cal data accessed with write permission for FieldCal mode.
//     SampleBoardCalData &calData(SampleBoardCalData::reference(rsrc.getInstrInfo(),
//                                                               SampleBoardCalData::FIELD_CAL));
//     // reference CalData for instrument with force reload of calfile.
//     //SampleBoardCalData &calData(SampleBoardCalData::reference(rsrc.getInstrInfo(),
//     //                                                          SampleBoardCalData::FIELD_CAL, true));
//
//     calData.timing.deskew.accessElement()[5].setD(valCalData_pin5);
//
//     calData.ppmu.mi.accessElement()[RANGEI_40_uA][23].setDarray(if_40us_pin23);
//
//     calData.save();  // Trigger data save to file (and FactoryCal to eeprom if in FactoryCal mode)
//   }
//
//

#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace DeveloperXyz 
{
    class SampleBoardCalData : public LTXC::Core::InstrCal {
    public:
        // Singleton Accessor for global access.
        //  Issues exception if instrument is not proper parent type.
        //  In this example this is: SampleCPI_Instrument.h::SampleCPI
        static SampleBoardCalData &reference(const LTXC::Core::InstrumentInfo&, 
                                             int calMode = InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);

        // The value this returns needs to change with the revision of the structure.
        //  The XML nature of the data (eeprom and file) should isolate issues transparently
        //   however if revision mapping is needed at "load" time, the develper can create a
        //   Core::CalData::RevHandler for the associated cal element to provide translation.
        double getCalDataRevision() const;

        //-----------------------------------------------------------------------------
        // Our data is in direct access public elements / structures.
        //  This allows runtime / diag / cal program direct access by name. 
        //  The InstrCal objects provide controled access to maintain data integrity.

        struct FactoryCal : public InstrCal::Branch {
            FactoryCal(InstrCal::Characterizer::List&);

            enum { DAC_F1 = 0, DAC_F2, DAC_F3, DAC_MAX };
            InstrCal::IArray dacOverlap; // perPin / dacTbl
            InstrCal::Double impedance;  // perPin
            InstrCal::Double vrefTemperature; // perGroup of pins

            // This branch is factory cal only.
            bool isFactoryCal() const { return true; }
        };

        // ADC transfer is a typical calibration device on the board.  
        //  It has an ADC and resistor tree.  These are calibrated 
        //    by the system DVM through the backplane cal Bus.
        struct ADCTransfer: public InstrCal::Branch {
            ADCTransfer(InstrCal::Characterizer::List&);

            // Resistor is specialized to provide individual element default values.
            //  It uses a CalData::Double, versus a DArray, so that each element can be "named"
            struct Resistor : public InstrCal::Double {
                Resistor(InstrCal::Characterizer::List&);
                const double &getDefault(int) const;
            };
            Resistor resistorTree; // perIrange [100/1K/10k/100k/1M ohms]
            InstrCal::DArray adc;  // CoeffTable
        };

        // PerPin Pmu device represents a typical IF/VM, VF/IM, VMonly device.
        struct Ppmu : public InstrCal::Branch {
            Ppmu(InstrCal::Characterizer::List&);

            enum { // PMUPP current ranges used in array index for caldata / file.
                RANGEI_4_uA = 0,
                RANGEI_40_uA,
                RANGEI_400_uA,
                RANGEI_4_mA,
                RANGEI_40_mA,
                RANGEI_MAX,
            };

            InstrCal::DArray mv; // MeasureV: perPin / CoeffTable
            InstrCal::DArray fv; // ForceV:   perPin / CoeffTable
            InstrCal::DArray mi; // MeasureI: per Irange / perPin / CoeffTable
            InstrCal::DArray fi; // ForceI:   per Irange / perPin / CoeffTable

            unsigned int getDayLimit() { return 99; } // PPmu cal needs re-run every 90 days (9 day leaway).
        };

        // Levels represents a typical digital pin device.
        struct Levels : public InstrCal::Branch {
            Levels(InstrCal::Characterizer::List&);

            InstrCal::DArray dvh; // DriveHi:  perPin / Gain-Offs
            InstrCal::DArray dvl; // DriveLo:  perPin / Gain-Offs
            InstrCal::DArray cv;  // CompareV: perPin / Gain-Offs
            InstrCal::DArray vtt; // VTerm:    perPin / Gain-Offs
            
            unsigned int getDayLimit() { return 189; } // Levels cal needs re-run every 180 days (9 day leaway).
        };

        // Timing represents a typical digital timing cal setup.
        struct Timing : public InstrCal::Branch {
            Timing(InstrCal::Characterizer::List&);
            
            struct PinVernier : public InstrCal::Branch {
                PinVernier(InstrCal::Characterizer::List&);

                // The enum constants are used as array indexes.
                enum {DELAY_FD = 0, DELAY_FEA, DELAY_MAX};

                InstrCal::DArray drive;   // perDelay / perPin
                InstrCal::DArray enable;  // perDelay / perPin
                InstrCal::DArray compare; // perDelay / perPin
            };

            struct Deskew : public InstrCal::Branch {
                Deskew(InstrCal::Characterizer::List&);

                InstrCal::Double drive;   // perPin
                InstrCal::Double enable;  // perPin
                InstrCal::Double compare; // perPin
            };

            PinVernier       pinVernier;
            Deskew           deskew;

            // Slot deskew handled special to add the necessary slotCal attributes.
            InstrCal::SystemSlotValue deskewSlotOffset; // value for board.

            unsigned int getDayLimit() { return 189; } // Timing cal needs re-run every 180 days (9 day leaway).
        };


        FactoryCal  factoryCal;  // Factory  Cal ** In Eeprom / file.  File is backup.
        
        ADCTransfer calSupport;  // Our boards cal support ADC device and load resistors.

        Ppmu        ppmu;        // PPMU Cal
        Levels      levels;      // Levels Cal

        Timing      timing;      // Timing Cal
            
    private:
        SampleBoardCalData(const LTXC::Core::InstrumentInfo&);
        ~SampleBoardCalData();
        
        // Disallow copies of any kind.
        SampleBoardCalData(const SampleBoardCalData&);
        SampleBoardCalData &operator=(const SampleBoardCalData&);
    };
}
