#ifndef WAVEFORMTABLE_HXX
#define WAVEFORMTABLE_HXX

/* ***************************************************************************** 
**                                                                               **
**  Confidential and Proprietary.  Copyright (C) 1993 by LTX, San Jose, CA.      **
**  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                  **
**                                                                               **
**  LTX reserves all rights, title and interest with respect to copying,         **
**  modification or the distribution of such software programs and associated    **
**  documentation.                                                               **
**                                                                               **
   *****************************************************************************
**                                                                               **
**  Module: WaveformTable.hxx                                                    ** 
**                                                                               **
**  Created:  Mark Deome - 5-20-93                                               **
**                                                                               **
**  Purpose:                                                                     ** 
**                                                                               **
**  History:  Rev   Date     Intls  Comments                                     **
**            ---   ------   -----  -------------------------------------------- **
**            1.0                                                                ** 
**                                                                               **
   ***************************************************************************** */

#include <WaveformArray.hxx>
#include <WFDescription.hxx>
#include <EV_Attr.hxx>
#include <Spec.hxx>
#include <WFTid.hxx>
#include <PWTBase.hxx>
#include <PrimitiveArrays.hxx>
#include <DPRO_DownloadName.hxx>

#include <array_typedefs.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

typedef unsigned16 EVW_WFCTagHandle;			/* Waveform Cell Tag handle */

enum EVW_WFCellSection {
    EVW_DriveFormat,
    EVW_DriveTiming,
    EVW_DriveControl,
    EVW_CompareFormat,
    EVW_CompareTiming,
    EVW_CompareControl,
    EVW_Constraints,
    EVW_ExpectFormat,
    EVW_ExpectTiming,
    EVW_DataSource,
    EVW_CalInfo,
    EVW_DSPEvent, //added for DSP event(end capture) Yufeng Xiong
    EVW_LastSection
};
const char *EVW_WFCellSectionToName (EVW_WFCellSection);

enum EVW_SectionStatus { 
    EVW_NotDefined = 0, 
    EVW_Defined = 0x1, 
    EVW_Dirty = 0x2,				/* needs some type of servicing */ 
    EVW_TesterSpecific = 0x4, 			/* is programmed in TS format */
    EVW_Inherited = 0x8, 			/* is owned by someone else */
    EVW_ViewTesterSpecific = 0x10,		/* is it viewed in TS format */
    EVW_AttrView = 0x60,			/* selected attribute to view */
    EVW_ReadOnly = 0x80				/* Is the edge writeable by the user */
};
const char *EVW_SectionStatusToName (EVW_SectionStatus);

enum EVW_WFSectionType {
    EVW_DriveSection,
    EVW_CompareSection,
    EVW_ConstraintSection,
    EVW_ExpectSection,
    EVW_DataSection,
    EVW_CalSection,
    EVW_DSPEventSection, //added for DSP event
    EVW_LastSectionType
};
const char *EVW_WFSectionTypeToName (EVW_WFSectionType);

enum EVW_LSControl {
    EVW_UnknownLSControl = -1,	/* must be -1 to be handled properly by the tool*/
    EVW_LSOff = 0,
    EVW_LSOn,
    EVW_LSSyncGated,
    EVW_LSSyncFreeRun,
    EVW_LSSyncContinuous,
    EVW_LSAnalogClock
};

const char *EVW_LSControlToName (EVW_LSControl);

enum EVW_MuxControl {
    EVW_UnknownMux = -1,	/* must be -1 to be handled properly by the tool*/
    EVW_NonMuxed = 0,
    EVW_Muxed
};

const char *EVW_MuxControlToName (EVW_MuxControl);

enum EVW_LoadControl {
    EVW_UnknownLoadUse = -1,	/* must be -1 to be handled properly by the tool*/
    EVW_TimedLoading = 0,
    EVW_LoadAlwaysOn,
    EVW_LoadAlwaysOff,
    EVW_LoadPullUp,
    EVW_LoadPullDown,
    EVW_Vterm
};

const char *EVW_LoadControlToName (EVW_LoadControl);

enum EVW_HiperMode {
    EVW_UnknownHiperMode = -1,	/* must be -1 to be handled properly by the tool*/
    EVW_SingleEnded = 0,
    EVW_DriveDiff,
    EVW_LoVoltage,
    EVW_DriveLVDiff
};
const char *EVW_HiperModeToName (EVW_HiperMode);

/* ***************************************************************************** */
/* ***************************************************************************** */
class EVO_WFTable : public EV_PWTBase
{
    public:
	EVO_WFTable ();
	EVO_WFTable (const char *name);
	EVO_WFTable (const EVO_WFTable &);
	EVO_WFTable (const char *PatGroupName, const char *WFTRef);
	~EVO_WFTable ();

    private:
        
};



#endif					/* #ifndef WAVEFORMTABLE_HXX */
