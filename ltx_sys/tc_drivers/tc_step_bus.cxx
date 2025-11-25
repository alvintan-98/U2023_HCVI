#include "stdio.h"
#include "strings.h"

#include "tc_step_bus.hxx"
#include "include/tc_pr.h"

/*To support dlopen */
#include <dlfcn.h>
#include <sys/param.h>


void STI :: status()
{
 if (this->bus_ok == TRUE)
    pr (P_LOG,"STATUS: sti_bus status: sti_bus is setup and available at addr: %#010p\n",&sti_bus);
 else
    pr (P_LOG,"STATUS: sti_bus status: sti_bus is unavailable:\n");
}

STI :: STI()
{
this->bus_ok = FALSE;

TC_STI_func_ptrs.WriteBoxRegister = NULL;
TC_STI_func_ptrs.ReadBoxRegister  = NULL;
TC_STI_func_ptrs.WriteRegister = NULL;
TC_STI_func_ptrs.ReadRegister = NULL;
TC_STI_func_ptrs.WriteBlock   = NULL;
TC_STI_func_ptrs.ReadBlock    = NULL;
TC_STI_func_ptrs.WriteDutBusRegister = NULL;
TC_STI_func_ptrs.ReadDutBusRegister  = NULL;

}



/* New STI API's from Version 1.6 */
unsigned int  STI :: ReadRegister ( unsigned short slot, unsigned short offset, unsigned short * data)
{
    bool doPreRead = TRUE;
    if (TC_STI_func_ptrs.ReadRegister != NULL)
        return (TC_STI_func_ptrs.ReadRegister (slot, offset, data, doPreRead));
    else 
        return (0);
}
 

unsigned int STI :: WriteRegister ( unsigned short slot, unsigned short offset, unsigned short data )
{

    if (TC_STI_func_ptrs.WriteRegister != NULL)
        return (TC_STI_func_ptrs.WriteRegister (slot, offset, data));
    else 
       return (0);
}
 
unsigned int STI :: WriteBlock   (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data, unsigned short inc)
{

    if (TC_STI_func_ptrs.WriteBlock != NULL)
        return (TC_STI_func_ptrs.WriteBlock (slot, offset, count, data, inc) );
    else
       return (0);
}
  
unsigned int STI :: ReadBlock (unsigned short slot, unsigned short offset, unsigned short count,  unsigned short *data)
{

    if (TC_STI_func_ptrs.ReadBlock != NULL)
        return (TC_STI_func_ptrs.ReadBlock ( slot, offset, count, data) );
    else 
       return (0);
}
 
unsigned int STI :: WriteBoxRegister (unsigned short box,  unsigned short module, unsigned short offset,  unsigned short data)
{

    if (TC_STI_func_ptrs.WriteBoxRegister  != NULL) 
        return (TC_STI_func_ptrs.WriteBoxRegister( box, module, offset, data) );
    else 
        return (0);

}
  
unsigned int STI :: ReadBoxRegister (unsigned short box,  unsigned short module, unsigned short offset,  unsigned short *data)
{

    if (TC_STI_func_ptrs.ReadBoxRegister != NULL)
        return (TC_STI_func_ptrs.ReadBoxRegister ( box, module, offset, data) );
    else 
        return (0);

}

unsigned int STI :: WriteDutBusRegister(unsigned short offset,  unsigned short data) 
{

    if (TC_STI_func_ptrs.WriteDutBusRegister  != NULL) 
        return (TC_STI_func_ptrs.WriteDutBusRegister( offset, data) );
    else 
        return (0);

}

unsigned int STI :: ReadDutBusRegister (unsigned short offset,  unsigned short *data)
{

    bool doPreRead = TRUE;
    if (TC_STI_func_ptrs.ReadDutBusRegister != NULL)
        return (TC_STI_func_ptrs.ReadDutBusRegister ( offset, data,doPreRead ) );
    else 
        return (0);

}

