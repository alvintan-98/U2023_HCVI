/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96VirtualPinmapRT - low level RT library methods.
 *
 *  @author Gary L. Schaps
 *  @version 29Nov04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   8/11/04	0.1		gschaps		created	
 *
 *  **********************************************************************
 */
//##ModelId=418ACA3E03E0
#include "CSCRT_DPIN96VirtualPinmapRT.h"


DPIN96VirtualPinmapRT::DPIN96VirtualPinmapRT(DPIN96ReaderWriterRT *pReaderWriter) :
    m_pReaderWriter(pReaderWriter)
{
}

//##ModelId=418ACA3F000B
DPIN96VirtualPinmapRT::~DPIN96VirtualPinmapRT()
{

}

//##ModelId=418ACA3F0015
STATUS
DPIN96VirtualPinmapRT::vp_set_vp(unsigned int vp)
{
    if (!is_valid_value(vp, S_VPRAM - 1, "vp", "vp_set_vp"))
        return ERROR;
    if (!m_pReaderWriter){
        CSCErrorInvalidParam e("DPIN96VirtualPinmapRT::vp_set_vp() - NULL ReaderWriter.");
        e.setFormattedMessage(e.getFormat(), " NULL ReaderWriter.");
        THROW_FORMAT(e);
    }
    m_pReaderWriter->K2write(OMNI, R_CHAN_REG, vp);

    if (m_bTesterMapped)
        g_rwi_chnls_active = vp!=RT_VP_NULL;
    else
        g_rwi_chnls_active = false;

    return OK;
}

//##ModelId=418ACA3F0017
STATUS
DPIN96VirtualPinmapRT::pg_set_null_vp(void)
{
    return (vp_set_vp(RT_VP_NULL));
}

//##ModelId=418ACA3F0033
STATUS 
DPIN96VirtualPinmapRT::vp_set_vp_map(unsigned int vp, unsigned int *pinlist)
{
    if (!is_valid_set_vp_map(vp, pinlist, "vp_set_vp_map"))
       return ERROR;

    /* load Omni VP MAP */
    set_omni_vp_map(vp, pinlist);

    /* load ANC VP MAP */
    /* lisa
    _set_anc_vp_map(vp, pinlist);
    */
    return OK;
}

//##ModelId=418ACA3F001F
bool
DPIN96VirtualPinmapRT::is_valid_set_vp_map(unsigned int vp, unsigned int *pinlist, const char *funcName)
{
    unsigned int i;

    if (!is_valid_value(vp, S_VPRAM - 1, "vp", funcName))
        return FALSE;
    if (is_null_pointer(pinlist, "pinlist", funcName))
        return FALSE;
    if (!is_valid_value(pinlist[0], m_iNChnl+m_iNUtchnl, "pinlist[0]", funcName))
        return FALSE;
    for (i = 0; i < pinlist[0]; i++) {
        if (!is_valid_chnl(pinlist[i+1], "pinlist", funcName))
            return FALSE;
    }
    return TRUE;
}

//##ModelId=418ACA3F003D
void
DPIN96VirtualPinmapRT::set_omni_vp_map(unsigned int vp, unsigned int *pinlist)
{
    unsigned int i;
    /* Lisa: 7/16/2004 for multi-DPIN96-board config,
       omni_offset is equal to either OMNI0 or OMNI1
    */
    unsigned int omni_offset;
    unsigned int chan;
    unsigned int hi[N_OMNI] = {0};
    unsigned int lo[N_OMNI] = {0};

    for (i = 1; i <= pinlist[0]; i++)
    {
        if (pinlist[i]<RT_VP_UTIL_0)
        {
            /* Lisa: 7/16/2004 multi-DPIN96-board config
               omni_offset = pinlist[i] / N_OMNI_CHNL;
            */
            omni_offset = pinlist[i] / N_OMNI_CHNL % N_OMNI;
            chan = pinlist[i] % N_OMNI_CHNL;
        }
        else
        {
            unsigned int util = pinlist[i]-RT_VP_UTIL_0;
            /* Lisa: 7/16/2004 multi-DPIN96-board config
               omni_offset = util/N_OMNI_UTCHNL;
            */
            omni_offset = util / N_OMNI_UTCHNL% N_OMNI;
            chan = N_OMNI_CHNL + (util%N_OMNI_UTCHNL);
        }
        if (chan < RT_VP_RAM0_WDTH)
            lo[omni_offset] |= 1 << chan;
        else 
            hi[omni_offset] |= 1 << (chan - RT_VP_RAM0_WDTH);
    }

    for (i = 0; i < (unsigned int)m_iNOmni; i++) {
        m_pReaderWriter->K2writeOffset(OMNI0 + i, R_OM_VP_RAM0, vp, lo[i]);
        m_pReaderWriter->K2writeOffset(OMNI0 + i, R_OM_VP_RAM1, vp, hi[i]);
    }
}

// Lisa: 7/20/2004  
// This function sets up the top of OMNI VPRAMs to a diagonal 
// pattern for channel 0 to channel 95 if board_offset is 0, or
// a diagonal pattern for channel 96 to 191 if board_offset is 1,
// or a diagonal pattern for channel 192 to 287 if board_offset
// is 2, etc.
//
//##ModelId=418ACA3F0048
STATUS
DPIN96VirtualPinmapRT::vp_init(unsigned int board_offset) 
{
    unsigned int vp;
    unsigned int first_vp_on_this_board; // first normal channel on this board
    unsigned int last_vp_on_this_board; // last normal channel on this board
    int i, idx;
    unsigned int util_list[2];
    unsigned int *pinlist = new unsigned int[N_BOARD_CHNL+N_BOARD_UTCHNL+1];

    if (!pinlist){
        CSCErrorInvalidParam e("DPIN96VirtualPinmapRT::vp_init() - NULL pinlist.");
        e.setFormattedMessage(e.getFormat(), " NULL pinlist.");
        THROW_FORMAT(e);
    }
    /*
     * NULL vpin. After initialization select it to
     * optimize hardware access.
     */
    vp_clear(RT_VP_NULL, RT_VP_NULL);
    vp_set_vp(RT_VP_NULL);

    /* Channel diagonal */
    pinlist[0]=1;
    first_vp_on_this_board = board_offset * m_iNBoardChnl;
    last_vp_on_this_board = (board_offset + 1) * m_iNBoardChnl - 1;
    vp_clear(0, last_vp_on_this_board);
    for ( vp = first_vp_on_this_board; vp <= last_vp_on_this_board ; vp++ )
    {
        pinlist[1]=vp;
        vp_set_vp_map(vp, pinlist);
    }
    if ( g_tester_mapped ) {
        vp_clear(last_vp_on_this_board+1, RT_VP_NULL-1);
        vp_clear(RT_VP_NULL+1, S_OM_VP_RAM0-1);
    }

    /* ALL channels including utility channels 0&1*/
    pinlist[0] = m_iNBoardChnl;
    for (i=0; i<m_iNBoardChnl; i++)
        pinlist[i+1] = i + first_vp_on_this_board;
    for (i=0; i<m_iNOmni*N_OMNI_UTCHNL; i++)
        pinlist[m_iNBoardChnl+i+1] = RT_VP_UTIL_0 + board_offset * N_BOARD_UTCHNL + i;
    pinlist[0] += i;
    vp_set_vp_map(RT_VP_SYS_CH, pinlist);

    /* ALL channels excluding utility channels */
    pinlist[0] = m_iNBoardChnl; 
    vp_set_vp_map(RT_VP_ALL_CH, pinlist);

    /*Even channels*/
    idx = 1;
    for (i=0; i<m_iNBoardChnl; i++)
    {
        if ((i+1)&1)
        {
            pinlist[idx] = i + first_vp_on_this_board;
            idx++;
        } 
    }
    pinlist[0] = idx - 1;
    vp_set_vp_map(RT_VP_EVEN_CH, pinlist);

    /*ODD channels*/
    idx = 1;
    for (i=0; i<m_iNBoardChnl; i++)
    {
        if ((i)&1)
        {
            pinlist[idx] = i + first_vp_on_this_board;
            idx++;
        }
    }
    pinlist[0] = idx - 1;
    vp_set_vp_map(RT_VP_ODD_CH, pinlist);

    /* Utility channels*/
    idx = 1;
    util_list[0] = 1;
    for ( vp=RT_VP_UTIL_0; vp< (unsigned int)(RT_VP_UTIL_0+N_OMNI_UTCHNL*m_iNOmni); vp++ )
    {
        util_list[1] = vp + board_offset * N_BOARD_UTCHNL;
        pinlist[idx] = util_list[1];
        idx++;
        vp_set_vp_map(util_list[1], util_list);
    }        
    pinlist[0] = idx - 1;
    vp_set_vp_map(RT_VP_UTIL_ALL, pinlist);

    delete [] pinlist;
    return OK;
}    

//##ModelId=418ACA3F0052
STATUS
DPIN96VirtualPinmapRT::vp_clear(unsigned int first_vp, unsigned int last_vp)
{
    int nElem;
    unsigned int* pZeros;

    if (!is_valid_value(first_vp, S_VPRAM - 1, "first_vp", "rt_vp_clear"))
        return ERROR;
    if (!is_valid_value(last_vp, S_VPRAM - 1, "last_vp", "rt_vp_clear"))
        return ERROR;
    if (first_vp>last_vp)
    {
        unsigned int tmp=first_vp;
        first_vp=last_vp;
        last_vp=tmp;
    }
    nElem = last_vp - first_vp + 1;

    /*
     * Clear the OMNI vp ram
     */
    pZeros = new unsigned int[nElem];
    memset(pZeros, 0, sizeof(unsigned int)*nElem);

    if (!pZeros)
    {
        CSCErrorInvalidParam e("DPIN96VirtualPinmapRT::vp_clear() - out of memory.");
        e.setFormattedMessage(e.getFormat(), " out of memory.");
        THROW_FORMAT(e);
    }
    m_pReaderWriter->K2burstwrite(OMNI,R_OM_VP_RAM0,first_vp,nElem,pZeros);
    m_pReaderWriter->K2burstwrite(OMNI,R_OM_VP_RAM1,first_vp,nElem,pZeros);
    delete[] pZeros;

    return OK;
}

