#include <stdlib.h>
#include "EVO_Icon.hxx"
#include <X11/Xutil.h>

#define LUT_SIZE 256		// color lookup table

static char Token[256];           // globals in this file ...
static char *p_pos = NULL;
static signed int *color_lut = NULL;

EVO_Icon::EVO_Icon(char *name) : 
	BaseSymbol(name, EV_ICON)
{
    tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);

    TR_DEBUG3(ICON, BIT_1, FALSE, "ENTER EVO_Icon::EVO_Icon(name = %s): this = %x, %s",name,this,to_cmd_line());
    photo_w = 0;
    photo_h = 0; 
    photo_pixmap = 0L;
    map_status = -1; // uninitialized
    common_photo_mode = 0;  // to produce a low-photo count mode 6-2-94 VG
    colors = NULL;   // LTXtr14414 Get ride of the out of color error messages
    Register_ot();  // TRUE = success, FALSE = failure
    TR_DEBUG2(ICON, BIT_2, FALSE, "EXIT  EVO_Icon::EVO_Icon(): this = %x, %s",this,to_cmd_line());
}

EVO_Icon::EVO_Icon() : 
	BaseSymbol(EV_ICON)
{
    tr_check_shm_sem_c GetShmSem(__FILE__,__LINE__);
    TR_DEBUG3(ICON, BIT_1, FALSE, "ENTER EVO_Icon::EVO_Icon(name = %s): this = %x, %s",GetName(),this,to_cmd_line());
    TR_DEBUG2(ICON, BIT_2, FALSE, "EXIT  EVO_Icon::EVO_Icon(): this = %x, %s",this,to_cmd_line());
}
              
boolean EVO_Icon::Register_ot()  // TRUE = success, FALSE = failure
{     
   TR_DEBUG0(ICON, BIT_1, FALSE, "ENTER  EVO_Icon::Register_ot()" );
   if ( tr_sp->OperatorToolWinID != 0 )       // see if OTs window id is up
   {
     WN.Register ( tr_sp->OperatorToolWinID );          // make it registered to OT
     WN.Notify ( EV_ICON, EV_BEGIN_ACTIONS );   // make OT load it on your behalf.
     TR_DEBUG0(ICON, BIT_1, FALSE, "EXIT  EVO_Icon::Register_ot() == TRUE" );
     return ( TRUE );
   } 
   TR_DEBUG0(ICON, BIT_1, FALSE, "EXIT  EVO_Icon::Register_ot() == FALSE" );
   return ( FALSE );
}

Pixmap  EVO_Icon::get_pixmap()   // returns valid pixmap ptr or NULL
{
    TR_DEBUG2(ICON, BIT_8, FALSE, "EVO_Icon:: get_pixmap() = %X, map_status = %d", photo_pixmap, map_status );
    if ( map_status == 0 ) return (photo_pixmap); 
      else return (0);
}

int  EVO_Icon::get_pheight()     // returns pixmap height or -1
{
    TR_DEBUG1(ICON, BIT_9, FALSE, "EXIT  EVO_Icon::get_pheight() = %d", photo_h );
    return ( photo_h ); 
}                    

int  EVO_Icon::get_pwidth()      // returns pixmap height or -1
{
    TR_DEBUG1(ICON, BIT_10, FALSE, "EXIT  EVO_Icon::get_pwidth() = %d", photo_w );
    return ( photo_w ); 
}

