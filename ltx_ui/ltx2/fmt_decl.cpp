/* 
 *  fmt_decl.cxx  --  format declaration routines 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  07-20-93    Ken     Added find_import_decl method
 *  01-19-93    alb     Fixed bug in ascii() associated with drv_ off formats
 *  12-18-92    alb     Added FMT_DECL::ascii()
 *  08-21-91    Ken     Removed references to wcm characters [now based on values]
 *  02-Jul-91   EYM     Added operator==() to FMT_CH_DATA & FMT_VAL classes
 *  30-Jun-91   JHP     Added find_decl()
 *  01-Jun-91   JHP     Created
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/max_line_size.h" 
#include "include/patrn_defs.h"
#include "include/fmt_decl.hxx" 
#include "include/pat_info.hxx"
#include "include/pmod_buff.hxx"
 
/*-h-   TEXT *FMT_DECL::mame() 
 * 
 *      Returns the name of the format declaration (the format character) 
 */ 
 
TEXT *FMT_DECL::name() 
{ 
    static TEXT nm[2]; 

    nm[0] = ch_data.fmt_ch;  
    nm[1] = '\0'; 
    return (nm); 
} 
 
/*-h-   TEXT *FMT_DECL::decl_txt () 
 * 
 *      Returns a short (one line) description of the declaration 
 */ 
 
TEXT *FMT_DECL::decl_txt() 
{ 
    static TEXT dtxt[100]; 
 
    sprintf (dtxt, "format %s (%1X %d %d) (%02X %02X %02X) %s", name(), 
             ch_data.flags,  
             ch_data.data, ch_data.hex_data, fmt_val.fmt_a, fmt_val.fmt_b,  
             fmt_val.flags, flag_txt()); 
    return (dtxt); 
} 
 
/*-h-   DECL *FMT_DECL::find_decl (PAT_INFO *pc_info) 
 * 
 *      PAT_INFO        *pc_info        - pattern in which to look for this 
 *                                        format 
 * 
 *      find_decl() looks for this format in the specified pattern.  it returns 
 *      NULL if it can't find it 
 */ 
 
DECL *FMT_DECL::find_decl (PAT_INFO *pc_info_arg) 
{ 
    return (pc_info_arg->find_fmt (ch_data.fmt_ch)); 
}

/*-h-   DECL *FMT_DECL::find_import_decl (PMOD_BUFF *mbuff)
 * 
 *      PMOD_BUFF        *mbuff          - module in which to look for decl 
 * 
 *      find_decl looks for a fmt with the same character as this one in the 
 *      specified modules' import table. It returns a pointer to the format 
 *      or NULL if it can't find it.
 */ 
 
DECL *FMT_DECL::find_import_decl (PMOD_BUFF *mbuff)
{ 
    return (mbuff->lookup_import_fmt (ch_data.fmt_ch));
}                                           

/*-h- BOOL FMT_DATA::operator==(const FMT_CH_DATA & fdata);
 *
 *  FMT_CH_DATA &vdata  - the object of FMT_CH_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this FMT_CH_DATA struncure
 *  and fdata structure of type FMT_CH_DATA.
 *  They are defined to have the same value if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL FMT_CH_DATA::operator==(const FMT_CH_DATA & fdata)
    {
    if( (fmt_ch != fdata.fmt_ch) ||
        (flags  != fdata.flags ) ||
        (data   != fdata.data  ) ||
        (hex_data != fdata.hex_data) )
        return(NO);

    return(YES);
    }

/*-h- BOOL FMT_VAL::operator==(const FMT_VAL & fval);
 *
 *  FMT_VAL &fval  - the object of FMT_VAL class
 *                     to compare with.
 *                   
 *  The == operator compares this FMT_VAL struncure
 *  and fval structure of type FMT_VAL.
 *  They are defined to have the same value if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL FMT_VAL::operator==(const FMT_VAL & fval)
    {
    if( (fmt_a  != fval.fmt_a) ||
        (fmt_b  != fval.fmt_b) ||
        (flags  != fval.flags ) )
        return(NO);

    return(YES);
    } 


/*-h-   TEXT *FMT_DECL::ascii (void)
 *
 *  Copies into a static buffer, a shortened version of the original
 *  dp_format syntax that defined a format character.  Some keywords
 *  such as "with," to," and "format" are omitted.  The address of the buffer
 *  is returned.  The resulting string may contain one carriage return
 *  separating the a- and b-side descriptions.
 */

TEXT *FMT_DECL::ascii (VOID)
    {
    PRIVATE TEXT buff[MAX_LINE_SIZE]; 

    WORD ch_flags = ch_data.flags;
    WORD val_flags = fmt_val.flags;
    WORD fmt;                        // either fmt_val.fmt_a or fmt_b
    WORD temp;                       // 4-bit fields of fmt, others anded out
    BOOL hex = NO;                   // hex flag set
    WORD no_pins = 0;                // if hex flag set
    TEXT drive_fmt[MAX_LINE_SIZE];   // drive format description
    TEXT fedges[MAX_LINE_SIZE];      // description of edges
    TEXT fsource[MAX_LINE_SIZE];     // description of data source
    TEXT cmp_fmt[MAX_LINE_SIZE];     // description of compare format
    BOOL teach;                      // teach flag set
    BOOL learn;                      // learn flag set
    BOOL tloop;                      // tloop flag set
    BOOL is_before;                  // comma or CR required
    BOOL drive_on;                   // drive on bit set 
    WORD source_mask;                // A_ or B_PAT_SOURCE_MASK
    WORD shd_mask;                   // A_ or B_SHD_ENABLE_MASK

    buff[0] = '\0';

    // not doing anything with this info 
    if (ch_flags & HEX_DATA)
        {
        hex = YES; 
        no_pins = ch_data.hex_data;
        }

    if (ch_flags & DATA_2BIT)
        strcat (buff, "(2 bit mode) ");

 
    for (INT pass = 1; pass <= 2; pass++)
        {
        drive_fmt[0] = '\0';
        fedges[0] = '\0';
        fsource[0] = '\0';
        cmp_fmt[0] = '\0';
        teach = NO;
        learn = NO;
        tloop = NO;
        is_before = NO;
        drive_on = NO;  

        if (pass == 1)
            { 
            fmt = fmt_val.fmt_a;
            source_mask = A_PAT_SOURCE_MASK;
            shd_mask = A_SHD_ENABLE_MASK;
            }
        else
            {
            fmt = fmt_val.fmt_b;
            source_mask =B_PAT_SOURCE_MASK;
            shd_mask = B_SHD_ENABLE_MASK;
            }

        if (fmt)    
            {      
            drive_on = fmt & 0x0001;     
            if (! (fmt & 0x0F01))    
                strcat (drive_fmt, "off ");    
            else if (drive_on)      
                {    
                temp = fmt & 0x0F00;  // drive format field    
                switch (temp)    
                    {    
                    case DR_NO_CHG:    
                        strcat (drive_fmt, "no_change ");    
                        break;    
                    case DR_NO_CHGX:    
                        strcat (drive_fmt, "ami_change ");    
                        break;    
                    case DR_RZ:    
                        strcat (drive_fmt, "rz ");    
                        break;    
                    case DR_IRZ:    
                        strcat (drive_fmt, "irz ");    
                        break;    
                    case DR_RO:    
                        strcat (drive_fmt, "ro ");    
                        break;    
                    case DR_IRO:    
                        strcat (drive_fmt, "iro ");    
                        break;    
                    case DR_NRZ:    
                        strcat (drive_fmt, "nrz ");    
                        break;    
                    case DR_INRZ:    
                        strcat (drive_fmt, "inrz ");    
                        break;    
                    case DR_SBC:    
                        strcat (drive_fmt, "sbc ");    
                        break;    
                    case DR_ISBC:    
                        strcat (drive_fmt, "isbc ");    
                        break;    
                    case DR_MNCH:    
                        strcat (drive_fmt, "manchester ");    
                        break;    
                    case DR_IMNCH:    
                        strcat (drive_fmt, "imanchester ");    
                        break;    
                    case DR_SNRZ:    
                        strcat (drive_fmt, "snrz ");    
                        break;    
                    case DR_ISNRZ:    
                        strcat (drive_fmt, "isnrz ");    
                        break;    
                    case DR_PWM:    
                        strcat (drive_fmt, "pwm ");    
                        break;    
                    case DR_IPWM:    
                        strcat (drive_fmt, "ipwm ");    
                        break;    
                    default:    
                        strcat (drive_fmt, "unknown drive format ");    
                    }    
        
                    if (val_flags & shd_mask)    
                        strcat (drive_fmt, "shd_enabled ");    
         
                }  // if drive_on  

        
            temp = fmt & EDGE_MSK;  // edge mask field    
            temp = ~temp;

            if (pass == 1)
                { 
                
                if (temp & EDGE_1)    
                    strcat (fedges, "t1 ");    
                if (temp & EDGE_2)    
                    strcat (fedges, "t2 ");    
                if (temp & EDGE_3)    
                    strcat (fedges, "t3 ");    
                if (temp & EDGE_4)    
                    strcat (fedges, "t4 ");
    
                if (fedges[0])    
                    strcat (fedges, "enabled "); 

                else   // if no edges enabled
                    {
                    temp = ~temp; 
        
                    if (temp & EDGE_1)    
                        strcat (fedges, "t1 ");    
                    if (temp & EDGE_2)    
                        strcat (fedges, "t2 ");    
                    if (temp & EDGE_3)    
                        strcat (fedges, "t3 ");    
                    if (temp & EDGE_4)    
                        strcat (fedges, "t4 ");    
                    if (fedges[0])    
                        strcat (fedges, "masked ");
                    }
                } // if pass == 1

            else // if (pass == 2)
                {
                if (temp & EDGE_5)    
                    strcat (fedges, "t5 ");    
                if (temp & EDGE_6)    
                    strcat (fedges, "t6 ");    
                if (temp & EDGE_7)    
                    strcat (fedges, "t7 ");    
                if (temp & EDGE_8)    
                    strcat (fedges, "t8 ");
    
                if (fedges[0])    
                    strcat (fedges, "enabled "); 

                else   // if no edges enabled
                    {
                    temp = ~temp; 
                    
                    if (temp != 0x00F0) // all edges masked 
                        {
                        if (temp & EDGE_5)    
                            strcat (fedges, "t5 ");    
                        if (temp & EDGE_6)    
                            strcat (fedges, "t6 ");    
                        if (temp & EDGE_7)    
                            strcat (fedges, "t7 ");    
                        if (temp & EDGE_8)    
                            strcat (fedges, "t8 ");    
                        if (fedges[0])    
                            strcat (fedges, "masked ");
                        }    
                    }  // no edges enabled
                } // if pass == 2
            
            if (! (val_flags & source_mask) && (fmt & 0x0F00))    
                {    
                strcpy (fsource, "source ");    
        
                temp = fmt & 0x000E;  // drive source field     
        
                switch (temp)    
                    {    
                    case DATA_Z:    
                        strcat (fsource, "z ");    
                        break;    
                    case DATA_CPM:
                        strcat (fsource, "cpm ");    
                        break;    
                    case DATA_SHARE:    
                        strcat (fsource, "share ");    
                        break;    
                    case DATA_APG:    
                        strcat (fsource, "apg ");    
                        break;    
                    case DATA_LSSD:    
                        strcat (fsource, "lssd ");    
                        break;    
                    case DATA_DPM:    
                        strcat (fsource, "dpm ");    
                        break;    
                    case DATA_SER:    
                        strcat (fsource, "serial ");    
                        break;    
                    default:    
                        strcat (fsource, "unknown data source ");    
                    }    
                            
                }  // if ! val_flags    
        
            temp = fmt & 0x7000;  // teach learn field    
        
            if (temp & TEACH)    
                teach = YES;    
            if (temp & LEARN)    
                learn = YES;    
            if (temp & TLOOP)    
                tloop = YES;      
        
        
            if (!drive_on)    
                {    
                if (!(fmt & 0x0F00))
                    {
                    strcat (cmp_fmt, "masked ");
                    if (pass == 2) 
                        {
                        drive_fmt[0] = '\0';
                        fedges[0] = '\0';
                        }
                    }
                else    
                    {    
                    temp = fmt & 0x0F00;   // compare format field    
                    switch (temp)    
                        {    
                        case CMP_NO_FAIL:    
                            strcat (cmp_fmt, "masked ");    
                            break;    
                        case CM_FLOAT:    
                            strcat (cmp_fmt, "float ");    
                            break;    
                        case CM_LOG:    
                            strcat (cmp_fmt, "logic ");    
                            break;    
                        case CM_LOG_FLT:    
                            strcat (cmp_fmt, "logic_float ");    
                            break;    
                        case CM_HI:    
                            strcat (cmp_fmt, "hi ");    
                            break;    
                        case CM_LO:    
                            strcat (cmp_fmt, "lo ");    
                            break;    
                        case CM_DATA:    
                            strcat (cmp_fmt, "data ");    
                            break;    
                        case CM_IDATA:    
                            strcat (cmp_fmt, "idata ");    
                            break;    
                        default:    
                            strcat (cmp_fmt, "unknown compare format ");    
                        }  // switch    
        
                    if (val_flags & shd_mask)    
                        strcat (cmp_fmt, "shd_enabled ");    
                    } // else    
                } // if !drive_on    
        
         
            // assemble string for current side of format    
        
            if (drive_fmt[0])    
                {    
                is_before = YES;
                if (pass == 1)    
                    strcat (buff, "drv_a ");
                else
                    strcat (buff, "drv_b ");
                strcat (buff, drive_fmt);    
                }    
        
            else if (cmp_fmt[0])    
                {    
                is_before = YES;
                if (pass == 1)
                    strcat (buff, "cmp_a ");
                else
                    strcat (buff, "cmp_b ");
                strcat (buff, cmp_fmt);    
                }    
        
            if (fedges[0])    
                {     
                if (is_before)    
                    strcat (buff, ", ");    
                is_before = YES;    
                strcat (buff, fedges);    
                }     
        
            if (fsource[0])    
                {    
                if (is_before)    
                    strcat (buff, ", ");    
                is_before = YES;    
                strcat (buff, fsource);    
                }    
        
     /*       if (teach)    
                {    
                if (is_before)    
                    strcat (buff, ", ");    
                is_before = YES;    
                strcat (buff, "teach ");    
                } 
     */   
        
            if (learn)    
                {    
                if (is_before)    
                    strcat (buff, ", ");    
                is_before = YES;    
                strcat (buff, "learn ");    
                }    
        
    /*        if (tloop)    
                {    
                if (is_before)    
                    strcat (buff, ", ");    
                is_before = YES;    
                strcat (buff, "tloop ");    
                } 
    */   
        
            } // if fmt    
        
            if (pass == 1 && is_before)    
                strcat (buff, "\n");    
            
        } // for pass

     return buff;

    }  // FMT_DECL::ascii()
        

    
     



