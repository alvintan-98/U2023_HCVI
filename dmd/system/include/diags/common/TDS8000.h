//=============================================================================
//
// Classes
//	TDS8000
//
// Description
//	This class is to provide APIs to control Tek TDS800 series scopes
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

#ifndef TDS8000_h_
#define TDS8000_h_

#include <string>
#include "ni488.h"
#include "Scope.h"

using namespace CSC::Diag::Scope;

namespace CSC{
    namespace Diag{
        namespace TDS8000{
            class TDS8000: public Scope::Scope{
            public:
                TDS8000();
                virtual ~TDS8000();

                virtual void readMeInfo();
                virtual void reset();
                virtual void id(std::string &id);
                virtual void setHorizontalScale(double scale);

                virtual void setExternalAttenuation(int chan, double attenuation);
                virtual void setVerticalPosition(int chan, double position);
                virtual void setVerticalOffset(int chan, double Voffset);
                virtual void setVerticalScale(int chan, double Vscale);
                virtual void setHorizontalPosition(double Hposition);
                virtual void setHorizontalReferencePosition(double HrefPosition);
                virtual void setHorizontalRecordLength(int HrecordLength);
                virtual void setAcquireMode(std::string mode);
                virtual void setNumAverages(int avgs);
                virtual void setTriggerSlope(std::string trgSlope);
                virtual void setTriggerSource(std::string trgSource);
                virtual void setTriggerMode(std::string trgMode);
                virtual void setTriggerLevel(double trgLevel);
                virtual double getTriggerLevel();
                virtual void setTriggerHoldoff(double trgHoldoff);

                // Do measuremnts on the scope
                virtual void setupMeasurement(int index, std::string type, int channel);
                virtual double getMeasurement(int index);
                virtual double getExternalAttenuation(int chan);
                virtual double getVerticalPosition(int chan);
                virtual double getVerticalOffset(int chan);
                virtual double getVerticalScale(int chan);
                virtual double getHorizontalScale();
                virtual double getHorizontalPosition();
                virtual double getHorizontalReferencePosition();
                virtual int getHorizontalRecordLength();
                virtual int getNumAverages();

                virtual double getHighLevel(int chan);
                virtual double getLowLevel(int chan);
                virtual double getMaxLevel(int chan);
                virtual double getMinLevel(int chan);
                virtual double getRiseTime(int chan, double hiRef, double loRef);
                virtual double getFallTime(int chan, double hiRef, double loRef);
                virtual double getPositivePulseWidth(int chan, double hiRef, double loRef);
                virtual double getNegativePulseWidth(int chan, double hiRef, double loRef);


                virtual void getWaveform (int chan, std::vector<double> &data,
                                          int length);

                virtual void waitNotBusy();

                virtual double getPosCrossing(int chan, std::string dir);
                virtual double getNegCrossing(int chan, std::string dir);

                virtual void clearData();   // Clear data stored in scope and displayed on screen
                virtual void stop();  // Go to stop mode
                virtual void run();   // Go to run mode

                // TDR related functions
                // Setup for a TDR measurement
                virtual void TDRpreset(int chan);
                // Enable/Disable the step generator
                virtual void TDRstate(int chan, bool enable);
                // Volt,Rho,Ohm - default is Rho for the preset
                virtual void TDRunits(int chan, std::string units);

                virtual void initScope();
                virtual void readScope (std::string &data, int bytes);
                virtual void writeScope (const std::string &msg);

            private:
                double getCrossing(int chan, std::string cross, std::string dir);
                double getLevel(int chan, std::string levelType);
                double getRiseFallTime(int chan, double hiRef,
                                               double loRef, std::string riseFall);
                double getPulseWidth(int chan, double hiRef,
                                             double loRef, bool positive);
                void getRawData(int chan, std::string &asciiData, int length);
                void decodeWaveform(std::string asciiData,
                                    std::vector<double> &data, int length);
                void findScope();
                void gpibRead(std::string &data, int bytes);
                void gpibWrite(const std::string &msg);

            private:
                std::string scopeId;
                Addr4882_t scopeAddress;
            };
        }       // end of namespace TDS8000
    }       // end of namespace Diag
}       // end of namespace CSC

#endif //TDS8000_h_
