//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Implementation of DPRO specific function packets.
//  History:     
//    03/19/99 EvB Created
//
//**************************************************************************

#include <stdio.h>

#include <target_name.h>

#include <tms/TMSTransport.hxx>
#include <tms/TMS_FunctionPackets.hxx>
#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/TMSRegisters.hxx>

// We only need these for the DPRO Side
#if defined(TMS) && defined(TMS_DPRO)
#include "DPROPattern.hxx"
#include "DPROSetup.hxx"
#include "DPROGlue.hxx"
#include "dsp_rcv_capture.hxx"
#else
boolean dspRcvMode = FALSE;  // I think we can ignore this variable on the ev_exec side
#endif

#if defined(TMS_DEBUG)
const int dpro_function_debug = 1;
#elif defined(TMS_NODEBUG) || !defined(TMS)
const int dpro_function_debug = 0;
#else
extern int &dpro_function_debug;
#endif


// -----------------------------------------------------------------------------------
// evt_DPRO_BuildStringFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_BuildStringFPacket::
evt_DPRO_BuildStringFPacket() :
    evt_DPRO_FunctionPacket(FPID_DPRO_BuildString)
    {
    }


void evt_DPRO_BuildStringFPacket::
Execute(evt_TMSActionPacket &reply_packet)
    {
    reply_packet.Add(evt_DPRO_BuildStringReplyFPacket(TARGET_NAME));
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_BuildStringReplyFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_BuildStringReplyFPacket::
evt_DPRO_BuildStringReplyFPacket(const char *build_id) :
    evt_DPRO_FunctionPacket( FPID_DPRO_BuildStringReply ), BuildId(build_id)
    {
    }


void evt_DPRO_BuildStringReplyFPacket::
Execute(evt_TMSActionPacket &)
    {
#if defined(TMS) && defined(TMS_DPRO) && defined(TMS_DPRO_LITE)

#elif defined(TMS) && defined(TMS_DPRO)

#else

#if 0
	printf( "    ################  TARGET_NAME  '%s'\n", TARGET_NAME );
	printf( "    ################  BuildId.Ptr  '%s'\n", BuildId.Pointer() );
#endif

    // Ev_exec stuff goes here
    if (strcmp(TARGET_NAME, BuildId.Pointer()) != 0)
        {
        // warn that build id's don't match
        char my_err[1024];
        sprintf(my_err, "Build id mismatch:\n\t    DPRO --> %s\n\tenVision --> %s",
                BuildId.Pointer(), BUILD_ID);
        tr_error_handler( ERR_ADVISORY, SYSTEM_CONFIG, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, my_err );
        }
#endif
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_FillPatternFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_FillPatternFPacket::
evt_DPRO_FillPatternFPacket( unsigned long fill_start, unsigned long fill_len,
                             ev_DPRO_CPMControl fill_control, int fill_data ) :
    evt_DPRO_FunctionPacket( FPID_DPRO_FillPattern ), FillStart(htonl( fill_start ) ),
    FillLen(htonl( fill_len ) ), FillData(htonl( fill_data ) )
    {
		FillControl = (ev_DPRO_CPMControl)(htonl( fill_control ));
    }


void evt_DPRO_FillPatternFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO)
        if( dpro_function_debug )
            {
            printf("Fill: (0x%08X)\n\tStart: 0x%08X\n\tLen:   %10d\n\tCntrl: 0x%08X\n\t"
                   "Data:  0x%08X\n\n", this, ntohl( FillStart ), ntohl( FillLen ), ntohl( FillControl ), ntohl( FillData ));
            }

        FillPattern(ntohl( FillStart ), ntohl( FillLen ), 
				(ev_DPRO_CPMControl)ntohl( FillControl ), ntohl( FillData ));
#else
        if( dpro_function_debug )
            {
            printf("Fill: (0x%08X)\n\t(No action)\n\n", this);
            }
#endif
        }
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_StuffPatternFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_StuffPatternFPacket::
evt_DPRO_StuffPatternFPacket(unsigned long *stuff_addrs, unsigned long stuff_len,
                             ev_DPRO_CPMControl *stuff_ctrls, int *stuff_datas ) :
    evt_DPRO_FunctionPacket( FPID_DPRO_StuffPattern ), StuffLen(stuff_len),
    StuffAddrs(stuff_addrs, stuff_len), StuffCtrls(stuff_ctrls, stuff_len),
    StuffDatas(stuff_datas, stuff_len)
    {
    }


void evt_DPRO_StuffPatternFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO)
        if( dpro_function_debug )
            {
            printf("Stuff (merge): (0x%08X)\n\tIndex   Address    Control      Data\n", this);
            for(int iter=0;iter<StuffLen;iter++)
                {
                printf("\t[%03d] 0x%08X: 0x%08X-0x%08X\n", iter, StuffAddrs[iter],
                       StuffCtrls[iter], StuffDatas[iter] );
                }
            printf("\n");
            }
        MergePattern( StuffAddrs, StuffLen, StuffCtrls, StuffDatas);
#else
        if( dpro_function_debug )
            {
            printf("Stuff: (0x%08X)\n\t(No action)\n\n", this);
            }
#endif
        }
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_ReadPatternFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_ReadPatternFPacket::
evt_DPRO_ReadPatternFPacket(int *block, unsigned long start, 
                            unsigned long len, boolean is_control) :
    evt_DPRO_FunctionPacket( FPID_DPRO_ReadPattern ), ReadBlock( block ),
    ReadStart(htonl( start ) ), ReadLen(htonl( len ) ), ReadIsCtrl(htonl( is_control ) )
    {
    }


void evt_DPRO_ReadPatternFPacket::
#if defined(TMS) && defined(TMS_DPRO) || defined(TMS_TEST)
Execute(evt_TMSActionPacket &reply_packet)
#else
Execute(evt_TMSActionPacket &)
#endif
    {
#if defined(TMS) && defined(TMS_DPRO)
    int *reply = new int[ntohl( ReadLen )];
    ReadPattern(reply, ntohl( ReadStart ), ntohl( ReadLen ), ntohl( ReadIsCtrl ));
    
    if( dpro_function_debug )
        {
        printf("Read: (0x%08X)\n\t  Address    %s\n", this, ntohl( ReadIsCtrl ) ? "Control" : " Data" );
        for(int iter=0;iter<ntohl( ReadLen );iter++)
            {
            printf("\t0x%08X: 0x%08X\n", ntohl( ReadStart ) + iter, reply[iter]);
            }
        printf("\n");
        }
    
    reply_packet.Add(evt_DPRO_ReadReplyPatternFPacket(ReadBlock, reply, ntohl( ReadLen )));

    delete [] reply;

#elif defined(TMS_TEST)
    if( dpro_function_debug )
        {
        printf("Read: (0x%08X)\n\tReply!\n\n", this);
        }
    reply_packet.Add( evt_TMS_ErrorFPacket( TMS_EL_Warning, TMS_EC_Unimplemented,
                                            "This is not really the DPRO, therefore we have no real data."));
#else
    if(dpro_function_debug)
        {
        printf("Read: (0x%08X)\n\t(No action)\n\n", this);
        }
#endif
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_ReadReplyPatternFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_ReadReplyPatternFPacket::
evt_DPRO_ReadReplyPatternFPacket(int *block, int *reply, unsigned long len) :
    evt_DPRO_FunctionPacket( FPID_DPRO_ReadReplyPattern ), ReadBlock(block),
    ReadReply(reply, len)
    {
    }


void evt_DPRO_ReadReplyPatternFPacket::
Execute(evt_TMSActionPacket &)
    {
#if defined(TMS) && defined(TMS_DPRO)
    if( dpro_function_debug )
        {
        printf("ReadReply: (0x%08X)\n\t(No action)\n\n", this);
        }
#else
    memcpy(ReadBlock, ReadReply, ReadReply.Length() * sizeof(int));
    
    if(dpro_function_debug)
        {
        printf("ReadReply: (0x%08X)\n\tCopied to 0x%08X\n\t  Address    Reply\n", this, ReadBlock );
        for(int iter=0;iter<ReadReply.Length();iter++)
            {
            printf("\t+0x%07X: 0x%08X\n", iter, ReadBlock[iter]);
            }
        printf("\n");
        }
#endif
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_SetupFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_SetupFPacket::
evt_DPRO_SetupFPacket(int rel_handle, char *measure, int site,
                      ev_DPRO_CollectMode comode, ev_DPRO_CaptureMode camode,
                      ev_DPRO_CaptureSpeed caspeed, int str_inst, int samples, boolean histogram,
                      int word_size, int el_handle, int bs_handle, int *channels, int num_channels, char *calc) :
    evt_DPRO_FunctionPacket( FPID_DPRO_Setup ), SetupRelHandle( rel_handle ),
    SetupMeasure( measure ), SetupSite( site ), SetupColMode( comode ),
    SetupCapMode( camode ), SetupCapSpeed( caspeed ), SetupStrInst( str_inst ),
    SetupSamples( samples ), SetupHistogram( histogram ),
    SetupWordSize( word_size ), SetupELHandle( el_handle ), SetupBSHandle( bs_handle ),
    SetupChannels( channels, num_channels ), CalcReference ( calc )
    {
    }


void evt_DPRO_SetupFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO) && defined(TMS_DPRO_LITE)
        // Debug information
        if( dpro_function_debug )
            {
            printf("Setup: (0x%08X)\n"
                   "\tMeasure: %s\n\tSite:    %d\n\tColMode: %d\n\tCapMode: %d\n"
                   "\tSpeed:   %d\n\tStream:  0x%x\n\tSamples: %d\n\tHistogram: %d"
                   "\n\tHandle:  0x%08X\n\tCalc:    %s\n\tChans:   ",
                   this, (char*) SetupMeasure, SetupSite, SetupColMode, SetupCapMode,
                   SetupCapSpeed, SetupStrInst, SetupSamples, SetupHistogram,
                   SetupELHandle, SetupBSHandle,EV_NS( (char*) CalcReference ) );

            for(int iter=0;iter<SetupChannels.Length();iter++)
                {
                printf("%d ", SetupChannels[iter]);
                }

            printf("\n");
            }

        // We're a new setup, create a new cache entry 
        evRegCache cache;

        // Create the cache entries
        AppendSetupCacheEntry(cache, SetupStrInst, SetupCapMode, SetupColMode,
                              SetupCapSpeed, SetupChannels, SetupWordSize );

        // Get the proper Setup entry
        DPROSetupCacheEntry &ent = TMSContext.ContextExtension().SetupCache().
            GetEntry(SetupRelHandle, SetupELHandle, SetupBSHandle, SetupStrInst);

        TMSContext.Module().ModuleExtension().SetSetupReloadID(SetupRelHandle);

        // Fill out the entry
        ent.RegisterCache() = cache;
        ent.SetData(SetupMeasure, SetupStrInst, CalcReference, SetupELHandle,
                    SetupBSHandle, SetupSite, SetupSamples, SetupHistogram);

        if( dpro_function_debug )
            {
            // Info
            printf("\t(Adding Setup Cache entry for %d[%08X/%08X:%d])\n", SetupRelHandle,
                   SetupELHandle, SetupBSHandle, SetupStrInst);

            // Show the cache entry
            ent.RegisterCache().Dump(); 
            }

#elif defined(TMS) && defined(TMS_DPRO)

#else

#endif
        }
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_ReloadSetupFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_ReloadSetupFPacket::
evt_DPRO_ReloadSetupFPacket(int rel_handle) :
    evt_DPRO_FunctionPacket( FPID_DPRO_ReloadSetup ), SetupRelHandle( rel_handle )
    {
    }


void evt_DPRO_ReloadSetupFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO) && defined(TMS_DPRO_LITE)
        // if this is a command to zap the previous setup, the 1's complement
        // of the reload handle will be passed in.
        if ( SetupRelHandle < 0 )
            {
            int actual_handle = ~SetupRelHandle;
        
            if( dpro_function_debug )
                {
                printf("ReloadSetup (0x%08X)\n\tZap[%d]\n", this, actual_handle );
                }

            if( TMSContext.ContextExtension().SetupCache().FindTable(actual_handle) )
                {
                // Zap the contents, ready for new set of setups
                TMSContext.ContextExtension().SetupCache().RemoveTable(actual_handle);
                }

            TMSContext.Module().ModuleExtension().SetSetupReloadID(SetupRelHandle);
            TMSContext.Module().ModuleExtension().RemoveAllLowlevelTables();

            }
        else
            {
            // Do caching and if we're cached, just play back the cache.  (We don't complain
            //   if we don't have it, this lets us safely  broadcast to all the boards)
            if( TMSContext.ContextExtension().SetupCache().FindTable(SetupRelHandle) )
                {
                // For debug
                if( dpro_function_debug )
                    {
                    printf("ReloadSetup (0x%08X)\n\tReload[%d]\n", this,
                           SetupRelHandle);
                    }

                // Execute the cache
                TMSContext.ContextExtension().SetupCache().Execute(SetupRelHandle);

                // set reload ID
                TMSContext.Module().ModuleExtension().SetSetupReloadID(SetupRelHandle);
                        
                // Build the low level tables
                TMSContext.Module().ModuleExtension().BuildLowlevelTables();
                return;   
                }
            }
#elif defined(TMS) && defined(TMS_DPRO)

#else

#endif
        }
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_CreateReloadFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_CreateReloadFPacket::
evt_DPRO_CreateReloadFPacket(int reload_id, int start_loc, int num_vecs, boolean internal) :
    evt_DPRO_FunctionPacket( FPID_DPRO_CreateReload ), ReloadId( htonl( reload_id ) ),
    Start ( htonl( start_loc ) ), NumVecs ( htonl( num_vecs ) ), InternalLogic ( htonl( internal ) )
    {
    }


void evt_DPRO_CreateReloadFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO) && defined(TMS_DPRO_LITE)
        if( dpro_function_debug )
            {
            printf("CreatePatternReload (0x%08X)\n\tReloadId %d\n\tStartAt %d\n\tNumVecs %d\n", 
                   this, ntohl( ReloadId ), ntohl( Start ), ntohl( NumVecs ) );
            }
    
        evt_CreatePatternReload ( ntohl( ReloadId ), ntohl( Start ), ntohl( NumVecs ), ntohl( InternalLogic ) );

#elif defined(TMS) && defined(TMS_DPRO)

#else

#endif
        }
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_DeleteReloadFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_DeleteReloadFPacket::
evt_DPRO_DeleteReloadFPacket(int reload_id ) :
    evt_DPRO_FunctionPacket( FPID_DPRO_DeleteReload ), ReloadId( htonl( reload_id ) )
    {
    }


void evt_DPRO_DeleteReloadFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO) && defined(TMS_DPRO_LITE)
        if( dpro_function_debug )
            {
            printf("DeletePatternReload (0x%08X)\n\tReloadId %d\n", this, ntohl( ReloadId ) );
            }
    
        evt_DeletePatternReload ( ntohl( ReloadId ) );

#elif defined(TMS) && defined(TMS_DPRO)

#else

#endif
        }
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_UpdateReloadFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_UpdateReloadFPacket::
evt_DPRO_UpdateReloadFPacket(int reload_id ) :
    evt_DPRO_FunctionPacket( FPID_DPRO_UpdateReload ), ReloadId( htonl( reload_id ) )
    {
    }


void evt_DPRO_UpdateReloadFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO) && defined(TMS_DPRO_LITE)

        if( dpro_function_debug )
            {
            printf("UpdatePatternReload (0x%08X)\n\tReloadId %d\n", this, ntohl( ReloadId ) );
            }
    
        evt_UpdatePatternReload ( ntohl( ReloadId ) );

#elif defined(TMS) && defined(TMS_DPRO)

#else

#endif
        }
    }


// -----------------------------------------------------------------------------------
// evt_DPRO_ActivateReloadFPacket
// -----------------------------------------------------------------------------------

evt_DPRO_ActivateReloadFPacket::
evt_DPRO_ActivateReloadFPacket(int reload_id) :
    evt_DPRO_FunctionPacket( FPID_DPRO_ActivateReload ), ReloadId( htonl( reload_id ) )
    {
    }


void evt_DPRO_ActivateReloadFPacket::
Execute(evt_TMSActionPacket &)
    {
    if (!dspRcvMode)  // only run this command for old functionality mode
        {
#if defined(TMS) && defined(TMS_DPRO) && defined(TMS_DPRO_LITE)

        if( dpro_function_debug )
            {
            printf("ActivatePatternReload (0x%08X)\n\tReloadId %d\n", this, ntohl( ReloadId ) );
            }
    
        evt_ActivatePatternReload ( ntohl( ReloadId ) );

#elif defined(TMS) && defined(TMS_DPRO)

#else

#endif
        }
    }

