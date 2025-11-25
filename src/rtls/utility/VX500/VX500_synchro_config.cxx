/* *****************************************************************************

    File:      VX500_synchro_config.cxx

    Created:   Rajshri Kumar

    Purpose: Add the Synchro configuration database to the enVision configuration

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

************************************************************************************/
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <user_config.h>

#include <synchro_config.h>
#include <string.h>
#include <unistd.h>
#include <tester_struct.h>
#include <VX500_reg_diagnostic.h>
#include <rtus_stubs.h>
#include <TestProg.hxx>
#include <shmem_struct.h>
#include <include/ltx_std.h>
#include <mtplib/mtp_client.hxx>
#include <include/sock_ipc.hxx>
//#include <include/tcif_cmds.h>
#include <include/tc_cmds.h>
#include <include/inventory_sts.h>
#include <rtts_stubs.h>
#include <include/intp.h>
#include <include/invfct.h>
#include <include/inv_bif_funct.h>
#include <synchro_utils.hxx>
#include <include/id_eeproms.h>
#include <mtplib/evx_utils.hxx>
#include <mtplib/evx_msg.hxx>

/////////////////////  local support functions  /////////////////////////////
//  Searches for the given register in the reg_info array and returns
//  its base address value.  Only the registers defined in the RDBU
//  database are searched.  The param check registers are not searched.
//static const unsigned32

static const unsigned32
FindRegisterBaseAddress( const reg_names registerIn )
{
   int32  kMaxRegisters = ( sizeof( DiagInfo ) ) / ( sizeof( DiagInfo[ 0 ] ) );
   int32  index = 0;
   const char  *kRegName = ev_reg_name_to_name( registerIn );
   for( index = 0; index < kMaxRegisters; index++ )
   {
      if( !strcmp( kRegName, DiagInfo[ index ].symbol ) ) {
         return( DiagInfo[ index ].base );
      }
   }
   return 0;
}

///////////////////////  Request Inventory Function  ///////////////////////////
