
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : BannerChars.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 03/29/03 14:10:13
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.BannerChars.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHandler.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     03/29/03    First SCCS release of PrintBanner    ***/
/***        1.2     03/29/03    Fix array sizes for C++              ***/
/***                                                                 ***/
/***********************************************************************/




const char Letters [26][7][9] = {
                       { {"  AAA  \0"},
                         {" AA AA \0"},
                         {"AA   AA\0"},
                         {"AAAAAAA\0"},
                         {"AAAAAAA\0"},
                         {"AA   AA\0"},
                         {"AA   AA\0"} },

                       { {"BBBBBB \0"},
                         {"BB   BB\0"},
                         {"BB   BB\0"},
                         {"BBBBBB \0"},
                         {"BB   BB\0"},
                         {"BB   BB\0"},
                         {"BBBBBB \0"} },

                       { {" CCCCCC\0"},
                         {"CCCCCCC\0"},
                         {"CC     \0"},
                         {"CC     \0"},
                         {"CC     \0"},
                         {"CCCCCCC\0"},
                         {" CCCCCC\0"} },

                       { {"DDDDDD \0"},
                         {"DDDDDDD\0"},
                         {"DD   DD\0"},
                         {"DD   DD\0"},
                         {"DD   DD\0"},
                         {"DDDDDDD\0"},
                         {"DDDDDD \0"} },

                       { {"EEEEEEE\0"},
                         {"EEEEEEE\0"},
                         {"EE     \0"},
                         {"EEEEEEE\0"},
                         {"EE     \0"},
                         {"EEEEEEE\0"},
                         {"EEEEEEE\0"} },

                       { {"FFFFFFF\0"},
                         {"FFFFFFF\0"},
                         {"FF     \0"},
                         {"FFFFF  \0"},
                         {"FFFFF  \0"},
                         {"FF     \0"},
                         {"FF     \0"} },

                       { {" GGGGG \0"},
                         {"GGGGGGG\0"},
                         {"GG     \0"},
                         {"GG     \0"},
                         {"GG   GG\0"},
                         {"GGGGGGG\0"},
                         {" GGGGG \0"} },

                       { {"HH   HH\0"},
                         {"HH   HH\0"},
                         {"HH   HH\0"},
                         {"HHHHHHH\0"},
                         {"HH   HH\0"},
                         {"HH   HH\0"},
                         {"HH   HH\0"} },

                       { {"IIIIIII\0"},
                         {"  II   \0"},
                         {"  II   \0"},
                         {"  II   \0"},
                         {"  II   \0"},
                         {"  II   \0"},
                         {"IIIIIII\0"} },

                       { {"     JJ\0"},
                         {"     JJ\0"},
                         {"     JJ\0"},
                         {"     JJ\0"},
                         {"JJ   JJ\0"},
                         {"JJJJJJJ\0"},
                         {" JJJJJ \0"} },

                       { {"KK   KK\0"},
                         {"KK  KK \0"},
                         {"KKKKK  \0"},
                         {"KKK    \0"},
                         {"KKK    \0"},
                         {"KK KK  \0"},
                         {"KK  KKK\0"} },

                       { {"LL     \0"},
                         {"LL     \0"},
                         {"LL     \0"},
                         {"LL     \0"},
                         {"LL     \0"},
                         {"LLLLLLL\0"},
                         {"LLLLLLL\0"} },

                       { {"MM   MM\0"},
                         {"MMM MMM\0"},
                         {"MMMMMMM\0"},
                         {"MM   MM\0"},
                         {"MM   MM\0"},
                         {"MM   MM\0"},
                         {"MM   MM\0"} },

                       { {"NN   NN\0"},
                         {"NN   NN\0"},
                         {"NNN  NN\0"},
                         {"NN N NN\0"},
                         {"NN  NNN\0"},
                         {"NN   NN\0"},
                         {"NN   NN\0"} },

                       { {" OOOOO \0"},
                         {"OOOOOOO\0"},
                         {"OO   OO\0"},
                         {"OO   OO\0"},
                         {"OO   OO\0"},
                         {"OOOOOOO\0"},
                         {" OOOOO \0"} },

                       { {"PPPPPP \0"},
                         {"PPPPPPP\0"},
                         {"PP   PP\0"},
                         {"PPPPPP \0"},
                         {"PP     \0"},
                         {"PP     \0"},
                         {"PP     \0"} },

                       { {" QQQQQ \0"},
                         {"QQQQQQQ\0"},
                         {"QQ   QQ\0"},
                         {"QQ   QQ\0"},
                         {"QQ   QQ\0"},
                         {"QQQQQQQ\0"},
                         {"    QQ \0"} },

                       { {"RRRRRR \0"},
                         {"RRRRRRR\0"},
                         {"RR   RR\0"},
                         {"RRRRRR \0"},
                         {"RR  RR \0"},
                         {"RR   RR\0"},
                         {"RR   RR\0"} },

                       { {" SSSSS \0"},
                         {"SSSSSSS\0"},
                         {"SS     \0"},
                         {" SSSSS \0"},
                         {"     SS\0"},
                         {"SSSSSSS\0"},
                         {" SSSSS \0"} },

                       { {"TTTTTTT\0"},
                         {"TTTTTTT\0"},
                         {"  TT   \0"},
                         {"  TT   \0"},
                         {"  TT   \0"},
                         {"  TT   \0"},
                         {"  TT   \0"} },

                       { {"UU   UU\0"},
                         {"UU   UU\0"},
                         {"UU   UU\0"},
                         {"UU   UU\0"},
                         {"UU   UU\0"},
                         {"UUUUUUU\0"},
                         {" UUUUU \0"}},

                       { {"VV   VV\0"},
                         {"VV   VV\0"},
                         {" VV VV \0"},
                         {" VV VV \0"},
                         {"  VVV  \0"},
                         {"  VVV  \0"},
                         {"   V   \0"}},

                       { {"WW W WW\0"},
                         {"WW W WW\0"},
                         {"WW W WW\0"},
                         {" W W W \0"},
                         {" W W W \0"},
                         {"  WWW  \0"},
                         {"   W   \0"} },
                         
                       { {"XX   XX\0"},
                         {"XX   XX\0"},
                         {" XX XX \0"},
                         {"  XXX  \0"},
                         {" XX XX \0"},
                         {"XX   XX\0"},
                         {"XX   XX\0"} },

                       { {"YY   YY\0"},
                         {"YY   YY\0"},
                         {" YY YY \0"},
                         {"  YYY  \0"},
                         {"  YYY  \0"},
                         {"  YYY  \0"},
                         {"  YYY  \0"} },
             
                       { {"ZZZZZZZ\0"},
                         {"ZZZZZZZ\0"},
                         {"     ZZ\0"},
                         {"  ZZZ  \0"},
                         {"ZZ     \0"},
                         {"ZZZZZZZ\0"},
                         {"ZZZZZZZ\0"}  } };
