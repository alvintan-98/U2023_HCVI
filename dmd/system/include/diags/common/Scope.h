//=============================================================================
//
// Classes
//	Scope
//
// Description
//	This base class is to provide general interface to control scope
//
// Copyright © Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu May 2008
//=============================================================================

//=============================== Include files===============================

#ifndef Scope_h_
#define Scope_h_

#include <string>
#include <vector>


namespace CSC{
    namespace Diag{
        namespace Scope{
            static const int ACQUIRE_MODE_SAMPLE = 0;
            static const int ACQUIRE_MODE_AVG    = 1;
            static const int STRING_LEN = 512;
            static const int MAX_WFM_CURVE = 50000;
            static const int MAX_VALUE_LEN = 100;
            class Scope{
            public:
                Scope();
                virtual ~Scope();

                virtual void readMeInfo() = 0;
                virtual void reset() = 0;
                virtual void id(std::string &id) = 0;
                virtual void setHorizontalScale(double scale) = 0;
                virtual void setExternalAttenuation(int chan, double Atten) = 0;
                virtual void setVerticalPosition(int chan, double position) = 0;
                virtual void setVerticalOffset(int chan, double Voffset) = 0;
                virtual void setVerticalScale(int chan, double Vscale) = 0;
                virtual void setHorizontalPosition(double Hposition) = 0;
                virtual void setHorizontalReferencePosition(double HrefPosition) = 0;
                virtual void setHorizontalRecordLength(int HrecordLength) = 0;
                virtual void setAcquireMode(std::string mode) = 0;
                virtual void setNumAverages(int avgs) = 0;
                virtual void setTriggerSlope(std::string trgSlope) = 0;
                virtual void setTriggerSource(std::string trgSource) = 0;
                virtual void setTriggerMode(std::string trgMode) = 0;
                virtual void setTriggerLevel(double trgLevel) = 0;
                virtual double getTriggerLevel() = 0;
                virtual void setTriggerHoldoff(double trgHoldoff) = 0;

                // Do measuremnts on the scope
                virtual void setupMeasurement(int index, std::string type, int channel) = 0;
                virtual double getMeasurement(int index) = 0;
                virtual double getExternalAttenuation(int chan) = 0;
                virtual double getVerticalPosition(int chan) = 0;
                virtual double getVerticalOffset(int chan) = 0;
                virtual double getVerticalScale(int chan) = 0;
                virtual double getHorizontalScale() = 0;
                virtual double getHorizontalPosition() = 0;
                virtual double getHorizontalReferencePosition() = 0;
                virtual int getHorizontalRecordLength() = 0;
                virtual int getNumAverages() = 0;
                virtual double getHighLevel(int chan) = 0;
                virtual double getLowLevel(int chan) = 0;
                virtual double getMaxLevel(int chan) = 0;
                virtual double getMinLevel(int chan) = 0;
                virtual double getRiseTime(int chan, double hiRef, double loRef) = 0;
                virtual double getFallTime(int chan, double hiRef, double loRef) = 0;
                virtual double getPositivePulseWidth(int chan, double hiRef, double loRef) = 0;
                virtual double getNegativePulseWidth(int chan, double hiRef, double loRef) = 0;
                virtual void getWaveform (int chan, std::vector<double> &data,
                                          int length) = 0;
                virtual void waitNotBusy() = 0;

                virtual double getPosCrossing(int chan, std::string dir) = 0;
                virtual double getNegCrossing(int chan, std::string dir) = 0;

                virtual void clearData() = 0;   // Clear data stored in scope and displayed on screen
                virtual void stop() = 0;  // Go to stop mode
                virtual void run() = 0;   // Go to run mode

                // TDR related functions
                // Setup for a TDR measurement
                virtual void TDRpreset(int chan) = 0;
                // Enable/Disable the step generator
                virtual void TDRstate(int chan, bool enable) = 0;
                // Volt,Rho,Ohm - default is Rho for the preset
                virtual void TDRunits(int chan, std::string units) = 0;

                virtual void initScope() = 0;
                virtual void readScope (std::string &data, int bytes) = 0;
                virtual void writeScope (const std::string &msg) = 0;

                virtual void waitTimeout (double seconds);

            };
        }       // end of namespace Scope
    }       // end of namespace Diag
}       // end of namespace CSC

#endif //Scope_h_
