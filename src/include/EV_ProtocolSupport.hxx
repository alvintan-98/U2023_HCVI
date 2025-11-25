#ifndef EV_PROTOCOL_SUPPORT_HXX
#define EV_PROTOCOL_SUPPORT_HXX

//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: EV_ProtocolSupport.hxx
//
// Created: September, 2010
//
// Function: This file contains support class and function declarations of Generic Protocol Engine for the serdes (HSIO) instrument.
//
// History:
//    9/23/10   NMR  Initial version
//


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Forward declarations of classes used by 8b/10b Coding Table
class ev8b10bCodingElement;
class ev8b10bCodingTable;

// Forward declarations of classes used by Protocol State Table
class evProtocolStateBaseElement;
class evProtocolStateType1Element;
class evProtocolStateType2Element;
class evProtocolStatePacket;
class evProtocolStateTable;

// Other c-struct / class forward declarations
struct ev_packet_element_c_struct;
struct ev_packet_rules_c_struct;
struct ev_packet_type_c_struct;
struct ev_code_c_struct;

// Forward declarations of classes exported for user to use for Generic Protocol Engine
class evBitStream;
class evPacket;
class evPacketProcessor;

// Forward declaration of struct exported for user to use for Generic Protocol Engine
struct evPacketDataSection;

typedef bool (*funcPtrElemType1)(const evPacketProcessor &, evBitStream &, evPacketDataSection &, int, int, int);
typedef bool (*funcPtrElemType2)(const evPacketProcessor &, evBitStream &, evPacketDataSection &, int, int, int, int, int);


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

enum evElementType {
    EV_ET_Invalid = 0,
    EV_ET_Type1   = 1,
    EV_ET_Type2   = 2
}; // enum evElementType

// ---------------------------------------------------------------------------

enum evCodeFlag {
    EV_CF_Invalid        = 0,  // Invalid  type symbol code indicator
    EV_CF_Data           = 1,  // Data     type symbol code indicator
    EV_CF_Control        = 2,  // Control  type symbol code indicator
    EV_CF_AllData        = 3,  // Special Data    (Dx.x) type symbol code indicator
    EV_CF_AllControl     = 4,  // Special Control (Kx.x) type symbol code indicator
    EV_CF_Lookup         = 5,  // Reserved lookup symbol code indicator
    EV_CF_AllDataControl = 6   // Used for the findSymbol () method check whether given symbol code is valid or not
}; // enum evCodeFlag

// ---------------------------------------------------------------------------

enum evBitStreamType {
    EV_BST_RawBits,     // packet starts at any bit  boundry
    EV_BST_RawSymbols   // packet starts at any word boundry (even for 10-bit data)
}; // enum evBitStreamType

// ---------------------------------------------------------------------------

enum evPacketSectionId {
    EV_PSI_Header = 0,
    EV_PSI_Body   = 1,
    EV_PSI_Tail   = 2,
    EV_PSI_MAX_SECTION_ID
}; // enum evPacketSectionId

// ---------------------------------------------------------------------------

// Bit-field type enum status, so as multiple bits could be set to indicate mixed status
enum evPacketStatus {
    EV_PS_Virgin    = 0x0000,
    EV_PS_Valid     = 0x0001,
    EV_PS_Complete  = 0x0002,
    EV_PS_Partial   = 0x0004,
    EV_PS_Malformed = 0x1000
}; // enum evPacketStatus

// ---------------------------------------------------------------------------

enum evPacketSectionDataType {
    EV_PSDT_RawBits,
    EV_PSDT_RawSymbols,
    EV_PSDT_Encoded8b10b
}; // enum evPacketSectionDataType

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// C-structs which allows configuration of generic protocol engine
// ---------------------------------------------------------------------------

struct ev_packet_element_c_struct {
    evElementType type;
    funcPtrElemType1 type1_fptr;
    int type1_param1;
    int type1_param2;
    int type1_param3;
    funcPtrElemType2 type2_fptr;
    int type2_param1;
    int type2_param2;
    int type2_param3;
    int type2_param4;
    int type2_param5;
}; // struct ev_packet_element_c_struct

// ---------------------------------------------------------------------------

struct ev_packet_rules_c_struct {
    int numElements;                           // 0 to n as number of header elements
    ev_packet_element_c_struct *elementArray;  // array of rule elements
}; // struct ev_packet_rules_c_struct

// ---------------------------------------------------------------------------

struct ev_packet_type_c_struct {
    char packetName[8];
    ev_packet_rules_c_struct *headerRules;
    ev_packet_rules_c_struct *bodyRules;
    ev_packet_rules_c_struct *trailerRules;
}; // struct ev_packet_type_c_struct

// ---------------------------------------------------------------------------

struct ev_code_c_struct {
    char code_name[8];          // symbol / code name
    short code_id;	        // 8-bit symbol id for data and 9-bit symbol id for control (with BIT_8 set to true)
    short pos_dis_value;        // corresponding 10bit +ve disparity value (current RD -ve)
    short neg_dis_value;        // corresponding 10bit -ve disparity value (current RD +ve)
    short flip_rd;              // running disparity gets flipped or not
    evCodeFlag code_flag;       // Type of the symbol
}; // struct ev_code_c_struct


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif // #ifndef EV_PROTOCOL_SUPPORT_HXX
