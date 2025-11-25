#ifdef PHASE_EXEC_LIB

#include <tms/TMSsim.hxx>
#include <include/dsp_msg.h>
#include <include/ipc_msg.hxx>
#include <mtplib/mtp_client.hxx>
#include <include/sock_ipc.hxx>
#include <include/cmds.h>
#include <mtplib/evx_typedefs.hxx>
#include <TestProg.hxx>
#include <tms/DPRO_Interface.hxx>

/* static functions' prototypes */
static int evC_SendSpawnMessage( int32 sim_type, int32 instance );
static int evC_SendCommandInt32ResponseInt32( unsigned16 src, unsigned16 dest, unsigned16 cmd, 
                                                  unsigned16 head, int32 data_in, int32 &data_out );


/***********************************************************************************************
* int evC_InitTMSSim( ev_TMSSimType simulator_type, int instance)                              *
*                                                                                              *
*     simulator_type - which simulator to initialize (e.g. DPRO, DPRO Lite )                   *
*     instance       - board instance number                                                   *
*     returned value:  zero if error, nonzero if successs                                      *
*                                                                                              *
***********************************************************************************************/
int evC_InitTMSSim( ev_TMSSimType simulator_type, int instance)
{
    ev_DPROIntf &dpro_info = ev_GetDPROInfo();
    int pid = dpro_info.GetSocketInfo( instance );

    //check the simulator's type
    if( simulator_type < 0 || simulator_type >= ev_TMSSimNrSims ) return 0;

    //check the pid
    if( pid < 0 ) return 0;

    int32 sim_type = (int32)simulator_type;
    int response = 0;
    
    //if pid == 0 spawn a new process
    if( !pid )
    {
        response = evC_SendSpawnMessage( sim_type, instance );
        if( !response ) return 0;

        //insert the new pid in the instance/PID table
        dpro_info.SetSocketInfo( instance, response );
    }
    else
    {
        /* we are going to verify that the process still exists */
        unsigned16 head = EV_CURTP->GetHead()+1;
        int ret_val;
        int32   process_info;

        ret_val = evC_SendCommandInt32ResponseInt32( 
                    head == 1 ? DEV_EV_EXEC_H1 : DEV_EV_EXEC_H2,
                    head == 1 ? DEV_ENVIF_1 : DEV_ENVIF_2,
                    CMD_ENVIF_TMS_SIM_ALIVE,
                    head,
                    pid,
                    process_info );
        if( !ret_val ) return 0;

        //if the process doesn't exists - spawn a new one,
        //if exists but is of different type - kill it and spawn a new one
        if( process_info != simulator_type )
        {
            //process info > -1 means that there is a simulator out there but of
            //different kind than requested - we must kill the old one and then launch a new one
            if( process_info > -1 )
            {
                int32 ret_sts = 0;

                ret_val = evC_SendCommandInt32ResponseInt32( 
                    head == 1 ? DEV_EV_EXEC_H1 : DEV_EV_EXEC_H2,
                    head == 1 ? DEV_ENVIF_1 : DEV_ENVIF_2,
                    CMD_ENVIF_TMS_KILL_SIM,
                    head,
                    pid,
                    ret_sts );

                dpro_info.SetSocketInfo( instance, 0 );
            }

            //launch the new simulator
            response = evC_SendSpawnMessage( sim_type, instance );
            if( ! response ) return 0;

            //insert new pid into the instance/PID table
            dpro_info.SetSocketInfo( instance, response );
        }

    }

    return 1;
}

static int evC_SendSpawnMessage( int32 sim_type, int32 instance )
{
    int32 response = 0;
    int ret_val = 0;
    unsigned16 head = EV_CURTP->GetHead()+1;

    ret_val = evC_SendCommandInt32ResponseInt32( 
                head == 1 ? DEV_EV_EXEC_H1 : DEV_EV_EXEC_H2, 
                head == 1 ? DEV_ENVIF_1 : DEV_ENVIF_2, 
                CMD_ENVIF_TMS_SPAWN_SIM, 
                head, 
                ( ((sim_type & 0x7F)<<16) | ( instance & 0xFF ) ), 
                response );

    if( !ret_val ) return 0;

    return response;
}

static int evC_SendCommandInt32ResponseInt32( unsigned16 src, unsigned16 dest, unsigned16 cmd, 
                                                  unsigned16 head, int32 data_in, int32 &data_out )
{
    STS sts;
    SOCK_IPC *server = MTP_Client::GetSocket( eNicif, sts );
    int32 response = 0;

    if( !sts.ok() || !server ) return 0;

    IPC_MSG msg( src );

    //clear the status object
    sts.clear();

    //write a message
    msg.write_msg( server, dest, cmd, head, STS_OK, sts );

    //write the type of the simulator to be spawned
    msg.write_data( &data_in, sizeof( int32 ), sts );

    //send the message
    msg.close_write( sts );

    if( !sts.ok() ) return 0;

    //wait for a response
    msg.read_reply( cmd+1, sts );

    if( !sts.ok() ) return 0;

    //read pid of the newly created process
    msg.read_data( &response, sizeof( int32 ), sts );

    msg.close_read(sts);

    if( !sts.ok() ) return 0;

    data_out = response;

    return 1;
}

#endif /* PHASE_EXEC_LIB */
