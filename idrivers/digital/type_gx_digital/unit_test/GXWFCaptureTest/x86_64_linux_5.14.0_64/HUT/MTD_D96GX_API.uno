Unison:U1.0c:S5.3;

MTDPattern MTD_D96GX_API {
    DomainGroup D96GX_Grp {
        PeriodRatio = 5;
        Domain D_5M {
            DomainRatio = 8;
        }
        Domain D_8M {
            DomainRatio = 5;
        }
        Domain D_10M {
            DomainRatio = 4;
        }		
    }
}

Domain D_5M {
    Type Logic;
    PinList = "D0_PatternPins";
	PinUsage "D0_D96Pins" = D96;
    PinUsage "D0_GXPins" = GX;
    AliasMap LTXC_DigMap;
    Default WaveformTable WFT0;
Comment = "
                 	-------- -------- 
                 	D96PinsA D96PinsB 
                 	-------- -------- 
				 	GX1PinsA GX1PinsB 
				 	-------- -------- 
                 	Input    Output   
                 	-------- -------- 
                 	X1       X1       
                 	-------- -------- 
";
$D96GX_API_st
                  * 00000000 XXXXXXXX
                    00000000 XXXXXXXX*; "0"

                  * 00000000 LLLLLLLL
                    00000000 LLLLLLLL*; "1"

                  * 11111111 HHHHHHHH
                    11111111 HHHHHHHH*; "2"

                  * 00000000 LLLLLLLL
                    00000000 LLLLLLLL*; "3"

                  * 11111111 HHHHHHHH
                    11111111 HHHHHHHH*; "4"
$LabelA
                  * 10111111 HLHHHHHH
                    01011111 LHLHHHHH*; <RPT 101> "5"

                  * 11101000 HHHLHLLL
                    00111111 LLHHHHHH*; "6"

                  * 11101001 HHHLHLLH
                    01010100 LHLHLHLL*; "7"

                  * 11001010 HHLLHLHL
                    00111010 LLHHHLHL*; "8"

                  * 00111101 LLHHHHLH
                    00000100 LLLLLHLL*; "9"

                  * 11101000 HHHLHLLL
                    00001110 LLLLHHHL*; "10"

                  * 01000001 LHLLLLLH
                    10010000 HLLHLLLL*; "11"

                  * 00100010 LLHLLLHL
                    00101001 LLHLHLLH*; "12"

                  * 11101010 HHHLHLHL
                    11110011 HHHHLLHH*; "13"

                  * 01000110 LHLLLHHL
                    00100101 LLHLLHLH*; "14"

                  * 11111010 HHHHHLHL
                    10111001 HLHHHLLH*; "15"

                  * 00000100 LLLLLHLL
                    00001010 LLLLHLHL*; "16"

                  * 00001110 LLLLHHHL
                    11000101 HHLLLHLH*; "17"

                  * 00110111 LLHHLHHH
                    00000100 LLLLLHLL*; "18"

                  * 00111001 LLHHHLLH
                    10100000 HLHLLLLL*; "19"

                  * 00000001 LLLLLLLH
                    11000101 HHLLLHLH*; "20"

                  * 10010010 HLLHLLHL
                    01100110 LHHLLHHL*; "21"

                  * 00111101 LLHHHHLH
                    11100001 HHHLLLLH*; "22"

                  * 00110000 LLHHLLLL
                    00101011 LLHLHLHH*; "23"

                  * 10100100 HLHLLHLL
                    10011001 HLLHHLLH*; "24"

                  * 01100000 LHHLLLLL
                    11110111 HHHHLHHH*; "25"

                  * 11000000 HHLLLLLL
                    01100011 LHHLLLHH*; "26"
					 
                  * 11111111 HHHHHHHH
                    11111111 HHHHHHHH*; "27"

                  * 10111111 HLHHHHHH
                    01011111 LHLHHHHH*; "28"

                  * 11101000 HHHLHLLL
                    00111111 LLHHHHHH*; "29"

                  * 11101001 HHHLHLLH
                    01010100 LHLHLHLL*; "30"

                  * 11001010 HHLLHLHL
                    00111010 LLHHHLHL*; "31"

                  * 00111101 LLHHHHLH
                    00000100 LLLLLHLL*; "32"

                  * 11101000 HHHLHLLL
                    00001110 LLLLHHHL*; "33"

                  * 01000001 LHLLLLLH
                    10010000 HLLHLLLL*; "34"

                  * 00100010 LLHLLLHL
                    00101001 LLHLHLLH*; "35"

                  * 11101010 HHHLHLHL
                    11110011 HHHHLLHH*; "36"

                  * 01000110 LHLLLHHL
                    00100101 LLHLLHLH*; "37"

                  * 11111010 HHHHHLHL
                    10111001 HLHHHLLH*; "38"

                  * 00000100 LLLLLHLL
                    00001010 LLLLHLHL*; "39"

                  * 00001110 LLLLHHHL
                    11000101 HHLLLHLH*; "40"

                  * 00110111 LLHHLHHH
                    00000100 LLLLLHLL*; "41"

                  * 00111001 LLHHHLLH
                    10100000 HLHLLLLL*; "42"

                  * 00000001 LLLLLLLH
                    11000101 HHLLLHLH*; "43"

                  * 10010010 HLLHLLHL
                    01100110 LHHLLHHL*; "44"

                  * 00111101 LLHHHHLH
                    11100001 HHHLLLLH*; "45"

                  * 00110000 LLHHLLLL
                    00101011 LLHLHLHH*; "46"

                  * 10100100 HLHLLHLL
                    10011001 HLLHHLLH*; "47"

                  * 01100000 LHHLLLLL
                    11110111 HHHHLHHH*; "48"

                  * 11000000 HHLLLLLL
                    01100011 LHHLLLHH*; "49"
					
                  * 11111111 HHHHHHHH
                    11111111 HHHHHHHH*; "50"

                  * 10111111 HLHHHHHH
                    01011111 LHLHHHHH*; "51"

                  * 11101000 HHHLHLLL
                    00111111 LLHHHHHH*; "52"

                  * 11101001 HHHLHLLH
                    01010100 LHLHLHLL*; "53"

                  * 11001010 HHLLHLHL
                    00111010 LLHHHLHL*; "54"

                  * 00111101 LLHHHHLH
                    00000100 LLLLLHLL*; "55"

                  * 11101000 HHHLHLLL
                    00001110 LLLLHHHL*; "56"

                  * 01000001 LHLLLLLH
                    10010000 HLLHLLLL*; "57"

                  * 00100010 LLHLLLHL
                    00101001 LLHLHLLH*; "58"

                  * 11101010 HHHLHLHL
                    11110011 HHHHLLHH*; "59"

                  * 01000110 LHLLLHHL
                    00100101 LLHLLHLH*; "60"

                  * 11111010 HHHHHLHL
                    10111001 HLHHHLLH*; "61"

                  * 00000100 LLLLLHLL
                    00001010 LLLLHLHL*; "62"

                  * 00001110 LLLLHHHL
                    11000101 HHLLLHLH*; "63"

                  * 00110111 LLHHLHHH
                    00000100 LLLLLHLL*; "64"

                  * 00111001 LLHHHLLH
                    10100000 HLHLLLLL*; "65"

                  * 00000001 LLLLLLLH
                    11000101 HHLLLHLH*; "66"

                  * 10010010 HLLHLLHL
                    01100110 LHHLLHHL*; "67"

                  * 00111101 LLHHHHLH
                    11100001 HHHLLLLH*; "68"

                  * 00110000 LLHHLLLL
                    00101011 LLHLHLHH*; "69"

                  * 10100100 HLHLLHLL
                    10011001 HLLHHLLH*; "70"

                  * 01100000 LHHLLLLL
                    11110111 HHHHLHHH*; "71"

                  * 11000000 HHLLLLLL
                    01100011 LHHLLLHH*; "72"
					 
                  * 11111111 HHHHHHHH
                    11111111 HHHHHHHH*; "73"

                  * 10111111 HLHHHHHH
                    01011111 LHLHHHHH*; "74"

                  * 11101000 HHHLHLLL
                    00111111 LLHHHHHH*; "75"

                  * 11101001 HHHLHLLH
                    01010100 LHLHLHLL*; "76"

                  * 11001010 HHLLHLHL
                    00111010 LLHHHLHL*; "77"

                  * 00111101 LLHHHHLH
                    00000100 LLLLLHLL*; "78"

                  * 11101000 HHHLHLLL
                    00001110 LLLLHHHL*; "79"

                  * 01000001 LHLLLLLH
                    10010000 HLLHLLLL*; "80"

                  * 00100010 LLHLLLHL
                    00101001 LLHLHLLH*; "81"

                  * 11101010 HHHLHLHL
                    11110011 HHHHLLHH*; "82"

                  * 01000110 LHLLLHHL
                    00100101 LLHLLHLH*; "83"

                  * 11111010 HHHHHLHL
                    10111001 HLHHHLLH*; "84"

                  * 00000100 LLLLLHLL
                    00001010 LLLLHLHL*; "85"

                  * 00001110 LLLLHHHL
                    11000101 HHLLLHLH*; "86"

                  * 00110111 LLHHLHHH
                    00000100 LLLLLHLL*; "87"

                  * 00111001 LLHHHLLH
                    10100000 HLHLLLLL*; "88"

                  * 00000001 LLLLLLLH
                    11000101 HHLLLHLH*; "89"

                  * 10010010 HLLHLLHL
                    01100110 LHHLLHHL*; "90"

                  * 00111101 LLHHHHLH
                    11100001 HHHLLLLH*; "91"

                  * 00110000 LLHHLLLL
                    00101011 LLHLHLHH*; "92"

                  * 10100100 HLHLLHLL
                    10011001 HLLHHLLH*; "93"

                  * 01100000 LHHLLLLL
                    11110111 HHHHLHHH*; "94"

                  * 11000000 HHLLLLLL
                    01100011 LHHLLLHH*; "95"
					
                  * 00000000 LLLLLLLL
                    00000000 LLLLLLLL*; "96"

                  * 11111111 HHHHHHHH
                    11111111 HHHHHHHH*; "97"

                  * 00000000 LLLLLLLL
                    00000000 LLLLLLLL*; "98"
$D96GX_API_sp
                  * 00000000 XXXXXXXX
                    00000000 XXXXXXXX*; "99"									  

	
}// 20 Frames with 5 cycles/frame

Domain D_8M {
    Type Logic;
    PinList = "D1_PatternPins";
    PinUsage "D1_PatternPins" = GX;
    AliasMap LTXC_DigMap;
    Default WaveformTable WFT0;
/*
                   .--------.
                   | PinsA  |
                   | PinsB  |
                   |--------|
                   |DDDDDDDD|      
                   |01234567|      
                   +--------+
				   |   X1   |
				   +--------+
*/
$D96GX_API_st
                  * 00000000
                    XXXXXXXX*; "0"

                  * 00000000
                    LLLLLLLL*; "1"

                  * 11111111
                    HHHHHHHH*; "2"

                  * 00000000
                    LLLLLLLL*; "3"

                  * 01111111
                    LHHHHHHH*; "4"

                  * 10111111
                    HLHHHHHH*; "5"

                  * 11101000
                    HHHLHLLL*; "6"

                  * 11101001
                    HHHLHLLH*; "7"
$LabelA
                  * 11001010
                    HHLLHLHL*; <RPT 161> "8"

                  * 00111101
                    LLHHHHLH*; "9"

                  * 11101000
                    HHHLHLLL*; "10"

                  * 01000001
                    LHLLLLLH*; "11"

                  * 00100010
                    LLHLLLHL*; "12"

                  * 11101010
                    HHHLHLHL*; "13"

                  * 01000110
                    LHLLLHHL*; "14"

                  * 11111010
                    HHHHHLHL*; "15"

                  * 00000100
                    LLLLLHLL*; "16"

                  * 00001110
                    LLLLHHHL*; "17"

                  * 00110111
                    LLHHLHHH*; "18"

                  * 00111001
                    LLHHHLLH*; "19"

                  * 00000001
                    LLLLLLLH*; "20"

                  * 10010010
                    HLLHLLHL*; "21"

                  * 00111101
                    LLHHHHLH*; "22"

                  * 00110000
                    LLHHLLLL*; "23"

                  * 10100100
                    HLHLLHLL*; "24"

                  * 01100000
                    LHHLLLLL*; "25"

                  * 11000000
                    HHLLLLLL*; "26"
					 
                  * 01111111
                    LHHHHHHH*; "27"

                  * 10111111
                    HLHHHHHH*; "28"

                  * 11101000
                    HHHLHLLL*; "29"

                  * 11101001
                    HHHLHLLH*; "30"

                  * 11001010
                    HHLLHLHL*; "31"

                  * 00111101
                    LLHHHHLH*; "32"

                  * 11101000
                    HHHLHLLL*; "33"

                  * 01000001
                    LHLLLLLH*; "34"

                  * 00100010
                    LLHLLLHL*; "35"

                  * 11101010
                    HHHLHLHL*; "36"

                  * 01000110
                    LHLLLHHL*; "37"

                  * 11111010
                    HHHHHLHL*; "38"

                  * 00000100
                    LLLLLHLL*; "39"

                  * 00001110
                    LLLLHHHL*; "40"

                  * 00110111
                    LLHHLHHH*; "41"

                  * 00111001
                    LLHHHLLH*; "42"

                  * 00000001
                    LLLLLLLH*; "43"

                  * 10010010
                    HLLHLLHL*; "44"

                  * 00111101
                    LLHHHHLH*; "45"

                  * 00110000
                    LLHHLLLL*; "46"

                  * 10100100
                    HLHLLHLL*; "47"

                  * 01100000
                    LHHLLLLL*; "48"

                  * 11000000
                    HHLLLLLL*; "49"

                  * 01111111
                    LHHHHHHH*; "50"

                  * 10111111
                    HLHHHHHH*; "51"

                  * 11101000
                    HHHLHLLL*; "52"

                  * 11101001
                    HHHLHLLH*; "53"

                  * 11001010
                    HHLLHLHL*; "54"

                  * 00111101
                    LLHHHHLH*; "55"

                  * 11101000
                    HHHLHLLL*; "56"

                  * 01000001
                    LHLLLLLH*; "57"

                  * 00100010
                    LLHLLLHL*; "58"

                  * 11101010
                    HHHLHLHL*; "59"

                  * 01000110
                    LHLLLHHL*; "60"

                  * 11111010
                    HHHHHLHL*; "61"

                  * 00000100
                    LLLLLHLL*; "62"

                  * 00001110
                    LLLLHHHL*; "63"

                  * 00110111
                    LLHHLHHH*; "64"

                  * 00111001
                    LLHHHLLH*; "65"

                  * 00000001
                    LLLLLLLH*; "66"

                  * 10010010
                    HLLHLLHL*; "67"

                  * 00111101
                    LLHHHHLH*; "68"

                  * 00110000
                    LLHHLLLL*; "69"

                  * 10100100
                    HLHLLHLL*; "70"

                  * 01100000
                    LHHLLLLL*; "71"

                  * 11000000
                    HHLLLLLL*; "72"
					 
                  * 01111111
                    LHHHHHHH*; "73"

                  * 10111111
                    HLHHHHHH*; "74"

                  * 11101000
                    HHHLHLLL*; "75"

                  * 11101001
                    HHHLHLLH*; "76"

                  * 11001010
                    HHLLHLHL*; "77"

                  * 00111101
                    LLHHHHLH*; "78"

                  * 11101000
                    HHHLHLLL*; "79"

                  * 01000001
                    LHLLLLLH*; "80"

                  * 00100010
                    LLHLLLHL*; "81"

                  * 11101010
                    HHHLHLHL*; "82"

                  * 01000110
                    LHLLLHHL*; "83"

                  * 11111010
                    HHHHHLHL*; "84"

                  * 00000100
                    LLLLLHLL*; "85"

                  * 00001110
                    LLLLHHHL*; "86"

                  * 00110111
                    LLHHLHHH*; "87"

                  * 00111001
                    LLHHHLLH*; "88"

                  * 00000001
                    LLLLLLLH*; "89"

                  * 10010010
                    HLLHLLHL*; "90"

                  * 00111101
                    LLHHHHLH*; "91"

                  * 00110000
                    LLHHLLLL*; "92"

                  * 10100100
                    HLHLLHLL*; "93"

                  * 01100000
                    LHHLLLLL*; "94"

                  * 11000000
                    HHLLLLLL*; "95"
					 
                  * 01111111
                    LHHHHHHH*; "96"

                  * 10111111
                    HLHHHHHH*; "97"

                  * 11101000
                    HHHLHLLL*; "98"

                  * 11101001
                    HHHLHLLH*; "99"

                  * 11001010
                    HHLLHLHL*; "100"

                  * 00111101
                    LLHHHHLH*; "101"

                  * 11101000
                    HHHLHLLL*; "102"

                  * 01000001
                    LHLLLLLH*; "103"

                  * 00100010
                    LLHLLLHL*; "104"

                  * 11101010
                    HHHLHLHL*; "105"

                  * 01000110
                    LHLLLHHL*; "106"

                  * 11111010
                    HHHHHLHL*; "107"

                  * 00000100
                    LLLLLHLL*; "108"

                  * 00001110
                    LLLLHHHL*; "109"

                  * 00110111
                    LLHHLHHH*; "110"

                  * 00111001
                    LLHHHLLH*; "111"

                  * 00000001
                    LLLLLLLH*; "112"

                  * 10010010
                    HLLHLLHL*; "113"

                  * 00111101
                    LLHHHHLH*; "114"

                  * 00110000
                    LLHHLLLL*; "115"

                  * 10100100
                    HLHLLHLL*; "116"

                  * 01100000
                    LHHLLLLL*; "117"

                  * 11000000
                    HHLLLLLL*; "118"
					 
                  * 01111111
                    LHHHHHHH*; "119"

                  * 10111111
                    HLHHHHHH*; "120"

                  * 11101000
                    HHHLHLLL*; "121"

                  * 11101001
                    HHHLHLLH*; "122"

                  * 11001010
                    HHLLHLHL*; "123"

                  * 00111101
                    LLHHHHLH*; "124"

                  * 11101000
                    HHHLHLLL*; "125"

                  * 01000001
                    LHLLLLLH*; "126"

                  * 00100010
                    LLHLLLHL*; "127"

                  * 11101010
                    HHHLHLHL*; "128"

                  * 01000110
                    LHLLLHHL*; "129"

                  * 11111010
                    HHHHHLHL*; "130"

                  * 00000100
                    LLLLLHLL*; "131"

                  * 00001110
                    LLLLHHHL*; "132"

                  * 00110111
                    LLHHLHHH*; "133"

                  * 00111001
                    LLHHHLLH*; "134"

                  * 00000001
                    LLLLLLLH*; "135"

                  * 10010010
                    HLLHLLHL*; "136"

                  * 00111101
                    LLHHHHLH*; "137"

                  * 00110000
                    LLHHLLLL*; "138"

                  * 10100100
                    HLHLLHLL*; "139"

                  * 01100000
                    LHHLLLLL*; "140"

                  * 11000000
                    HHLLLLLL*; "141"

                  * 01111111
                    LHHHHHHH*; "142"

                  * 10111111
                    HLHHHHHH*; "143"

                  * 11101000
                    HHHLHLLL*; "144"

                  * 11101001
                    HHHLHLLH*; "145"

                  * 11001010
                    HHLLHLHL*; "146"

                  * 00111101
                    LLHHHHLH*; "147"

                  * 11101000
                    HHHLHLLL*; "148"

                  * 01000001
                    LHLLLLLH*; "149"

                  * 00100010
                    LLHLLLHL*; "150"

                  * 11101010
                    HHHLHLHL*; "151"

                  * 01000110
                    LHLLLHHL*; "152"

                  * 11111010
                    HHHHHLHL*; "153"

                  * 00000100
                    LLLLLHLL*; "154"

                  * 00001110
                    LLLLHHHL*; "155"

                  * 00000000
                    LLLLLLLL*; "156"

                  * 11111111
                    HHHHHHHH*; "157"

                  * 00000000
                    LLLLLLLL*; "158"					 
$D96GX_API_sp
                  * 00000000
                    XXXXXXXX*; "159"

					
}//20 frames with 8 cycles/frame

Domain D_10M {
    Type Logic;
    PinList = "D2_PatternPins";
    PinUsage "D2_PatternPins" = GX;
    AliasMap LTXC_DigMap;
    Default WaveformTable WFT0;
/*
                   .--------.
                   | PinsA  |
                   | PinsB  |
                   |--------|
                   |DDDDDDDD|      
                   |01234567|      
                   +--------+
				   |   X1   |
				   +--------+
*/
$D96GX_API_st
                  * 00000000
                    XXXXXXXX*; "0"

                  * 00000000
                    LLLLLLLL*; "1"

                  * 11111111
                    HHHHHHHH*; "2"

                  * 00000000
                    LLLLLLLL*; "3"

                  * 01111111
                    LHHHHHHH*; "4"

                  * 10111111
                    HLHHHHHH*; "5"

                  * 11101000
                    HHHLHLLL*; "6"

                  * 11101001
                    HHHLHLLH*; "7"

                  * 11001010
                    HHLLHLHL*; "8"

                  * 00111101
                    LLHHHHLH*; "9"
$LabelA
                  * 11101000
                    HHHLHLLL*; <RPT 201> "10"

                  * 01000001
                    LHLLLLLH*; "11"

                  * 00100010
                    LLHLLLHL*; "12"

                  * 11101010
                    HHHLHLHL*; "13"

                  * 01000110
                    LHLLLHHL*; "14"

                  * 11111010
                    HHHHHLHL*; "15"

                  * 00000100
                    LLLLLHLL*; "16"

                  * 00001110
                    LLLLHHHL*; "17"

                  * 00110111
                    LLHHLHHH*; "18"

                  * 00111001
                    LLHHHLLH*; "19"

                  * 00000001
                    LLLLLLLH*; "20"

                  * 10010010
                    HLLHLLHL*; "21"

                  * 00111101
                    LLHHHHLH*; "22"

                  * 00110000
                    LLHHLLLL*; "23"

                  * 10100100
                    HLHLLHLL*; "24"

                  * 01100000
                    LHHLLLLL*; "25"

                  * 11000000
                    HHLLLLLL*; "26"
					 
                  * 01111111
                    LHHHHHHH*; "27"

                  * 10111111
                    HLHHHHHH*; "28"

                  * 11101000
                    HHHLHLLL*; "29"

                  * 11101001
                    HHHLHLLH*; "30"

                  * 11001010
                    HHLLHLHL*; "31"

                  * 00111101
                    LLHHHHLH*; "32"

                  * 11101000
                    HHHLHLLL*; "33"

                  * 01000001
                    LHLLLLLH*; "34"

                  * 00100010
                    LLHLLLHL*; "35"

                  * 11101010
                    HHHLHLHL*; "36"

                  * 01000110
                    LHLLLHHL*; "37"

                  * 11111010
                    HHHHHLHL*; "38"

                  * 00000100
                    LLLLLHLL*; "39"

                  * 00001110
                    LLLLHHHL*; "40"

                  * 00110111
                    LLHHLHHH*; "41"

                  * 00111001
                    LLHHHLLH*; "42"

                  * 00000001
                    LLLLLLLH*; "43"

                  * 10010010
                    HLLHLLHL*; "44"

                  * 00111101
                    LLHHHHLH*; "45"

                  * 00110000
                    LLHHLLLL*; "46"

                  * 10100100
                    HLHLLHLL*; "47"

                  * 01100000
                    LHHLLLLL*; "48"

                  * 11000000
                    HHLLLLLL*; "49"

                  * 01111111
                    LHHHHHHH*; "50"

                  * 10111111
                    HLHHHHHH*; "51"

                  * 11101000
                    HHHLHLLL*; "52"

                  * 11101001
                    HHHLHLLH*; "53"

                  * 11001010
                    HHLLHLHL*; "54"

                  * 00111101
                    LLHHHHLH*; "55"

                  * 11101000
                    HHHLHLLL*; "56"

                  * 01000001
                    LHLLLLLH*; "57"

                  * 00100010
                    LLHLLLHL*; "58"

                  * 11101010
                    HHHLHLHL*; "59"

                  * 01000110
                    LHLLLHHL*; "60"

                  * 11111010
                    HHHHHLHL*; "61"

                  * 00000100
                    LLLLLHLL*; "62"

                  * 00001110
                    LLLLHHHL*; "63"

                  * 00110111
                    LLHHLHHH*; "64"

                  * 00111001
                    LLHHHLLH*; "65"

                  * 00000001
                    LLLLLLLH*; "66"

                  * 10010010
                    HLLHLLHL*; "67"

                  * 00111101
                    LLHHHHLH*; "68"

                  * 00110000
                    LLHHLLLL*; "69"

                  * 10100100
                    HLHLLHLL*; "70"

                  * 01100000
                    LHHLLLLL*; "71"

                  * 11000000
                    HHLLLLLL*; "72"
					 
                  * 01111111
                    LHHHHHHH*; "73"

                  * 10111111
                    HLHHHHHH*; "74"

                  * 11101000
                    HHHLHLLL*; "75"

                  * 11101001
                    HHHLHLLH*; "76"

                  * 11001010
                    HHLLHLHL*; "77"

                  * 00111101
                    LLHHHHLH*; "78"

                  * 11101000
                    HHHLHLLL*; "79"

                  * 01000001
                    LHLLLLLH*; "80"

                  * 00100010
                    LLHLLLHL*; "81"

                  * 11101010
                    HHHLHLHL*; "82"

                  * 01000110
                    LHLLLHHL*; "83"

                  * 11111010
                    HHHHHLHL*; "84"

                  * 00000100
                    LLLLLHLL*; "85"

                  * 00001110
                    LLLLHHHL*; "86"

                  * 00110111
                    LLHHLHHH*; "87"

                  * 00111001
                    LLHHHLLH*; "88"

                  * 00000001
                    LLLLLLLH*; "89"

                  * 10010010
                    HLLHLLHL*; "90"

                  * 00111101
                    LLHHHHLH*; "91"

                  * 00110000
                    LLHHLLLL*; "92"

                  * 10100100
                    HLHLLHLL*; "93"

                  * 01100000
                    LHHLLLLL*; "94"

                  * 11000000
                    HHLLLLLL*; "95"
					 
                  * 01111111
                    LHHHHHHH*; "96"

                  * 10111111
                    HLHHHHHH*; "97"

                  * 11101000
                    HHHLHLLL*; "98"

                  * 11101001
                    HHHLHLLH*; "99"

                  * 11001010
                    HHLLHLHL*; "100"

                  * 00111101
                    LLHHHHLH*; "101"

                  * 11101000
                    HHHLHLLL*; "102"

                  * 01000001
                    LHLLLLLH*; "103"

                  * 00100010
                    LLHLLLHL*; "104"

                  * 11101010
                    HHHLHLHL*; "105"

                  * 01000110
                    LHLLLHHL*; "106"

                  * 11111010
                    HHHHHLHL*; "107"

                  * 00000100
                    LLLLLHLL*; "108"

                  * 00001110
                    LLLLHHHL*; "109"

                  * 00110111
                    LLHHLHHH*; "110"

                  * 00111001
                    LLHHHLLH*; "111"

                  * 00000001
                    LLLLLLLH*; "112"

                  * 10010010
                    HLLHLLHL*; "113"

                  * 00111101
                    LLHHHHLH*; "114"

                  * 00110000
                    LLHHLLLL*; "115"

                  * 10100100
                    HLHLLHLL*; "116"

                  * 01100000
                    LHHLLLLL*; "117"

                  * 11000000
                    HHLLLLLL*; "118"
					 
                  * 01111111
                    LHHHHHHH*; "119"

                  * 10111111
                    HLHHHHHH*; "120"

                  * 11101000
                    HHHLHLLL*; "121"

                  * 11101001
                    HHHLHLLH*; "122"

                  * 11001010
                    HHLLHLHL*; "123"

                  * 00111101
                    LLHHHHLH*; "124"

                  * 11101000
                    HHHLHLLL*; "125"

                  * 01000001
                    LHLLLLLH*; "126"

                  * 00100010
                    LLHLLLHL*; "127"

                  * 11101010
                    HHHLHLHL*; "128"

                  * 01000110
                    LHLLLHHL*; "129"

                  * 11111010
                    HHHHHLHL*; "130"

                  * 00000100
                    LLLLLHLL*; "131"

                  * 00001110
                    LLLLHHHL*; "132"

                  * 00110111
                    LLHHLHHH*; "133"

                  * 00111001
                    LLHHHLLH*; "134"

                  * 00000001
                    LLLLLLLH*; "135"

                  * 10010010
                    HLLHLLHL*; "136"

                  * 00111101
                    LLHHHHLH*; "137"

                  * 00110000
                    LLHHLLLL*; "138"

                  * 10100100
                    HLHLLHLL*; "139"

                  * 01100000
                    LHHLLLLL*; "140"

                  * 11000000
                    HHLLLLLL*; "141"

                  * 01111111
                    LHHHHHHH*; "142"

                  * 10111111
                    HLHHHHHH*; "143"

                  * 11101000
                    HHHLHLLL*; "144"

                  * 11101001
                    HHHLHLLH*; "145"

                  * 11001010
                    HHLLHLHL*; "146"

                  * 00111101
                    LLHHHHLH*; "147"

                  * 11101000
                    HHHLHLLL*; "148"

                  * 01000001
                    LHLLLLLH*; "149"

                  * 00100010
                    LLHLLLHL*; "150"

                  * 11101010
                    HHHLHLHL*; "151"

                  * 01000110
                    LHLLLHHL*; "152"

                  * 11111010
                    HHHHHLHL*; "153"

                  * 00000100
                    LLLLLHLL*; "154"

                  * 00001110
                    LLLLHHHL*; "155"
					
                  * 10100100
                    HLHLLHLL*; "156"

                  * 01100000
                    LHHLLLLL*; "157"

                  * 11000000
                    HHLLLLLL*; "158"
					 
                  * 01111111
                    LHHHHHHH*; "159"

                  * 10111111
                    HLHHHHHH*; "160"

                  * 11101000
                    HHHLHLLL*; "161"

                  * 11101001
                    HHHLHLLH*; "162"

                  * 11001010
                    HHLLHLHL*; "163"

                  * 00111101
                    LLHHHHLH*; "164"

                  * 11101000
                    HHHLHLLL*; "165"

                  * 01000001
                    LHLLLLLH*; "166"

                  * 00100010
                    LLHLLLHL*; "167"

                  * 11101010
                    HHHLHLHL*; "168"

                  * 01000110
                    LHLLLHHL*; "169"

                  * 11111010
                    HHHHHLHL*; "170"

                  * 00000100
                    LLLLLHLL*; "171"

                  * 00001110
                    LLLLHHHL*; "172"

                  * 00110111
                    LLHHLHHH*; "173"

                  * 00111001
                    LLHHHLLH*; "174"

                  * 00000001
                    LLLLLLLH*; "175"

                  * 10010010
                    HLLHLLHL*; "176"

                  * 00111101
                    LLHHHHLH*; "177"

                  * 00110000
                    LLHHLLLL*; "178"

                  * 10100100
                    HLHLLHLL*; "179"

                  * 01100000
                    LHHLLLLL*; "180"

                  * 11000000
                    HHLLLLLL*; "181"

                  * 01111111
                    LHHHHHHH*; "182"

                  * 10111111
                    HLHHHHHH*; "183"

                  * 11101000
                    HHHLHLLL*; "184"

                  * 11101001
                    HHHLHLLH*; "185"

                  * 11001010
                    HHLLHLHL*; "186"

                  * 00111101
                    LLHHHHLH*; "187"

                  * 11101000
                    HHHLHLLL*; "188"

                  * 01000001
                    LHLLLLLH*; "189"

                  * 00100010
                    LLHLLLHL*; "190"

                  * 11101010
                    HHHLHLHL*; "191"

                  * 01000110
                    LHLLLHHL*; "192"

                  * 11111010
                    HHHHHLHL*; "193"

                  * 00000100
                    LLLLLHLL*; "194"

                  * 00001110
                    LLLLHHHL*; "195"
					
                  * 00000000
                    LLLLLLLL*; "196"

                  * 11111111
                    HHHHHHHH*; "197"

                  * 00000000
                    LLLLLLLL*; "198"					 
$D96GX_API_sp
                  * 00000000
                    XXXXXXXX*; "199"										
					
}//20 frames with 10 cycles/frame
