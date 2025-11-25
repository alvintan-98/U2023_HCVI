Unison:U1.0c:S5.3;

/*********************************************************************************/
/***                                                                           ***/
/*** Very Simple program to show a minimum stdprogram and debug stuff          ***/
/***                                                                           ***/
/*********************************************************************************/

/***********************************************************************/
/***                                                                 ***/
/***  The file device.evo provides the information about what tester ***/
/***  resources are to be used, how they are to be used, and the     ***/
/***  connection map of tester resources to device pins              ***/
/***                                                                 ***/
/***********************************************************************/

        /***********************************************************/
        /***             Define Pin Types                        ***/
        /***********************************************************/
        /***                                                     ***/
        /***  This section defines the different types of pins   ***/
        /***  that will be used in the test program. Such as     ***/
        /***  Digital I, O, I/O; Muxed I, O, I/O; Power; and     ***/
        /***  so on. For the sake of consistency, TI programs    ***/
        /***  should always use these four, at a minimum.        ***/
        /***            TI standard predefines:                  ***/
        /***               I - Digital Input PE                  ***/
        /***               O - Digital Output PE                 ***/
        /***              IO - Digital I/O PE                    ***/
        /***             PWR - Device Power Supply               ***/
        /***                                                     ***/
        /***  Put any custom PinTypes to be used here.           ***/
        /***  Critical entries are:                              ***/
        /***  Direction = Input, Output, Bidirectional           ***/
        /***  Mode      = Termination type; NoTerm, PullUp,      ***/
        /***              PullDown. PullUp and PullDown use      ***/
        /***              the programmable load, user must       ***/
        /***              set levels in DC levels.               ***/
        /***  Type      = Type of "instrument"; digital          ***/
        /***              pin is "Norm", power is "Pwr",         ***/
        /***              analog instrument is "Analog"          ***/
        /***  Mux       = For "Norm" only                        ***/
        /***                                                     ***/
        /***********************************************************/

/*****************/
/*** Pin Types ***/
/*****************/


__PinType I {
    __Type = DigitalPin;
    __Direction = Input;
    __Termination = NoTermination;
}
__PinType O {
    __Type = DigitalPin;
    __Direction = Output;
    __Termination = NoTermination;
}
__PinType IO {
    __Type = DigitalPin;
    __Direction = Bidirect;
    __Termination = NoTermination;
}
__PinType PWR {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    __ControlFlags ReloadAtTest = __True;
}
__PinType EXT {
    __Type = DigitalPin;
    __Direction = Input;
    __Termination = NoTermination;
}
__PinType MI {
    __Type = DigitalPin;
    __Direction = Input;
    __Termination = NoTermination;
}
__PinType MO {
    __Type = DigitalPin;
    __Direction = Output;
    __Termination = NoTermination;
}
				
        /***********************************************************/
        /***             Define Load Board                       ***/
        /***********************************************************/
        /***                                                     ***/
        /***  AdapterBoard defines the pin connections           ***/
        /***  on the loadboard. AdapterBoard is made             ***/
        /***  up of Pin entries. Critical entries in             ***/
        /***  Pin entries are:                                   ***/
        /***  Name       = Device pin name                       ***/
        /***  Ppid       = Pin number (can be alpha,             ***/
        /***               so BGA coords can be used             ***/
        /***  PinType = Selects a PinType.                       ***/
        /***  Connection = Allows multiple instruments           ***/
        /***               to be assigned to a single            ***/
        /***               pin name. For pure digital            ***/
        /***               test, it is unused, but for           ***/
        /***               mixed-signal, this is                 ***/
        /***               necessary.                            ***/
        /***     TesterCh= Defines the type of "instrument"      ***/
        /***               for this connection. Other types      ***/
        /***               are available for mixed-signal        ***/
        /***               test. These can be array, to          ***/
        /***               support multiple-site test.           ***/
        /***               First site is 1.                      ***/
        /***  XCoord  = Defines coordinates of the               ***/
        /***            picture of the pin on the                ***/
        /***            GUI tool. Optional.                      ***/
        /***  Shape   = Defines shape of picture on              ***/
        /***            the GUI tool. Optional.                  ***/
        /***  Comment = Puts a comment into Packagetool          ***/
        /***            Pin spreadsheet. Optional.               ***/
        /***                                                     ***/
        /***                                                     ***/
        /***  More than one AdapterBoard can be                  ***/
        /***  listed. Correct AdapterBoard will be               ***/
        /***  selected at program load time.                     ***/
        /***                                                     ***/
        /***********************************************************/

/************************/
/*** PGE Device Table ***/
/************************/

/*__AdapterBoard OneSite {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; }
    }
}

__AdapterBoard TwoSites {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; __TesterChannel[2] = 2; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; __TesterChannel[2] = 3; }
    }
    __MaxSite = 2;
}

__AdapterBoard FourSites {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; __TesterChannel[2] = 2; __TesterChannel[3] = 4; __TesterChannel[4] = 6; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; __TesterChannel[2] = 3; __TesterChannel[3] = 5; __TesterChannel[4] = 7; }
    }
    __MaxSite = 4;
}

__AdapterBoard EightSites {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; __TesterChannel[2] = 2; __TesterChannel[3] = 4; __TesterChannel[4] = 6; __TesterChannel[5] = 8; __TesterChannel[6] = 10; __TesterChannel[7] = 12; __TesterChannel[8] = 14; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; __TesterChannel[2] = 3; __TesterChannel[3] = 5; __TesterChannel[4] = 7; __TesterChannel[5] = 9; __TesterChannel[6] = 11; __TesterChannel[7] = 13; __TesterChannel[8] = 15; }
    }
    __MaxSite = 8;
}

__AdapterBoard SixteenSites {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; __TesterChannel[2] = 2; __TesterChannel[3] = 4; __TesterChannel[4] = 6; __TesterChannel[5] = 8; __TesterChannel[6] = 10; __TesterChannel[7] = 12; __TesterChannel[8] = 14; __TesterChannel[9] = 16; __TesterChannel[10] = 18; __TesterChannel[11] = 20; __TesterChannel[12] = 22; __TesterChannel[13] = 24; __TesterChannel[14] = 26; __TesterChannel[15] = 28; __TesterChannel[16] = 30; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; __TesterChannel[2] = 3; __TesterChannel[3] = 5; __TesterChannel[4] = 7; __TesterChannel[5] = 9; __TesterChannel[6] = 11; __TesterChannel[7] = 13; __TesterChannel[8] = 15; __TesterChannel[9] = 17; __TesterChannel[10] = 19; __TesterChannel[11] = 21; __TesterChannel[12] = 23; __TesterChannel[13] = 25; __TesterChannel[14] = 27; __TesterChannel[15] = 29; __TesterChannel[16] = 31; }
    }
    __MaxSite = 16;
}
__AdapterBoard ThirtyTwoSites {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; __TesterChannel[2] = 2; __TesterChannel[3] = 4; __TesterChannel[4] = 6; __TesterChannel[5] = 8; __TesterChannel[6] = 10; __TesterChannel[7] = 12; __TesterChannel[8] = 14; __TesterChannel[9] = 16; __TesterChannel[10] = 18; __TesterChannel[11] = 20; __TesterChannel[12] = 22; __TesterChannel[13] = 24; __TesterChannel[14] = 26; __TesterChannel[15] = 28; __TesterChannel[16] = 30; __TesterChannel[17] = 32; __TesterChannel[18] = 34; __TesterChannel[19] = 36; __TesterChannel[20] = 38; __TesterChannel[21] = 40; __TesterChannel[22] = 42; __TesterChannel[23] = 44; __TesterChannel[24] = 46; __TesterChannel[25] = 48; __TesterChannel[26] = 50; __TesterChannel[27] = 52; __TesterChannel[28] = 54; __TesterChannel[29] = 56; __TesterChannel[30] = 58; __TesterChannel[31] = 60; __TesterChannel[32] = 62; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; __TesterChannel[2] = 3; __TesterChannel[3] = 5; __TesterChannel[4] = 7; __TesterChannel[5] = 9; __TesterChannel[6] = 11; __TesterChannel[7] = 13; __TesterChannel[8] = 15; __TesterChannel[9] = 17; __TesterChannel[10] = 19; __TesterChannel[11] = 21; __TesterChannel[12] = 23; __TesterChannel[13] = 25; __TesterChannel[14] = 27; __TesterChannel[15] = 29; __TesterChannel[16] = 31; __TesterChannel[17] = 33; __TesterChannel[18] = 35; __TesterChannel[19] = 37; __TesterChannel[20] = 39; __TesterChannel[21] = 41; __TesterChannel[22] = 43; __TesterChannel[23] = 45; __TesterChannel[24] = 47; __TesterChannel[25] = 49; __TesterChannel[26] = 51; __TesterChannel[27] = 53; __TesterChannel[28] = 55; __TesterChannel[29] = 57; __TesterChannel[30] = 59; __TesterChannel[31] = 61; __TesterChannel[32] = 63; }
    }
    __MaxSite = 32;
}
__AdapterBoard SixtyFourSites {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; __TesterChannel[2] = 2; __TesterChannel[3] = 4; __TesterChannel[4] = 6; __TesterChannel[5] = 8; __TesterChannel[6] = 10; __TesterChannel[7] = 12; __TesterChannel[8] = 14; __TesterChannel[9] = 16; __TesterChannel[10] = 18; __TesterChannel[11] = 20; __TesterChannel[12] = 22; __TesterChannel[13] = 24; __TesterChannel[14] = 26; __TesterChannel[15] = 28; __TesterChannel[16] = 30; __TesterChannel[17] = 32; __TesterChannel[18] = 34; __TesterChannel[19] = 36; __TesterChannel[20] = 38; __TesterChannel[21] = 40; __TesterChannel[22] = 42; __TesterChannel[23] = 44; __TesterChannel[24] = 46; __TesterChannel[25] = 48; __TesterChannel[26] = 50; __TesterChannel[27] = 52; __TesterChannel[28] = 54; __TesterChannel[29] = 56; __TesterChannel[30] = 58; __TesterChannel[31] = 60; __TesterChannel[32] = 62; __TesterChannel[33] = 64; __TesterChannel[34] = 66; __TesterChannel[35] = 68; __TesterChannel[36] = 70; __TesterChannel[37] = 72; __TesterChannel[38] = 74; __TesterChannel[39] = 76; __TesterChannel[40] = 78; __TesterChannel[41] = 80; __TesterChannel[42] = 82; __TesterChannel[43] = 84; __TesterChannel[44] = 86; __TesterChannel[45] = 88; __TesterChannel[46] = 90; __TesterChannel[47] = 92; __TesterChannel[48] = 94; __TesterChannel[49] = 96; __TesterChannel[50] = 98; __TesterChannel[51] = 100; __TesterChannel[52] = 102; __TesterChannel[53] = 104; __TesterChannel[54] = 106; __TesterChannel[55] = 108; __TesterChannel[56] = 110; __TesterChannel[57] = 112; __TesterChannel[58] = 114; __TesterChannel[59] = 116; __TesterChannel[60] = 118; __TesterChannel[61] = 120; __TesterChannel[62] = 122; __TesterChannel[63] = 124; __TesterChannel[64] = 126; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; __TesterChannel[2] = 3; __TesterChannel[3] = 5; __TesterChannel[4] = 7; __TesterChannel[5] = 9; __TesterChannel[6] = 11; __TesterChannel[7] = 13; __TesterChannel[8] = 15; __TesterChannel[9] = 17; __TesterChannel[10] = 19; __TesterChannel[11] = 21; __TesterChannel[12] = 23; __TesterChannel[13] = 25; __TesterChannel[14] = 27; __TesterChannel[15] = 29; __TesterChannel[16] = 31; __TesterChannel[17] = 33; __TesterChannel[18] = 35; __TesterChannel[19] = 37; __TesterChannel[20] = 39; __TesterChannel[21] = 41; __TesterChannel[22] = 43; __TesterChannel[23] = 45; __TesterChannel[24] = 47; __TesterChannel[25] = 49; __TesterChannel[26] = 51; __TesterChannel[27] = 53; __TesterChannel[28] = 55; __TesterChannel[29] = 57; __TesterChannel[30] = 59; __TesterChannel[31] = 61; __TesterChannel[32] = 63; __TesterChannel[33] = 65; __TesterChannel[34] = 67; __TesterChannel[35] = 69; __TesterChannel[36] = 71; __TesterChannel[37] = 73; __TesterChannel[38] = 75; __TesterChannel[39] = 77; __TesterChannel[40] = 79; __TesterChannel[41] = 81; __TesterChannel[42] = 83; __TesterChannel[43] = 85; __TesterChannel[44] = 87; __TesterChannel[45] = 89; __TesterChannel[46] = 91; __TesterChannel[47] = 93; __TesterChannel[48] = 95; __TesterChannel[49] = 97; __TesterChannel[50] = 99; __TesterChannel[51] = 101; __TesterChannel[52] = 103; __TesterChannel[53] = 105; __TesterChannel[54] = 107; __TesterChannel[55] = 109; __TesterChannel[56] = 111; __TesterChannel[57] = 113; __TesterChannel[58] = 115; __TesterChannel[59] = 117; __TesterChannel[60] = 119; __TesterChannel[61] = 121; __TesterChannel[62] = 123; __TesterChannel[63] = 125; __TesterChannel[64] = 127; }
    }
    __MaxSite = 64;
}
__AdapterBoard HundredTwentyEightSites {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 0; __TesterChannel[2] = 2; __TesterChannel[3] = 4; __TesterChannel[4] = 6; __TesterChannel[5] = 8; __TesterChannel[6] = 10; __TesterChannel[7] = 12; __TesterChannel[8] = 14; __TesterChannel[9] = 16; __TesterChannel[10] = 18; __TesterChannel[11] = 20; __TesterChannel[12] = 22; __TesterChannel[13] = 24; __TesterChannel[14] = 26; __TesterChannel[15] = 28; __TesterChannel[16] = 30; __TesterChannel[17] = 32; __TesterChannel[18] = 34; __TesterChannel[19] = 36; __TesterChannel[20] = 38; __TesterChannel[21] = 40; __TesterChannel[22] = 42; __TesterChannel[23] = 44; __TesterChannel[24] = 46; __TesterChannel[25] = 48; __TesterChannel[26] = 50; __TesterChannel[27] = 52; __TesterChannel[28] = 54; __TesterChannel[29] = 56; __TesterChannel[30] = 58; __TesterChannel[31] = 60; __TesterChannel[32] = 62; __TesterChannel[33] = 64; __TesterChannel[34] = 66; __TesterChannel[35] = 68; __TesterChannel[36] = 70; __TesterChannel[37] = 72; __TesterChannel[38] = 74; __TesterChannel[39] = 76; __TesterChannel[40] = 78; __TesterChannel[41] = 80; __TesterChannel[42] = 82; __TesterChannel[43] = 84; __TesterChannel[44] = 86; __TesterChannel[45] = 88; __TesterChannel[46] = 90; __TesterChannel[47] = 92; __TesterChannel[48] = 94; __TesterChannel[49] = 96; __TesterChannel[50] = 98; __TesterChannel[51] = 100; __TesterChannel[52] = 102; __TesterChannel[53] = 104; __TesterChannel[54] = 106; __TesterChannel[55] = 108; __TesterChannel[56] = 110; __TesterChannel[57] = 112; __TesterChannel[58] = 114; __TesterChannel[59] = 116; __TesterChannel[60] = 118; __TesterChannel[61] = 120; __TesterChannel[62] = 122; __TesterChannel[63] = 124; __TesterChannel[64] = 126; __TesterChannel[65] = 128; __TesterChannel[66] = 130; __TesterChannel[67] = 132; __TesterChannel[68] = 134; __TesterChannel[69] = 136; __TesterChannel[70] = 138; __TesterChannel[71] = 140; __TesterChannel[72] = 142; __TesterChannel[73] = 144; __TesterChannel[74] = 146; __TesterChannel[75] = 148; __TesterChannel[76] = 150; __TesterChannel[77] = 152; __TesterChannel[78] = 154; __TesterChannel[79] = 156; __TesterChannel[80] = 158; __TesterChannel[81] = 160; __TesterChannel[82] = 162; __TesterChannel[83] = 164; __TesterChannel[84] = 166; __TesterChannel[85] = 168; __TesterChannel[86] = 170; __TesterChannel[87] = 172; __TesterChannel[88] = 174; __TesterChannel[89] = 176; __TesterChannel[90] = 178; __TesterChannel[91] = 180; __TesterChannel[92] = 182; __TesterChannel[93] = 184; __TesterChannel[94] = 186; __TesterChannel[95] = 188; __TesterChannel[96] = 190; __TesterChannel[97] = 192; __TesterChannel[98] = 194; __TesterChannel[99] = 196; __TesterChannel[100] = 198; __TesterChannel[101] = 200; __TesterChannel[102] = 202; __TesterChannel[103] = 204; __TesterChannel[104] = 206; __TesterChannel[105] = 208; __TesterChannel[106] = 210; __TesterChannel[107] = 212; __TesterChannel[108] = 214; __TesterChannel[109] = 216; __TesterChannel[110] = 218; __TesterChannel[111] = 220; __TesterChannel[112] = 222; __TesterChannel[113] = 224; __TesterChannel[114] = 226; __TesterChannel[115] = 228; __TesterChannel[116] = 230; __TesterChannel[117] = 232; __TesterChannel[118] = 234; __TesterChannel[119] = 236; __TesterChannel[120] = 238; __TesterChannel[121] = 240; __TesterChannel[122] = 242; __TesterChannel[123] = 244; __TesterChannel[124] = 246; __TesterChannel[125] = 248; __TesterChannel[126] = 250; __TesterChannel[127] = 252; __TesterChannel[128] = 254; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1; __TesterChannel[2] = 3; __TesterChannel[3] = 5; __TesterChannel[4] = 7; __TesterChannel[5] = 9; __TesterChannel[6] = 11; __TesterChannel[7] = 13; __TesterChannel[8] = 15; __TesterChannel[9] = 17; __TesterChannel[10] = 19; __TesterChannel[11] = 21; __TesterChannel[12] = 23; __TesterChannel[13] = 25; __TesterChannel[14] = 27; __TesterChannel[15] = 29; __TesterChannel[16] = 31; __TesterChannel[17] = 33; __TesterChannel[18] = 35; __TesterChannel[19] = 37; __TesterChannel[20] = 39; __TesterChannel[21] = 41; __TesterChannel[22] = 43; __TesterChannel[23] = 45; __TesterChannel[24] = 47; __TesterChannel[25] = 49; __TesterChannel[26] = 51; __TesterChannel[27] = 53; __TesterChannel[28] = 55; __TesterChannel[29] = 57; __TesterChannel[30] = 59; __TesterChannel[31] = 61; __TesterChannel[32] = 63; __TesterChannel[33] = 65; __TesterChannel[34] = 67; __TesterChannel[35] = 69; __TesterChannel[36] = 71; __TesterChannel[37] = 73; __TesterChannel[38] = 75; __TesterChannel[39] = 77; __TesterChannel[40] = 79; __TesterChannel[41] = 81; __TesterChannel[42] = 83; __TesterChannel[43] = 85; __TesterChannel[44] = 87; __TesterChannel[45] = 89; __TesterChannel[46] = 91; __TesterChannel[47] = 93; __TesterChannel[48] = 95; __TesterChannel[49] = 97; __TesterChannel[50] = 99; __TesterChannel[51] = 101; __TesterChannel[52] = 103; __TesterChannel[53] = 105; __TesterChannel[54] = 107; __TesterChannel[55] = 109; __TesterChannel[56] = 111; __TesterChannel[57] = 113; __TesterChannel[58] = 115; __TesterChannel[59] = 117; __TesterChannel[60] = 119; __TesterChannel[61] = 121; __TesterChannel[62] = 123; __TesterChannel[63] = 125; __TesterChannel[64] = 127; __TesterChannel[65] = 129; __TesterChannel[66] = 131; __TesterChannel[67] = 133; __TesterChannel[68] = 135; __TesterChannel[69] = 137; __TesterChannel[70] = 139; __TesterChannel[71] = 141; __TesterChannel[72] = 143; __TesterChannel[73] = 145; __TesterChannel[74] = 147; __TesterChannel[75] = 149; __TesterChannel[76] = 151; __TesterChannel[77] = 153; __TesterChannel[78] = 155; __TesterChannel[79] = 157; __TesterChannel[80] = 159; __TesterChannel[81] = 161; __TesterChannel[82] = 163; __TesterChannel[83] = 165; __TesterChannel[84] = 167; __TesterChannel[85] = 169; __TesterChannel[86] = 171; __TesterChannel[87] = 173; __TesterChannel[88] = 175; __TesterChannel[89] = 177; __TesterChannel[90] = 179; __TesterChannel[91] = 181; __TesterChannel[92] = 183; __TesterChannel[93] = 185; __TesterChannel[94] = 187; __TesterChannel[95] = 189; __TesterChannel[96] = 191; __TesterChannel[97] = 193; __TesterChannel[98] = 195; __TesterChannel[99] = 197; __TesterChannel[100] = 199; __TesterChannel[101] = 201; __TesterChannel[102] = 203; __TesterChannel[103] = 205; __TesterChannel[104] = 207; __TesterChannel[105] = 209; __TesterChannel[106] = 211; __TesterChannel[107] = 213; __TesterChannel[108] = 215; __TesterChannel[109] = 217; __TesterChannel[110] = 219; __TesterChannel[111] = 221; __TesterChannel[112] = 223; __TesterChannel[113] = 225; __TesterChannel[114] = 227; __TesterChannel[115] = 229; __TesterChannel[116] = 231; __TesterChannel[117] = 233; __TesterChannel[118] = 235; __TesterChannel[119] = 237; __TesterChannel[120] = 239; __TesterChannel[121] = 241; __TesterChannel[122] = 243; __TesterChannel[123] = 245; __TesterChannel[124] = 247; __TesterChannel[125] = 249; __TesterChannel[126] = 251; __TesterChannel[127] = 253; __TesterChannel[128] = 255; }
    }
    __MaxSite = 128;
}*/

__AdapterBoard HundredTwentyEightSites_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; __TesterChannel[2] = 1058; __TesterChannel[3] = 1060; __TesterChannel[4] = 1062; __TesterChannel[5] = 1064; __TesterChannel[6] = 1066; __TesterChannel[7] = 1068; __TesterChannel[8] = 1070; __TesterChannel[9] = 1072; __TesterChannel[10] = 1074; __TesterChannel[11] = 1076; __TesterChannel[12] = 1078; __TesterChannel[13] = 1080; __TesterChannel[14] = 1082; __TesterChannel[15] = 1084; __TesterChannel[16] = 1086; __TesterChannel[17] = 1088; __TesterChannel[18] = 1090; __TesterChannel[19] = 1092; __TesterChannel[20] = 1094; __TesterChannel[21] = 1096; __TesterChannel[22] = 1098; __TesterChannel[23] = 1100; __TesterChannel[24] = 1102; __TesterChannel[25] = 1104; __TesterChannel[26] = 1106; __TesterChannel[27] = 1108; __TesterChannel[28] = 1110; __TesterChannel[29] = 1112; __TesterChannel[30] = 1114; __TesterChannel[31] = 1116; __TesterChannel[32] = 1118; __TesterChannel[33] = 1120; __TesterChannel[34] = 1122; __TesterChannel[35] = 1124; __TesterChannel[36] = 1126; __TesterChannel[37] = 1128; __TesterChannel[38] = 1130; __TesterChannel[39] = 1132; __TesterChannel[40] = 1134; __TesterChannel[41] = 1136; __TesterChannel[42] = 1138; __TesterChannel[43] = 1140; __TesterChannel[44] = 1142; __TesterChannel[45] = 1144; __TesterChannel[46] = 1146; __TesterChannel[47] = 1148; __TesterChannel[48] = 1150; __TesterChannel[49] = 1344; __TesterChannel[50] = 1346; __TesterChannel[51] = 1348; __TesterChannel[52] = 1350; __TesterChannel[53] = 1352; __TesterChannel[54] = 1354; __TesterChannel[55] = 1356; __TesterChannel[56] = 1358; __TesterChannel[57] = 1360; __TesterChannel[58] = 1362; __TesterChannel[59] = 1364; __TesterChannel[60] = 1366; __TesterChannel[61] = 1368; __TesterChannel[62] = 1370; __TesterChannel[63] = 1372; __TesterChannel[64] = 1374; __TesterChannel[65] = 1376; __TesterChannel[66] = 1378; __TesterChannel[67] = 1380; __TesterChannel[68] = 1382; __TesterChannel[69] = 1384; __TesterChannel[70] = 1386; __TesterChannel[71] = 1388; __TesterChannel[72] = 1390; __TesterChannel[73] = 1392; __TesterChannel[74] = 1394; __TesterChannel[75] = 1396; __TesterChannel[76] = 1398; __TesterChannel[77] = 1400; __TesterChannel[78] = 1402; __TesterChannel[79] = 1404; __TesterChannel[80] = 1406; __TesterChannel[81] = 1408; __TesterChannel[82] = 1410; __TesterChannel[83] = 1412; __TesterChannel[84] = 1414; __TesterChannel[85] = 1416; __TesterChannel[86] = 1418; __TesterChannel[87] = 1420; __TesterChannel[88] = 1422; __TesterChannel[89] = 1424; __TesterChannel[90] = 1426; __TesterChannel[91] = 1428; __TesterChannel[92] = 1430; __TesterChannel[93] = 1432; __TesterChannel[94] = 1434; __TesterChannel[95] = 1436; __TesterChannel[96] = 1438; __TesterChannel[97] = 1440; __TesterChannel[98] = 1442; __TesterChannel[99] = 1444; __TesterChannel[100] = 1446; __TesterChannel[101] = 1448; __TesterChannel[102] = 1450; __TesterChannel[103] = 1452; __TesterChannel[104] = 1454; __TesterChannel[105] = 1456; __TesterChannel[106] = 1458; __TesterChannel[107] = 1460; __TesterChannel[108] = 1462; __TesterChannel[109] = 1464; __TesterChannel[110] = 1466; __TesterChannel[111] = 1468; __TesterChannel[112] = 1470; __TesterChannel[113] = 1472; __TesterChannel[114] = 1474; __TesterChannel[115] = 1476; __TesterChannel[116] = 1478; __TesterChannel[117] = 1480; __TesterChannel[118] = 1482; __TesterChannel[119] = 1484; __TesterChannel[120] = 1486; __TesterChannel[121] = 1488; __TesterChannel[122] = 1490; __TesterChannel[123] = 1492; __TesterChannel[124] = 1494; __TesterChannel[125] = 1496; __TesterChannel[126] = 1498; __TesterChannel[127] = 1500; __TesterChannel[128] = 1502; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] {  __TesterChannel[1] = 1057; __TesterChannel[2] = 1059; __TesterChannel[3] = 1061; __TesterChannel[4] = 1063; __TesterChannel[5] = 1065; __TesterChannel[6] = 1067;__TesterChannel[7] = 1069; __TesterChannel[8] = 1071; __TesterChannel[9] = 1073; __TesterChannel[10] = 1075; __TesterChannel[11] = 1077; __TesterChannel[12] = 1079; __TesterChannel[13] = 1081; __TesterChannel[14] = 1083; __TesterChannel[15] = 1085; __TesterChannel[16] = 1087; __TesterChannel[17] = 1089; __TesterChannel[18] = 1091; __TesterChannel[19] = 1093; __TesterChannel[20] = 1095; __TesterChannel[21] = 1097; __TesterChannel[22] = 1099; __TesterChannel[23] = 1101; __TesterChannel[24] = 1103; __TesterChannel[25] = 1105; __TesterChannel[26] = 1107; __TesterChannel[27] = 1109; __TesterChannel[28] = 1111; __TesterChannel[29] = 1113; __TesterChannel[30] = 1115; __TesterChannel[31] = 1117; __TesterChannel[32] = 1119; __TesterChannel[33] = 1121; __TesterChannel[34] = 1123; __TesterChannel[35] = 1125; __TesterChannel[36] = 1127; __TesterChannel[37] = 1129; __TesterChannel[38] = 1131; __TesterChannel[39] = 1133; __TesterChannel[40] = 1135; __TesterChannel[41] = 1137; __TesterChannel[42] = 1139; __TesterChannel[43] = 1141; __TesterChannel[44] = 1143; __TesterChannel[45] = 1145; __TesterChannel[46] = 1147; __TesterChannel[47] = 1149; __TesterChannel[48] = 1151; __TesterChannel[49] = 1345; __TesterChannel[50] = 1347; __TesterChannel[51] = 1349; __TesterChannel[52] = 1351; __TesterChannel[53] = 1353; __TesterChannel[54] = 1355; __TesterChannel[55] = 1357; __TesterChannel[56] = 1359; __TesterChannel[57] = 1361; __TesterChannel[58] = 1363; __TesterChannel[59] = 1365; __TesterChannel[60] = 1367; __TesterChannel[61] = 1369; __TesterChannel[62] = 1371; __TesterChannel[63] = 1373; __TesterChannel[64] = 1375; __TesterChannel[65] = 1377; __TesterChannel[66] = 1379; __TesterChannel[67] = 1381; __TesterChannel[68] = 1383; __TesterChannel[69] = 1385; __TesterChannel[70] = 1387; __TesterChannel[71] = 1389; __TesterChannel[72] = 1391; __TesterChannel[73] = 1393; __TesterChannel[74] = 1395; __TesterChannel[75] = 1397; __TesterChannel[76] = 1399; __TesterChannel[77] = 1401; __TesterChannel[78] = 1403; __TesterChannel[79] = 1405; __TesterChannel[80] = 1407; __TesterChannel[81] = 1409; __TesterChannel[82] = 1411; __TesterChannel[83] = 1413; __TesterChannel[84] = 1415; __TesterChannel[85] = 1417; __TesterChannel[86] = 1419; __TesterChannel[87] = 1421; __TesterChannel[88] = 1423; __TesterChannel[89] = 1425; __TesterChannel[90] = 1427; __TesterChannel[91] = 1429; __TesterChannel[92] = 1431; __TesterChannel[93] = 1433; __TesterChannel[94] = 1435; __TesterChannel[95] = 1437; __TesterChannel[96] = 1439; __TesterChannel[97] = 1441; __TesterChannel[98] = 1443; __TesterChannel[99] = 1445; __TesterChannel[100] = 1447; __TesterChannel[101] = 1449; __TesterChannel[102] = 1451; __TesterChannel[103] = 1453; __TesterChannel[104] = 1455; __TesterChannel[105] = 1457; __TesterChannel[106] = 1459; __TesterChannel[107] = 1461; __TesterChannel[108] = 1463; __TesterChannel[109] = 1465; __TesterChannel[110] = 1467; __TesterChannel[111] = 1469; __TesterChannel[112] = 1471; __TesterChannel[113] = 1473; __TesterChannel[114] = 1475; __TesterChannel[115] = 1477; __TesterChannel[116] = 1479; __TesterChannel[117] = 1481; __TesterChannel[118] = 1483; __TesterChannel[119] = 1485; __TesterChannel[120] = 1487; __TesterChannel[121] = 1489; __TesterChannel[122] = 1491; __TesterChannel[123] = 1493; __TesterChannel[124] = 1495; __TesterChannel[125] = 1497; __TesterChannel[126] = 1499; __TesterChannel[127] = 1501; __TesterChannel[128] = 1503; }
    }
    __MaxSite = 128;
}
__AdapterBoard SixtyFourSites_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; __TesterChannel[2] = 1058; __TesterChannel[3] = 1060; __TesterChannel[4] = 1062; __TesterChannel[5] = 1064; __TesterChannel[6] = 1066; __TesterChannel[7] = 1068; __TesterChannel[8] = 1070; __TesterChannel[9] = 1072; __TesterChannel[10] = 1074; __TesterChannel[11] = 1076; __TesterChannel[12] = 1078; __TesterChannel[13] = 1080; __TesterChannel[14] = 1082; __TesterChannel[15] = 1084; __TesterChannel[16] = 1086; __TesterChannel[17] = 1088; __TesterChannel[18] = 1090; __TesterChannel[19] = 1092; __TesterChannel[20] = 1094; __TesterChannel[21] = 1096; __TesterChannel[22] = 1098; __TesterChannel[23] = 1100; __TesterChannel[24] = 1102; __TesterChannel[25] = 1104; __TesterChannel[26] = 1106; __TesterChannel[27] = 1108; __TesterChannel[28] = 1110; __TesterChannel[29] = 1112; __TesterChannel[30] = 1114; __TesterChannel[31] = 1116; __TesterChannel[32] = 1118; __TesterChannel[33] = 1120; __TesterChannel[34] = 1122; __TesterChannel[35] = 1124; __TesterChannel[36] = 1126; __TesterChannel[37] = 1128; __TesterChannel[38] = 1130; __TesterChannel[39] = 1132; __TesterChannel[40] = 1134; __TesterChannel[41] = 1136; __TesterChannel[42] = 1138; __TesterChannel[43] = 1140; __TesterChannel[44] = 1142; __TesterChannel[45] = 1144; __TesterChannel[46] = 1146; __TesterChannel[47] = 1148; __TesterChannel[48] = 1150; __TesterChannel[49] = 1344; __TesterChannel[50] = 1346; __TesterChannel[51] = 1348; __TesterChannel[52] = 1350; __TesterChannel[53] = 1352; __TesterChannel[54] = 1354; __TesterChannel[55] = 1356; __TesterChannel[56] = 1358; __TesterChannel[57] = 1360; __TesterChannel[58] = 1362; __TesterChannel[59] = 1364; __TesterChannel[60] = 1366; __TesterChannel[61] = 1368; __TesterChannel[62] = 1370; __TesterChannel[63] = 1372; __TesterChannel[64] = 1374; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1057; __TesterChannel[2] = 1059; __TesterChannel[3] = 1061; __TesterChannel[4] = 1063; __TesterChannel[5] = 1065; __TesterChannel[6] = 1067;__TesterChannel[7] = 1069; __TesterChannel[8] = 1071; __TesterChannel[9] = 1073; __TesterChannel[10] = 1075; __TesterChannel[11] = 1077; __TesterChannel[12] = 1079; __TesterChannel[13] = 1081; __TesterChannel[14] = 1083; __TesterChannel[15] = 1085; __TesterChannel[16] = 1087; __TesterChannel[17] = 1089; __TesterChannel[18] = 1091; __TesterChannel[19] = 1093; __TesterChannel[20] = 1095; __TesterChannel[21] = 1097; __TesterChannel[22] = 1099; __TesterChannel[23] = 1101; __TesterChannel[24] = 1103; __TesterChannel[25] = 1105; __TesterChannel[26] = 1107; __TesterChannel[27] = 1109; __TesterChannel[28] = 1111; __TesterChannel[29] = 1113; __TesterChannel[30] = 1115; __TesterChannel[31] = 1117; __TesterChannel[32] = 1119; __TesterChannel[33] = 1121; __TesterChannel[34] = 1123; __TesterChannel[35] = 1125; __TesterChannel[36] = 1127; __TesterChannel[37] = 1129; __TesterChannel[38] = 1131; __TesterChannel[39] = 1133; __TesterChannel[40] = 1135; __TesterChannel[41] = 1137; __TesterChannel[42] = 1139; __TesterChannel[43] = 1141; __TesterChannel[44] = 1143; __TesterChannel[45] = 1145; __TesterChannel[46] = 1147; __TesterChannel[47] = 1149; __TesterChannel[48] = 1151; __TesterChannel[49] = 1345; __TesterChannel[50] = 1347; __TesterChannel[51] = 1349; __TesterChannel[52] = 1351; __TesterChannel[53] = 1353; __TesterChannel[54] = 1355; __TesterChannel[55] = 1357; __TesterChannel[56] = 1359; __TesterChannel[57] = 1361; __TesterChannel[58] = 1363; __TesterChannel[59] = 1365; __TesterChannel[60] = 1367; __TesterChannel[61] = 1369; __TesterChannel[62] = 1371; __TesterChannel[63] = 1373; __TesterChannel[64] = 1375; }
    }
    __MaxSite = 64;
}
__AdapterBoard ThirtyTwoSites_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; __TesterChannel[2] = 1058; __TesterChannel[3] = 1060; __TesterChannel[4] = 1062; __TesterChannel[5] = 1064; __TesterChannel[6] = 1066; __TesterChannel[7] = 1068; __TesterChannel[8] = 1070; __TesterChannel[9] = 1072; __TesterChannel[10] = 1074; __TesterChannel[11] = 1076; __TesterChannel[12] = 1078; __TesterChannel[13] = 1080; __TesterChannel[14] = 1082; __TesterChannel[15] = 1084; __TesterChannel[16] = 1086; __TesterChannel[17] = 1088; __TesterChannel[18] = 1090; __TesterChannel[19] = 1092; __TesterChannel[20] = 1094; __TesterChannel[21] = 1096; __TesterChannel[22] = 1098; __TesterChannel[23] = 1100; __TesterChannel[24] = 1102; __TesterChannel[25] = 1104; __TesterChannel[26] = 1106; __TesterChannel[27] = 1108; __TesterChannel[28] = 1110; __TesterChannel[29] = 1112; __TesterChannel[30] = 1114; __TesterChannel[31] = 1116; __TesterChannel[32] = 1118; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1057; __TesterChannel[2] = 1059; __TesterChannel[3] = 1061; __TesterChannel[4] = 1063; __TesterChannel[5] = 1065; __TesterChannel[6] = 1067; __TesterChannel[7] = 1069; __TesterChannel[8] = 1071; __TesterChannel[9] = 1073; __TesterChannel[10] = 1075; __TesterChannel[11] = 1077; __TesterChannel[12] = 1079; __TesterChannel[13] = 1081; __TesterChannel[14] = 1083; __TesterChannel[15] = 1085; __TesterChannel[16] = 1087; __TesterChannel[17] = 1089; __TesterChannel[18] = 1091; __TesterChannel[19] = 1093; __TesterChannel[20] = 1095; __TesterChannel[21] = 1097; __TesterChannel[22] = 1099; __TesterChannel[23] = 1101; __TesterChannel[24] = 1103; __TesterChannel[25] = 1105; __TesterChannel[26] = 1107; __TesterChannel[27] = 1109; __TesterChannel[28] = 1111; __TesterChannel[29] = 1113; __TesterChannel[30] = 1115; __TesterChannel[31] = 1117; __TesterChannel[32] = 1119; }
    }
    __MaxSite = 32;
}
__AdapterBoard SixteenSites_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; __TesterChannel[2] = 1058; __TesterChannel[3] = 1060; __TesterChannel[4] = 1062; __TesterChannel[5] = 1064; __TesterChannel[6] = 1066; __TesterChannel[7] = 1068; __TesterChannel[8] = 1070; __TesterChannel[9] = 1072; __TesterChannel[10] = 1074; __TesterChannel[11] = 1076; __TesterChannel[12] = 1078; __TesterChannel[13] = 1080; __TesterChannel[14] = 1082; __TesterChannel[15] = 1084; __TesterChannel[16] = 1086; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1057; __TesterChannel[2] = 1059; __TesterChannel[3] = 1061; __TesterChannel[4] = 1063; __TesterChannel[5] = 1065; __TesterChannel[6] = 1067; __TesterChannel[7] = 1069; __TesterChannel[8] = 1071; __TesterChannel[9] = 1073; __TesterChannel[10] = 1075; __TesterChannel[11] = 1077; __TesterChannel[12] = 1079; __TesterChannel[13] = 1081; __TesterChannel[14] = 1083; __TesterChannel[15] = 1085; __TesterChannel[16] = 1087; }
    }
    __MaxSite = 16;
}
__AdapterBoard EightSites_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; __TesterChannel[2] = 1058; __TesterChannel[3] = 1060; __TesterChannel[4] = 1062; __TesterChannel[5] = 1064; __TesterChannel[6] = 1066; __TesterChannel[7] = 1068; __TesterChannel[8] = 1070; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1057; __TesterChannel[2] = 1059; __TesterChannel[3] = 1061; __TesterChannel[4] = 1063; __TesterChannel[5] = 1065; __TesterChannel[6] = 1067; __TesterChannel[7] = 1069; __TesterChannel[8] = 1071; }
    }
    __MaxSite = 8;
}
__AdapterBoard FourSites_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; __TesterChannel[2] = 1058; __TesterChannel[3] = 1060; __TesterChannel[4] = 1062; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1057; __TesterChannel[2] = 1059; __TesterChannel[3] = 1061; __TesterChannel[4] = 1063; }
    }
    __MaxSite = 4;
}
__AdapterBoard TwoSites_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; __TesterChannel[2] = 1058; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1057; __TesterChannel[2] = 1059; }
    }
    __MaxSite = 2;
}
__AdapterBoard OneSite_DMDx {
    __Pin { __Name = L1; __Ppid = " 10  "; __XCoord = (360,240); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1056; }
    }
    __Pin { __Name = L2; __Ppid = " 10  "; __XCoord = (360,360); __Shape = 16; __PinType = IO;
        __Connection[0] { __TesterChannel[1] = 1057; }
    }
}

/*********************************************************************************/
/***                                                                           ***/
/*** Very Simple program to show a minimum stdprogram and debug stuff          ***/
/***                                                                           ***/
/*********************************************************************************/


/****************/
/*** All Pins ***/
/****************/

__PinGroup in_pins {
	__Group = __Expression { __String = "L1+L2"; }
}
__PinGroup ALLPINS {
	__Group = __Expression { __String = "L1+L2"; }
}
