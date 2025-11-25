//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: GlobalsDgo.hxx
// Created: Sep 27, 1995
// Description:
//
//  07/29/96  -jmd-  Adapted all classes for D50


#ifndef GLOBALSDGO_HXX
#define GLOBALSDGO_HXX


#include <tester_config.h>

extern const char     *kBase32Prefix;     // "W" used in wtm pattern file
extern const char     *kBase16Prefix;     // "H"
extern const char     *kBase16PrefixAlt;  // 0X"

extern const float    kMaxTestRateFrequency;  // 100E6
extern const int32    kCpmStartAddressDefault;  // 2 ( D100 )


//  TDiagObj Class
extern const int32    kDefaultDiagObjBufferSize;  //  1k

extern const int32    kWtmaDefault;     // 4

extern const int32    kCpmWtmaMemorySize;
extern const int32    kDpmWtmaMemorySize;

extern const int32    kCpmEmmaMemorySize;
extern const int32    kDpmEmmaMemorySize;

extern const int32    kPinsPerPinDataBank;   // for TPinData class

extern const int32    kWtmMemoryMask;

extern const int32    kCpmWtmaMemoryMask;
extern const int32    kDpmWtmaMemoryMask;

extern const int32    kCpmEmmMemoryFormat;  // 32
extern const int32    kDpmEmmMemoryFormat;  // 32

//  TPatternData classes
extern const int32    kCpmMemoryFormat;
extern const int32    kDpmMemoryFormat;
extern const int32    kWtmMemoryFormat;
extern const int32    kEmmMemoryFormat;

extern const int32    kEmmMemoryMask;

//  TPinData classes
extern const int32    kPinsPerEmmBank;  // 16
extern const int32    kPinsPerWtmBank;  // 16


//  InsData class
extern const int32    kCpmControlInsDataDefault;  // 0
extern const int32    kDpmControlInsDataDefault;  // 0

extern const int32    kMaxCharsPerLabel;            // the max chars that a $Label can be
extern const char     *kLabelSeparator;             // " "   between $Label and next object
extern const char     *kInsGroupStartDelimiter;     // "<"
extern const char     *kInsGroupEndDelimiter;       // ">"
extern const char     *kInsGroupSeparator;          // ","
extern const char     *kLabelStartDelimiter;        // "$"
extern const char     *kPatternDataStartDelimiter;  // '*'
extern const char     *kPatternDataEndDelimiter;    // '*'

//  PatternInsData Class
extern const char     *kDpmPatternInsDataDefault;   // "0"

//  DiskFileDescription Class
extern const char     *kDiskFilePathDefault;        // "./"

//  FileLine Class
extern const int32    kMaxCharsPerFileLine;   //  max chars for fgets( ) to read
extern const char     *kCommentStartDelimiter;
extern const char     *kCommentEndDelimiter;
extern const int32    kEndOfFileFilePosition;
extern const char     *kStartOfDataObjectDelimiter;  //  "{"
extern const char     *kEndOfDataObjectDelimiter;    //  "}"
extern const char     *kEndOfDataLineDelimiter;      //  ";"

//  PatternInfo class
extern const char     *kPinDefKeyWord;       //  "Pins"
extern const char     *kLoadAddressKeyWord;  //  "LoadAddress"

//  PinDef Class
extern const char     *kPinDefDefault;       //  default string if not in file = "0...511"

//  Primitives Defaults
extern const int32    kDataAddressDefault;   //  0x00000000
extern const int32    kLoadAddressDefault;   //  0x00000000

void TurnAutoIncrementOff( );
void TurnAutoIncrementOn( );


// Local Variables:
// mode: c++
// End:
#endif
