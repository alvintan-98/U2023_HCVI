/* init_eeprom.c - tool to initialize Hi.T board eeproms 
 *
 *          Copyright 1986 - 1989, LTX Corporation.
 *
 *
 *  Revision History:
 * 
 *  04-24-01    dlr     Added support for Fusion VX4 TH 
 *  16-04-01    tyf     Modified to do the pseudo crates. Driver to prg ID eeproms i.e. 
 *                      PMPS's on the PPS/CPS. As the PPS is the only TM driver that
 *                      programs ID eeproms, we use a specific PPS AP opcode. If 
 *                      any other TM, in the future, uses this method, then the code
 *                      should be changed to make use of a global AP opcode to prevent
 *                      continual re-visits.
 *  27-04-94    sherryl Modified to use "send_cmd" instead of "sc" and not to output "gc"
 *                          so it will work with cex at 5.0.
 *  09-04-92    SKIP    Modified usage of the toupper() function to read
 *                      (islower(char) ? toupper(char) : char because the BSD4.3
 *                      version of toupper produces an incorrect ASCII value if the
 *                      character is already upper case. Using the ternary operator
 *                      to check if the character is lower case corrects the problem.
 *                      For SPR# 2993.
 *  11-11-91    HCM     ANSI conversion
 *  11-01-90    FLB     Added code to allow up to 15 clocks for a test head crate
 *                          since that is how many there are in an HPC head.
 *  11-27-89    FLB     Added code 'gets (dummy)' after all uses of scanf in order
 *                          to clear any unused trailing data (including '\n') to
 *                          eliminate infinite loops caused by alpha data where numeric
 *                          data is expected.
 *                      Added initialization of all variables used to hole eeprom data
 *                          so that invalid alpha data does not cause accidental legal
 *                          answers (0) to be assumed.
 *  11-20-89    FLB     Added code to ensure that the correct number and type of
 *                          characters are entered.
 *                      Added definitions to make error detection code more self-
 *                          documenting and to allow their placement into include
 *                          files, for use elsewhere, at a later date.
 *  07-07-89    FLB     Altered code to support new assumptions for muxed_head.
 *  02-01-89    Dick    - added "include/ltx_std.h"
 */

#include <stdio.h> 
#include <string.h>
#include <ctype.h>
#include "include/head_util.h"
#include "include/cctm_conv.h"    
#include "include/id_eeproms.h"
#include <byteswap.h>

#define MAX_SLOT_NUM        65535

/************************************************************************************
 *  The following definitions should be in an include file and shared by other code
 *  in the system where the macros are needed.
 ************************************************************************************/

#define EE_MAX_ID           0xffff
#define EE_MAX_VAR          99
                                        /* Serial number stuff */
#define EE_SNUM_PFX_MASK    0xff
#define EE_SNUM_PFX_SHIFT   24
#define EE_SNUM_MASK        0xffffff
#define EE_MAX_SNUM_VAL     EE_SNUM_MASK

#define EE_ENCODED_SNUM(pfx,snum_val)   ( (((pfx) & EE_SNUM_PFX_MASK) << EE_SNUM_PFX_SHIFT)\
                                            + ((snum_val) & EE_SNUM_MASK)\
                                        )
#define EE_SNUM_PFX(esnum)          ( ((esnum) >> EE_SNUM_PFX_SHIFT) & EE_SNUM_PFX_MASK )
#define EE_SNUM_VAL(esnum)          ( (esnum) & EE_SNUM_MASK )

                                        /* Date encoding stuff */
#define EE_DAY_MASK         0x1f
#define EE_MONTH_MASK       0xf
#define EE_MONTH_SHIFT      5
#define EE_YEAR_MASK        0x7f
#define EE_YEAR_SHIFT       9
#define EE_BASE_YEAR        1980
#define EE_MAX_YEAR         (EE_BASE_YEAR + EE_YEAR_MASK)

#define EE_ENCODED_DATE(yr,m,day)   ( ((((yr) & EE_YEAR_MASK) - EE_BASE_YEAR) << EE_YEAR_SHIFT)\
                                        + (((m) & EE_MONTH_MASK) << EE_MONTH_SHIFT)\
                                        + ((day) & EE_DAY_MASK)\
                                    )
#define EE_DECODE_DATE(dt,yr,m,day) {\
                                        day = (dt) & EE_DAY_MASK ;\
                                        m   = ((dt) >> EE_MONTH_SHIFT) & EE_MONTH_MASK ;\
                                        yr  = (((dt) >> EE_YEAR_SHIFT) & EE_YEAR_MASK) + EE_BASE_YEAR ;\
                                    }

/************************************************************************************/

BOOL tc_init_close_command ( FILE *f_ptr, INT offset_value, COUNT cmd_count_value );

/************************************************************************************/

typedef union  /* fixed endian issue */
    {
    BYTE b[2] ;
    WORD w ;
    }  WORD_TYPE ;

typedef union  /* fixed endian issue */
    {
    BYTE  b[4] ;
    LWORD l ;
    }  LWORD_TYPE ;

#define CMD_FILE_LEN 80
#define ANSWER_LEN 10
#define DUMMY_LEN 30
#define REV_LEN 30

/*-h-  INT main ( INT )
 *
 */
//INT main ( INT )
int main()
{
    BOOL            again ;
    BOOL            need_input ;
    BOOL            pseudo_cr ;
    BOOL            tc_init_header ;
    FILE           *fv ;
    INT             offset ;
    INT             tc_ct, eeprom_wr_ct ;
    TEXT            cmd_file[80], rev[10], answer[10], dummy[30], rev_ser[10] ;
    INT             id, slot_num, cr, en, clk, data, var, store_ct, snum_val ;
    INT             month, day, year ;
    BYTE            chk_sum, snum_pfx ;
    LWORD_TYPE      snum ;
    WORD_TYPE       data_w, eeprom, mdate ;
    TEXT            hdstr[20], dstr[20] ;
    INT             ans_len ;

    INT             max_en = 0;
    INT             max_clk = 0;


   /* Print intro line and get the command file name and open the file.
    */

    printf ("Refer to the /ltx/service/eeprom_list file for slot/module info.\n\n");
    printf ( "Fusion eeprom intialization program:\n" ) ;
    printf ( "   Command file name to create {<filename>} >> " ) ;
    fgets   ( cmd_file, CMD_FILE_LEN, stdin ) ;

    /* Remove carriage return from fgets*/
    cmd_file[strlen(cmd_file)-1]='\0';

    if ( !( fv = fopen ( cmd_file, "w+" )))
        {
        printf ( "   >> Cannot open file: `%s` \n", cmd_file ) ;
        return 1;
        }
    printf ( "   >> File `%s` opened. \n", cmd_file ) ;

   /* For each eeprom to initialize...
    */
    tc_init_header = NO ;
    eeprom_wr_ct   = 0 ;
    offset         = 0 ;
    tc_ct          = 0 ;
    
    for ( again = YES ; again ; )
        {
        /* Initialize all with illegal answers to ensure that something valid is 
         * gotten in answer to each question rather than using the existing value.
         */
        pseudo_cr      = NO ;
        slot_num       = -1 ;
        cr             = MAX_CRATE_NUM + 1 ;
        en             = -1 ;
        clk            = -1 ;
        data           = -1 ;
        id             = -1 ;
        var            = -1 ;
        store_ct       = -1 ;
        snum_val       = -1 ;
        month          = -1 ;
        day            = -1 ;
        year           = -1 ;
        snum_pfx       = '\0' ;
        snum.l         = (LWORD) (~0) ;         /* snum.l   = -1 ;  (LWORD = unsigned long) */

        printf ( "\n" ) ;
                
        /********************/
        /* Get crate number */
        /********************/

        need_input = YES ;
        while (need_input)
            {
            printf ( "   Crate number {0=TC, -n=TH(n)} >> " ) ;
            scanf  ( "%d", &cr ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
        
            if ( cr < 0 )
                {
                if ( Is_Valid_Head (-cr) )
                    {
                    sprintf ( hdstr, "(head %d)", (-cr) ) ;
                    cr         =  TH_CC_HEAD_1;
                    max_en     = 7 ;    /* enable lines are 0..7 in test heads (VX4) */
                    max_clk    = 29 ;   /* clock lines are 0..29 in test heads (VX5_EPC) */
                    need_input = NO ;
                    }
                else
                    {
                    printf ("\nERROR: %d is not a legal head number.\n", (-cr) ) ;
                    printf (  "       Head can only be 1!\n");
                    }
                }
            else
                {
                if ( Is_Legal_Crate (cr) )
                    {
                    hdstr[0]   = '\0' ;
                    max_en     = 7 ;    /* enable lines are 0..7 in normal crates */
                    max_clk    = 7 ;    /* clock  lines are 0..7 in normal crates */
                    need_input = NO ;
                    }
                else if ( Is_Pseudo_Crate (cr) )
                    {
                    pseudo_cr  = YES;
                    need_input = YES ;
                    while (need_input)
                        {
                        printf ( "   Slot number >> " ) ;
                        scanf  ( "%d", &slot_num ) ;
                        fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */

                        if (( slot_num > 0 ) && ( slot_num < MAX_SLOT_NUM ))
                            {
                            need_input = NO;
                            }
                        else
                            {
                            printf ("\nERROR: %d is not a legal slot number.\n", slot_num ) ;
                            printf (  "       Legal slots are 1 through %d.\n", MAX_SLOT_NUM ) ;
                            }
                        }
                    }
                else
                    {
                    printf ("\nERROR: %d is not a legal crate number.\n", cr ) ;
                    printf (  "       Legal crates are 0 through %d.\n", TH_CC_BASE ) ;
                    }
                }
            }

        if ( pseudo_cr == NO )
            {
            /**************************/
            /* Get eeprom enable line */
            /**************************/
            need_input = YES ;
            while (need_input)
                {
                printf ( "   Eeprom enable line number {0-%d} >> ",max_en ) ;
                scanf  ( "%d", &en ) ;
                fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
                
                if ( (en < 0) || (en > max_en) )
                    {
                    printf ("\nERROR: %d is not a legal enable line number.\n", en ) ;
                    printf (  "       Legal lines are 0 through %d%s.\n", 
                                    max_en, (Is_TH_Crate (cr) ? " for test heads" : "")
                            ) ;
                    }
                else
                    {
                    need_input = NO ;
                    }
                }
                
            /*************************/
            /* Get eeprom clock line */
            /*************************/
    
            need_input = YES ;
            while (need_input)
                {
                printf ( "   Eeprom clock line number {0-%d}>> ",max_clk ) ;
                scanf  ( "%d", &clk ) ;
                fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
                
                if ( (clk < 0) || (clk > max_clk) )
                    {
                    printf ("\nERROR: %d is not a legal clock line number.\n", clk ) ;
                    printf (  "       Legal lines are 0 through %d%s.\n",
                                    max_clk, (Is_TH_Crate (cr) ? " for test heads" : "")
                            ) ;
                    }
                else
                    {
                    need_input = NO ;
                    }
                }
    
            if ( Is_TH_Crate (cr) )
                {
                /************************/
                /* Get eeprom data line */
                /************************/
                need_input = YES ;
                while (need_input)
                    {
                    printf ( "   Eeprom data line number {0-3} >> " ) ;
                    scanf  ( "%d", &data ) ;
                    fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
                    
                    if ( (data < 0) || (data > 3) )
                        {
                        printf ("\nERROR: %d is not a legal data line number.\n", data ) ;
                        printf (  "       Legal lines are 0 through 3 for test heads.\n" ) ;
                        }
                    else
                        {
                        need_input = NO ;
                        }
                    }
                sprintf ( dstr, ", data%d", data ) ;

                /*  TH clk, ena + data bits */
                /*    e   cc cccc eedd  */
                /*    n   ll llll nnaa  */
                /*    a   kk kkkk aatt  */
                /*                  aa  */

                /* xxx1 xx11 1111 1111 */

                eeprom.w = ((WORD)clk << 4) + (((WORD)en  & 0x03) << 2) + (((WORD)en  & 0x04) << 10) + ((WORD)data & 0x03) ;
                }
            else
                {
                dstr[0]  = '\0' ;
                eeprom.w = (1 << (en + 8)) + (1 << clk) ;
                }
            }
                
        /************************************/
        /* Get the board's id (part number) */
        /************************************/
        need_input = YES ;
        while (need_input)
            {
            printf ( "   ID (part number) {0-%d} >> ",EE_MAX_ID ) ;
            scanf  ( "%d", &id ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
            
            if ( (id < 0) || (id > EE_MAX_ID) )
                {
                printf ("\nERROR: %d is not a legal ID.\n", id ) ;
                printf (  "       Legal IDs are 0 through %d.\n", EE_MAX_ID ) ;
                }
            else
                {
                need_input = NO ;
                }
            }
                
        /*****************************/
        /* Get the board's variation */
        /*****************************/
        need_input = YES ;
        while (need_input)
            {
            printf ( "   Variation number {0-%d} >> ",EE_MAX_VAR ) ;
            scanf  ( "%d", &var ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
            
            if ( (var < 0) || (var > EE_MAX_VAR) )
                {
                printf ("\nERROR: %d is not a legal board variation.\n", var ) ;
                printf (  "       Legal IDs are 00 through %d.\n", EE_MAX_VAR ) ;
                }
            else
                {
                need_input = NO ;
                }
            }
                
        /* Get the board's rev level */
        need_input = YES ;
        while (need_input)
            {
            printf ( "   Revision level >> {(AA-ZZ)or(0-99)} " ) ;
	    scanf  ( "%9s", rev ) ;           
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */

            ans_len = strlen(rev) ;
	
            if ( (ans_len < 1) || (ans_len > 2) )
                {
                printf ("\nERROR: '%s' is not a legal revision level.\n", rev ) ;
                printf (  "       Two characters are expected.\n" ) ;
                }
            else if (ans_len == 2)
                {
                if (isdigit(rev[0]) && isdigit(rev[1])) 
                    {
                    need_input = NO ;
                    }
                else if (isalpha(rev[0]) && isalpha(rev[1]))
                    {
                    rev[0] = (islower(rev[0])) ? toupper(rev[0]) : rev[0];
                    rev[1] = (islower(rev[1])) ? toupper(rev[1]) : rev[1];
                    need_input = NO ;
                    }
                else
                    {
                    printf ("\nERROR: '%s' is not a legal revision level.\n", rev ) ;
                    printf (  "       Must be either both alpha or both numeric.\n" ) ;
                    }
                }
            else /* ans_len == 1 */
                {
                if (isdigit(rev[0]))
                    {               /* prefix it with a zero */
                    rev[2]     = '\0' ;
                    rev[1]     = rev[0] ;
                    rev[0]     = '0' ;
                    need_input = NO ;
                    }
                else
                    {
                    printf ("\nERROR: '%s' is not a legal revision level.\n", rev ) ;
                    printf (  "       One character only legal if numeric; use two otherwise.\n" ) ;
                    }
                }
            }
                
        /*********************************/
        /* Get the board's serial number */
        /*********************************/
           
        /*** Letter prefix first ***/

        need_input = YES ;
        while (need_input)
            {
            printf ( "   Letter preceding serial number {(A-Z) or (RETURN)} >> " ) ;

            fgets   (rev_ser, REV_LEN, stdin) ;
  
            ans_len = strlen (rev_ser) ; /* fgets returns CR as a char */
	    
            if (ans_len == 1)
                {
                snum_pfx   = ' ' ;  /* default for none is space */
                need_input = NO ;
                }
            else if ( (ans_len == 2) && (isalpha(rev_ser[0])) )
                {
                snum_pfx   = (islower(rev_ser[0])) ? toupper(rev_ser[0]) : rev_ser[0] ;
                need_input = NO ;
                }
            else
                {
                printf ("\nERROR: '%s' is not a legal serial number prefix.\n", rev_ser ) ;
                printf (  "       Legal prefixes must be a single alpha character (or none).\n" ) ;
                }
            }
                    
        /*** Next the remainder of the serial number ***/

        need_input = YES ;
        while (need_input)
            {
            printf ( "   Serial number (numerical part) {0-%d} >> ", EE_MAX_SNUM_VAL) ;
            scanf  ( "%d", &snum_val ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
            
            if ( (snum_val < 0) || (snum_val > EE_MAX_SNUM_VAL) )
                {
                printf ("\nERROR: %d is not a legal serial number.\n", snum_val ) ;
                printf (  "       Legal serial numbers are 0 through %d.\n", EE_MAX_SNUM_VAL ) ;
                }
            else
                {
                need_input = NO ;
                }
            }
        snum.l = EE_ENCODED_SNUM (snum_pfx, snum_val) ;
        
        /**************************************************/
        /* Get the store count and the manufacturing date */
        /**************************************************/

        need_input = YES ;
        while (need_input)
            {
            printf ( "   Store count {0-%d} >> ",EE_MAX_STORE ) ;
            scanf  ( "%d", &store_ct ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
            
            if ( (store_ct < 0) || (store_ct > EE_MAX_STORE) )
                {
                printf ("\nERROR: %d is not a legal store count.\n", store_ct ) ;
                printf (  "       Legal store counts are 0 through %d.\n", EE_MAX_STORE ) ;
                }
            else
                {
                need_input = NO ;
                }
            }
                
        /******************************/
        /* Get the manufacturing date */
        /******************************/
                    
        /*** month ***/

        need_input = YES ;
        while (need_input)
            {
            printf ( "   Manufacturing date -- month {1-12} >> " ) ;
            scanf  ( "%d", &month ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
            
            if ( (month < 1) || (month > 12) )
                {
                printf ("\nERROR: %d is not a legal month.\n", month ) ;
                printf (  "       Legal months are 1 through 12.\n" ) ;
                }
            else
                {
                need_input = NO ;
                }
            }
                    
        /*** day ***/

        need_input = YES ;
        while (need_input)
            {
            printf ( "   Manufacturing date -- day {1-31} >> " ) ;
            scanf  ( "%d", &day ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
            
            if ( (day < 1) || (day > 31) )
                {
                printf ("\nERROR: %d is not a legal day.\n", day ) ;
                printf (  "       Legal days are 1 through 31.\n" ) ;
                }
            else
                {
                need_input = NO ;
                }
            }
                    
        /*** year ***/

        need_input = YES ;
        while (need_input)
            {
            printf ( "   Manufacturing date -- year {1980-%d} >> ",EE_MAX_YEAR ) ;
            scanf  ( "%d", &year ) ;
            fgets   ( dummy, DUMMY_LEN, stdin ) ; /* gobble newline from previous input */
            
            if ( (year < 1980) || (year > EE_MAX_YEAR) )
                {
                printf ("\nERROR: %d is not a legal year.\n", year ) ;
                printf (  "       Legal years are 1980 through %d.\n", EE_MAX_YEAR ) ;
                }
            else
                {
                need_input = NO ;
                }
            }
/*
        year -= 1980 ;
        mdate.w = (day & 0x1f) + ((month & 0xf) << 5) + ((year & 0x7f) << 9) ;

        EE_DECODE_DATE (mdate.w, year, month, day) ;
*/
        mdate.w = EE_ENCODED_DATE (year, month, day) ;
    
        /*******************************************************/
        /* Print out summary and ask if ok to initialize */
        /*******************************************************/

        printf ( "\n>>  crate       %d %s\n", cr, hdstr ) ;
        if ( pseudo_cr == NO )
            {
             printf (   "    eeprom mask 0x%04x (en%d, clk%d%s)\n", eeprom.w, en, clk, dstr ) ;
            }
        else
            {
            printf (   "    slot number %0d\n", slot_num ) ;
            }
                                    /* id-var-rev-snum */
        printf (   "    board       %04d-%02d-%c%c-%c%ld\n", id, var, rev[0], rev[1], 
                            (BYTE) EE_SNUM_PFX(snum.l), EE_SNUM_VAL(snum.l)
               ) ;
        printf (   "    store count %d\n", store_ct ) ;
        printf (   "    mfg date    %04d.%02d.%02d\n", year, month, day ) ;

        answer[0] = '\0' ;
        while ((answer[0] != 'Y') && (answer[0] != 'N'))
            {
            printf ( "OK to initialize? (y/n) " ) ;
            fgets   ( answer, ANSWER_LEN, stdin ) ;
            answer[0] = (islower(answer[0])) ? toupper(answer[0]) : answer[0];
            }

        if ( answer[0] == 'Y' )
            {
            if ( pseudo_cr == NO )
                {
                tc_ct++ ;
                eeprom_wr_ct++;
    
                if ( tc_init_header == NO )
                    {
                    /* This is done only once per TC_EEPROM_INIT AP, regardless of the
                     * number of eeproms to program. If we do a driver program, then the
                     * TC_EEPROM_INIT AP must be closed off first.
                     */
                    fprintf ( fv, "send_cmd 3 TC_EEPROM_INIT [f] -data \n" ) ;
                    fprintf ( fv, "    count " ) ;
                    offset = (int)(ftell ( fv ));
                    fprintf ( fv, "              -- number of eeproms to burn.\n" ) ;

                    tc_init_header = YES ;
                    }

                fprintf ( fv, "--%02d--\n", tc_ct ) ;
                fprintf ( fv, "    lcount %03d          -- crate %s\n", cr, hdstr ) ;
                fprintf ( fv, "    hex    %02x %02x        -- eeprom mask (en%d, clk%d%s)\n", 
                                            eeprom.b[1], eeprom.b[0],
                                            en, clk, dstr
                        );
                fprintf ( fv, "    count  %05d        -- id\n", id ) ;
                fprintf ( fv, "    hex    %02x %02x        -- rev (%c%c)\n", 
                                            rev[0], rev[1], rev[0], rev[1]
                        ) ;
                fprintf ( fv, "    hex    %02x %02x %02x %02x  -- snum %c%ld\n",
                                            snum.b[3], snum.b[2], snum.b[1], snum.b[0],
                                            (BYTE) EE_SNUM_PFX(snum.l), EE_SNUM_VAL(snum.l)
                        ) ;
                fprintf ( fv, "    count  %02d           -- var\n", var ) ;
                fprintf ( fv, "    count  %05d        -- store ct\n", store_ct ) ;
                fprintf ( fv, "    lcount 00 \n" ) ; /* transmittal # */
                fprintf ( fv, "    hex    %02x %02x        -- date (%04d.%02d.%02d)\n", 
                          mdate.b[1], mdate.b[0], year, month, day ) ;
                fprintf ( fv, "    lcount 00 00 00 \n" ) ;
                }
            else
                {
                eeprom_wr_ct++ ;

                if ( tc_init_header == YES )
                    {
                    tc_init_header = tc_init_close_command( fv, offset, tc_ct ) ;
                    tc_ct = 0 ;
                    }

                /* Print the send command for the driver EEPROM ID init, lines to the command file.
                 */
                fprintf ( fv, "send_cmd 3 TC_SEND_APK [f] -data \n" ) ;
                fprintf ( fv, "    tm pps \n" ) ;
                fprintf ( fv, "    hex 00 00 00 18     -- AP length \n" ) ;
                fprintf ( fv, "    hex 00 0c           -- AP length \n" ) ;
                fprintf ( fv, "    hex 00 b4           -- AP 'pps_wr_pmpc_id_eeproms' opcode \n\n" ) ;
                
                data_w.w = (WORD) slot_num ;
                fprintf ( fv, "    hex %02x %02x           -- slot number (%d dec)\n",
                                           data_w.b[1], data_w.b[0], slot_num
                        ) ;
                
                data_w.w = (WORD) id ;
                chk_sum  = 1 ;
                chk_sum += ( data_w.b[0] + data_w.b[1] ) ;
                fprintf ( fv, "    hex %02x %02x           -- id  (%d dec)\n",
                                           data_w.b[1], data_w.b[0], id
                        ) ;
                
                chk_sum += ( rev[0] + rev[1] ) ;
                fprintf ( fv, "    hex %02x %02x           -- rev (%c%c)\n", 
                                            rev[0], rev[1], rev[0], rev[1]
                        ) ;
                chk_sum += ( snum.b[0] +  snum.b[1] + snum.b[2] + snum.b[3] ) ;
                fprintf ( fv, "    hex %02x %02x %02x %02x     -- snum (%c %ld dec)\n",
                                           snum.b[3], snum.b[2], snum.b[1], snum.b[0],
                                           (BYTE) EE_SNUM_PFX(snum.l), EE_SNUM_VAL(snum.l)
                        ) ;
                
                data_w.w = (WORD) var ;
                chk_sum += data_w.b[0] ;
                fprintf ( fv, "    hex %02x %02x           -- var & checksum1\n", 
                                           data_w.b[0], chk_sum 
                        ) ;
                
                data_w.w = (WORD) store_ct ;
                fprintf ( fv, "    hex %02x %02x           -- store count (%d dec)\n",
                                          data_w.b[1], data_w.b[0], store_ct 
                        ) ;

                fprintf ( fv, "    hex 00 00 00 00     -- transmittal number\n" ) ;
                fprintf ( fv, "    hex %02x %02x           -- date (%04d.%02d.%02d)\n", 
                                            mdate.b[1], mdate.b[0], year, month, day 
                        ) ;
                fprintf ( fv, "done\n\n" ) ;
                }
            }
    
        /* Ask if another eeprom to initialize.
         */
        answer[0] = '\0' ;
        while ((answer[0] != 'Y') && (answer[0] != 'N'))
            {
            printf ( "Another eeprom? (y/n) " ) ;
            fgets   ( answer, ANSWER_LEN, stdin ) ;
            answer[0] = (islower(answer[0])) ? toupper(answer[0]) : answer[0] ;
            }
                
        if ( answer[0] == 'Y' )
            again = YES ;
        else
            again = NO ;
        }

    if (tc_init_header == YES)
        {
        tc_init_header = tc_init_close_command( fv, offset, tc_ct ) ;
        tc_ct = 0 ;
        }

    fclose  ( fv ) ;

    printf  ( "\nCommand file `%s` complete -- %d eeprom(s) to initialize.\n",
               cmd_file, eeprom_wr_ct ) ;    
    printf ("\nInvoke CEX on tester in order to execute command file:\n");
    printf ("Example:\n");
    printf ("\tcex -t <tname>\n");
    printf ("\tcex> cmdf %s\n",cmd_file);
    return 0;
}
    
/*-h-  BOOL tc_init_close_command ( FILE *f_ptr, INT offset_value, COUNT cmd_count_value );
 *    *f_ptr           = file write/opened pointer
 *     offet_value     = offset in byte from header position, where the cmd count
 *                       value is to be written
 *     cmd_count_value = running total of number of eeprom to do for the current AP
 * 
 * Close the TC INIT EEPROM command on the file. As part of this action packet, the number
 * of eeproms to program is written as part of the header, hence the fseek and the
 * cmd_count_value.
 */
BOOL tc_init_close_command ( FILE *f_ptr, INT offset_value, COUNT cmd_count_value )
{
    INT current_file_offset;


    /* Finish off the tc command.
     */
    fprintf ( f_ptr, "--\n" ) ;
    fprintf ( f_ptr, "done\n\n" ) ;
    
    current_file_offset = ftell ( f_ptr );
    
    fseek   ( f_ptr, offset_value, 0 ) ;
    fprintf ( f_ptr, "%d", cmd_count_value ) ;

    fseek   (f_ptr, current_file_offset, 0) ;

    return NO ;    
}

