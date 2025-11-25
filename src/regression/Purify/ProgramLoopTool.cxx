#include <stdlib.h>
#include <mtplib/ev_iostream.hxx>
#include <GhostExec.hxx>
#include <central_msg.hxx>
#include <TestProg.hxx>
#include <rtm.hxx>
#include <string.h>

//    TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Enter test_cb_r()" );

//     if ((EV_CURTP->GetState() == EV_TP_LOADING) ||
//         (EV_CURTP->GetState() == EV_TP_RELEASING))
//     {
//         TR_DEBUG0 (OPERATOR_TOOL, BIT_0, 0,
// 		   "test_cb_r() TP state is LOADING or RELEASING, "
// 		   "ignore test request");
//         set_status_text( OT_EXTERN, "Busy Loading" ); // 5-14-94 VG
// 	XBell(DisplayP, 100);			// tell user that we're ignoring him
//         set_status_text( OT_EXTERN, "" ); // 5-14-94 VG
// 	return;
//     }
//     // call ev_central to execute
//     EV_CentralCommand(EV_CENTRAL_DOTEST,NULL, 0,
//                       EV_CURTP->GetProgNumber(), 0);

//    TR_DEBUG0 ( OPERATOR_TOOL, BIT_0, 0, "Exit test_cb_r()" );
//LTXun19181 
//LTXun19181 void WaitForReady()
//LTXun19181 {
//LTXun19181    int not_ready = 3;
//LTXun19181    while ( not_ready )
//LTXun19181    {
//LTXun19181       if ( EV_CURTP->GetState() == EV_TP_READY )
//LTXun19181 	 not_ready--;
//LTXun19181       sleep( 5 );
//LTXun19181       if ( EV_CURTP->GetState() == EV_TP_READY )
//LTXun19181 	 not_ready--;
//LTXun19181       sleep( 5 );
//LTXun19181       if ( EV_CURTP->GetState() == EV_TP_READY )
//LTXun19181 	 not_ready--;
//LTXun19181       sleep( 5 );
//LTXun19181       if ( not_ready )
//LTXun19181 	 not_ready = 3;
//LTXun19181    }
//LTXun19181 }
void LoadTestProgram( char *Program )
{
   char buffer[ 512 ];
   bzero( buffer , 512 );
   strcpy( buffer , "+i " );
   strcat ( buffer , Program );
   SharedMemory::lock shmMutex;
   EV_CentralCommand(EV_CENTRAL_LOAD, buffer  , (strlen( buffer  ) + 1) ,
		     EV_CURTP->GetProgNumber(), 0);
   sleep( 30 );
}

void ReleaseResources()
{
   SharedMemory::lock shmMutex;
   EV_CentralCommand( EV_CENTRAL_RELEASE, NULL , 0 ,
		      EV_CURTP->GetProgNumber(), 0);
}

void Quit()
{
   SharedMemory::lock shmMutex;
   EV_CentralCommand( EV_CENTRAL_QUIT, NULL , 0 ,
		      EV_CURTP->GetProgNumber(), 0);
}

int tr_main( int argc , char **argv )
{

   for ( int j = 0 ; j < argc ; j++ )
   {
      if ( !strcmp( argv[j] , "-quit" ) )
      {
	 Quit();
	 return 0;
      }
      if ( !strcmp( argv[j] , "-release" ) )
      {
	 ReleaseResources();
	 return 0;
      }

      if ( !strcmp( argv[j] , "-load" ) )
      {
	 LoadTestProgram( argv[ j + 1 ] );
	 return 0;
      }
   }


   for ( int i = 0;  i < 5; i++ )
   {
      SharedMemory::lock shmMutex;
      EV_CentralCommand(EV_CENTRAL_DOTEST,NULL, 0,
         EV_CURTP->GetProgNumber(), 0);
      cout << "Execution = " << i << "\n";
      cout.flush();
      sleep(3);
   }
   return(0);
}


   
