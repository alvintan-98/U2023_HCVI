Unison:U0.2:S4.3;

MTDPattern MTD_D96MP_3 {
    DomainGroup D96MP_Grp {
        PeriodRatio = 1;
        Domain D_66M {
            DomainRatio = 1;
        }
        Domain D_533M {
            DomainRatio = 1;
        }
    }
}

Domain D_66M {

    Type Logic;
    PinList      = "D0_PatternPins";
    PinUsage       "D0_PatternPins" = D96;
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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"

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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"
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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"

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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"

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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"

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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"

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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"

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
					 
                  * 00000000
                    LLLLLLLL*; "96"

                  * 11111111
                    HHHHHHHH*; "97"

                  * 00000000
                    LLLLLLLL*; "98"					 

                  * 00000000
                    XXXXXXXX*; "99"
}// 800 cycles : 800 frames

Domain D_533M {

    Type Logic;
    PinList      = "D1_PatternPins";
    DataRatio 8  = "D1_PatternPins";
    PinUsage       "D1_PatternPins" = MP;

    Bus Bus_D1_PortA  { Pins = "D1_PinsA"; }
    Bus Bus_D1_PortB  { Pins = "D1_PinsB"; }

    AliasMap LTXC_MPMap;
    Default WaveformTable WFT0;

/*
                   .-----------------------------------------------------------------------.
                   |                                        PORT 0 B                       |
                   |                                        PORT 1 B                       |
                   |-----------------------------------------------------------------------+
                   |D        D        D        D        D        D        D        D       |
                   |0        1        2        3        4        5        6        7       |
                   |-----------------------------------------------------------------------|
                   |X8       X8       X8       X8       X8       X8       X8       X8      |        
                   +-----------------------------------------------------------------------+				   
*/

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX *; "0"

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                    LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL *; "1"

                  * 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                    HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH *; "2"

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                    LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL *; "3"

                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "4"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "5"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "6"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "7"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "8"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "9"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "10"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "11"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "12"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "13"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "14"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "15"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "16"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "17"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "18"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "19"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "20"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "21"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "22"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "23"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "24"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "25"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "26"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "27"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "28"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "29"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "30"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "31"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "32"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "33"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "34"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "35"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "36"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "37"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "38"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "39"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "40"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "41"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "42"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "43"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "44"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "45"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "46"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "47"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "48"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "49"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "50"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "51"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "52"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "53"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "54"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "55"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "56"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "57"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "58"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "59"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "60"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "61"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "62"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "63"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "64"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "65"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "66"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "67"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "68"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "69"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "70"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "71"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "72"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "73"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "74"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "75"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "76"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "77"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "78"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "79"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "80"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "81"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "82"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "83"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "84"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "85"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "86"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "87"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "88"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "89"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "90"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "91"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "92"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "93"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "94"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "95"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "96"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "97"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "98"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "99"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "100"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "101"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "102"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "103"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "104"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "105"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "106"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "107"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "108"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "109"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "110"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "111"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "112"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "113"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "114"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "115"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "116"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "117"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "118"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "119"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "120"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "121"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "122"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "123"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "124"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "125"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "126"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "127"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "128"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "129"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "130"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "131"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "132"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "133"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "134"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "135"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "136"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "137"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "138"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "139"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "140"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "141"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "142"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "143"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "144"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "145"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "146"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "147"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "148"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "149"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "150"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "151"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "152"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "153"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "154"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "155"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "156"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "157"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "158"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "159"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "160"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "161"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "162"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "163"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "164"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "165"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "166"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "167"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "168"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "169"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "170"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "171"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "172"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "173"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "174"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "175"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "176"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "177"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "178"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "179"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "180"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "181"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "182"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "183"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "184"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "185"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "186"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "187"
					
                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "188"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "189"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "190"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "191"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "192"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "193"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "194"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "195"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "4"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "5"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "6"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "7"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "8"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "9"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "10"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "11"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "12"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "13"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "14"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "15"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "16"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "17"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "18"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "19"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "20"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "21"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "22"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "23"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "24"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "25"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "26"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "27"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "28"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "29"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "30"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "31"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "32"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "33"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "34"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "35"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "36"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "37"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "38"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "39"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "40"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "41"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "42"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "43"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "44"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "45"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "46"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "47"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "48"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "49"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "50"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "51"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "52"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "53"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "54"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "55"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "56"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "57"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "58"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "59"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "60"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "61"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "62"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "63"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "64"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "65"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "66"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "67"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "68"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "69"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "70"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "71"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "72"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "73"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "74"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "75"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "76"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "77"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "78"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "79"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "80"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "81"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "82"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "83"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "84"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "85"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "86"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "87"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "88"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "89"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "90"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "91"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "92"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "93"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "94"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "95"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "96"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "97"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "98"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "99"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "100"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "101"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "102"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "103"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "104"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "105"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "106"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "107"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "108"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "109"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "110"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "111"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "112"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "113"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "114"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "115"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "116"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "117"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "118"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "119"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "120"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "121"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "122"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "123"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "124"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "125"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "126"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "127"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "128"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "129"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "130"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "131"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "132"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "133"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "134"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "135"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "136"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "137"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "138"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "139"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "140"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "141"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "142"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "143"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "144"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "145"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "146"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "147"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "148"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "149"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "150"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "151"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "152"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "153"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "154"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "155"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "156"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "157"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "158"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "159"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "160"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "161"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "162"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "163"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "164"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "165"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "166"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "167"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "168"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "169"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "170"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "171"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "172"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "173"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "174"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "175"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "176"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "177"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "178"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "179"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "180"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "181"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "182"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "183"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "184"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "185"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "186"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "187"
					
                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "188"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "189"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "190"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "191"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "192"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "193"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "194"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "195"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "4"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "5"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "6"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "7"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "8"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "9"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "10"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "11"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "12"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "13"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "14"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "15"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "16"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "17"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "18"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "19"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "20"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "21"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "22"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "23"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "24"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "25"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "26"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "27"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "28"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "29"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "30"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "31"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "32"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "33"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "34"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "35"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "36"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "37"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "38"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "39"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "40"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "41"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "42"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "43"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "44"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "45"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "46"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "47"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "48"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "49"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "50"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "51"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "52"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "53"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "54"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "55"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "56"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "57"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "58"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "59"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "60"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "61"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "62"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "63"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "64"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "65"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "66"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "67"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "68"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "69"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "70"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "71"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "72"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "73"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "74"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "75"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "76"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "77"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "78"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "79"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "80"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "81"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "82"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "83"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "84"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "85"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "86"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "87"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "88"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "89"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "90"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "91"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "92"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "93"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "94"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "95"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "96"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "97"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "98"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "99"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "100"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "101"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "102"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "103"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "104"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "105"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "106"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "107"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "108"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "109"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "110"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "111"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "112"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "113"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "114"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "115"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "116"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "117"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "118"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "119"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "120"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "121"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "122"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "123"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "124"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "125"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "126"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "127"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "128"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "129"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "130"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "131"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "132"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "133"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "134"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "135"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "136"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "137"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "138"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "139"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "140"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "141"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "142"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "143"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "144"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "145"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "146"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "147"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "148"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "149"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "150"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "151"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "152"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "153"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "154"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "155"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "156"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "157"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "158"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "159"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "160"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "161"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "162"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "163"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "164"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "165"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "166"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "167"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "168"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "169"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "170"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "171"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "172"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "173"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "174"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "175"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "176"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "177"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "178"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "179"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "180"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "181"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "182"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "183"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "184"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "185"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "186"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "187"
					
                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "188"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "189"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "190"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "191"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "192"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "193"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "194"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "195"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "4"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "5"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "6"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "7"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "8"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "9"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "10"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "11"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "12"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "13"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "14"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "15"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "16"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "17"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "18"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "19"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "20"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "21"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "22"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "23"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "24"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "25"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "26"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "27"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "28"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "29"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "30"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "31"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "32"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "33"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "34"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "35"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "36"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "37"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "38"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "39"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "40"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "41"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "42"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "43"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "44"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "45"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "46"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "47"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "48"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "49"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "50"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "51"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "52"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "53"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "54"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "55"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "56"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "57"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "58"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "59"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "60"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "61"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "62"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "63"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "64"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "65"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "66"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "67"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "68"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "69"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "70"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "71"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "72"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "73"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "74"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "75"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "76"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "77"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "78"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "79"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "80"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "81"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "82"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "83"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "84"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "85"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "86"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "87"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "88"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "89"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "90"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "91"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "92"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "93"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "94"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "95"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "96"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "97"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "98"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "99"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "100"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "101"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "102"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "103"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "104"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "105"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "106"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "107"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "108"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "109"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "110"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "111"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "112"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "113"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "114"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "115"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "116"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "117"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "118"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "119"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "120"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "121"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "122"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "123"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "124"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "125"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "126"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "127"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "128"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "129"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "130"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "131"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "132"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "133"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "134"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "135"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "136"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "137"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "138"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "139"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "140"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "141"
					
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "142"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "143"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "144"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "145"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "146"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "147"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "148"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "149"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "150"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "151"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "152"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "153"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "154"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "155"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "156"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "157"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "158"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "159"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "160"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "161"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "162"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "163"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "164"
					 
                  * 11111111 11111111 11111110 11111101 11111011 11110111 11101111 11011111 
                    HHHHHHHH HHHHHHHH HHHHHHHL HHHHHHLH HHHHHLHH HHHHLHHH HHHLHHHH HHLHHHHH *; "165"

                  * 10111111 01011111 11101111 11110111 11111011 11111101 11111110 11111111 
                    HLHHHHHH LHLHHHHH HHHLHHHH HHHHLHHH HHHHHLHH HHHHHHLH HHHHHHHL HHHHHHHH *; "166"

                  * 11101000 00111111 00010111 00100110 01001101 00101011 00000101 10011011 
                    HHHLHLLL LLHHHHHH LLLHLHHH LLHLLHHL LHLLHHLH LLHLHLHH LLLLLHLH HLLHHLHH *; "167"

                  * 11101001 01010100 00000101 10110110 01101010 00010000 00001111 10110000 
                    HHHLHLLH LHLHLHLL LLLLLHLH HLHHLHHL LHHLHLHL LLLHLLLL LLLLHHHH HLHHLLLL *; "168"

                  * 11001010 00111010 10010011 01001010 00111010 10111000 11111100 00001101 
                    HHLLHLHL LLHHHLHL HLLHLLHH LHLLHLHL LLHHHLHL HLHHHLLL HHHHHHLL LLLLHHLH *; "169"

                  * 00111101 00000100 10110011 00111000 10101010 00111100 00010110 01011000 
                    LLHHHHLH LLLLLHLL HLHHLLHH LLHHHLLL HLHLHLHL LLHHHHLL LLLHLHHL LHLHHLLL *; "170"

                  * 11101000 00001110 00011011 10101010 10000100 11001000 01011000 01010000 
                    HHHLHLLL LLLLHHHL LLLHHLHH HLHLHLHL HLLLLHLL HHLLHLLL LHLHHLLL LHLHLLLL *; "171"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "172"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "173"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "174"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "175"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "176"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "177"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "178"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "179"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "180"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "181"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "182"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "183"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "184"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "185"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "186"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "187"
					
                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "188"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "189"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "190"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "191"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "192"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "193"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "194"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "195"

                  * 01000001 10010000 00000000 10011111 00110000 11011010 01010110 00111011 
                    LHLLLLLH HLLHLLLL LLLLLLLL HLLHHHHH LLHHLLLL HHLHHLHL LHLHLHHL LLHHHLHH *; "172"

                  * 00100010 00101001 11101101 00110101 11010110 00010111 01101111 01110110 
                    LLHLLLHL LLHLHLLH HHHLHHLH LLHHLHLH HHLHLHHL LLLHLHHH LHHLHHHH LHHHLHHL *; "173"

                  * 11101010 11110011 00101010 10001011 00110111 11100000 01000000 00110111 
                    HHHLHLHL HHHHLLHH LLHLHLHL HLLLHLHH LLHHLHHH HHHLLLLL LHLLLLLL LLHHLHHH *; "174"

                  * 01000110 00100101 01101001 01011011 00110011 10010101 01001011 01110001 
                    LHLLLHHL LLHLLHLH LHHLHLLH LHLHHLHH LLHHLLHH HLLHLHLH LHLLHLHH LHHHLLLH *; "175"

                  * 11111010 10111001 01110011 11111000 00001110 00100011 10000000 10011010 
                    HHHHHLHL HLHHHLLH LHHHLLHH HHHHHLLL LLLLHHHL LLHLLLHH HLLLLLLL HLLHHLHL *; "176"

                  * 00000100 00001010 00010001 00100000 01000000 10000000 00000000 00000000 
                    LLLLLHLL LLLLHLHL LLLHLLLH LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL *; "177"

                  * 00001110 11000101 01100001 11001011 00001010 00111001 10101010 10111111 
                    LLLLHHHL HHLLLHLH LHHLLLLH HHLLHLHH LLLLHLHL LLHHHLLH HLHLHLHL HLHHHHHH *; "178"

                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "179"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "180"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "181"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "182"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "183"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "184"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "185"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "186"

                  * 11000000 01100011 10010011 11010001 11001100 11000100 00001101 01111001 
                    HHLLLLLL LHHLLLHH HLLHLLHH HHLHLLLH HHLLHHLL HHLLLHLL LLLLHHLH LHHHHLLH *; "187"
					
                  * 00110111 00000100 00010001 00100001 11011011 01101100 11101101 11101011 
                    LLHHLHHH LLLLLHLL LLLHLLLH LLHLLLLH HHLHHLHH LHHLHHLL HHHLHHLH HHHLHLHH *; "188"

                  * 00111001 10100000 11111000 00101000 01001100 01011000 01100111 00110101 
                    LLHHHLLH HLHLLLLL HHHHHLLL LLHLHLLL LHLLHHLL LHLHHLLL LHHLLHHH LLHHLHLH *; "189"

                  * 00000001 11000101 00100100 01101111 11000000 00101110 00010101 10111110 
                    LLLLLLLH HHLLLHLH LLHLLHLL LHHLHHHH HHLLLLLL LLHLHHHL LLLHLHLH HLHHHHHL *; "190"

                  * 10010010 01100110 00101011 10111011 00111110 01111011 10101101 11101011 
                    HLLHLLHL LHHLLHHL LLHLHLHH HLHHHLHH LLHHHHHL LHHHHLHH HLHLHHLH HHHLHLHH *; "191"

                  * 00111101 11100001 10101010 10000110 00011010 01000111 00001101 10000011 
                    LLHHHHLH HHHLLLLH HLHLHLHL HLLLLHHL LLLHHLHL LHLLLHHH LLLLHHLH HLLLLLHH *; "192"

                  * 00110000 00101011 00110001 01011010 01000101 01100100 00010000 10111010 
                    LLHHLLLL LLHLHLHH LLHHLLLH LHLHHLHL LHLLLHLH LHHLLHLL LLLHLLLL HLHHHLHL *; "193"

                  * 10100100 10011001 10010100 10001001 00100011 10011001 10100100 10000110 
                    HLHLLHLL HLLHHLLH HLLHLHLL HLLLHLLH LLHLLLHH HLLHHLLH HLHLLHLL HLLLLHHL *; "194"

                  * 01100000 11110111 10101001 11010000 10101101 00011000 01001111 00101001 
                    LHHLLLLL HHHHLHHH HLHLHLLH HHLHLLLL HLHLHHLH LLLHHLLL LHLLHHHH LLHLHLLH *; "195"
					
                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                    LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL *; "196"

                  * 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                    HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH *; "197"

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                    LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL *; "198" 					

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX *; "799"
					
					
}// 800 cycles : 100 frames
