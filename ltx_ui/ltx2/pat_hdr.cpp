/* PAT_HDR.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 * 
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732
 *  95-11-28    jfs     Changed calls to PSYM_CONST::[int|set|list]_val() to 
 *                      pass sts and handle error returns for SPR 6766.
 *  95-04-07    Ken     Fixed ssd_chan = '<fmt>' parsing
 *  05-11-94    Ken     Fixed bug determining ssdp master chan#.
 *  03-14-94    Ken     Fixed bug printing ssd pins in header.
 *  02-18-94    Leo     Changed include of subs.hxx to pat_subs.hxx.
 *  12-28-93    alb     ::use - if header multiply defined, add its decl to
 *                      pc_use_decl
 *  10-29-93    alb     declare global parsing_header and set in PAT_HDR::parse
 *  07-28-93    alb     PAT_HDR::parse -- fixed incorrect error message with
 *                      contradictory constant pin format character for duals
 *  07-20-93    Ken     Added ssd capability
 *  03-02-92    Ken     Added del_chan function
 *  10-17-91    JHP     Added support for use errors
 *  09-03-91    EYM     Added UCODE_DATA::object_file_entry()
 *  08-21-91    Ken     Removed references to wcm characters [now based on values]
 *  08-15-91    Ken     Changes to the PIN_DATA structure [wcm_v1 & wcm_v2]
 *  07-01-91    EYM     Added operator==(PAT_DATA &phdr)
 *  06-30-91    JHP     Changed calls to lookup_pin() to pass sts parameter
 *  06-28-91    Ken     Added UCODE_DATA::txt 
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-11-91    Ken     Added UCODE_DATA::print
 *  06-04-91    JHP     Changed parse() to check for the correct level 
 *                      Changed parse() to call lookup_fmt() and lookup_pin() 
 *                       rather than looking directly in the tables 
 *                      Changed reference to pin flags from flags to cflags
 *
 *  05-08-91    Ken     Created file from pat_data.cxx reorganization
 *******************************************************************************
 */
                            
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <setjmp.h>
#include <math.h>
// #include <libc.h>
#include <ctype.h>
#include <errno.h>

#include "include/ltx_std.h"
#include "include/ltx2_error.h"

#include "include/strlib.h"
#include "include/pat_subs.hxx"
#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/wcm.hxx"
#include "include/cpm_vector.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_stmt.hxx"
#include "include/pat_chan.hxx"
#include "include/pat_util.hxx"
#include "include/sts.hxx"
#include "include/list.hxx"
#include "include/pat_expr.hxx" 

BOOL parsing_header = NO;


/*-h- BOOL set_reference_pin(LCOUNT val,PIN_DATA &pin_data, STS &sts)
 *
 *  LCOUNT    val      - value of the referenced pin
 *  PIN_DATA &pin_data - reference pin to set up
 *  STS      &sts      - returned status
 *  
 *  Checks the referenced pin and assigns its value 
 *  to the reference pin. Returns 'YES' if there were no errors,
 *  'NO' otherwise
 */
BOOL set_reference_pin(LCOUNT val, PIN_DATA &pin_data, STS &sts)
    {
    if(!check_int(val, NO_DIG_PINS,1,sts)) 
        return(NO);
            
    // check if the reference is in the pin table
           
    pc_info->lookup_pin ((WORD)val, sts);
    if (!sts.ok()) 
        return (NO);

    pin_data.ref_pin = (WORD)val;
    pin_data.flags  |= REF_PIN;

    return(YES);
    }
/*-h- BOOL check_hdr_pin(PIN_DATA_LL &pin_list, WORD pin)
 *
 *  PIN_DATA_LL &pin_list - list of pins 
 *  WORD         pin  - pin to check
 *  
 *  check_hdr_pin() returns "YES" if the pin is on the
 *  pin_list; returns "NO" otherwise.
 */
BOOL check_hdr_pin(PIN_DATA_LL &pin_list, WORD pin)
    {                      
    PIN_DATA    *pin_data;

    for(pin_data = pin_list.iterate(); pin_data; pin_data = pin_list.next())
        if(pin_data->pin_no == pin)
            return(YES);
    return(NO);                            
    }

/*-h- VOID circular_ref(PIN_DATA_LL & refer_pins, STS &sts)
 *
 *  PIN_DATA_LL & refer_pins  - pin list to sort
 *  STS         &sts         - returned status
 *  
 *  circular_ref() makes sure that there is no circular 
 *  references, that is, there is no pins referenced to 
 *  itself through a reference chain.
 */
VOID circular_ref(PIN_DATA_LL & refer_pins, STS &sts)
    {
    WORD j,size;
    COUNT i;
    PIN_DECL    *ref_pin;  // pointer to the locally defined pin    

    size = refer_pins.size();
    for(i = 0; i < size; i++)            // main loop
        {
        //check pins compatibility
        ref_pin = pc_info->lookup_pin ( refer_pins[i]->ref_pin, sts);         

        // Make sure they're the same type of pin
        if((refer_pins[i]->flags & SSD_BITS) != (ref_pin->cflags & SSD_BITS) )
                sts.error(BAD_DP_CHAN, "Pins '%d' and '%d' must either both be SSD or both not SSD",
                                        refer_pins[i]->pin_no, ref_pin->pin_no);
        // Need the same number of columns
        if( refer_pins[i]->cols != ref_pin->cols )
            {
            if(ref_pin->cols == 1)
                sts.error(BAD_DP_CHAN, "Dual pin '%d' referenced to not dual pin '%d'",
                                        refer_pins[i]->pin_no, ref_pin->pin_no);
            else
                sts.error(BAD_DP_CHAN, "Not dual pin '%d' referenced to dual pin '%d'",
                                        refer_pins[i]->pin_no, ref_pin->pin_no);
            return;
            }
            
        if( (refer_pins[i]->const_fmt1 != ref_pin->const_fmt1) ||
            (refer_pins[i]->const_fmt2 != ref_pin->const_fmt2)  )
            {
            sts.error(BAD_DP_CHAN, "Constant formats for pin '%d' and reference pin 'd' do not match",
                                    refer_pins[i]->pin_no, ref_pin->pin_no);
            return;
            }
        
        for(j = i + 1; j < size; j++)   //inner loop
            {
            if(refer_pins[i]->ref_pin == refer_pins[j]->pin_no)    // dereference found
                {
                if(refer_pins[j]->ref_pin == refer_pins[i]->pin_no)
                    {
                    sts.error(BAD_DP_CHAN, "Pin '%d' is referenced to itself", refer_pins[i]->pin_no);
                    return;
                    }
                refer_pins[i]->ref_pin = refer_pins[j]->ref_pin;
                i--;
                break;    // start all over again
                } // end of dereference found
            } // end inner loop
        } // end main loop
    }
                                              
/*-h- VOID PAT_HDR::sort_reference_pin(STS & sts)
 *
 *  STS & sts  - returned status
 *  
 *  Sort_reference_pin puts reference pins at the
 *  end of pin list for this 'define dp header' stmt;
 *  it also calls circular_ref() function which
 *  traps the circular references.
 */                      
VOID PAT_HDR::sort_reference_pin(STS & sts)
    {
    PIN_DATA_LL *refer_pins = NULL;
    PIN_DATA *pin_data, *ref_pin_data;
    WORD_LIST hdr_pins;

    //find reference pins and create new list for those
    refer_pins = new PIN_DATA_LL;
    for ( pin_data = pins.iterate(); pin_data; pin_data = pins.next())
        {
        hdr_pins.append(pin_data->pin_no);
        if(pin_data->flags & REF_PIN)
            {
            ref_pin_data = new PIN_DATA(pin_data->pin_no,pin_data->flags,pin_data->const_fmt1,
                                        pin_data->const_fmt2,pin_data->ref_pin,pin_data->cols,
                                        pin_data->wcm_val1,pin_data->wcm_val2,
                                        pin_data->ppf_a,pin_data->ppf_b);
            refer_pins->append(ref_pin_data);    // put the pin on the new list
            pins.del(pin_data);                  // delete reference pins from the header pin list temporarily
            }
        }

    // check presence of the referenced pins in the header;
    for ( pin_data = refer_pins->iterate(); pin_data; pin_data = refer_pins->next())    
        {
        if(hdr_pins.find_elem(pin_data->ref_pin) == -1)
            {
            sts.error(BAD_DP_CHAN, "Pin %d is not declared in the header", pin_data->ref_pin);
            delete refer_pins;
            return;
            }
        }

    //find circular references, if any
    circular_ref(*refer_pins, sts);
    if(!sts.ok())
        {
        delete refer_pins;
        return;
        }

    //append reference list to the header pin list
    pins.append_list(refer_pins);
    }

/*-h- VOID PAT_HDR::parse_hdr_code(STS &sts)
 *
 *    STS &sts             -     returned status
 *
 *    Method of PAT_HDR class
 *    Parses the microcode fields of 'define dp header' stmt
*/
VOID PAT_HDR::parse_hdr_code(STS &sts)
    {                      
    LEX_VAL     tok;
    COUNT       max_chan = 0;
    const char       *error_text;                            
    WORD        val, cntr,dsp_count = 0, code_type;
    UCODE_DATA *ucode_data;
    BOOL  yes_code_field = NO;
    WORD        rate;

    while (found (O_SEMI))
        {                                         
        if (found_id ("vms8"))
            { code_type = VMS8_UCODE_TYP; max_chan = MAX_VMS8; error_text = "Repeated code 'vms8 %d'"; }
        else if (found_id ("vms20"))
            { code_type = VMS20_UCODE_TYP; max_chan = MAX_VMS20; error_text = "Repeated code 'vms20 %d'"; }
        else if (found_id ("spgr"))
            { code_type = SPGR_UCODE_TYP;  max_chan = MAX_SPG; error_text = "Repeated code 'spgr %d'"; }
        else if (found_id ("spgs"))
            { code_type = SPGS_UCODE_TYP;  max_chan = MAX_SPG; error_text = "Repeated code 'spgs %d'"; }
        else   
            {
            if(!found_id("code"))
                {
                sts.error(BAD_HDR_FMT, "A microcode type is expected after ';'");
                return;
                }                     
            if( ((tok = get_tok()) != O_SEMI) && (tok != L_EOL) )
                {
                sts.error(BAD_HDR_FMT, "Wrong microcode type");
                return;
                }
            back_tok(tok);
            code_type = CPM_UCODE_TYP;
            yes_code_field = YES;
            error_text = "Repeated code 'code'";
            }          
        if(code_type != CPM_UCODE_TYP)
            {
            val = (WORD)pat_get_int(max_chan,1,sts);
            if (!sts.ok())  return;         
            }
        else val = 0;

        for (cntr = 0,ucode_data = ucode.iterate() ; cntr < dsp_count; cntr++,ucode_data = ucode.next())
            {
            if(ucode_data->ucode == code_type)
                if(ucode_data->dev_num == val)
                    {
                    sts.error( REPEATED_CODE, error_text, val );
                    return;
                    }
            }
        // create ucode and connect to the list
        ucode.append(new UCODE_DATA((UCODE_TYP)code_type, val));

        dsp_count++;  // increment ucode count
        }  // end of while
    if(!yes_code_field)   //the field 'code' is a must
        sts.error(BAD_HDR_FMT, "Field 'code' should be present");    
   
    if ((rate = pc_info->ssd_rate()))
        {
        while (--rate)
            {
            ucode.append(new UCODE_DATA(SSD_VECTOR_TYP, 0));
            }
        }   
    return;
    } 

/*-h- PIN_DATA * PAT_HDR::make_hdr_pin(LCOUNT val, WORD *num_pins,STS &sts)
 *
 *   LCOUNT  val       - pin number
 *   WORD   *num_pins  - returned pins count
 *   STS    &sts       - returned status
 *   WORD    *num_ssd   - used to check on presence of SSD pins in hdr
 *   
 *   Method of PAT_HDR class.
 *   Creates a PIN_DATA type object , and fill out
 *   the object with the information from pin table.
 *   Appends the PIN_DATA to the list of pins.
 *   
 *  3/27/92  Ken    - Added the code to check to see if the lookup_pin will
 *                      fail, and if there is no pin defintion to create a 
 *                      pin_data without a pin_decl behind it.  A default
 *                      value pin.
 *   
 */

PIN_DATA * PAT_HDR::make_hdr_pin(LCOUNT val, WORD &num_pins, WORD &num_ssd, STS &sts)
    {
    PIN_DATA    *pin_data = 0;
    PIN_DECL    *tbl_pin = 0;            // pointer to the locally defined pin

    if(!check_int(val, NO_DIG_PINS, 1, sts)) 
        return(NULL);    

    // get the declared pin
    
    tbl_pin = pc_info->lookup_pin (( WORD)val, sts); 
    if ((!sts.ok()) && (sts.code() != UNDEF_VAR))
        return (NULL);

    // check in the same header
    if(check_hdr_pin(pins, (WORD)val))
        {
        sts.error(BAD_DP_CHAN, "Pin %d was already declared in the header", val);
        return(NULL);
        }           

    // If the pin was found (sts.ok() == STS_OK) then create the pin_data
    //  from the pin decl.  If the pin was not found then create a pin_data
    //  from the default. (NOTE: Assumes sts from lookup_pin is intact)

    if (sts.ok())
        {
        // create PIN_DATA for the pin from its PIN_DECL
        pin_data = new PIN_DATA((WORD)val,tbl_pin->cflags,tbl_pin->const_fmt1,
                                      tbl_pin->const_fmt2,0,tbl_pin->cols, 0, 0,
                                      tbl_pin->ppf_a,tbl_pin->ppf_b);
        }
    else   
        return (NULL);

//        {
//        // create PIN_DATA for the pin from default values
//        sts.clear();
//        pin_data = new PIN_DATA((WORD)val,DEFAULT_PIN ,'/0', '/0', 0, 1, 0, 0,
//                                      new PPF_CODE(0),new PPF_CODE(1));
//        }

    if (pin_data->ssd_pin())
        num_ssd++;

    // connect the pin to the list
    pins.append(pin_data);

    // increment the pins count for listing
    num_pins++;
                            
    return(pin_data);
    }


/*-h-  VOID PAT_HDR::parse (PAT_STYPE clev, VOID *&, STS &sts)
 *
 *     Parse method for the PAT_HDR class.  
 *
 *     Parses 'define dp header' pattern statement.
 *     Creates lists:
 *         - of pins (PIN_DATA_LL type list) used in the pattern 
 *         - all of the microcode in the pattern (UCODE_DATA_LL type list)
 *
 *      The syntax of the statement:
 *
 *      define dp header [%,] <pindef> [,[%,] <pindef>] ... [;<code_def>]  code [;<code_def>]...
 *                              
 *      <pindef>            => <single_pin_ref> | <multiple_pin_ref> |
 *                                             <constant_pin_ref>
 *      <pin>               => positive integer
 *      <single_pin_ref>    => <pin> | <pin label> | set with single element
 *      <multiple_pin_ref>  => <list> | <list_id> | <set> | <set_id> | <pin> [,<pin>] ...
 *      <constant_pin_ref>  => <single_pin_ref> = {  'format char' }
 *                                                {<single_pin_ref>}
 *                                                
 *      <code_def>          => vms8 <val> | vms20 <val> | spgs <val> | spgr <val>
 *      
*/
VOID PAT_HDR::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    PIN_DATA    *pin_data;
    WORD         num_pins;          // number of pins to display 
    WORD         num_cols;          // number of columns to skip while displaing pins
    PSYM_CONST  *term;   
    LCOUNT       val;
    LCOUNT       index;     
    TEXT         c;                    
    WORD         num_ssd = 0;
    WORD         test_rate = 0;
    LCOUNT       ival;
    
    num_pins = num_cols = 0;

    //make sure we are in a valid scope
    if (clev != PAT_START_STMT) 
        {
        sts.error (BAD_STMT_POSITION, "define header not legal in this scope"); 
        return;
        }

    do  {             
        if(found(O_PERCENT))            // Skip a column
            {
            if(num_pins != 0)      // the first "%"
                {
                display.append(num_cols);    // append the odd word with number of spaces
                display.append(num_pins);    // append the even word with number of pins
                num_pins = 0;
                num_cols = 0;
                }
              
            do  {                        
                num_cols ++;
                } while (found(O_PERCENT));
            }  // end if O_PERCENT                      
        else
            { 
            parsing_header = YES;  // force pat_ufactor to accept '%'
            term = pat_get_expr(sts);    // get the value of channels 
            parsing_header = NO;
            if (!sts.ok())
                return;         

            // the main switch; takes the pin numbers from expression and
            //     creates PIN_DATA_LL list of pins for the pattern

            switch (term->type())
                {
                case INT_TYPE:
                    // get the value of pin
                    ival = term->int_val(sts);
                    if (!sts.ok()) return;
                    pin_data = make_hdr_pin(ival, num_pins, num_ssd, sts);
                    if (!sts.ok())
                        return;         
                    if (pin_data->ssd_pin())
                        num_ssd++;
    
                    if(found(O_GETS))              // this is a constant or reference pin
                        {                               
                        if(found(O_SQUOTE))           // this is a constant pin
                            {                        
                            if (pin_data->ssd_pin())
                                {
                                c = get_char_nsp();
                                if ((pin_data->ssd_drv_pin()) &&
                                                 ((c == '1') || (c == '0') || (c == '.')))
                                    pin_data->const_fmt1 = c;
                                else if ((pin_data->ssd_cmp_pin()) &&
                                              ((c == 'H') || (c == 'h') || (c == 'Z') ||
                                               (c == 'z') || (c == 'L') || (c == 'l')))
                                    pin_data->const_fmt1 = c;
                                else if ((pin_data->ssd_rec_pin()) &&
                                     ((c == 'r') || (c == 'R') || (c == '.') || (c == '-')))
                                    pin_data->const_fmt1 = c;
                                else
                                    sts.error(BAD_FMT_CHAR, "Format '%c' is not an SSD format or is inappropriate to the channel definition", c);                        

                                pin_data->flags |= CONST_PIN;   // make the pin constant
                                }
                            else
                                {
                                c = get_not_hex_chr(sts);
                                if(!sts.ok())
                                    return;
    
                                if(!(pin_data->fmt_chr_ok(c)))
                                    {
                                    sts.error(BAD_FMT_CHAR, "Format '%c' and format '%c' defined in dp chan contradict", c, pin_data->const_fmt1);                        
                                    return;
                                    }
    
                                pin_data->flags |= CONST_PIN;   // make the pin constant
                                pin_data->const_fmt1 = c;
    
                                if (found(O_SLASH))
                                    {                 
                                    // the pin should be dual -- SSD pins CANNOT be dual
                                    if(pin_data->cols != 2) 
                                        {
                                        sts.error(BAD_FMT_CHAR, "A pin  '%d' should be dual", pin_data->pin_no);
                                        return;
                                        }
    
                                    c = get_not_hex_chr(sts);
                                    if(!sts.ok())
                                        return;
    
                                    // if dp chan defined a format for the pin, the new constant format has to be the same
                                    if( (pin_data->const_fmt2 != 0) && (pin_data->const_fmt2 != c))
                                        {
                                        sts.error(BAD_FMT_CHAR,"Contradiction with format '%c' in 'dp chan'",c,pin_data->const_fmt2);
                                        return;
                                        }
    
                                    pin_data->const_fmt2 = c;
                                    } // end of O_SLASH
                                }
                            if(!found(O_SQUOTE))
                                {
                                sts.error(BAD_FMT_CHAR, "Syntax is:  = 'character [/character]' ");
                                return;
                                }
                            }  // end of constant pin

                        else    // should be reference
                            {                
                            term = pat_get_expr(sts);   // get the reference
                            if (!sts.ok())
                                return;         

                            switch(term->type())
                                {                 
                                case INT_TYPE:
                                    val = term->int_val(sts);
                                    if (!sts.ok()) return;
                                    if(!set_reference_pin(val, *pin_data, sts))
                                        return;
                                    break;
        
                                case SET_TYPE:
                                        {
                                        KSET &kset = term->set_val(sts);
                                        if (!sts.ok()) return;
                                        
                                        if (kset.ones() != 1)   //more then one element in the set
                                            {
                                            sts.error(BAD_DP_CHAN, "Channel should have exactly one reference");
                                            return;
                                            }
                                        val = kset.next_one(0);
                                        if(!set_reference_pin(val, *pin_data, sts))
                                            return;
                                        }
                                    break;
        
                                case LIST_TYPE:
                                        {
                                        WORD_LIST &wlist = term->list_val(sts);
                                        if (!sts.ok()) return;
                                        
                                        if(wlist.len() != 1)
                                            {
                                            sts.error(BAD_DP_CHAN, "Channel should have exactly one reference");
                                            return;
                                            }
                                        val = wlist[0];
                                        if(!set_reference_pin(val, *pin_data, sts))
                                            return;
                                        }
                                    break;  
        
                                default:
                                    sts.error(BAD_CHAN_VAL, "Bad pin reference");
                                    return;
                                } // end of switch
                            }  // end of reference pin
                        }  // end if constant or ref pin
                    break;

                case SET_TYPE: 
                    // check for = sign
                    if(found(O_GETS))
                        {
                        sts.error(BAD_HDR_FMT, "The '=' sign can not follow a set in dp header statement");
                        return;
                        }
    
                        {
                        KSET &kset = term->set_val(sts);
                        if (!sts.ok()) return;
                        // get pins numbers
                        for (index = val = 0; (index = kset.next_one( (WORD) index)); )
                            {       
                            val = (WORD)index;
                            pin_data = make_hdr_pin(val, num_pins, num_ssd, sts);
                            if (!sts.ok())
                            return;         
                            }  // end of for loop
                        }
                    
                    //check for empty set
                    if(val == 0)
                        {
                        sts.error(BAD_DP_CHAN, "Set is empty");
                        return;
                        }
                    break;
    
                case LIST_TYPE:
    
                    // check for = sign
                    if(found(O_GETS))
                        {
                        sts.error(BAD_HDR_FMT, "The '=' sign can not follow a list in dp header statement");
                        return;
                        }
                        {
                        WORD_LIST &wlist = term->list_val(sts);
                        if (!sts.ok()) return;
                        
                        //check for an empty list
                        if(wlist.len() == 0)
                            {
                            sts.error(BAD_DP_CHAN, "The list is empty");
                            return;
                            }
    
                        // get pin numbers
                        for (index = 0; index < wlist.len();index++)
                            {                                 
                            pin_data = make_hdr_pin(wlist[index], num_pins, num_ssd, sts);
                            if (!sts.ok())
                            return;         
                            } // end of for loop
                        }
                    break;
    
                default:            
                    sts.error(BAD_DP_CHAN, "Wrong pin definition");            
                    return;
                }   // end switch 
            }    // end not %
        } while (found(O_COMMA));
                                                                       
    //append the last items for vectors' listing
    if(num_pins != 0) 
        {display.append(num_cols); display.append(num_pins); }
               
    test_rate = pc_info->pm_hdr().ssd_rate;
    test_rate = pc_info->ssd_rate();

    if(num_ssd)
        {
        pc_info->lookup_ssd_rate();
        if((pc_info->pm_hdr().ssd_rate) == 0) 
            {
            sts.error(BAD_HDR_FMT, "The ssd data rate must be set if SSD pins are used.");
            return;
            }
        }

    // treat reference pins
    sort_reference_pin(sts);
    if(!sts.ok())
        return;

    // parse codes         
    parse_hdr_code(sts);

    } // end of parse


/*-h- VOID PAT_HDR::use (VOID *&, STS &)
 *
 *  Use method for the PAT_HDR class.  
 *
 *      - Defines offsets & sizes of vector varying data 
 *
 */
VOID PAT_HDR::use (VOID *& /*use_info*/, STS &sts)
    {
    DECL        *pat_hdr;
    WORD_LIST        drv;
    WORD_LIST        cmp;
    WORD_LIST        rec;
    WORD             mstr_chan;
    INT              i, r;
    INT              rec_index, rec_start, srch_index;
    PM_HEADER       *phdr = &pc_info->pm_hdr();

  //assume good status 
    use_sts.clear();

    //check if there is more then one dp header in the pattern
    pat_hdr = pc_info->declare_hdr(); 
    if (pat_hdr->flags & DECL_DEFINED)    
        {
        sts.error(MULTIPLY_DEF, "More then one 'define dp header' statements");
        use_sts.set (sts); 
        pc_make_decl.append (pat_hdr);
        return;
        }

    // Check to see if there are any illegal combination of channels in header

    pc_info->process_pins(*this);     // Sets up the pin lists in PM_HEADER

    if (phdr->number_ssd_rec)   // If there's recording, check for conflicts
        {
        // Start of the rec mstr chans is after both the drv & cmp in the list
        rec_start = phdr->number_ssd_drv + phdr->number_ssd_cmp + 3;
        if (phdr->number_ssd_drv)
            {
            srch_index = 1;
            for (i = 0; i < phdr->number_ssd_drv; i++, srch_index++)
                {
                mstr_chan = ((phdr->ssd_pins[srch_index] - 1) & 0xFFFC) + 1;
                for (rec_index = rec_start, r = 0; r < phdr->number_ssd_rec; r++, rec_index++)
                    {
                    if (phdr->ssd_pins[rec_index] == mstr_chan)
                        {
                        sts.error(BAD_HDR_FMT, "The SSD drive pin %d conflicts with record function on that board",
                                                                            phdr->ssd_pins[srch_index]);                   
                        use_sts.set (sts);
                        return;
                        }
                    }
                }
            }
        if (phdr->number_ssd_cmp)
            {
            srch_index = phdr->number_ssd_drv + 2;
            for (i = 0; i < phdr->number_ssd_cmp; i++, srch_index++)
                {
                mstr_chan = ((phdr->ssd_pins[srch_index] - 1) & 0xFFFC) + 1;
                for (rec_index = rec_start, r = 0; r < phdr->number_ssd_rec; r++, rec_index++)
                    {
                    if (phdr->ssd_pins[rec_index] == mstr_chan)
                        {
                        sts.error(BAD_HDR_FMT, "The SSD compare pin %d conflicts with record function on that board",
                                                                            phdr->ssd_pins[srch_index]);                   
                        use_sts.set (sts);
                        return;
                        }
                    }
                }
            }
        }
    pat_hdr->flags |= DECL_DEFINED;

    pc_info->define_hdr(*this, sts); 
    if (!sts.ok()) 
        use_sts.set (sts);
    }

/*-h- VOID   PAT_HDR::print (STRM &strm , STS & = sts)  
 *
 *     STRM    & strm  -  stream file for printing
 *     STS     & sts   -  returned status;
 *
 *     Print method of PAT_HDR class;
 *     prints out pins and microcode defined in the pattern header.
*/                                                           
VOID PAT_HDR::print (STRM &strm, STS &sts)  
    {
    PIN_DATA    *pin_data;
    UCODE_DATA  *cd;

    strm.printf ("\tChannels defined in header: [#] - const pin, {#} - trk pin :#: - dual pin\n");

    for (pin_data = pins.iterate(); pin_data; pin_data = pins.next())
        pin_data->print(strm, sts);
        
    strm.printf("\n\tDefined microcode:\n\t\t");

    for (cd = ucode.iterate(); cd; cd = ucode.next())
        cd->print(strm, sts);
    } // end of print()

/*-h- BOOL PAT_HDR::delete_chan (WORD chan, COUNT *p, WORD *c)

 *
 *   WORD   chan        - chan number to delete
 *   COUNT  *p          - ptr to # fmt chars to skip in vector
 *   WORD   *c          - ptr to # of fmt chars to delete (2 if dual)
 *   
 *   Method of PAT_HDR class.
*/

BOOL PAT_HDR::delete_chan (TEXT *txt, WORD chan,COUNT *p, WORD *c)
    {
    PIN_DATA_LL            *pd_ll;
    PIN_DATA               *pd;

    TEXT        num[4], *l, *m, *s, *save;

    WORD        ccnt;

    COUNT       loc_p = 0;

    if (!pc_info->hdr_defined())
        return(NO);

    pd_ll = pc_info->cpm_pin_def();

    if (!pd_ll)
        return(NO);

    for (pd = pd_ll->iterate(); pd && (pd->pin_no != chan); pd = pd_ll->next())
        {
        if (!((pd->flags & REF_PIN) || (pd->flags & CONST_PIN)))    // ignore these
            loc_p += pd->cols;                     
        }
    if ((pd) && (pd->pin_no == chan)) 
        {
        *c = pd->cols;
        *p = loc_p;

        // Kludgy straight remove the exact text string
        printf ("%d\n", chan);
        sprintf (num, "%d", chan);

        //First get by the 'define dp header...' find the 1st numeric

        for (l = txt; (*l && !(isdigit(*l))); l++)
            if (!*l) 
                return (NO);

        // Now find the channel if it's there [must be literal to find]

        for (; *l; l++)
            {
            if (*l == *num)  // We found at least the 1st digit
                {
                save = l;
                s = l;           //Save loc so we can look back for ','
                m = &num[1];
                ccnt = 0;
                if (*m)         // more than 1 digit?
                    for (l++, ccnt = strlen(num) - 1; ccnt && *l && (*l != ','); ccnt--, l++, m++)
                        {
                        if (*l != *m)
                            break;
                        }   
                if (ccnt == 0)  // We really found it!
                    {
                    l++;
                    while (isspace(*(--s)))
                        ;
                    if (*s == ',')
                        save = s;
                    while (*l)
                        *save++ = *l++;
                    while (*save)   
                        *save++ = 0;
                    pd_ll->del(pd);    //remove it from the list
                    return (YES);
                    }   
                }
            }

        return (NO);
        }
    return (NO);
    }

/*-h- VOID UCODE_DATA::print(STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm          - stream to dump to 
 *      STS         &sts           - returned status 
 *                                      (not_used)
 *      
 *      Prints the type and number [if appropriate] of the 
 *      ucode_data entry.  NOTE: It does not print a <CR>
 *      at the end.
 */

VOID UCODE_DATA::print (STRM &strm, STS &sts)
    {                           
    strm.printf ("\t%s MICROCODE\n\t\t", txt(sts));
    }   
/*-h- TEXT *UCODE_DATA::txt(STS &sts)
 *                                           
 *      STRM        &strm          - stream to dump to 
 *      STS         &sts           - returned status 
 *                                      (not_used)
 *      
 *      Returns the type and number [if appropriate] of the 
 *      ucode_data entry. 
 */

TEXT *UCODE_DATA::txt (STS &)
    {                           
    static TEXT uctxt[100]; 
    switch (ucode)
        {
        case CPM_UCODE_TYP:
            sprintf (uctxt, "CPM");
            break;

        case VMS8_UCODE_TYP:
            sprintf (uctxt, "VMS8 %d", dev_num);
            break;

        case VMS20_UCODE_TYP:
            sprintf (uctxt, "VMS20 %d", dev_num);
            break;

        case SPGS_UCODE_TYP:
            sprintf (uctxt, "SPGS %d", dev_num);
            break;

        case SPGR_UCODE_TYP:
            sprintf (uctxt, "SPGR %d", dev_num);
            break;

        case SSD_VECTOR_TYP:
            sprintf (uctxt, "SSD subvector");
            break;
        }
    return (uctxt);
    }   
/*-h- VOID PIN_DATA::print(STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm          - stream to dump to 
 *      STS         &sts           - returned status 
 *      
 *      Prints the type and number [if appropriate] of the 
 *      ucode_data entry.  NOTE: It does not print a <CR>
 *      at the end.
 */

VOID PIN_DATA::print (STRM &strm, STS &sts)
    {                           
    strm.printf ("\t\tPIN DATA: ");
    print_num(strm, sts);

    if (flags & REF_PIN)
        strm.printf ("  Ref pin #%d", ref_pin);
    
    if (flags & CONST_PIN)
        {
        strm.printf("  Const Fmts [%c] ", const_fmt1);
        if(const_fmt2) 
            strm.printf("[%c] ", const_fmt2);
        }   

    if (flags & DUAL_PIN)
        strm.printf(" dual");

    if (!(flags & (SSD_DRV + SSD_CMP + SSD_REC)))  /* skip if ssd pins */
        {
        if (ppf_a->drv_cmp)
            strm.printf ("PPF_A: drv DEF: [%02X] ARG:[%04X]\n", ppf_a->defined, ppf_a->args.arg);
        else
            strm.printf ("PPF_A: cmp DEF: [%02X] ARG:[%04X]\n", ppf_a->defined, ppf_a->args.arg);
            
        if (ppf_b->drv_cmp)
            strm.printf ("PPF_B: drv DEF: [%02X] ARG:[%04X]\n", ppf_b->defined, ppf_b->args.arg);
        else
            strm.printf ("PPF_B: cmp DEF: [%02X] ARG:[%04X]\n", ppf_b->defined, ppf_b->args.arg);
        }
    }   

/*-h- VOID PIN_DATA::print_num(STRM &strm, STS &sts)
 *                                           
 *      STRM        &strm          - stream to dump to 
 *      STS         &sts           - returned status 
 *                                      (not_used)
 *      
 *      Prints the pin number indicating the type of pin by 
 *      surrounding the # with other symbols.
 *     
 *          [#] - CONST_PIN
 *          {#} - REF_PIN
 *          :#: - DUAL_PIN
 *     
 */

VOID PIN_DATA::print_num (STRM &strm, STS &)
    {                           
    if (flags & REF_PIN)
        strm.printf("{");
    if (flags & CONST_PIN)
        strm.printf("[");
    if (flags & DUAL_PIN)
        strm.printf(":");

    strm.printf("%d", pin_no);

    if (flags & DUAL_PIN)
        strm.printf(":");
    if (flags & CONST_PIN)
        strm.printf("]");
    if (flags & REF_PIN)
        strm.printf("}");

    }

/*-h- CONSTRUCTOR PIN_DATA::PIN_DATA()
 *
*/
CONSTRUCTOR PIN_DATA::PIN_DATA(WORD p_num, WORD flg, TEXT con_f1, TEXT con_f2,
                     WORD ref, WORD bits, WORD wcm_v1, WORD wcm_v2,
                     PPF_CODE *side_a , PPF_CODE *side_b)
    {
    pin_no = p_num;     
    flags = flg;      
    const_fmt1 = con_f1; 
    const_fmt2 = con_f2; 
    ref_pin = ref;    
    cols = bits;       
    wcm_val1 = wcm_v1;    
    wcm_val2 = wcm_v2;    
    ppf_a = side_a;      
    ppf_b = side_b;      
    trk_data = 0;
    if(bits == 2)
        flags |= DUAL_PIN;
    ssd_rec_off = 0;
    ssd_rec_bit = 0;
    }
    
/*-h- DESTRUCTOR PIN_DATA::~PIN_DATA()
 *
 */
DESTRUCTOR PIN_DATA::~PIN_DATA()    
    {
    delete(ppf_a);
    delete(ppf_b);
    ppf_a = ppf_b = NULL;
    }
/*-h- BOOL PIN_DATA::operator==(const PIN_DATA &pin_data)
 *
 *   PIN_DATA &pin_data  - PIN_DATA to compare with
 *
 *   Returns YES if this pin data is equal to pin_data.
 *   Returns NO otherwise.
 */
BOOL PIN_DATA::operator==(const PIN_DATA &pin_data)
    {
    if( (pin_no != pin_data.pin_no)          ||
        (flags  != pin_data.flags)           ||
        (const_fmt1 != pin_data.const_fmt1)  ||
        (const_fmt2 != pin_data.const_fmt2)  ||
        (ref_pin    != pin_data.ref_pin   )  ||
        (cols       != pin_data.cols)        )
        return(NO);

    return(YES);
    }

/*-h- BOOL UCODE_DATA::operator==(const UCODE_DATA &ucode_data)
 *
 *   UCODE_DATA &ucode_data  - UCODE_DATA to compare with
 *
 *   Returns YES if this ucode data is equal to ucode_data.
 *   Returns NO otherwise.
 */
BOOL UCODE_DATA::operator==(const UCODE_DATA &ucode_data)
    {
    if( (ucode != ucode_data.ucode) || (dev_num != ucode_data.dev_num) )
        return(NO);

    return(YES);
    }


/*-h- BOOL PAT_HDR::operator==(PAT_DATA &phdr)
 *
 *  PAT_DATA &phdr  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_HDR struncure
 *  and phdr structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_HDR_STMT type, then that 
 *  phdr and current pat_hdr have the same value.  They 
 *  are defined to have the same value if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_HDR::operator==(PAT_DATA &phdr)
    {
    PIN_DATA *pin_data, *new_pin_data;
    UCODE_DATA *u_data, *new_u_data;
    PAT_HDR  *pd = (PAT_HDR *) &phdr;
    
    //check the type of pdata
    if(phdr.stype() != DEF_HDR_STMT)
        return(NO);
        
    //check the size of PIN_DATA_LL lists for both PAT_HDR
    if(pins.size() != pd->pins.size())
        return(NO);

    //check the size of UCODE_DATA_LL lists for both PAT_HDR
    if(ucode.size() != pd->ucode.size())
        return(NO);

    //check pin_data in pins lists
    for ( pin_data = pins.iterate() , new_pin_data = pd->pins.iterate();
          pin_data;
          pin_data = pins.next(), new_pin_data = pd->pins.next())
        {
        if(!( (*pin_data) == (*new_pin_data) ) )
            return(NO);
        }

    //check ucode_data in ucode lists
    for ( u_data = ucode.iterate() , new_u_data = pd->ucode.iterate();
          u_data;
          u_data = ucode.next(), new_u_data = pd->ucode.next())
        {
        if(!( (*u_data) == (*new_u_data) ) )
            return(NO);
        }

    //check display lists
    if(!(display == pd->display))
        return(NO);

    return(YES);
    }

/*-h- COUNT UCODE_DATA::object_file_entry(STRM &obj, STS & = sts_die)
 *
 *  STRM & obj    - file to write into
 *  STS  & sts    - returned status
 *  
 *  Writes UCODE_ENTRY portion of UCODE_DATA class 
 *  into stream file 'obj'.
 *  Returns the number of bytes written
 */
COUNT UCODE_DATA::object_file_entry(STRM &obj, STS & sts )
    {
    obj.write(&ucode, sizeof(UCODE_ENTRY), sts);
    if(!sts.ok())
        return(0);

    return(sizeof(UCODE_ENTRY));
    }
/*-h-  VOID PAT_SSD_RATE::parse (PAT_STYPE clev, VOID *&, STS &sts)
 *
 *     Parse method for the PAT_SSD_RATE class.  
 *
 *     Parses 'define dp ssd rate scaler as <val>' pattern statement.
 *
 *      Puts defined value in pat_info.pm_header.ssd_rate
*/
VOID PAT_SSD_RATE::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    PSYM_CONST  *term;   
    LCOUNT       val;

    //make sure we are in a valid scope
    if (clev != PAT_START_STMT) 
        {
        sts.error (BAD_STMT_POSITION, "define header not legal in this scope"); 
        return;
        }

    // So far we have seen .... "define dp ssd rate...."
                                                        
    if (!(found_id("scaler")))
        {
        sts.error (MISSING_TOK, "'scaler' expected");
        return;
        }

    if (!(found_id("as")))
        {
        sts.error (MISSING_TOK, "'as' expected");
        return;
        }

    term = pat_get_expr(sts);    // get the value of the scaler
    if (!sts.ok())
        return;         

    // Accept only integer type values
    if (term->type() != INT_TYPE)
        {
        sts.error (STS_ERROR, "Only integer types accepted as scaler");
        return;
        }
    val = term->int_val(sts);
    if (!sts.ok()) return;
    
    if ((val < 2) || (val > 16))
        {
        sts.error (STS_ERROR, "SSD rate scaler must be between 2 and 16");
        return;
        }

    data_rate = (WORD)val;
    } 
/*-h- VOID PAT_SSD_RATE::use (VOID *&, STS &)
 *
 *  Use method for the PAT_SSD_RATE class.  
 *
 *      - Defines ssd data rate value
 *
 */
VOID PAT_SSD_RATE::use (VOID *& /*use_info*/, STS &sts)
    {
    DECL        *pat_rate;

    use_sts.clear();

    //check if there is more then one dp ssd data rate instruction in the pattern
    pat_rate = pc_info->declare_ssd_rate(); 
    if (pat_rate->flags & DECL_DEFINED)    
        {
        sts.error(MULTIPLY_DEF, "More then one 'define dp ssd rate' statements");
        use_sts.set (sts);
        return;
        }
    pat_rate->flags |= DECL_DEFINED;

    pc_info->ssd_rate(data_rate); 
    }

/*-h- BOOL PAT_SSD_RATE::operator==(PAT_DATA &pdat)
 *
 *  PAT_DATA &pdat  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_SSD_RATE struncure
 *  and pdat structure of type PAT_DATA.
 */
BOOL PAT_SSD_RATE::operator==(PAT_DATA &pdat)
    {
    PAT_SSD_RATE  *pd = (PAT_SSD_RATE *) &pdat;
    
    //check the type of pdata
    if(pdat.stype() != DEF_SSD_RATE_STMT)
        return(NO);
        
    //check the value of the data rate
    if(data_rate != pd->data_rate)
        return(NO);

    return(YES);
    }

    




