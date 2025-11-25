#ifndef __CSCDCMINTERFACE_H__
#define __CSCDCMINTERFACE_H__

//****************************************************************************
//
//   Revision Information:
//
//   $Revision:  $
//   $Date: $
//   $Author: $
//
//****************************************************************************
//
//   $Workfile: CSCDCMInterface.h$
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:       1.0
//
//   Date:          Feb 15th 2005
//
//   Author:        Charles Ko
//
//   Description:   CSCDCMInterface class defines the user API giving access to
//                  the Digital Capture portion of the system.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------

//
//=============================================================================

#include <string>
#include <vector>
#include "CscDmdApi.h"
#include "CSCDCMPerSignalInterface.h"
#include "CSCBasicTypes.h"

/**
   The DCM interface class  provides a way for the user to access the
   Data Capture Memory information.<br>
   Current implementation only allows use of signal group that doesn't span Omni boundary (ch0-47 and ch48-95)
   Signal group name used in add() function determines the targetting Omni/Capture memory.<br>
   Signal group name used in getCapturedDataBySite()/getCapturedAPGDataBySite() must contain subset of elemental signals that is specified in the corresponding add() function.<br>
   Signal group name used in deserialized getCapturedDataBySite() must be an elemental signal that is specified in the corresponding add() function.
 */

class CSCDCMInterface
{
public:

   virtual ~CSCDCMInterface() {}
    /**
       Registers a capture set name by storing the specified list of start and end label pairs and associating them
       with a signal or signal group.
       \par Synopsis: virtual void cscTester->DCM()->add(const std::string & captureSetName,
       <b>const std::vector<std::string> & startLabelNameList, const std::vector<std::string> & endLabelNameList,</b>
       \n <b>const std::string & signalName )</b>
       \param[in] captureSetName Unique name of the capture set
       \param[in] startLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each start label for capture segment.
       The label name must exist in the associated STIL file
       or can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \param[in] endLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each end label for the capture segment.
       The label name must exist in the associated STIL file or
       can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \n Note 1: The size of the startLabelNameList and the endLabelNameList must be the same.
       \n Note 2: startLabelList[0] is paired with endLabelList[0] etc...
       \n Note 3: There can be no overlapping capture sets and there must be at least one
       vector that is not captured between the end of one capture set and the start of another.
       \n Note 4: Label names specified are resolved into addresses and remembered statically
       in the capture set. This means that if a label name were to be deleted or modified after
       the "add" API is called, the change would not be reflected in the captured data addresses.
       \param[in] signalName Signal name or signal group for which to store data. The captured data is stored
       MSB to LSB. For example, if the signal group is defined to be SigGrp= SigA + SigB + SigC, then the
       result value for SigC will be stored in the LSB of the return data.
       \n Note: For purposes of speed, using one level down grouping for the signal name is recommended.
       One level down grouping means that only elemental signal names are defined in the specified signal group.
       \return void
       \exception CSCErrorLabelNotFound:
       If any of the labels in the list is not defined, an error
       exception is thrown with message, "Label is not defined".
       \exception CSCErrorDCMSegmentOrder:
       Each label associates with a unique vector memory
       address. If the start label associated address is bigger than the
       end label, an error exception is thrown with the message, "Segment
       Start Label resolves to higher address than end label".
       \exception CSCErrorDCMOverlapSegFound:
       If overlapping segments are found, an error exception is
       thrown with the message, "Segment (start label A1, end label A2) and
       segment (start label B1, end label B2) overlap".
       \exception CSCErrorDCMNestedSegmentFound:
       If nested segments are found, an error exception is thrown
       with the message, "Segment (start label A1, end label A2) includes
       segment (start label B1, end label B2).
       \exception CSCErrorDCMDuplicateLabelFound:
       If a duplicate use of a start or end label is found, an error
       exception is thrown with the message, "Duplicate use of label A1 as start
       label (Segment 2 and 3)"
       \exception CSCErrorDCMCaptureSignalExceed:
       If the number of elemental signals exceeds 32 (the size of one
       data record - unsigned int), an error exception is thrown with
       the message, "Specified signal group count exceeds 32".
       \par Example:
       \code
       // Create the pattern label segments to store
       std::vector<std::string> startLabelNameList;
       std::vector<std::string> endLabelNameList;
       startLabelNameList.push_back( "pat1:startLabel0" );
       startLabelNameList.push_back( "pat1:startLabel1" );
       endLabelNameList.push_back( "pat1:endLabel0" );
       endLabelNameList.push_back( "pat1:endLabel1" );

       // Assume the following signal groups are defined in stil file
       // SigG1 = 'SigA + SigB';
       // SigG2 = 'SigC + SigD';
       // SigG3 = 'SigG1 + SigG2';

       // Add a set with all four signals
       cscTester->DCM()->add("DCMdata", startLabelLst, endLabelLst, "SigG3");
       cscTester->DCM()->enable("DCMdata");

       // Capture the DUT output
       cscExec->Test()->resetCumulativeResult(); // Clear the fail memory
       cscTester->Seq()->start("pat1");
       while (cscTester->Seq()->getRunStatus() == BUSY);
       unsigned int CaptureData[16];
       cscTester->DCM()->getCapturedDataBySite(0, "SigG3", 0, 16, CaptureData, DCM_HW);

       // Print the results
       cout << "DCM: getCapturedCycleCount = " << cscTester->DCM()->getCapturedCycleCount() << endl;
       for (i=0; i < 16; i++) {
            cout << "\tDCMdata: " << (CaptureData[i] & 0xf)  << endl;
       }
       \endcode
    */
    virtual void add( const std::string &captureSetName,
          const std::vector<std::string> &startLabelNameList,
                      const std::vector<std::string> &endLabelNameList,
          const std::string &signalName ) =0;

    /**
       Returns the registered capture set values for the specified capture set name. Use this API to
       retrieve the values that were specified by the "add" API for the same capture set name.
       \par Synopsis: virtual void cscTester->DCM()->get( const std::string & captureSetName,
       <b>std::vector<std::string> &startLabelNameList, std::vector<std::string> &endLabelNameList,</b>
       \n <b>std::string & signalName)</b>
       \param[in] captureSetName Name of capture set
       \param[out] startLabelNameList a container for the returned vector of stored start labels for the capture set.
       \param[out] endLabelNameList a container for the returned vector of stored end labels for the capture set.
       \param[out] signalName returned value of the signal or signal group name that was registered with the specified capture set.
       \return void
       \exception CSCErrorCaptureSetNotFound: If the capture set name is not found,
       an error exception is thrown with the message, "Capture set XYZ is not found".
       \par Example:
       \code
       std::vector<std::string> startLabelNameList2;
       std::vector<std::string> endLabelNameList2;
       startLabelNameList2.push_back( "pat0:startLabel2" );
       startLabelNameList2.push_back( "pat0:startLabel3" );
       endLabelNameList2.push_back( "pat0:endLabel2" );
       endLabelNameList2.push_back( "pat0:endLabel3" );
       cscTester->DCM()->add("DCM_set_name2", startLabelNameList2, endLabelNameList2, "sigGrpB");
       ...
       std::vector<std::string> retStartLabel;
       std::vector<std::string> retEndLabel;
       std::string retSignalName;
       cscTester->DCM()->get("DCM_set_name2", retStartLabel, retEndLabel, retSignalName);
       // display to screen
       std::vector<std::string> const_iterator startIter;
       std::vector<std::string> const_iterator endIter;
       cout << "Capture Set DCM_set_name2" << endl;
       cout << "Signal Name: "  << retSignalName << endl;
       for (startIter = retStartLabel.begin(), endIter = retEnlabel.begin();
            startIter != retStartLabel.end(); ++startIter, ++endIter ) {
    cout << "Start Label: "  << *startIter ;
    cout << "\tEnd Label: "  << *endIter << endl;
       }
       \endcode
       Output:
        Capture Set Name DCM_set_name2
  \n Signal Name =   sigGrpB
  \n Start Label = pat0:startLabel2   End Label = pat0:endLabel2
  \n Start Label = pat0:startLabel3   End Label = pat0:endLabel3
    */
    virtual void get( const std::string & captureSetName,
          std::vector<std::string> & startLabelNameList,
                      std::vector<std::string> & endLabelNameList,
          std::string &signalName )= 0;

    /**
       Registers a capture set name by storing the specified list of start and end label pairs and associating them
       with a signal or signal group.
       <br>This overloaded API is similar to other cscTester->DCM()->add(...) API's except that it also supports:
       <br>1. Deep fail capture by specifying the CAPTURE_FAILS capture mode.

    \par Synopsis: virtual void cscTester->DCM()->add(const std::string & captureSetName,
    <b>const std::vector<std::string> & startLabelNameList, const std::vector<std::string> & endLabelNameList,</b>
    \n <b>const std::string & signalName, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList)</b>

    \param[in] captureSetName Unique name of the capture set
    \param[in] startLabelNameList A capture set may have multiple capture segments.
    This vector parameter contains the name of each start label for capture segment.
    The label name must exist in the associated STIL file
    or can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
    \param[in] endLabelNameList A capture set may have multiple capture segments.
    This vector parameter contains the name of each end label for the capture segment.
    The label name must exist in the associated STIL file or
    can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
    \n Note 1: The size of the startLabelNameList and the endLabelNameList must be the same.
    \n Note 2: startLabelList[0] is paired with endLabelList[0] etc...
    \n Note 3: There can be no overlapping capture sets and there must be at least one
    vector that is not captured between the end of one capture set and the start of another.
    \n Note 4: Label names specified are resolved into addresses and remembered statically
    in the capture set. This means that if a label name were to be deleted or modified after
    the "add" API is called, the change would not be reflected in the captured data addresses.
    \param[in] signalName Signal name or signal group for which to store data.
    \param[in] captureModeList
    \arg CAPTURE_ALL - capture all vectors within the start/end labels
    \arg CAPTURE_FAILS - only capture failing vectors within the start/end labels
    \return void
    \see Example: get()
 */
 virtual void add(
             const std::string &captureSetName,
             const std::vector<std::string> &startLabelNameList,
             const std::vector<std::string> &endLabelNameList,
             const std::string &signalName,
             const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList) = 0;

 /**
    Returns the registered capture set values for the specified capture set name. Use this API to
    retrieve the values that were specified by the "add" API for the same capture set name.
    The usage of this API is similar to the other cscTester->DCM()->get(...) which is
    used for data capture mode only. This API was added to support deep fail capture by also getting
    the capture mode.
    \par Synopsis: virtual void cscTester->DCM()->get( const std::string & captureSetName, 
    <b>std::vector<std::string> &startLabelNameList, std::vector<std::string> &endLabelNameList,</b>
    \n <b>std::string & signalName, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList)</b>
    \param[in] captureSetName Name of capture set
    \param[out] startLabelNameList a container for the returned vector of stored start labels for the capture set.
    \param[out] endLabelNameList a container for the returned vector of stored end labels for the capture set.
    \param[out] signalName returned value of the signal or signal group name that was registered with the specified capture set.
    \param[out] captureModeList
    \arg CAPTURE_ALL - capture all vectors within the start/end labels
    \arg CAPTURE_FAILS - only capture failing vectors within the start/end labels
    \return void
    \exception CSCErrorCaptureSetNotFound: If the capture set name is not found,
    an error exception is thrown with the message, "Capture set XYZ is not found".
    \par Example:
    \code
    std::vector<std::string> startLabelNameList2;
    std::vector<std::string> endLabelNameList2;
    std::vector<CSC::DMD::CSCCaptureMode> captureModeList;
    std::vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycleList;
    startLabelNameList2.push_back( "pat0:startLabel2" );
    startLabelNameList2.push_back( "pat0:startLabel3" );
    captureModeList.push_back(CAPTURE_FAILS);
    endLabelNameList2.push_back( "pat0:endLabel2" );
    endLabelNameList2.push_back( "pat0:endLabel3" );
    captureModeList.push_back(CAPTURE_FAILS);
    cscTester->DCM()->add("DCM_set_name2", startLabelNameList2, endLabelNameList2, "sigGrpB", captureModeList);
    ...
    std::vector<std::string> retStartLabel;
    std::vector<std::string> retEndLabel;
    std::string retSignalName;
    std::vector<CSC::DMD::CSCCaptureMode> retCaptureModeList;
    std::vector<CSC::DMD::CSCMatchCaptureMode> retCaptureMatchCycleList;
    cscTester->DCM()->get("DCM_set_name2", retStartLabel, retEndLabel, retSignalName, retCaptureModeList);
    \endcode
 */
 virtual void get(
      const std::string & captureSetName,
      std::vector<std::string> & startLabelNameList,
      std::vector<std::string> & endLabelNameList,
      std::string &signalName,
      std::vector<CSC::DMD::CSCCaptureMode> &captureModeList) = 0;

// The followings are new API for Deep Fail Capture support

    /**
       Registers a capture set name by storing the specified list of start and end label pairs and associating them
       with a signal or signal group.
       <br>This overloaded API is similar to other cscTester->DCM()->add(...) API's except that it also supports:
       <br>1. Deep fail capture by specifying the CAPTURE_FAILS capture mode,
       <br>2. Match loops by specifying how to capture the matchloop cycles.

       \par Synopsis: virtual void cscTester->DCM()->add(const std::string & captureSetName,</b>
       <b>const std::vector<std::string> & startLabelNameList, const std::vector<std::string> & endLabelNameList,</b>
       \n <b>const std::string & signalName, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList)</b>
       \n <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles)</b>

       \param[in] captureSetName Unique name of the capture set
       \param[in] startLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each start label for capture segment.
       The label name must exist in the associated STIL file
       or can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \param[in] endLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each end label for the capture segment.
       The label name must exist in the associated STIL file or
       can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \n Note 1: The size of the startLabelNameList and the endLabelNameList must be the same.
       \n Note 2: startLabelList[0] is paired with endLabelList[0] etc...
       \n Note 3: There can be no overlapping capture sets and there must be at least one
       vector that is not captured between the end of one capture set and the start of another.
       \n Note 4: Label names specified are resolved into addresses and remembered statically
       in the capture set. This means that if a label name were to be deleted or modified after
       the "add" API is called, the change would not be reflected in the captured data addresses.
       \param[in] signalName Signal name or signal group for which to store data.
       \param[in] captureModeList Capture mode of each capture segment. CAPTURE_ALL or CAPTURE_FAILS only
       \param[in] captureMatchCycles Value can be one of the followings:
       \arg NEVER_CAPTURE - match cycles will never be captured
       \arg ALWAYS_CAPTURE - match cycles will always be cpatured
       \arg CAPTURE_ONLY_MATCH_CYCLES - only match cycles will be captured

       \return void
    **/
    virtual void add(
                const std::string &captureSetName,
                const std::vector<std::string> &startLabelNameList,
                const std::vector<std::string> &endLabelNameList,
                const std::string &signalName,
                const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles) = 0;

    /**
       Returns the registered capture set values for the specified capture set name. Use this API to
       retrieve the values that were specified by the "add" API for the same capture set name.
       \par Synopsis: virtual void cscTester->DCM()->get( const std::string & captureSetName,
       <b>std::vector<std::string> &startLabelNameList, std::vector<std::string> &endLabelNameList,</b>
       \n <b>std::string & signalName, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList)</b>
       \n <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles)</b>
       \param[in] captureSetName Name of capture set
       \param[out] startLabelNameList a container for the returned vector of stored start labels for the capture set.
       \param[out] endLabelNameList a container for the returned vector of stored end labels for the capture set.
       \param[out] signalName returned value of the signal or signal group name that was registered with the specified capture set.
       \param[out] captureModeList Capture of each capture segment. CAPTURE_ALL or CAPTURE_FAILS only
       \param[out] captureMatchCycles NEVER_CAPTURE, ALWAYS_CAPTURE or CAPTURE_ONLY_MATCH_CYCLES
       \return void
       \exception CSCErrorCaptureSetNotFound: If the capture set name is not found,
       an error exception is thrown with the message, "Capture set XYZ is not found".
       \par Example:
       \code
       std::vector<std::string> startLabelNameList2;
       std::vector<std::string> endLabelNameList2;
       std::vector<CSC::DMD::CSCCaptureMode> captureModeList;
       std::vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycleList;
       startLabelNameList2.push_back( pat0:startLabel2 );
       startLabelNameList2.push_back( pat0:startLabel3 );
       endLabelNameList2.push_back( pat0:endLabel2 );
       endLabelNameList2.push_back( pat0:endLabel3 );
       captureModeList.push_back(CAPTURE_FAILS);
       captureModeList.push_back(CAPTURE_FAILS);
       captureMatchCycleList.push_back(false);
       captureMatchCycleList.push_back(false);
       cscTester->DCM()->add("DCM_set_name2", startLabelNameList2, endLabelNameList2, "sigGrpB", captureModeList, captureMatchCycleList);
       ...
       std::vector<std::string> retStartLabel;
       std::vector<std::string> retEndLabel;
       std::string retSignalName;
       std::vector<CSC::DMD::CSCCaptureMode> retCaptureModeList;
       std::vector<CSC::DMD::CSCMatchCaptureMode> retCaptureMatchCycleList;
       cscTester->DCM()->get("DCM_set_name2", retStartLabel, retEndLabel, retSignalName, retCaptureModeList, retCaptureMatchCycleList);
       \endcode
    */
    virtual void get(
         const std::string & captureSetName,
         std::vector<std::string> & startLabelNameList,
         std::vector<std::string> & endLabelNameList,
         std::string &signalName,
         std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
         std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles) = 0;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    // BitMap support
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////

    /**
       Registers a capture set name by storing the specified list of start and end label pairs and associating them
       with a signal or signal group.
       <br>This overloaded API is similar to other cscTester->DCM()->add(...) API's except that it also supports:
       <br>1. Deep fail capture by specifying the CAPTURE_FAILS capture mode,
       <br>2. Match loops by specifying how to capture the matchloop cycles,
       <br>3. Bitmap mode by specifying the capture mode attribute.
       \par Synopsis: virtual void cscTester->DCM()->add(const std::string & captureSetName,
       <b>const std::vector<std::string> & startLabelNameList, const std::vector<std::string> & endLabelNameList,</b>
       \n <b>const std::string signalName, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,</b>
       <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,</b>
       <b>const CSC::DMD::CSCDCMAttr captureAttribute )</b>
       \param[in] captureSetName Unique name of the capture set
       \param[in] startLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each start label for capture segment.
       The label name must exist in the associated STIL file
       or can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \param[in] endLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each end label for the capture segment.
       The label name must exist in the associated STIL file or
       can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \n Note 1: The size of the startLabelNameList and the endLabelNameList must be the same.
       \n Note 2: startLabelList[0] is paired with endLabelList[0] etc...
       \n Note 3: There can be no overlapping capture sets and there must be at least one
       vector that is not captured between the end of one capture set and the start of another.
       \n Note 4: Label names specified are resolved into addresses and remembered statically
       in the capture set. This means that if a label name were to be deleted or modified after
       the "add" API is called, the change would not be reflected in the captured data addresses.
       \param[in] signalName Signal name or signal group for which to store data.
       \param[in] captureModeList It can be CAPTURE_ALL or CAPTURE_FAILS only
       \param[in] captureMatchCycles It can be the followings:
       \arg NEVER_CAPTURE - match cycles will never be captured
       \arg ALWAYS_CAPTURE - match cycles will always be cpatured
       \arg CAPTURE_ONLY_MATCH_CYCLES - only match cycles will be captured
       \param[in] captureAttribute Specifies the capture mode applied when the capture set is enabled. Defaults to DCM_ATTR_NOCHANGE
       \arg DCM_ATTR_TAG_CYC - DCM captures pair of 'Vector tag' and 'Cycle offset'
       \arg DCM_ATTR_CYC - DCM captures absolute cycle count (one based count from the begining of patterh burst)
       \arg DCM_ATTR_APG - DCM captures context information generated by APG (usually Row/Column bits)
       \arg DCM_ATTR_NOCHANGE - (Default) Do not change the capture attribute when the capture set is enabled
       \return void
       \exception CSCErrorLabelNotFound:
       If any of the labels in the list is not defined, an error
       exception is thrown with message, "Label is not defined".
       \exception CSCErrorDCMSegmentOrder:
       Each label associates with a unique vector memory
       address. If the start label associated address is bigger than the
       end label, an error exception is thrown with the message, "Segment
       Start Label resolves to higher address than end label".
       \exception CSCErrorDCMOverlapSegFound:
       If overlapping segments are found, an error exception is
       thrown with the message, "Segment (start label A1, end label A2) and
       segment (start label B1, end label B2) overlap".
       \exception CSCErrorDCMNestedSegmentFound:
       If nested segments are found, an error exception is thrown
       with the message, "Segment (start label A1, end label A2) includes
       segment (start label B1, end label B2).
       \exception CSCErrorDCMDuplicateLabelFound:
       If a duplicate use of a start or end label is found, an error
       exception is thrown with the message, "Duplicate use of label A1 as start
       label (Segment 2 and 3)"
       \exception CSCErrorDCMCaptureSignalExceed:
       If the number of elemental signals exceeds 32 (the size of one
       data record - unsigned int), an error exception is thrown with
       the message, "Specified signal group count exceeds 32".
       \par Example:
       \code
       // Create the pattern label segments to store
       std::vector<std::string> startLabelNameList;
       std::vector<std::string> endLabelNameList;
       std::vector<CSC::DMD::CSCCaptureMode> captureModeList;
       std::vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycles;

       startLabelNameList.push_back( "pat1:startLabel0" );
       startLabelNameList.push_back( "pat1:startLabel1" );
       endLabelNameList.push_back( "pat1:endLabel0" );
       endLabelNameList.push_back( "pat1:endLabel1" );
       captureModeList.push_back( CAPTURE_ALL );
       captureModeList.push_back( CAPTURE_ALL );
       captureMatchCycles.push_back( NEVER_CAPTURE );
       captureMatchCycles.push_back( NEVER_CAPTURE );

       // Assume the following signal groups are defined in stil file
       // SigG1 = 'SigA + SigB';
       // SigG2 = 'SigC + SigD';
       // SigG3 = 'SigG1 + SigG2';

       // Add a set with all four signals
       cscTester->DCM()->add("DCMdata", startLabelLst, endLabelLst, "SigG3", captureModeList, captureMatchCycles, DCM_ATTR_TAG_CYC);
       cscTester->DCM()->enable("DCMdata");

       // Capture the DUT output
       cscExec->Test()->resetCumulativeResult(); // Clear the fail memory
       cscTester->Seq()->start("pat1");
       while (cscTester->Seq()->getRunStatus() == BUSY);
       unsigned int CaptureData[16];
       cscTester->DCM()->getCapturedDataBySite(0, "SigG3", 0, 16, CaptureData, DCM_HW);

       // Print the results
       cout << "DCM: getCapturedCycleCount = " << cscTester->DCM()->getCapturedCycleCount() << endl;
       for (i=0; i < 16; i++) {
            cout << "\tDCMdata: " << (CaptureData[i] & 0xf)  << endl;
       }
       \endcode
    **/
    virtual void add(
                const std::string &captureSetName,
                const std::vector<std::string> &startLabelNameList,
                const std::vector<std::string> &endLabelNameList,
                const std::string &signalName,
                const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
                const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,
                const CSC::DMD::CSCDCMAttr captureAttribute ) = 0;

    /**
       Returns the registered capture set values for the specified capture set name. Use this API to
       retrieve the values that were specified by the "add" API for the same capture set name.
       \par Synopsis: virtual void cscTester->DCM()->get( const std::string & captureSetName,
       <b>std::vector<std::string> &startLabelNameList, std::vector<std::string> &endLabelNameList,</b>
       <b>std::string & signalName)</b>
       <b>const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList)</b>
       <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles)</b>
       \param[in] captureSetName Name of capture set
       \param[out] startLabelNameList a container for the returned vector of stored start labels for the capture set.
       \param[out] endLabelNameList a container for the returned vector of stored end labels for the capture set.
       \param[out] signalName returned value of the signal or signal group name that was registered with the specified capture set.
       \param[out] captureModeList It can be CAPTURE_ALL or CAPTURE_FAILS only
       \param[out] captureMatchCycles It can be NEVER_CAPTURE, ALWAYS_CAPTURE or CAPTURE_ONLY_MATCH_CYCLES
       \param[out] captureAttribute Returns capture attribute associated to the capture set. On of the following: DCM_ATTR_TAG_CYC, DCM_ATTR_CYC or DCM_ATTR_APG
       \return void
       \exception CSCErrorCaptureSetNotFound: If the capture set name is not found,
       an error exception is thrown with the message, "Capture set XYZ is not found".
       \par Example:
       \code
       void showDCMCaptureSets( void )
       {
         cout << "Defined DCM capture sets" << endl;

   static char* capModeName[] = {
     "CAPTURE_ALL             ",
     "CAPTURE_FAILS           ",
     "CAPTURE_TAGGED          ",
     "CAPTURE_TAGGED_AND_FAILS",
     "", "", "", "", "", "", "", "", "", "", "", ""};

  static char* matchModeName[] = {
    "NEVER_CAPTURE            ",
    "AS_DEFINED_IN_ADD        ",
    "ALWAYS_CAPTURE           ",
    "CAPTURE_ONLY_MATCH_CYCLES",
    "", "", "", "", "", "", "", "", "", "", "", ""};

       static char* dcmAttrName[] = {
         "DCM_ATTR_TAG_CYC         ",
   "DCM_ATTR_CYC             ",
   "DCM_ATTR_APG             ",
   "", "", "", "", "", "", "", "", "", "", "", ""};

       std::vector<std::string> capSetNameList;
       std::vector<std::string>::const_iterator iter;

       cscTester->DCM()->getNames(capSetNameList);

       // Display Capture Sets
       for( iter = capSetNameList.begin(); iter != capSetNameList.end(); ++iter ){
         std::string capName = *iter;
   cout << "Capture Set: " << capName << endl;

   std::vector<std::string> retStartLabel;
   std::vector<std::string> retEndLabel;
   std::string retSignalName;
   std::vector<CSC::DMD::CSCCaptureMode> retCaptureModeList;
   std::vector<CSC::DMD::CSCMatchCaptureMode> retCaptureMatchCycles;
   CSC::DMD::CSCDCMAttr retCaptureAttr;

   cscTester->DCM()->get( capName, retStartLabel, retEndLabel, retSignalName,
                   retCaptureModeList, retCaptureMatchCycles, retCaptureAttr);

   // Display each capture segment
   std::vector<std::string>::const_iterator startIter;
   std::vector<std::string>::const_iterator endIter;
   std::vector<CSC::DMD::CSCCaptureMode>::const_iterator capModeIter;
   std::vector<CSC::DMD::CSCMatchCaptureMode>::const_iterator capMatchCycIter;
   cout << "  Signal Name: "  << retSignalName << endl;
   for (startIter = retStartLabel.begin(), endIter = retEndLabel.begin(),
       capModeIter = retCaptureModeList.begin(), capMatchCycIter = retCaptureMatchCycles.begin();
       startIter != retStartLabel.end(); ++startIter, ++endIter, ++capModeIter, ++capMatchCycIter ) {
     cout << "    Start Label: "  << *startIter ;
     cout << "\tEnd Label: "      << *endIter;
     cout << "\tCap Mode= "       << capModeName[*capModeIter];
     cout << "\tMatch Cycle= "    << matchModeName[*capMatchCycIter] << endl;
   }
   cout << "  Capture Attribute= " << dcmAttrName[retCaptureAttr] << endl << endl;
       }
     }

    \endcode
    */
    virtual void get(
         const std::string & captureSetName,
         std::vector<std::string> & startLabelNameList,
         std::vector<std::string> & endLabelNameList,
         std::string &signalName,
         std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
         std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,
         CSC::DMD::CSCDCMAttr& captureAttribute ) = 0;


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    //CR CSC00100740 - DCM Deserialization support
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////

    /**
       Registers a capture set name by storing the specified list of start and end label pairs and associating them
       with a signal or signal group.
       <br>This overloaded API is similar to other cscTester->DCM()->add(...) API's except that it also supports:
       <br>1. Deep fail capture by specifying the CAPTURE_FAILS capture mode,
       <br>2. Match loops by specifying how to capture the matchloop cycles,
       <br>3. Bitmap mode by specifying the capture mode attribute,
       <br>4. DCM deserialization mode by specifying the word size and selecting BigEndian or LittleEndian format.
       \par Synopsis: virtual void cscTester->DCM()->add(const std::string & captureSetName,
       <b>const std::vector<std::string> & startLabelNameList, const std::vector<std::string> & endLabelNameList,</b>
       \n <b>const std::string signalName, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,</b>
       \n <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles, const CSC::DMD::CSCDCMAttr captureAttribute,</b>
       \n <b>const unsigned int DESWordSize, const bool bigEndian, const std::string frameSignalName)</b>
       \param[in] captureSetName Unique name of the capture set
       \param[in] startLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each start label for capture segment.
       The label name must exist in the associated STIL file
       or can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \param[in] endLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each end label for the capture segment.
       The label name must exist in the associated STIL file or
       can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \n Note 1: The size of the startLabelNameList and the endLabelNameList must be the same.
       \n Note 2: startLabelList[0] is paired with endLabelList[0] etc...
       \n Note 3: There can be no overlapping capture sets and there must be at least one
       vector that is not captured between the end of one capture set and the start of another.
       \n Note 4: Label names specified are resolved into addresses and remembered statically
       in the capture set. This means that if a label name were to be deleted or modified after
       the "add" API is called, the change would not be reflected in the captured data addresses.
       \param[in] signalName Signal name or signal group for which to store data.
       \param[in] captureModeList It can be CAPTURE_ALL or CAPTURE_FAILS only
       \param[in] captureMatchCycles It can be the followings:
       \arg NEVER_CAPTURE - match cycles will never be captured
       \arg ALWAYS_CAPTURE - match cycles will always be cpatured
       \arg CAPTURE_ONLY_MATCH_CYCLES - only match cycles will be captured
       \param[in] captureAttribute Specifies the capture mode applied when the capture set is enabled. Defaults to DCM_ATTR_NOCHANGE
       \arg DCM_ATTR_TAG_CYC - DCM captures pair of 'Vector tag' and 'Cycle offset'
       \arg DCM_ATTR_CYC - DCM captures absolute cycle count (one based count from the begining of patterh burst)
       \arg DCM_ATTR_APG - DCM captures context information generated by APG (usually Row/Column bits)
       \arg DCM_ATTR_NOCHANGE - (Default) Do not change the capture attribute when the capture set is enabled
       \param [in] DESWordSize
       \n Note 1: If 0, no deserialization. (Same as it used to be)
       \n Note 2: Ranges from 8 to 32.
       \n Note 3: This number affects signal list restriction rule whether to allow spanning among VMC (!=0 case, des mode) or not to allow spanning (==0, non-des mode, current one)
       \param [in] bigEndian Only meaningful when DESWordSize !=0
       \arg true - data is stored in ‘BigEndian’
       \arg false - data is stored in ‘LittleEndian’
       \param [in] frameSignalName Not implemented
       \n Note: Must be set to "" (the empty string)
       \return void

       \exception CSCErrorLabelNotFound:
       If any of the labels in the list is not defined, an error
       exception is thrown with message, "Label is not defined".

       \exception CSCErrorDCMSegmentOrder:
       Each label associates with a unique vector memory
       address. If the start label associated address is bigger than the
       end label, an error exception is thrown with the message, "Segment
       Start Label resolves to higher address than end label".

       \exception CSCErrorDCMOverlapSegFound:
       If overlapping segments are found, an error exception is
       thrown with the message, "Segment (start label A1, end label A2) and
       segment (start label B1, end label B2) overlap".

       \exception CSCErrorDCMNestedSegmentFound:
       If nested segments are found, an error exception is thrown
       with the message, "Segment (start label A1, end label A2) includes
       segment (start label B1, end label B2).

       \exception CSCErrorDCMDuplicateLabelFound:
       If a duplicate use of a start or end label is found, an error
       exception is thrown with the message, "Duplicate use of label A1 as start
       label (Segment 2 and 3)"

       \exception CSCErrorDCMCaptureSignalExceed:
       If the number of elemental signals exceeds 32 (the size of one
       data record - unsigned int), an error exception is thrown with
     the message, "Specified signal group count exceeds 32".

     \exception CSCErrorDCMInvalidDESWordSize:
     if not zero or not in the range from 8 to 32, an error exception is thrown
     with the message, "Invalid deserialize word size (0, or 8-32)"

     \exception CSCErrorNotElementalSignal:
     if frame signal name is not an elemental signal, an error exception is thrown
     with the message " <frameSignalName> is a group, expected elemental signal"
     \n Note: frame signal name should be set to "" (the empty string)

     \exception CSCErrorDCMDESUnitExhausted:
     If the number of signalName combined from all elemental signal and all sites exceed the number of DES units, which is 4 DES for each VMC,
     then an error exception is thrown with the message "DES resource exhausted."

       \par Example:
       \code
       // Create the pattern label segments to store
       std::vector<std::string> startLabelNameList;
       std::vector<std::string> endLabelNameList;
       std::vector<CSC::DMD::CSCCaptureMode> captureModeList;
       std::vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycles;

       startLabelNameList.push_back( "pat1:startLabel0" );
       startLabelNameList.push_back( "pat1:startLabel1" );
       endLabelNameList.push_back( "pat1:endLabel0" );
       endLabelNameList.push_back( "pat1:endLabel1" );
       captureModeList.push_back( CAPTURE_ALL );
       captureModeList.push_back( CAPTURE_ALL );
       captureMatchCycles.push_back( NEVER_CAPTURE );
       captureMatchCycles.push_back( NEVER_CAPTURE );

       // Assume the following signal groups are defined in stil file
       // SigG1 = 'SigA + SigB';
       // SigG2 = 'SigC + SigD';
       // SigG3 = 'SigG1 + SigG2';

       // Add a set with all four signals
       cscTester->DCM()->add("DCMdata", startLabelLst, endLabelLst, "SigG3", captureModeList, captureMatchCycles, DCM_ATTR_TAG_CYC, 16, true, "");
       cscTester->DCM()->enable("DCMdata");

       // Capture the DUT output
       cscExec->Test()->resetCumulativeResult(); // Clear the fail memory
       cscTester->Seq()->start("pat1");
       while (cscTester->Seq()->getRunStatus() == BUSY);
       unsigned int CaptureData[16];

       // Now get the data for each signal in the signal list
       std::vector<std::string> nameList;
       cscTester->SignalMap()->Signal("SigG3")->getElementalMemberNames(nameList);
       std::vector<std::string>::const_iterator iter;

       for(iter = nameList.begin(); iter != nameList.end(); ++iter) {
           cscTester->DCM()->getCapturedDataBySite(*cscIter, *iter, 0, 1, CaptureData, DCM_HW);

	   // Print the results
	   printf("DCMdata: %s = 0x%x\n", (*iter).c_str(), CaptureData[0]);
       }
       \endcode
       Output:
       \n DCMdata: SigA = 0x1000
       \n DCMdata: SigB = 0x100
       \n DCMdata: SigC = 0x10
       \n DCMdata: SigD = 0x1
    **/

  virtual void add(const std::string &captureSetName,
          const std::vector<std::string> &startLabelNameList,
          const std::vector<std::string> &endLabelNameList,
          const std::string& signalName,
          const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
          const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,
          const CSC::DMD::CSCDCMAttr captureAttribute,
          const unsigned int DESWordSize,
          const bool bigEndian,
          const std::string& frameSignalName) = 0;

   /**
       Returns the registered capture set values for the specified capture set name. Use this API to
       retrieve the values that were specified by the "add" API for the same capture set name.
       \par Synopsis: virtual void cscTester->DCM()->get( const std::string & captureSetName,
       <b>std::vector<std::string> &startLabelNameList, std::vector<std::string> &endLabelNameList,</b>
       \n <b>std::string & signalName, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,</b>
       \n <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,</b>
       \n <b>const CSC::DMD::CSCDCMAttr captureAttribute, const unsigned int DESWordSize,</b>
       \n <b>const bool bigEndian, const std::string frameSignalName)</b>
       \param[in] captureSetName Name of capture set
       \param[out] startLabelNameList a container for the returned vector of stored start labels for the capture set.
       \param[out] endLabelNameList a container for the returned vector of stored end labels for the capture set.
       \param[out] signalName returned value of the signal or signal group name that was registered with the specified capture set.
       \param[out] captureModeList It can be CAPTURE_ALL or CAPTURE_FAILS only
       \param[out] captureMatchCycles It can be NEVER_CAPTURE, ALWAYS_CAPTURE or CAPTURE_ONLY_MATCH_CYCLES
       \param[out] captureAttribute Returns capture attribute associated to the capture set. On of the following: DCM_ATTR_TAG_CYC, DCM_ATTR_CYC or DCM_ATTR_APG
     \param[out] DESWordSize Deserialize Word Size
     \param[out] bigEndian bigEndian or littleEndian
       \param [out] frameSignalName Not implemented
       \n Note: Should be set to "" (the empty string)
       \return void
       \exception CSCErrorCaptureSetNotFound: If the capture set name is not found,
       an error exception is thrown with the message, "Capture set XYZ is not found".
       \par Example:
       \code
       void showDCMCaptureSets( void )
       {
      cout << "Defined DCM capture sets" << endl;

      static char* capModeName[] = {
        "CAPTURE_ALL             ",
        "CAPTURE_FAILS           ",
        "CAPTURE_TAGGED          ",
        "CAPTURE_TAGGED_AND_FAILS",
        "", "", "", "", "", "", "", "", "", "", "", ""};

      static char* matchModeName[] = {
        "NEVER_CAPTURE            ",
        "AS_DEFINED_IN_ADD        ",
        "ALWAYS_CAPTURE           ",
        "CAPTURE_ONLY_MATCH_CYCLES",
        "", "", "", "", "", "", "", "", "", "", "", ""};

      static char* dcmAttrName[] = {
        "DCM_ATTR_TAG_CYC         ",
        "DCM_ATTR_CYC             ",
        "DCM_ATTR_APG             ",
        "", "", "", "", "", "", "", "", "", "", "", ""};

      std::vector<std::string> capSetNameList;
      std::vector<std::string>::const_iterator iter;

      cscTester->DCM()->getNames(capSetNameList);

      // Display Capture Sets
      for( iter = capSetNameList.begin(); iter != capSetNameList.end(); ++iter ){
        std::string capName = *iter;
        cout << "Capture Set: " << capName << endl;

        std::vector<std::string> retStartLabel;
        std::vector<std::string> retEndLabel;
        std::string retSignalName;
        std::vector<CSC::DMD::CSCCaptureMode> retCaptureModeList;
        std::vector<CSC::DMD::CSCMatchCaptureMode> retCaptureMatchCycles;
        CSC::DMD::CSCDCMAttr retCaptureAttr;
        unsigned int DESWordSize;
        bool bigEndian;
        std::string retFrameSignalName;

        cscTester->DCM()->get( capName, retStartLabel, retEndLabel, retSignalName,
                   retCaptureModeList, retCaptureMatchCycles, retCaptureAttr, DESWordSize, bigEndian, retFrameSignalName);

        // Display each capture segment
        std::vector<std::string>::const_iterator startIter;
        std::vector<std::string>::const_iterator endIter;
        std::vector<CSC::DMD::CSCCaptureMode>::const_iterator capModeIter;
        std::vector<CSC::DMD::CSCMatchCaptureMode>::const_iterator capMatchCycIter;
        cout << "  Signal Name: "  << retSignalName << endl;
        for (startIter = retStartLabel.begin(), endIter = retEndLabel.begin(),
            capModeIter = retCaptureModeList.begin(), capMatchCycIter = retCaptureMatchCycles.begin();
            startIter != retStartLabel.end(); ++startIter, ++endIter, ++capModeIter, ++capMatchCycIter ) {
          cout << "    Start Label: "  << *startIter ;
          cout << "\tEnd Label: "      << *endIter;
          cout << "\tCap Mode= "       << capModeName[*capModeIter];
          cout << "\tMatch Cycle= "    << matchModeName[*capMatchCycIter] << endl;
        }
        cout << "  Capture Attribute= " << dcmAttrName[retCaptureAttr] << endl;
        cout << "  Deserialize word size = " << DESWordSize << endl;
        cout << "  Endian mode = " ;
        if(bigEndian)
          cout << "big-Endian" << endl;
        else
          cout << "little-Endian" << endl
      }
     }

    \endcode
    */
  virtual void get(const std::string &captureSetName,
          std::vector<std::string> &startLabelNameList,
          std::vector<std::string> &endLabelNameList,
          std::string &signalName,
          std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
          std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,
                                                                   CSC::DMD::CSCDCMAttr &captureAttribute,
          unsigned int& DESWordSize,
          bool& bigEndian,
          std::string & frameSignalName) = 0;

  /**
       Registers a capture set name by storing the specified list of start and end label pairs and associating them
       with a signal or signal group.
       <br>This overloaded API is similar to other cscTester->DCM()->add(...) API's except that it also supports:
       <br>1. Deep fail capture by specifying the CAPTURE_FAILS capture mode,
       <br>2. Match loops by specifying how to capture the matchloop cycles,
       <br>3. Bitmap mode by specifying the capture mode attribute,
       <br>4. DCM deserialization mode by specifying the word size and either BigEndian or LittleEndian format,
       <br>5. Specifying a vector of signal names or signal groups.

       \par Synopsis: virtual void cscTester->DCM()->add(const std::string & captureSetName,
       <b>const std::vector<std::string> & startLabelNameList, const std::vector<std::string> & endLabelNameList,</b>
       \n <b>const std::vector<std::string> & signalNameList, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,</b>
       \n <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles, const CSC::DMD::CSCDCMAttr captureAttribute,</b>
       \n <b>const unsigned int DESWordSize, const bool bigEndian, const std::string frameSignalName)</b>
       \param[in] captureSetName Unique name of the capture set
       \param[in] startLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each start label for capture segment.
       The label name must exist in the associated STIL file
       or can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \param[in] endLabelNameList A capture set may have multiple capture segments.
       This vector parameter contains the name of each end label for the capture segment.
       The label name must exist in the associated STIL file or
       can be created using: cscTester->PatternMemory()->setLabelAtAddress(addr);
       \n Note 1: The size of the startLabelNameList and the endLabelNameList must be the same.
       \n Note 2: startLabelList[0] is paired with endLabelList[0] etc...
       \n Note 3: There can be no overlapping capture sets and there must be at least one
       vector that is not captured between the end of one capture set and the start of another.
       \n Note 4: Label names specified are resolved into addresses and remembered statically
       in the capture set. This means that if a label name were to be deleted or modified after
       the "add" API is called, the change would not be reflected in the captured data addresses.

       \param[in] signalNameList a list of signals for which to store data.

       \param[in] captureModeList It can be CAPTURE_ALL or CAPTURE_FAILS only

       \param[in] captureMatchCycles It can be the followings:
       \arg NEVER_CAPTURE - match cycles will never be captured
       \arg ALWAYS_CAPTURE - match cycles will always be cpatured
       \arg CAPTURE_ONLY_MATCH_CYCLES - only match cycles will be captured

       \param[in] captureAttribute Specifies the capture mode applied when the capture set is enabled. Defaults to DCM_ATTR_NOCHANGE
       \arg DCM_ATTR_TAG_CYC - DCM captures pair of 'Vector tag' and 'Cycle offset'
       \arg DCM_ATTR_CYC - DCM captures absolute cycle count (one based count from the begining of patterh burst)
       \arg DCM_ATTR_APG - DCM captures context information generated by APG (usually Row/Column bits)
       \arg DCM_ATTR_NOCHANGE - (Default) Do not change the capture attribute when the capture set is enabled

     \param [in] DESWordSize
     \n Note 1: If 0, no deserialization. (Same as it used to be)
     \n Note 2: Ranges from 8 to 32.
     \n Note 3: This number affects signal list restriction rule whether to allow spanning among VMC (!=0 case, des mode) or not to allow spanning (==0, non-des mode, current one)

     \param [in] bigEndian: Only meaningful when DESWordSize !=0
     \arg true - data is stored in ‘BigEndian’
     \arg false - data is stored in ‘LittleEndian’
       \param [in] frameSignalName Not implemented
       \n Note: Must be set to "" (the empty string)
       \return void

       \exception CSCErrorLabelNotFound:
       If any of the labels in the list is not defined, an error
       exception is thrown with message, "Label is not defined".

       \exception CSCErrorDCMSegmentOrder:
       Each label associates with a unique vector memory
       address. If the start label associated address is bigger than the
       end label, an error exception is thrown with the message, "Segment
       Start Label resolves to higher address than end label".

       \exception CSCErrorDCMOverlapSegFound:
       If overlapping segments are found, an error exception is
       thrown with the message, "Segment (start label A1, end label A2) and
       segment (start label B1, end label B2) overlap".

       \exception CSCErrorDCMNestedSegmentFound:
       If nested segments are found, an error exception is thrown
       with the message, "Segment (start label A1, end label A2) includes
       segment (start label B1, end label B2).

       \exception CSCErrorDCMDuplicateLabelFound:
       If a duplicate use of a start or end label is found, an error
       exception is thrown with the message, "Duplicate use of label A1 as start
       label (Segment 2 and 3)"

       \exception CSCErrorDCMCaptureSignalExceed:
       If the number of elemental signals exceeds 32 (the size of one
       data record - unsigned int), an error exception is thrown with
     the message, "Specified signal group count exceeds 32".

     \exception CSCErrorDCMInvalidDESWordSize:
     if not zero or not in the range from 8 to 32, an error exception is thrown
     with the message, "Invalid deserialize word size (0, or 8-32)"

     \exception CSCErrorNotElementalSignal:
     if frame signal name is not an elemental signal, an error exception is thrown
     with the message " <frameSignalName> is a group, expected elemental signal"
     \n Note: frame signal name should be set to "" (the empty string)

     \exception CSCErrorDCMDESUnitExhausted:
     If the number of signalName combined from all elemental signal and all sites exceed the number of DES units, which is 4 DES for each VMC,
     then an error exception is thrown with the message "DES resource exhausted."

       \par Example:
       \code
       // Create the pattern label segments to store
       std::vector<std::string> startLabelNameList;
       std::vector<std::string> endLabelNameList;
     std::vector<std::string> signalNameList;
       std::vector<CSC::DMD::CSCCaptureMode> captureModeList;
       std::vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycles;

       startLabelNameList.push_back( "pat1:startLabel0" );
       startLabelNameList.push_back( "pat1:startLabel1" );
       endLabelNameList.push_back( "pat1:endLabel0" );
       endLabelNameList.push_back( "pat1:endLabel1" );
       captureModeList.push_back( CAPTURE_ALL );
       captureModeList.push_back( CAPTURE_ALL );
       captureMatchCycles.push_back( NEVER_CAPTURE );
       captureMatchCycles.push_back( NEVER_CAPTURE );
       signalNameList.push_back("SigA");
       signalNameList.push_back("SigD");

       // Add a set with all four signals
       cscTester->DCM()->add("DCMdata", startLabelLst, endLabelLst, signalNameList, captureModeList, captureMatchCycles, DCM_ATTR_TAG_CYC, 16, true, "");
       cscTester->DCM()->enable("DCMdata");

       // Capture the DUT output
       cscExec->Test()->resetCumulativeResult(); // Clear the fail memory
       cscTester->Seq()->start("pat1");
       while (cscTester->Seq()->getRunStatus() == BUSY);
       unsigned int CaptureData[16];

       // Now get the data for each signal in the signal list
       std::vector<std::string>::const_iterator iter;

       for(iter = signalNameList.begin(); iter != signalNameList.end(); ++iter) {
           cscTester->DCM()->getCapturedDataBySite(*cscIter, *iter, 0, 1, CaptureData, DCM_HW);

	   // Print the results
	   printf("DCMdata: %s = 0x%x\n", (*iter).c_str(), CaptureData[0]);
       }
       \endcode
       Output:
       \n DCMdata: SigA = 0x1000
       \n DCMdata: SigD = 0x1
    **/
  virtual void add(const std::string &captureSetName,
          const std::vector<std::string> &startLabelNameList,
          const std::vector<std::string> &endLabelNameList,
          const std::vector<std::string> &signalNameList,
          const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
          const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,
          const CSC::DMD::CSCDCMAttr captureAttribute,
          const unsigned int DESWordSize,
          const bool bigEndian,
              const std::string& frameSignalName) = 0;

    /**
       Returns the registered capture set values for the specified capture set name. Use this API to
       retrieve the values that were specified by the "add" API for the same capture set name.
       \par Synopsis: virtual void cscTester->DCM()->get( const std::string & captureSetName,
       <b>std::vector<std::string> &startLabelNameList, std::vector<std::string> &endLabelNameList,</b>
       \n <b>std::vector<std::string> &signalNameList, const std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,</b>
       \n <b>const std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,</b>
       \n <b>const CSC::DMD::CSCDCMAttr captureAttribute, const unsigned int DESWordSize,</b>
       \n <b>const bool bigEndian, const std::string frameSignalName)</b>
       \param[in] captureSetName Name of capture set
       \param[out] startLabelNameList a container for the returned vector of stored start labels for the capture set.
       \param[out] endLabelNameList a container for the returned vector of stored end labels for the capture set.
       \param[out] signalNameList returned value of the signal or signal group name that was registered with the specified capture set.
       \param[out] captureModeList It can be CAPTURE_ALL or CAPTURE_FAILS only
       \param[out] captureMatchCycles It can be NEVER_CAPTURE, ALWAYS_CAPTURE or CAPTURE_ONLY_MATCH_CYCLES
       \param[out] captureAttribute Returns capture attribute associated to the capture set. On of the following: DCM_ATTR_TAG_CYC, DCM_ATTR_CYC or DCM_ATTR_APG
     \param[out] DESWordSize: Deserialize Word Size
     \param[out] bigEndian bigEndian or littleEndian
       \param [out] frameSignalName Not implemented
       \n Note: Should be set to "" (the empty string)

       \return void
       \exception CSCErrorCaptureSetNotFound: If the capture set name is not found,
       an error exception is thrown with the message, "Capture set XYZ is not found".
       \par Example:
       \code
       void showDCMCaptureSets( void )
       {
      cout << "Defined DCM capture sets" << endl;

      static char* capModeName[] = {
        "CAPTURE_ALL             ",
        "CAPTURE_FAILS           ",
        "CAPTURE_TAGGED          ",
        "CAPTURE_TAGGED_AND_FAILS",
        "", "", "", "", "", "", "", "", "", "", "", ""};

      static char* matchModeName[] = {
        "NEVER_CAPTURE            ",
        "AS_DEFINED_IN_ADD        ",
        "ALWAYS_CAPTURE           ",
        "CAPTURE_ONLY_MATCH_CYCLES",
        "", "", "", "", "", "", "", "", "", "", "", ""};

      static char* dcmAttrName[] = {
        "DCM_ATTR_TAG_CYC         ",
        "DCM_ATTR_CYC             ",
        "DCM_ATTR_APG             ",
        "", "", "", "", "", "", "", "", "", "", "", ""};

      std::vector<std::string> capSetNameList;
      std::vector<std::string>::const_iterator iter;

      cscTester->DCM()->getNames(capSetNameList);

      // Display Capture Sets
      for( iter = capSetNameList.begin(); iter != capSetNameList.end(); ++iter ){
        std::string capName = *iter;
        cout << "Capture Set: " << capName << endl;

        std::vector<std::string> retStartLabel;
        std::vector<std::string> retEndLabel;
        std::vector<std::string> retSignalNameList;
        std::vector<CSC::DMD::CSCCaptureMode> retCaptureModeList;
        std::vector<CSC::DMD::CSCMatchCaptureMode> retCaptureMatchCycles;
        CSC::DMD::CSCDCMAttr retCaptureAttr;
        unsigned int DESWordSize;
        bool bigEndian;
        std::string retFrameSignalName;

        cscTester->DCM()->get( capName, retStartLabel, retEndLabel, retSignalNameList,
                   retCaptureModeList, retCaptureMatchCycles, retCaptureAttr, DESWordSize, big-Endian, retFrameSignalName);

        // Display each capture segment
        std::vector<std::string>::const_iterator startIter;
        std::vector<std::string>::const_iterator endIter;
        std::vector<std::string>::const_iterator sigNameListIter;
        std::vector<CSC::DMD::CSCCaptureMode>::const_iterator capModeIter;
        std::vector<CSC::DMD::CSCMatchCaptureMode>::const_iterator capMatchCycIter;
        cout << "Signal Name List: " << endl;
        for(sigNameListIter = retSignalNameList.begin(); sigNameListIter != retSignalNameList.end(); ++sigNameListIter)
          cout << " \t"  << *sigNameListIter << endl;
        for (startIter = retStartLabel.begin(), endIter = retEndLabel.begin(),
            capModeIter = retCaptureModeList.begin(), capMatchCycIter = retCaptureMatchCycles.begin();
            startIter != retStartLabel.end(); ++startIter, ++endIter, ++capModeIter, ++capMatchCycIter ) {
          cout << "    Start Label: "  << *startIter ;
          cout << "\tEnd Label: "      << *endIter;
          cout << "\tCap Mode= "       << capModeName[*capModeIter];
          cout << "\tMatch Cycle= "    << matchModeName[*capMatchCycIter] << endl;
        }
        cout << "  Capture Attribute= " << dcmAttrName[retCaptureAttr] << endl;
        cout << "  Deserialize word size = " << DESWordSize << endl;
        cout << "  Endian mode = " ;
        if(bigEndian)
          cout << "big-Endian" << endl;
        else
          cout << "little-Endian" << endl
      }
     }

    \endcode
    */
  virtual void get(const std::string &captureSetName,
          std::vector<std::string> &startLabelNameList,
          std::vector<std::string> &endLabelNameList,
          std::vector<std::string> &signalNameList,
          std::vector<CSC::DMD::CSCCaptureMode> &captureModeList,
          std::vector<CSC::DMD::CSCMatchCaptureMode> &captureMatchCycles,
                                                                  CSC::DMD::CSCDCMAttr &captureAttribute,
          unsigned int& DESWordSize,
          bool& bigEndian,
          std::string & frameSignalName) = 0;

    /**
     Removes specified capture set name from the list of DCM registerd capture sets.
     If the specified capture set name is enabled, it is first disabled and then removed from the list.
     \par Synopsis: virtual void cscTester->DCM()->release(std::string &captureSetName);
     \param[in] captureSetName Name of the capture set to remove.
     \return void
     \exception CSCErrorCaptureSetNotFound: If the specified capture set name is not registered
     an error exception is thrown with message, "Capture set XYZ is not found".
     \par Example:
     \code
     ...
     cscTester->DCM()->add("DCMset1", startLabelNameList, endLabelNameList, "sigGrpA");
     ...
     cscTester->DCM()->release("DCMset1");
     \endcode
    */
    virtual void release( const std::string &captureSetName )= 0;

    /**
     Enables the specified capture set name during subsequent pattern bursts.
     \n
     \n Note: Only one capture set can be enabled at a time.
     If enable is called specifying a different set name when another set name is already enabled,
     the previously enabled capture set is disabled and the new set name is enabled.
     \par Synopsis: virtual void cscTester->DCM()->enable( const std::string &captureSetName);
     \param[in] captureSetName Name of the capture set to enable.
     \return void
     \exception CSCErrorCaptureSetNoFound: If the specified capture set name is not found,
     an error exception is thrown with message, "Capture set XYZ is not found".
     \par Example:
     \code
     ...
     cscTester->DCM()->add("DCMset1", startLabelNameList, endLabelNameList, "sigGrpA");
     cscTester->DCM()->enable("DCMset1");
     ...
     \endcode
    */
    virtual void enable( const std::string &captureSetName ) = 0;

    /**
     Disables the currently enabled capture set.
     \n
     \n Note: If no capture set is enabled, this function does nothing.
     \par Synopsis: virtual void cscTester->DCM()->disable()
     \return void
     \par Example:
     \code
     ...
     cscTester->DCM()->add("DCMset1", startLabelNameList, endLabelNameList, "sigGrpA");
     cscTester->DCM()->enable("DCMset1");
     ...
     cscTester->DCM()->disable();
     \endcode
     */
    virtual void disable() =0;

    /**
     Returns the list of the currently registered capture set names.
     \par Synopsis: virtual void cscTester->DCM()->getNames(std::vector<std::string> & captureSetNameList);
     \return void
     \param[out] captureSetNameList List of the currently registered capture set names.
     \n Note: If no capture sets have been registered, the returned vector will be empty.
     \par Example:
     \code
     ...
     std::string setName1 = "DCM_set_name1";
     cscTester->DCM()->add(setName1, startLabelNameList, endLabelNameList, "sigGrpA");
     ...
     std::string setName2 = "DCM_set_name2";
     cscTester->DCM()->add(setName2, startLabelNameList2, endLabelNameList2, "sigGrpB");
     ...
     std::vector<std::string> capSetNameList;
     std::vector<std::string>::const_iterator iter;

     cscTester->DCM()->getNames(capSetNameList);

     // Display the names
     for( iter =  capSetNameList.begin(); iter != capSetNameList.end(); ++iter ){
      cout << *iter << endl;
     }
     \endcode

     Output:
     \n DCM_set_name1
     \n DCM_set_name2
     */
    virtual void getNames ( std::vector<std::string> &captureSetNameList )= 0;

    /**
     Returns the name of the currently enabled capture set.
     \n
     \n Note: If no capture set is enabled, an empty string is returned.
     \par Synopsis: virtual std::string cscTester->DCM()>getEnabledName()
     \return std::string
     \par Example:
     \code
     ...
     cscTester->DCM()->add("setName1", startLabelNameList, endLabelNameList, "sigGrpA");
     cscTester->DCM()->enable("setName1");
     cout << cscTester->DCM()->getEnabledName() << endl;
     ...
     \endcode
     Output:
     \n
     \n setName1
     */
    virtual std::string getEnabledName()= 0;

    /**
     Returns the name of capture set, which was enabled at the time of last pattern burst.
     \n
     \n Note: If no capture set was enabled at the time of last pattern burst, an empty string is returned.
     \par Synopsis: virtual std::string cscTester->DCM()->getLastBurstCaptureSetName()
     \return std::string
     \par Example:
     \code
     std::string lastCapSetName = cscTester->DCM()->getLastBurstCaptureSetName();
     \endcode
     */
    virtual std::string getLastBurstCaptureSetName() = 0;

    /**
     Returns the capture memory offset for the specified label name. This API is useful when there are multiple start and end labels in the
     capture set and the caller needs to extract the data from the captured memory for some combination of the start and end labels.
     \par Synopsis: virtual unsigned int cscTester->DCM()->getCaptureMemoryOffset(const std::string & captureSetName, const std::string & labelName )
     \param[in] captureSetName the capture set name
     \param[in] labelName the label name
     \return unsigned int - the location of the data corresponding the the specified label
     \exception CSCErrorCaptureSetNotFound: If the specified capture set name is not found, an error exception is thrown with
     error message, "Capture set XYZ is not found".
     \exception CSCErrorLabelNotFound: If the specified label name is not defined for the capture set an error exception is thrown
     with message, "Label patN:labelX is not defined".
     \par Example:
     \code
     // Assume 15 cycles between pat0:startLabel0 and pat0:endLabel0
     // Assume 8 cycles between pat0:startLabel1 and pat0:endLabel1
     // Assume 4 cycles between pat0:startLabel2 and pat0:endLabel2
     ...
     cscTester->DCM()->add("setName1", startLabelNameList, endLabelNameList, "sigGrpA");

     cscTester->DCM()->enable( setName1 );
     ...
     cscTester->DCM()->getCapturedDataBySite(0, "sigGrpA", 0, MAX_DATA_SIZE, CaptureData, DCM_HW);

     // Pring data from pat0:startLabel1 to pat0:endLabel2
     unsigned int startAddr = cscTester->DCM()->getCaptureMemoryOffset("setName1", "pat0:startLabel1");
     unsigned int endAddr = cscTester->DCM()->getCaptureMemoryOffset("setName1", "pat0:endLabel2");

     // Print the results
     cout << "\tDCMdata from pat0:startLabel1 to pat0:endLabel2 contains " <<
             (endAddr-startAddr) << << " elements" << endl;
     for (unsigned int i=0; i <= (endAddr-startAddr); i++) {
         cout << CaptureData[startAddr + i] & 0xf);
     }
     cout << endl;
     \endcode
     Output: DCMdata from pat0:startLabel1 to pat0:endLabel2 contains 12 elements
     \n 16 17 18 19 20 21 22 23 24 25 26 27

     virtual void getCaptureMemoryOffset(const std::string & captureSetName, const std::string &labelName )= 0;
    */

    /**
     Returns the number of samples captured by the last pattern burst. It is used for data cpature only.
     \par Synopsis: virtual unsigned int cscTester->DCM->getCapturedCycleCount();
     \return unsigned int: The number of samples captured.
     \par Example:
     \code
     unsigned int capSize = cscTester->DCM()->getCaptureCycleCount();
     \endcode
    */
    virtual unsigned int getCapturedCycleCount()= 0;

    /**
       Returns the captured data from the enabled capture set obtained from the last
       pattern burst for the specified signal or signal group. The captured data
       values are stored bitwise, signal to signal, where zeroes represent Passing signals and
       ones represent Failing signals. If a signal group is specified the returned data is
       ordered so the Most Significant Bit represents the first signal in the signal group and
       the Least Significant Bit represents the the last signal in the signal group.
       \n For Example, assume the following signal group is declared in the associated STIL file
       and sigA, sigB, sigC and sigD are elemental signals:
       \n SigGrpG =  sigD + sigC + sigB + sigA.
       \n cscTester->DCM->getCapturedDataBySite() API has been called, and the returned
       value for data[0] = B Hex = 1011 Binary;
       \n Therefore: SigD = 1; SigC = 0; SigB = 1; SigA = 1;
       \n
       \n Note: It is logical to program the compare data
       in the capture area with expect "L" values so that when a Low is detected it is translated
       into passing zero and when a Hi is detected it is translated into a failing one.
       \n
       \n Note: Use getCapturedAPGDataBySite if the <b>failed cycle count</b> is needed.
       \par Synopsis: virtual void cscTester->DCM()->getCapturedDataBySite(const unsigned int siteNum,
       <b>const std::string&  signalName, const unsigned int startAddress,</b>
       \n <b>const unsigned int size, unsigned int* data, CSC::DMD::CSCDCMMode dcmMode)</b>
       \return: void
       \param[in] siteNum site number
       \param[in] signalName signal or signal group name.
       \n Note: Signal groups are limited to no more than 32 signals.
       \param[in] startAddress Starting address of Data Capture Memory
       \param[in] size Size of Data Capture Memory to retrieve
       \param[out] data pre-allocated array of long's to hold the returned capture data
       \n Note: It is the caller's responsibility to allocate the memory properly.
       \param[in] dcmMode Enum:
       \arg DCM_HW - when all signals in the specified signal group are on the same Omni Memory Controller
       (either channels 0-47, or 48-95 on the same DPIN96) then using DCM_HW mode yeilds excellent performance.
       \arg DCM_SW - only use DCM_SW mode when the signals in the specified signal group cannot be on the
       same Omni Memory Controller. This mode is very slow compared to DCM_HW mode.
       \exception CSCErrorInvalidCaptureAddress: If the start address is less
       than 0 or greater than the highest data capture memory address, an error
       exception is thrown with message, "Invalid start capture data memory
       address".
       \exception CSCErrorOutOfRangeCaptureSize: If the acquired data size is
       bigger than Data Captured Memory, an error exception is thrown
       with message, "Acquired data size is out of Data Captured Memory".
       \exception CSCErrorOutOfRangeCaptureSite: If the site
       number is greater than the number of sites declared in the Signal Map file,
       sn exception is thrown with message, "Acquire data site is out of
       range".
       \par Example:
       \code
       STIL 1.0
       Signals {
         "SigA"  Output;
   "SigB"  Output;
   "SigC"  Output;
   "SigD"  Output;
   "Reset" Input;
   "Dir"   Input;
   "Clock" Input;
       }
       SignalGroups {
         SigIn = 'Reset + Dir + Clock';
   SigOut = 'SigD + SigC + SigB + SigA';
   All = 'SigIn + SigOut';
       }
       Pattern pat1 {
         W "wftStbPass";
   V { All = 000 XXXX; }
   V { All = 100 XXXX; }
       startLabel0: V { All = 011 LLLL; }
              V { All = 011 LLLL; }
              V { All = 011 LLLL; }
       endLabel0:   V { All = 011 LLLL; }
   V { All = 000 XXXX; }
   V { All = 000 XXXX; }
       startLabel1: V { All = 001 LLLL; }
              V { All = 001 LLLL; }
       endLabel1:   V { All = 001 LLLL; }
   V { All = 00 XXXX; }
       Stop;
       }

       // Create the pattern label segments to store
       std::vector<std::string> startLabelNameList;
       std::vector<std::string> endLabelNameList;
       startLabelNameList.push_back( "pat1:startLabel0" );
       startLabelNameList.push_back( "pat1:startLabel1" );
       endLabelNameList.push_back( "pat1:endLabel0" );
       endLabelNameList.push_back( "pat1:endLabel1" );

       // Add a set with all four signals
       cscTester->DCM()->add("DCMdata", startLabelLst, endLabelLst, "SigOut");
       cscTester->DCM()->enable("DCMdata");

       // Capture the DUT output
       cscExec->Test()->resetCumulativeResult();  // Clear the fail memory
       cscTester->Seq()->start("pat1");
       while (cscTester->Seq()->getRunStatus() == BUSY);
       unsigned int CaptureData[7];
       cscTester->DCM()->getCapturedDataBySite(0, "SigOut", 0, 7, CaptureData, DCM_HW);

       // Print the results
       cout << "DCM: getCapturedCycleCount = " << cscTester->DCM()->getCapturedCycleCount() << endl;
       cout << "\tDCMdata: ";
       for (i=0; i < 7; i++) {
            cout << (CaptureData[i] & 0xf)  << ", ";
       }
       cout << endl;
       \endcode
       Output:
       \n Assuming that the device was actually a counter:
       \n DCM: getCapturedCycleCount = 7
       \n DCMdata: 0, 1, 2, 3, 2, 1, 0
     */
    virtual void getCapturedDataBySite( const unsigned int siteNum,
          const std::string&  signalName,
          const unsigned int startAddress,
          const unsigned int size,
          unsigned int *data,
          CSC::DMD::CSCDCMMode dcmMode)= 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    /****************************
     Stores the captured data for the signal list from the enabled capture data set in a file with
     Vector Change Data (VCD) format. The cycle time is set to 1ns in the file regardless of the actual timing.
     \par Synopsis: virtual void cscTester->DCM()->dumpDataBySite(const unsigned int siteNum, const unsigned int startAddress,
     <b>const unsigned int size, std::string fileName);</b>
     \param[in] siteNum site number
     \param[in] startAddress Start address of the Data Capture Memory
     \param[in] size Size of Data that the user wants to write to the file
     \param[in] fileName File name of the VCD output file
     \return: void
     \par Example:
     \code
     ...
     cscTester->DCM()->add("setName1", startLabelNameList, endLabelNameList, "sigGrpA");
     cscTester->DCM()->enable("setName1");
     cscTester->Seq()->start(0);
     while (cscTester->Seq()->getRunStatus() == BUSY);

     // write data for site 0
     unsigned int capSize = cscTester->DCM()->getCaptureCycleCount();
     cscTester->DCM()->dumpDataBySite (0, 0, capSize, "dumpSite0.vcd");
     \endcode
    */
    virtual void dumpDataBySite( const unsigned int siteNum,
         const unsigned int startAddress,
         const unsigned int size,
         std::string fileName ) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */


// The followings are new API for Deep Fail Capture support

    /**
       Sets up the arming mode of the DCM. DCM data capturing can be 'always armed', 'disabled' or 'arm at the 
       certain vector memory address'. The default is 'always armed' which means arm at the first cylce of pattern.
       <br>The arm and trigger setup have to work accordingly.
       \par Synopsis: virtual void cscTester->DCM()->setArmControl(const CSC::DMD::CSCDCMArm armMode)
       \param[in] armMode DCM_ARM_ALWAYS, DCM_ARM_DISABLED, DCM_ARM_ADDR
       \return void
       \see setTrigControl()
    **/
    virtual void setArmControl(
                const CSC::DMD::CSCDCMArm armMode) = 0;

    /**
       Returns the currently selected arming mode in the DCM.
       \par Synopsis: virtual CSC::DMD::CSCDCMArm cscTester->DCM()->getArmControl()
       \return CSC::DMD::CSCDCMArm
       \see setArmControl()
    **/
    virtual CSC::DMD::CSCDCMArm getArmControl()  = 0;

    /**
       Sets up vector memory address where the DCM will be armed.
       \par Synopsis: virtual void cscTester->DCM()->setArmAddr(const unsigned long long vectorAddr)
       \param[in] vMemAddr the physical vector memory address
       \pre The arm mode needs to be set to DCM_ARM_ADDR to make this setup effective.
       \return void
       \see setArmControl()
    **/
    virtual void setArmAddr(
                const unsigned long long vMemAddr) = 0;

    /**
       Returns the arming vector memory address set by setArmAddr()
       \par Synopsis: virtual unsigned long long cscTester->DCM()->getArmAddr()
       \param[in] vMemAddr the physical vector memory address
       \return void
       \see setArmAddr()
    **/
    virtual void getArmAddr(unsigned long long &vMemAddr) = 0;


    /**
       Sets up vector memory address where the DCM will be armed. The location is specified using a label name defined in a pattern.
       \par Synopsis: virtual void cscTester->DCM()->setArmAddr(const std::string &labelName)
       \param[in] labelName the pattern label name
       \pre The arm mode needs to be set to DCM_ARM_ADDR to make this setup effective.
       \return void
       \see setArmControl()
    **/
    virtual void setArmAddr(
                const std::string &labelName) = 0;

    /**
       Returns the label name of the arming location set by setArmAddr()
       \par Synopsis: virtual std::string cscTester->DCM()->getArmAddr()
       \return std::string
       \see setArmAddr()
    **/
    virtual void getArmAddr(std::string &labelName) = 0;

    /**
       Sets the trigger mode of the DCM.
       \par Synopsis: virtual void cscTester->DCM()->setTrigControl(const CSC::DMD::CSCDCMTrig trigerMode)
       \param[in] triggerMode
       \arg DCM_TRIG_ALWAYS - (default) arm is not required, triggers at the first cycle
       \arg DCM_TRIG_DISABLE - no capturing
       \arg DCM_TRIG_IMMEDIATE - trigger on arm
       \arg DCM_TRIG_CYCLE - trigger on specified cycle after arming condition is met
       \return void
       \see setArmControl(), setArmAddr()
    **/
    virtual void setTrigControl(
                const CSC::DMD::CSCDCMTrig triggerMode) = 0;

    /**
       Returns the currenlty selected trigger mode of the DCM.
       \par Synopsis: virtual CSC::DMD::CSCDCMTrig cscTester->DCM()->getTrigControl()
       \return CSC::DMD::CSCDCMTrig
       \see setTrigControl()
    **/
    virtual CSC::DMD::CSCDCMTrig getTrigControl() = 0;

    /**
       Set the DCM to trigger after the specified number of cycle counts are executed.
       \par Synopsis: virtual void cscTester->DCM()->setTrigCycle(const unsigned int cycleOffset)
       \param[in] cycle after arming, start capturing after these number of cycles are executed
       \return void
       \see setTrigControl, setArmControl()
    **/
    virtual void setTrigCycle(
                const unsigned int cycle) = 0;

    /**
       Returns the number of cycles to execute before triggering
       \par Synopsis: virtual unsigned int cscTester->DCM()->setTrigCycle()
       \return unsigned int
       \see setTrigCycle()
    **/
    virtual unsigned int getTrigCycle() = 0;

    /**
       Resets the arm and trigger mode to their defaults (always arm and trigger on first cycle).
       \par Synopsis: virtual void cscTester->DCM()->resetArmTrig()
       \return void
       \see setArmControl(), setTrigControl()
    **/
    virtual void resetArmTrig() = 0;

    /**
       Set DCM to do DC/FC/Both.
       \par Synopsis: virtual void cscTester->DCM()->setDCMQualifyMode()
       \return void
       \see resetArmTrig()
    **/
    virtual void setDCMQualifyMode(const csc::UINT32 mode) = 0;

    /**
       Specifies the number of cycles to capture after triggering.
       \par Synopsis: virtual void cscTester->DCM()->setStopCounter(
       <b>const unsigned int counter)</b>
       \param[in] stopCounter Number of cycles to capture.
       \arg Min: 1
       \arg Max: DD1096-16 = 16M (default) 
       \arg Max: DD1096-32 = 32M (default)
       \pre Stop counter is enabled by calling cscTester->DCM()->enableStopCounter()
       \see enableStopCounter()
       \return void
    **/
    virtual void setStopCounter(
                const unsigned int stopCounter) = 0 ;

    /**
       Returns the number of cycles to capture after the trigger.
       \par Synopsis: virtual void cscTester->DCM()->setStopCounter(
       <b>const unsigned int counter)</b>
       \return unsigned int
       \see setStopCounter()
    **/
    virtual unsigned int getStopCounter() = 0;

    /**
       Enables the stop counter feature. Capture size will be limited by the number set by calling setStopCounter().
       \par Synopsis: virtual void cscTester->DCM()->enableStopCounter()
       \see setStopCounter()
       \return void
    **/
    virtual void enableStopCounter() = 0;

    /**
       Disable the stop counter feature. Capture size will be the system maximum limit (DD1096-16 = 16M,
       DD1096-32 = 32M).
       \par Synopsis: virtual void cscTester->DCM()->disableStopCounter()
       \see setStopCounter()
       \return void
    **/
    virtual void disableStopCounter() = 0;

    /**
       Returns the status of the stop counter. 
       \par Synopsis: virtual CSC::DMD::CSCEnableStatus cscTester->DCM()->getStopCounterStatus()
       \return CSC::DMD::CSCEnableStatus DISABLE or ENABLE
       \see enableStopCounter(), disableStopCounter()
    **/
    virtual CSC::DMD::CSCEnableStatus getStopCounterStatus() = 0;

    /**
       Selects what attribute to be stored in the DCM in addition to the per-channel data.
       <br>Besides the per-channel pass/fail and data info on each VMC, there are additional bits which can be used to stored.
       This function allows users to choose what additional data to store in the DCM in addition to the per-pin data.
       \par Synopsis: virtual void cscTester->DCM()->selectCaptureAttribute(const CSC::DMD::CSCDCMAttr attribute)
       \param[in] attribute of data context to be stored in the DCM
       \arg DCM_ATTR_TAG_CYC to store the vector tag and cycle offset
       \arg DCM_ATTR_CYC to store the absolute cycle count
       \arg DCM_ATTR_APG to store the APG context (Row/Column) information, which is specified by cscTester->APGCaptureConfig() API.
       \return void
    **/
    virtual void selectCaptureAttribute(
                const CSC::DMD::CSCDCMAttr attribute) = 0 ;

    /**
       Returns the attribute specified by selectCaptureAttribute().
       \par Synopsis: virtual CSC::DMD::CSCDCMAttr cscTester->DCM()->getCaptureAttribute(CSC::DMD::CSCDCMAttr &attribute)
       \return CSC::DMD::CSCDCMAttr Either DCM_ATTR_TAG_CYC or DCM_ATTR_CYC
       \see selectCaptureAttribute()
    **/
    virtual CSC::DMD::CSCDCMAttr getCaptureAttribute() = 0;

    /**
       Retrieves the per-signal DCM object for the specified signal name or signal group.
      \par Synopsis cscTester->DCM()->Signal(const std::string& name)
      \param[in] name specified signal name or signal group
      \return CSCDCMPerSignalInterface* - returns the pointer for the Per Signal DPS object.
      \par Example
      \code
      CSCDCMPerSignalInterface *dcmSig = cscTester->DCM()->Signal("sigA");
      cout << dcmSig->getCapturedCycleCount() << endl;

      //or it can be used in combination as follows:
      cscTester->DCM()->Signal("sigA")->getCapturedCycleCount();
     \endcode
    */
    virtual CSCDCMPerSignalInterface* Signal(
                const std::string &name) = 0;

    /**
     Enables the specified capture set name during subsequent pattern bursts.
     If enable is called specifying a different set name when another set name is already enabled,
     the previously enabled capture set is disabled and the new set name is enabled.
     This API is overloaded with cscTester->DCM()->enable(const std::string &captureSetName). If matchCaptureMode
     is not set, the default is never capturing match cycles.
     \par Synopsis: virtual void cscTester->DCM()->enable( const std::string &captureSetName,
     const CSC::DMD::CSCMatchCaptureMode matchCaptureMode);
     \param[in] captureSetName Name of the capture set to enable.
     \param[in] matchCaptureMode
     \arg NEVER_CAPTURE - it never captures match cycles regardless the settings in the cscTester->DCM()->add()
     \arg AS_DEFINED_IN_ADD - it follows whatever the settings in the cscTester->DCM()->add()
     \arg ALWAYS_CAPTURE - it always captures match cycles regardless the settings in the cscTester->DCM()->add()
     \arg CAPTURE_ONLY_MATCH_CYCLES - it only captures match cycles regardless the settings in the cscTester->DCM()->add()
     \return void
     \exception CSCErrorCaptureSetNoFound: If the specified capture set name is not found,
     an error exception is thrown with message, "Capture set XYZ is not found".
     \par Example:
     \code
     ...
     cscTester->DCM()->add("DCMset1", startLabelNameList, endLabelNameList, "sigGrpA");
     cscTester->DCM()->enable("DCMset1", ALWAYS_CAPTURE);
     ...
     \endcode
    */
    virtual void enable( const std::string &captureSetName, const CSC::DMD::CSCMatchCaptureMode matchCaptureMode ) = 0;

    /**
     This function controls how the fail capture mechanism works during match cycles. It is used when there is no
     capture set name created and the user wants to simply control how match cycles are captured.
     \par Synopsis: virtual void cscTester->DCM()->setMatchCaptureMode(const CSC::DMD::CSCMatchCaptureMode matchCaptureMode);
     \param[in] matchCaptureMode
     \arg NEVER_CAPTURE - it never captures match cycles regardless the settings in the cscTester->DCM()->add()
     \arg AS_DEFINED_IN_ADD - it follows whatever the settings in the cscTester->DCM()->add()
     \arg ALWAYS_CAPTURE - it always captures match cycles regardless the settings in the cscTester->DCM()->add()
     \arg CAPTURE_ONLY_MATCH_CYCLES - it only captures match cycles regardless the settings in the cscTester->DCM()->add()
     \return void
    */
    virtual void setMatchCaptureMode(const CSC::DMD::CSCMatchCaptureMode matchCaptureMode ) = 0;

    /**
       Returns the match capture mode which is set by setMatchCaptureMode()
       \par Synopsis: virtual CSC::DMD::CSCMatchCaptureMode cscTester->DCM()->getMatchCaptureMode()
       \return CSC::DMD::CSCMatchCaptureMode
       \see setMatchCaptureMode()
    **/
    virtual CSC::DMD::CSCMatchCaptureMode getMatchCaptureMode() = 0;


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    // BitMap support
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////

    /**
       Returns the fail record count of captured data from the last pattern burst for the specified site.
       A capture set with the DCM_ATTR_APG attribute must be enabled before the pattern burst and 
       the capture attribute has to be set to DCM_ATTR_APG by calling selectCaptureAttribute().
       If the capture attribute of the last burst is not DCM_ATTR_APG, zero will be returned.
       \n\n  Note: Due to hardware restrictions, the returned fail count may be more than the stored
       fail count. This can happen when one memory controller domain (ch0..47 and ch48..95) is assigned to more than
       one site, and each site has different fail values. The memory controller stores aggregated number of
       fails rather than storing site-unique fail count. This will result in some fail records retrieved via
       getCapturedAPGDataBySite() to contain some records that do not contain any fails.
       \par Synopsis: virtual unsigned int cscTester->DCM()->getCapturedAPGRecordCount( const unsigned int siteNum )
       \param[in] siteNum Specifies the site of interest. Zero based site number.
       \return Number of records count.
       \par Example:
       \code
       unsigned int capSize = cscTester->DCM()->getCapturedAPGRecordCount( siteNum );
       \endcode
       \see getCapturedAPGDataBySite()
    **/
    virtual unsigned int getCapturedAPGRecordCount( const unsigned int siteNum ) = 0;

    /**
       Retrieves APG fail data and associated row/column information from DCM memory.
       A capture set with DCM_ATTR_APG attribute must be enabled before the pattern burst and 
       the capture attribute must be set to DCM_ATTR_APG by calling selectCaptureAttribute().
       \par Synopsis: virtual unsigned int cscTester->DCM()->getCapturedAPGRecordCount(const unsigned int siteNum,
       <b>const unsigned int startRecordNumber, </b>
       \n <b>const unsigned int recordCountToRetrieve, CSCAPGFailRecord* failRecords )</b>
       \param[in] siteNum Specifies the site of interest. Zero based site number.
       \param[in] startRecordNumber Specifies record position to start retrieveing. Zero based number.
       \param[in] recordCountToRetrieve Specifies how many records to read back.
       \param[out] failRecords Pointer to allocated memory space to be filled in. Caller side has to maintain allocation of memory.
       \return void
       \par Example:
       \code
       void captureAPGData_simple( void )
       {
         cout << "Retrieve APG Data" << endl;
   unsigned int siteCount = cscTester->SignalMap()->getSiteCount();
   unsigned int siteNum;
   for (siteNum=0; siteNum<siteCount; siteNum++) {

   cout << "Site# = " << siteNum << " ------------------------------------------" << endl;
   unsigned int capSize = cscTester->DCM()->getCapturedAPGRecordCount( siteNum );
   CSC::DMD::CSCAPGFailRecord* capturedData = new CSC::DMD::CSCAPGFailRecord[capSize];

   cscTester->DCM()->getCapturedAPGDataBySite(siteNum, 0, capSize, capturedData);
   int i;
   for (i=0; i<capSize; i++) {
     cout << dec;
     cout << "Rec#[";
     cout.width(4);
     cout.fill(' ');
     cout << i;

     cout << hex;
     cout << "] FailRecord.data : 0x";
     cout.width(8);
     cout.fill('0');
     cout << capturedData[i].data;

     cout << "  .context.raw : 0x";
     cout.width(8);
     cout.fill('0');
     cout << capturedData[i].context.raw;

     cout << "  .context.column : 0x";
     cout.width(8);
     cout.fill('0');
     cout << capturedData[i].context.column;

     cout << "  .context.row : 0x";
     cout.width(8);
     cout.fill('0');
     cout << capturedData[i].context.row;

     cout << dec;
     cout << endl;
     }
     delete[] capturedData;
   }
       }
       \endcode
       \see getCapturedAPGRecordCount()
    **/
    virtual void getCapturedAPGDataBySite( const unsigned int siteNum,
             const unsigned int startRecordNumber,
             const unsigned int recordCountToRetrieve,
             CSC::DMD::CSCAPGFailRecord* failRecords ) = 0;

    /**
       Retrieves APG fail data and associated row/column information from DCM memory for selected signals.
       A capture set with DCM_ATTR_APG attribute must be enabled before the pattern burst and
       capture attribute has to be set to DCM_ATTR_APG by calling selectCaptureAttribute() function.
       \n The second parameter specifies which signal(s) to be retrieved. The members of the signal group must be
       a subset of that of the capture set used by the last pattern burst.
       \n
       \n Note: Due to hardware limitations, the retrieved records may contain pass since the record pointer
       advances *ANY* fail found on the single DCM, which may not be included for the specified signals
       in the specified site.
       \par Synopsis: virtual unsigned int cscTester->DCM()->getCapturedAPGRecordCount(const unsigned int siteNum,
       <b>const std::string&  signalName, const unsigned int startRecordNumber, </b>
       \n <b>const unsigned int recordCountToRetrieve, CSCAPGFailRecord* failRecords )</b>
       \param[in] siteNum Specifies the site of interest. Zero based site number.
       \param[in] signalName signal or signal group name. Must be subset of the enabled capture set.
       \param[in] startRecordNumber Specifies record position to start retrieveing. Zero based number.
       \param[in] recordCountToRetrieve Specifies how many records to read back.
       \param[out] failRecords Pointer to allocated memory space to be filled in. Caller side has to maintain allocation of memory.
       \return void
       \par Example:
       \code
       void captureAPGDataForEachSignal_simple( void )
       {
         cout << "Retrieve APG Data for each signal" << endl;

         // Find out signals that is specified in the last capture set
         std::string lastCapSetName = cscTester->DCM()->getLastBurstCaptureSetName();
         std::vector<std::string> startLabelNameList; // dummy
         std::vector<std::string> endLabelNameList;   // dummy
         std::string sigNames; // Signal names used for last burst
         cscTester->DCM()->get( lastCapSetName, startLabelNameList, endLabelNameList, sigNames );

         // Extract member of the signal
         std::vector<std::string> member;
         cscTester->SignalMap()->Signal(sigNames)->getElementalMemberNames( member );

         // Find out site count of the job
         unsigned int siteCount = cscTester->SignalMap()->getSiteCount();
         unsigned int siteNum;
         for (siteNum=0; siteNum<siteCount; siteNum++) {

           cout << "#R# Site# = " << siteNum << " ------------------------------------------" << endl;
           unsigned int capSize = cscTester->DCM()->getCapturedAPGRecordCount( siteNum );
           CSC::DMD::CSCAPGFailRecord* capturedData = new CSC::DMD::CSCAPGFailRecord[capSize];

           int i;
           for (i=0; i<member.size(); i++) {
             if (i>=32) {
               break; // No need to for more than 32 signals
             }
             // Pick a signal name
             std::string sigName = member[i];

             // Retrieve APG data of the picked signal ... This may contain pass data.
             cout << "#R# Collecting DCM APG data of signal name \"" << sigName << "\" (Site=" << siteNum << ")." << endl;
             cscTester->DCM()->getCapturedAPGDataBySite(siteNum, sigName, 0, capSize, capturedData);
             int i;
             for ( i=0; i<capSize; i++ ) {
               cout << dec;
               cout << "#R# Rec#[";
               cout.width(4);
               cout.fill(' ');
               cout << i;

               cout << hex;
               cout << "] FailRecord.data : 0x";
               cout.width(8);
               cout.fill('0');
               cout << capturedData[i].data;

               cout << "  .context.raw : 0x";
               cout.width(8);
               cout.fill('0');
               cout << capturedData[i].context.raw;

               cout << "  .context.column : 0x";
               cout.width(8);
               cout.fill('0');
               cout << capturedData[i].context.column;

               cout << "  .context.row : 0x";
               cout.width(8);
               cout.fill('0');
               cout << capturedData[i].context.row;

               cout << dec;
               cout << endl;
             }
           }
           delete[] capturedData;
         }
       }
       \endcode

       \see getCapturedAPGRecordCount()
    **/
    virtual void getCapturedAPGDataBySite( const unsigned int siteNum,
             const std::string&  signalName,
             const unsigned int startRecordNumber,
             const unsigned int recordCountToRetrieve,
             CSC::DMD::CSCAPGFailRecord* failRecords ) = 0;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    //CR CSC00100740 - DCM Deserialization support
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////

  /**
     Returns the DES record count and the residual count if last deserialization word was immature.
     \par Synopsis: virtual unsigned int cscTester->DCM()->getCapturedDESRecordCount(
     <b>const unsigned int siteNum,</b>
     <b>const std::string signalName</b>
     <b>unsigned int& residualCount)</b>
     \param[in] siteNum: site number
     \param[in] signalName: This signal name will be used to identify DES unit in conjunction with site number.
     \param[out] residualCount: if non-zero value is returned, last from of deserialization was immature

     \return unsigned int
     \exception CSCErrorSiteOutOfRangeException:
     if invalid site is passed, an error exception in thrown with the message
     "Site number %d is out of range. Valid range is from %d to %d"
     \exception CSCErrorDCMDESNotfound: If the DES unit is not found,
     an error exception is thrown with the message, "DES unit is not found".
     \par Example:
     \code
       // Create the pattern label segments to store
       std::vector<std::string> startLabelNameList;
       std::vector<std::string> endLabelNameList;
       std::string signalName;
       std::vector<CSC::DMD::CSCCaptureMode> captureModeList;
       std::vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycles;

       startLabelNameList.push_back( "pat1:startLabel0" );
       startLabelNameList.push_back( "pat1:startLabel1" );
       endLabelNameList.push_back( "pat1:endLabel0" );
       endLabelNameList.push_back( "pat1:endLabel1" );
       captureModeList.push_back( CAPTURE_ALL );
       captureModeList.push_back( CAPTURE_ALL );
       captureMatchCycles.push_back( NEVER_CAPTURE );
       captureMatchCycles.push_back( NEVER_CAPTURE );

       // Add a set with all four signals
       cscTester->DCM()->add("DCMdata", startLabelLst, endLabelLst, "SigA", captureModeList, captureMatchCycles, DCM_ATTR_TAG_CYC, 16, true, "");
       cscTester->DCM()->enable("DCMdata");

       // Capture the DUT output
       cscExec->Test()->resetCumulativeResult(); // Clear the fail memory
       cscTester->Seq()->start("pat1");
       while (cscTester->Seq()->getRunStatus() == BUSY);
       unsigned int CapturedDESRecordCount;
     unsigned int residualCount;
       CapturedDESRecordCount = cscTester->DCM()->getCapturedDESRecordCount(0, "SigA", residualCount);

       // Print the results
       cout << " Deserialize Record Count = " << CapturedDESRecordCount << endl;
     cout << " Residual Count =  " << residualCount << endl;
     \endcode
    */
  virtual unsigned int getCapturedDESRecordCount(const unsigned int siteNum,
                            const std::string& signalName,
                            unsigned int& residualCount) = 0;

};

#endif  //  ___CSCDCMINTERFACE_H_
