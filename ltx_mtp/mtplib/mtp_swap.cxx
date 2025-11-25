//////////////////////////////////////////////////////////////////////
//             Copyright 2005, LTX Corporation, Westwood, MA
//
// Author: David Phu
// swap.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include "mtplib/bswap.h"
#include <sys/types.h>
#include "mtplib/mtp_swap.hxx"
#include "include/symbol_defs.h"
#include "include/intp.h"
#include <time.h>



void swap_data(R_DREC_H *input)
    {
    if (!input)
        {
        fprintf(stderr, "Error: %s::%s: input is NULL!\n", __FILE__, __FUNCTION__);
        return;
        }

    AP_ISWAPL(input->rc);
    }
    
void swap_data(DREC_H *input)
    {
    if (!input)
        {
        fprintf(stderr, "Error: %s::%s: input is NULL!\n", __FILE__, __FUNCTION__);
        return;
        }

    AP_ISWAPL(input->len);
    }


bool swap_m_drec(WORD *&data, LWORD typ)
    {
    if (!data)
        {
        fprintf(stderr, "Error: %s::%s: data is NULL!\n", __FILE__, __FUNCTION__);
        return false;
        }

    LWORD mr; // multiple records?
    mr = *(LWORD *)data; // Note: we did not swap the actual LWORD value in DINIT record
    
    while (1) // conditional while loop
        {
        AP_ISWAPL(mr); // Swap the value
        if (mr & DI_LONG)
            {
            if (mr & DI_RC) /*if this is a repeat count , process */
                {
                if (!swap_r_drec(data, typ)) // swap_r_drec() will update the data pointer
                    return false; // if failed, return asap with bad status
                mr = *(LWORD *)data; // next r_drec?
                }
            else /* if an offset then treat as terminator and return */
                break;
            }                      
        else  /* else must be data entity */
            {
            if (mr) /* the length of the data record in LWORD */
                {                                        
                if (!swap_drec(data, typ)) // swap_drec will also modify the data pointer
                    return false; // if failed, return asap with bad status
                mr = *(LWORD *)data;
                }                        
            else /* if zero it's a terminator for data record so return */
                /* This is the terminator for R record and whole record. */
                {
                break;
                }
            }
        }
    
    return true;
    }

bool swap_r_drec(WORD *&data, LWORD typ)
    {                     
    R_DREC  *rd; 

    if (!data)
        {
        fprintf(stderr, "Error: %s::%s: data is NULL!\n", __FILE__, __FUNCTION__);
        return false;
        }
    
    rd = (R_DREC *)data;
    swap_data((R_DREC_H *)rd); // swap the R_DREC_H
    
    data = rd->data;
    if (!swap_m_drec (data, typ)) // swap the remaining drecs - could be drec or r_drec records
        return false;
    
    /* Get passed the LWORD record terminator */
    data += 2;

    return true;
    }

bool swap_drec(WORD *&data, LWORD typ)
    {
    DREC *drec;
    LWORD dlen;
    int elem;
    DATA_PTR buf;

    if (!data)
        {
        fprintf(stderr, "Error: %s::%s: data is NULL!\n", __FILE__, __FUNCTION__);
        return false;
        }
    
    drec = (DREC *)data;
    swap_data((DREC_H *)drec); // swap the DREC_H 
    
    dlen = drec->len;
    buf.wptr = data = drec->data;

    switch (simple_type(typ))
        {
        // For a list of available Cadence base types, see symbol_defs.h and g_swap_size() in gen_lib.c
        case ST_BOOLEAN: 
        case ST_SHORT:
        case ST_WORD:
        case ST_PIN:
        case ST_PIN_GROUP:
        case ST_ENUM:
        case ST_PIN_LIST:       
        case ST_LIST:
	case ST_SET:
            for (elem = 0; elem < (dlen / sizeof(WORD)); elem++)
	    {
                AP_ISWAPS(*buf.wptr);
		buf.wptr++;
	    }
            break;
            
        case ST_UNSIGNED:
        case ST_INTEGER:
            for (elem = 0; elem < (dlen / sizeof(INT)); elem++)
	    {
                AP_ISWAPL(*buf.lptr);
		buf.lptr++;
	    }
            break;
            
        case ST_FLOAT:
            for (elem = 0; elem < (dlen / sizeof(FLOAT)); elem++)
	    {
                AP_ISWAPF(*buf.fptr);
		buf.fptr++;
	    }
            break;
            
        case ST_DOUBLE:
            for (elem = 0; elem < (dlen / sizeof(DOUBLE)); elem++)
	    {
                AP_ISWAPD(*buf.dptr);
		buf.dptr++;
	    }
            break;
                        
        case ST_STRING:            
            // No need to swap data
	    break;
            
        case ST_OBJECT: // ???
        default:
	    fprintf(stderr, "Warning: %s::%s: DINIT record holds invalid type (%u or 0x%08X)\n",
                    __FILE__, __FUNCTION__, (int)simple_type(typ), (int)simple_type(typ));
            break;
        }

    // Make sure dlen is LWORD size of bytes
    dlen = lwalign(dlen);
    data += (dlen / sizeof(WORD));

    return true;
    }

