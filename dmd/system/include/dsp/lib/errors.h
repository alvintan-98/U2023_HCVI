
/*+
 *
 *****************************************************************
 *****************************************************************
 **                                                             **
 ** THIS PROGRAM IS THE PROPERTY OF TEKTRONIX, INC.  OR OTHERS  **
 ** FROM WHOM TEKTRONIX HAS OBTAINED A LICENSING RIGHT, AND IS  **
 ** FURNISHED PURSUANT TO A WRITTEN LICENSE AGREEMENT.  IT MAY  **
 ** NOT BE USED,  COPIED OR OTHERWISE REPRODUCED EXCEPT IN      **
 ** ACCORDANCE WITH THE TERMS AND CONDITIONS OF THAT AGREEMENT. **
 **                                                             **
 ** COPYRIGHT (C) TEKTRONIX, INC. 1987 - 1990                   **
 ** CREDENCE SYSTEMS CORP. 1991,1992,1993,1994,1995,1996,1997   **
 **                                                             **
 ** ALL RIGHTS RESERVED                                         **
 **                                                             **
 ** $Header: /tmp_mnt/csc/proj/sparcworks-migration/snapshot/ltsource/dsp/include/RCS/errors.h,v 1.45 1996/03/21 10:35:42 daver Exp $                                                    **
 **                                                             **
 *****************************************************************
 *****************************************************************
 *
-*/

/*-----------------------------------------------------------------------------
 * Name: errors.h
 *
 * Description:
 *	This file contains the text of all of the dsp library error
 *	messages, including the adif scanner & parser.
 *
 * Mod History:
 *	Initial Version 08-10-89
 *	1/27/92 -- JohnE: Expanded to include #defines & text for ALL
 *		error messages for the dsp library.
 *-----------------------------------------------------------------------------
 */


#ifndef	DSP_ERRORS_H_INCLUDED
#define	DSP_ERRORS_H_INCLUDED

#define	MAX_DSP_ERRORS 1000

#ifdef	_LOAD_ERR_TBL_
#undef	_LOAD_ERR_TBL_
#endif

#ifdef	ERROR_FUNC
#define	_LOAD_ERR_TBL_(nbr,str)	errTbl[nbr] = (char *) str;
#else
#define	_LOAD_ERR_TBL_(nbr,str)
#endif


/*
 * This symbol is used by the ADIF parser to encode the error codes
 * for the incorrect token.  It must be greater than the largest error
 * number below.
 */
#define TokenOffset MAX_DSP_ERRORS


/*
 * "Important" errors:
 */
#define E_InsufficientMemory 101
_LOAD_ERR_TBL_ (101, "Cannot allocate dynamic memory")

#define E_InvalidErrorNbr 102
_LOAD_ERR_TBL_ (102, "An invalid or out-of-range error, %d, nbr has been reported")

#define E_NoCaptureMemory 103 
_LOAD_ERR_TBL_ (E_NoCaptureMemory, "Unable to access capture processor memory.")

#define E_NotCaptureProcessor 104 
_LOAD_ERR_TBL_ (E_NotCaptureProcessor, "Non capture processor pin(s) specified")

#define E_WaveNameIsNull 105 
_LOAD_ERR_TBL_ (E_WaveNameIsNull, "Cannot have NULL for waveform name")

#define E_WaveExists 106 
_LOAD_ERR_TBL_ (E_WaveExists, "Cannot create waveform that already exists")


/*
 * File errors:
 */
#define E_FailOpenInputAdifFile 111	/* requires a character string */
_LOAD_ERR_TBL_ (111, "Cannot open input adif file: %s")

#define E_FailOpenInputCPFile 112	/* requires a character string */
_LOAD_ERR_TBL_ (112, "Cannot open input capture processor file: %s")

#define E_FailOpenOutputAdifFile 113	/* requires a character string */
_LOAD_ERR_TBL_ (113, "Cannot open output adif file: %s")

#define E_FailOpenOutputSwavFile 114	/* requires a character string */
_LOAD_ERR_TBL_ (114, "Cannot open output Swav file: %s")

#define E_FailOpenInputFile 115		/* requires a character string */
_LOAD_ERR_TBL_ (115, "Cannot open input file: %s")

#define E_FailReadAdifFile 116		/* requires a character string */
_LOAD_ERR_TBL_ (116, "Error encountered in reading input adif file at location: %d")

#define E_FailOpenOutputAwgFile 117	/* requires a character string */
_LOAD_ERR_TBL_ (117, "Cannot open output awg file: %s")

#define E_FailOpenInputAwgFile 118	/* requires a character string */
_LOAD_ERR_TBL_ (118, "Cannot open input awg file: %s")

#define E_FailToWriteCpxWfmToAwg 119
_LOAD_ERR_TBL_ (119, "Cannot write complex waveforms to the awg")

#define E_BadFseek 120
_LOAD_ERR_TBL_ (120, "Bad fseek operation on a capture processor file")

#define E_BadFread 121
_LOAD_ERR_TBL_ (121, "Bad fread operation in the capture processor file")

#define E_FailParseAdifFile 122
_LOAD_ERR_TBL_ (122, "Cannot parse adif file")

#define E_FailReadInputFile 123
_LOAD_ERR_TBL_ (123, "Cannot read input file")

#define E_FailWriteAdifFile 124
_LOAD_ERR_TBL_ (124, "Cannot write to output adif file")

#define E_FailWriteSwavFile 125
_LOAD_ERR_TBL_ (125, "Cannot write to output Swav file")

#define E_FailFcloseAdifFile 126
_LOAD_ERR_TBL_ (126, "Cannot fclose adif file")

#define E_AwavSyntaxError 127
_LOAD_ERR_TBL_ (127, "Syntax error in AWAV file: %s, line %d")

#define E_InvalidErrorFilePointer 128
_LOAD_ERR_TBL_ (128, "Invalid file pointer for redirection of error messages,\ndefaulting to stderr")

#define E_PrematureEof 129
_LOAD_ERR_TBL_ (129, "Premature end of file")


/*
 * Waveform type errors:
 */
#define E_InputWfmsNotSameType 131
_LOAD_ERR_TBL_ (131, "Input waveforms must be of the same type")

#define E_DestWfmNotRlongOrRrect 132
_LOAD_ERR_TBL_ (132, "Destination waveform type is not RLONG or RRECT")

#define E_SourceWfmNotRlongOrRrect 133
_LOAD_ERR_TBL_ (133, "Source waveform is not of type RLONG or RRECT")

#define E_WfmIsRlong 134
_LOAD_ERR_TBL_ (134, "The waveform type cannot be RLONG")

#define E_WfmNotPolar 135
_LOAD_ERR_TBL_ (135, "The polar waveform must be of type POLAR")

#define E_WfmNotRlong 136
_LOAD_ERR_TBL_ (136, "The waveform type must be RLONG")

#define E_WfmNotRrect 137
_LOAD_ERR_TBL_ (137, "Waveform must be RRECT")

#define E_InputWfmNotRrect 138
_LOAD_ERR_TBL_ (138, "Input waveform must be RRECT")

#define E_InputWfmsNotRrect 139
_LOAD_ERR_TBL_ (139, "Input waveforms must be RRECT")

#define E_OutputWfmsNotSameType 140
_LOAD_ERR_TBL_ (140, "Output waveform must be the same type as the input wave")

#define E_OutputWfmsNotCrect 141
_LOAD_ERR_TBL_ (141, "Output waveforms must be CRECT")

#define E_OutputWfmsNotCrectOrPolar 142
_LOAD_ERR_TBL_ (142, "Output waveforms must be CRECT or POLAR")

#define E_OutputWfmsNotRrect 143
_LOAD_ERR_TBL_ (143, "The output waveforms must be RRECT")

#define E_WfmsNotCrect 144
_LOAD_ERR_TBL_ (144, "Both input and output waveforms must be CRECT")

#define E_WfmsNotRrect 145
_LOAD_ERR_TBL_ (145, "All waveforms must be RRECT")

#define E_WfmsNotSameType 146
_LOAD_ERR_TBL_ (146, "All waveforms must be the same type")

#define E_InputWfmsNotCrectOrPolar 147
_LOAD_ERR_TBL_ (147, "Input waveforms must be CRECT or POLAR")

#define E_RectangWfmNotCrect 148
_LOAD_ERR_TBL_ (148, "The rectangular waveform must be of type CRECT")

#define E_InputWfmNotCrect 149
_LOAD_ERR_TBL_ (149, "Input waveform must be CRECT")

#define E_OutputWfmNotRrect 150
_LOAD_ERR_TBL_ (150, "Output waveform must be RRECT")

#define E_HistoSizeNotMultipleOf2 151
_LOAD_ERR_TBL_ (151, "The histogram size must be a multiple of 2, representing the number of bits of the ADC")

#define E_InvalidWfType 152
_LOAD_ERR_TBL_ (152, "Invalid waveform type")

#define E_IncompatableTypes 153
_LOAD_ERR_TBL_ (E_IncompatableTypes, "Waveform types not compatable for this function.")

#define E_OutputWfmsNotRrectNotNull 154 
_LOAD_ERR_TBL_ (E_OutputWfmsNotRrectNotNull, "The output waveforms must be RRECT or NULL")

#define E_InputWfmsDiffXunits 155
_LOAD_ERR_TBL_ (155, "Input waveforms have different X-units")

#define E_InputWfmsDiffYunits 156
_LOAD_ERR_TBL_ (156, "Input waveforms have different Y-units")

#define E_InputWfmsDiffPhunits 157
_LOAD_ERR_TBL_ (157, "Input waveforms have different Phase-units")


/*
 * Waveform array size erorrs:
 */
#define E_SourceDestWfmsDiffSizes 161
_LOAD_ERR_TBL_ (161, "Source and destination waveforms must be same size")

#define E_InputWfmsDiffSizes 162
_LOAD_ERR_TBL_ (162, "Input waveforms must be the same size")

#define E_OutputWfmLTInputWfmSize 163
_LOAD_ERR_TBL_ (163, "The output waveform must be as large as the input")

#define E_OutputWfmSizeLT3 164
_LOAD_ERR_TBL_ (164, "The length of the output waveform must be at least three")

#define E_OutputWfmToSmall 165
_LOAD_ERR_TBL_ (165, "Output waveform length not big enough to hold interpolated data")

#define E_WfmSizeLT2 166
_LOAD_ERR_TBL_ (166, "Attempt to create waveform with size less than 2")

#define E_WfmSizeLT3 167
_LOAD_ERR_TBL_ (167, "The length of each waveform must be at least three")

#define E_WfmSizeLT4 168
_LOAD_ERR_TBL_ (168, "The waveform lengths must be greater than or equal to four")

#define E_TimeWfmSizeLT8 169
_LOAD_ERR_TBL_ (169, "Length of time waveform is not greater than or equal to 8")

#define E_WfmSizeLTOne 170
_LOAD_ERR_TBL_ (170, "The size of the waveform is less than one")

#define E_WfmSizeToSmall 171
_LOAD_ERR_TBL_ (171, "The waveform is too small")

#define E_WfmsHaveDiffLength 172
_LOAD_ERR_TBL_ (172, "Both waveforms must be of equal length")

#define E_BadFreqWfmLength 173
_LOAD_ERR_TBL_ (173, "Length of frequency waveform not correct")

#define E_BadFreqWfmsLength 174
_LOAD_ERR_TBL_ (174, "Length of frequency waveforms not correct")

#define E_ExtFreqWfmToSmall 175
_LOAD_ERR_TBL_ (175, "Extremal frequency waveform not long enough to hold results")

#define E_ImpulseResponseWfmToSmall 176
_LOAD_ERR_TBL_ (176, "Impulse response waveform not long enough to hold results")

#define E_OutputLTInputWfm 177
_LOAD_ERR_TBL_ (177, "Output waveform must be at least as large as the input")

#define E_WfsHaveDiffSizes 178
_LOAD_ERR_TBL_ (178, "Not all waveforms have the same size")

#define E_InputWfToSmall 179
_LOAD_ERR_TBL_ (179, "The input waveform is too small")


/*
 * Other waveform errors:
 */
#define E_ArrayDataNull 181
_LOAD_ERR_TBL_ (181, "The pointer to the array data is NULL")

#define E_InterleaveFactorLTOne 182
_LOAD_ERR_TBL_ (182, "The interleaveFactor is less than one")

#define E_DestWfmNull 183
_LOAD_ERR_TBL_ (183, "Destination waveform address is NULL")

#define E_InputOutputSameWfm 184
_LOAD_ERR_TBL_ (184, "Input and output must be different waveforms")

#define E_InputWfmsDiffOffsets 185
_LOAD_ERR_TBL_ (185, "Input waveforms do not have the same offset")

#define E_InputWfmsDiffScales 186
_LOAD_ERR_TBL_ (186, "Input waveforms do not have the same scale")

#define E_NbrSubsequentWfmsNeg 187
_LOAD_ERR_TBL_ (187, "The number of subsequent waveforms is less than zero")

#define E_PrevWfmIsItself 188
_LOAD_ERR_TBL_ (188, "The waveform's previous waveform is itself")

#define E_SourceDestWfmNull 189
_LOAD_ERR_TBL_ (189, "Source or destination waveform is NULL")

#define E_SrcWfmNotModInterleaveFact 190
_LOAD_ERR_TBL_ (190, "Source waveform size not evenly divisible by interleaveFactor")

#define E_SubWfmOutsideOrigWfm 191
_LOAD_ERR_TBL_ (191, "The waveform array is not within the bounds of the original array")

#define E_SubsequentWfmsExist 192
_LOAD_ERR_TBL_ (192, "Cannot delete waveform, there are subsequent waveforms")

#define E_WfmNull 193
_LOAD_ERR_TBL_ (193, "The pointer to the waveform is NULL")

#define E_OffsetNotModInterleaveFact 194
_LOAD_ERR_TBL_ (194, "Offset not evenly divisible by interleaveFactor")

#define E_OffsetLTZero 195
_LOAD_ERR_TBL_ (195, "The offset is less than zero")

#define E_InterleaveFactorGT32 196
_LOAD_ERR_TBL_ (196, "The interleaveFactor is greater than 32")

#define E_InvalidHandle 197
_LOAD_ERR_TBL_ (197, "Invalid handle")

#define E_LengthLTOne 198
_LOAD_ERR_TBL_ (E_LengthLTOne, "The length is less than one")

#define E_BeyondEndOfMemory 199
_LOAD_ERR_TBL_ (E_BeyondEndOfMemory, "Specified offset and length go past the end of memory")


/*
 * ADIF scanner errors:
 */
#define E_NotUpperCase 201
_LOAD_ERR_TBL_ (201, "Identifier character was not upper case")

#define E_LabelTooLong 202
_LOAD_ERR_TBL_ (202, "Label was more than 12 characters in length")

#define E_StringTooLong 203
_LOAD_ERR_TBL_ (203, "String was more than 255 characters in length")

#define E_NumberTooBig 204
_LOAD_ERR_TBL_ (204, "Integer value too large for Integer size")

#define E_NumberTooSmall 205
_LOAD_ERR_TBL_ (205, "Integer value too small for Integer size")

#define E_IncorrectNumberBase 206
_LOAD_ERR_TBL_ (206, "Number base wasn't H [16], Q [8], or B [2]")

#define E_NotHexDigit 207
_LOAD_ERR_TBL_ (207, "Not a hex digit")

#define E_BadDigitCount 208
_LOAD_ERR_TBL_ (208, "Bad digit count in block response data")

#define E_ExponentTooBig 209
_LOAD_ERR_TBL_ (209, "Exponent too large in real number")

#define E_ExponentTooSmall 210
_LOAD_ERR_TBL_ (210, "Exponent too small in real number")

#define E_TokenExpected 211		/* requires a character string */
_LOAD_ERR_TBL_ (211, "Token expected: %d")


/*
 * ADIF Table Overflow Errors:
 */
#define E_HashTableOverflow 221
_LOAD_ERR_TBL_ (221, "Too many labels")

#define E_ImpDimTableOverflow 222
_LOAD_ERR_TBL_ (222, "Too many implicit dimensions")

#define E_ExpDimTableOverflow 223
_LOAD_ERR_TBL_ (223, "Too many explicit dimensions")


/*
 * ADIF parser errors:
 */
#define E_NotExtendedNumeric 231
_LOAD_ERR_TBL_ (231, "Not an extended numeric value")

#define E_NotNumeric 232
_LOAD_ERR_TBL_ (232, "Not a numeric token")

#define E_NotNR1 233
_LOAD_ERR_TBL_ (233, "Not an integer numeric value")

#define E_NotPosNumVal 234
_LOAD_ERR_TBL_ (234, "Numeric value was not positive")

#define E_NotPosNR1Val 235
_LOAD_ERR_TBL_ (235, "Integer value was not positive")

#define E_NotCorrectType 236
_LOAD_ERR_TBL_ (236, "TYPE must be IMP[PLICT] or EXP[LICIT]")

#define E_NotCorrectFormat 237
_LOAD_ERR_TBL_ (237, "Invalid FORMAT value")

#define E_DuplicateDimensions 238
_LOAD_ERR_TBL_ (238, "Non-unique DIMENSION block labels")

#define E_BadSetValue 239
_LOAD_ERR_TBL_ (239, "keyword value not in set")

#define E_TooManyValues 240
_LOAD_ERR_TBL_ (240, "Too many values in VALUES block")

#define E_BadYear 241
_LOAD_ERR_TBL_ (241, "Bad year field IN DATE block")

#define E_BadMonth 242
_LOAD_ERR_TBL_ (242, "Bad month field IN DATE block")

#define E_BadDay 243
_LOAD_ERR_TBL_ (243, "Bad day field IN DATE block")

#define E_BadHour 244
_LOAD_ERR_TBL_ (244, "Bad hours field IN TIME block")

#define E_BadMinute 245
_LOAD_ERR_TBL_ (245, "Bad minutes field IN TIME block")

#define E_BadSecond 246
_LOAD_ERR_TBL_ (246, "Bad seconds IN TIME block")

#define E_BadExplicitDim 247
_LOAD_ERR_TBL_ (247, "Inconsistent size in explicit dimensions")

#define E_BadImplicitDim 248
_LOAD_ERR_TBL_ (248, "Inconsistent size in implicit dimensions")

#define E_CanNotFindDims 249
_LOAD_ERR_TBL_ (249, "Can't calculate dimensions")

#define E_DuplicateTrace 250
_LOAD_ERR_TBL_ (250, "Non-unique TRACE block labels")

#define E_BadDEPENDENTLabel 251
_LOAD_ERR_TBL_ (251, "Bad LABEL field in DEPENDENT block")

#define E_BadINDEPENDENTLabel 252
_LOAD_ERR_TBL_ (252, "Bad LABEL field in INDEPENDENT block")

#define E_NotImpDimension 253
_LOAD_ERR_TBL_ (253, "Independent dimension not implicit")

#define E_DuplicateView 254
_LOAD_ERR_TBL_ (254, "Non-unique VIEW  block labels")

#define E_NotTraceLabel 255
_LOAD_ERR_TBL_ (255, "Not an existing TRACE block label")

#define E_NotDimensionLabel 256
_LOAD_ERR_TBL_ (256, "Not an exisiting DIMENSION block label")

#define E_BadViewType 257
_LOAD_ERR_TBL_ (257, "Bad or missing 'type block' in VIEW block")

#define E_NotNonNegNumVal 258
_LOAD_ERR_TBL_ (258, "Numeric value was not non-negative")

#define E_LabelRequired 259
_LOAD_ERR_TBL_ (259, "A Label value is required")

#define E_String8ValueRequired 260
_LOAD_ERR_TBL_ (260, "String8 value required")

#define E_String32ValueRequired 261
_LOAD_ERR_TBL_ (261, "String32 value required")

#define E_IncorrectVersionNum 262
_LOAD_ERR_TBL_ (262, "Incorrect version number")

#define E_DuplicateData 263
_LOAD_ERR_TBL_ (263, "Non-unique DATA block labels")

#define E_DuplicatePulse 264
_LOAD_ERR_TBL_ (264, "Non-unique PULSE block labels")

#define E_DuplicateSine 265
_LOAD_ERR_TBL_ (265, "Non-unique SINE block labels")

#define E_DuplicateStatistics 266
_LOAD_ERR_TBL_ (266, "Non-unique STATISTICS block labels")

#define E_DuplicateMeasurement 267
_LOAD_ERR_TBL_ (267, "Non-unique MEASUREMENTS block labels")

#define E_TwoDimTraceRequired 268
_LOAD_ERR_TBL_ (268, "Two dimensional trace required")

#define E_CRCSumcheck 269
_LOAD_ERR_TBL_ (269, "CRC checksum disagreement")

#define E_PreVersion1Syntax 270
_LOAD_ERR_TBL_ (270, "Version 1 syntax error")

#define E_SUM8IsPreVersion1 271
_LOAD_ERR_TBL_ (271, "SUM8 checktype is not a Version 1 checktype")


/*
 * Miscellaneous errors (i.e. invalid, out-of-range data values, etc...):
 */
#define E_BadFilterType 301
_LOAD_ERR_TBL_ (301, "Unknown filter type specification")

#define E_BadFreq1Freq2 302
_LOAD_ERR_TBL_ (302, "Difference between f1 and f2 must be greater than sampling frequency/total samples")

#define E_BadWindowSpec 303
_LOAD_ERR_TBL_ (303, "Undefined window function specifier")

#define E_BaseOneUsed 304
_LOAD_ERR_TBL_ (304, "Base of 1 used.  Log of base 1 is undefined")

#define E_BaseZeroUsed 305
_LOAD_ERR_TBL_ (305, "Base of 0 used.  Log of base 0 is undefined")

#define E_BcdOutOfRange 306
_LOAD_ERR_TBL_ (306, "Unencoded BCD value is greater than 99,999,999")

#define E_CountLTOne 307
_LOAD_ERR_TBL_ (307, "Count must be at least 1")

#define E_DataFreqLTOne 308
_LOAD_ERR_TBL_ (308, "Requested data frequency should be at least 1")

#define E_DecimationFactorOutOfRange 309
_LOAD_ERR_TBL_ (309, "Decimation factor is <= 0 or greater than the input waveform length")

#define E_DimensionSizeOutOfRange 310
_LOAD_ERR_TBL_ (310, "Indeterminate dimension size not supported")

#define E_EndSubscriptOutOfRange 311
_LOAD_ERR_TBL_ (311, "Ending subscript out of range")

#define E_EoaAlgorithmUsed 312
_LOAD_ERR_TBL_ (312, "End-of-array algorithm was used to compute cross point.\nValue may be inaccurate")

#define E_EqFirFailToConverge 313
_LOAD_ERR_TBL_ (313, "Failure to converge.  Probable cause is machine rounding error.\nThe impulse response may be correct, check by examining the frequency response")

#define E_FilterBandOutOfRange 314
_LOAD_ERR_TBL_ (314, "Filter band not in the range of 0 <= band <= 0.5,\nor lower edge is not less than upper edge")

#define E_FilterBandsOverlap 315
_LOAD_ERR_TBL_ (315, "Filter bands overlap each other")

#define E_FilterLenLEInterpFact 316
_LOAD_ERR_TBL_ (316, "Filter length less than or equal to interpolation factor")

#define E_FilterLengthLT2 317
_LOAD_ERR_TBL_ (317, "Filter length must be greater than 1")

#define E_FirstDataItemLTOne 318
_LOAD_ERR_TBL_ (318, "First data item number should be at least 1")

#define E_FirstDerivativeNotSet 319
_LOAD_ERR_TBL_ (319, "First Derivative not set at end points")

#define E_FreqBelowFund 320
_LOAD_ERR_TBL_ (320, "Frequency below fundamental")

#define E_FundFreqBinNotFound 321
_LOAD_ERR_TBL_ (321, "Cannot find the fundamental frequency bin")

#define E_HighFreqOutOfRange 322
_LOAD_ERR_TBL_ (322, "High frequency out of range")

#define E_HighTrigNotGTLowTrig 323
_LOAD_ERR_TBL_ (323, "High trigger must be > low trigger")

#define E_IdxNbrsOutOfRange 324
_LOAD_ERR_TBL_ (324, "The index numbers do not define a proper zone of the waveform")

#define E_IdxValuesOutOfRange 325
_LOAD_ERR_TBL_ (325, "One(or both) index values out of range")

#define E_InputAllZeros 326
_LOAD_ERR_TBL_ (326, "Input all zeros, output set to all ones")

#define E_InterpFactorLT2 327
_LOAD_ERR_TBL_ (327, "The interpolation factor is less than 2. It should be at least 2")

#define E_InvalidAliasedHarmonic 328
_LOAD_ERR_TBL_ (328, "Aliased harmonic coinsides with DC, fundamental or another harmonic")

#define E_InvalidConversion 329
_LOAD_ERR_TBL_ (329, "An invalid conversion has been specified")

#define E_InvalidDataType 330
_LOAD_ERR_TBL_ (330, "Invalid input data type specified")

#define E_InvalidSearchDirection 331
_LOAD_ERR_TBL_ (331, "Invalid search direction, set to DIR_RIGHT")

#define E_InvalidWfmType 332
_LOAD_ERR_TBL_ (332, "Invalid waveform type")

#define E_LengthOutOfRange 333
_LOAD_ERR_TBL_ (333, "Length is less than 1 or greater than bits per word")

#define E_LowFreqOutOfRange 334
_LOAD_ERR_TBL_ (334, "Low frequency out of range")

#define E_MatriciesHaveDiffSizes 335
_LOAD_ERR_TBL_ (335, "Matrices are different sizes")

#define E_MatriciesHaveDiffTypes 336
_LOAD_ERR_TBL_ (336, "Matrices are different types")

#define E_NbrCrossingsLTOne 337
_LOAD_ERR_TBL_ (337, "The number of crossings to be located is less than than one")

#define E_NbrFilterBandsOutOfRange 338
_LOAD_ERR_TBL_ (338, "Number of filter bands out of range")

#define E_NbrHarmLTNegOne 339
_LOAD_ERR_TBL_ (339, "The user specified number of harmonics is less than -1")

#define E_NbrSamplesSetToOne 340
_LOAD_ERR_TBL_ (340, "The number of samples that must stay crossed is less than\nor equal to 0. Set to 1")

#define E_NegativeBase 341
_LOAD_ERR_TBL_ (341, "Negative base--the absolute value of the base will be used")

#define E_NoDataUsedFromFile 342
_LOAD_ERR_TBL_ (342, "No data will be used from the file")

#define E_NoNoiseBins 343
_LOAD_ERR_TBL_ (343, "There are no noise bins")

#define E_NormTransWidthOutOfRange 344
_LOAD_ERR_TBL_ (344, "The normalized transition width must be >= 0.0 and <= 0.5")

#define E_OnesCompOutOfRange 345
_LOAD_ERR_TBL_ (345, "Unencoded ones complement value is zero")

#define E_PassFreqOutOfRange 346
_LOAD_ERR_TBL_ (346, "Pass frequency out of range")

#define E_SamplingFreqOutOfRange 347
_LOAD_ERR_TBL_ (347, "Sampling frequency out of range")

#define E_SearchDirSetToLeft 348
_LOAD_ERR_TBL_ (348, "Search starting value is end of array or has been defaulted to end of array,\nand search direction is DIR_RIGHT. The search direction is set to DIR_LEFT")

#define E_SearchDirSetToRight 349
_LOAD_ERR_TBL_ (349, "Search starting value is 0 or has been defaulted to 0, and search\ndirection is DIR_LEFT.  The search direction is set to DIR_RIGHT")

#define E_SearchStartValueSetToEoa 350
_LOAD_ERR_TBL_ (350, "Search starting value is greater than array length.\nSet to end of array")

#define E_SearchStartValueSetToZero 351
_LOAD_ERR_TBL_ (351, "Search starting value is < 0. Set to 0")

#define E_SignMagOutOfRange 352
_LOAD_ERR_TBL_ (352, "Unencoded sign magnitude value is zero")

#define E_SignalNotSettled 353
_LOAD_ERR_TBL_ (353, "Signal not settled")

#define E_SincInterpFilterLenLT3 354
_LOAD_ERR_TBL_ (354, "Length of SINC interpolation filter was less than 3")

#define E_SincInterpFilterLenNotOdd 355
_LOAD_ERR_TBL_ (355, "Length of SINC interpolation filter was even. Decremented by 1")

#define E_SineCurveFitDiverging 356
_LOAD_ERR_TBL_ (356, "Sine curve fit is diverging")

#define E_SourceArrayNull 357
_LOAD_ERR_TBL_ (357, "The pointer to the source array is NULL")

#define E_StartFreqToHigh 358
_LOAD_ERR_TBL_ (358, "StartFreq higher than wave scale, using FFT instead")

#define E_StartSubscriptOutOfRange 359
_LOAD_ERR_TBL_ (359, "Starting subscript out of range")

#define E_SteadyStateIdxOutOfRange 360
_LOAD_ERR_TBL_ (360, "Steady state index out of range")

#define E_TransWidthAndRippleNonZero 361
_LOAD_ERR_TBL_ (361, "Either the transition width or the ripple must be zero")

#define E_TransWidthAndRippleZero 362
_LOAD_ERR_TBL_ (362, "Either the transition width or the ripple must be non-zero")

#define E_Trig1InWave1NotFound 363
_LOAD_ERR_TBL_ (363, "Cannot find trigger1 in wave1")

#define E_Trig1InWaveNotFound 364
_LOAD_ERR_TBL_ (364, "Cannot find trigger1 in wave")

#define E_Trig2InWave2NotFound 365
_LOAD_ERR_TBL_ (365, "Cannot find trigger2 in wave2")

#define E_Trig2InWaveNotFound 366
_LOAD_ERR_TBL_ (366, "Cannot find trigger2 in wave")

#define E_TrigInWaveNotFound 367
_LOAD_ERR_TBL_ (367, "Cannot find trigger in wave")

#define E_TrigNotFound 368
_LOAD_ERR_TBL_ (368, "Trigger point not found")

#define E_UndefinedEoaa 369
_LOAD_ERR_TBL_ (369, "Undefined end of array algorithm specifier (defaulting to EA_REPEAT)")

#define E_ValueWithinDeltaNotFound 370
_LOAD_ERR_TBL_ (370, "Cannot calculate undershoot for value within delta")

#define E_XValueOutOfRange 371
_LOAD_ERR_TBL_ (371, "X value is outside range of waveform")

#define E_NbrAwgDataPointsOutOfRange 372
_LOAD_ERR_TBL_ (372, "Not enough data points for a minimum size awg file")

#define E_NbrAwgDataPointsNotModulo8 373
_LOAD_ERR_TBL_ (373, "An awg file requires a modulo-8 number of data points")

#define E_FloatingPointException 374
_LOAD_ERR_TBL_ (374, "Floating-point exception error detected")

#define E_DivideByZero 375
_LOAD_ERR_TBL_ (375, "Divide by zero occurred")

#define E_LogOfZeroOrNegValue 376
_LOAD_ERR_TBL_ (376, "Log of zero or negative value attempted")

#define E_SqrtOfNegValue 377
_LOAD_ERR_TBL_ (377, "Sqrt of negative value attempted - absolute value used")

#define E_WaveTypeAndCompInconsistant 378
_LOAD_ERR_TBL_ (378, "The wfm type is inconsistent with the wfm component")

#define E_NbrBitsOutOfRange 379
_LOAD_ERR_TBL_ (379, "The number of bits is less than one or greater than 32")

#define E_MorNisZero 380
_LOAD_ERR_TBL_ (380, "'m' or 'n' is zero")

#define E_SamplesPerChannelLTTwo 381
_LOAD_ERR_TBL_ (381, "Number of samples per channel must be greater than or equal to two")

#define E_NegNbrExpNotInt 382
_LOAD_ERR_TBL_ (382, "Attempt to take a non-integer power of a negative number")

#define E_Diagnostics 383
_LOAD_ERR_TBL_ (383, "Diagnostics: %s")

#define E_FailOpenWavFile 384	/* requires a character string */
_LOAD_ERR_TBL_ (384, "Cannot open wav file: %s")

#define E_WaveTypeBad 385
_LOAD_ERR_TBL_ (385, "Bad Waveform type")

#define E_BegIdxValOutOfRange 386
_LOAD_ERR_TBL_ (386, "Beginning index value is out of range")

#define E_EndIdxValOutOfRange 387
_LOAD_ERR_TBL_ (387, "Ending index value is out of range")

#define E_BegIdxGTEndIdx 388
_LOAD_ERR_TBL_ (388, "Beginning index value is greater than ending index value")

#define E_NumberSamplesLTOne 389
_LOAD_ERR_TBL_ (389, "Number of samples specified is less than one")

#define E_FrameLTOne 390
_LOAD_ERR_TBL_ (390, "Parallel frame specified is less than one")

#define E_PositionOutOfRange 391
_LOAD_ERR_TBL_ (391, "Position must specify at least one bit between bit 0\nand bit 20")

#define E_DestWfmArrayNull 392
_LOAD_ERR_TBL_ (392, "Pointer to array of destination waveforms is NULL")

#define E_TooManySamples 393
_LOAD_ERR_TBL_ (393, "Number of samples specified is greater than number\nof data points in waveform")

#define E_FrameTooLarge 394
_LOAD_ERR_TBL_ (394, "Parallel frame specified is too large for output\nwaveform type")

#define E_WfmCountMismatch 395
_LOAD_ERR_TBL_ (395, "Waveform count does not match number of bits in position")

#define E_SrcWfmArrayNull 396
_LOAD_ERR_TBL_ (396, "Pointer to array of source waveforms is NULL")

#define E_SizeMismatch 397
_LOAD_ERR_TBL_ (397, "Waveforms with different sizes specified")

#define E_MULawBitCountError 398
_LOAD_ERR_TBL_ (398, "Mu-Law and A-Law conversions must have bit count of eight")

#define E_NbrSegsLTOne 399
_LOAD_ERR_TBL_ (399, "The number of segments is less than one")

#define E_InvalidHistoType 400
_LOAD_ERR_TBL_ (400, "An invalid histogram type has been specified")

#define E_HistoIdxOutOfRange 401
_LOAD_ERR_TBL_ (401, "An index into a histogram is out of range")

#define E_HistoOverflow 402
_LOAD_ERR_TBL_ (402, "A histogram has overflowed")

#define E_NbrAveragesLTOne 403
_LOAD_ERR_TBL_ (403, "The number of averages is less than one")

#define E_NegHistoBin 404
_LOAD_ERR_TBL_ (404, "Negative histogram bin encountered")

#define E_SampleCountLTOne 405
_LOAD_ERR_TBL_ (405, "The sample count is less than one")

#define E_InvalidHistoCount 406
_LOAD_ERR_TBL_ (406, "The histogram count is invalid")

#define E_SineCurveFitNotConverging 407
_LOAD_ERR_TBL_ (407, "Sine curve fit is not converging")

#define E_ScaleOutOfRange 408
_LOAD_ERR_TBL_ (408, "Scale factor must be between 0.0 and 1.0")

#define E_OffsetOutOfRange 409
_LOAD_ERR_TBL_ (409, "Offset must be between -1.0 and +1.0")

#define E_WfValOutOfRange 410
_LOAD_ERR_TBL_ (410, "Data value out of range (invalid scale and offset)")

#define E_NegativeMagnitude 411
_LOAD_ERR_TBL_ (411, "A negative magnitude value was encountered in a POLAR waveform; positive magnitude value assumed")

#define E_NumCyclesLT1 412 
_LOAD_ERR_TBL_ (E_NumCyclesLT1, "Number of cycles < 1 (defaulting to 1).")

#define E_OffsetAfterEnd 413 
_LOAD_ERR_TBL_ (E_OffsetAfterEnd, "Offset after end of waveform.")

#define E_NoTransitions 414 
_LOAD_ERR_TBL_ (E_NoTransitions, "No transition found.")

#define E_OneTransition 415 
_LOAD_ERR_TBL_ (E_OneTransition, "Only one transition found.")

#define E_FewerCycles 416 
_LOAD_ERR_TBL_ (E_FewerCycles, "Didn't find requested number of cycles.")

#define E_MultiBytePosition 417 
_LOAD_ERR_TBL_ (E_MultiBytePosition, "Position must be 0 or a power of 2.")

#define E_Input1OutputWfmsDiffSizes 418 
_LOAD_ERR_TBL_ (E_Input1OutputWfmsDiffSizes, "The output waveform must be the same size as the first input waveform")

#define E_BadBinNumber 419 
_LOAD_ERR_TBL_ (E_BadBinNumber, "Bin number negative or too large")

#define E_BadBWLimit 420 
_LOAD_ERR_TBL_ (E_BadBWLimit, "Band width limit out of range; output waveforms will show full frequency range")

#define E_MaskOverlap 421 
_LOAD_ERR_TBL_ (E_MaskOverlap, "Overlapping masks found in mask array")

#define E_ZeroMask 422 
_LOAD_ERR_TBL_ (E_ZeroMask, "Zero mask found in mask array")

#define E_FundamentalBinLTZero 423
_LOAD_ERR_TBL_ (E_FundamentalBinLTZero, "Fundamental bin number less than zero")

#define E_HistExceedCpRange 424
_LOAD_ERR_TBL_ (E_HistExceedCpRange, "INL histogram weighted sample count exceeds CP range")

#define E_IdxOutsideWf 425
_LOAD_ERR_TBL_ (E_IdxOutsideWf, "Index outside of waveform array")

#define E_WindowGTWf 426
_LOAD_ERR_TBL_ (E_WindowGTWf, "First window goes past end of input wf")

#define E_ScaleLEZero 427
_LOAD_ERR_TBL_ (E_ScaleLEZero, "Input wf scale is less than or equal to zero")

#define E_StartLTZero 428
_LOAD_ERR_TBL_ (E_StartLTZero, "Start less than zero")

#define E_WindowLTScale 429
_LOAD_ERR_TBL_ (E_WindowLTScale, "Window size is less than wave scale")

#define E_StepLTScale 430
_LOAD_ERR_TBL_ (E_StepLTScale, "Step size is less than wave scale")

#define E_PhaseOutOfRange 431
_LOAD_ERR_TBL_ (E_PhaseOutOfRange, "Phase must be from -2PI to +2PI")

#define E_PointerNull 432
_LOAD_ERR_TBL_ (E_PointerNull, "Pointer to required parameter is NULL.")

#define E_OutputAllNull 433 
_LOAD_ERR_TBL_ (E_OutputAllNull, "At least one output must be non-NULL.")

#define E_DataLossWarning 434
_LOAD_ERR_TBL_ (E_DataLossWarning, "Data loss in reordered output because the number of samples and the number\nof output cycles share a common factor not shared with number of input cycles.")

#define E_InCyclesInvalid 435
_LOAD_ERR_TBL_ (E_InCyclesInvalid, "Input cycle count is equal to zero")

#define E_ReorderWfArchaicPointer 436
_LOAD_ERR_TBL_ (E_ReorderWfArchaicPointer, "reorder_wf() no longer calculates idx_start and idx_incr, no value is stored.")

#define E_PhaseRedundancy 437
_LOAD_ERR_TBL_ (E_PhaseRedundancy, "Phase redundancy in input data because the number of \nsamples and the number of input cycles share a common factor not shared with \nnumber of output cycles.  The number of output cycles generated is a multiple \nof the requested number.")

#define E_InvalidAwgFileVersion 438
_LOAD_ERR_TBL_ (E_InvalidAwgFileVersion, "AWG file version must be \"0 1 0\" or \"0 2 0\"")

#define E_AwgInvalidRange 439
_LOAD_ERR_TBL_ (E_AwgInvalidRange, "AWG file maxval must be greater than or equal to minval")

#define E_AwgInvalidCodeRange 440
_LOAD_ERR_TBL_ (E_AwgInvalidCodeRange, "AWG file maxcode must be at least 2 greater than mincode")

#define E_AwgFileSyntax 441
_LOAD_ERR_TBL_ (E_AwgFileSyntax, "AWG file syntax error: %s")

#define E_EventWaitTimeout 442
_LOAD_ERR_TBL_ (E_EventWaitTimeout, "Wait for event time out occured")

#define E_InvalidTimeoutValue 443
_LOAD_ERR_TBL_ (E_InvalidTimeoutValue, "Time out less than or equal zero")

#define E_AhiloLTOne 444
_LOAD_ERR_TBL_ (E_AhiloLTOne, "Ahilo is less than one")

#define E_NconstLTAhilo 445
_LOAD_ERR_TBL_ (E_NconstLTAhilo, "Nconst is less than ahilo")

#define E_StepLT2NconstPlusOne 446
_LOAD_ERR_TBL_ (E_StepLT2NconstPlusOne, "Step is less than (2*nconst+1)")

#define E_RemainSamplesGTWaveSize 447
_LOAD_ERR_TBL_ (E_RemainSamplesGTWaveSize, "Number samples to remain on other side of threshold for valid crossing is > waveform size")

#define E_StepLTWindow 448
_LOAD_ERR_TBL_ (E_StepLTWindow, "Step size is less than window size")

#define E_LowerGTUpperClip 449
_LOAD_ERR_TBL_ (E_LowerGTUpperClip, "A 'lower' clipping value is greater than an 'upper' clipping value")

#define E_InvalidWfComponent 450
_LOAD_ERR_TBL_ (E_InvalidWfComponent, "The waveform component is invalid")

/*
 * For use by cp_execute_function().
 */
#define E_ArrayPtrDataNull 451
_LOAD_ERR_TBL_ (E_ArrayPtrDataNull, "CP INTERNAL ERROR: The pointer parameter to the array data is NULL")

#define E_ResponseMsgLength 452
_LOAD_ERR_TBL_ (E_ResponseMsgLength, "CP INTERNAL ERROR: Response message length overrun")

#define E_ExceedNumHandles 453
_LOAD_ERR_TBL_ (E_ExceedNumHandles, "CP INTERNAL ERROR: Exceeded number of available handles")

#define E_ExceedNumParams 454
_LOAD_ERR_TBL_ (E_ExceedNumParams, "CP INTERNAL ERROR: Exceeded number of available parameters")

#define E_IllegalIoParamType 455
_LOAD_ERR_TBL_ (E_IllegalIoParamType, "CP INTERNAL ERROR: Illegal I/O parameter type")

#define E_BadParamType 456
_LOAD_ERR_TBL_ (E_BadParamType, "CP INTERNAL ERROR: Bad parameter type sent")

#define E_BadParamIoIndicator 457
_LOAD_ERR_TBL_ (E_BadParamIoIndicator, "CP INTERNAL ERROR: Bad parameter I/O indicator")

#define E_UnableToExecute 458
_LOAD_ERR_TBL_ (E_UnableToExecute, "CP ERROR: Remote DSP function not supported on CP1")

#define E_IllegalReturnType 459
_LOAD_ERR_TBL_ (E_IllegalReturnType, "CP INTERNAL ERROR: Illegal remote function return type")

#define E_UnknownReturnType 460
_LOAD_ERR_TBL_ (E_UnknownReturnType, "CP INTERNAL ERROR: Unknown remote function return type")

/*
 * Pulse function errors.
 */
#define E_LeftIndexOutside 500
_LOAD_ERR_TBL_ (500, "Left search index outside array bounds")

#define E_RightIndexOutside 501
_LOAD_ERR_TBL_ (501, "Right search index outside array bounds")

#define E_RightIndexLELeftIndex 502
_LOAD_ERR_TBL_ (502, "Right search index is less than or equal to\nleft search index")

#define E_PulseReferenceOutside 503
_LOAD_ERR_TBL_ (503, "The index at which to calculate the pulse reference\nlevel is outside array bounds")

#define E_PulseReferenceInsidePulse 504
_LOAD_ERR_TBL_ (504, "The index at which to calculate the pulse reference level\nis within the pulse area")

#define E_NumberAveLTOne 505
_LOAD_ERR_TBL_ (505, "The parameter required for averaging the pulse amplitude and reference level was less than 1, set to 1")

#define E_PulseAveIntoTrans 506
_LOAD_ERR_TBL_ (506, "The pulse amplitude may be inaccurate since the averaging area extended into the pulse transition region")

#define E_EOAAAmplitudeUsed 507
_LOAD_ERR_TBL_ (507, "The end-of-array algorithm was used to calculate the pulse amplitude")

#define E_InvalidCrossParam 508
_LOAD_ERR_TBL_ (508, "The parameter required to validate cross points was less than 1, set to 1")

#define E_InvalidPulseParam 509
_LOAD_ERR_TBL_ (509, "The proximal, mesial, and distal fractions are inconsistent, default values are being used")

#define E_BadPulse 510
_LOAD_ERR_TBL_ (510, "Insufficient edge information to define pulse")

#define E_PulseSampleCountLTZero 511
_LOAD_ERR_TBL_ (511, "The number of waveform samples that must stay above or below the calculated level was less than or equal to zero, it has been set to 1")

#define E_NoDutyFactor 512
_LOAD_ERR_TBL_ (512, "There was insufficient data to determine the duty factor of the input waveform")

#define E_DutyFactorCrossOutsideRight 513
_LOAD_ERR_TBL_ (513, "At least one of the crossing points used to determine the duty factor is beyond the rightmost array index")

#define  E_DutyFactorCrossOutsideLeft 514
_LOAD_ERR_TBL_ (514, "At least one of the crossing points used to determine the duty factor is before the leftmost array index")

#define E_PulseAllOutputNull 515
_LOAD_ERR_TBL_ (515, "At least one output location must be non-NULL")

#define E_Pulse50percentLTOne 516
_LOAD_ERR_TBL_ (516, "The parameter specified for minimum consecutive number of elements beyond the 50% level was less than 1, set to 1.")

#define E_PulseAboveBelowLEZero 517
_LOAD_ERR_TBL_ (517,  "The number of waveform samples that must stay above or below the calculated level was less than or equal to zero, it has been set to 1")

#define E_NoFrequency 518
_LOAD_ERR_TBL_ (518, "There was insufficient data to determine the frequency of the input waveform")

#define E_FrequencyCrossOutsideRight 519
_LOAD_ERR_TBL_ (519, "At least one of the crossing points used to determine the frequency is beyond the rightmost array index")

#define E_FrequencyCrossOutsideLeft 520
_LOAD_ERR_TBL_ (520, "At least one of the crossing points used to determine the frequency is before the leftmost array index")

#define E_PulseAmplitudeZero 521
_LOAD_ERR_TBL_ (521, "Amplitude is zero--can't make histogram")

#define E_NoTwoPeaks 522
_LOAD_ERR_TBL_ (522, "Cannot find two distinct peaks in histogram")

#define E_EOAACrossUsed 523
_LOAD_ERR_TBL_ (523, "End-of-array algorithm used to compute cross point, value may be inaccurate")

#define E_InvalidHistType 524
_LOAD_ERR_TBL_ (524, "Specified type of histogram evaluation unknown--MODE used")

#define E_PulseHiLowHist 525
_LOAD_ERR_TBL_ (525, "Error in calculation of high and low states in histogram")

#define E_EndPointRepeat 526
_LOAD_ERR_TBL_ (526, "End point of waveform was used repeatedly for interpolation, values may be inaccurate")

#define E_PulseCenterNotFound 527
_LOAD_ERR_TBL_ (527, "The pulse center(s) could not be located; the pulse top and bottom values have been calculated as the maximum and minimum waveform values")

#define E_NoPeriod 528
_LOAD_ERR_TBL_ (528, "There was insufficient data to determine the period of the input waveform")

#define E_PeroidCrossOutsideRight 529
_LOAD_ERR_TBL_ (529, "At least one of the crossing points used to determine the period is beyond the rightmost array index")

#define E_PeroidCrossOutsideLeft 530
_LOAD_ERR_TBL_ (530, "At least one of the crossing points used to determine the period is before the leftmost array index")

#define E_InvalidFraction 531
_LOAD_ERR_TBL_ (531, "Fraction less than zero or greater than one")

#define E_PulseNotFound 532
_LOAD_ERR_TBL_ (532, "No pulse beyond specified amplitude in specified interval")

#define E_PulseEndNotFound 533
_LOAD_ERR_TBL_ (533, "End of pulse not found in specified interval, end of interval assumed")

#define E_PulsePeakNotFound 534
_LOAD_ERR_TBL_ (534, "Peak of pulse not found")

#define E_EOAAParabolaUsed 535
_LOAD_ERR_TBL_ (535, "End of array algorithm used to compute one element for parabola fitting, result may not be accurate")

#define E_ProximalNotFound 536
_LOAD_ERR_TBL_ (536, "No proximal point in interval specified")

#define E_DistalNotFound 537
_LOAD_ERR_TBL_ (537, "No distal point in interval specified")

#define E_PulseBinsLTThree 538
_LOAD_ERR_TBL_ (538, "Number of bins set to a number less than 3")

#define E_DelSysMkrType 539
_LOAD_ERR_TBL_ (539, "Attempt to remove a 'system' marker type")

#define E_MkrTypeNotFound 540
_LOAD_ERR_TBL_ (540, "Marker type does not exist")

#define E_MkrListNull 541
_LOAD_ERR_TBL_ (541, "A marker list is NULL")

#define E_CurrMkrNodeNull 542
_LOAD_ERR_TBL_ (542, "The current marker node is NULL")

#define E_MkrDataLabelAlreadyExists 543
_LOAD_ERR_TBL_ (543, "A marker data label already exists")

#define E_MkrDataLabelNotFound 544
_LOAD_ERR_TBL_ (544, "A marker data label cannot be found")

#define E_MkrDataTypeNotInt 545
_LOAD_ERR_TBL_ (545, "The data type for the passed data label is not MK_DATA_INT")

#define E_MkrDataTypeNotDbl 546
_LOAD_ERR_TBL_ (546, "The data type for the passed data label is not MK_DATA_DBL")

#define E_MkrDataTypeNotText 547
_LOAD_ERR_TBL_ (547, "The data type for the passed data label is not MK_DATA_TEXT")

#define E_CurrMkrNull 548
_LOAD_ERR_TBL_ (548, "The current marker in the passed marker list is NULL")

#define E_InvalidCase 549
_LOAD_ERR_TBL_ (549, "Internal error -- invalid case in switch statement")

#define E_InvalidMarkerPos 550
_LOAD_ERR_TBL_ (550, "The passed marker position does not exist in the marker list")

#define E_FundBinToLargeOddTDWF 551
_LOAD_ERR_TBL_ (551, "The fundamental bin is greater than the highest frequency bin (for an odd-length, time-domain waveform)")

#define E_FundBinToLargeEvenTDWF 552
_LOAD_ERR_TBL_ (552, "The fundamental bin is greater than or equal to the highest frequency bin (for an even-length, time-domain waveform)")

#define E_BadlyFormedHistogram 553
_LOAD_ERR_TBL_ (553, "Badly formed histogram -- can't find middle bin")

/*
 *      DSP bit-wise operation errors
 */
#define E_InvalidBooleanOperation 575
_LOAD_ERR_TBL_ (E_InvalidBooleanOperation, "Invalid boolean operation, must be AND, OR or XOR.")

#define E_InvalidShiftDirection 576 
_LOAD_ERR_TBL_ (E_InvalidShiftDirection, "Invalid shift direction, must be DIR_LEFT or DIR_RIGHT.")

#define E_NegativeShiftCount 577 
_LOAD_ERR_TBL_ (E_NegativeShiftCount, "Negative shift count.")

#define E_OversizeShiftCount 578 
_LOAD_ERR_TBL_ (E_OversizeShiftCount, "Shift count >= sizeof(int).")

#define E_BitMaskZero 579
_LOAD_ERR_TBL_ (E_BitMaskZero, "Bit mask cannot be zero.")


#undef	_LOAD_ERR_TBL_

#endif	/* DSP_ERRORS_H_INCLUDED */
