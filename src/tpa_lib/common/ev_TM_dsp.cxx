
#include <TestProg.hxx>
#include <ev_TM_dsp.hxx>

DSP_LISTS ev_DSP_TM::dsp_lists;
int       ev_DSP_TM::NumberOfPins;

ev_DSP_TM::ev_DSP_TM()
{
    ResetLists();
}


void ev_DSP_TM::ResetLists()
{
    dsp_lists.sms_count = 
    dsp_lists.dighr_count = 
    dsp_lists.dighs_count = 
    dsp_lists.dighsb_count = 
    dsp_lists.awghr_count = 
    dsp_lists.awghs_count = 
    dsp_lists.awghsb_count = 0;
}

//
//	look for redundancy and don't allow it
//
inline	bool IsNewChannel( int chan, unsigned short *dsp_list, unsigned short count )
{
	for ( int idx = 0; idx < count; ++idx )
	{
		if ( chan == dsp_list[ idx ] )
			return false;					//	already exists
	}
	return true;							//	new channel
}


ev_DSP_TM dsp;
