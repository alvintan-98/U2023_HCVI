#ifndef EV_PROTOCOL_DATA_SUPPORT_HXX
#define EV_PROTOCOL_DATA_SUPPORT_HXX
//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: EV_ProtocolDataSupport.hxx
//
// Created: September, 2010
//
// Function: This file contains sample support data structures of Generic Protocol Engine for the serdes (HSIO) instrument.
//
// History:
//    9/23/10   NMR  Initial version
//

#ifndef EV_PROTOCOL_SUPPORT_HXX
#include <EV_ProtocolSupport.hxx>
#endif

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

struct ev_code_c_struct ev_default_8b10b_code_array[] = {

    //symbol name
    //      , decoded value
    //            , bit inverted pos disparity 10 bit value (current RD -ve)
    //                   , bit inverted neg disparity 10 bit value (current RD +ve)
    //                          , flip/don't flip (used for data creation, not reading a data stream)
    //                             , symbol type
    //                                                // normal pos disparity 10 bit value
    //                                                        , normal neg disparity 10 bit value
    //-------- Start of data symbols -------------------------------
    { "D0.0",    0, 0x0B9, 0x346, 0, EV_CF_Data }, // 0x274, 0x18B
    { "D1.0",    1, 0x0AE, 0x351, 0, EV_CF_Data }, // 0x1D4, 0x22B
    { "D2.0",    2, 0x0AD, 0x352, 0, EV_CF_Data }, // 0x2D4, 0x12B
    { "D3.0",    3, 0x363, 0x0A3, 1, EV_CF_Data }, // 0x31B, 0x314
    { "D4.0",    4, 0x0AB, 0x354, 0, EV_CF_Data }, // 0x354, 0x0AB
    { "D5.0",    5, 0x365, 0x0A5, 1, EV_CF_Data }, // 0x29B, 0x294
    { "D6.0",    6, 0x366, 0x0A6, 1, EV_CF_Data }, // 0x19B, 0x194
    { "D7.0",    7, 0x347, 0x0B8, 1, EV_CF_Data }, // 0x38B, 0x074
    { "D8.0",    8, 0x0A7, 0x358, 0, EV_CF_Data }, // 0x394, 0x06B
    { "D9.0",    9, 0x369, 0x0A9, 1, EV_CF_Data }, // 0x25B, 0x254
    { "D10.0",  10, 0x36A, 0x0AA, 1, EV_CF_Data }, // 0x15B, 0x154
    { "D11.0",  11, 0x34B, 0x08B, 1, EV_CF_Data }, // 0x34B, 0x344
    { "D12.0",  12, 0x36C, 0x0AC, 1, EV_CF_Data }, // 0x0DB, 0x0D4
    { "D13.0",  13, 0x34D, 0x08D, 1, EV_CF_Data }, // 0x2CB, 0x2C4
    { "D14.0",  14, 0x34E, 0x08E, 1, EV_CF_Data }, // 0x1CB, 0x1C4
    { "D15.0",  15, 0x0BA, 0x345, 0, EV_CF_Data }, // 0x174, 0x28B
    { "D16.0",  16, 0x0B6, 0x349, 0, EV_CF_Data }, // 0x1B4, 0x24B
    { "D17.0",  17, 0x371, 0x0B1, 1, EV_CF_Data }, // 0x23B, 0x234
    { "D18.0",  18, 0x372, 0x0B2, 1, EV_CF_Data }, // 0x13B, 0x134
    { "D19.0",  19, 0x353, 0x093, 1, EV_CF_Data }, // 0x32B, 0x324
    { "D20.0",  20, 0x374, 0x0B4, 1, EV_CF_Data }, // 0x0BB, 0x0B4
    { "D21.0",  21, 0x355, 0x095, 1, EV_CF_Data }, // 0x2AB, 0x2A4
    { "D22.0",  22, 0x356, 0x096, 1, EV_CF_Data }, // 0x1AB, 0x1A4
    { "D23.0",  23, 0x097, 0x368, 0, EV_CF_Data }, // 0x3A4, 0x05B
    { "D24.0",  24, 0x0B3, 0x34C, 0, EV_CF_Data }, // 0x334, 0x0CB
    { "D25.0",  25, 0x359, 0x099, 1, EV_CF_Data }, // 0x26B, 0x264
    { "D26.0",  26, 0x35A, 0x09A, 1, EV_CF_Data }, // 0x16B, 0x164
    { "D27.0",  27, 0x09B, 0x364, 0, EV_CF_Data }, // 0x364, 0x09B
    { "D28.0",  28, 0x35C, 0x09C, 1, EV_CF_Data }, // 0x0EB, 0x0E4
    { "D29.0",  29, 0x09D, 0x362, 0, EV_CF_Data }, // 0x2E4, 0x11B
    { "D30.0",  30, 0x09E, 0x361, 0, EV_CF_Data }, // 0x1E4, 0x21B
    { "D31.0",  31, 0x0B5, 0x34A, 0, EV_CF_Data }, // 0x2B4, 0x14B
    { "D0.1",   32, 0x279, 0x246, 1, EV_CF_Data }, // 0x279, 0x189
    { "D1.1",   33, 0x26E, 0x251, 1, EV_CF_Data }, // 0x1D9, 0x229
    { "D2.1",   34, 0x26D, 0x252, 1, EV_CF_Data }, // 0x2D9, 0x129
    { "D3.1",   35, 0x263, 0x263, 0, EV_CF_Data }, // 0x319, 0x319
    { "D4.1",   36, 0x26B, 0x254, 1, EV_CF_Data }, // 0x359, 0x0A9
    { "D5.1",   37, 0x265, 0x265, 0, EV_CF_Data }, // 0x299, 0x299
    { "D6.1",   38, 0x266, 0x266, 0, EV_CF_Data }, // 0x199, 0x199
    { "D7.1",   39, 0x247, 0x278, 0, EV_CF_Data }, // 0x389, 0x079
    { "D8.1",   40, 0x267, 0x258, 1, EV_CF_Data }, // 0x399, 0x069
    { "D9.1",   41, 0x269, 0x269, 0, EV_CF_Data }, // 0x259, 0x259
    { "D10.1",  42, 0x26A, 0x26A, 0, EV_CF_Data }, // 0x159, 0x159
    { "D11.1",  43, 0x24B, 0x24B, 0, EV_CF_Data }, // 0x349, 0x349
    { "D12.1",  44, 0x26C, 0x26C, 0, EV_CF_Data }, // 0x0D9, 0x0D9
    { "D13.1",  45, 0x24D, 0x24D, 0, EV_CF_Data }, // 0x2C9, 0x2C9
    { "D14.1",  46, 0x24E, 0x24E, 0, EV_CF_Data }, // 0x1C9, 0x1C9
    { "D15.1",  47, 0x27A, 0x245, 1, EV_CF_Data }, // 0x179, 0x289
    { "D16.1",  48, 0x276, 0x249, 1, EV_CF_Data }, // 0x1B9, 0x249
    { "D17.1",  49, 0x271, 0x271, 0, EV_CF_Data }, // 0x239, 0x239
    { "D18.1",  50, 0x272, 0x272, 0, EV_CF_Data }, // 0x139, 0x139
    { "D19.1",  51, 0x253, 0x253, 0, EV_CF_Data }, // 0x329, 0x329
    { "D20.1",  52, 0x274, 0x274, 0, EV_CF_Data }, // 0x0B9, 0x0B9
    { "D21.1",  53, 0x255, 0x255, 0, EV_CF_Data }, // 0x2A9, 0x2A9
    { "D22.1",  54, 0x256, 0x256, 0, EV_CF_Data }, // 0x1A9, 0x1A9
    { "D23.1",  55, 0x257, 0x268, 1, EV_CF_Data }, // 0x3A9, 0x059
    { "D24.1",  56, 0x273, 0x24C, 1, EV_CF_Data }, // 0x339, 0x0C9
    { "D25.1",  57, 0x259, 0x259, 0, EV_CF_Data }, // 0x269, 0x269
    { "D26.1",  58, 0x25A, 0x25A, 0, EV_CF_Data }, // 0x169, 0x169
    { "D27.1",  59, 0x25B, 0x264, 1, EV_CF_Data }, // 0x369, 0x099
    { "D28.1",  60, 0x25C, 0x25C, 0, EV_CF_Data }, // 0x0E9, 0x0E9
    { "D29.1",  61, 0x25D, 0x262, 1, EV_CF_Data }, // 0x2E9, 0x119
    { "D30.1",  62, 0x25E, 0x261, 1, EV_CF_Data }, // 0x1E9, 0x219
    { "D31.1",  63, 0x275, 0x24A, 1, EV_CF_Data }, // 0x2B9, 0x149
    { "D0.2",   64, 0x2B9, 0x286, 1, EV_CF_Data }, // 0x275, 0x185
    { "D1.2",   65, 0x2AE, 0x291, 1, EV_CF_Data }, // 0x1D5, 0x225
    { "D2.2",   66, 0x2AD, 0x292, 1, EV_CF_Data }, // 0x2D5, 0x125
    { "D3.2",   67, 0x2A3, 0x2A3, 0, EV_CF_Data }, // 0x315, 0x315
    { "D4.2",   68, 0x2AB, 0x294, 1, EV_CF_Data }, // 0x355, 0x0A5
    { "D5.2",   69, 0x2A5, 0x2A5, 0, EV_CF_Data }, // 0x295, 0x295
    { "D6.2",   70, 0x2A6, 0x2A6, 0, EV_CF_Data }, // 0x195, 0x195
    { "D7.2",   71, 0x287, 0x2B8, 0, EV_CF_Data }, // 0x385, 0x075
    { "D8.2",   72, 0x2A7, 0x298, 1, EV_CF_Data }, // 0x395, 0x065
    { "D9.2",   73, 0x2A9, 0x2A9, 0, EV_CF_Data }, // 0x255, 0x255
    { "D10.2",  74, 0x2AA, 0x2AA, 0, EV_CF_Data }, // 0x155, 0x155
    { "D11.2",  75, 0x28B, 0x28B, 0, EV_CF_Data }, // 0x345, 0x345
    { "D12.2",  76, 0x2AC, 0x2AC, 0, EV_CF_Data }, // 0x0D5, 0x0D5
    { "D13.2",  77, 0x28D, 0x28D, 0, EV_CF_Data }, // 0x2C5, 0x2C5
    { "D14.2",  78, 0x28E, 0x28E, 0, EV_CF_Data }, // 0x1C5, 0x1C5
    { "D15.2",  79, 0x2BA, 0x285, 1, EV_CF_Data }, // 0x175, 0x285
    { "D16.2",  80, 0x2B6, 0x289, 1, EV_CF_Data }, // 0x1B5, 0x245
    { "D17.2",  81, 0x2B1, 0x2B1, 0, EV_CF_Data }, // 0x235, 0x235
    { "D18.2",  82, 0x2B2, 0x2B2, 0, EV_CF_Data }, // 0x135, 0x135
    { "D19.2",  83, 0x293, 0x293, 0, EV_CF_Data }, // 0x325, 0x325
    { "D20.2",  84, 0x2B4, 0x2B4, 0, EV_CF_Data }, // 0x0B5, 0x0B5
    { "D21.2",  85, 0x295, 0x295, 0, EV_CF_Data }, // 0x2A5, 0x2A5
    { "D22.2",  86, 0x296, 0x296, 0, EV_CF_Data }, // 0x1A5, 0x1A5
    { "D23.2",  87, 0x297, 0x2A8, 1, EV_CF_Data }, // 0x3A5, 0x055
    { "D24.2",  88, 0x2B3, 0x28C, 1, EV_CF_Data }, // 0x335, 0x0C5
    { "D25.2",  89, 0x299, 0x299, 0, EV_CF_Data }, // 0x265, 0x265
    { "D26.2",  90, 0x29A, 0x29A, 0, EV_CF_Data }, // 0x165, 0x165
    { "D27.2",  91, 0x29B, 0x2A4, 1, EV_CF_Data }, // 0x365, 0x095
    { "D28.2",  92, 0x29C, 0x29C, 0, EV_CF_Data }, // 0x0E5, 0x0E5
    { "D29.2",  93, 0x29D, 0x2A2, 1, EV_CF_Data }, // 0x2E5, 0x115
    { "D30.2",  94, 0x29E, 0x2A1, 1, EV_CF_Data }, // 0x1E5, 0x215
    { "D31.2",  95, 0x2B5, 0x28A, 1, EV_CF_Data }, // 0x2B5, 0x145
    { "D0.3",   96, 0x339, 0x0C6, 1, EV_CF_Data }, // 0x273, 0x18C
    { "D1.3",   97, 0x32E, 0x0D1, 1, EV_CF_Data }, // 0x1D3, 0x22C
    { "D2.3",   98, 0x32D, 0x0D2, 1, EV_CF_Data }, // 0x2D3, 0x12C
    { "D3.3",   99, 0x0E3, 0x323, 0, EV_CF_Data }, // 0x31C, 0x313
    { "D4.3",  100, 0x32B, 0x0D4, 1, EV_CF_Data }, // 0x353, 0x0AC
    { "D5.3",  101, 0x0E5, 0x325, 0, EV_CF_Data }, // 0x29C, 0x293
    { "D6.3",  102, 0x0E6, 0x326, 0, EV_CF_Data }, // 0x19C, 0x193
    { "D7.3",  103, 0x0C7, 0x338, 0, EV_CF_Data }, // 0x38C, 0x073
    { "D8.3",  104, 0x327, 0x0D8, 1, EV_CF_Data }, // 0x393, 0x06C
    { "D9.3",  105, 0x0E9, 0x329, 0, EV_CF_Data }, // 0x25C, 0x253
    { "D10.3", 106, 0x0EA, 0x32A, 0, EV_CF_Data }, // 0x15C, 0x153
    { "D11.3", 107, 0x0CB, 0x30B, 0, EV_CF_Data }, // 0x34C, 0x343
    { "D12.3", 108, 0x0EC, 0x32C, 0, EV_CF_Data }, // 0x0DC, 0x0D3
    { "D13.3", 109, 0x0CD, 0x30D, 0, EV_CF_Data }, // 0x2CC, 0x2C3
    { "D14.3", 110, 0x0CE, 0x30E, 0, EV_CF_Data }, // 0x1CC, 0x1C3
    { "D15.3", 111, 0x33A, 0x0C5, 1, EV_CF_Data }, // 0x173, 0x28C
    { "D16.3", 112, 0x336, 0x0C9, 1, EV_CF_Data }, // 0x1B3, 0x24C
    { "D17.3", 113, 0x0F1, 0x331, 0, EV_CF_Data }, // 0x23C, 0x233
    { "D18.3", 114, 0x0F2, 0x332, 0, EV_CF_Data }, // 0x13C, 0x133
    { "D19.3", 115, 0x0D3, 0x313, 0, EV_CF_Data }, // 0x32C, 0x323
    { "D20.3", 116, 0x0F4, 0x334, 0, EV_CF_Data }, // 0x0BC, 0x0B3
    { "D21.3", 117, 0x0D5, 0x315, 0, EV_CF_Data }, // 0x2AC, 0x2A3
    { "D22.3", 118, 0x0D6, 0x316, 0, EV_CF_Data }, // 0x1AC, 0x1A3
    { "D23.3", 119, 0x317, 0x0E8, 1, EV_CF_Data }, // 0x3A3, 0x05C
    { "D24.3", 120, 0x333, 0x0CC, 1, EV_CF_Data }, // 0x333, 0x0CC
    { "D25.3", 121, 0x0D9, 0x319, 0, EV_CF_Data }, // 0x26C, 0x263
    { "D26.3", 122, 0x0DA, 0x31A, 0, EV_CF_Data }, // 0x16C, 0x163
    { "D27.3", 123, 0x31B, 0x0E4, 1, EV_CF_Data }, // 0x363, 0x09C
    { "D28.3", 124, 0x0DC, 0x31C, 0, EV_CF_Data }, // 0x0EC, 0x0E3
    { "D29.3", 125, 0x31D, 0x0E2, 1, EV_CF_Data }, // 0x2E3, 0x11C
    { "D30.3", 126, 0x31E, 0x0E1, 1, EV_CF_Data }, // 0x1E3, 0x21C
    { "D31.3", 127, 0x335, 0x0CA, 1, EV_CF_Data }, // 0x2B3, 0x14C
    { "D0.4",  128, 0x139, 0x2C6, 0, EV_CF_Data }, // 0x272, 0x18D
    { "D1.4",  129, 0x12E, 0x2D1, 0, EV_CF_Data }, // 0x1D2, 0x22D
    { "D2.4",  130, 0x12D, 0x2D2, 0, EV_CF_Data }, // 0x2D2, 0x12D
    { "D3.4",  131, 0x2E3, 0x123, 1, EV_CF_Data }, // 0x31D, 0x312
    { "D4.4",  132, 0x12B, 0x2D4, 0, EV_CF_Data }, // 0x352, 0x0AD
    { "D5.4",  133, 0x2E5, 0x125, 1, EV_CF_Data }, // 0x29D, 0x292
    { "D6.4",  134, 0x2E6, 0x126, 1, EV_CF_Data }, // 0x19D, 0x192
    { "D7.4",  135, 0x2C7, 0x138, 1, EV_CF_Data }, // 0x38D, 0x072
    { "D8.4",  136, 0x127, 0x2D8, 0, EV_CF_Data }, // 0x392, 0x06D
    { "D9.4",  137, 0x2E9, 0x129, 1, EV_CF_Data }, // 0x25D, 0x252
    { "D10.4", 138, 0x2EA, 0x12A, 1, EV_CF_Data }, // 0x15D, 0x152
    { "D11.4", 139, 0x2CB, 0x10B, 1, EV_CF_Data }, // 0x34D, 0x342
    { "D12.4", 140, 0x2EC, 0x12C, 1, EV_CF_Data }, // 0x0DD, 0x0D2
    { "D13.4", 141, 0x2CD, 0x10D, 1, EV_CF_Data }, // 0x2CD, 0x2C2
    { "D14.4", 142, 0x2CE, 0x10E, 1, EV_CF_Data }, // 0x1CD, 0x1C2
    { "D15.4", 143, 0x13A, 0x2C5, 0, EV_CF_Data }, // 0x172, 0x28D
    { "D16.4", 144, 0x136, 0x2C9, 0, EV_CF_Data }, // 0x1B2, 0x24D
    { "D17.4", 145, 0x2F1, 0x131, 1, EV_CF_Data }, // 0x23D, 0x232
    { "D18.4", 146, 0x2F2, 0x132, 1, EV_CF_Data }, // 0x13D, 0x132
    { "D19.4", 147, 0x2D3, 0x113, 1, EV_CF_Data }, // 0x32D, 0x322
    { "D20.4", 148, 0x2F4, 0x134, 1, EV_CF_Data }, // 0x0BD, 0x0B2
    { "D21.4", 149, 0x2D5, 0x115, 1, EV_CF_Data }, // 0x2AD, 0x2A2
    { "D22.4", 150, 0x2D6, 0x116, 1, EV_CF_Data }, // 0x1AD, 0x1A2
    { "D23.4", 151, 0x117, 0x2E8, 0, EV_CF_Data }, // 0x3A2, 0x05D
    { "D24.4", 152, 0x133, 0x2CC, 0, EV_CF_Data }, // 0x332, 0x0CD
    { "D25.4", 153, 0x2D9, 0x119, 1, EV_CF_Data }, // 0x26D, 0x262
    { "D26.4", 154, 0x2DA, 0x11A, 1, EV_CF_Data }, // 0x16D, 0x162
    { "D27.4", 155, 0x11B, 0x2E4, 0, EV_CF_Data }, // 0x362, 0x09D
    { "D28.4", 156, 0x2DC, 0x11C, 1, EV_CF_Data }, // 0x0ED, 0x0E2
    { "D29.4", 157, 0x11D, 0x2E2, 0, EV_CF_Data }, // 0x2E2, 0x11D
    { "D30.4", 158, 0x11E, 0x2E1, 0, EV_CF_Data }, // 0x1E2, 0x21D
    { "D31.4", 159, 0x135, 0x2CA, 0, EV_CF_Data }, // 0x2B2, 0x14D
    { "D0.5",  160, 0x179, 0x146, 1, EV_CF_Data }, // 0x27A, 0x18A
    { "D1.5",  161, 0x16E, 0x151, 1, EV_CF_Data }, // 0x1DA, 0x22A
    { "D2.5",  162, 0x16D, 0x152, 1, EV_CF_Data }, // 0x2DA, 0x12A
    { "D3.5",  163, 0x163, 0x163, 0, EV_CF_Data }, // 0x31A, 0x31A
    { "D4.5",  164, 0x16B, 0x154, 1, EV_CF_Data }, // 0x35A, 0x0AA
    { "D5.5",  165, 0x165, 0x165, 0, EV_CF_Data }, // 0x29A, 0x29A
    { "D6.5",  166, 0x166, 0x166, 0, EV_CF_Data }, // 0x19A, 0x19A
    { "D7.5",  167, 0x147, 0x178, 0, EV_CF_Data }, // 0x38A, 0x07A
    { "D8.5",  168, 0x167, 0x158, 1, EV_CF_Data }, // 0x39A, 0x06A
    { "D9.5",  169, 0x169, 0x169, 0, EV_CF_Data }, // 0x25A, 0x25A
    { "D10.5", 170, 0x16A, 0x16A, 0, EV_CF_Data }, // 0x15A, 0x15A
    { "D11.5", 171, 0x14B, 0x14B, 0, EV_CF_Data }, // 0x34A, 0x34A
    { "D12.5", 172, 0x16C, 0x16C, 0, EV_CF_Data }, // 0x0DA, 0x0DA
    { "D13.5", 173, 0x14D, 0x14D, 0, EV_CF_Data }, // 0x2CA, 0x2CA
    { "D14.5", 174, 0x14E, 0x14E, 0, EV_CF_Data }, // 0x1CA, 0x1CA
    { "D15.5", 175, 0x17A, 0x145, 1, EV_CF_Data }, // 0x17A, 0x28A
    { "D16.5", 176, 0x176, 0x149, 1, EV_CF_Data }, // 0x1BA, 0x24A
    { "D17.5", 177, 0x171, 0x171, 0, EV_CF_Data }, // 0x23A, 0x23A
    { "D18.5", 178, 0x172, 0x172, 0, EV_CF_Data }, // 0x13A, 0x13A
    { "D19.5", 179, 0x153, 0x153, 0, EV_CF_Data }, // 0x32A, 0x32A
    { "D20.5", 180, 0x174, 0x174, 0, EV_CF_Data }, // 0x0BA, 0x0BA
    { "D21.5", 181, 0x155, 0x155, 0, EV_CF_Data }, // 0x2AA, 0x2AA
    { "D22.5", 182, 0x156, 0x156, 0, EV_CF_Data }, // 0x1AA, 0x1AA
    { "D23.5", 183, 0x157, 0x168, 1, EV_CF_Data }, // 0x3AA, 0x05A
    { "D24.5", 184, 0x173, 0x14C, 1, EV_CF_Data }, // 0x33A, 0x0CA
    { "D25.5", 185, 0x159, 0x159, 0, EV_CF_Data }, // 0x26A, 0x26A
    { "D26.5", 186, 0x15A, 0x15A, 0, EV_CF_Data }, // 0x16A, 0x16A
    { "D27.5", 187, 0x15B, 0x164, 1, EV_CF_Data }, // 0x36A, 0x09A
    { "D28.5", 188, 0x15C, 0x15C, 0, EV_CF_Data }, // 0x0EA, 0x0EA
    { "D29.5", 189, 0x15D, 0x162, 1, EV_CF_Data }, // 0x2EA, 0x11A
    { "D30.5", 190, 0x15E, 0x161, 1, EV_CF_Data }, // 0x1EA, 0x21A
    { "D31.5", 191, 0x175, 0x14A, 1, EV_CF_Data }, // 0x2BA, 0x14A
    { "D0.6",  192, 0x1B9, 0x186, 1, EV_CF_Data }, // 0x276, 0x186
    { "D1.6",  193, 0x1AE, 0x191, 1, EV_CF_Data }, // 0x1D6, 0x226
    { "D2.6",  194, 0x1AD, 0x192, 1, EV_CF_Data }, // 0x2D6, 0x126
    { "D3.6",  195, 0x1A3, 0x1A3, 0, EV_CF_Data }, // 0x316, 0x316
    { "D4.6",  196, 0x1AB, 0x194, 1, EV_CF_Data }, // 0x356, 0x0A6
    { "D5.6",  197, 0x1A5, 0x1A5, 0, EV_CF_Data }, // 0x296, 0x296
    { "D6.6",  198, 0x1A6, 0x1A6, 0, EV_CF_Data }, // 0x196, 0x196
    { "D7.6",  199, 0x187, 0x1B8, 0, EV_CF_Data }, // 0x386, 0x076
    { "D8.6",  200, 0x1A7, 0x198, 1, EV_CF_Data }, // 0x396, 0x066
    { "D9.6",  201, 0x1A9, 0x1A9, 0, EV_CF_Data }, // 0x256, 0x256
    { "D10.6", 202, 0x1AA, 0x1AA, 0, EV_CF_Data }, // 0x156, 0x156
    { "D11.6", 203, 0x18B, 0x18B, 0, EV_CF_Data }, // 0x346, 0x346
    { "D12.6", 204, 0x1AC, 0x1AC, 0, EV_CF_Data }, // 0x0D6, 0x0D6
    { "D13.6", 205, 0x18D, 0x18D, 0, EV_CF_Data }, // 0x2C6, 0x2C6
    { "D14.6", 206, 0x18E, 0x18E, 0, EV_CF_Data }, // 0x1C6, 0x1C6
    { "D15.6", 207, 0x1BA, 0x185, 1, EV_CF_Data }, // 0x176, 0x286
    { "D16.6", 208, 0x1B6, 0x189, 1, EV_CF_Data }, // 0x1B6, 0x246
    { "D17.6", 209, 0x1B1, 0x1B1, 0, EV_CF_Data }, // 0x236, 0x236
    { "D18.6", 210, 0x1B2, 0x1B2, 0, EV_CF_Data }, // 0x136, 0x136
    { "D19.6", 211, 0x193, 0x193, 0, EV_CF_Data }, // 0x326, 0x326
    { "D20.6", 212, 0x1B4, 0x1B4, 0, EV_CF_Data }, // 0x0B6, 0x0B6
    { "D21.6", 213, 0x195, 0x195, 0, EV_CF_Data }, // 0x2A6, 0x2A6
    { "D22.6", 214, 0x196, 0x196, 0, EV_CF_Data }, // 0x1A6, 0x1A6
    { "D23.6", 215, 0x197, 0x1A8, 1, EV_CF_Data }, // 0x3A6, 0x056
    { "D24.6", 216, 0x1B3, 0x18C, 1, EV_CF_Data }, // 0x336, 0x0C6
    { "D25.6", 217, 0x199, 0x199, 0, EV_CF_Data }, // 0x266, 0x266
    { "D26.6", 218, 0x19A, 0x19A, 0, EV_CF_Data }, // 0x166, 0x166
    { "D27.6", 219, 0x19B, 0x1A4, 1, EV_CF_Data }, // 0x366, 0x096
    { "D28.6", 220, 0x19C, 0x19C, 0, EV_CF_Data }, // 0x0E6, 0x0E6
    { "D29.6", 221, 0x19D, 0x1A2, 1, EV_CF_Data }, // 0x2E6, 0x116
    { "D30.6", 222, 0x19E, 0x1A1, 1, EV_CF_Data }, // 0x1E6, 0x216
    { "D31.6", 223, 0x1B5, 0x18A, 1, EV_CF_Data }, // 0x2B6, 0x146
    { "D0.7",  224, 0x239, 0x1C6, 0, EV_CF_Data }, // 0x271, 0x18E
    { "D1.7",  225, 0x22E, 0x1D1, 0, EV_CF_Data }, // 0x1D1, 0x22E
    { "D2.7",  226, 0x22D, 0x1D2, 0, EV_CF_Data }, // 0x2D1, 0x12E
    { "D3.7",  227, 0x1E3, 0x223, 1, EV_CF_Data }, // 0x31E, 0x311
    { "D4.7",  228, 0x22B, 0x1D4, 0, EV_CF_Data }, // 0x351, 0x0AE
    { "D5.7",  229, 0x1E5, 0x225, 1, EV_CF_Data }, // 0x29E, 0x291
    { "D6.7",  230, 0x1E6, 0x226, 1, EV_CF_Data }, // 0x19E, 0x191
    { "D7.7",  231, 0x1C7, 0x238, 1, EV_CF_Data }, // 0x38E, 0x071
    { "D8.7",  232, 0x227, 0x1D8, 0, EV_CF_Data }, // 0x391, 0x06E
    { "D9.7",  233, 0x1E9, 0x229, 1, EV_CF_Data }, // 0x25E, 0x251
    { "D10.7", 234, 0x1EA, 0x22A, 1, EV_CF_Data }, // 0x15E, 0x151
    { "D11.7", 235, 0x1CB, 0x04B, 1, EV_CF_Data }, // 0x34E, 0x348
    { "D12.7", 236, 0x1EC, 0x22C, 1, EV_CF_Data }, // 0x0DE, 0x0D1
    { "D13.7", 237, 0x1CD, 0x04D, 1, EV_CF_Data }, // 0x2CE, 0x2C8
    { "D14.7", 238, 0x1CE, 0x04E, 1, EV_CF_Data }, // 0x1CE, 0x1C8
    { "D15.7", 239, 0x23A, 0x1C5, 0, EV_CF_Data }, // 0x171, 0x28E
    { "D16.7", 240, 0x236, 0x1C9, 0, EV_CF_Data }, // 0x1B1, 0x24E
    { "D17.7", 241, 0x3B1, 0x231, 1, EV_CF_Data }, // 0x237, 0x231
    { "D18.7", 242, 0x3B2, 0x232, 1, EV_CF_Data }, // 0x137, 0x131
    { "D19.7", 243, 0x1D3, 0x213, 1, EV_CF_Data }, // 0x32E, 0x321
    { "D20.7", 244, 0x3B4, 0x234, 1, EV_CF_Data }, // 0x0B7, 0x0B1
    { "D21.7", 245, 0x1D5, 0x215, 1, EV_CF_Data }, // 0x2AE, 0x2A1
    { "D22.7", 246, 0x1D6, 0x216, 1, EV_CF_Data }, // 0x1AE, 0x1A1
    { "D23.7", 247, 0x217, 0x1E8, 0, EV_CF_Data }, // 0x3A1, 0x05E
    { "D24.7", 248, 0x233, 0x1CC, 0, EV_CF_Data }, // 0x331, 0x0CE
    { "D25.7", 249, 0x1D9, 0x219, 1, EV_CF_Data }, // 0x26E, 0x261
    { "D26.7", 250, 0x1DA, 0x21A, 1, EV_CF_Data }, // 0x16E, 0x161
    { "D27.7", 251, 0x21B, 0x1E4, 0, EV_CF_Data }, // 0x361, 0x09E
    { "D28.7", 252, 0x1DC, 0x21C, 1, EV_CF_Data }, // 0x0EE, 0x0E1
    { "D29.7", 253, 0x21D, 0x1E2, 0, EV_CF_Data }, // 0x2E1, 0x11E
    { "D30.7", 254, 0x21E, 0x1E1, 0, EV_CF_Data }, // 0x1E1, 0x21E
    { "D31.7", 255, 0x235, 0x1CA, 0, EV_CF_Data }, // 0x2B1, 0x14E
    // ---------- end of data symbols -------------------------------

    //         // decoded 9-bit value (bit-9 set to indicate Control codes)
    // ---------- start of control symbols -------------------------------
    { "K28.0", 284, 0x0BC, 0x343, 0, EV_CF_Control }, // 284 = 0x1 1C (28.0), 0x0F4, 0x30B
    { "K28.1", 316, 0x27C, 0x183, 1, EV_CF_Control }, // 316 = 0x1 3C (28.1), 0x0F9, 0x306
    { "K28.2", 348, 0x2BC, 0x143, 1, EV_CF_Control }, // 348 = 0x1 5C (28.2), 0x0F5, 0x30A
    { "K28.3", 380, 0x33C, 0x0C3, 1, EV_CF_Control }, // 380 = 0x1 7C (28.3), 0x0F3, 0x30C
    { "K28.4", 412, 0x13C, 0x2C3, 0, EV_CF_Control }, // 412 = 0x1 9C (28.4), 0x0F2, 0x30D
    { "K28.5", 444, 0x17C, 0x283, 1, EV_CF_Control }, // 444 = 0x1 BC (28.5), 0x0FA, 0x305
    { "K28.6", 476, 0x1BC, 0x243, 1, EV_CF_Control }, // 476 = 0x1 DC (28.6), 0x0F6, 0x309
    { "K28.7", 508, 0x07C, 0x383, 0, EV_CF_Control }, // 508 = 0x1 FC (28.7), 0x0F8, 0x307
    { "K23.7", 503, 0x057, 0x3A8, 0, EV_CF_Control }, // 503 = 0x1 FC (28.7), 0x3A8, 0x057
    { "K27.7", 507, 0x05B, 0x3A4, 0, EV_CF_Control }, // 507 = 0x1 FC (28.7), 0x368, 0x097
    { "K29.7", 509, 0x05D, 0x3A2, 0, EV_CF_Control }, // 509 = 0x1 FC (28.7), 0x2E8, 0x117
    { "K30.7", 510, 0x05E, 0x3A1, 0, EV_CF_Control }, // 510 = 0x1 FC (28.7), 0x1E8, 0x217
    { "DIFN",  ev_DIFN_CodeId, ev_DIFN_10Bit_Value, ev_DIFN_10Bit_Value, 0, EV_CF_Control }, // 0x000, 0x000 (for ev_DIFN_SymbolId = 0x100)
    { "DIFP",  ev_DIFP_CodeId, ev_DIFP_10Bit_Value, ev_DIFP_10Bit_Value, 0, EV_CF_Control }, // 0x3FF, 0x3FF (for ev_DIFP_SymbolId = 0x1FF)
    // ---------- end of control symbols ---------------------------------

    // ---------- special control symbols ---------------------------------
    { "Dx.x",  512,    -1,    -1, 0, EV_CF_AllData },
    { "Kx.x",  513,    -1,    -1, 0, EV_CF_AllControl },
    // ---------- end of special symbols ------------

    // ---------- start of RF4G lookup symbols ---------------
    { "SOF",   514,   444,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.5")
    { "EOF",   515,   380,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.3")
    { "EOT",   516,   476,    -1, 0, EV_CF_Lookup }  // SymbolID("K28.6")
    // ---------- end of RF4G lookup symbols -----------------

    // ---------- start of PCIe lookup symbols ---------------
    // { "COM",   514,   444,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.5")
    // { "PAD",   515,   503,    -1, 0, EV_CF_Lookup }, // SymbolID("K23.7")
    // { "SKP",   516,   284,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.0")
    // { "STP",   517,   507,    -1, 0, EV_CF_Lookup }, // SymbolID("K27.7")
    // { "SDP",   518,   348,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.2")
    // { "END",   519,   509,    -1, 0, EV_CF_Lookup }, // SymbolID("K29.7")
    // { "EDB",   520,   510,    -1, 0, EV_CF_Lookup }, // SymbolID("K30.7")
    // { "FTS",   521,   316,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.1")
    // { "IDL",   522,   380,    -1, 0, EV_CF_Lookup }  // SymbolID("K28.3")
    // ---------- end of PCIe lookup symbols -----------------

    // ---------- start of USB3.0 lookup symbols ---------------
    // { "SKP",   514,   316,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.1")
    // { "SDP",   515,   348,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.2")
    // { "EDB",   516,   380,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.3")
    // { "SUB",   517,   412,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.4")
    // { "COM",   518,   444,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.5")
    // { "BRST",  519,   508,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.7")
    // { "SHP",   520,   507,    -1, 0, EV_CF_Lookup }, // SymbolID("K27.7")
    // { "END",   521,   509,    -1, 0, EV_CF_Lookup }, // SymbolID("K29.7")
    // { "SLC",   522,   510,    -1, 0, EV_CF_Lookup }, // SymbolID("K30.7")
    // { "EPF",   523,   503,    -1, 0, EV_CF_Lookup }  // SymbolID("K23.7")
    // ---------- end of USB3.0 lookup symbols -----------------

    // ---------- start of SATA / SAS lookup symbols ---------------
    // { "ALIGN", 514,   444,    -1, 0, EV_CF_Lookup }, // SymbolID("K28.5")
    // { "PRIM",  515,   380,    -1, 0, EV_CF_Lookup }  // SymbolID("K28.3")
    // ---------- end of SATA / SAS lookup symbols -----------------

}; // struct ev_code_c_struct ev_default_8b10b_code_array[]

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// PCIe protocol control information
// ---------------------------------------------------------------------------

// PCIe Packet Type 1 (PSKP)

ev_packet_element_c_struct PCIe_PSKP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// COM: Match (COM, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 284, 3, 0, NULL, -1, -1, -1, -1, -1 }	// SKP: Match (SKP, Rpt 3)
};

ev_packet_rules_c_struct PCIe_PSKP_HeaderRules = {
    (sizeof (PCIe_PSKP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_PSKP_header_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 2 (PFTS)

ev_packet_element_c_struct PCIe_PFTS_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// COM: Match (COM, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 316, 3, 0, NULL, -1, -1, -1, -1, -1 }	// SKP: Match (FTS, Rpt 3)
};

ev_packet_rules_c_struct PCIe_PFTS_HeaderRules = {
    (sizeof (PCIe_PFTS_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_PFTS_header_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 3 (PIDL)

ev_packet_element_c_struct PCIe_PIDL_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// COM: Match (COM, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 380, 3, 0, NULL, -1, -1, -1, -1, -1 }	// SKP: Match (IDL, Rpt 3)
};

ev_packet_rules_c_struct PCIe_PIDL_HeaderRules = {
    (sizeof (PCIe_PIDL_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_PIDL_header_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 4 (PTS)

ev_packet_element_c_struct PCIe_PTS_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// COM: Match ( COM, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 512, 1, 0, NULL, -1, -1, -1, -1, -1 }	// SKP: Match (Dx.x, Rpt 1)
};

ev_packet_rules_c_struct PCIe_PTS_HeaderRules = {
    (sizeof (PCIe_PTS_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_PTS_header_rule_array
};

ev_packet_element_c_struct PCIe_PTS_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 14, 0, NULL, -1, -1, -1, -1, -1 }	// TS (Training sequence data pattern): Match (Dx.x, Rpt 14)
};

ev_packet_rules_c_struct PCIe_PTS_BodyRules = {
    (sizeof (PCIe_PTS_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_PTS_body_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 5 (DLP)

ev_packet_element_c_struct PCIe_DLP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 348, 1, 0, NULL, -1, -1, -1, -1, -1 }	// SDP : Match (SDP, Rpt 1)
};

ev_packet_rules_c_struct PCIe_DLP_HeaderRules = {
    (sizeof (PCIe_DLP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_DLP_header_rule_array
};

ev_packet_element_c_struct PCIe_DLP_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 4, 0, NULL, -1, -1, -1, -1, -1 }	// DLLP Command : Match (Dx.x, Rpt 4)
};

ev_packet_rules_c_struct PCIe_DLP_BodyRules = {
    (sizeof (PCIe_DLP_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_DLP_body_rule_array
};

ev_packet_element_c_struct PCIe_DLP_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 2, 0, NULL, -1, -1, -1, -1, -1 },	// LCRC: Match (Dx.x, Rpt 2)
    { EV_ET_Type1, matchForSymbol, 509, 1, 0, NULL, -1, -1, -1, -1, -1 }	// END : Match ( END, Rpt 1)
};

ev_packet_rules_c_struct PCIe_DLP_TrailerRules = {
    (sizeof (PCIe_DLP_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_DLP_footer_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 6-a (TLP)

ev_packet_element_c_struct PCIe_TLP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 507, 1, 0, NULL, -1, -1, -1, -1, -1 },	// STP : Match ( STP, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 512, 2, 0, NULL, -1, -1, -1, -1, -1 }	// Seq#: Match (Dx.x, Rpt 2)
};

ev_packet_rules_c_struct PCIe_TLP_HeaderRules = {
    (sizeof (PCIe_TLP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_TLP_header_rule_array
};

ev_packet_element_c_struct PCIe_TLP_body_rule_array[] = {
    { EV_ET_Type2, NULL, -1, -1, -1, matchNotForSymbol, 512, 16, 4120, 4, 4 }	// n*32bit words (3 <= n <= 1029): MatchNot (Dx.x, Min 16, Max 4120, Modulo 4, BackOff 4)
};

ev_packet_rules_c_struct PCIe_TLP_BodyRules = {
    (sizeof (PCIe_TLP_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_TLP_body_rule_array
};

ev_packet_element_c_struct PCIe_TLP_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 4, 0, NULL, -1, -1, -1, -1, -1 },	// LCRC: Match (Dx.x, Rpt 4)
    { EV_ET_Type1, matchForSymbol, 509, 1, 0, NULL, -1, -1, -1, -1, -1 }	// END : Match ( END, Rpt 1)
};

ev_packet_rules_c_struct PCIe_TLP_TrailerRules = {
    (sizeof (PCIe_TLP_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_TLP_footer_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 6-b (NLP)

ev_packet_element_c_struct PCIe_NLP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 507, 1, 0, NULL, -1, -1, -1, -1, -1 },	// STP : Match ( STP, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 512, 2, 0, NULL, -1, -1, -1, -1, -1 }	// Seq#: Match (Dx.x, Rpt 2)
};

ev_packet_rules_c_struct PCIe_NLP_HeaderRules = {
    (sizeof (PCIe_NLP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_NLP_header_rule_array
};

ev_packet_element_c_struct PCIe_NLP_body_rule_array[] = {
    { EV_ET_Type2, NULL, -1, -1, -1, matchNotForSymbol, 512, 16, 4120, 4, 4 }	// n*32bit words (3 <= n <= 1029): MatchNot (Dx.x, Min 16, Max 4120, Modulo 4, BackOff 4)
};

ev_packet_rules_c_struct PCIe_NLP_BodyRules = {
    (sizeof (PCIe_NLP_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_NLP_body_rule_array
};

ev_packet_element_c_struct PCIe_NLP_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 4, 0, NULL, -1, -1, -1, -1, -1 },	// LCRC: Match (Dx.x, Rpt 4)
    { EV_ET_Type1, matchForSymbol, 510, 1, 0, NULL, -1, -1, -1, -1, -1 }	// END : Match ( EDB, Rpt 1)
};

ev_packet_rules_c_struct PCIe_NLP_TrailerRules = {
    (sizeof (PCIe_NLP_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_NLP_footer_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 7 (PPAD)

ev_packet_element_c_struct PCIe_PPAD_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 503, 1, 0, NULL, -1, -1, -1, -1, -1 }	// PAD : Match (PAD, Rpt 1)
};

ev_packet_rules_c_struct PCIe_PPAD_HeaderRules = {
    (sizeof (PCIe_PPAD_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_PPAD_header_rule_array
};

// ---------------------------------------------------------------------------

// PCIe Packet Type 8 (LIDLE)

ev_packet_element_c_struct PCIe_LIDLE_header_rule_array[] = {
    { EV_ET_Type1, NULL, -1, -1, -1, matchNotForSymbol, 0, 1, 1024, 1, 0 },	// D0.0 repeats until next data is available to transfer : MatchNot (D0.0, Min 1, Max INF (1024), Modulo 1, BackOff 0)
};

ev_packet_rules_c_struct PCIe_LIDLE_HeaderRules = {
    (sizeof (PCIe_LIDLE_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    PCIe_LIDLE_header_rule_array
};

// ---------------------------------------------------------------------------

ev_packet_type_c_struct PCIe_ProtocolPacketArray[] = {
    // Packet Type 1 (PSKP)
    { "PSKP", &PCIe_PSKP_HeaderRules, NULL, NULL },
    // Packet Type 2 (PFTS)
    { "PSKP", &PCIe_PFTS_HeaderRules, NULL, NULL },
    // Packet Type 3 (PIDL)
    { "PSKP", &PCIe_PIDL_HeaderRules, NULL, NULL },
    // Packet Type 4 (PTS)
    { "PTS",  &PCIe_PTS_HeaderRules, &PCIe_PTS_BodyRules, NULL },
    // Packet Type 5 (DLP)
    { "DLP",  &PCIe_DLP_HeaderRules, &PCIe_DLP_BodyRules, &PCIe_DLP_TrailerRules },
    // Packet Type 6-a (TLP)
    { "TLP",  &PCIe_TLP_HeaderRules, &PCIe_TLP_BodyRules, &PCIe_TLP_TrailerRules },
    // Packet Type 6-b (NLP)
    { "NLP",  &PCIe_NLP_HeaderRules, &PCIe_NLP_BodyRules, &PCIe_NLP_TrailerRules },
    // Packet Type 7 (PPAD)
    { "PSKP", &PCIe_PPAD_HeaderRules, NULL, NULL },
    // Packet Type 8 (LIDLE)
    { "PSKP", &PCIe_LIDLE_HeaderRules, NULL, NULL }
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// USB3.0 protocol control information
// ---------------------------------------------------------------------------

// USB3.0 Packet Type 1 (PTRES)

ev_packet_element_c_struct USB30_PTRES_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// COM: Match (  COM, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 255, 1, 0, NULL, -1, -1, -1, -1, -1 }	// SKP: Match (D31.7, Rpt 1)
};

ev_packet_rules_c_struct USB30_PTRES_HeaderRules = {
    (sizeof (USB30_PTRES_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PTRES_header_rule_array
};

ev_packet_element_c_struct USB30_PTRES_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 30, 0, NULL, -1, -1, -1, -1, -1 }	// TRES ordered data: Match (Dx.x, Rpt 30)
};

ev_packet_rules_c_struct USB30_PTRES_BodyRules = {
    (sizeof (USB30_PTRES_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PTRES_body_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 2 (PTSx)

ev_packet_element_c_struct USB30_PTSx_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 4, 0, NULL, -1, -1, -1, -1, -1 }	// COM: Match (COM, Rpt 4)
};

ev_packet_rules_c_struct USB30_PTSx_HeaderRules = {
    (sizeof (USB30_PTSx_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PTSx_header_rule_array
};

ev_packet_element_c_struct USB30_PTSx_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 12, 0, NULL, -1, -1, -1, -1, -1 }	// TS0/1 ordered data: Match (Dx.x, Rpt 12)
};

ev_packet_rules_c_struct USB30_PTSx_BodyRules = {
    (sizeof (USB30_PTSx_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PTSx_body_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 3 (PSKP)

ev_packet_element_c_struct USB30_PSKP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 316, 1, 0, NULL, -1, -1, -1, -1, -1 },	// SKP: Match (SKP, Rpt 1)
    { EV_ET_Type2, NULL, -1, -1, -1, matchNotForSymbol, 316, 1, 1024, 1, 0 }	// n*SKP (1 <= n <= 1024): MatchNot (SKP, Min 1, Max 1024, Modulo 1, BackOff 0)
};

ev_packet_rules_c_struct USB30_PSKP_HeaderRules = {
    (sizeof (USB30_PSKP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PSKP_header_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 4 (LIDLE)

ev_packet_element_c_struct USB30_LIDLE_header_rule_array[] = {
    { EV_ET_Type1, NULL, -1, -1, -1, matchNotForSymbol, 0, 1, 1024, 1, 0 },	// D0.0 repeats until next data is available to transfer : MatchNot (D0.0, Min 1, Max INF (1024), Modulo 1, BackOff 0)
};

ev_packet_rules_c_struct USB30_LIDLE_HeaderRules = {
    (sizeof (USB30_LIDLE_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LIDLE_header_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 5 (LHP)

ev_packet_element_c_struct USB30_LHP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 507, 3, 0, NULL, -1, -1, -1, -1, -1 },	// SHP: Match (SHP, Rpt 3)
    { EV_ET_Type1, matchForSymbol, 503, 1, 0, NULL, -1, -1, -1, -1, -1 }	// EPF: Match (EPF, Rpt 1)
};

ev_packet_rules_c_struct USB30_LHP_HeaderRules = {
    (sizeof (USB30_LHP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LHP_header_rule_array
};

ev_packet_element_c_struct USB30_LHP_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 12, 0, NULL, -1, -1, -1, -1, -1 }	// 12 byte header data: Match (Dx.x, Rpt 12)
};

ev_packet_rules_c_struct USB30_LHP_BodyRules = {
    (sizeof (USB30_LHP_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LHP_body_rule_array
};

ev_packet_element_c_struct USB30_LHP_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 4, 0, NULL, -1, -1, -1, -1, -1 }	// CRC, LCW: Match (Dx.x, Rpt 4)
};

ev_packet_rules_c_struct USB30_LHP_TrailerRules = {
    (sizeof (USB30_LHP_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LHP_footer_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 6 (LDP)

ev_packet_element_c_struct USB30_LDP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 348, 3, 0, NULL, -1, -1, -1, -1, -1 },	// SDP: Match (SDP, Rpt 3)
    { EV_ET_Type1, matchForSymbol, 503, 1, 0, NULL, -1, -1, -1, -1, -1 }	// EPF: Match (EPF, Rpt 1)
};

ev_packet_rules_c_struct USB30_LDP_HeaderRules = {
    (sizeof (USB30_LDP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LDP_header_rule_array
};

ev_packet_element_c_struct USB30_LDP_body_rule_array[] = {
    { EV_ET_Type2, NULL, -1, -1, -1, matchNotForSymbol, 512, 0, 1024, 1, 0 }	// Data*(0 to 1024 bytes): MatchNot (Dx.x, Min 0, Max 1024, Modulo 1, BackOff 0)
};

ev_packet_rules_c_struct USB30_LDP_BodyRules = {
    (sizeof (USB30_LDP_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LDP_body_rule_array
};

ev_packet_element_c_struct USB30_LDP_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 4, 0, NULL, -1, -1, -1, -1, -1 },	// CRC: Match (Dx.x, Rpt 4)
    { EV_ET_Type1, matchForSymbol, 509, 3, 0, NULL, -1, -1, -1, -1, -1 },	// END: Match ( END, Rpt 3)
    { EV_ET_Type1, matchForSymbol, 503, 1, 0, NULL, -1, -1, -1, -1, -1 }	// CRC: Match ( EPF, Rpt 1)
};

ev_packet_rules_c_struct USB30_LDP_TrailerRules = {
    (sizeof (USB30_LDP_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LDP_footer_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 7 (LLC)

ev_packet_element_c_struct USB30_LLC_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 510, 3, 0, NULL, -1, -1, -1, -1, -1 },	// SLC: Match (SLC, Rpt 3)
    { EV_ET_Type1, matchForSymbol, 503, 1, 0, NULL, -1, -1, -1, -1, -1 }	// EPF: Match (EPF, Rpt 1)
};

ev_packet_rules_c_struct USB30_LLC_HeaderRules = {
    (sizeof (USB30_LLC_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LLC_header_rule_array
};

ev_packet_element_c_struct USB30_LLC_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 8, 0, NULL, -1, -1, -1, -1, -1 }	// Link command word: Match (Dx.x, Rpt 8)
};

ev_packet_rules_c_struct USB30_LLC_BodyRules = {
    (sizeof (USB30_LLC_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_LLC_body_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 8 (P-BRST)

ev_packet_element_c_struct USB30_PBRST_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// COM:  Match (COM, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 508, 1, 0, NULL, -1, -1, -1, -1, -1 }	// BRST: Match (BRST, Rpt 1)
};

ev_packet_rules_c_struct USB30_PBRST_HeaderRules = {
    (sizeof (USB30_PBRST_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PBRST_header_rule_array
};

ev_packet_element_c_struct USB30_PBRST_body_rule_array[] = {
    { EV_ET_Type2, NULL, -1, -1, -1, matchNotForSymbol, 512, 1, 65536, 1, 0 }	// Lfsr *= continue until stopped. Pattern repeats after 2**16-1 cycles.: MatchNot (Dx.x, Min 1, Max 65536, Modulo 1, BackOff 0)
};

ev_packet_rules_c_struct USB30_PBRST_BodyRules = {
    (sizeof (USB30_PBRST_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PBRST_body_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 9 (P-BERC)

ev_packet_element_c_struct USB30_PBERC_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 4, 0, NULL, -1, -1, -1, -1, -1 }	// Berc: Match (EDB/Berc, Rpt 4)
};

ev_packet_rules_c_struct USB30_PBERC_HeaderRules = {
    (sizeof (USB30_PBERC_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PBERC_header_rule_array
};

// ---------------------------------------------------------------------------

// USB3.0 Packet Type 10 (P-BCNT)

ev_packet_element_c_struct USB30_PBCNT_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 2, 0, NULL, -1, -1, -1, -1, -1 }	// Berc: Match (EDB/Berc, Rpt 2)
};

ev_packet_rules_c_struct USB30_PBCNT_HeaderRules = {
    (sizeof (USB30_PBCNT_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PBCNT_header_rule_array
};

ev_packet_element_c_struct USB30_PBCNT_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 2, 0, NULL, -1, -1, -1, -1, -1 }	// Dx.x: Match (Dx.x, Rpt 2)
};

ev_packet_rules_c_struct USB30_PBCNT_BodyRules = {
    (sizeof (USB30_PBCNT_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    USB30_PBCNT_body_rule_array
};

// ---------------------------------------------------------------------------

ev_packet_type_c_struct USB30_ProtocolPacketArray[] = {
    // USB3.0 Packet Type 1 (PTRES)
    { "PTRES", &USB30_PTRES_HeaderRules, &USB30_PTRES_BodyRules, NULL },
    // USB3.0 Packet Type 2 (PTSx)
    { "PTSx", &USB30_PTSx_HeaderRules, &USB30_PTSx_BodyRules, NULL },
    // USB3.0 Packet Type 3 (PSKP)
    { "PSKP", &USB30_PSKP_HeaderRules, NULL, NULL },
    // USB3.0 Packet Type 4 (LIDLE)
    { "PSKP", &USB30_LIDLE_HeaderRules, NULL, NULL },
    // USB3.0 Packet Type 5 (LHP)
    { "PSKP", &USB30_LHP_HeaderRules, &USB30_LHP_BodyRules, &USB30_LHP_TrailerRules },
    // USB3.0 Packet Type 6 (LDP)
    { "LDP", &USB30_LDP_HeaderRules, &USB30_LDP_BodyRules, &USB30_LDP_TrailerRules },
    // USB3.0 Packet Type 7 (LLC)
    { "LLC", &USB30_LLC_HeaderRules, &USB30_LLC_BodyRules, NULL },
    // USB3.0 Packet Type 8 (P-BRST)
    { "P-BRST", &USB30_PBRST_HeaderRules, &USB30_PBRST_BodyRules, NULL },
    // USB3.0 Packet Type 9 (P-BERC)
    { "PSKP", &USB30_PBERC_HeaderRules, NULL, NULL },
    // USB3.0 Packet Type 10 (P-BCNT)
    { "PTSx", &USB30_PBCNT_HeaderRules, &USB30_PBCNT_BodyRules, NULL }
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// SATA / SAS protocol control information
// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 1 (ALIGN)

ev_packet_element_c_struct SATA_SAS_ALIGN_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.5: Match (K28.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  74, 2, 0, NULL, -1, -1, -1, -1, -1 },	// D10.2: Match (D10.2, Rpt 2)
    { EV_ET_Type1, matchForSymbol, 123, 1, 0, NULL, -1, -1, -1, -1, -1 }	// D27.3: Match (D27.3, Rpt 1)
};

ev_packet_rules_c_struct SATA_SAS_ALIGN_HeaderRules = {
    (sizeof (SATA_SAS_ALIGN_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_ALIGN_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-a (lookup - CONT)

ev_packet_element_c_struct SATA_SAS_CONT_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 170, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D10.5: Match (D10.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 153, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D25.4: Match (D25.4, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_CONT_HeaderRules = {
    (sizeof (SATA_SAS_CONT_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_CONT_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-b (lookup - DMAT)

ev_packet_element_c_struct SATA_SAS_DMAT_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  54, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D22.1: Match (D22.1, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_DMAT_HeaderRules = {
    (sizeof (SATA_SAS_DMAT_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_DMAT_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-c (lookup - HOLD)

ev_packet_element_c_struct SATA_SAS_HOLD_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 170, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D10.5: Match (D10.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 213, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.6: Match (D21.6, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_HOLD_HeaderRules = {
    (sizeof (SATA_SAS_HOLD_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_HOLD_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-d (lookup - HOLDA)

ev_packet_element_c_struct SATA_SAS_HOLDA_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 170, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D10.5: Match (D10.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 149, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.4: Match (D21.4, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_HOLDA_HeaderRules = {
    (sizeof (SATA_SAS_HOLDA_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_HOLDA_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-e (lookup - PMACK)

ev_packet_element_c_struct SATA_SAS_PMACK_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 149, 3, 0, NULL, -1, -1, -1, -1, -1 }	// D21.4: Match (D21.4, Rpt 3)
};

ev_packet_rules_c_struct SATA_SAS_PMACK_HeaderRules = {
    (sizeof (SATA_SAS_PMACK_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_PMACK_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-f (lookup - PMNAK)

ev_packet_element_c_struct SATA_SAS_PMNAK_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 149, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K21.4: Match (K21.4, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 245, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.7: Match (D21.7, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_PMNAK_HeaderRules = {
    (sizeof (SATA_SAS_PMNAK_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_PMNAK_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-g (lookup - PMREQP)

ev_packet_element_c_struct SATA_SAS_PMREQP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  23, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D23.0: Match (D23.0, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_PMREQP_HeaderRules = {
    (sizeof (SATA_SAS_PMREQP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_PMREQP_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-h (lookup - PMREQS)

ev_packet_element_c_struct SATA_SAS_PMREQS_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 149, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.4: Match (D21.4, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 117, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.3: Match (D21.3, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_PMREQS_HeaderRules = {
    (sizeof (SATA_SAS_PMREQS_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_PMREQS_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-i (lookup - R_ERR)

ev_packet_element_c_struct SATA_SAS_R_ERR_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  86, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D22.2: Match (D22.2, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_R_ERR_HeaderRules = {
    (sizeof (SATA_SAS_R_ERR_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_R_ERR_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-j (lookup - R_IP)

ev_packet_element_c_struct SATA_SAS_R_IP_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  85, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.2: Match (D21.2, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_R_IP_HeaderRules = {
    (sizeof (SATA_SAS_R_IP_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_R_IP_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-k (lookup - R_OK)

ev_packet_element_c_struct SATA_SAS_R_OK_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  53, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.1: Match (D21.1, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_R_OK_HeaderRules = {
    (sizeof (SATA_SAS_R_OK_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_R_OK_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-l (lookup - R_RDY)

ev_packet_element_c_struct SATA_SAS_R_RDY_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 149, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.4: Match (D21.4, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  74, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D10.2: Match (D10.2, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_R_RDY_HeaderRules = {
    (sizeof (SATA_SAS_R_RDY_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_R_RDY_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-m (lookup - SOF)

ev_packet_element_c_struct SATA_SAS_SOF_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  55, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D23.1: Match (D23.1, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_SOF_HeaderRules = {
    (sizeof (SATA_SAS_SOF_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_SOF_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-n (lookup - SYNC)

ev_packet_element_c_struct SATA_SAS_SYNC_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 149, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.4: Match (D21.4, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.5: Match (D21.5, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_SYNC_HeaderRules = {
    (sizeof (SATA_SAS_SYNC_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_SYNC_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-o (lookup - WTRM)

ev_packet_element_c_struct SATA_SAS_WTRM_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  88, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D24.2: Match (D24.2, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_WTRM_HeaderRules = {
    (sizeof (SATA_SAS_WTRM_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_WTRM_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 2-p (lookup - X_RDY)

ev_packet_element_c_struct SATA_SAS_X_RDY_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3: Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5: Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol,  87, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D23.2: Match (D23.2, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_X_RDY_HeaderRules = {
    (sizeof (SATA_SAS_X_RDY_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_X_RDY_header_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 3 (EOF)

ev_packet_element_c_struct SATA_SAS_EOF_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 4, 0, NULL, -1, -1, -1, -1, -1 },	// Dx.x (32bit CRC): Match (Dx.x,  Rpt 4)
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 },	// K28.3:            Match (K28.3, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 181, 1, 0, NULL, -1, -1, -1, -1, -1 },	// D21.5:            Match (D21.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 213, 2, 0, NULL, -1, -1, -1, -1, -1 }	// D21.6:            Match (D21.6, Rpt 2)
};

ev_packet_rules_c_struct SATA_SAS_EOF_TrailerRules = {
    (sizeof (SATA_SAS_EOF_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_EOF_footer_rule_array
};

// ---------------------------------------------------------------------------

// SATA / SAS Packet Type 4 (DATA)

ev_packet_element_c_struct SATA_SAS_DATA_body_rule_array[] = {
    { EV_ET_Type2, NULL, -1, -1, -1, matchNotForSymbol, 512, 1, 1024, 1, 0 }	// Dx.x packed body data: MatchNot (Dx.x, Min 1, Max 1024, Modulo 1, BackOff 0)
};

ev_packet_rules_c_struct SATA_SAS_DATA_BodyRules = {
    (sizeof (SATA_SAS_DATA_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    SATA_SAS_DATA_body_rule_array
};

// ---------------------------------------------------------------------------

ev_packet_type_c_struct SATA_SAS_ProtocolPacketArray[] = {
    // SATA / SAS Packet Type 1 (ALIGN)
    { "ALIGN", &SATA_SAS_ALIGN_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-a (lookup - CONT)
    { "CONT", &SATA_SAS_CONT_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-b (lookup - DMAT)
    { "DMAT", &SATA_SAS_DMAT_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-c (lookup - HOLD)
    { "HOLD", &SATA_SAS_HOLD_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-d (lookup - HOLDA)
    { "HOLDA", &SATA_SAS_HOLDA_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-e (lookup - PMACK)
    { "PMACK", &SATA_SAS_PMACK_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-f (lookup - PMNAK)
    { "PMNAK", &SATA_SAS_PMNAK_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-g (lookup - PMREQP)
    { "PMREQP", &SATA_SAS_PMREQP_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-h (lookup - PMREQS)
    { "PMREQS", &SATA_SAS_PMREQS_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-i (lookup - R_ERR)
    { "R_ERR", &SATA_SAS_R_ERR_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-j (lookup - R_IP)
    { "R_IP", &SATA_SAS_R_IP_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-k (lookup - R_OK)
    { "R_OK", &SATA_SAS_R_OK_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-l (lookup - R_RDY)
    { "R_RDY", &SATA_SAS_R_RDY_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-m (lookup - SOF)
    { "SOF", &SATA_SAS_SOF_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-n (lookup - SYNC)
    { "SYNC", &SATA_SAS_SYNC_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-o (lookup - WTRM)
    { "WTRM", &SATA_SAS_WTRM_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 2-p (lookup - X_RDY)
    { "X_RDY", &SATA_SAS_X_RDY_HeaderRules, NULL, NULL },
    // SATA / SAS Packet Type 3 (EOF)
    { "EOF", NULL, NULL, &SATA_SAS_EOF_TrailerRules },
    // SATA / SAS Packet Type 2-p (lookup - X_RDY)
    { "DATA", NULL, &SATA_SAS_DATA_BodyRules, NULL }
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// DigRF4G protocol control information
// ---------------------------------------------------------------------------

// DigRF4G Packet Type 1-a (SYNC5)

ev_packet_element_c_struct DIGRF4G_SYNC5_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 181, 5, 0, NULL, -1, -1, -1, -1, -1 }	// SYNC: Match (D21.5, Rpt 5)
};

ev_packet_rules_c_struct DIGRF4G_SYNC5_HeaderRules = {
    (sizeof (DIGRF4G_SYNC5_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_SYNC5_header_rule_array
};

// ---------------------------------------------------------------------------

// DigRF4G Packet Type 1-b (SYNC4)

ev_packet_element_c_struct DIGRF4G_SYNC4_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 181, 4, 0, NULL, -1, -1, -1, -1, -1 }	// SYNC: Match (D21.5, Rpt 4)
};

ev_packet_rules_c_struct DIGRF4G_SYNC4_HeaderRules = {
    (sizeof (DIGRF4G_SYNC4_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_SYNC4_header_rule_array
};

// ---------------------------------------------------------------------------

// DigRF4G Packet Type 1-c (SYNC3)

ev_packet_element_c_struct DIGRF4G_SYNC3_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 181, 3, 0, NULL, -1, -1, -1, -1, -1 }	// SYNC: Match (D21.5, Rpt 3)
};

ev_packet_rules_c_struct DIGRF4G_SYNC3_HeaderRules = {
    (sizeof (DIGRF4G_SYNC3_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_SYNC3_header_rule_array
};

// ---------------------------------------------------------------------------

// DigRF4G Packet Type 2-a (PROT_E)

ev_packet_element_c_struct DIGRF4G_PROT_E_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// SOF:    Match (K28.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 512, 1, 0, NULL, -1, -1, -1, -1, -1 }	// Header: Match (Dx.x,  Rpt 1)
};

ev_packet_rules_c_struct DIGRF4G_PROT_E_HeaderRules = {
    (sizeof (DIGRF4G_PROT_E_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_PROT_E_header_rule_array
};

ev_packet_element_c_struct DIGRF4G_PROT_E_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, -3, 2, NULL, -1, -1, -1, -1, -1 }	// Payload (1 to 256 IQ = 256 * 32-bit max = 256 * 4 = 1024 SI): Match (Dx.x, Min 1 + 2 for CRC-16 = 3, Max = n, Hence Match (Dx.x,  Rpt -3)
};

ev_packet_rules_c_struct DIGRF4G_PROT_E_BodyRules = {
    (sizeof (DIGRF4G_PROT_E_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_PROT_E_body_rule_array
};

ev_packet_element_c_struct DIGRF4G_PROT_E_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 2, 0, NULL, -1, -1, -1, -1, -1 },	// CRC-16: Match (Dx.x,  Rpt 2)
    { EV_ET_Type1, matchForSymbol, 380, 1, 0, NULL, -1, -1, -1, -1, -1 }	// EOF:    Match (K28.3, Rpt 1)
};

ev_packet_rules_c_struct DIGRF4G_PROT_E_FooterRules = {
    (sizeof (DIGRF4G_PROT_E_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_PROT_E_footer_rule_array
};

// ---------------------------------------------------------------------------

// DigRF4G Packet Type 2-a (PROT_T)

ev_packet_element_c_struct DIGRF4G_PROT_T_header_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 444, 1, 0, NULL, -1, -1, -1, -1, -1 },	// SOF:    Match (K28.5, Rpt 1)
    { EV_ET_Type1, matchForSymbol, 512, 1, 0, NULL, -1, -1, -1, -1, -1 }	// Header: Match (Dx.x,  Rpt 1)
};

ev_packet_rules_c_struct DIGRF4G_PROT_T_HeaderRules = {
    (sizeof (DIGRF4G_PROT_T_header_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_PROT_T_header_rule_array
};

ev_packet_element_c_struct DIGRF4G_PROT_T_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, -3, 2, NULL, -1, -1, -1, -1, -1 }	// Payload (1 to 256 IQ = 256 * 32-bit max = 256 * 4 = 1024 SI): Match (Dx.x, Min 1 + 2 for CRC-16 = 3, Max = n, Hence Match (Dx.x,  Rpt -3)
};

ev_packet_rules_c_struct DIGRF4G_PROT_T_BodyRules = {
    (sizeof (DIGRF4G_PROT_T_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_PROT_T_body_rule_array
};

ev_packet_element_c_struct DIGRF4G_PROT_T_footer_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, 512, 2, 0, NULL, -1, -1, -1, -1, -1 },	// CRC-16: Match (Dx.x,  Rpt 2)
    { EV_ET_Type1, matchForSymbol, 476, 1, 0, NULL, -1, -1, -1, -1, -1 }	// EOT:    Match (K28.6, Rpt 1)
};

ev_packet_rules_c_struct DIGRF4G_PROT_T_FooterRules = {
    (sizeof (DIGRF4G_PROT_T_footer_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_PROT_T_footer_rule_array
};

// ---------------------------------------------------------------------------

// DigRF4G Packet Type 3 (STALL)

ev_packet_element_c_struct DIGRF4G_STALL_body_rule_array[] = {
    { EV_ET_Type1, matchForSymbol, ev_DIFN_CodeId, -1, 0, NULL, -1, -1, -1, -1, -1 },	// STALL: Match (DIFN, Rpt n)
    { EV_ET_Type1, matchForSymbol, ev_DIFP_CodeId,  1, 0, NULL, -1, -1, -1, -1, -1 }	// PREP:  Match (DIFP, Rpt 1)
};

ev_packet_rules_c_struct DIGRF4G_STALL_BodyRules = {
    (sizeof (DIGRF4G_STALL_body_rule_array) / sizeof (ev_packet_element_c_struct)),
    DIGRF4G_STALL_body_rule_array
};

// ---------------------------------------------------------------------------

ev_packet_type_c_struct DIGRG4G_ProtocolPacketArray[] = {
    // DigRF4G Packet Type 1-a (SYNC5)
    { "SYNC5", &DIGRF4G_SYNC5_HeaderRules, NULL, NULL },
    // DigRF4G Packet Type 1-b (SYNC4)
    { "SYNC4", &DIGRF4G_SYNC4_HeaderRules, NULL, NULL },
    // DigRF4G Packet Type 1-c (SYNC3)
    { "SYNC3", &DIGRF4G_SYNC3_HeaderRules, NULL, NULL },
    // DigRF4G Packet Type 2-a (PROT_E)
    { "PROT_E", &DIGRF4G_PROT_E_HeaderRules, &DIGRF4G_PROT_E_BodyRules, &DIGRF4G_PROT_E_FooterRules },
    // DigRF4G Packet Type 2-a (PROT_T)
    { "PROT_T", &DIGRF4G_PROT_T_HeaderRules, &DIGRF4G_PROT_T_BodyRules, &DIGRF4G_PROT_T_FooterRules },
    // DigRF4G Packet Type 3 (STALL)
    { "STALL", NULL, &DIGRF4G_STALL_BodyRules, NULL }
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif // #ifndef EV_PROTOCOL_DATA_SUPPORT_HXX
