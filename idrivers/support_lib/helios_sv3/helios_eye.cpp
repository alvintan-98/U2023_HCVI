// *****************************************************************************
// helios_eye.cpp
// This is the physical driver eye measure setup and result syntax of the HELIOS.
// *****************************************************************************
#include "manageHwRuntime.h"

// Performs EyeMask / EyeMeasure execution on the HSI instrument.
//  SERDES.SetupEyeMeasure with array 2,4,6 are for EyeMask go-nogo testing.
//   struct.eyeScan == false
//    Setup matches the SERDES model for all SERDES instrument types.
//    Time limit is 0 to 100% UI.
//    Level is the specified Serdes spec'd level limit.

//  SERDES.SetupEyeMeasure with array n>6 is for an arbitrary user-defined scatter plot.
//   struct.eyeScan == false
//    Array values are not SW validated.  Values are limited to HW limits.
//    Nominal timing goes +\- 2UI,  Nominal level goes +\- 640mv
//
//  SERDES.SetupEyeMeasure start,stop,numSteps (level & time).
//   struct.eyeScan == true
//    Start,Stop,StepSize, for level scan and timing scan.
//    Scan timing goes from -1.99x UI to +1.99x UI, the HW limit with the selected LSB step 
//    Level is the instrument specified level range, possibly larger than the user accessable value.
//    Nominal timing goes +\- 2UI,  Nominal level goes +\- 640mv
//

/****  Example of EyeDiagram with proper values in TimeArray and LevelArray

                                                        A    B
           --- Example of 2 testPoints:   TimeArray:   25%, 75%
                                          LevelArray: 0.4V, 0.4V
                         ---------
                        /         \
                       /           \
               0.0V   .   A     B   .
                       \           /
                        \         /
                          --------

                                                        A     B     C     D
           --- Example of 4 testPoints:   TimeArray:   25%,  75%,  50%,  50%
                                          LevelArray: 0.0V, 0.0V, 0.6V, -0.6V
                          ---------
                0.6V     /    C    \
                        /           \
                0.0V   .   A     B   .
                        \           /
               -0.6V     \    D    /
                          --------

                                                        A     B     C     D     E     F
           --- Example of 6 testPoints:   TimeArray:   25%,  75%,  40%,  40%,  60%,  60%
                                          LevelArray: 0.0V, 0.0V, 0.6V, -0.6V, 0.6V, -0.6V
                          ---------
                0.6V     /   C  E   \
                        /            \
                0.0V   .   A      B   .
                        \            /
               -0.6V     \   D  F   /
                          ---------
*****/

using namespace LTXC;
namespace {
    enum EYE_MEASURE_TEST_POINT_IDX
    {
        A = 0, B = 1, C = 2, D = 3, E = 4, F = 5
    };

    std::string intToString(int i) {
        return std::to_string((long long int)i);
    }

    const double MIN_UI_PERCENT ( -1.5 );   
    const double MAX_UI_PERCENT (  2.0 );   
    const double MIN_VOD_HWVAL ( -0.63 );   
    const double MAX_VOD_HWVAL (  0.63 );   
    const int MAX_EYESCAN_POINTS( 1024 );

    //-------------------------------------------------------------------------------
    class HELIOS_PR_EYE_MEASURE_SETUP: public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        HELIOS_PR_EYE_MEASURE_SETUP (HELIOS_DRIVER * heliosDrv);
        void printEyeDiagram (FILE* fp, int indent=0) const;
        bool validateTime (const utl_IPinML& pins, const FloatM1D& value, bool& eyeDiagramPrinted) const;
        bool validateLevel (const utl_IPinML& pins, const FloatM1D& value, bool& eyeDiagramPrinted) const;
        bool validateEyeScan(const utl_IPinML& pins, const UTL_SERDES_EYE_MEASURE_STRUCT&) const;
        bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
        bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
        void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    HELIOS_PR_EYE_MEASURE_SETUP::HELIOS_PR_EYE_MEASURE_SETUP(HELIOS_DRIVER * heliosDrv):
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_EYE_MEASURE_SETUP,
                                      (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY |
                                                                  UTL_PROPERTY_WITHOUT_CACHE |   
                                                                  UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS)),
         heliosDriver(heliosDrv)
    {
        /* Intentionally left blank */
    }

    bool HELIOS_PR_EYE_MEASURE_SETUP::validateTime(const utl_IPinML& pins, const FloatM1D& value, bool& eyeDiagramPrinted) const
    {           
        int size = value.GetSize();

        if ((size < 2) || ((size < 6) && (size &1))) { // Allow 2,4,6... Size2,4,6 are an EyeMask test.  >6 is an user defined EyeMeasure
            EV_String errorStr;
            errorStr.sprintf("Unable to setup the Eye Measurement for pins: <%s> \
The Helios instrument supports three different eye-measure setups: 2-points, 4-points, and 6-points. \
The number of points is determined by the number of the elements within the TestPointTimeArray and the TestPointLevelArray. \
See transcript pad for additional details.\nThe provided TestPointTimeArray length must be 2, 4, or 6. \
However a length of <%d> was found.",
			     (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName(), size);
            if (!eyeDiagramPrinted) {
                printEyeDiagram(stdout);
                eyeDiagramPrinted = true;
            }
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, UTL_VOID,  __FILE__, __LINE__);
            return false;
        }

        if (size <= 6) // 2,4,6 = Orig sizing, limit to 0 to 100% UI
            for (int i = 0; i < size; i++) {  // no loop needed while using AnyLess/AnyGreater, but loop gives better error reporting                     
                if ((value[i].AnyLess(HELIOS_EYE_MEASURE_TIME_MIN)) || (value[i].AnyGreater(HELIOS_EYE_MEASURE_TIME_MAX))) {
                    EV_String errorStr;
                    errorStr.sprintf("The TestPointTimeArray value of index <%d> is outside the limit of min:%f max:%f. The value is ", 
                                     i, HELIOS_EYE_MEASURE_TIME_MIN, HELIOS_EYE_MEASURE_TIME_MAX);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, value[i],  __FILE__, __LINE__);
                    return false;
                }
            }
        else // no loop needed while using AnyLess/AnyGreater
            if (value.AnyLess(MIN_UI_PERCENT) || value.AnyGreater(MAX_UI_PERCENT)) {
                EV_String errorStr;
                errorStr.sprintf("The TestPointTimeArray has values outside the limit of min:%f max:%f.", MIN_UI_PERCENT, MAX_UI_PERCENT);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, UTL_VOID,  __FILE__, __LINE__);
                return false;
            }
        bool status = true;

        switch (size) {
        case (6):  // B > E (==F) > C (==D) > A            
            if (! ((value[B] > value[E]) && (value[E] > value[C]) && (value[C] > value[A]) && (value[E] == value[F]) && (value[C] == value[D])) ) {
                EV_String errorStr;
                errorStr.sprintf("Unable to setup the Eye Measurement for Helios pins: <%s>. \
A 6-point eye measure setup requires the following TestPointTime|LevelArray value relationships \
(see transcript pad for test point locations):\nTime points: ( B > E (==F) > C (==D) > A )\n\
Level points: ( C (== E) > A (==B) > D(==F) )\nThe provided TestPointTimeArray contains:",
				 (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
                UTL_ErrorValueList errorList;
                for (int i = 0; i < size; i++) 
                    errorList.push_back(UTL_ErrorValueInfo(("TestPointTimeArray["+intToString(i)+"]").c_str(), value[i]));

                if (!eyeDiagramPrinted) {
                    printEyeDiagram(stdout);
                    eyeDiagramPrinted = true;
                }
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, errorList,  __FILE__, __LINE__);
                status = false;
            }
            break;
        case (4):  // B > C (==D) > A            
            if (! ((value[B] > value[C]) && (value[C] > value[A]) && (value[C] == value[D]))) {
                EV_String errorStr;
                errorStr.sprintf("Unable to setup the Eye Measurement for Helios pins: <%s>. \
A 4-point eye measure setup requires the following TestPointTime|LevelArray value relationships (see transcript pad for test point locations):\n\
Time points: ( B > C (==D) > A )\nLevel points: ( C > A (==B) > D )\nThe provided TestPointTimeArray contains:",
				 (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
                UTL_ErrorValueList errorList;
                for (int i = 0; i < size; i++) 
                    errorList.push_back(UTL_ErrorValueInfo(("TestPointTimeArray["+intToString(i)+"]").c_str(), value[i]));

                if (!eyeDiagramPrinted) {
                    printEyeDiagram(stdout);
                    eyeDiagramPrinted = true;
                }
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, errorList,  __FILE__, __LINE__);
                status = false;
            }
            break;
        case (2):  // B > A
            if (! (value[B] > value[A])) {
                EV_String errorStr;
                errorStr.sprintf("Unable to setup the Eye Measurement for Helios pins: <%s>. \
A 2-point eye measure setup requires the following TestPointTime|LevelArray value relationships (see transcript pad for test point locations):\n\
Time points: ( B>A )\nLevel points: ( A==B )\nThe provided TestPointTimeArray contains:",
				 (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
                UTL_ErrorValueList errorList;
                for (int i = 0; i < size; i++)
                    errorList.push_back(UTL_ErrorValueInfo(("TestPointTimeArray["+intToString(i)+"]").c_str(), value[i]));

                if (!eyeDiagramPrinted) {
                    printEyeDiagram(stdout);
                    eyeDiagramPrinted = true;
                }
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, errorList,  __FILE__, __LINE__);
                status = false;
            }
            break;
        default: // Size >6 has no value relationship rules.
            break;
        }

        return status;    
    }

    bool HELIOS_PR_EYE_MEASURE_SETUP::validateLevel(const utl_IPinML& pins, const FloatM1D& value, bool& eyeDiagramPrinted) const
    {
        int size = value.GetSize();

        if ((size < 2) || ((size < 6) && (size &1))) { // Allow 2,4,6... Size2,4,6 are an EyeMask test.  >6 is an user defined EyeMeasure
            EV_String errorStr;
            errorStr.sprintf("Unable to setup the Eye Measurement for pins: <%s> \
The Helios instrument supports three different eye-measure setups: 2-points, 4-points, and 6-points. \
The number of points is determined by the number of the elements within the TestPointTimeArray and the TestPointLevelArray. \
See transcript pad for additional details.\nThe provided TestPointLevelArray length must be 2, 4, or 6. \
However a length of <%d> was found.",
			     (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName(), size);
            if (!eyeDiagramPrinted) {
                printEyeDiagram(stdout);
                eyeDiagramPrinted = true;
            }
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, UTL_VOID,  __FILE__, __LINE__);
            return false;
        }

        if (size <= 6) // Orig sizing, limit to defined VOD limits.
            for (int i = 0; i < size; i++) { // no loop needed while using AnyLess/AnyGreater, but loop gives better error reporting
                if ((value[i].AnyLess(HELIOS_VOD_MIN)) || (value[i].AnyGreater(HELIOS_VOD_MAX))) {
                    EV_String errorStr;
                    errorStr.sprintf("The TestPointLevelArray value of index <%d> is outside the limit of min:%f max:%f. The value is ",
                                     i, HELIOS_VOD_MIN, HELIOS_VOD_MAX);
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, value[i],  __FILE__, __LINE__);
                    return false;
                }
            }
        else // no loop needed while using AnyLess/AnyGreater
            if (value.AnyLess(MIN_VOD_HWVAL) || value.AnyGreater(MAX_VOD_HWVAL)) {
                EV_String errorStr;
                errorStr.sprintf("The TestPointLevelArray has values outside the limit of min:%f max:%f.", MIN_VOD_HWVAL, MAX_VOD_HWVAL);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, UTL_VOID,  __FILE__, __LINE__);
                return false;
            }
        bool status = true;

        switch (size) {
        case (6):  // C (== E) > A (==B) > D(==F)            
            if (! ((value[C] > value[A]) && (value[A] > value[D]) && (value[C] == value[E]) && (value[A] == value[B]) && (value[D] == value[F])) ) {
                EV_String errorStr;
                errorStr.sprintf("Unable to setup the Eye Measurement for Helios pins: <%s>. \
A 6-point eye measure setup requires the following TestPointTime|LevelArray value relationships \
(see transcript pad for test point locations):\nTime points: ( B > E (==F) > C (==D) > A )\n\
Level points: ( C (== E) > A (==B) > D(==F) )\nThe provided TestPointLevelArray contains:",
				 (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
                UTL_ErrorValueList errorList;
                for (int i = 0; i < size; i++)
                    errorList.push_back(UTL_ErrorValueInfo(("TestPointLevelArray["+intToString(i)+"]").c_str(), value[i]));

                if (!eyeDiagramPrinted) {
                    printEyeDiagram(stdout);
                    eyeDiagramPrinted = true;
                }
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, errorList,  __FILE__, __LINE__);
                status = false;
            }
            break;
        case (4):  // C > A > D            
            if (! ((value[C] > value[A]) && (value[A] > value[D]) && (value[A] == value[B])) ) {
                EV_String errorStr;
                errorStr.sprintf("Unable to setup the Eye Measurement for Helios pins: <%s>. \
A 4-point eye measure setup requires the following TestPointTime|LevelArray value relationships \
(see transcript pad for test point locations):\nTime points: ( B > C (==D) > A )\nLevel points: ( C > A (==B) > D )\n\
The provided TestPointLevelArray contains:",
				 (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
                UTL_ErrorValueList errorList;
                for (int i = 0; i < size; i++) 
                    errorList.push_back(UTL_ErrorValueInfo(("TestPointLevelArray["+intToString(i)+"]").c_str(), value[i]));

                if (!eyeDiagramPrinted) {
                    printEyeDiagram(stdout);
                    eyeDiagramPrinted = true;
                }
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, errorList,  __FILE__, __LINE__);
                status = false;
            }
            break;
        case (2):  // A (== B)
            if (! (value[A] == value[B])) {
                EV_String errorStr;
                errorStr.sprintf("Unable to setup the Eye Measurement for Helios pins: <%s>. \
A 2-point eye measure setup requires the following TestPointTime|LevelArray value relationships \
(see transcript pad for test point locations):\nTime points: ( B>A )\nLevel points: ( A==B )\n\
The provided TestPointLevelArray contains:",
				 (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName());
                UTL_ErrorValueList errorList;
                for (int i = 0; i < size; i++) 
                    errorList.push_back(UTL_ErrorValueInfo(("TestPointLevelArray["+intToString(i)+"]").c_str(), value[i]));

                if (!eyeDiagramPrinted) {
                    printEyeDiagram(stdout);
                    eyeDiagramPrinted = true;
                }
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, errorList,  __FILE__, __LINE__);
                status = false;
            }
            break;
        default: // Size >6 has no value relationship rules.
            break;
        }

        return status;
    }

    bool HELIOS_PR_EYE_MEASURE_SETUP::validateEyeScan (const utl_IPinML& pins, const UTL_SERDES_EYE_MEASURE_STRUCT& st) const
    {
        int errFlg(0);
        if (st.startPointTiming.AnyLess(MIN_UI_PERCENT) || st.startPointTiming.AnyGreater(MAX_UI_PERCENT)) errFlg |= 0x01;
        if (st.stopPointTiming.AnyLess(MIN_UI_PERCENT)  || st.stopPointTiming.AnyGreater(MAX_UI_PERCENT))  errFlg |= 0x02;
        if (st.startPointLevel.AnyLess(MIN_VOD_HWVAL) || st.startPointLevel.AnyGreater(MAX_VOD_HWVAL)) errFlg |= 0x04;
        if (st.stopPointLevel.AnyLess(MIN_VOD_HWVAL)  || st.stopPointLevel.AnyGreater(MAX_VOD_HWVAL))  errFlg |= 0x08;
        if (st.numberOfTimingPoints.AnyGreater(MAX_EYESCAN_POINTS)) errFlg |= 0x10;
        if (st.numberOfLevelPoints.AnyGreater(MAX_EYESCAN_POINTS))  errFlg |= 0x20;
        if (errFlg) {
            std::stringstream detail;
            detail<<"Invalid EyeMeasure setup detected:";
            if (errFlg &0x01) detail<<" StartTime";
            if (errFlg &0x02) detail<<" StopTime";
            if (errFlg &0x03) detail<<" outside of "<<MIN_UI_PERCENT<<" to "<<MAX_UI_PERCENT<<" UI Limit.";
            if (errFlg &0x04) detail<<" StartLevel";
            if (errFlg &0x08) detail<<" StopLevel";
            if (errFlg &0x0c) detail<<" outside of "<<MIN_VOD_HWVAL<<" to "<<MAX_VOD_HWVAL<<" V Limit.";
            if (errFlg &0x10) detail<<" numTimeValues";
            if (errFlg &0x20) detail<<" numLevelValues";
            if (errFlg &0x30) detail<<" greater than "<<MAX_EYESCAN_POINTS<<" points.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, detail.str().c_str(), NO_SITES, UTL_VOID,  __FILE__, __LINE__);
            return false;
        }
        return true; // Ok if we get here.
    }

    bool HELIOS_PR_EYE_MEASURE_SETUP::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
    {
        if (hwType == heliosDriver->GetTxHWType())
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "EyeMeasure only valid for SERDES RX Lanes", 
                            NO_SITES, UTL_VOID ,  __FILE__, __LINE__);
        return true;
    }

    bool HELIOS_PR_EYE_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        if (pins.GetHWTypes().Contains(heliosDriver->GetTxHWType())) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
                            "EyeMeasure only valid for SERDES RX Lanes", 
                            NO_SITES, UTL_VOID ,  __FILE__, __LINE__);
            return false;
        }

        utl_IPinML rxPins(pins);
        rxPins.SetFilter(heliosDriver->GetRxHWType());
        if (rxPins.GetFilteredTesterBusResource().empty())
            return true;

        UTL_SERDES_EYE_MEASURE_STRUCT& st = (UTL_SERDES_EYE_MEASURE_STRUCT&) value;
        if (st.eyeScan) 
            return validateEyeScan(rxPins, st);

        // else eyeMask setup.
        const FloatM1D& timeArray  = st.testPointsTime;
        const FloatM1D& levelArray = st.testPointsLevel;

        if ( ((timeArray == UTL_VOID) && (levelArray != UTL_VOID)) || ((timeArray != UTL_VOID) && (levelArray == UTL_VOID)) ) {
            EV_String errorStr;
            errorStr.sprintf("The TestPointTimeArray or the TestPointLevelArray is not specified. \
In order to clear a previously defined EyeMeasure setup, both the TestPointTimeArray and the TestPointLevelArray need to be UTL_VOID.\n\
The length of the provided TestPointTimeArray is <%d> and the length of the provided TestPointLevelArray is <%d>.", 
                             timeArray.GetSize(), levelArray.GetSize());
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, UTL_VOID,  __FILE__, __LINE__);
            return false;
        }
        if ((timeArray == UTL_VOID) && (levelArray == UTL_VOID)) { // clear previously defined setup
            return true;
        }

        bool eyeDiagramPrinted = false;
        bool status        = validateTime(rxPins, timeArray, eyeDiagramPrinted);
        if (status) status = validateLevel(rxPins, levelArray, eyeDiagramPrinted);
        if (status && (timeArray.GetSize() != levelArray.GetSize()) ) {
            EV_String errorStr;
            errorStr.sprintf("Unable to setup the Eye Measurement for pins: <%s>. \
The Helios instrument supports three different eye-measure setups: 2-points, 4-points, and >=6-points. \
The number of points is determined by the number of the elements within the TestPointTimeArray and the TestPointLevelArray. \
See transcript pad for additional details.  The length of the provided TestPointTimeArray is <%d> and the length of the provided \
TestPointLevelArray is <%d>.  The array lenghts do not match. Unable to determine the number of points for this setup.", 
                             (const char*)UTL_GetPinMLFromPgid(pins.GetPgid()).GetName(), timeArray.GetSize(), levelArray.GetSize());
            if (!eyeDiagramPrinted) {
                printEyeDiagram(stdout);
                eyeDiagramPrinted = true;
            }
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER , errorStr.getString(), NO_SITES, UTL_VOID,  __FILE__, __LINE__);
            return false;
        }
        return status;
    }

    void HELIOS_PR_EYE_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
        utl_IPinML rxPins(pins);
        rxPins.SetFilter(heliosDriver->GetRxHWType());
        if (rxPins.GetFilteredTesterBusResource().any()) {
            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());       
            rMngr.setupEyeMeasure(rxPins, (const UTL_SERDES_EYE_MEASURE_STRUCT&) value);
        }
    }

    void HELIOS_PR_EYE_MEASURE_SETUP::printEyeDiagram(FILE *fp, int indent) const
    {
        fprintf(fp, "%sA two test point SerDes eye measure setup diagram:\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s--.     .-------.     .--                 .---------------------------------------.\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s   \\   /         \\   /		      | Test point | Defined by array element |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s    \\ /           \\ /		      |------------+--------------------------|\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s     x   A     B   x		      |         A  |  0                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s    / \\           / \\		      |         B  |  1                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s   /   \\         /   \\	              `---------------------------------------'\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s--'     `-------'     `--\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%sA four test point SerDes eye measure setup diagram:\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s--.     .-------.     .--                 .---------------------------------------.\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s   \\   /    C    \\   /		      | Test point | Defined by array element |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s    \\ /           \\ /		      |------------+--------------------------|\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s     x   A     B   x		      |         A  |  0                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s    / \\           / \\		      |         B  |  1                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s   /   \\    D    /   \\		      |         C  |  2                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s--'     `-------'     `--	              |         D  |  3                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s                                          `---------------------------------------'\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%sA six test point SerDes eye measure setup diagram:\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s--.     .--------.     .--                .---------------------------------------.\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s   \\   /   C  E   \\   /	              | Test point | Defined by array element |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s    \\ /            \\ /		      |------------+--------------------------|\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s     x   A      B   x		      |         A  |  0                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s    / \\            / \\		      |         B  |  1                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s   /   \\   D  F   /   \\	              |         C  |  2                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s--'     `--------'     `--	              |         D  |  3                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s				              |         E  |  4                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s				              |         F  |  5                       |\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s                                          `---------------------------------------'\n", EV_NS(ev_Indent(indent+1)));
        fprintf(fp, "%s\n", EV_NS(ev_Indent(indent+1)));
    }


    //-------------------------------------------------------------------------------
    class HELIOS_PR_EYE_MEASURE_READ_RESULT: public UTL_PROPERTY_STRUCT_PINML
    {
    public:
        HELIOS_PR_EYE_MEASURE_READ_RESULT(HELIOS_DRIVER * heliosDrv);
        void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
    private:
        HELIOS_DRIVER *heliosDriver;
    };

    //-------------------------------------------------------------------------------
    HELIOS_PR_EYE_MEASURE_READ_RESULT::HELIOS_PR_EYE_MEASURE_READ_RESULT(HELIOS_DRIVER * heliosDrv):
                    UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_EYE_MEASURE_READ_RESULT,
                                              (UTL_PROPERTY_DESCRIPTION)  (UTL_PROPERTY_READ_ONLY  |
                                                                           UTL_PROPERTY_WITHOUT_CACHE |
                                                                           UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                           UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                           UTL_PROPERTY_WITHOUT_LOCAL_SS )),
        heliosDriver(heliosDrv)
    {
        /* Intentionally left blank */
    }

    void HELIOS_PR_EYE_MEASURE_READ_RESULT::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
    {
        utl_IPinML rxPins(pins);
        rxPins.SetFilter(heliosDriver->GetRxHWType());
        if (rxPins.GetFilteredTesterBusResource().any()) {

            UTL_SERDES_EYE_MEASURE_RESULT_STRUCT& st = (UTL_SERDES_EYE_MEASURE_RESULT_STRUCT&) value;
            st.eyeScan = false;
            TMResultM& result = st.flag;
            result = TM_PASS;
            UnsignedM2D& failData    = st.failData;

            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());

            switch (st.Task) {
                case UTL_SERDES_EYE_MEASURE_GET_RESULT_TASK:
                    rMngr.readEyeMeasureResult(rxPins, result);
                    break;
                case UTL_SERDES_EYE_MEASURE_GET_RESULT_AND_FAIL_TASK:
                    rMngr.readEyeMeasureResult(rxPins, result, failData);
                    break;
                case UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK: // used by GDT
                    rMngr.getEyeMeasureSetupAndResults(rxPins, st);
                    break;
                default:
                    break;
            }
        }
    }

} // namespace

//---------------------------------------------------------------------------
//-------------------------------------------------------------------------------
void HELIOS_DRIVER::InitializeEyeMeasure()
{
    RegisterProperty(new HELIOS_PR_EYE_MEASURE_SETUP(this));
    RegisterProperty(new HELIOS_PR_EYE_MEASURE_READ_RESULT(this));
}

