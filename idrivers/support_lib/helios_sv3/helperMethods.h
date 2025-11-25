#pragma once
/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// This file several helper methods used in multiple places for the Helios driver.

#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/NestedRsrcIter.h"
#include "helios.h"
#include <math.h>

namespace LTXC {
    namespace Helios {

        // Generic Resource memory object to hold HW data values. 
        //  Write toHW using the HelperMethods::writeUIntRMem
        typedef Core::SitelessResourceMemory<unsigned int> UIntLaneMem;

        //-------------------------------------------------------------
        // Hw Access interface with hwConverter.
        class HwValConverter {
        public:
            HwValConverter() {}
            virtual ~HwValConverter() {}
            virtual int  getHwVal (double userVal) const = 0; // Pure virtual to force defintion
            virtual double getDbl (int hwVal) const = 0;
            virtual int  dmaInc() const { return 1; } // Num 32bit words per entry.
            virtual double getDbl (Cosmos::ulong64 v) const { return getDbl((int)v); }
            // These point to hwVal which could be 32bit (dmaInc =1), 64bit (dmaInc =2), ...
            virtual unsigned int getUserInt(int *hwVal) const {
                if ((dmaInc() > 1) && (hwVal[1] != 0)) return -1; // Return fullscale value.
                else return *hwVal;
            }
            virtual double       getUserDbl(int *hwVal) const {
                if (dmaInc() > 1) return getDbl(*((Cosmos::ulong64*)hwVal));
                else return getDbl(*hwVal);
            }
        };

        // Vswing and Vod are 1uV LSB HW values.
        class LevelConverter : public Helios::HwValConverter {
        public:
            LevelConverter() {}
            ~LevelConverter() {}
            int getHwVal (double val) const {
                val /= HELIOS_LEVEL_RESOLUTION;
                return (int) val; // return 32bit signed integer, 1uV LSB.
            }
            double getDbl(int hwVal) const {
                return hwVal * HELIOS_LEVEL_RESOLUTION;
            }
        };

        // Emphasis
        class EmphasisPreTapConverter : public Helios::HwValConverter {
        public:
            EmphasisPreTapConverter() {}
            ~EmphasisPreTapConverter() {}
            int getHwVal (double val) const {
                double resolution = 1.0/15;
                double trans = 1.0;
                double new_val =  fabs(val);
                for (int ii=16; ii>0; ii--) {
                    trans = trans - resolution;
                    if (new_val > trans)  {
                        int ret_val = ( (val<0) ? (ii-1)*(-1) : (ii-1) );
                        return ret_val;
                    }
                }
                return 0;
            }
            double getDbl (int hwVal) const {
                return hwVal;
            }
        };

        class EmphasisPostTap1Converter : public Helios::HwValConverter {
        public:
            EmphasisPostTap1Converter() {}
            ~EmphasisPostTap1Converter() {}
            int getHwVal (double val) const {
                double resolution = 1.0/31;
                double trans = 1.0;
                double new_val =  fabs(val);
                for (int ii=32; ii>0; ii--) {
                    trans = trans - resolution;
                    if (new_val > trans)  {
                        int ret_val = ii-1;
                        return ret_val;
                    }
                }
                return 0;
            }
            double getDbl (int hwVal) const {
                return hwVal;
            }
        };

        class EmphasisPostTap2Converter : public Helios::HwValConverter {
        public:
            EmphasisPostTap2Converter() {}
            ~EmphasisPostTap2Converter() {}
    
            int getHwVal (double val) const {
                double resolution = 1.0/15;
                double trans = 1.0;
                double new_val =  fabs(val);
                for (int ii=16; ii>0; ii--) {
                    trans = trans - resolution;
                    if (new_val > trans)  {
                        int ret_val = ( (val<0) ? (ii-1)*(-1) : (ii-1) );
                        return ret_val;
                    }
                }
                return 0;
            }
            double getDbl (int hwVal) const {
                return hwVal;
            }
        };

        // Equalization
        class EqualizationConverter : public Helios::HwValConverter {
        public:
            EqualizationConverter() {}
            ~EqualizationConverter() {}
            int getHwVal (double val) const {
                double resolution = (HELIOS_EQUALIZATION_MAX-HELIOS_EQUALIZATION_MIN)/(HELIOS_EQUALIZATION_STEPS-1);
                double trans = HELIOS_EQUALIZATION_MAX;
                for (int ii=(HELIOS_EQUALIZATION_STEPS-1); ii>0; ii--) {
                    trans = trans - resolution;
                    if (val > trans)  {
                        return (ii);
                    }
                }
                return HELIOS_EQUALIZATION_MIN;
            }
            double getDbl (int hwVal) const {
                return hwVal;
            }
        };

        class EqualizationDCGainConverter : public Helios::HwValConverter {
        public:
            EqualizationDCGainConverter() {}
            ~EqualizationDCGainConverter() {}
            int getHwVal (double val) const {
                double resolution = (HELIOS_EQUALIZATION_DCGAIN_MAX-HELIOS_EQUALIZATION_DCGAIN_MIN+1)/HELIOS_EQUALIZATION_DCGAIN_STEPS;
                double trans = HELIOS_EQUALIZATION_DCGAIN_MAX;
                for (int ii=HELIOS_EQUALIZATION_DCGAIN_STEPS; ii>0; ii--) {
                    trans = trans - resolution;
                    if (val > trans)  {
                        return (ii-1);
                    }
                }
                return HELIOS_EQUALIZATION_DCGAIN_MIN;
            }
            double getDbl (int hwVal) const {
                return hwVal;
            }
        };


        // RX_PHS_DELAY
        class EyeMeasureTimeConverter : public Helios::HwValConverter {
            double _uiSize;
        public:
            EyeMeasureTimeConverter(double dataRate) {
                setDataRate(dataRate);
            }
            ~EyeMeasureTimeConverter() {}
            void setDataRate(double dataRate) { 
                if (dataRate > 0) _uiSize = 1.0/dataRate;
                else _uiSize = 100e-12;
            }
            double uiSize() const { return _uiSize; }
            int getMaxDelay () const {
                double val = ((double) (_uiSize * 2) / HELIOS_EYE_MEASURE_TIME_RESOLUTION );
                return (int) val; // returns 32bit signed integer in femtoseconds
            }
            int getHwVal (double val) const {
                val = ((double) ((val - 0.5) * _uiSize ) / HELIOS_EYE_MEASURE_TIME_RESOLUTION ); // 0.5 center of eye
                return (int) val; // returns 32bit signed integer in femtoseconds
            }
            double getDbl(int hwVal) const {
                double tval( ( hwVal * HELIOS_EYE_MEASURE_TIME_RESOLUTION ) / _uiSize );
                return tval + 0.5;  // Add 0.5 to account for SV3D default at 0 position.
            }
        };

        // TX Offset Converter
        class TXOffsetConverter : public Helios::HwValConverter {
            double _decimationLsb;       // duration of the instrument UI (as a function of the dataRatio)

        public:
            TXOffsetConverter(double decimationLsb) { _decimationLsb = decimationLsb; }
            ~TXOffsetConverter() {}
            int getHwVal (double userDelayValue) const {
                return ((userDelayValue + (_decimationLsb/2)) / _decimationLsb); // number of coarse steps (with replicaton ratio)
            }
	    double getDbl (int hwVal) const { return -1.0; }   // pure virtual not used by this derived class
            void getRange (double &min, double &max) const {
                min = 0;
                max = _decimationLsb * (HELIOS_COARSE_DELAY_MAX - HELIOS_COARSE_DELAY_MIN); // convert to seconds
            }
        };

        class AmplitudeConverter : public Helios::HwValConverter {
            double _uiVal;
        public:
            AmplitudeConverter(Cosmos::ulong64 iDrate): _uiVal((iDrate == 0) ? 0 : 10.0/iDrate) {}
            ~AmplitudeConverter() {}
            int getHwVal (double pctVal) const { // User programs percent of UI.
                double timVal(pctVal * _uiVal);
                timVal /= 1e-12;   // Convert period value to pS whole number.
               return static_cast<int>(timVal); // return 32bit unsigned integer, 1pS LSB.
            }
            double getDbl (int hwVal) const {
                return (hwVal * 1e-12) / _uiVal;
            }
        };

        class FreqConverter : public Helios::HwValConverter {
        public:
            FreqConverter() {}
            ~FreqConverter() {}
            int getHwVal (double val) const {
                return static_cast<int>(val); // return 32bit unsigned integer, 1Hz LSB.
            }
            double getDbl (int hwVal) const {
                return ((unsigned int) hwVal); // return as double, but convert from 32bit unsigned integer, 1Hz LSB.
            }
        };

        class RandomConverter : public Helios::HwValConverter {
            double _uiVal;
        public:
            RandomConverter(Cosmos::ulong64 iDrate): _uiVal((iDrate == 0) ? 0 : 10.0/iDrate) {}
            ~RandomConverter() {}
            int getHwVal (double pctVal) const { // User programs percent of UI.
                double timVal(pctVal * _uiVal);
                timVal /= 1e-12;   // Convert period value to pS whole number.
                // std::cout << "ranConv: " << _uiVal << " : " << pctVal << " : "  << timVal  << std::endl;
                return static_cast<int>(timVal); // return 32bit unsigned integer, 1pS LSB.
            }
            double getDbl (int hwVal) const {
                return (hwVal * 1e-12) / _uiVal;
            }
        };

        class HelperMethods {
        public:
            // Write the utlData for the associated pins to the hwAddr.
            static void doHwWrite(const utl_IPinML&, const UTL::FloatM1D&, int hwAddr, const HwValConverter&);
            static void doHwWrite(const utl_IPinML&, const UTL::IntM1D&, int hwAddr);

            // Write the UIntLaneMem to the hwAddr, using Resource from HWContext.
            static void writeUIntRMem(Core::HWContext&, const UIntLaneMem&, unsigned int hwAddr, bool individualWrites = false);

            // Read 32bit/64bit to UTL Variable or RsrcMemory object.  UInt from 64 struncates value.
            static void hwRead(const utl_IPinML&, UTL::UnsignedM1D&, int hwAddr, const HwValConverter&);
            static void hwRead(const utl_IPinML&, UTL::UnsignedM2D&, int hwAddr, int d2x, const HwValConverter&);
            static void hwRead(const utl_IPinML&, UTL::FloatM1D&,    int hwAddr, const HwValConverter&);
            // Read hwAddr to the UIntLaneMem, using Resource from HWContext.
            static void hwRead(Core::HWContext&, UIntLaneMem&, unsigned int hwAddr, const HwValConverter&);

        private: // Disallow any existence, methods are all global.
            HelperMethods();
        };

        // TxGroup iter, Iterates to indiviual TxGroup for HW prograhwReadmming.
        // Base class provides all standard RsrcIter functionality.

        // (*TxGroupLaneIter) should be used only for [Group Bitfield] registers; for [Channel Bitfield] registers, use getGroupRsrc()

        class TxGroupLaneIter : public Core::NestedRsrcIter {
            Core::SitelessHwResource _sitelessRsrc;
            int _groupId;

            int _findGroupId();

            virtual void _setBegin();        // overriding baseclass methods.
            virtual void _setEnd();
            virtual void _next(int delta);
            virtual const Core::Resource &_getResource(); // The single groupRsrc 0..3.

        public: 
            virtual ~TxGroupLaneIter();
            TxGroupLaneIter(const Core::Resource&);
            TxGroupLaneIter(const TxGroupLaneIter&);
            TxGroupLaneIter &operator=(const TxGroupLaneIter&);

	    static const Core::NestedRsrcIter::RsrcIdNest &getIdNest(const Core::Resource &rsrc);

            int getGroupId() const { return _groupId; }  // Returns Id 0-3 or -1.
            void getGroupRsrc(Core::Resource&) const; // Gets rsrc for current group.
        };
    }
}

