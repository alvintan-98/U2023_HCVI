#ifndef __ChannelData_h_
#define __ChannelData_h_

#include "PatternDll.h"
#include "Dlink.h"
#include "SourceFile.h"
#include "MsgList.h"
#include "msd/Core/Include/ClassUtilsDLL.h"
#include "msd/Core/Include/Version.h"
#include "msd/Core/Include/port.h"
#include "DDTypes.h"

#include <iostream>
#include <fstream>

// To add a channel data state;
// 1: create enum before CV_BADCHANNEL in ChannelValue;
//    - do not change the order of the enum list!! 
//      or you will break existing compiled data files
// 2: update CV_LAST by setting CV_LAST to your new enum name;
// 3: add an ascii comparision string for parsing to;
//    channelDriveState in ChannelData.cpp;
//    - make sure to add it in the same order as ChannelValue enum list

typedef enum
{
    CV_0 = 0x0, CV_DRV_LOW = CV_0,
    CV_1 = 0x1, CV_DRV_HIGH = CV_1,
    CV_L = 0x2, CV_CMP_LOW = CV_L,
    CV_H = 0x3, CV_CMP_HIGH = CV_H,
    CV_W = 0x4, CV_DRV_REGSEND = CV_W,
    CV_V = 0x5, CV_CMP_VALID = CV_V,
    CV_M = 0x6, CV_CMP_MASK = CV_M,
    CV_T = 0x7, CV_CMP_MID = CV_T,
    CV_S = 0x8, CV_DSPSEND_NOINC = CV_S,
    CV_REP = 0x9, 
    CV_SEND = 0xA, CV_DSPSEND_INC = CV_SEND,
    CV_RECORD = 0xB, CV_DSPCOMP_INC = CV_RECORD,
    CV_I = 0xC, CV_DRV_REGSEND_INV = CV_I,
    CV_R = 0xD, CV_CMP_REGSEND = CV_R,
    CV_C = 0xE, CV_CMP_REGSEND_INV = CV_C,
    CV_DSPCOMP_NOINC = 0xF, 
	// can not expand meaningful ChannelValue beyond 0xf (4 bits) without
	// seriously disrupting the binary storage format

	CV_BADCHANNEL // leave last, should be used for errors only
} ChannelValue;

#define CV_LAST CV_DSPCOMP_NOINC

typedef struct
{
    const char    *channelString;
    unsigned int  ddType;
} ChannelValueList;

typedef enum
{
    CHANNELSTATE_DRIVE = 0,
    CHANNELSTATE_COMPARE
} ChannelDriveState;


class PatternExport ChannelData : public Dlink
{
public:

    // copy;
    ChannelData(const ChannelData  &channelData);

    // create;

    // data must point to buffer numPins in size (long form);
    // caution object keeps data in compressed unsigned char (2 ChannelValues/byte) format;
    // a ChannelValue[] is not the same size! - make sure to apss the rigt format
    ChannelData(const ChannelValue  *data,
		unsigned int        numPins);

    ChannelData(const unsigned char *data,
		unsigned int        numPins);

    // create state for all pins as the same state (short form);
    ChannelData(ChannelValue         data,
		unsigned int        numPins);

    // create drive (0) or compare (1) based on numeric value;
    ChannelData(unsigned int        n,
		ChannelDriveState    driveCompare,
		unsigned int        numPins);

    // parse;
    ChannelData(char               **line,
		MsgList             *ml,
		const ChannelData   *previousChannelData,
		const SourceFile    *sf = (const SourceFile *)0,
		const SourceLine    *sl = (const SourceLine *)0,
		unsigned int         scanOnly = 0);

    // parse;
    ChannelData(char               **line,
		MsgList             *ml,
		const unsigned char *previousChannelValues,
		unsigned int        numPins,
		const SourceFile    *sf = (const SourceFile *)0,
		const SourceLine    *sl = (const SourceLine *)0,
		unsigned int         scanOnly = 0);

    // load from binary file;
    ChannelData(istream             *in,
		MsgList             *ml,
		unsigned int        numPins = 0);

    // delete;
    ~ChannelData();

    // member access;
    // return 0xFF is index > numPins
    ChannelValue         GetAtChannelValue(unsigned int index)   const;
    unsigned int        NumPins          (void)                  const;
    const unsigned char *GetChannelData   (void)                  const;

    // higher speed special data parser;
    // memory allocated elsewhere;
    static void Parse(unsigned char       *data,
		      unsigned int        dataByteOffset,
		      unsigned int        dataOdd,
		      char               **line,
		      MsgList             *ml,
		      unsigned int        numPins,
		      const SourceFile    *sf = (const SourceFile *)0,
		      const SourceLine    *sl = (const SourceLine *)0,
		      unsigned int         scanOnly  = 0,
		      bool                 noDefault = 0);

    bool                 SameChannelData  (const ChannelData &cd) const;

    bool                 operator==       (const ChannelData &cd) const;
    bool                 operator!=       (const ChannelData &cd) const;

    static const ChannelValueList * GetChannelValueList(void);
	 static bool IsDSPSendValue(ChannelValue cv);
	static bool IsRegSendValue(ChannelValue cv);
	static bool IsChannelData(const char* line);
protected:
	
    const ChannelData   &operator=(const ChannelData &channelData);

private:

    void Init() { m_data    = (unsigned char *)0;
    m_numPins = 0;
    }

    unsigned char       *m_data;
    unsigned int        m_numPins;
};

inline bool ChannelData::IsDSPSendValue(ChannelValue cv)
{
    return (DDType::GetDDType() == LTXFX_DD1) &&
		((CV_S == cv) || (CV_SEND == cv) || (CV_DSPCOMP_INC == cv) || (CV_DSPCOMP_NOINC == cv));
}

inline bool ChannelData::IsRegSendValue(ChannelValue cv)
{
    return ((DDType::GetDDType() == LTXFX_DD1) && 
            ((CV_W == cv) || (CV_I == cv) || (CV_R == cv) || (CV_C == cv))) ||
           ((DDType::GetDDType() == STEPTECH_DD1) && (CV_W == cv));
}

#endif


/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */

