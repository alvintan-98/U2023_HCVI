/*************************************************************************
 *
 *
 *                        NI-IMAQ Header File
 *
 *      Copyright (C) 1996 - 1999, National Instruments Corporation
 *                      http://www.natinst.com/
 *
 *
 *    $Id: //Vision/ni-imaq/Software/Code/Header_Files/niimaq.h#119 $
 *
 *
 *************************************************************************/


#ifdef _MSC_VER
   #if _MSC_VER >= 1000
      #pragma once
   #endif // _MSC_VER >= 1000
#endif


#ifndef __NIIMAQ_HEADER__
#define __NIIMAQ_HEADER__


#if (defined(__cplusplus) || defined(__cplusplus__))
extern "C" {
#endif


#ifdef _CVI_
#pragma  EnableLibraryRuntimeChecking
#endif


//
//    Include the standard typedef information.
//
#include "nitypes.h"



//
//    IMAQ specific typedefs.
//
typedef  uInt32   INTERFACE_ID;
typedef  uInt32   SESSION_ID;
typedef  uInt32   EVENT_ID;
typedef  uInt32   PULSE_ID;
typedef  uInt32   BUFLIST_ID;
typedef  Int32    IMG_ERR;
typedef  uInt16   IMG_SYNC;
typedef  uInt32   (NI_FUNCC *CALL_BACK_PTR)(SESSION_ID sid,IMG_ERR err,uInt32 signal,void* userdata);



#define  INTERFACE_NAME_SIZE              64

#define  _IMG_ERR                         (0x80000000)
#define  _IMG_BASE                        (0x3FF60000)


/* Attributes Section */
/* Attributes specific to an interface */

#define  IMG_ATTR_INTERFACE_TYPE          (_IMG_BASE + 0x0001) // id of board - see constants below
#define  IMG_ATTR_PIXDEPTH                (_IMG_BASE + 0x0002) // pixel depth in bits
#define  IMG_ATTR_COLOR                   (_IMG_BASE + 0x0003) // true = supports color
#define  IMG_ATTR_HASRAM                  (_IMG_BASE + 0x0004) // true = has on-board SRAM
#define  IMG_ATTR_RAMSIZE                 (_IMG_BASE + 0x0005) // SRAM size
#define  IMG_ATTR_FRAME_FIELD             (_IMG_BASE + 0x0007) // supports frame and field
#define  IMG_ATTR_HORZ_RESOLUTION         (_IMG_BASE + 0x0009)
#define  IMG_ATTR_VERT_RESOLUTION         (_IMG_BASE + 0x000A)
#define  IMG_ATTR_LUT                     (_IMG_BASE + 0x000B)
#define  IMG_ATTR_LINESCAN                (_IMG_BASE + 0x000C)
#define  IMG_ATTR_DATALINES               (_IMG_BASE + 0x0011) // pass in uInt32 array of size up to
                                                               // 16 elements to swap incoming data
                                                               // lines (0,1,2...15) - must be 16 x uInt32 array
#define  IMG_ATTR_NUM_EXT_LINES           (_IMG_BASE + 0x0012)
#define  IMG_ATTR_NUM_RTSI_LINES          (_IMG_BASE + 0x0013)
#define  IMG_ATTR_NUM_RTSI_IN_USE         (_IMG_BASE + 0x0014)


/* Attributes specific to a session */

#define  IMG_ATTR_CHANNEL                 (_IMG_BASE + 0x0006)
#define  IMG_ATTR_GAIN                    (_IMG_BASE + 0x000D)
#define  IMG_ATTR_CHROMA_FILTER           (_IMG_BASE + 0x000E)
#define  IMG_ATTR_WHITE_REF               (_IMG_BASE + 0x000F)
#define  IMG_ATTR_BLACK_REF               (_IMG_BASE + 0x0010)
#define  IMG_ATTR_MEM_LOCKED              (_IMG_BASE + 0x0065)
#define  IMG_ATTR_BITSPERPIXEL            (_IMG_BASE + 0x0066)
#define  IMG_ATTR_BYTESPERPIXEL           (_IMG_BASE + 0x0067)
#define  IMG_ATTR_ACQWINDOW_LEFT          (_IMG_BASE + 0x0068)
#define  IMG_ATTR_ACQWINDOW_TOP           (_IMG_BASE + 0x0069)
#define  IMG_ATTR_ACQWINDOW_WIDTH         (_IMG_BASE + 0x006A)
#define  IMG_ATTR_ACQWINDOW_HEIGHT        (_IMG_BASE + 0x006B)
#define  IMG_ATTR_ROI_LEFT                (_IMG_BASE + 0x006C)
#define  IMG_ATTR_ROI_TOP                 (_IMG_BASE + 0x006D)
#define  IMG_ATTR_ROI_WIDTH               (_IMG_BASE + 0x006E)
#define  IMG_ATTR_ROI_HEIGHT              (_IMG_BASE + 0x006F)
#define  IMG_ATTR_LINE_COUNT              (_IMG_BASE + 0x0070)
#define  IMG_ATTR_FREE_BUFFERS            (_IMG_BASE + 0x0071)
#define  IMG_ATTR_HSCALE                  (_IMG_BASE + 0x0072)
#define  IMG_ATTR_VSCALE                  (_IMG_BASE + 0x0073)
#define  IMG_ATTR_ACQ_IN_PROGRESS         (_IMG_BASE + 0x0074)
#define  IMG_ATTR_START_FIELD             (_IMG_BASE + 0x0075)
#define  IMG_ATTR_FRAME_COUNT             (_IMG_BASE + 0x0076)
#define  IMG_ATTR_LAST_VALID_BUFFER       (_IMG_BASE + 0x0077)
#define  IMG_ATTR_ROWBYTES                (_IMG_BASE + 0x0078)
#define  IMG_ATTR_CALLBACK                (_IMG_BASE + 0x007B)
#define  IMG_ATTR_CURRENT_BUFLIST         (_IMG_BASE + 0x007C)
#define  IMG_ATTR_FRAMEWAIT_MSEC          (_IMG_BASE + 0x007D)
#define  IMG_ATTR_TRIGGER_MODE            (_IMG_BASE + 0x007E)
#define  IMG_ATTR_INVERT                  (_IMG_BASE + 0x0082)
#define  IMG_ATTR_XOFF_BUFFER             (_IMG_BASE + 0x0083)
#define  IMG_ATTR_YOFF_BUFFER             (_IMG_BASE + 0x0084)
#define  IMG_ATTR_NUM_BUFFERS             (_IMG_BASE + 0x0085)
#define  IMG_ATTR_LOST_FRAMES             (_IMG_BASE + 0x0088)
#define  IMG_ATTR_COLOR_WHITE_REF         (_IMG_BASE + 0x008F) // Color white reference
#define  IMG_ATTR_COLOR_BLACK_REF         (_IMG_BASE + 0x0090) // Color black reference
#define  IMG_ATTR_COLOR_CLAMP_START       (_IMG_BASE + 0x0091) // Color clamp start
#define  IMG_ATTR_COLOR_CLAMP_STOP        (_IMG_BASE + 0x0092) // Color clamp stop
#define  IMG_ATTR_COLOR_ZERO_START        (_IMG_BASE + 0x0093) // Color zero start
#define  IMG_ATTR_COLOR_ZERO_STOP         (_IMG_BASE + 0x0094) // Color zero stop
#define  IMG_ATTR_COLOR_AVG_COUNT         (_IMG_BASE + 0x0095) // Color averaging count
#define  IMG_ATTR_COLOR_SW_CHROMA_FILTER  (_IMG_BASE + 0x0096) // Color SW chroma filter
#define  IMG_ATTR_COLOR_NTSC_SETUP_ENABLE (_IMG_BASE + 0x0097) // Color NTSC Setup enable
#define  IMG_ATTR_COLOR_NTSC_SETUP_VALUE  (_IMG_BASE + 0x0098) // Color NTSC Setup value
#define  IMG_ATTR_COLOR_BRIGHTNESS        (_IMG_BASE + 0x0099) // Color brightness
#define  IMG_ATTR_COLOR_CONTRAST          (_IMG_BASE + 0x009A) // Color contrast
#define  IMG_ATTR_COLOR_SATURATION        (_IMG_BASE + 0x009B) // Color saturation
#define  IMG_ATTR_COLOR_TINT              (_IMG_BASE + 0x009C) // Color tint (chroma phase)
#define  IMG_ATTR_COLOR_SW_POST_GAIN      (_IMG_BASE + 0x009D) // Color SW post-gain
#define  IMG_ATTR_COLOR_BURST_START       (_IMG_BASE + 0x009E) // Color burst start
#define  IMG_ATTR_COLOR_BURST_STOP        (_IMG_BASE + 0x009F) // Color burst stop
#define  IMG_ATTR_COLOR_BLANK_START       (_IMG_BASE + 0x00A0) // Color blank start
#define  IMG_ATTR_COLOR_BLANK_STOP        (_IMG_BASE + 0x00A1) // Color blank stop
#define  IMG_ATTR_COLOR_IMAGE_X_SHIFT     (_IMG_BASE + 0x00A2) // Color acquisition left shift
#define  IMG_ATTR_COLOR_GAIN              (_IMG_BASE + 0x00A3) // Color HW pre-gain
#define  IMG_ATTR_COLOR_CLAMP_START_REF   (_IMG_BASE + 0x00A5) // Color clamp start reference
#define  IMG_ATTR_COLOR_CLAMP_STOP_REF    (_IMG_BASE + 0x00A6) // Color clamp stop reference
#define  IMG_ATTR_COLOR_ZERO_START_REF    (_IMG_BASE + 0x00A7) // Color zero start reference
#define  IMG_ATTR_COLOR_ZERO_STOP_REF     (_IMG_BASE + 0x00A8) // Color zero stop reference
#define  IMG_ATTR_COLOR_BURST_START_REF   (_IMG_BASE + 0x00A9) // Color burst start reference
#define  IMG_ATTR_COLOR_BURST_STOP_REF    (_IMG_BASE + 0x00AA) // Color burst stop reference
#define  IMG_ATTR_COLOR_BLANK_START_REF   (_IMG_BASE + 0x00AB) // Color blank start reference
#define  IMG_ATTR_COLOR_BLANK_STOP_REF    (_IMG_BASE + 0x00AC) // Color blank stop reference
#define  IMG_ATTR_COLOR_MODE              (_IMG_BASE + 0x00AD) // Color acquisition mode
#define  IMG_ATTR_COLOR_IMAGE_REP         (_IMG_BASE + 0x00AE) // Color Image representation
#define  IMG_ATTR_GENLOCK_SWITCH_CHAN     (_IMG_BASE + 0x00AF) // switch channel fast
#define  IMG_ATTR_CLAMP_START             (_IMG_BASE + 0x00B0) // clamp start
#define  IMG_ATTR_CLAMP_STOP              (_IMG_BASE + 0x00B1) // clamp stop
#define  IMG_ATTR_ZERO_START              (_IMG_BASE + 0x00B2) // zero start
#define  IMG_ATTR_ZERO_STOP               (_IMG_BASE + 0x00B3) // zero stop
#define  IMG_ATTR_COLOR_HUE_OFFS_ANGLE    (_IMG_BASE + 0x00B5) // Color hue offset angle
#define  IMG_ATTR_COLOR_IMAGE_X_SHIFT_REF (_IMG_BASE + 0x00B6) // Color acquisition left shift reference
#define  IMG_ATTR_LAST_VALID_FRAME        (_IMG_BASE + 0x00BA) // returns the cummulative buffer index (frame#)
#define  IMG_ATTR_CLOCK_FREQ              (_IMG_BASE + 0x00BB) // returns the max clock freq of the board
#define  IMG_ATTR_BLACK_REF_VOLT          (_IMG_BASE + 0x00BC) // defines the black reference in volts
#define  IMG_ATTR_WHITE_REF_VOLT          (_IMG_BASE + 0x00BD) // defines the white reference in volts
#define  IMG_ATTR_COLOR_LOW_REF_VOLT      (_IMG_BASE + 0x00BE) // defines the color low reference in volts
#define  IMG_ATTR_COLOR_HIGH_REF_VOLT     (_IMG_BASE + 0x00BF)
#define  IMG_ATTR_GETSERIAL               (_IMG_BASE + 0x00C0) // get the serial number of the board
#define  IMG_ATTR_ROWPIXELS               (_IMG_BASE + 0x00C1)
#define  IMG_ATTR_ACQUIRE_FIELD           (_IMG_BASE + 0x00C2)
#define  IMG_ATTR_PCLK_DETECT             (_IMG_BASE + 0x00C3)
#define  IMG_ATTR_VHA_MODE                (_IMG_BASE + 0x00C4) // Variable Height Acquisition mode
#define  IMG_ATTR_BIN_THRESHOLD_LOW       (_IMG_BASE + 0x00C5) // Binary threshold low
#define  IMG_ATTR_BIN_THRESHOLD_HIGH      (_IMG_BASE + 0x00C6) // Binary threshold hi
#define  IMG_ATTR_COLOR_LUMA_BANDWIDTH    (_IMG_BASE + 0x00C7) // selects different bandwidths for the luminance signal
#define  IMG_ATTR_COLOR_CHROMA_TRAP       (_IMG_BASE + 0x00C8) // enables and disables the chroma trap filter in the luma signal path
#define  IMG_ATTR_COLOR_LUMA_COMB         (_IMG_BASE + 0x00C9) // select the type of comb filter used in the luma path
#define  IMG_ATTR_COLOR_PEAKING_ENABLE    (_IMG_BASE + 0x00CA) // enable the peaking filter in the luma path
#define  IMG_ATTR_COLOR_PEAKING_LEVEL     (_IMG_BASE + 0x00CB)
#define  IMG_ATTR_COLOR_CHROMA_PROCESS    (_IMG_BASE + 0x00CC) // specifies the processing applied to the chroma signal
#define  IMG_ATTR_COLOR_CHROMA_BANDWIDTH  (_IMG_BASE + 0x00CD) // bandwidth of the chroma information of the image
#define  IMG_ATTR_COLOR_CHROMA_COMB       (_IMG_BASE + 0x00CE) // select the type of comb filter used in the chroma path
#define  IMG_ATTR_COLOR_CHROMA_PHASE      (_IMG_BASE + 0x00CF) // sets value of correction angle applied to the chroma vector.  Active only for NTSC cameras
#define  IMG_ATTR_COLOR_RGB_CORING_LEVEL  (_IMG_BASE + 0x00D0) // select RGB coring level
#define  IMG_ATTR_COLOR_HSL_CORING_LEVEL  (_IMG_BASE + 0x00D1) // select HSL coring level
#define  IMG_ATTR_COLOR_HUE_REPLACE_VALUE (_IMG_BASE + 0x00D2) // hue value to replace if saturation value is less than HSL coring level
#define  IMG_ATTR_COLOR_GAIN_RED          (_IMG_BASE + 0x00D3) // Red Gain
#define  IMG_ATTR_COLOR_GAIN_GREEN        (_IMG_BASE + 0x00D4) // Green Gian
#define  IMG_ATTR_COLOR_GAIN_BLUE         (_IMG_BASE + 0x00D5) // Blue Gain
#define  IMG_ATTR_CALIBRATION_DATE_LV     (_IMG_BASE + 0x00D6) // 0 if board is uncalibrated, else seconds since Jan 1 1904
#define  IMG_ATTR_CALIBRATION_DATE        (_IMG_BASE + 0x00D7) // 0 if board is uncalibrated, else seconds since Jan 1 1970
#define  IMG_ATTR_IMAGE_TYPE              (_IMG_BASE + 0x00D8) // return the IMAQ Vision image type for LabVIEW
#define  IMG_ATTR_DYNAMIC_RANGE           (_IMG_BASE + 0x00D9) // the effective bits per pixel of the user's white-black level
#define  IMG_ATTR_SERIAL_NUM_BYTES_RECEIVED (_IMG_BASE + 0x012C)  // number of bytes in the internal serial buffer, number is because wanted to match number in 3.0

/* Color Image Representation Constants  */

#define  IMG_COLOR_REP_RGB32                 0  // 32 bits RGB
#define  IMG_COLOR_REP_RED8                  1  // 8 bits Red
#define  IMG_COLOR_REP_GREEN8                2  // 8 bits Green
#define  IMG_COLOR_REP_BLUE8                 3  // 8 bits Blue
#define  IMG_COLOR_REP_LUM8                  4  // 8 bits Light
#define  IMG_COLOR_REP_HUE8                  5  // 8 bits Hue
#define  IMG_COLOR_REP_SAT8                  6  // 8 bits Saturation
#define  IMG_COLOR_REP_INT8                  7  // 8 bits Intensity
#define  IMG_COLOR_REP_LUM16                 8  // 16 bits Light
#define  IMG_COLOR_REP_HUE16                 9  // 16 bits Hue
#define  IMG_COLOR_REP_SAT16                 10 // 16 bits Saturation
#define  IMG_COLOR_REP_INT16                 11 // 16 bits Intensity
#define  IMG_COLOR_REP_RGB48                 12 // 48 bits RGB
#define  IMG_COLOR_REP_RGB24                 13 // 24 bits RGB
#define  IMG_COLOR_REP_RGB16                 14 // 16 bits RGB (x555)
#define  IMG_COLOR_REP_HSL32                 15 // 32 bits HSL
#define  IMG_COLOR_REP_HSI32                 16 // 32 bits HSI
#define  IMG_COLOR_REP_NONE                  17 // No color information. Use bit-depth
#define  IMG_COLOR_REP_MONO10                18 // 10 bit Monochrome

/* Color Attribute Constants  */

#define  IMG_COLOR_LUMA_BANDWIDTH_FULL       0  // All filters including decimation filter disabled. Default for CCIR or RS-170
#define  IMG_COLOR_LUMA_BANDWIDTH_HIGH       1  // Highest available bandwidth with decimation filter enabled. Default for PAL or NTSC
#define  IMG_COLOR_LUMA_BANDWIDTH_MEDIUM     2  // Decimation filtered enabled, medium bandwidth.
#define  IMG_COLOR_LUMA_BANDWIDTH_LOW        3  // Decimation filtered enabled, lowest bandwidth.

#define  IMG_COLOR_COMB_OFF                  0  // Comb filtered disabled (default in S-Video/Y/C mode)
#define  IMG_COLOR_COMB_1LINE                1  // Comb filtered using 1 delayed line
#define  IMG_COLOR_COMB_2LINES               2  // Comb filtered using 2 delayed lines

#define  IMG_COLOR_CHROMA_PROCESS_ALWAYS_OFF 0  // should be used when a monochrome camera is used. Default for RS-170 or CCIR
#define  IMG_COLOR_CHROMA_PROCESS_ALWAYS_ON  1  // should be used when a color camera is used.  Default for NTSC or PAL
#define  IMG_COLOR_CHROMA_PROCESS_AUTODETECT 2  // can be used if the camera type is unknown.

#define  IMG_COLOR_CHROMA_BANDWIDTH_HIGH     0  // Highest bandwidth (default)
#define  IMG_COLOR_CHROMA_BANDWIDTH_LOW      1  // Lowest bandwidth

#define  IMG_COLOR_RGB_CORING_LEVEL_NOCORING 0  // The coring function is disabled
#define  IMG_COLOR_RGB_CORING_LEVEL_C1       1  // Coring activated for saturation equal or below 1 lsb
#define  IMG_COLOR_RGB_CORING_LEVEL_C3       2  // Coring activated for saturation equal or below 3 lsb
#define  IMG_COLOR_RGB_CORING_LEVEL_C7       3  // Coring activated for saturation equal or below 7 lsb

/* Image Type Attribute Constants */
#define  IMG_IMAGE_U8                        0  // Unsigned 8-bit image
#define  IMG_IMAGE_I16                       1  // Signed 16-bit image
#define  IMG_IMAGE_RGB32                     4  // RGB image
#define  IMG_IMAGE_HSL32                     5  // HSL image


// old 1408 revision numbers
#define  PCIIMAQ1408_REVA                    0x00000000
#define  PCIIMAQ1408_REVB                    0x00000001
#define  PCIIMAQ1408_REVC                    0x00000002
#define  PCIIMAQ1408_REVF                    0x00000003
#define  PCIIMAQ1408_REVX                    0x00000004

//
// IMAQ PCI bus IDs
//
#define  IMAQ_PCI_1407                       0xB0411093
#define  IMAQ_PXI_1407                       0xB0511093
#define  IMAQ_PCI_1408                       0xB0011093
#define  IMAQ_PXI_1408                       0xB0111093
#define  IMAQ_PCI_1409                       0xB0B11093
#define  IMAQ_PXI_1409                       0xB0C11093
#define  IMAQ_PCI_1411                       0xB0611093
#define  IMAQ_PXI_1411                       0xB0911093
#define  IMAQ_PCI_1413                       0xB0311093
#define  IMAQ_PXI_1413                       0xB0321093
#define  IMAQ_PCI_1422                       0xB0711093
#define  IMAQ_PXI_1422                       0xB0811093
#define  IMAQ_PCI_1423                       0x70281093
#define  IMAQ_PXI_1423                       0x70291093
#define  IMAQ_PCI_1424                       0xB0211093
#define  IMAQ_PXI_1424                       0xB0221093
#define  IMAQ_PCI_1428                       0xB0E11093
#define  IMAQ_PXI_1428                       0xB0F11093


#define  IMG_HOST_FRAME                      0
#define  IMG_DEVICE_FRAME                    1

#define  IMG_FIELD_MODE                      0
#define  IMG_FRAME_MODE                      1

#define  IMG_FIELD_EVEN                      0
#define  IMG_FIELD_ODD                       1

#define  IMG_ACQUIRE_EVEN                    0
#define  IMG_ACQUIRE_ODD                     1
#define  IMG_ACQUIRE_ALL                     2

#define  IMG_VIDEO_NTSC                      0
#define  IMG_VIDEO_PAL                       1

// imgSessionExamineBuffer constants
#define  IMG_LAST_BUFFER                     0
#define  IMG_CURRENT_BUFFER                  1

// imgSetBufferElement type Constants
#define  IMG_BUFF_ADDRESS                    (_IMG_BASE + 0x007E)
#define  IMG_BUFF_COMMAND                    (_IMG_BASE + 0x007F)
#define  IMG_BUFF_SKIPCOUNT                  (_IMG_BASE + 0x0080)
#define  IMG_BUFF_SIZE                       (_IMG_BASE + 0x0082)
#define  IMG_BUFF_TRIGGER                    (_IMG_BASE + 0x0083)
#define  IMG_BUFF_NUMBUFS                    (_IMG_BASE + 0x00B0)
#define  IMG_BUFF_CHANNEL                    (_IMG_BASE + 0x00Bc)
#define  IMG_BUFF_ACTUALHEIGHT               (_IMG_BASE + 0x0400)

// imgSetBufferElement command Constants
#define  IMG_CMD_NEXT                        0x00000001  // proceed to next list entry
#define  IMG_CMD_LOOP                        0x00000002  // loop back to start of buffer list and continue processing - RING ACQUISITION
#define  IMG_CMD_PASS                        0x00000004  // do nothing here
#define  IMG_CMD_STOP                        0x00000008  // stop
#define  IMG_CMD_INVALID                     0x00000010  // reserved for internal use

// color filter values (imgSetAttribute)
#define  IMG_FILTER_NONE                     0
#define  IMG_FILTER_NTSC                     1
#define  IMG_FILTER_PAL                      2

// scaling values (imgSetAttribute)
#define  IMG_SCALE_NONE                      0
#define  IMG_SCALE_DIV2                      2
#define  IMG_SCALE_DIV4                      4
#define  IMG_SCALE_DIV8                      8

// LUT
#define  IMG_LUT_NORMAL                      0
#define  IMG_LUT_INVERSE                     1
#define  IMG_LUT_LOG                         2
#define  IMG_LUT_INVERSE_LOG                 3
#define  IMG_LUT_BINARY                      4
#define  IMG_LUT_INVERSE_BINARY              5
#define  IMG_LUT_USER                        6

// LUT type
#define IMG_LUT_TYPE_DEFAULT                 0x00000010
#define IMG_LUT_TYPE_RED                     0x00000020
#define IMG_LUT_TYPE_GREEN                   0x00000040
#define IMG_LUT_TYPE_BLUE                    0x00000080
#define IMG_LUT_TYPE_TAP0                    0x00000100
#define IMG_LUT_TYPE_TAP1                    0x00000200
#define IMG_LUT_TYPE_TAP2                    0x00000400
#define IMG_LUT_TYPE_TAP3                    0x00000800

// trigger modes (imgSetAttribute)
#define  IMG_TRIGMODE_NONE                   0        // triggers not used
#define  IMG_TRIGMODE_NOREPEAT               1        // use triggered capture as specified per buffer
#define  IMG_TRIGMODE_REPEAT                 2        // use triggered capture as specified per buffer and
                                                      // repeat on the last
// New Trigger Defines for NI-IMAQ 2.0
#define  IMG_TRIG_ACTION_NONE                0        // no trigger action
#define  IMG_TRIG_ACTION_CAPTURE             1        // one trigger required to start the acquisition once
#define  IMG_TRIG_ACTION_BUFLIST             2        // one trigger required to start the buflist each time
#define  IMG_TRIG_ACTION_BUFFER              3        // one trigger required for each buffer

// frame timeout values (imgSetAttribute)
#define  IMG_FRAMETIME_STANDARD              100      //    100 milliseconds
#define  IMG_FRAMETIME_1SECOND               1000     //   1000 milliseconds -  1 second
#define  IMG_FRAMETIME_2SECONDS              2000     //   2000 milliseconds -  2 seconds
#define  IMG_FRAMETIME_5SECONDS              5000     //   5000 milliseconds -  5 seconds
#define  IMG_FRAMETIME_10SECONDS             10000    //  10000 milliseconds - 10 seconds
#define  IMG_FRAMETIME_1MINUTE               60000    //  60000 milliseconds -  1 minute
#define  IMG_FRAMETIME_2MINUTES              120000   // 120000 milliseconds -  2 minutes
#define  IMG_FRAMETIME_5MINUTES              300000   // 300000 milliseconds -  5 minutes
#define  IMG_FRAMETIME_10MINUTES             600000   // 600000 milliseconds - 10 minutes

// gain values
#define  IMG_GAIN_0DB                        0
#define  IMG_GAIN_3DB                        1
#define  IMG_GAIN_6DB                        2

// gain values for the 1409
#define  IMG_GAIN_2_00                       0
#define  IMG_GAIN_1_75                       1
#define  IMG_GAIN_1_50                       2
#define  IMG_GAIN_1_00                       3

// analog bandwidth
#define  IMG_BANDWIDTH_FULL                  0
#define  IMG_BANDWIDTH_9MHZ                  1

// white and black reference ranges
#define  IMG_WHITE_REFERENCE_MIN             0
#define  IMG_WHITE_REFERENCE_MAX             63
#define  IMG_BLACK_REFERENCE_MIN             0
#define  IMG_BLACK_REFERENCE_MAX             63

// trigger drives (imgSessionSetTrigger)
#define  IMG_TRIG_DRIVE_DISABLED             0
#define  IMG_TRIG_DRIVE_AQ_IN_PROGRESS       1
#define  IMG_TRIG_DRIVE_AQ_DONE              2
#define  IMG_TRIG_DRIVE_PIXEL_CLK            3
#define  IMG_TRIG_DRIVE_UNASSERTED           4
#define  IMG_TRIG_DRIVE_ASSERTED             5
#define  IMG_TRIG_DRIVE_HSYNC                6
#define  IMG_TRIG_DRIVE_VSYNC                7
#define  IMG_TRIG_DRIVE_FRAME_START          8
#define  IMG_TRIG_DRIVE_FRAME_DONE           9

// trigger numbers (imgSessionSetTrigger)
#define  IMG_EXT_TRIG0                       0
#define  IMG_EXT_TRIG1                       1
#define  IMG_EXT_TRIG2                       2
#define  IMG_EXT_TRIG3                       3
#define  IMG_EXT_RTSI0                       4
#define  IMG_EXT_RTSI1                       5
#define  IMG_EXT_RTSI2                       6
#define  IMG_EXT_RTSI3                       7
#define  IMG_AQ_DONE                         8     // wait for the entire acquisition to complete
#define  IMG_FRAME_START                     9     // wait for the frame to start
#define  IMG_FRAME_DONE                      10    // wait for the frame to complete
#define  IMG_BUF_COMPLETE                    11    // wait for the buffer to complete
#define  IMG_EXT_RTSI4                       12
#define  IMG_EXT_RTSI5                       13
#define  IMG_EXT_RTSI6                       14
#define  IMG_AQ_IN_PROGRESS                  15
#define  IMG_IMMEDIATE                       16
#define  IMG_FIXED_FREQUENCY                 17    // used in imgSessionLineTrigSrouce (linescan)

// old RTSI mapping constants (imgSessionSetRTSImap)
#define  IMG_TRIG_MAP_RTSI0_DISABLED         0x0000000f
#define  IMG_TRIG_MAP_RTSI0_EXT0             0x00000001
#define  IMG_TRIG_MAP_RTSI0_EXT1             0x00000002
#define  IMG_TRIG_MAP_RTSI0_EXT2             0x00000003
#define  IMG_TRIG_MAP_RTSI0_EXT3             0x00000004
#define  IMG_TRIG_MAP_RTSI0_EXT4             0x00000005
#define  IMG_TRIG_MAP_RTSI0_EXT5             0x00000006
#define  IMG_TRIG_MAP_RTSI0_EXT6             0x00000007

#define  IMG_TRIG_MAP_RTSI1_DISABLED         0x000000f0
#define  IMG_TRIG_MAP_RTSI1_EXT0             0x00000010
#define  IMG_TRIG_MAP_RTSI1_EXT1             0x00000020
#define  IMG_TRIG_MAP_RTSI1_EXT2             0x00000030
#define  IMG_TRIG_MAP_RTSI1_EXT3             0x00000040
#define  IMG_TRIG_MAP_RTSI1_EXT4             0x00000050
#define  IMG_TRIG_MAP_RTSI1_EXT5             0x00000060
#define  IMG_TRIG_MAP_RTSI1_EXT6             0x00000070

#define  IMG_TRIG_MAP_RTSI2_DISABLED         0x00000f00
#define  IMG_TRIG_MAP_RTSI2_EXT0             0x00000100
#define  IMG_TRIG_MAP_RTSI2_EXT1             0x00000200
#define  IMG_TRIG_MAP_RTSI2_EXT2             0x00000300
#define  IMG_TRIG_MAP_RTSI2_EXT3             0x00000400
#define  IMG_TRIG_MAP_RTSI2_EXT4             0x00000500
#define  IMG_TRIG_MAP_RTSI2_EXT5             0x00000600
#define  IMG_TRIG_MAP_RTSI2_EXT6             0x00000700

#define  IMG_TRIG_MAP_RTSI3_DISABLED         0x0000f000
#define  IMG_TRIG_MAP_RTSI3_EXT0             0x00001000
#define  IMG_TRIG_MAP_RTSI3_EXT1             0x00002000
#define  IMG_TRIG_MAP_RTSI3_EXT2             0x00003000
#define  IMG_TRIG_MAP_RTSI3_EXT3             0x00004000
#define  IMG_TRIG_MAP_RTSI3_EXT4             0x00005000
#define  IMG_TRIG_MAP_RTSI3_EXT5             0x00006000
#define  IMG_TRIG_MAP_RTSI3_EXT6             0x00007000

// trigger actions (imgSessionSetTrigger)
#define  IMG_TRIG_ACTION_NONE                0
#define  IMG_TRIG_ACTION_CAPTURE             1

// trigger polarities (imgSessionSetTrigger and imgSessionLineTrigSource)
#define  IMG_TRIG_POLAR_ACTIVEH              0
#define  IMG_TRIG_POLAR_ACTIVEL              1

// pulse polarities
#define  IMG_PULSE_POLAR_ACTIVEH             0
#define  IMG_PULSE_POLAR_ACTIVEL             1

// imgPlot flags
#define  IMGPLOT_MONO_8                      0x00000000
#define  IMGPLOT_INVERT                      0x00000001
#define  IMGPLOT_COLOR_RGB24                 0x00000002
#define  IMGPLOT_COLOR_RGB32                 0x00000004
#define  IMGPLOT_MONO_10                     0x00000008
#define  IMGPLOT_MONO_12                     0x00000010
#define  IMGPLOT_MONO_14                     0x00000020
#define  IMGPLOT_MONO_16                     0x00000040
#define  IMGPLOT_MONO_32                     0x00000080
#define  IMGPLOT_AUTO                        0x00000100

// Pulse Modes
#define  PULSE_MODE_TRAIN                    0x00000001
#define  PULSE_MODE_SINGLE                   0x00000002
#define  PULSE_MODE_SINGLE_REARM             0x00000003

#define  PULSE_TIMEBASE_PIXELCLK             0x00000001
#define  PULSE_TIMEBASE_50MHZ                0x00000002
#define  PULSE_TIMEBASE_100KHZ               0x00000003

// Color / StillColor modes
#define  IMG_COLOR_MODE_DISABLED             0        // Color mode disabled
#define  IMG_COLOR_MODE_RGB                  1        // Color mode RGB StillColor
#define  IMG_COLOR_MODE_COMPOSITE_STLC       2        // Color mode Composite StillColor

//Bayer Decoding 
#define  IMG_BAYER_PATTERN_GBGB_RGRG      0
#define  IMG_BAYER_PATTERN_GRGR_BGBG      1
#define  IMG_BAYER_PATTERN_BGBG_GRGR      2
#define  IMG_BAYER_PATTERN_RGRG_GBGB      3

//
//    NI-IMAQ Warning codes
//
#define  IMG_ERR_GOOD         (0                 )             // no error occurred
#define  IMG_WRN_BCAM         (_IMG_BASE + 0x0001)             // corrupt camera file detected
#define  IMG_WRN_CONF         (_IMG_BASE + 0x0002)             // change requires reconfigure to take effect
#define  IMG_WRN_ILCK         (_IMG_BASE + 0x0003)             // interface still locked
#define  IMG_WRN_BLKG         (_IMG_BASE + 0x0004)             // STC: unstable blanking reference
#define  IMG_WRN_BRST         (_IMG_BASE + 0x0005)             // STC: bad quality colorburst
#define  IMG_WRN_OATTR        (_IMG_BASE + 0x0006)             // old attribute used
#define  IMG_WRN_WLOR         (_IMG_BASE + 0x0007)             // white level out of range
#define  IMG_WRN_IATTR        (_IMG_BASE + 0x0008)             // invalid attribute in current state
#define  IMG_WRN_LATEST       (_IMG_BASE + 0x000A)

//
//    NI-IMAQ Error codes
//
#define  IMG_ERR_NCAP         (_IMG_BASE + _IMG_ERR + 0x0001)  // function not implemented
#define  IMG_ERR_OVRN         (_IMG_BASE + _IMG_ERR + 0x0002)  // too many interfaces open
#define  IMG_ERR_EMEM         (_IMG_BASE + _IMG_ERR + 0x0003)  // could not allocate memory in user mode (calloc failed)
#define  IMG_ERR_OSER         (_IMG_BASE + _IMG_ERR + 0x0004)  // operating system error occurred
#define  IMG_ERR_PAR1         (_IMG_BASE + _IMG_ERR + 0x0005)  // Error with parameter 1
#define  IMG_ERR_PAR2         (_IMG_BASE + _IMG_ERR + 0x0006)  // Error with parameter 2
#define  IMG_ERR_PAR3         (_IMG_BASE + _IMG_ERR + 0x0007)  // Error with parameter 3
#define  IMG_ERR_PAR4         (_IMG_BASE + _IMG_ERR + 0x0008)  // Error with parameter 4
#define  IMG_ERR_PAR5         (_IMG_BASE + _IMG_ERR + 0x0009)  // Error with parameter 5
#define  IMG_ERR_PAR6         (_IMG_BASE + _IMG_ERR + 0x000A)  // Error with parameter 6
#define  IMG_ERR_PAR7         (_IMG_BASE + _IMG_ERR + 0x000B)  // Error with parameter 7
#define  IMG_ERR_MXBF         (_IMG_BASE + _IMG_ERR + 0x000C)  // too many buffers already allocated
#define  IMG_ERR_DLLE         (_IMG_BASE + _IMG_ERR + 0x000D)  // DLL internal error - bad logic state
#define  IMG_ERR_BSIZ         (_IMG_BASE + _IMG_ERR + 0x000E)  // buffer size used is too small for minimum acquisition frame
#define  IMG_ERR_MXBI         (_IMG_BASE + _IMG_ERR + 0x000F)  // exhausted buffer id's
#define  IMG_ERR_ELCK         (_IMG_BASE + _IMG_ERR + 0x0010)  // not enough physical memory - the system could not allocate page locked memory
#define  IMG_ERR_DISE         (_IMG_BASE + _IMG_ERR + 0x0011)  // error releasing the image buffer
#define  IMG_ERR_BBUF         (_IMG_BASE + _IMG_ERR + 0x0012)  // bad buffer pointer in list
#define  IMG_ERR_NLCK         (_IMG_BASE + _IMG_ERR + 0x0013)  // buffer list is not locked
#define  IMG_ERR_NCAM         (_IMG_BASE + _IMG_ERR + 0x0014)  // no camera defined for this channel
#define  IMG_ERR_BINT         (_IMG_BASE + _IMG_ERR + 0x0015)  // bad interface
#define  IMG_ERR_BROW         (_IMG_BASE + _IMG_ERR + 0x0016)  // rowbytes is less than region of interest
#define  IMG_ERR_BROI         (_IMG_BASE + _IMG_ERR + 0x0017)  // bad region of interest; check width, heigh, rowpixels, and scaling
#define  IMG_ERR_BCMF         (_IMG_BASE + _IMG_ERR + 0x0018)  // bad camera file (check syntax)
#define  IMG_ERR_NVBL         (_IMG_BASE + _IMG_ERR + 0x0019)  // not successful because of hardware limitations
#define  IMG_ERR_NCFG         (_IMG_BASE + _IMG_ERR + 0x001A)  // invalid action - no buffers configured for session
#define  IMG_ERR_BBLF         (_IMG_BASE + _IMG_ERR + 0x001B)  // buffer list does not contain a valid final command
#define  IMG_ERR_BBLE         (_IMG_BASE + _IMG_ERR + 0x001C)  // buffer list does contains an invalid command
#define  IMG_ERR_BBLB         (_IMG_BASE + _IMG_ERR + 0x001D)  // a buffer list buffer is null
#define  IMG_ERR_NAIP         (_IMG_BASE + _IMG_ERR + 0x001E)  // no acquisition in progress
#define  IMG_ERR_VLCK         (_IMG_BASE + _IMG_ERR + 0x001F)  // can't get video lock
#define  IMG_ERR_BDMA         (_IMG_BASE + _IMG_ERR + 0x0020)  // bad DMA transfer
#define  IMG_ERR_AIOP         (_IMG_BASE + _IMG_ERR + 0x0021)  // can't perform request - acquisition in progress
#define  IMG_ERR_TIMO         (_IMG_BASE + _IMG_ERR + 0x0022)  // wait timed out - acquisition not complete
#define  IMG_ERR_NBUF         (_IMG_BASE + _IMG_ERR + 0x0023)  // no buffers available - too early in acquisition
#define  IMG_ERR_ZBUF         (_IMG_BASE + _IMG_ERR + 0x0024)  // zero buffer size - no bytes filled
#define  IMG_ERR_HLPR         (_IMG_BASE + _IMG_ERR + 0x0025)  // bad parameter to low level - check attributes and high level arguments
#define  IMG_ERR_BTRG         (_IMG_BASE + _IMG_ERR + 0x0026)  // trigger loopback problem - can't drive trigger with action enabled
#define  IMG_ERR_NINF         (_IMG_BASE + _IMG_ERR + 0x0027)  // no interface found
#define  IMG_ERR_NDLL         (_IMG_BASE + _IMG_ERR + 0x0028)  // unable to load DLL
#define  IMG_ERR_NFNC         (_IMG_BASE + _IMG_ERR + 0x0029)  // unable to find API function in DLL
#define  IMG_ERR_NOSR         (_IMG_BASE + _IMG_ERR + 0x002A)  // unable to allocate system resources (CVI only)
#define  IMG_ERR_BTAC         (_IMG_BASE + _IMG_ERR + 0x002B)  // no trigger action - acquisition will time out
#define  IMG_ERR_FIFO         (_IMG_BASE + _IMG_ERR + 0x002C)  // fifo overflow caused acquisition to halt
#define  IMG_ERR_MLCK         (_IMG_BASE + _IMG_ERR + 0x002D)  // memory lock error - the system could not page lock the buffer(s)
#define  IMG_ERR_ILCK         (_IMG_BASE + _IMG_ERR + 0x002E)  // interface locked
#define  IMG_ERR_NEPK         (_IMG_BASE + _IMG_ERR + 0x002F)  // no external pixel clock
#define  IMG_ERR_SCLM         (_IMG_BASE + _IMG_ERR + 0x0030)  // field scaling mode not supported
#define  IMG_ERR_SCC1         (_IMG_BASE + _IMG_ERR + 0x0031)  // still color rgb, channel not set to 1
#define  IMG_ERR_SMALLALLOC   (_IMG_BASE + _IMG_ERR + 0x0032)  // Error during small buffer allocation
#define  IMG_ERR_ALLOC        (_IMG_BASE + _IMG_ERR + 0x0033)  // Error during large buffer allocation
#define  IMG_ERR_BADCAMTYPE   (_IMG_BASE + _IMG_ERR + 0x0034)  // Bad camera type - (Not a NTSC or PAL)
#define  IMG_ERR_BADPIXTYPE   (_IMG_BASE + _IMG_ERR + 0x0035)  // Camera not supported (not 8 bits)
#define  IMG_ERR_BADCAMPARAM  (_IMG_BASE + _IMG_ERR + 0x0036)  // Bad camera parameter from the configuration file
#define  IMG_ERR_PALKEYDTCT   (_IMG_BASE + _IMG_ERR + 0x0037)  // PAL key detection error
#define  IMG_ERR_BFRQ         (_IMG_BASE + _IMG_ERR + 0x0038)  // Bad frequency values
#define  IMG_ERR_BITP         (_IMG_BASE + _IMG_ERR + 0x0039)  // Bad interface type
#define  IMG_ERR_HWNC         (_IMG_BASE + _IMG_ERR + 0x003A)  // Hardware not capable of supporting this
#define  IMG_ERR_SERIAL       (_IMG_BASE + _IMG_ERR + 0x003B)  // serial port error
#define  IMG_ERR_MXPI         (_IMG_BASE + _IMG_ERR + 0x003C)  // exhausted pulse id's
#define  IMG_ERR_BPID         (_IMG_BASE + _IMG_ERR + 0x003D)  // bad pulse id
#define  IMG_ERR_NEVR         (_IMG_BASE + _IMG_ERR + 0x003E)  // should never get this error - bad code!
#define  IMG_ERR_SERIAL_TIMO  (_IMG_BASE + _IMG_ERR + 0x003F)  // serial transmit/receive timeout
#define  IMG_ERR_PG_TOO_MANY  (_IMG_BASE + _IMG_ERR + 0x0040)  // too many PG transitions defined
#define  IMG_ERR_PG_BAD_TRANS (_IMG_BASE + _IMG_ERR + 0x0041)  // bad PG transition time
#define  IMG_ERR_PLNS         (_IMG_BASE + _IMG_ERR + 0x0042)  // pulse not started error
#define  IMG_ERR_BPMD         (_IMG_BASE + _IMG_ERR + 0x0043)  // bad pulse mode
#define  IMG_ERR_NSAT         (_IMG_BASE + _IMG_ERR + 0x0044)  // non settable attribute
#define  IMG_ERR_HYBRID       (_IMG_BASE + _IMG_ERR + 0x0045)  // can't mix onboard and system memory buffers
#define  IMG_ERR_BADFILFMT    (_IMG_BASE + _IMG_ERR + 0x0046)  // the pixel depth is not supported by this file format
#define  IMG_ERR_BADFILEXT    (_IMG_BASE + _IMG_ERR + 0x0047)  // This file extension is not supported
#define  IMG_ERR_NRTSI        (_IMG_BASE + _IMG_ERR + 0x0048)  // exhausted RTSI map registers
#define  IMG_ERR_MXTRG        (_IMG_BASE + _IMG_ERR + 0x0049)  // exhausted trigger resources
#define  IMG_ERR_MXRC         (_IMG_BASE + _IMG_ERR + 0x004A)  // exhausted resources (general)
#define  IMG_ERR_OOR          (_IMG_BASE + _IMG_ERR + 0x004B)  // parameter out of range
#define  IMG_ERR_NPROG        (_IMG_BASE + _IMG_ERR + 0x004C)  // FPGA not programmed
#define  IMG_ERR_NEOM         (_IMG_BASE + _IMG_ERR + 0x004D)  // not enough onboard memory to perform operation
#define  IMG_ERR_BDTYPE       (_IMG_BASE + _IMG_ERR + 0x004E)  // bad display type -- buffer cannot be displayed with imgPlot
#define  IMG_ERR_THRDACCDEN   (_IMG_BASE + _IMG_ERR + 0x004F)  // thread denied access to function
#define  IMG_ERR_BADFILWRT    (_IMG_BASE + _IMG_ERR + 0x0050)  // Could not write the file
#define  IMG_ERR_AEXM         (_IMG_BASE + _IMG_ERR + 0x0051)  // Already called ExamineBuffer once.  Call ReleaseBuffer.

//
//  IMAQ Digital MUX Error Codes  
//
#define IMG_MUX_ERR_CAM_NUM_NOT_VALID          (_IMG_BASE + _IMG_ERR + 0x0070)
#define IMG_MUX_ERR_INVALID_SESSION_ID         (_IMG_BASE + _IMG_ERR + 0x0071)
#define IMG_MUX_ERR_SESSION_NOT_CONFIGURED     (_IMG_BASE + _IMG_ERR + 0x0072)
#define IMG_MUX_ERR_SELECT_IS_EXT_CONTROLLED   (_IMG_BASE + _IMG_ERR + 0x0073)
#define IMG_MUX_ERR_UNSUPPORTED_ATTR           (_IMG_BASE + _IMG_ERR + 0x0074)
#define IMG_MUX_ERR_UNSUPPORTED_ATTR_VAL       (_IMG_BASE + _IMG_ERR + 0x0075)
#define IMG_MUX_ERR_UNSUPPORTED_LUT_TYPE       (_IMG_BASE + _IMG_ERR + 0x0076)
#define IMG_MUX_ERR_LEFT_OFFSET_DEFINED        (_IMG_BASE + _IMG_ERR + 0x0077)
#define IMG_MUX_ERR_CAMERA0_INIT               (_IMG_BASE + _IMG_ERR + 0x0078)
#define IMG_MUX_ERR_CAMERA1_INIT               (_IMG_BASE + _IMG_ERR + 0x0079)
#define IMG_MUX_ERR_CAMERA2_INIT               (_IMG_BASE + _IMG_ERR + 0x007A)
#define IMG_MUX_ERR_CAMERA3_INIT               (_IMG_BASE + _IMG_ERR + 0x007B)
#define IMG_MUX_ERR_CAMERA0_SERIAL             (_IMG_BASE + _IMG_ERR + 0x007C)
#define IMG_MUX_ERR_CAMERA1_SERIAL             (_IMG_BASE + _IMG_ERR + 0x007D)
#define IMG_MUX_ERR_CAMERA2_SERIAL             (_IMG_BASE + _IMG_ERR + 0x007E)
#define IMG_MUX_ERR_CAMERA3_SERIAL             (_IMG_BASE + _IMG_ERR + 0x007F)

//
//    NI-IMAQ Function Prototypes
//

//
//    This function definition must be on two lines because CVI 5.5 truncates the definition if it
//    is on one line.
//
IMG_ERR NI_FUNC imgBayerColorDecode          (void* dst, const void* src, uInt32 rows, uInt32 cols, uInt32 dstRowPixels, uInt32 srcRowPixels, const uInt32* redLUT, const uInt32* greenLUT, 
                                              const uInt32* blueLUT, uInt8 bayerPattern, uInt8 bitDepth, uInt32 reserved);
IMG_ERR NI_FUNC imgCalculateBayerColorLUT    (double redGain, double greenGain, double blueGain, uInt32* redLUT, uInt32* greenLUT, uInt32* blueLUT, uInt32 bitDepth);
IMG_ERR NI_FUNC imgCameraAction              (INTERFACE_ID ifid, void* data);
IMG_ERR NI_FUNC imgClose                     (uInt32 void_id,uInt32 freeResources);
IMG_ERR NI_FUNC imgCreateBufList             (uInt32 numElements, BUFLIST_ID *bid);
IMG_ERR NI_FUNC imgCreateBuffer              (SESSION_ID sid, uInt32 where, uInt32 bufferSize,void* bufPtrAddr);
IMG_ERR NI_FUNC imgDisposeBufList            (BUFLIST_ID bid,uInt32 freeResources);
IMG_ERR NI_FUNC imgDisposeBuffer             (void* bufPtrAddr);
IMG_ERR NI_FUNC imgGetAttribute              (uInt32 void_id, uInt32 type, void* value);
IMG_ERR NI_FUNC imgGetBufferElement          (BUFLIST_ID bid, uInt32 element, uInt32 itemType, void *itemValue);
IMG_ERR NI_FUNC imgGetCameraAttributeNumeric (SESSION_ID sid,Int8* attributeString,double *currentValueNumeric);
IMG_ERR NI_FUNC imgGetCameraAttributeString  (SESSION_ID sid,Int8* attributeString,Int8* currentValueString,uInt32 sizeofCurrentValueString);
IMG_ERR NI_FUNC imgGrab                      (SESSION_ID sid, void **bufAddr, uInt32 syncOnVB);
IMG_ERR NI_FUNC imgGrabArea                  (SESSION_ID sid, void **bufAddr , uInt32 syncOnVB, uInt32 top, uInt32 left, uInt32 height, uInt32 width,uInt32 rowBytes);
IMG_ERR NI_FUNC imgGrabSetup                 (SESSION_ID sid, uInt32 startNow);
IMG_ERR NI_FUNC imgInterfaceLock             (INTERFACE_ID ifid);
IMG_ERR NI_FUNC imgInterfaceOpen             (Int8* interface_name,INTERFACE_ID* ifid);
IMG_ERR NI_FUNC imgInterfaceQueryNames       (uInt32 index, Int8* queryName);
IMG_ERR NI_FUNC imgInterfaceReset            (INTERFACE_ID ifid);
IMG_ERR NI_FUNC imgInterfaceUnlock           (INTERFACE_ID ifid);
IMG_ERR NI_FUNC imgMemLock                   (BUFLIST_ID bid);
IMG_ERR NI_FUNC imgMemUnlock                 (BUFLIST_ID bid);
IMG_ERR NI_FUNC imgPlot                      (GUIHNDL window,void* buffer,uInt32 leftBufOffset,uInt32 topBufOffset,uInt32 xsize,uInt32 ysize,uInt32 xpos,uInt32 ypos,uInt32 flags);
IMG_ERR NI_FUNC imgPlotDC                    (GUIHNDL DeviceContext,void* buffer,uInt32 xbuffoff,uInt32 ybuffoff,uInt32 xsize,uInt32 ysize,uInt32 xscreen,uInt32 yscreen,uInt32 flags);
IMG_ERR NI_FUNC imgPulseCreate               (uInt32 timeBase,uInt32 delay,uInt32 width,uInt32 signal_source,uInt32 signal_polar,uInt32 output,uInt32 output_polarity,uInt32 pulse_mode,PULSE_ID* plsID);
IMG_ERR NI_FUNC imgPulseDispose              (PULSE_ID plsID);
IMG_ERR NI_FUNC imgPulseRate                 (double delaytime, double widthtime, uInt32* delay, uInt32* width, uInt32* timebase);
IMG_ERR NI_FUNC imgPulseStart                (PULSE_ID pid,SESSION_ID sid);
IMG_ERR NI_FUNC imgPulseStop                 (PULSE_ID pid);
IMG_ERR NI_FUNC imgRingSetup                 (SESSION_ID sid,  uInt32 numberBuffer,void* bufferList[], uInt32 skipCount, uInt32 startnow);
IMG_ERR NI_FUNC imgSequenceSetup             (SESSION_ID sid,  uInt32 numberBuffer,void* bufferList[], uInt32 skipCount[], uInt32 startnow, uInt32 async);
IMG_ERR NI_FUNC imgSessionAbort              (SESSION_ID sid, uInt32* buf_num);
IMG_ERR NI_FUNC imgSessionAcquire            (SESSION_ID sid, uInt32 async, CALL_BACK_PTR callback);
IMG_ERR NI_FUNC imgSessionClearBuffer        (SESSION_ID sid, uInt32 buf_num, uInt8 pixel_value);
IMG_ERR NI_FUNC imgSessionClearTriggers      (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionConfigure          (SESSION_ID sid, BUFLIST_ID buflist);
IMG_ERR NI_FUNC imgSessionCopyArea           (SESSION_ID sid, uInt32 buf_num,uInt32 top,uInt32 left,uInt32 height,uInt32 width,Ptr buffer,uInt32 rowbytes,uInt32 vsync);
IMG_ERR NI_FUNC imgSessionCopyAreaLvHelper   (SESSION_ID sid, uInt32 buf_num,uInt32 top,uInt32 left,uInt32 height,uInt32 width,void *bufAddr,uInt32 rowpixels,uInt32 vsync);
IMG_ERR NI_FUNC imgSessionCopyBuffer         (SESSION_ID sid, uInt32 buf_num, uInt8* buffer, uInt32 vsync);
IMG_ERR NI_FUNC imgSessionEndAcquisition     (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionExamineBuffer      (SESSION_ID sid, uInt32 whichBuffer,uInt32 *bufferNumber,uInt32* bufferAddr);
IMG_ERR NI_FUNC imgSessionGetBufferSize      (SESSION_ID sid,  uInt32 *sizeNeeded);
IMG_ERR NI_FUNC imgSessionGetLostFramesList  (SESSION_ID sid, uInt32* framelist, uInt32 numEntries);
IMG_ERR NI_FUNC imgSessionGetROI             (SESSION_ID sid,uInt32 *top,uInt32 *left,uInt32* height,uInt32 *width);
IMG_ERR NI_FUNC imgSessionGetTriggerStatus   (SESSION_ID sid,uInt32 trig_num,uInt32* status);
IMG_ERR NI_FUNC imgSessionLineTrigSource     (SESSION_ID sid,uInt32 source,uInt32 polarity, uInt32 skip_trig);
IMG_ERR NI_FUNC imgSessionOpen               (INTERFACE_ID ifid, SESSION_ID* sid);
IMG_ERR NI_FUNC imgSessionReleaseBuffer      (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionSaveBuffer         (SESSION_ID sid, uInt32 bufnum,Int8* file_name);
IMG_ERR NI_FUNC imgSessionSaveBufferEx       (SESSION_ID sid, void *buffer,Int8* file_name);
IMG_ERR NI_FUNC imgSessionSerialFlush        (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionSerialRead         (SESSION_ID sid, Int8 *buffer, uInt32 *bufSize, uInt32 timeout);
IMG_ERR NI_FUNC imgSessionSerialWrite        (SESSION_ID sid, Int8 *buffer, uInt32 *bufSize, uInt32 timeout);
IMG_ERR NI_FUNC imgSessionSetROI             (SESSION_ID sid,uInt32 top,uInt32 left,uInt32 height,uInt32 width);
IMG_ERR NI_FUNC imgSessionSetRTSImap         (SESSION_ID sid,uInt32 RTSImap);
IMG_ERR NI_FUNC imgSessionSetTrigger         (SESSION_ID sid,uInt32 trig_num,uInt32 trig_drive, uInt32 trig_action,uInt32 trig_polarity);
IMG_ERR NI_FUNC imgSessionSetUserLUT16bit    (SESSION_ID sid, uInt32 lutType, uInt16 *lut);
IMG_ERR NI_FUNC imgSessionSetUserLUT8bit     (SESSION_ID sid, uInt32 lutType, uInt8 *lut);
IMG_ERR NI_FUNC imgSessionStartAcquisition   (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionStatus             (SESSION_ID sid,  uInt32 *status, uInt32* bufferNumber);
IMG_ERR NI_FUNC imgSessionStopAcquisition    (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionTriggerClear       (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionTriggerConfigure   (SESSION_ID sid,uInt32 trig_num,uInt32 trig_polarity,uInt32 time_out,uInt32 trig_action);
IMG_ERR NI_FUNC imgSessionTriggerDrive       (SESSION_ID sid,uInt32 trig_num,uInt32 trig_polarity,uInt32 trig_drive);
IMG_ERR NI_FUNC imgSessionTriggerRead        (SESSION_ID sid,uInt32 trig_num,uInt32 polarity,uInt32* status);
IMG_ERR NI_FUNC imgSessionWait               (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionWaitAqdone         (SESSION_ID sid);
IMG_ERR NI_FUNC imgSessionWaitSignal         (SESSION_ID sid,uInt32 signal,uInt32 signal_pol,uInt32 timeout);
IMG_ERR NI_FUNC imgSessionWaitSignalAsync    (SESSION_ID sid,uInt32 signal,uInt32 signal_pol,CALL_BACK_PTR funcptr, void* callback_data);
IMG_ERR NI_FUNC imgSessionWaitVblank         (SESSION_ID sid);
IMG_ERR NI_FUNC imgSetArrayPointerValue      (uInt32* pl, uInt32 index, uInt32* mglPointers);
IMG_ERR NI_FUNC imgSetAttribute              (uInt32 void_id, uInt32 type, uInt32 value);
IMG_ERR NI_FUNC imgSetBufferElement          (BUFLIST_ID bid, uInt32 elemement, uInt32 itemType, uInt32 itemValue);
IMG_ERR NI_FUNC imgSetCameraAttributeNumeric (SESSION_ID sid,Int8* attributeString,double newValueNumeric);
IMG_ERR NI_FUNC imgSetCameraAttributeString  (SESSION_ID sid,Int8* attributeString,Int8* newValueString);
IMG_ERR NI_FUNC imgShowError                 (IMG_ERR error, Int8* text);
IMG_ERR NI_FUNC imgShowErrorEx               (uInt32 void_id, IMG_ERR error, Int8* text);
IMG_ERR NI_FUNC imgSnap                      (SESSION_ID sid, void **bufAddr);
IMG_ERR NI_FUNC imgSnapArea                  (SESSION_ID sid, void **bufAddr,uInt32 top,uInt32 left, uInt32 height, uInt32 width,uInt32 rowBytes);
IMG_ERR NI_FUNC imgSnapAreaAsync             (SESSION_ID sid, void **bufAddr, BUFLIST_ID* returnbid,uInt32 top, uInt32 left, uInt32 height, uInt32 width, uInt32 rowBytes);
IMG_ERR NI_FUNC imgSnapAsync                 (SESSION_ID sid, BUFLIST_ID* returnbid,void **bufAddr);
IMG_ERR NI_FUNC imgWaitBuffComplete          (SESSION_ID sid);
IMG_ERR NI_FUNC imgWaitFrameDone             (SESSION_ID sid);
IMG_ERR NI_FUNC imgWaitFrameStart            (SESSION_ID sid);


#if defined(NIIMAQp)
   #include "NIIMAQp.h"
#endif


#if (defined(__cplusplus) || defined(__cplusplus__))
}
#endif


#endif   // __NIIMAQ_HEADER__


