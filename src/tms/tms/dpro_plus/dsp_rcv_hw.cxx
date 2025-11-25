/*
**  dsp_rcv_hw.cxx
**
**  Copyright 6/2001   LTX Corp
**
**  Created by Bryon Daly
**
*/

#if defined(VXWORKS)
#include <vxLib.h>
//#include <taskLib.h>
#include "VxWorks/ppc603/target/mcp750.dpro/evBoardStuff.hxx"
#include "VxWorks/ppc603/target/mcp750.dpro/evClk.hxx"
#endif  /* defined(VXWORKS) */
#include <DPROInterrupt.h>
#include <taskLib.h>
#include <stdio.h>
#include <string.h>
//#include <timers.h>
//#include <evAMCC.hxx>
//#include <evClk.hxx>
//#include <usrConfig.h>
//#include <loadLib.h>
//#include <stdlib.h>
//#include <string.h>
//#include <ctype.h>
//#include <time.h>
//#include <errno.h>
//#include <math.h>
//#include <sys/types.h>

//#define DEBUG_CAPT_MSG
//#define DEBUG_TASK_MSG

#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/TMSContext.hxx>
#include "DPROGlue.hxx"
#include "DPRO_lite.hxx"
#include <tms/dsp_supp_compiler.h>
#include <tms/dpro_compiler.h>
#include "dsp_rcv_capture.hxx"
#include "dsp_rcv_hw.hxx"
#include "dsp_rcv_task.hxx"


/*-h- void dspHugoDownLoad(PtrCaptObj pCapt)
**
*/
void dspHugoDownLoad(PtrCaptObj pCapt)
    {
    UINT32 *srcptr, *destptr, *endptr;
    UINT32 *srcptr2, *endptr2;;
    UINT32 amount_to_copy;
    UINT32 capture_size;
    //double start_time, stop_time;

    DBG_CAPT(printf("\ndspHugoDownLoad called\n"));

    if (pCapt == (PtrCaptObj)NULL)
        {
        sprintf(fault_msg, "INTERNAL ERROR: null capture object passed to dspHugoDownLoad!   (dpro%d)\n", dpro_bank);
        printf("%s", fault_msg);
        dsp_rcv_fault = TRUE;
        dsp_rcv_fault_code = EV_DSP_RCV_INTERNAL_ERR;
        return;
        }

    int Adrc = pCapt->address_cont;
    int datac = pCapt->data_cont;
    unsigned long *offset = pCapt->memory_address;
    UINT32 dsize = pCapt->download_length;

    DBG_CAPT(printf("dspHugoDownLoad: PG: %s   Capture name: %s   site: %d   meas mode: %d\n",
                    pCapt->pPG->name, pCapt->name, pCapt->site, pCapt->measMode ));

    // Adrc coming in should be either DPRO_ADRC_A (A0) or DPRO_ADRC_B (B0)
    if ((Adrc >= 4) || (Adrc < 0))
        {
        sprintf(fault_msg, "INTERNAL ERROR: invalid address_cont (%d) in capture %s   (dpro%d)\n",
                Adrc, pCapt->name, dpro_bank);
        printf("%s", fault_msg);
        dsp_rcv_fault = TRUE;
        dsp_rcv_fault_code = EV_DSP_RCV_INTERNAL_ERR;
        return;
        }

    if (!pCapt->histogram)  // if not a histogram
        {
        UINT32 BusyStatus = *(evADRCADDR(Adrc, 0x104));
        // local_evTimeEnd = evGetClk();
        UINT32 IsBusy = BusyStatus & (datac ? 0x040000 : 0x020000);

        //printf("IsBusy = 0x%x Adrc = %d (%x) datac = %d offset = 0x%x size = 0x%x\n"
        //       "Busy Status = 0x%x other Busy Status = 0x%x\n", IsBusy, Adrc,
        //       evADRCADDR(Adrc, 0x104), datac, offset[(IsBusy ? 1 : 0)], dsize,
        //       BusyStatus, *(evADRCADDR(Adrc + 1, 0x104)));
        int adrc = Adrc + (IsBusy ? 1 : 0);
        srcptr  = evMMEMADDR(adrc, datac, offset[(IsBusy ? 1 : 0)]);
        srcptr2 = (UINT32 *)(( pCapt->measMode == DPRO_DVM_Mux ) ? ((UINT32)(srcptr) | 0x4000000) : 0);

        capture_size = (IsBusy ? *(evADRCADDR(Adrc, 0xc8)) : *(evADRCADDR(Adrc, 0xc4)));
        }
    else    // if it is a histogram
        {
        // Is data in the main or alternate bank?   (ie: A0 (main) or A1 (alt))
        int adrc = Adrc + ((pCapt->alt_bank) ? 1 : 0);
        //printf("old Adrc 0x%x   new adrc 0x%x   (alt_bank = %d)\n", Adrc, adrc,
        //       pCapt->alt_bank);

        //UINT32 MainBusyStatus = *(evADRCADDR(Adrc, 0x104));
        //UINT32 AltBusyStatus = *(evADRCADDR(Adrc+1, 0x104));
        // local_evTimeEnd = evGetClk();
        //UINT32 MainIsBusy = MainBusyStatus & (datac ? 0x040000 : 0x020000);
        //UINT32 AltIsBusy = AltBusyStatus & (datac ? 0x040000 : 0x020000);
        //printf("MBStat 0x%x   ABStat 0x%d   MIB 0x%x   AIB 0x%x\n",
        //       MainBusyStatus, AltBusyStatus, MainIsBusy, AltIsBusy);
        //printf("adrc = %d  datac = %d  moffset = 0x%x   aoffset = 0x%x  size = 0x%x\n",
        //       adrc, datac, offset[0], offset[1], dsize);

        // Source is based on current adrc (0-3), datac (0-1), and offset[0-1]
        srcptr  = evMMEMADDR(adrc, datac, offset[(pCapt->alt_bank)]);  
        srcptr2 = (UINT32 *)(( pCapt->measMode == DPRO_DVM_Mux ) ? ((UINT32)(srcptr) | 0x4000000) : 0);

        // read capture size from either DATAC00 or DATAC1 on current adrc (0-3)
        capture_size = *(evADRCADDR(adrc, ((datac) ? 0xc8 : 0xc4)));

        // set us to use other bank on next pass
        pCapt->alt_bank = !pCapt->alt_bank;
        //printf("switching banks: alt_bank = %d\n", pCapt->alt_bank);
        }

    // get 4 points for everyone recorded in DVM/Mux mode
    if ( pCapt->measMode == DPRO_DVM_Mux )
        {
        capture_size *= 4;
        }

    //printf("masked Adrc(%d)     c8: 0x%x   c4: 0x%x\n", Adrc,
    //       *(evADRCADDR(Adrc, 0xc8))&0x1FFFF, *(evADRCADDR(Adrc, 0xc4))&0x1FFFF);
    //printf("masked Adrc+1(%d)   c8: 0x%x   c4: 0x%x\n", Adrc+1,
    //       *(evADRCADDR(Adrc+1, 0xc8))&0x1FFFF, *(evADRCADDR(Adrc+1, 0xc4))&0x1FFFF);
    //printf("capture_size = 0x%x  (rem = 0x%x)\n", capture_size, capture_size>>17);
    capture_size &= 0x1FFFF;

    DBG_CAPT(printf("capture_size = %ld\n", capture_size));

    if (pCapt->histogram)
        {
        //printf("**** DPRO Histogram: \n");
        destptr = (UINT32 *)pCapt->pCaptData;  // put histogram directly into data ptr

        if (pCapt->histogram_complete == FALSE)
            {
            // if new samp total will be less than total desired samps
            if ((pCapt->cur_total_samples + capture_size) <= dsize) 
                {
                //printf("    old cur_total_samples = %d\n", pCapt->cur_total_samples);
                amount_to_copy = capture_size;

                // histogram can do many downloads for one histo capture,
                //   so sum up all samples taken
                pCapt->cur_total_samples += amount_to_copy;

                // set flag if we've gotten all the samps we need for this histo
                if (pCapt->cur_total_samples == dsize)
                    {
                    pCapt->histogram_complete = TRUE;
                    //printf("    all histogram samples completed, reseting cur_total_samples\n");
                    pCapt->cur_total_samples = 0;
                    }
                else
                    {
                    //printf("    new cur_total_samples = %d\n", pCapt->cur_total_samples);
                    }
                }
            else  // else we've taken more samples than were asked for
                {
                //printf("    old cur_total_samples = %d\n", pCapt->cur_total_samples);
                // copy only enough samps to fill requested amount
                amount_to_copy = (dsize - pCapt->cur_total_samples);
                // set flag if we've gotten all the samps we need for this histo
                pCapt->histogram_complete = TRUE;
                pCapt->cur_total_samples = 0;
                //printf("    all histogram samples completed, reseting cur_total_samples\n");
                }
            }
        else
            {
            // we're already done
            amount_to_copy = 0;
            pCapt->cur_total_samples = 0;
            //printf("    histogram already completed\n");
            }
        }
    else  // else a regular capture
        {
        //printf("**** DPRO Capture: \n");

        // There's a design flaw that if we capture exactly 128K points,
        // (ie: filling the memory completely, the counter wraps to 0,
        // which is indistinguishable from having captured 0 data.
        // the old driver code ignored this count and just grabbed
        // however much data the sample size specified, so users
        // often set 128K as their sample size and it worked, so we
        // must support this for back compatibility.
        if (capture_size == 0)
            capture_size = 0x20000;

        destptr = (UINT32 *)pCapt->pCaptData;  // copy data to variable location

        // Fixing this again - new software, time to fix the old bugs
        // copy lesser of requested sample size and actual num of samples captured
        // Note: the old dpro_lite software just copied out all data requested,
        // regardless of how much was actually captured.  We have fixed this.
        // Also, if dsize == 0, the user has specified to take however much data
        // has been collected, so we use capture_size in that case also.
        //amount_to_copy = dsize;  // old way
        amount_to_copy = ((capture_size < dsize) || (dsize == 0)) ? capture_size : dsize;
        //printf("amount_to_copy = %1d\n", amount_to_copy);

        // no ruuning total for regular captures
        pCapt->cur_total_samples = amount_to_copy;
        }

    // read size indicates number of samples copied on this download only
    pCapt->read_size = amount_to_copy;

    // optimize a bit and set endptr instead of using a loop counter AND incrementing ptrs
    if ( pCapt->measMode != DPRO_DVM_Mux )
        {
        endptr  = srcptr  + amount_to_copy;
        endptr2 = NULL;
        }
    else
        {   
        // in DVM_Mux mode, there are 4 data points in each capture size
        // 2 in the A side and 2 in the B side
        // adjust for it here
        amount_to_copy /= 4;
        if ( pCapt->captmode == DPRO_Serial )
            {
            endptr  = srcptr  + ( amount_to_copy * pCapt->wordSize );
            endptr2 = srcptr2 + ( amount_to_copy * pCapt->wordSize );
            }
        else
            {
            endptr  = srcptr  + amount_to_copy;
            endptr2 = srcptr2 + amount_to_copy;
            }
        }

    /*
    ** UINT32 *myptr =  (UINT32 *)0x28000000;
    ** printf("datamap:");
    ** for (int i = 0; i < 80; i++)
    **     {
    **     if (i & 1)
    **         {
    **         printf("%d %ld ", i, i*1024);
    **         printf("(0x%lx): ", myptr+(i*1024));
    **         }
    **     else
    **         {
    **         printf("\n%ld ", i*1024);
    **         printf("(0x%lx): ", myptr+(i*1024));
    **         }
    **     for (int j = 0; j < 4; j++)
    **         {
    **         printf("%08x ", *(myptr+(i*1024)+(j*256)));
    **         }
    **     }
    ** printf("\n\n");
    */

    DBG_CAPT(printf("Reading %d words from src %0#10X to dst %0#10X  (endptr %0#10x)"
                    "  (running total %d)\n", amount_to_copy, (UINT32)srcptr,
                    (UINT32)destptr, (UINT32)endptr, pCapt->cur_total_samples));
    //printf("Reading %d words from src 0x%08X to dst 0x%08X  (endptr 0x%08x)"
    //       "  (running total %d)\n", amount_to_copy, (UINT32)srcptr,
    //       (UINT32)destptr, (UINT32)endptr, pCapt->cur_total_samples);
    DBG_CAPT(if ( pCapt->measMode == DPRO_DVM_Mux )
              printf("\t\t DVM Mode src2 at %0#10x (endptr2 %0#10x)\n",
                     (UINT32)srcptr2, (UINT32)endptr2 ));

    if (pCapt->histogram)
        {
        // do on-the-fly histogram instead of copying data to a buffer first
        if ((srcptr != NULL) && (destptr != NULL))
            {
            int ct;
            //UINT32 *dbgptr = srcptr;
            //printf("hist data:\n");
            //start_time = evGetClk();
            if ( pCapt->measMode != DPRO_DVM_Mux ) 
                {
                for(; srcptr < endptr;)
                    {
                    //dbgptr = srcptr;
                    destptr[(*srcptr++&0x3FFFF)]++;  // increment dest count for value in src 
                    /*
                    **    if (ct <= 20)
                    **    {
                    **    printf("%04x:%d  ", *dbgptr&0x3FFFF, destptr[(*dbgptr&0x3FFFF)]);
                    **    if (!(ct % 8))
                    **    printf("\n");
                    **   *dbgptr = 0;  // clear out data so we can make sure not re-reading it next pass 
                    **    ct++;
                    **    }
                    */
                    }
                //stop_time = evGetClk();
                //printf("\n");
                //printf("histo time = %g\n", stop_time - start_time);
                }
            else
                {
#ifdef DEBUG_CAPT_MSG
                printf( "DVM/Mux mode : %s mode, %s first order and wordsize %d\n", 
                        ( pCapt->captmode == DPRO_Serial ) ? "Serial" : "Parallel", 
                        ( pCapt->bitorder == DPRO_LSB_First ) ? "LSB" : "MSB", pCapt->wordSize );
#endif /* DEBUG_CAPT_MSG */
                //start_time = evGetClk();
                if ( pCapt->captmode == DPRO_Serial )
                    {
                    // alas, in DVM/Mux mode, the serializer doesn't work for us
                    // serial DVM/Mux mode looks like a 2 pin parallel capture
                    // so we need to do the serial to parallel capture ourselves :-(

                    UINT32  wordNum = 0;
                    UINT32  nbit;
                    UINT32  tempVal;
                    UINT32  initBitPos;
                    UINT32  bitPos;

                    if ( pCapt->bitorder == DPRO_LSB_First ) 
                        initBitPos = 1;
                    else
                        initBitPos = 1 << ( pCapt->wordSize - 1 );
                    for  ( ct = 0, tempVal = 0; (srcptr < endptr) && (srcptr2 < endptr2); )
                        {
                        tempVal = 0;
                        bitPos = initBitPos;
                        for ( nbit = 0; nbit < pCapt->wordSize; ++nbit, ++ct )
                            {
                            switch ( ct % 4 ) 
                                {
                                case 0 :
                                    if ( *srcptr & 1 )
                                        tempVal |= bitPos;
                                    break;  
                                case 1 :
                                    if ( *srcptr & 2 )
                                        tempVal |= bitPos;
                                    ++srcptr;
                                    break;  
                                case 2 :
                                    if ( *srcptr2 & 1 )
                                        tempVal |= bitPos;
                                    break;  
                                case 3 :
                                    if ( *srcptr2 & 2 )
                                        tempVal |= bitPos;
                                    ++srcptr2;
                                    break;  
                                }
                            if ( pCapt->bitorder == DPRO_LSB_First ) 
                                bitPos <<= 1;
                            else
                                bitPos >>= 1;
                            }
#ifdef DEBUG_CAPT_MSG
                        if (wordNum < 16)
                            {
                            printf( "\t%4X\n", tempVal );
                            }
#endif /* DEBUG_CAPT_MSG */
                        destptr[ tempVal ]++;
                        ++wordNum;
                        }
                    }
                else
                    {
                    UINT32  mask1 = 1;
                    UINT32  mask2 = 0;
                    UINT32   val1 = 0;
                    UINT32   val2 = 0;
        
                    for ( ct = 1; ct < pCapt->wordSize; ct++ )
                        {
                        mask1 <<= 1;
                        mask1 |= 1;
                        }
                    mask2 = mask1 << pCapt->wordSize;

                    for  ( ct = 0; (srcptr < endptr) && (srcptr2 < endptr2); ++ct )
                        {
                        if ( srcptr < endptr )
                            {
                            val1 = *srcptr & mask1;
                            val2 = (*srcptr & mask2) >> pCapt->wordSize;
#ifdef DEBUG_CAPT_MSG
                            if (ct <= 16)
                                {
                                printf( "\t%4X    %4X    ", val1, val2 );
                                }
#endif /* DEBUG_CAPT_MSG */
                            destptr[ val1 ]++;
                            destptr[ val2 ]++;
                            srcptr++;
                            }
                        if ( srcptr2 < endptr2 )
                            {
                            val1 = *srcptr2 & mask1;
                            val2 = (*srcptr2 & mask2) >> pCapt->wordSize;
#ifdef DEBUG_CAPT_MSG
                            if (ct <= 16)
                                {
                                printf( "%4X    %4X\n", val1, val2 );
                                }
#endif /* DEBUG_CAPT_MSG */
                            destptr[ val1 ]++;
                            destptr[ val2 ]++;
                            srcptr2++;
                            }
                        }
                    }
                //stop_time = evGetClk();
                //printf("capture time = %g\n", stop_time - start_time);
                }
            }
        else
            {
            sprintf(fault_msg, "INTERNAL ERROR: null source or destination pointer: "
                    "0x%08x   0x%08x   (dpro%d)\n",
                    srcptr, destptr, dpro_bank);
            printf("%s", fault_msg);
            dsp_rcv_fault = TRUE;
            dsp_rcv_fault_code = EV_DSP_RCV_INTERNAL_ERR;
            return;
            }
        }
    else if ((srcptr != NULL) && (destptr != NULL))
        {
        int ct = 1;
        //start_time = evGetClk();
        if ( pCapt->measMode != DPRO_DVM_Mux ) 
            {
#ifdef DEBUG_CAPT_MSG
            printf("\ndata:\n");
#endif /* DEBUG_CAPT_MSG */
            for(srcptr; srcptr < endptr;)
                {
#ifdef DEBUG_CAPT_MSG
                if (ct <= 16)
                    {
                    printf("%08x ", *srcptr);
                    if (!(ct++ % 8))
                        printf("\n");
                    }
#endif /* DEBUG_CAPT_MSG */
                *destptr++ = *srcptr++;
                }
            }
        else
            {
#ifdef DEBUG_CAPT_MSG
            printf("DVM/Mux mode : %s mode, %s first order and wordsize %d\n", 
                   ( pCapt->captmode == DPRO_Serial ) ? "Serial" : "Parallel", 
                   ( pCapt->bitorder == DPRO_LSB_First ) ? "LSB" : "MSB", pCapt->wordSize);
            printf("\ndata:\n");
#endif /* DEBUG_CAPT_MSG */
            //start_time = evGetClk();
            if ( pCapt->captmode == DPRO_Serial )
                {
                // alas, in DVM/Mux mode, the serializer doesn't work for us
                // serial DVM/Mux mode looks like a 2 pin parallel capture
                // so we need to do the serial to parallel capture ourselves :-(

                UINT32  wordNum = 0;
                UINT32  nbit;
                UINT32  tempVal;
                UINT32  initBitPos;
                UINT32  bitPos;

                if ( pCapt->bitorder == DPRO_LSB_First ) 
                    initBitPos = 1;
                else
                    initBitPos = 1 << ( pCapt->wordSize - 1 );
                for  ( ct = 0, tempVal = 0; (srcptr < endptr) && (srcptr2 < endptr2); )
                    {
                    tempVal = 0;
                    bitPos = initBitPos;
                    for ( nbit = 0; nbit < pCapt->wordSize; ++nbit, ++ct )
                        {
                        switch ( ct % 4 ) 
                            {
                            case 0 :
                                if ( *srcptr & 1 )
                                    tempVal |= bitPos;
                                break;  
                            case 1 :
                                if ( *srcptr & 2 )
                                    tempVal |= bitPos;
                                ++srcptr;
                                break;  
                            case 2 :
                                if ( *srcptr2 & 1 )
                                    tempVal |= bitPos;
                                break;  
                            case 3 :
                                if ( *srcptr2 & 2 )
                                    tempVal |= bitPos;
                                ++srcptr2;
                                break;  
                            }
                        if ( pCapt->bitorder == DPRO_LSB_First ) 
                            bitPos <<= 1;
                        else
                            bitPos >>= 1;
                        }
#ifdef DEBUG_CAPT_MSG
                    if (wordNum < 16)
                        {
                        printf( "\t%4X\n", tempVal );
                        }
#endif /* DEBUG_CAPT_MSG */
                    *destptr++ = tempVal;
                    ++wordNum;
                    }
                }
            else
                {
                UINT32  mask1 = 1;
                UINT32  mask2 = 0;
                UINT32   val1 = 0;
                UINT32   val2 = 0;
        
                for ( ct = 1; ct < pCapt->wordSize; ct++ )
                    {
                    mask1 <<= 1;
                    mask1 |= 1;
                    }
                mask2 = mask1 << pCapt->wordSize;

#ifdef DEBUG_CAPT_MSG
                printf(" mask2  %0#4x  mask1 %0#4x  :  srcptr %8X  srcptr2  %8X\n",
                       mask2, mask1, srcptr, srcptr2);
#endif /* DEBUG_CAPT_MSG */

                for  ( ct = 0; (srcptr < endptr) && (srcptr2 < endptr2); ++ct )
                    {
                    if ( srcptr < endptr )
                        {
                        val1 = *srcptr & mask1;
                        val2 = (*srcptr & mask2) >> pCapt->wordSize;
#ifdef DEBUG_CAPT_MSG
                        if (ct <= 16)
                            {
#if 0
                            printf( "\t<%0#8X:%0#8x>  %4X  %4X  ||", srcptr, *srcptr, val1, val2 );
#else
                            printf( "\t %4X  %4X", val1, val2 );
#endif
                            }
#endif /* DEBUG_CAPT_MSG */
                        *destptr++ = val1;
                        *destptr++ = val2;
                        srcptr++;
                        }
                    if ( srcptr2 < endptr2 )
                        {
                        val1 = *srcptr2 & mask1;
                        val2 = (*srcptr2 & mask2) >> pCapt->wordSize;
#ifdef DEBUG_CAPT_MSG
                        if (ct <= 16)
                            {
#if 0
                            printf( "  <%0#8X:%0#8x>  %4X  %4X\n", srcptr2, *srcptr2, val1, val2 );
#else
                            printf( "  %4X  %4X\n", val1, val2 );
#endif
                            }
#endif /* DEBUG_CAPT_MSG */
                        *destptr++ = val1;
                        *destptr++ = val2;
                        srcptr2++;
                        }
                    }
                }
            //stop_time = evGetClk();
            //printf("capture time = %g\n", stop_time - start_time);
            DBG_CAPT(printf("\n"));
            }
        }
    else
        {
        sprintf(fault_msg, "INTERNAL ERROR: null source or destination pointer: 0x%08x   0x%08x   (dpro%d)\n",
                srcptr, destptr, dpro_bank);
        printf("%s", fault_msg);
        dsp_rcv_fault = TRUE;
        dsp_rcv_fault_code = EV_DSP_RCV_INTERNAL_ERR;
        return;
        }
    return;
    }


/*-h- void dspHugoProcessDMA(UINT32 val)
**
*/
void dspHugoProcessDMA(UINT32 val)
    {
    char errmsg[300]="";

    DBG_CAPT(printf("dspHugoProcessDMA(0x%lx) called!!!\n", (val & 0x1FFFF)));

    // check to make sure we're not running this accidentally
    if (!dspRcvMode)
        {
        sprintf(fault_msg, "INTERNAL ERROR: dspHugoProcessDMA called while not in dsp_rcv mode   (dpro%d)\n",
                dpro_bank);
        printf("%s", fault_msg);
        dsp_rcv_fault = TRUE;
        dsp_rcv_fault_code = EV_DSP_RCV_INTERNAL_ERR;
        return;
        }

    val &= 0x1FFFF;  // mask off undesired bits

    DBG_CAPT(printf("looking for key 0x%08x\n", val));

    // find key in table that matches the int val
    CPM_KEY *pKey = findCPMKey(val, cur_state.PreparedKeys.KeyHead);

    if (pKey == (CPM_KEY *)NULL)
        {
        sprintf(fault_msg, "ERROR: end capture interrupt generated, but no matching captures found.   (dpro%d)\n",
                dpro_bank);
        printf("%s", fault_msg);
        dsp_rcv_fault = TRUE;
        dsp_rcv_fault_code = EV_DSP_RCV_BAD_CAPTURE;
        return;
        }

    // Go through all capture sites associated with the key we've
    // found, and collect their data
    CAPTURE_SITE *pCS = pKey->CapSiteHead;
    while (pCS != (CAPTURE_SITE *)NULL)
        {
        PtrCaptObj pCapt = pCS->pCapture;

        DBG_CAPT(printf(">>>doing Capture: %s  site %d\n", pCapt->name,
                        pCapt->site));

        dspHugoDownLoad(pCapt);

        pCapt->running = FALSE;
        pCapt->dataCollected = TRUE;

        if (dsp_rcv_fault)
            {
            // bail out of capture processing if we hit an error
            return;
            }

        // for a regular capture, we're supposed to fault if the user got less
        // data than expected. (histograms don't end until they get enough data)
        if (!(pCapt->histogram) && (pCapt->download_length > pCapt->read_size))
            {
            sprintf(fault_msg, "ERROR: Capture: '%s' site %d: expected %d data samples,"
                    " got only %d samples   (dpro%d)\n", pCapt->name, pCapt->site,
                    pCapt->download_length, pCapt->read_size, dpro_bank);
            printf("%s", fault_msg);
            dsp_rcv_fault = TRUE;
            dsp_rcv_fault_code = EV_DSP_RCV_BAD_CAPTURE;
            return;
            }

        pCS = pCS->pNextCapSite;
        }

    // now kick off calcs for capture sites above
    pCS = pKey->CapSiteHead;
    while (pCS != (CAPTURE_SITE *)NULL)
        {
        BOOL valid_calc = FALSE;

        CALC_QUEUE_REQ *pReq = (CALC_QUEUE_REQ *)malloc(sizeof(CALC_QUEUE_REQ));
        if (pReq == (CALC_QUEUE_REQ *)NULL)
            {
            sprintf(fault_msg, "INTERNAL ERROR: failure allocating memory for a CALC_QUEUE_REQ   (dpro%d)\n",
                    dpro_bank);
            printf("%s", fault_msg);
            dsp_rcv_fault = TRUE;
            dsp_rcv_fault_code = EV_DSP_RCV_INTERNAL_ERR;
            return;
            }

        //printf("pin group: '%s'\n", pCS->pCapture->pPG->name);
        GetDproPinGroup(pCS->pCapture->pPG->name);  // sets this PG as current one

        dpro_current_site = pCS->pCapture->site;

        //printf("site: %d\n", dpro_current_site);

        if ((pCS->pCapture->calcName != (char *)NULL) && (*pCS->pCapture->calcName != '\0'))
            {
            DBG_TASK(printf("calc_name = '%s'\n", pCS->pCapture->calcName));
            PtrCalcObj pCalc = GetDproCalcByName(pCS->pCapture->calcName);
            if (pCalc !=  NULL)
                {
                valid_calc = TRUE;
                pReq->pCalc = pCalc;
                }
            else
                {
                valid_calc = FALSE;
                sprintf(fault_msg, "ERROR: Can not execute Calc '%s' for Capture '%s': "
                        "unknown Calc name   (dpro%d)\n", pCS->pCapture->calcName,
                        pCS->pCapture->name, dpro_bank);
                printf("%s", fault_msg);
                dsp_rcv_fault = TRUE;
                dsp_rcv_fault_code = EV_DSP_RCV_BAD_CALC;
                free(pReq);
                return;
                }
            }
        else if (pCS->pCapture->pCalc != (PtrCalcObj)NULL)
            {
            valid_calc = TRUE;
            pReq->pCalc = pCS->pCapture->pCalc;
            }
        else
            {
            DBG_TASK(printf("no calc ptr/name specified\n"));
            valid_calc = FALSE;
            }

        if (valid_calc)
            {
            pReq->pCalc->inProgress = TRUE;
            pReq->pCalc->complete = FALSE;
#ifdef VXWORKS
            DBG_TASK(printf(">>>queueing Capture:calc: %s:%s  site %d\n", pCS->pCapture->name, 
                            pReq->pCalc->name, pCS->pCapture->site));

            if (msgToExecCalcQID)
                {
                //printf("queuing up calc for execution\n");
                if (msgQSend(msgToExecCalcQID, (char *) &(pReq), sizeof(CALC_QUEUE_REQ *),
                             NO_WAIT, MSG_PRI_NORMAL) == ERROR)
                    {
                    sprintf(fault_msg, "ERROR: calc execution dspHugoProcessDMA:msgQSend failed   (dpro%d)\n",
                            dpro_bank);
                    printf("%s", fault_msg);
                    dsp_rcv_fault = TRUE;
                    dsp_rcv_fault_code = EV_DSP_RCV_BAD_CALC;
                    return;
                    }
                }
            else
#endif /* VXWORKS */
                {
                DBG_TASK(printf("executing calc directly\n"));

                BOOL ok = ExecCalcObj(pReq->pCalc);
                if ( !ok )
                    {
                    sprintf(fault_msg, "ERROR: While executing calc %s :\n\t%s   (dpro%d)\n",
                            pReq->pCalc->name, GetDproError(), dpro_bank);
                    printf("%s", fault_msg);
                    dsp_rcv_fault = TRUE;
                    dsp_rcv_fault_code = EV_DSP_RCV_BAD_CALC;

                    pReq->pCalc->inProgress = FALSE;
                    pReq->pCalc->complete = FALSE;
                    free(pReq);
                    return;
                    }
                pReq->pCalc->inProgress = FALSE;
                pReq->pCalc->complete = TRUE;

                free(pReq);
                }
            }
        else  // not a valid calc
            {
            DBG_TASK(printf("No calc to run for Capture '%s' site %d\n", pCS->pCapture->name,
                            pCS->pCapture->site));
            free(pReq);
            }

        pCS =  pCS->pNextCapSite;
        }
    }

