/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.

    File: /vobs/src/rtts/misc/FX1/FX1_ev_hsio_stubs.cxx

    Created:  3/16/2010

    Purpose: TPA stub for Hsio Lapis period/clock setting

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
		16032010 - OC Initial version

   ***************************************************************************** */
#include <etic/FX1_EVe_SerdesUtilities.hxx>

// ---------------------------------------------------------------------------


int32 ev_dcv_hsio_set_lapis_clocks(tr_tpa_number /* tpa_number */, int32 /*pid */,
						void *LapisDataArray, tr_send_block_size/*  ArrayDataSize */ )
{
    //defined in /vobs/src/rtts/oint/FX1/Serdes_ev_timing_oint.cxx
    extern int32 evR_setLapisClocks (const HsioPeriodSettings& settings );
	HsioPeriodSettings* dataStructPtr = (HsioPeriodSettings*) LapisDataArray ;
    int32 status = 0;
    status = evR_setLapisClocks ( *dataStructPtr );

    return (status);
}

// ---------------------------------------------------------------------------

int32 ev_hsio_load_sequence(tr_tpa_number /* tpa_number */, int32 tx_seq, int32 seq_pgid,
			    int32 seq_start_addr, void *data_array, tr_send_block_size data_array_size)
{
    int32 status = 0;
    //tx_seq; // =1 for TX seq download, =0 for RX seq download
    //seq_pgid; // Pgid of pins to load the sequence
    //seq_start_addr; // Start address of the sequence memory load
    int32 num_seq_entries = data_array_size / sizeof (hsio_seq_attr_struct);
    hsio_seq_attr_struct *seq_entries_array = (hsio_seq_attr_struct *)data_array;


    // Call the driver to load 'num_seq_entries' Tx/Rx 'seq_entries_array'
    // in hardware for 'seq_pgid' pins starting at 'seq_start_addr' address.

    // Walk through all the sequence data
    for (int i=0; i < num_seq_entries; ++i) {
	bool lastSeg = (i+1 ==  num_seq_entries) ? true : false;
	bool match = (seq_entries_array[i].match_key_index != -1) ? true : false;
	int32 dataSrcSel = 0x00;	// Only used for TX side, allows unique datasrc / tch.
	int dataSrc = 0x06;		// Hardcoded to "SDRAM" for now.
	//	int dataSrc = seq_entries_array[i].data_source;

	if (tx_seq) {
	    loadTxSegOrdRam(seq_pgid, (seq_start_addr + i),
			    seq_entries_array[i].rpt_cnt,
			    lastSeg, (seq_start_addr + i));

	    loadTxSegDefRam(seq_pgid, (seq_start_addr + i),
			    seq_entries_array[i].waveform_length,
			    seq_entries_array[i].waveform_start_address,
			    seq_entries_array[i].oob,
			    seq_entries_array[i].jitter,
			    seq_entries_array[i].subrate_used,
			    dataSrcSel );

	    loadTxDataSrcRam(seq_pgid, dataSrcSel, dataSrc);

	} else {
	    loadRxSegOrdRam(seq_pgid, (seq_start_addr + i),
			    seq_entries_array[i].rpt_cnt,
			    lastSeg, (seq_start_addr + i));

	    loadRxSegDefRam(seq_pgid, (seq_start_addr + i),
			    seq_entries_array[i].waveform_length,
			    seq_entries_array[i].waveform_start_address,
			    dataSrc, seq_entries_array[i].match_key_index,
			    seq_entries_array[i].sync,
			    seq_entries_array[i].acquire,
			    seq_entries_array[i].track,
			    seq_entries_array[i].subrate_used);

	}
    }

    return (status);

    // Notes:
    // Start_sequence needs to config the sdram for TX or RX acq or RX compare,
    // if we do it in the load_sequence the last loaded sequence will determine
    // the HW use model for all sequencers!
    //
    //
    //
    //


} // ev_hsio_load_sequence ()

// ---------------------------------------------------------------------------
