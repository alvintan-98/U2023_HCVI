#ifndef _DSP_ERRORS_TABLE_R_H_
#define _DSP_ERRORS_TABLE_R_H_

/*-----------------------------------------------------------------------------
 * Name: errors_table_r.h
 *
 * Description:
 *	This file contains the text of all of the dsp library error
 *	messages.This file was created for the reentrant version of the
 *      dsp library. This file and errors.h must be kept in sync.
 *
 *-----------------------------------------------------------------------------
 */
#include "stddef.h"
#include "errors.h"

static const char *errTbl[MAX_DSP_ERRORS] = {
    /* error number: 0 */
    (char *) NULL,
    /* error number: 1 */
    (char *) NULL,
    /* error number: 2 */
    (char *) NULL,
    /* error number: 3 */
    (char *) NULL,
    /* error number: 4 */
    (char *) NULL,
    /* error number: 5 */
    (char *) NULL,
    /* error number: 6 */
    (char *) NULL,
    /* error number: 7 */
    (char *) NULL,
    /* error number: 8 */
    (char *) NULL,
    /* error number: 9 */
    (char *) NULL,
    /* error number: 10 */
    (char *) NULL,
    /* error number: 11 */
    (char *) NULL,
    /* error number: 12 */
    (char *) NULL,
    /* error number: 13 */
    (char *) NULL,
    /* error number: 14 */
    (char *) NULL,
    /* error number: 15 */
    (char *) NULL,
    /* error number: 16 */
    (char *) NULL,
    /* error number: 17 */
    (char *) NULL,
    /* error number: 18 */
    (char *) NULL,
    /* error number: 19 */
    (char *) NULL,
    /* error number: 20 */
    (char *) NULL,
    /* error number: 21 */
    (char *) NULL,
    /* error number: 22 */
    (char *) NULL,
    /* error number: 23 */
    (char *) NULL,
    /* error number: 24 */
    (char *) NULL,
    /* error number: 25 */
    (char *) NULL,
    /* error number: 26 */
    (char *) NULL,
    /* error number: 27 */
    (char *) NULL,
    /* error number: 28 */
    (char *) NULL,
    /* error number: 29 */
    (char *) NULL,
    /* error number: 30 */
    (char *) NULL,
    /* error number: 31 */
    (char *) NULL,
    /* error number: 32 */
    (char *) NULL,
    /* error number: 33 */
    (char *) NULL,
    /* error number: 34 */
    (char *) NULL,
    /* error number: 35 */
    (char *) NULL,
    /* error number: 36 */
    (char *) NULL,
    /* error number: 37 */
    (char *) NULL,
    /* error number: 38 */
    (char *) NULL,
    /* error number: 39 */
    (char *) NULL,
    /* error number: 40 */
    (char *) NULL,
    /* error number: 41 */
    (char *) NULL,
    /* error number: 42 */
    (char *) NULL,
    /* error number: 43 */
    (char *) NULL,
    /* error number: 44 */
    (char *) NULL,
    /* error number: 45 */
    (char *) NULL,
    /* error number: 46 */
    (char *) NULL,
    /* error number: 47 */
    (char *) NULL,
    /* error number: 48 */
    (char *) NULL,
    /* error number: 49 */
    (char *) NULL,
    /* error number: 50 */
    (char *) NULL,
    /* error number: 51 */
    (char *) NULL,
    /* error number: 52 */
    (char *) NULL,
    /* error number: 53 */
    (char *) NULL,
    /* error number: 54 */
    (char *) NULL,
    /* error number: 55 */
    (char *) NULL,
    /* error number: 56 */
    (char *) NULL,
    /* error number: 57 */
    (char *) NULL,
    /* error number: 58 */
    (char *) NULL,
    /* error number: 59 */
    (char *) NULL,
    /* error number: 60 */
    (char *) NULL,
    /* error number: 61 */
    (char *) NULL,
    /* error number: 62 */
    (char *) NULL,
    /* error number: 63 */
    (char *) NULL,
    /* error number: 64 */
    (char *) NULL,
    /* error number: 65 */
    (char *) NULL,
    /* error number: 66 */
    (char *) NULL,
    /* error number: 67 */
    (char *) NULL,
    /* error number: 68 */
    (char *) NULL,
    /* error number: 69 */
    (char *) NULL,
    /* error number: 70 */
    (char *) NULL,
    /* error number: 71 */
    (char *) NULL,
    /* error number: 72 */
    (char *) NULL,
    /* error number: 73 */
    (char *) NULL,
    /* error number: 74 */
    (char *) NULL,
    /* error number: 75 */
    (char *) NULL,
    /* error number: 76 */
    (char *) NULL,
    /* error number: 77 */
    (char *) NULL,
    /* error number: 78 */
    (char *) NULL,
    /* error number: 79 */
    (char *) NULL,
    /* error number: 80 */
    (char *) NULL,
    /* error number: 81 */
    (char *) NULL,
    /* error number: 82 */
    (char *) NULL,
    /* error number: 83 */
    (char *) NULL,
    /* error number: 84 */
    (char *) NULL,
    /* error number: 85 */
    (char *) NULL,
    /* error number: 86 */
    (char *) NULL,
    /* error number: 87 */
    (char *) NULL,
    /* error number: 88 */
    (char *) NULL,
    /* error number: 89 */
    (char *) NULL,
    /* error number: 90 */
    (char *) NULL,
    /* error number: 91 */
    (char *) NULL,
    /* error number: 92 */
    (char *) NULL,
    /* error number: 93 */
    (char *) NULL,
    /* error number: 94 */
    (char *) NULL,
    /* error number: 95 */
    (char *) NULL,
    /* error number: 96 */
    (char *) NULL,
    /* error number: 97 */
    (char *) NULL,
    /* error number: 98 */
    (char *) NULL,
    /* error number: 99 */
    (char *) NULL,
    /* error number: 100 */
    (char *) NULL,
    /* error number: 101: E_InsufficientMemory */
    "Cannot allocate dynamic memory",
    /* error number: 102: E_InvalidErrorNbr */
    "An invalid or out-of-range error, %d, nbr has been reported",
    /* error number: 103: E_NoCaptureMemory */
    "Unable to access capture processor memory.",
    /* error number: 104: E_NotCaptureProcessor */
    "Non capture processor pin(s) specified",
    /* error number: 105: E_WaveNameIsNull */
    "Cannot have NULL for waveform name",
    /* error number: 106: E_WaveExists */
    "Cannot create waveform that already exists",
    /* error number: 107 */
    (char *) NULL,
    /* error number: 108 */
    (char *) NULL,
    /* error number: 109 */
    (char *) NULL,
    /* error number: 110 */
    (char *) NULL,
    /* error number: 111: E_FailOpenInputAdifFile */
    "Cannot open input adif file: %s",
    /* error number: 112: E_FailOpenInputCPFile */
    "Cannot open input capture processor file: %s",
    /* error number: 113: E_FailOpenOutputAdifFile */
    "Cannot open output adif file: %s",
    /* error number: 114: E_FailOpenOutputSwavFile */
    "Cannot open output Swav file: %s", 
    /* error number: 115: E_FailOpenInputFile */
    "Cannot open input file: %s",
    /* error number: 116: E_FailReadAdifFile */
    "Error encountered in reading input adif file at location: %d",
    /* error number: 117: E_FailOpenOutputAwgFile */
    "Cannot open output awg file: %s",
    /* error number: 118: E_FailOpenInputAwgFile */
    "Cannot open input awg file: %s",
    /* error number: 119: E_FailToWriteCpxWfmToAwg */
    "Cannot write complex waveforms to the awg",
    /* error number: 120: E_BadFseek */
    "Bad fseek operation on a capture processor file",
    /* error number: 121: E_BadFread */
    "Bad fread operation in the capture processor file",
    /* error number: 122: E_FailParseAdifFile */
    "Cannot parse adif file",
    /* error number: 123: E_FailReadInputFile */
    "Cannot read input file",
    /* error number: 124: E_FailWriteAdifFile */
    "Cannot write to output adif file",
    /* error number: 125: E_FailWriteSwavFile */
    "Cannot write to output Swav file",
    /* error number: 126: E_FailFcloseAdifFile */
    "Cannot fclose adif file",
    /* error number: 127: E_AwavSyntaxError */
    "Syntax error in AWAV file: %s, line %d",
    /* error number: 128: E_InvalidErrorFilePointer */
    "Invalid file pointer for redirection of error messages,\ndefaulting to stderr",
    /* error number: 129: E_PrematureEof */
    "Premature end of file",
    /* error number: 130 */
    (char *) NULL,
    /* error number: 131: E_InputWfmsNotSameType */
    "Input waveforms must be of the same type",
    /* error number: 132: E_DestWfmNotRlongOrRrect */
    "Destination waveform type is not RLONG or RRECT",
    /* error number: 133: E_SourceWfmNotRlongOrRrect */
    "Source waveform is not of type RLONG or RRECT",
    /* error number: 134: E_WfmIsRlong */
    "The waveform type cannot be RLONG",
    /* error number: 135: E_WfmNotPolar */
    "The polar waveform must be of type POLAR",
    /* error number: 136: E_WfmNotRlong */
    "The waveform type must be RLONG",
    /* error number: 137: E_WfmNotRrect */
    "Waveform must be RRECT",
    /* error number: 138: E_InputWfmNotRrect */
    "Input waveform must be RRECT",
    /* error number: 139: E_InputWfmsNotRrect */
    "Input waveforms must be RRECT",
    /* error number: 140: E_OutputWfmsNotSameType */
    "Output waveform must be the same type as the input wave",
    /* error number: 141: E_OutputWfmsNotCrect */
    "Output waveforms must be CRECT",
    /* error number: 142: E_OutputWfmsNotCrectOrPolar */
    "Output waveforms must be CRECT or POLAR",
    /* error number: 143: E_OutputWfmsNotRrect */
    "The output waveforms must be RRECT",
    /* error number: 144: E_WfmsNotCrect */
    "Both input and output waveforms must be CRECT",
    /* error number: 145: E_WfmsNotRrect */
    "All waveforms must be RRECT",
    /* error number: 146: E_WfmsNotSameType */
    "All waveforms must be the same type",
    /* error number: 147: E_InputWfmsNotCrectOrPolar */
    "Input waveforms must be CRECT or POLAR",
    /* error number: 148: E_RectangWfmNotCrect */
    "The rectangular waveform must be of type CRECT",
    /* error number: 149: E_InputWfmNotCrect */
    "Input waveform must be CRECT",
    /* error number: 150: E_OutputWfmNotRrect */
    "Output waveform must be RRECT",
    /* error number: 151: E_HistoSizeNotMultipleOf2 */
    "The histogram size must be a multiple of 2, representing the number of bits of the ADC",
    /* error number: 152: E_InvalidWfType */
    "Invalid waveform type",
    /* error number: 153: E_IncompatableTypes */
    "Waveform types not compatable for this function.",
    /* error number: 154: E_OutputWfmsNotRrectNotNull */
    "The output waveforms must be RRECT or NULL",
    /* error number: 155: E_InputWfmsDiffXunits */
    "Input waveforms have different X-units",
    /* error number: 156: E_InputWfmsDiffYunits */
    "Input waveforms have different Y-units",
    /* error number: 157: E_InputWfmsDiffPhunits */
    "Input waveforms have different Phase-units",
    /* error number: 158 */
    (char *) NULL,
    /* error number: 159 */
    (char *) NULL,
    /* error number: 160 */
    (char *) NULL,
    /* error number: 161: E_SourceDestWfmsDiffSizes */
    "Source and destination waveforms must be same size",
    /* error number: 162: E_InputWfmsDiffSizes */
    "Input waveforms must be the same size",
    /* error number: 163: E_OutputWfmLTInputWfmSize */
    "The output waveform must be as large as the input",
    /* error number: 164: E_OutputWfmSizeLT3 */
    "The length of the output waveform must be at least three",
    /* error number: 165: E_OutputWfmToSmall */
    "Output waveform length not big enough to hold interpolated data",
    /* error number: 166: E_WfmSizeLT2 */
    "Attempt to create waveform with size less than 2",
    /* error number: 167: E_WfmSizeLT3 */
    "The length of each waveform must be at least three",
    /* error number: 168: E_WfmSizeLT4 */
    "The waveform lengths must be greater than or equal to four",
    /* error number: 169: E_TimeWfmSizeLT8 */
     "Length of time waveform is not greater than or equal to 8",
    /* error number: 170: E_WfmSizeLTOne */
    "The size of the waveform is less than one",
    /* error number: 171: E_WfmSizeToSmall */
    "The waveform is too small",
    /* error number: 172: E_WfmsHaveDiffLength */
    "Both waveforms must be of equal length",
    /* error number: 173: E_BadFreqWfmLength */
    "Length of frequency waveform not correct",
    /* error number: 174: E_BadFreqWfmsLength */
    "Length of frequency waveforms not correct",
    /* error number: 175: E_ExtFreqWfmToSmall */
    "Extremal frequency waveform not long enough to hold results",
    /* error number: 176: E_ImpulseResponseWfmToSmall */
    "Impulse response waveform not long enough to hold results",
    /* error number: 177: E_OutputLTInputWfm */
    "Output waveform must be at least as large as the input",
    /* error number: 178: E_WfsHaveDiffSizes */
    "Not all waveforms have the same size",
    /* error number: 179: E_InputWfToSmall */
    "The input waveform is too small",
    /* error number: 180 */
    (char *) NULL,
    /* error number: 181: E_ArrayDataNull */
    "The pointer to the array data is NULL",
    /* error number: 182: E_InterleaveFactorLTOne */
    "The interleaveFactor is less than one",
    /* error number: 183: E_DestWfmNull */
    "Destination waveform address is NULL",
    /* error number: 184: E_InputOutputSameWfm */
    "Input and output must be different waveforms",
    /* error number: 185: E_InputWfmsDiffOffsets */
    "Input waveforms do not have the same offset",
    /* error number: 186: E_InputWfmsDiffScales */
    "Input waveforms do not have the same scale",
    /* error number: 187: E_NbrSubsequentWfmsNeg */
    "The number of subsequent waveforms is less than zero",
    /* error number: 188: E_PrevWfmIsItself */
    "The waveform's previous waveform is itself",
    /* error number: 189: E_SourceDestWfmNull */
    "Source or destination waveform is NULL",
    /* error number: 190: E_SrcWfmNotModInterleaveFact */
    "Source waveform size not evenly divisible by interleaveFactor",
    /* error number: 191: E_SubWfmOutsideOrigWfm */
    "The waveform array is not within the bounds of the original array",
    /* error number: 192: E_SubsequentWfmsExist */
     "Cannot delete waveform, there are subsequent waveforms",
    /* error number: 193: E_WfmNull */
    "The pointer to the waveform is NULL",
    /* error number: 194: E_OffsetNotModInterleaveFact */
    "Offset not evenly divisible by interleaveFactor",
    /* error number: 195: E_OffsetLTZero */
    "The offset is less than zero",
    /* error number: 196: E_InterleaveFactorGT32 */
    "The interleaveFactor is greater than 32",
    /* error number: 197: E_InvalidHandle */
    "Invalid handle",
    /* error number: 198: E_LengthLTOne */
    "The length is less than one",
    /* error number: 199: E_BeyondEndOfMemory */
    "Specified offset and length go past the end of memory",
    /* error number: 200 */
    (char *) NULL,
    /* error number: 201: E_NotUpperCase */
    "Identifier character was not upper case",
    /* error number: 202: E_LabelTooLong */
    "Label was more than 12 characters in length",
    /* error number: 203: E_StringTooLong */
    "String was more than 255 characters in length",
    /* error number: 204: E_NumberTooBig */
    "Integer value too large for Integer size",
    /* error number: 205: E_NumberTooSmall */
    "Integer value too small for Integer size",
    /* error number: 206: E_IncorrectNumberBase */
     "Number base wasn't H [16], Q [8], or B [2]",
    /* error number: 207: E_NotHexDigit */
    "Not a hex digit",
    /* error number: 208: E_BadDigitCount */
    "Bad digit count in block response data",
    /* error number: 209: E_ExponentTooBig */
    "Exponent too large in real number",
    /* error number: 210: E_ExponentTooSmall */
     "Exponent too small in real number",
    /* error number: 211: E_TokenExpected */
     "Token expected: %d",
    /* error number: 212 */
    (char *) NULL,
    /* error number: 213 */
    (char *) NULL,
    /* error number: 214 */
    (char *) NULL,
    /* error number: 215 */
    (char *) NULL,
    /* error number: 216 */
    (char *) NULL,
    /* error number: 217 */
    (char *) NULL,
    /* error number: 218 */
    (char *) NULL,
    /* error number: 219 */
    (char *) NULL,
    /* error number: 220 */
    (char *) NULL,
    /* error number: 221: E_HashTableOverflow */
    "Too many labels",
    /* error number: 222: E_ImpDimTableOverflow */
    "Too many implicit dimensions",
    /* error number: 223: E_ExpDimTableOverflow */
    "Too many explicit dimensions",
    /* error number: 224 */
    (char *) NULL,
    /* error number: 225 */
    (char *) NULL,
    /* error number: 226 */
    (char *) NULL,
    /* error number: 227 */
    (char *) NULL,
    /* error number: 228 */
    (char *) NULL,
    /* error number: 229 */
    (char *) NULL,
    /* error number: 230 */
    (char *) NULL,
    /* error number: 231: E_NotExtendedNumeric */
    "Not an extended numeric value",
    /* error number: 232: E_NotNumeric */
    "Not a numeric token",
    /* error number: 233: E_NotNR1 */
    "Not an integer numeric value",
    /* error number: 234: E_NotPosNumVal */
     "Numeric value was not positive",
    /* error number: 235: E_NotPosNR1Val */
     "Integer value was not positive",
    /* error number: 236: E_NotCorrectType */
    "TYPE must be IMP[PLICT] or EXP[LICIT]",
    /* error number: 237: E_NotCorrectFormat */
    "Invalid FORMAT value",
    /* error number: 238: E_DuplicateDimensions */
    "Non-unique DIMENSION block labels",
    /* error number: 239: E_BadSetValue */
    "keyword value not in set",
    /* error number: 240: E_TooManyValues */
    "Too many values in VALUES block",
    /* error number: 241: E_BadYear */
    "Bad year field IN DATE block",
    /* error number: 242: E_BadMonth */
    "Bad month field IN DATE block",
    /* error number: 243: E_BadDay */
    "Bad day field IN DATE block",
    /* error number: 244: E_BadHour */
    "Bad hours field IN TIME block",
    /* error number: 245: E_BadMinute */
    "Bad minutes field IN TIME block",
    /* error number: 246: E_BadSecond */
    "Bad seconds IN TIME block",
    /* error number: 247: E_BadExplicitDim */
    "Inconsistent size in explicit dimensions",
    /* error number: 248: E_BadImplicitDim */
    "Inconsistent size in implicit dimensions",
    /* error number: 249: E_CanNotFindDims */
    "Can't calculate dimensions",
    /* error number: 250: E_DuplicateTrace */
    "Non-unique TRACE block labels",
    /* error number: 251: E_BadDEPENDENTLabel */
    "Bad LABEL field in DEPENDENT block",
    /* error number: 252: E_BadINDEPENDENTLabel */
    "Bad LABEL field in INDEPENDENT block",
    /* error number: 253: E_NotImpDimension */
    "Independent dimension not implicit",
    /* error number: 254: E_DuplicateView */
    "Non-unique VIEW  block labels",
    /* error number: 255: E_NotTraceLabel */
    "Not an existing TRACE block label",
    /* error number: 256: E_NotDimensionLabel */
    "Not an exisiting DIMENSION block label",
    /* error number: 257: E_BadViewType */
    "Bad or missing 'type block' in VIEW block",
    /* error number: 258: E_NotNonNegNumVal */
    "Numeric value was not non-negative",
    /* error number: 259: E_LabelRequired */
     "A Label value is required",
    /* error number: 260: E_String8ValueRequired */
    "String8 value required",
    /* error number: 261: E_String32ValueRequired */
    "String32 value required",
    /* error number: 262: E_IncorrectVersionNum */
    "Incorrect version number",
    /* error number: 263: E_DuplicateData */
    "Non-unique DATA block labels",
    /* error number: 264: E_DuplicatePulse */
    "Non-unique PULSE block labels",
    /* error number: 265: E_DuplicateSine */
    "Non-unique SINE block labels",
    /* error number: 266: E_DuplicateStatistics */
    "Non-unique STATISTICS block labels",
    /* error number: 267: E_DuplicateMeasurement */
    "Non-unique MEASUREMENTS block labels",
    /* error number: 268: E_TwoDimTraceRequired */
    "Two dimensional trace required",
    /* error number: 269: E_CRCSumcheck */
    "CRC checksum disagreement",
    /* error number: 270: E_PreVersion1Syntax */
    "Version 1 syntax error",
    /* error number: 271: E_SUM8IsPreVersion1 */
    "SUM8 checktype is not a Version 1 checktype",
    /* error number: 272 */
    (char *) NULL,
    /* error number: 273 */
    (char *) NULL,
    /* error number: 274 */
    (char *) NULL,
    /* error number: 275 */
    (char *) NULL,
    /* error number: 276 */
    (char *) NULL,
    /* error number: 277 */
    (char *) NULL,
    /* error number: 278 */
    (char *) NULL,
    /* error number: 279 */
    (char *) NULL,
    /* error number: 280 */
    (char *) NULL,
    /* error number: 281 */
    (char *) NULL,
    /* error number: 282 */
    (char *) NULL,
    /* error number: 283 */
    (char *) NULL,
    /* error number: 284 */
    (char *) NULL,
    /* error number: 285 */
    (char *) NULL,
    /* error number: 286 */
    (char *) NULL,
    /* error number: 287 */
    (char *) NULL,
    /* error number: 288 */
    (char *) NULL,
    /* error number: 289 */
    (char *) NULL,
    /* error number: 290 */
    (char *) NULL,
    /* error number: 291 */
    (char *) NULL,
    /* error number: 292 */
    (char *) NULL,
    /* error number: 293 */
    (char *) NULL,
    /* error number: 294 */
    (char *) NULL,
    /* error number: 295 */
    (char *) NULL,
    /* error number: 296 */
    (char *) NULL,
    /* error number: 297 */
    (char *) NULL,
    /* error number: 298 */
    (char *) NULL,
    /* error number: 299 */
    (char *) NULL,
    /* error number: 300 */
    (char *) NULL,
    /* error number: 301: E_BadFilterType */
    "Unknown filter type specification",
    /* error number: 302: E_BadFreq1Freq2 */
    "Difference between f1 and f2 must be greater than sampling frequency/total samples",
    /* error number: 303: E_BadWindowSpec */
    "Undefined window function specifier",
    /* error number: 304: E_BaseOneUsed */
    "Base of 1 used.  Log of base 1 is undefined",
    /* error number: 305: E_BaseZeroUsed */
    "Base of 0 used.  Log of base 0 is undefined",
    /* error number: 306: E_BcdOutOfRange */
    "Unencoded BCD value is greater than 99,999,999",
    /* error number: 307: E_CountLTOne */
    "Count must be at least 1",
    /* error number: 308: E_DataFreqLTOne */
    "Requested data frequency should be at least 1",
    /* error number: 309: E_DecimationFactorOutOfRange */
    "Decimation factor is <= 0 or greater than the input waveform length",
    /* error number: 310: E_DimensionSizeOutOfRange */
    "Indeterminate dimension size not supported",
    /* error number: 311: E_EndSubscriptOutOfRange */
    "Ending subscript out of range",
    /* error number: 312: E_EoaAlgorithmUsed */
    "End-of-array algorithm was used to compute cross point.\nValue may be inaccurate",
    /* error number: 313: E_EqFirFailToConverge */
    "Failure to converge.  Probable cause is machine rounding error.\nThe impulse response may be correct, check by examining the frequency response",
    /* error number: 314: E_FilterBandOutOfRange */
    "Filter band not in the range of 0 <= band <= 0.5,\nor lower edge is not less than upper edge",
    /* error number: 315: E_FilterBandsOverlap */
    "Filter bands overlap each other",
    /* error number: 316: E_FilterLenLEInterpFact */
    "Filter length less than or equal to interpolation factor",
    /* error number: 317: E_FilterLengthLT2 */
    "Filter length must be greater than 1",
    /* error number: 318: E_FirstDataItemLTOne */
    "First data item number should be at least 1",
    /* error number: 319: E_FirstDerivativeNotSet */
    "First Derivative not set at end points",
    /* error number: 320: E_FreqBelowFund */
    "Frequency below fundamental",
    /* error number: 321: E_FundFreqBinNotFound */
    "Cannot find the fundamental frequency bin",
    /* error number: 322: E_HighFreqOutOfRange */
    "High frequency out of range",
    /* error number: 323: E_HighTrigNotGTLowTrig */
    "High trigger must be > low trigger",
    /* error number: 324: E_IdxNbrsOutOfRange */
    "The index numbers do not define a proper zone of the waveform",
    /* error number: 325: E_IdxValuesOutOfRange */
    "One(or both) index values out of range",
    /* error number: 326: E_InputAllZeros */
    "Input all zeros, output set to all ones",
    /* error number: 327: E_InterpFactorLT2 */
    "The interpolation factor is less than 2. It should be at least 2",
    /* error number: 328: E_InvalidAliasedHarmonic */
    "Aliased harmonic coinsides with DC, fundamental or another harmonic",
    /* error number: 329: E_InvalidConversion */
    "An invalid conversion has been specified",
    /* error number: 330: E_InvalidDataType */
    "Invalid input data type specified",
    /* error number: 331: E_InvalidSearchDirection */
    "Invalid search direction, set to DIR_RIGHT",
    /* error number: 332: E_InvalidWfmType*/
    "Invalid waveform type",
    /* error number: 333: E_LengthOutOfRange */
    "Length is less than 1 or greater than bits per word",
    /* error number: 334: E_LowFreqOutOfRange*/
    "Low frequency out of range",
    /* error number: 335: E_MatriciesHaveDiffSizes*/
    "Matrices are different sizes",
    /* error number: 336: E_MatriciesHaveDiffTypes*/
    "Matrices are different types",
    /* error number: 337: E_NbrCrossingsLTOne*/
    "The number of crossings to be located is less than than one",
    /* error number: 338: E_NbrFilterBandsOutOfRange*/
    "Number of filter bands out of range",
    /* error number: 339: E_NbrHarmLTNegOne*/
    "The user specified number of harmonics is less than -1",
    /* error number: 340: E_NbrSamplesSetToOne*/
    "The number of samples that must stay crossed is less than\nor equal to 0. Set to 1",
    /* error number: 341: E_NegativeBase*/
    "Negative base--the absolute value of the base will be used",
    /* error number: 342: E_NoDataUsedFromFile */
    "No data will be used from the file",
    /* error number: 343: E_NoNoiseBins*/
    "There are no noise bins",
    /* error number: 344: E_NormTransWidthOutOfRange*/
    "The normalized transition width must be >= 0.0 and <= 0.5",
    /* error number: 345: E_OnesCompOutOfRange*/
    "Unencoded ones complement value is zero",
    /* error number: 346: E_PassFreqOutOfRange*/
    "Pass frequency out of range",
    /* error number: 347: E_SamplingFreqOutOfRange*/
    "Sampling frequency out of range",
    /* error number: 348: E_SearchDirSetToLeft*/
    "Search starting value is end of array or has been defaulted to end of array,\nand search direction is DIR_RIGHT. The search direction is set to DIR_LEFT",
    /* error number: 349: E_SearchDirSetToRight*/
    "Search starting value is 0 or has been defaulted to 0, and search\ndirection is DIR_LEFT.  The search direction is set to DIR_RIGHT",
    /* error number: 350: E_SearchStartValueSetToEoa*/
    "Search starting value is greater than array length.\nSet to end of array",
    /* error number: 351: E_SearchStartValueSetToZero */
    "Search starting value is < 0. Set to 0",
    /* error number: 352: E_SignMagOutOfRange */
    "Unencoded sign magnitude value is zero",
    /* error number: 353: E_SignalNotSettled */
    "Signal not settled",
    /* error number: 354: E_SincInterpFilterLenLT3 */
    "Length of SINC interpolation filter was less than 3",
    /* error number: 355: E_SincInterpFilterLenNotOdd */
    "Length of SINC interpolation filter was even. Decremented by 1",
    /* error number: 356: E_SineCurveFitDiverging */
    "Sine curve fit is diverging",
    /* error number: 357: E_SourceArrayNull */
    "The pointer to the source array is NULL",
    /* error number: 358: E_StartFreqToHigh */
    "StartFreq higher than wave scale, using FFT instead",
    /* error number: 359: E_StartSubscriptOutOfRange */
    "Starting subscript out of range",
    /* error number: 360: E_SteadyStateIdxOutOfRange */
    "Steady state index out of range",
    /* error number: 361: E_TransWidthAndRippleNonZero */
    "Either the transition width or the ripple must be zero",
    /* error number: 362: E_TransWidthAndRippleZero */
    "Either the transition width or the ripple must be non-zero",
    /* error number: 363: E_Trig1InWave1NotFound */
    "Cannot find trigger1 in wave1",
    /* error number: 364: E_Trig1InWaveNotFound */
    "Cannot find trigger1 in wave",
    /* error number: 365: E_Trig2InWave2NotFound */
    "Cannot find trigger2 in wave2",
    /* error number: 366: E_Trig2InWaveNotFound */
    "Cannot find trigger2 in wave",
    /* error number: 367: E_TrigInWaveNotFound */
    "Cannot find trigger in wave",
    /* error number: 368: E_TrigNotFound */
    "Trigger point not found",
    /* error number: 369: E_UndefinedEoaa */
    "Undefined end of array algorithm specifier (defaulting to EA_REPEAT)",
    /* error number: 370: E_ValueWithinDeltaNotFound */
    "Cannot calculate undershoot for value within delta",
    /* error number: 371: E_XValueOutOfRange */
    "X value is outside range of waveform",
    /* error number: 372: E_NbrAwgDataPointsOutOfRange */
    "Not enough data points for a minimum size awg file",
    /* error number: 373: E_NbrAwgDataPointsNotModulo8 */
    "An awg file requires a modulo-8 number of data points",
    /* error number: 374: E_FloatingPointException */
    "Floating-point exception error detected",
    /* error number: 375: E_DivideByZero */
    "Divide by zero occurred",
    /* error number: 376: E_LogOfZeroOrNegValue */
    "Log of zero or negative value attempted",
    /* error number: 377: E_SqrtOfNegValue */
    "Sqrt of negative value attempted - absolute value used",
    /* error number: 378: E_WaveTypeAndCompInconsistant */
    "The wfm type is inconsistent with the wfm component",
    /* error number: 379: E_NbrBitsOutOfRange */
    "The number of bits is less than one or greater than 32",
    /* error number: 380: E_MorNisZero */
    "'m' or 'n' is zero",
    /* error number: 381: E_SamplesPerChannelLTTwo */
    "Number of samples per channel must be greater than or equal to two",
    /* error number: 382: E_NegNbrExpNotInt */
    "Attempt to take a non-integer power of a negative number",
    /* error number: 383: E_Diagnostics */
    "Diagnostics: %s",
    /* error number: 384: E_FailOpenWavFile */
    "Cannot open wav file: %s",
    /* error number: 385: E_WaveTypeBad */
    "Bad Waveform type",
    /* error number: 386: E_BegIdxValOutOfRange */
    "Beginning index value is out of range",
    /* error number: 387: E_EndIdxValOutOfRange */
    "Ending index value is out of range",
    /* error number: 388: E_BegIdxGTEndIdx */
    "Beginning index value is greater than ending index value",
    /* error number: 389: E_NumberSamplesLTOne */
    "Number of samples specified is less than one",
    /* error number: 390: E_FrameLTOne */
    "Parallel frame specified is less than one",
    /* error number: 391: E_PositionOutOfRange */
    "Position must specify at least one bit between bit 0\nand bit 20",
    /* error number: 392: E_DestWfmArrayNull */
    "Pointer to array of destination waveforms is NULL",
    /* error number: 393: E_TooManySamples */
    "Number of samples specified is greater than number\nof data points in waveform",
    /* error number: 394: E_FrameTooLarge */
    "Parallel frame specified is too large for output\nwaveform type",
    /* error number: 395: E_WfmCountMismatch */
    "Waveform count does not match number of bits in position",
    /* error number: 396: E_SrcWfmArrayNull */
    "Pointer to array of source waveforms is NULL",
    /* error number: 397: E_SizeMismatch */
    "Waveforms with different sizes specified",
    /* error number: 398: E_MULawBitCountError */
    "Mu-Law and A-Law conversions must have bit count of eight",
    /* error number: 399: E_NbrSegsLTOne */
    "The number of segments is less than one",
    /* error number: 400: E_InvalidHistoType */
    "An invalid histogram type has been specified",
    /* error number: 401: E_HistoIdxOutOfRange */
    "An index into a histogram is out of range",
    /* error number: 402: E_HistoOverflow */
    "A histogram has overflowed",
    /* error number: 403: E_NbrAveragesLTOne */
    "The number of averages is less than one",
    /* error number: 404: E_NegHistoBin */
    "Negative histogram bin encountered",
    /* error number: 405: E_SampleCountLTOne */
    "The sample count is less than one",
    /* error number: 406: E_InvalidHistoCount */
    "The histogram count is invalid",
    /* error number: 407: E_SineCurveFitNotConverging */
    "Sine curve fit is not converging",
    /* error number: 408: E_ScaleOutOfRange */
    "Scale factor must be between 0.0 and 1.0",
    /* error number: 409: E_OffsetOutOfRange */
    "Offset must be between -1.0 and +1.0",
    /* error number: 410: E_WfValOutOfRange */
    "Data value out of range (invalid scale and offset)",
    /* error number: 411: E_NegativeMagnitude */
    "A negative magnitude value was encountered in a POLAR waveform; positive magnitude value assumed",
    /* error number: 412: E_NumCyclesLT1 */
    "Number of cycles < 1 (defaulting to 1).",
    /* error number: 413: E_OffsetAfterEnd */
    "Offset after end of waveform.",
    /* error number: 414: E_NoTransitions */
    "No transition found.",
    /* error number: 415: E_OneTransition */
    "Only one transition found.",
    /* error number: 416: E_FewerCycles */
    "Didn't find requested number of cycles.",
    /* error number: 417: E_MultiBytePosition */
    "Position must be 0 or a power of 2.",
    /* error number: 418: E_Input1OutputWfmsDiffSizes */
    "The output waveform must be the same size as the first input waveform",
    /* error number: 419: E_BadBinNumber */
    "Bin number negative or too large",
    /* error number: 420: E_BadBWLimit */
    "Band width limit out of range; output waveforms will show full frequency range",
    /* error number: 421: E_MaskOverlap */
    "Overlapping masks found in mask array",
    /* error number: 422: E_ZeroMask */
    "Zero mask found in mask array",
    /* error number: 423: E_FundamentalBinLTZero */
    "Fundamental bin number less than zero",
    /* error number: 424: E_HistExceedCpRange */
    "INL histogram weighted sample count exceeds CP range",
    /* error number: 425: E_IdxOutsideWf */
    "Index outside of waveform array",
    /* error number: 426: E_WindowGTWf */
    "First window goes past end of input wf",
    /* error number: 427: E_ScaleLEZero */
    "Input wf scale is less than or equal to zero",
    /* error number: 428: E_StartLTZero */
    "Start less than zero",
    /* error number: 429: E_WindowLTScale */
    "Window size is less than wave scale",
    /* error number: 430: E_StepLTScale */
    "Step size is less than wave scale",
    /* error number: 431: E_PhaseOutOfRange */
    "Phase must be from -2PI to +2PI",
    /* error number: 432: E_PointerNull */
    "Pointer to required parameter is NULL.",
    /* error number: 433: E_OutputAllNull */
    "At least one output must be non-NULL.",
    /* error number: 434: E_DataLossWarning */
    "Data loss in reordered output because the number of samples and the number\nof output cycles share a common factor not shared with number of input cycles.",
    /* error number: 435: E_InCyclesInvalid */
    "Input cycle count is equal to zero",
    /* error number: 436: E_ReorderWfArchaicPointer */
    "reorder_wf() no longer calculates idx_start and idx_incr, no value is stored.",
    /* error number: 437: E_PhaseRedundancy */
    "Phase redundancy in input data because the number of \nsamples and the number of input cycles share a common factor not shared with \nnumber of output cycles.  The number of output cycles generated is a multiple \nof the requested number.",
    /* error number: 438: E_InvalidAwgFileVersion */
    "AWG file version must be \"0 1 0\" or \"0 2 0\"",
    /* error number: 439: E_AwgInvalidRange */
    "AWG file maxval must be greater than or equal to minval",
    /* error number: 440: E_AwgInvalidCodeRange */
    "AWG file maxcode must be at least 2 greater than mincode",
    /* error number: 441: E_AwgFileSyntax */
    "AWG file syntax error: %s",
    /* error number: 442: E_EventWaitTimeout */
    "Wait for event time out occured",
    /* error number: 443: E_InvalidTimeoutValue */
    "Time out less than or equal zero",
    /* error number: 444: E_AhiloLTOne */
    "Ahilo is less than one",
    /* error number: 445: E_NconstLTAhilo */
    "Nconst is less than ahilo",
    /* error number: 446: E_StepLT2NconstPlusOne */
    "Step is less than (2*nconst+1)",
    /* error number: 447: E_RemainSamplesGTWaveSize */
    "Number samples to remain on other side of threshold for valid crossing is > waveform size",
    /* error number: 448: E_StepLTWindow */
    "Step size is less than window size",
    /* error number: 449: E_LowerGTUpperClip */
    "A 'lower' clipping value is greater than an 'upper' clipping value",
    /* error number: 450: E_InvalidWfComponent */
    "The waveform component is invalid",
    /* error number: 451: E_ArrayPtrDataNull */
    "CP INTERNAL ERROR: The pointer parameter to the array data is NULL",
    /* error number: 452: E_ResponseMsgLength */
    "CP INTERNAL ERROR: Response message length overrun",
    /* error number: 453: E_ExceedNumHandles */
    "CP INTERNAL ERROR: Exceeded number of available handles",
    /* error number: 454: E_ExceedNumParams */
    "CP INTERNAL ERROR: Exceeded number of available parameters",
    /* error number: 455: E_IllegalIoParamType */
    "CP INTERNAL ERROR: Illegal I/O parameter type",
    /* error number: 456: E_BadParamType */
    "CP INTERNAL ERROR: Bad parameter type sent",
    /* error number: 457: E_BadParamIoIndicator */
    "CP INTERNAL ERROR: Bad parameter I/O indicator",
    /* error number: 458: E_UnableToExecute */
    "CP ERROR: Remote DSP function not supported on CP1",
    /* error number: 459: E_IllegalReturnType */
    "CP INTERNAL ERROR: Illegal remote function return type", 
    /* error number: 460: E_UnknownReturnType */
    "CP INTERNAL ERROR: Unknown remote function return type",
    /* error number: 461 */
    (char *) NULL,
    /* error number: 462 */
    (char *) NULL,
    /* error number: 463 */
    (char *) NULL,
    /* error number: 464 */
    (char *) NULL,
    /* error number: 465 */
    (char *) NULL,
    /* error number: 466 */
    (char *) NULL,
    /* error number: 467 */
    (char *) NULL,
    /* error number: 468 */
    (char *) NULL,
    /* error number: 469 */
    (char *) NULL,
    /* error number: 470 */
    (char *) NULL,
    /* error number: 471 */
    (char *) NULL,
    /* error number: 472 */
    (char *) NULL,
    /* error number: 473 */
    (char *) NULL,
    /* error number: 474 */
    (char *) NULL,
    /* error number: 475 */
    (char *) NULL,
    /* error number: 476 */
    (char *) NULL,
    /* error number: 477 */
    (char *) NULL,
    /* error number: 478 */
    (char *) NULL,
    /* error number: 479 */
    (char *) NULL,
    /* error number: 480 */
    (char *) NULL,
    /* error number: 481 */
    (char *) NULL,
    /* error number: 482 */
    (char *) NULL,
    /* error number: 483 */
    (char *) NULL,
    /* error number: 484 */
    (char *) NULL,
    /* error number: 485 */
    (char *) NULL,
    /* error number: 486 */
    (char *) NULL,
    /* error number: 487 */
    (char *) NULL,
    /* error number: 488 */
    (char *) NULL,
    /* error number: 489 */
    (char *) NULL,
    /* error number: 490 */
    (char *) NULL,
    /* error number: 491 */
    (char *) NULL,
    /* error number: 492 */
    (char *) NULL,
    /* error number: 493 */
    (char *) NULL,
    /* error number: 494 */
    (char *) NULL,
    /* error number: 495 */
    (char *) NULL,
    /* error number: 496 */
    (char *) NULL,
    /* error number: 497 */
    (char *) NULL,
    /* error number: 498 */
    (char *) NULL,
    /* error number: 499 */
    (char *) NULL,
    /* error number: 500: E_LeftIndexOutside */
    "Left search index outside array bounds",
    /* error number: 501: E_RightIndexOutside */
    "Right search index outside array bounds",
    /* error number: 502: E_RightIndexLELeftIndex */
    "Right search index is less than or equal to\nleft search index",
    /* error number: 503: E_PulseReferenceOutside */
    "The index at which to calculate the pulse reference\nlevel is outside array bounds",
    /* error number: 504: E_PulseReferenceInsidePulse */
    "The index at which to calculate the pulse reference level\nis within the pulse area",
    /* error number: 505: E_NumberAveLTOne */
    "The parameter required for averaging the pulse amplitude and reference level was less than 1, set to 1",
    /* error number: 506: E_PulseAveIntoTrans */
    "The pulse amplitude may be inaccurate since the averaging area extended into the pulse transition region",
    /* error number: 507: E_EOAAAmplitudeUsed */
    "The end-of-array algorithm was used to calculate the pulse amplitude",
    /* error number: 508: E_InvalidCrossParam */
    "The parameter required to validate cross points was less than 1, set to 1",
    /* error number: 509: E_InvalidPulseParam */
    "The proximal, mesial, and distal fractions are inconsistent, default values are being used",
    /* error number: 510: E_BadPulse */
    "Insufficient edge information to define pulse",
    /* error number: 511: E_PulseSampleCountLTZero */
    "The number of waveform samples that must stay above or below the calculated level was less than or equal to zero, it has been set to 1",
    /* error number: 512: E_NoDutyFactor */
    "There was insufficient data to determine the duty factor of the input waveform",
    /* error number: 513: E_DutyFactorCrossOutsideRight */
    "At least one of the crossing points used to determine the duty factor is beyond the rightmost array index",
    /* error number: 514: E_DutyFactorCrossOutsideLeft */
    "At least one of the crossing points used to determine the duty factor is before the leftmost array index",
    /* error number: 515: E_PulseAllOutputNull */
    "At least one output location must be non-NULL",
    /* error number: 516: E_Pulse50percentLTOne */
    "The parameter specified for minimum consecutive number of elements beyond the 50% level was less than 1, set to 1.",
    /* error number: 517: E_PulseAboveBelowLEZero */
    "The number of waveform samples that must stay above or below the calculated level was less than or equal to zero, it has been set to 1",
    /* error number: 518: E_NoFrequency */
    "There was insufficient data to determine the frequency of the input waveform",
    /* error number: 519: E_FrequencyCrossOutsideRight */
    "At least one of the crossing points used to determine the frequency is beyond the rightmost array index",
    /* error number: 520: E_FrequencyCrossOutsideLeft */
    "At least one of the crossing points used to determine the frequency is before the leftmost array index",
    /* error number: 521: E_PulseAmplitudeZero */
    "Amplitude is zero--can't make histogram",
    /* error number: 522: E_NoTwoPeaks */
    "Cannot find two distinct peaks in histogram",
    /* error number: 523: E_EOAACrossUsed */
    "End-of-array algorithm used to compute cross point, value may be inaccurate",
    /* error number: 524: E_InvalidHistType */
    "Specified type of histogram evaluation unknown--MODE used",
    /* error number: 525: E_PulseHiLowHist */
    "Error in calculation of high and low states in histogram",
    /* error number: 526: E_EndPointRepeat */
    "End point of waveform was used repeatedly for interpolation, values may be inaccurate",
    /* error number: 527: E_PulseCenterNotFound */
    "The pulse center(s) could not be located; the pulse top and bottom values have been calculated as the maximum and minimum waveform values",
    /* error number: 528: E_NoPeriod */
    "There was insufficient data to determine the period of the input waveform",
    /* error number: 529: E_PeroidCrossOutsideRight */
    "At least one of the crossing points used to determine the period is beyond the rightmost array index",
    /* error number: 530: E_PeroidCrossOutsideLeft */
    "At least one of the crossing points used to determine the period is before the leftmost array index",
    /* error number: 531: E_InvalidFraction */
    "Fraction less than zero or greater than one",
    /* error number: 532: E_PulseNotFound */
    "No pulse beyond specified amplitude in specified interval",
    /* error number: 533: E_PulseEndNotFound */
    "End of pulse not found in specified interval, end of interval assumed",
    /* error number: 534: E_PulsePeakNotFound */
    "Peak of pulse not found",
    /* error number: 535: E_EOAAParabolaUsed */
    "End of array algorithm used to compute one element for parabola fitting, result may not be accurate",
    /* error number: 536: E_ProximalNotFound */
    "No proximal point in interval specified",
    /* error number: 537: E_DistalNotFound */
    "No distal point in interval specified",
    /* error number: 538: E_PulseBinsLTThree */
    "Number of bins set to a number less than 3",
    /* error number: 539: E_DelSysMkrType */
    "Attempt to remove a 'system' marker type",
    /* error number: 540: E_MkrTypeNotFound */
    "Marker type does not exist",
    /* error number: 541: E_MkrListNull */
    "A marker list is NULL",
    /* error number: 542: E_CurrMkrNodeNull */
    "The current marker node is NULL",
    /* error number: 543: E_MkrDataLabelAlreadyExists */
    "A marker data label already exists",
    /* error number: 544: E_MkrDataLabelNotFound */
    "A marker data label cannot be found",
    /* error number: 545: E_MkrDataTypeNotInt */
    "The data type for the passed data label is not MK_DATA_INT",
    /* error number: 546: E_MkrDataTypeNotDbl */
    "The data type for the passed data label is not MK_DATA_DBL",
    /* error number: 547: E_MkrDataTypeNotText */
    "The data type for the passed data label is not MK_DATA_TEXT",
    /* error number: 548: E_CurrMkrNull */
    "The current marker in the passed marker list is NULL",
    /* error number: 549: E_InvalidCase */
    "Internal error -- invalid case in switch statement",
    /* error number: 550: E_InvalidMarkerPos */
    "The passed marker position does not exist in the marker list",
    /* error number: 551: E_FundBinToLargeOddTDWF */
    "The fundamental bin is greater than the highest frequency bin (for an odd-length, time-domain waveform)",
    /* error number: 552: E_FundBinToLargeEvenTDWF */
    "The fundamental bin is greater than or equal to the highest frequency bin (for an even-length, time-domain waveform)",
    /* error number: 553: E_BadlyFormedHistogram */
    "Badly formed histogram -- can't find middle bin",
    /* error number: 554 */
    (char *) NULL,
    /* error number: 555 */
    (char *) NULL,
    /* error number: 556 */
    (char *) NULL,
    /* error number: 557 */
    (char *) NULL,
    /* error number: 558 */
    (char *) NULL,
    /* error number: 559 */
    (char *) NULL,
    /* error number: 560 */
    (char *) NULL,
    /* error number: 561 */
    (char *) NULL,
    /* error number: 562 */
    (char *) NULL,
    /* error number: 563 */
    (char *) NULL,
    /* error number: 564 */
    (char *) NULL,
    /* error number: 565 */
    (char *) NULL,
    /* error number: 566 */
    (char *) NULL,
    /* error number: 567 */
    (char *) NULL,
    /* error number: 568 */
    (char *) NULL,
    /* error number: 569 */
    (char *) NULL,
    /* error number: 570 */
    (char *) NULL,
    /* error number: 571 */
    (char *) NULL,
    /* error number: 572 */
    (char *) NULL,
    /* error number: 573 */
    (char *) NULL,
    /* error number: 574 */
    (char *) NULL,
    /* error number: 575: E_InvalidBooleanOperation */
    "Invalid boolean operation, must be AND, OR or XOR.",
    /* error number: 576: E_InvalidShiftDirection */
    "Invalid shift direction, must be DIR_LEFT or DIR_RIGHT.",
    /* error number: 577: E_NegativeShiftCount */
    "Negative shift count.",
    /* error number: 578: E_OversizeShiftCount */
    "Shift count >= sizeof(int).",
    /* error number: 579: E_BitMaskZero */
    "Bit mask cannot be zero.",
    /* error number: 580 */
    (char *) NULL,
    /* error number: 581 */
    (char *) NULL,
    /* error number: 582 */
    (char *) NULL,
    /* error number: 583 */
    (char *) NULL,
    /* error number: 584 */
    (char *) NULL,
    /* error number: 585 */
    (char *) NULL,
    /* error number: 586 */
    (char *) NULL,
    /* error number: 587 */
    (char *) NULL,
    /* error number: 588 */
    (char *) NULL,
    /* error number: 589 */
    (char *) NULL,
    /* error number: 590 */
    (char *) NULL,
    /* error number: 591 */
    (char *) NULL,
    /* error number: 592 */
    (char *) NULL,
    /* error number: 593 */
    (char *) NULL,
    /* error number: 594 */
    (char *) NULL,
    /* error number: 595 */
    (char *) NULL,
    /* error number: 596 */
    (char *) NULL,
    /* error number: 597 */
    (char *) NULL,
    /* error number: 598 */
    (char *) NULL,
    /* error number: 599 */
    (char *) NULL,
    /* error number: 600 */
    (char *) NULL,
    /* error number: 601 */
    (char *) NULL,
    /* error number: 602 */
    (char *) NULL,
    /* error number: 603 */
    (char *) NULL,
    /* error number: 604 */
    (char *) NULL,
    /* error number: 605 */
    (char *) NULL,
    /* error number: 606 */
    (char *) NULL,
    /* error number: 607 */
    (char *) NULL,
    /* error number: 608 */
    (char *) NULL,
    /* error number: 609 */
    (char *) NULL,
    /* error number: 610 */
    (char *) NULL,
    /* error number: 611 */
    (char *) NULL,
    /* error number: 612 */
    (char *) NULL,
    /* error number: 613 */
    (char *) NULL,
    /* error number: 614 */
    (char *) NULL,
    /* error number: 615 */
    (char *) NULL,
    /* error number: 616 */
    (char *) NULL,
    /* error number: 617 */
    (char *) NULL,
    /* error number: 618 */
    (char *) NULL,
    /* error number: 619 */
    (char *) NULL,
    /* error number: 620 */
    (char *) NULL,
    /* error number: 621 */
    (char *) NULL,
    /* error number: 622 */
    (char *) NULL,
    /* error number: 623 */
    (char *) NULL,
    /* error number: 624 */
    (char *) NULL,
    /* error number: 625 */
    (char *) NULL,
    /* error number: 626 */
    (char *) NULL,
    /* error number: 627 */
    (char *) NULL,
    /* error number: 628 */
    (char *) NULL,
    /* error number: 629 */
    (char *) NULL,
    /* error number: 630 */
    (char *) NULL,
    /* error number: 631 */
    (char *) NULL,
    /* error number: 632 */
    (char *) NULL,
    /* error number: 633 */
    (char *) NULL,
    /* error number: 634 */
    (char *) NULL,
    /* error number: 635 */
    (char *) NULL,
    /* error number: 636 */
    (char *) NULL,
    /* error number: 637 */
    (char *) NULL,
    /* error number: 638 */
    (char *) NULL,
    /* error number: 639 */
    (char *) NULL,
    /* error number: 640 */
    (char *) NULL,
    /* error number: 641 */
    (char *) NULL,
    /* error number: 642 */
    (char *) NULL,
    /* error number: 643 */
    (char *) NULL,
    /* error number: 644 */
    (char *) NULL,
    /* error number: 645 */
    (char *) NULL,
    /* error number: 646 */
    (char *) NULL,
    /* error number: 647 */
    (char *) NULL,
    /* error number: 648 */
    (char *) NULL,
    /* error number: 649 */
    (char *) NULL,
    /* error number: 650 */
    (char *) NULL,
    /* error number: 651 */
    (char *) NULL,
    /* error number: 652 */
    (char *) NULL,
    /* error number: 653 */
    (char *) NULL,
    /* error number: 654 */
    (char *) NULL,
    /* error number: 655 */
    (char *) NULL,
    /* error number: 656 */
    (char *) NULL,
    /* error number: 657 */
    (char *) NULL,
    /* error number: 658 */
    (char *) NULL,
    /* error number: 659 */
    (char *) NULL,
    /* error number: 660 */
    (char *) NULL,
    /* error number: 661 */
    (char *) NULL,
    /* error number: 662 */
    (char *) NULL,
    /* error number: 663 */
    (char *) NULL,
    /* error number: 664 */
    (char *) NULL,
    /* error number: 665 */
    (char *) NULL,
    /* error number: 666 */
    (char *) NULL,
    /* error number: 667 */
    (char *) NULL,
    /* error number: 668 */
    (char *) NULL,
    /* error number: 669 */
    (char *) NULL,
    /* error number: 670 */
    (char *) NULL,
    /* error number: 671 */
    (char *) NULL,
    /* error number: 672 */
    (char *) NULL,
    /* error number: 673 */
    (char *) NULL,
    /* error number: 674 */
    (char *) NULL,
    /* error number: 675 */
    (char *) NULL,
    /* error number: 676 */
    (char *) NULL,
    /* error number: 677 */
    (char *) NULL,
    /* error number: 678 */
    (char *) NULL,
    /* error number: 679 */
    (char *) NULL,
    /* error number: 680 */
    (char *) NULL,
    /* error number: 681 */
    (char *) NULL,
    /* error number: 682 */
    (char *) NULL,
    /* error number: 683 */
    (char *) NULL,
    /* error number: 684 */
    (char *) NULL,
    /* error number: 685 */
    (char *) NULL,
    /* error number: 686 */
    (char *) NULL,
    /* error number: 687 */
    (char *) NULL,
    /* error number: 688 */
    (char *) NULL,
    /* error number: 689 */
    (char *) NULL,
    /* error number: 690 */
    (char *) NULL,
    /* error number: 691 */
    (char *) NULL,
    /* error number: 692 */
    (char *) NULL,
    /* error number: 693 */
    (char *) NULL,
    /* error number: 694 */
    (char *) NULL,
    /* error number: 695 */
    (char *) NULL,
    /* error number: 696 */
    (char *) NULL,
    /* error number: 697 */
    (char *) NULL,
    /* error number: 698 */
    (char *) NULL,
    /* error number: 699 */
    (char *) NULL,
    /* error number: 700 */
    (char *) NULL,
    /* error number: 701 */
    (char *) NULL,
    /* error number: 702 */
    (char *) NULL,
    /* error number: 703 */
    (char *) NULL,
    /* error number: 704 */
    (char *) NULL,
    /* error number: 705 */
    (char *) NULL,
    /* error number: 706 */
    (char *) NULL,
    /* error number: 707 */
    (char *) NULL,
    /* error number: 708 */
    (char *) NULL,
    /* error number: 709 */
    (char *) NULL,
    /* error number: 710 */
    (char *) NULL,
    /* error number: 711 */
    (char *) NULL,
    /* error number: 712 */
    (char *) NULL,
    /* error number: 713 */
    (char *) NULL,
    /* error number: 714 */
    (char *) NULL,
    /* error number: 715 */
    (char *) NULL,
    /* error number: 716 */
    (char *) NULL,
    /* error number: 717 */
    (char *) NULL,
    /* error number: 718 */
    (char *) NULL,
    /* error number: 719 */
    (char *) NULL,
    /* error number: 720 */
    (char *) NULL,
    /* error number: 721 */
    (char *) NULL,
    /* error number: 722 */
    (char *) NULL,
    /* error number: 723 */
    (char *) NULL,
    /* error number: 724 */
    (char *) NULL,
    /* error number: 725 */
    (char *) NULL,
    /* error number: 726 */
    (char *) NULL,
    /* error number: 727 */
    (char *) NULL,
    /* error number: 728 */
    (char *) NULL,
    /* error number: 729 */
    (char *) NULL,
    /* error number: 730 */
    (char *) NULL,
    /* error number: 731 */
    (char *) NULL,
    /* error number: 732 */
    (char *) NULL,
    /* error number: 733 */
    (char *) NULL,
    /* error number: 734 */
    (char *) NULL,
    /* error number: 735 */
    (char *) NULL,
    /* error number: 736 */
    (char *) NULL,
    /* error number: 737 */
    (char *) NULL,
    /* error number: 738 */
    (char *) NULL,
    /* error number: 739 */
    (char *) NULL,
    /* error number: 740 */
    (char *) NULL,
    /* error number: 741 */
    (char *) NULL,
    /* error number: 742 */
    (char *) NULL,
    /* error number: 743 */
    (char *) NULL,
    /* error number: 744 */
    (char *) NULL,
    /* error number: 745 */
    (char *) NULL,
    /* error number: 746 */
    (char *) NULL,
    /* error number: 747 */
    (char *) NULL,
    /* error number: 748 */
    (char *) NULL,
    /* error number: 749 */
    (char *) NULL,
    /* error number: 750 */
    (char *) NULL,
    /* error number: 751 */
    (char *) NULL,
    /* error number: 752 */
    (char *) NULL,
    /* error number: 753 */
    (char *) NULL,
    /* error number: 754 */
    (char *) NULL,
    /* error number: 755 */
    (char *) NULL,
    /* error number: 756 */
    (char *) NULL,
    /* error number: 757 */
    (char *) NULL,
    /* error number: 758 */
    (char *) NULL,
    /* error number: 759 */
    (char *) NULL,
    /* error number: 760 */
    (char *) NULL,
    /* error number: 761 */
    (char *) NULL,
    /* error number: 762 */
    (char *) NULL,
    /* error number: 763 */
    (char *) NULL,
    /* error number: 764 */
    (char *) NULL,
    /* error number: 765 */
    (char *) NULL,
    /* error number: 766 */
    (char *) NULL,
    /* error number: 767 */
    (char *) NULL,
    /* error number: 768 */
    (char *) NULL,
    /* error number: 769 */
    (char *) NULL,
    /* error number: 770 */
    (char *) NULL,
    /* error number: 771 */
    (char *) NULL,
    /* error number: 772 */
    (char *) NULL,
    /* error number: 773 */
    (char *) NULL,
    /* error number: 774 */
    (char *) NULL,
    /* error number: 775 */
    (char *) NULL,
    /* error number: 776 */
    (char *) NULL,
    /* error number: 777 */
    (char *) NULL,
    /* error number: 778 */
    (char *) NULL,
    /* error number: 779 */
    (char *) NULL,
    /* error number: 780 */
    (char *) NULL,
    /* error number: 781 */
    (char *) NULL,
    /* error number: 782 */
    (char *) NULL,
    /* error number: 783 */
    (char *) NULL,
    /* error number: 784 */
    (char *) NULL,
    /* error number: 785 */
    (char *) NULL,
    /* error number: 786 */
    (char *) NULL,
    /* error number: 787 */
    (char *) NULL,
    /* error number: 788 */
    (char *) NULL,
    /* error number: 789 */
    (char *) NULL,
    /* error number: 790 */
    (char *) NULL,
    /* error number: 791 */
    (char *) NULL,
    /* error number: 792 */
    (char *) NULL,
    /* error number: 793 */
    (char *) NULL,
    /* error number: 794 */
    (char *) NULL,
    /* error number: 795 */
    (char *) NULL,
    /* error number: 796 */
    (char *) NULL,
    /* error number: 797 */
    (char *) NULL,
    /* error number: 798 */
    (char *) NULL,
    /* error number: 799 */
    (char *) NULL,
    /* error number: 800 */
    (char *) NULL,
    /* error number: 801 */
    (char *) NULL,
    /* error number: 802 */
    (char *) NULL,
    /* error number: 803 */
    (char *) NULL,
    /* error number: 804 */
    (char *) NULL,
    /* error number: 805 */
    (char *) NULL,
    /* error number: 806 */
    (char *) NULL,
    /* error number: 807 */
    (char *) NULL,
    /* error number: 808 */
    (char *) NULL,
    /* error number: 809 */
    (char *) NULL,
    /* error number: 810 */
    (char *) NULL,
    /* error number: 811 */
    (char *) NULL,
    /* error number: 812 */
    (char *) NULL,
    /* error number: 813 */
    (char *) NULL,
    /* error number: 814 */
    (char *) NULL,
    /* error number: 815 */
    (char *) NULL,
    /* error number: 816 */
    (char *) NULL,
    /* error number: 817 */
    (char *) NULL,
    /* error number: 818 */
    (char *) NULL,
    /* error number: 819 */
    (char *) NULL,
    /* error number: 820 */
    (char *) NULL,
    /* error number: 821 */
    (char *) NULL,
    /* error number: 822 */
    (char *) NULL,
    /* error number: 823 */
    (char *) NULL,
    /* error number: 824 */
    (char *) NULL,
    /* error number: 825 */
    (char *) NULL,
    /* error number: 826 */
    (char *) NULL,
    /* error number: 827 */
    (char *) NULL,
    /* error number: 828 */
    (char *) NULL,
    /* error number: 829 */
    (char *) NULL,
    /* error number: 830 */
    (char *) NULL,
    /* error number: 831 */
    (char *) NULL,
    /* error number: 832 */
    (char *) NULL,
    /* error number: 833 */
    (char *) NULL,
    /* error number: 834 */
    (char *) NULL,
    /* error number: 835 */
    (char *) NULL,
    /* error number: 836 */
    (char *) NULL,
    /* error number: 837 */
    (char *) NULL,
    /* error number: 838 */
    (char *) NULL,
    /* error number: 839 */
    (char *) NULL,
    /* error number: 840 */
    (char *) NULL,
    /* error number: 841 */
    (char *) NULL,
    /* error number: 842 */
    (char *) NULL,
    /* error number: 843 */
    (char *) NULL,
    /* error number: 844 */
    (char *) NULL,
    /* error number: 845 */
    (char *) NULL,
    /* error number: 846 */
    (char *) NULL,
    /* error number: 847 */
    (char *) NULL,
    /* error number: 848 */
    (char *) NULL,
    /* error number: 849 */
    (char *) NULL,
    /* error number: 850 */
    (char *) NULL,
    /* error number: 851 */
    (char *) NULL,
    /* error number: 852 */
    (char *) NULL,
    /* error number: 853 */
    (char *) NULL,
    /* error number: 854 */
    (char *) NULL,
    /* error number: 855 */
    (char *) NULL,
    /* error number: 856 */
    (char *) NULL,
    /* error number: 857 */
    (char *) NULL,
    /* error number: 858 */
    (char *) NULL,
    /* error number: 859 */
    (char *) NULL,
    /* error number: 860 */
    (char *) NULL,
    /* error number: 861 */
    (char *) NULL,
    /* error number: 862 */
    (char *) NULL,
    /* error number: 863 */
    (char *) NULL,
    /* error number: 864 */
    (char *) NULL,
    /* error number: 865 */
    (char *) NULL,
    /* error number: 866 */
    (char *) NULL,
    /* error number: 867 */
    (char *) NULL,
    /* error number: 868 */
    (char *) NULL,
    /* error number: 869 */
    (char *) NULL,
    /* error number: 870 */
    (char *) NULL,
    /* error number: 871 */
    (char *) NULL,
    /* error number: 872 */
    (char *) NULL,
    /* error number: 873 */
    (char *) NULL,
    /* error number: 874 */
    (char *) NULL,
    /* error number: 875 */
    (char *) NULL,
    /* error number: 876 */
    (char *) NULL,
    /* error number: 877 */
    (char *) NULL,
    /* error number: 878 */
    (char *) NULL,
    /* error number: 879 */
    (char *) NULL,
    /* error number: 880 */
    (char *) NULL,
    /* error number: 881 */
    (char *) NULL,
    /* error number: 882 */
    (char *) NULL,
    /* error number: 883 */
    (char *) NULL,
    /* error number: 884 */
    (char *) NULL,
    /* error number: 885 */
    (char *) NULL,
    /* error number: 886 */
    (char *) NULL,
    /* error number: 887 */
    (char *) NULL,
    /* error number: 888 */
    (char *) NULL,
    /* error number: 889 */
    (char *) NULL,
    /* error number: 890 */
    (char *) NULL,
    /* error number: 891 */
    (char *) NULL,
    /* error number: 892 */
    (char *) NULL,
    /* error number: 893 */
    (char *) NULL,
    /* error number: 894 */
    (char *) NULL,
    /* error number: 895 */
    (char *) NULL,
    /* error number: 896 */
    (char *) NULL,
    /* error number: 897 */
    (char *) NULL,
    /* error number: 898 */
    (char *) NULL,
    /* error number: 899 */
    (char *) NULL,
    /* error number: 900 */
    (char *) NULL,
    /* error number: 901 */
    (char *) NULL,
    /* error number: 902 */
    (char *) NULL,
    /* error number: 903 */
    (char *) NULL,
    /* error number: 904 */
    (char *) NULL,
    /* error number: 905 */
    (char *) NULL,
    /* error number: 906 */
    (char *) NULL,
    /* error number: 907 */
    (char *) NULL,
    /* error number: 908 */
    (char *) NULL,
    /* error number: 909 */
    (char *) NULL,
    /* error number: 910 */
    (char *) NULL,
    /* error number: 911 */
    (char *) NULL,
    /* error number: 912 */
    (char *) NULL,
    /* error number: 913 */
    (char *) NULL,
    /* error number: 914 */
    (char *) NULL,
    /* error number: 915 */
    (char *) NULL,
    /* error number: 916 */
    (char *) NULL,
    /* error number: 917 */
    (char *) NULL,
    /* error number: 918 */
    (char *) NULL,
    /* error number: 919 */
    (char *) NULL,
    /* error number: 920 */
    (char *) NULL,
    /* error number: 921 */
    (char *) NULL,
    /* error number: 922 */
    (char *) NULL,
    /* error number: 923 */
    (char *) NULL,
    /* error number: 924 */
    (char *) NULL,
    /* error number: 925 */
    (char *) NULL,
    /* error number: 926 */
    (char *) NULL,
    /* error number: 927 */
    (char *) NULL,
    /* error number: 928 */
    (char *) NULL,
    /* error number: 929 */
    (char *) NULL,
    /* error number: 930 */
    (char *) NULL,
    /* error number: 931 */
    (char *) NULL,
    /* error number: 932 */
    (char *) NULL,
    /* error number: 933 */
    (char *) NULL,
    /* error number: 934 */
    (char *) NULL,
    /* error number: 935 */
    (char *) NULL,
    /* error number: 936 */
    (char *) NULL,
    /* error number: 937 */
    (char *) NULL,
    /* error number: 938 */
    (char *) NULL,
    /* error number: 939 */
    (char *) NULL,
    /* error number: 940 */
    (char *) NULL,
    /* error number: 941 */
    (char *) NULL,
    /* error number: 942 */
    (char *) NULL,
    /* error number: 943 */
    (char *) NULL,
    /* error number: 944 */
    (char *) NULL,
    /* error number: 945 */
    (char *) NULL,
    /* error number: 946 */
    (char *) NULL,
    /* error number: 947 */
    (char *) NULL,
    /* error number: 948 */
    (char *) NULL,
    /* error number: 949 */
    (char *) NULL,
    /* error number: 950 */
    (char *) NULL,
    /* error number: 951 */
    (char *) NULL,
    /* error number: 952 */
    (char *) NULL,
    /* error number: 953 */
    (char *) NULL,
    /* error number: 954 */
    (char *) NULL,
    /* error number: 955 */
    (char *) NULL,
    /* error number: 956 */
    (char *) NULL,
    /* error number: 957 */
    (char *) NULL,
    /* error number: 958 */
    (char *) NULL,
    /* error number: 959 */
    (char *) NULL,
    /* error number: 960 */
    (char *) NULL,
    /* error number: 961 */
    (char *) NULL,
    /* error number: 962 */
    (char *) NULL,
    /* error number: 963 */
    (char *) NULL,
    /* error number: 964 */
    (char *) NULL,
    /* error number: 965 */
    (char *) NULL,
    /* error number: 966 */
    (char *) NULL,
    /* error number: 967 */
    (char *) NULL,
    /* error number: 968 */
    (char *) NULL,
    /* error number: 969 */
    (char *) NULL,
    /* error number: 970 */
    (char *) NULL,
    /* error number: 971 */
    (char *) NULL,
    /* error number: 972 */
    (char *) NULL,
    /* error number: 973 */
    (char *) NULL,
    /* error number: 974 */
    (char *) NULL,
    /* error number: 975 */
    (char *) NULL,
    /* error number: 976 */
    (char *) NULL,
    /* error number: 977 */
    (char *) NULL,
    /* error number: 978 */
    (char *) NULL,
    /* error number: 979 */
    (char *) NULL,
    /* error number: 980 */
    (char *) NULL,
    /* error number: 981 */
    (char *) NULL,
    /* error number: 982 */
    (char *) NULL,
    /* error number: 983 */
    (char *) NULL,
    /* error number: 984 */
    (char *) NULL,
    /* error number: 985 */
    (char *) NULL,
    /* error number: 986 */
    (char *) NULL,
    /* error number: 987 */
    (char *) NULL,
    /* error number: 988 */
    (char *) NULL,
    /* error number: 989 */
    (char *) NULL,
    /* error number: 990 */
    (char *) NULL,
    /* error number: 991 */
    (char *) NULL,
    /* error number: 992 */
    (char *) NULL,
    /* error number: 993 */
    (char *) NULL,
    /* error number: 994 */
    (char *) NULL,
    /* error number: 995 */
    (char *) NULL,
    /* error number: 996 */
    (char *) NULL,
    /* error number: 997 */
    (char *) NULL,
    /* error number: 998 */
    (char *) NULL,
    /* error number: 999 */
    (char *) NULL
};

#endif /* _DSP_ERRORS_TABLE_R_H_ */
