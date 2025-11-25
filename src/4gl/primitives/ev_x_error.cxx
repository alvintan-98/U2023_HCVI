//  handle X non-fatal errors
//  handle X fatal errors 
//  11/7/90 VG                     


#include <stdio.h>
#include <X11/Xlib.h>  
#include <TestProg.hxx>        
     
#define MAX_EVOBJECTS 32000     

//  Generic fix for when a Bad Window error occurs : LTXun23173 M.Marquez/V.Greene
extern "C"  {
int  non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{ 
   char msg[132];
   XGetErrorText ( dP, x_error->error_code, msg, 132 );

   if ( x_error->error_code == BadWindow )
   {
      TR_DEBUG0 ( UI_SUPPORT,BIT_1,0,"non_fatal_X11_errors() BadWindow detected.");

      if (x_error->resourceid  > 0)
      {
	      SharedMemory::lock shmLock;
	      int matched = False;

	      matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists

	      TR_DEBUG2 ( UI_SUPPORT,BIT_1,0,
        	"non_fatal_X11_errors() WindowID 0x%X %s in the TestProg", 
                	     x_error->resourceid, (matched == TRUE) ? "was":"wasnt" );

	      if ( matched == FALSE )                 // it wasn't in the testprog
	      {                                       // we'll have to search the symboltable
        	 BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
        	 int ii=0, num=0;
        	 for ( ii = 0; ii<MAX_EVOBJECTS; ii++ ) objects[num] = NULL; // zip list 7-29-93 VG
        	 num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
        	 TR_DEBUG1 ( UI_SUPPORT,BIT_1,0,
        	      "non_fatal_X11_errors() BadWindow scanning symbol table %d objects", num );
        	 for ( ii = 0; ii<num; ii++ )
        	 {
        	    if ( objects[ii] )
        	    { 
        	       if ( objects[ii]->AmIRegistered( x_error->resourceid ) )
        	       {
                	  TR_DEBUG2 ( UI_SUPPORT,BIT_1,0,
                	    "non_fatal_X11_errors() WindowID 0x%X is in object %s, removing...", 
                	     x_error->resourceid, objects[ii]->GetFullName()  );
                	  objects[ii]->UnRegister( x_error->resourceid );
                	  matched = True;
        	       }
        	    }
        	 }
	      }

	      TR_DEBUG1 ( UI_SUPPORT,BIT_1,0,"non_fatal_X11_errors() done with scan. matched = %d", matched );
	      if ( !matched )   // log the fact that this weird state happend, but at a lower priority
	      {                     // its possible the ADVISORY might be able to get downgraded to NO_LOG
#if 0            // I cannot think of a use for this advisory message that our customers would care about .MED.
        	 tr_error_handler( ADVISORY, UI_SUPPORT, TR, "X11_NON_FATAL", 0, __FILE__, __LINE__,
        	   msg, dP, 
        	   x_error->resourceid, 
        	   x_error->serial, 
        	   x_error->request_code,
        	   x_error->minor_code );
#endif
	      }
       }
      return ( 0 ); // and get out 
   }

   tr_error_handler( CONTINUE, UI_SUPPORT, TR, "X11_NON_FATAL", 0, __FILE__, __LINE__,
     msg, dP, 
     x_error->resourceid, 
     x_error->serial, 
     x_error->request_code,
     x_error->minor_code  
    );

 // fprintf(stderr,"NON_FATAL_X_ERROR: resource_id %d, serial %d, request %d minor %d\n",
 //    x_error->resourceid,x_error->serial,x_error->request_code,x_error->minor_code );

 return 0;
}
//  END: Generic fix for when a Bad Window error occurs : LTXun23173 M.Marquez/V.Greene


int fatal_X11_errors ( Display *dP )
{
   char msg[132];
   sprintf ( msg, "Fatal X11 error on display %p", dP );
   tr_error_handler( FATAL, UI_SUPPORT, TR, "X11_FATAL", 0, __FILE__, __LINE__, dP );
   return 0;
}
typedef int (*NON_FATAL_X_FUNC_PTR)(Display *, XErrorEvent *);
typedef int (*FATAL_FUNC_X_PTR)(Display *);
}    //extern "C"

void ev_setup_X11_error_handlers()       
{
   XSetErrorHandler ( non_fatal_X11_errors );
   XSetIOErrorHandler ( fatal_X11_errors );
}

void evSetupX11ErrorHandlers(void * non_fatal_func, void* fatal_func)       
{
    if (non_fatal_func == NULL) {
        XSetErrorHandler ( non_fatal_X11_errors );
    }
    else {
        XSetErrorHandler ( (NON_FATAL_X_FUNC_PTR)non_fatal_func );
    }
    if (fatal_func == NULL) {
        XSetIOErrorHandler ( fatal_X11_errors );
    }
    else {
        XSetIOErrorHandler ( (FATAL_FUNC_X_PTR)fatal_func );
    }
}

void ev_reset_X11_error_handlers()       
{
   XSetErrorHandler ( NULL );
   XSetIOErrorHandler ( NULL );
}




