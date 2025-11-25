/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96PatternGeneratorRT - low level RT library methods.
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
//##ModelId=418ACA3B015A
#include <CSCRT_DPIN96PatternGeneratorRT.h>

DPIN96PatternGeneratorRT::DPIN96PatternGeneratorRT(
    DPIN96ReaderWriterRT *pReaderWriter, DPIN96HistoryRamRT *pHistoryRam,
    DPIN96VirtualPinmapRT* pVPRT, DPIN96PGCommRamRT* pCommRam) :
    m_pReaderWriter(pReaderWriter),
    m_pHistoryRam(pHistoryRam), m_pVPRT(pVPRT), m_pPGCommRam(pCommRam) 
{

}

//##ModelId=418ACA3B016F
DPIN96PatternGeneratorRT::~DPIN96PatternGeneratorRT()
{

}

//##ModelId=418ACA3B0170
STATUS
DPIN96PatternGeneratorRT::pg_init()
{
    //unsigned int dummy;
    unsigned int i;
    unsigned int buf[64];
#if 0 && DEBUG_MODE
    std::cout << "PG Init Start...\n" << std::endl;
#endif

    /*allow emu transfer from omni to emu*/
    m_pReaderWriter->K2write(OMNI, R_PG_EM_ACT0, 0x1);
    m_pReaderWriter->K2write(OMNI, R_PG_EM_ACT1, 0x1);
    m_pReaderWriter->K2write(OMNI, R_PG_EM_ACT2, 0x1);
    m_pReaderWriter->K2write(OMNI, R_PG_EM_ACT3, 0x1);

    /*clear pg history ram*/
    m_pHistoryRam->hist_clear(OMNI);

    /*clear comm ram*/
    //pg_clear_comm_ram(OMNI);
    m_pPGCommRam->clearRam(OMNI);

    /* PG debug registers */
    m_pReaderWriter->K2write(OMNI, R_PG_DBG_MOD, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_DBG_CMP, 0);

    /*Setting topo RAM input muxes to select zero*/
    for (i = 0; i < 8; i++) {
        buf[i] = 40;
    }
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_TP_MX_M, 0, 8, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_TP_MX_N, 0, 8, buf);

    /*switch off influence of topo ram on dut data*/
    m_pReaderWriter->K2write(OMNI, R_PG_TP_SW_M, 0x1);
    m_pReaderWriter->K2write(OMNI, R_PG_TP_SW_N, 0x1);
    m_pReaderWriter->K2write(OMNI, R_PG_TP_SW_O, 0x1);
    m_pReaderWriter->K2write(OMNI, R_PG_TP_SW_P, 0x1);

    /*block fail*/
    m_pReaderWriter->K2write(OMNI, R_PG_BLK_CNTR_SEL0, 0x0); /*mux outputs 0*/
    m_pReaderWriter->K2write(OMNI, R_PG_BLK_CNTR_SEL1, 0x0); 
    m_pReaderWriter->K2write(OMNI, R_PG_BLK_MD_EN, 0x0); /*total fail from all omnis*/

    /*MultiDut defaults*/
    m_pReaderWriter->K2write(OMNI, R_PG_MD_FDUT,     0xff);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_DDUT,     0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_DUT_EN,   0xff);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_CFG0,     0x4);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_CFG1,     0xb);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_PFSF_SEL, 0x1);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_STOP_EN,  0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_DF_INV,   0xfc);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_LD_SEL,   0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_RST_EN,   0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_TOT_SF_SEL,  0x0);

    /*MD*/
    m_pVPRT->vp_set_vp(RT_VP_ALL_CH); /*set vp to all channels*/
    m_pReaderWriter->K2write(OMNI, R_PG_MD_MX_WE,   0x8);
    m_pReaderWriter->K2write(OMNI, R_PG_MD_MX_IGNF, 0x8);
    m_pVPRT->pg_set_null_vp();

    /*topo flex gate*/
    m_pReaderWriter->K2write(OMNI, R_PG_TP_MIX_M, 0x3c3c);
    m_pReaderWriter->K2write(OMNI, R_PG_TP_MIX_N, 0x3c3c);

    /*misc emu controller*/
    m_pReaderWriter->K2write(OMNI, R_PG_DBM_ADD_MIN, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_DBM_ADD_MAX, 0xffffffff);
    m_pReaderWriter->K2write(OMNI, R_PG_ECR_ADD_MIN, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_ECR_ADD_MAX, 0xffffffff);
    m_pReaderWriter->K2write(OMNI, R_PG_LVM_ADD_MIN, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_LVM_ADD_MAX, 0xffffffff);

    /*emu fifo cleared at location 0 and put in read mode*/
    m_pReaderWriter->K2write(OMNI, R_PG_EM0_DB_FF_A, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM0_DB_FF_AM, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM0_DB_FF_B, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM0_DB_FF_BM, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM0_DB_FF_ES, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM1_DB_FF_C, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM1_DB_FF_CM, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM1_DB_FF_D, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM1_DB_FF_DM, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM1_DB_FF_ES, 0x0);

    m_pReaderWriter->K2read(OMNI, R_PG_EM0_DB_FF_A);
    m_pReaderWriter->K2read(OMNI, R_PG_EM0_DB_FF_AM);
    m_pReaderWriter->K2read(OMNI, R_PG_EM0_DB_FF_B);
    m_pReaderWriter->K2read(OMNI, R_PG_EM0_DB_FF_BM);
    m_pReaderWriter->K2read(OMNI, R_PG_EM0_DB_FF_ES);
    m_pReaderWriter->K2read(OMNI, R_PG_EM1_DB_FF_C);
    m_pReaderWriter->K2read(OMNI, R_PG_EM1_DB_FF_CM);
    m_pReaderWriter->K2read(OMNI, R_PG_EM1_DB_FF_D);
    m_pReaderWriter->K2read(OMNI, R_PG_EM1_DB_FF_DM);
    m_pReaderWriter->K2read(OMNI, R_PG_EM1_DB_FF_ES);

    m_pReaderWriter->K2write(OMNI, R_PG_EM_PRT_PSV0, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM_PRT_PSV1, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM_PRT_PSV2, 0x0);
    m_pReaderWriter->K2write(OMNI, R_PG_EM_PRT_PSV3, 0x0);

    /*all these MD muxes are set to output 0*/
    for (i = 0; i < 24; i++) {
        buf[i] = 48;
    }
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT0, 0, 24, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT1, 0, 24, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT2, 0, 16, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT3, 0, 12, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT4, 0,  9, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT5, 0,  8, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT6, 0,  6, buf);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_MD_MX_DUT7, 0,  6, buf);

    /*refresh counter stored in hist ram is 32 bits*/
    m_pReaderWriter->K2write(OMNI, R_PG_REF_HI16, 0x0); 

    /*cycle counter*/
    m_pReaderWriter->K2write(OMNI, R_PG_CYC_MOD, 0x1); /*count dut cycles*/
    m_pReaderWriter->K2write(OMNI, R_PG_CYC_CMP_STOP_EN, 0); /*cmp stop disabled*/
    m_pReaderWriter->K2write(OMNI, R_PG_CYC_CMP, 0xffffffff); /*cmp set to max*/

    /*loop counters*/
    m_pReaderWriter->K2write(OMNI, R_PG_LC0, 0); /*reset*/
    m_pReaderWriter->K2write(OMNI, R_PG_LC1, 0); 
    m_pReaderWriter->K2write(OMNI, R_PG_LC2, 0); 
    m_pReaderWriter->K2write(OMNI, R_PG_LC3, 0); 

    /*reset repeat counter*/
    m_pReaderWriter->K2write(OMNI, R_PG_RPT, 0); 

    /*counter groups*/
    m_pReaderWriter->K2write(OMNI, R_PG_CG_AX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_AY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_AZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_BX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_BY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_BZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_DX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_DY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_DZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_FX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_FY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_FZ, 0);

    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_AX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_AY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_AZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_BX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_BY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_BZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_CX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_CY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_CZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_DX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_DY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_DZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_EX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_EY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_EZ, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_FX, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_FY, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_FZ, 0);

    /*set all flags to 0*/
    m_pReaderWriter->K2write(OMNI, R_PG_FLG0, 0);
    m_pReaderWriter->K2write(OMNI, R_PG_FLG1, 0);

    /*reset interrupt request mask*/
    m_pReaderWriter->K2write(OMNI, R_PG_IR_MSKG, 0);

    /*reset stop on fail*/
    m_pReaderWriter->K2write(OMNI, R_PG_STOP_SF, 0);

    /*clear the uram*/
    uram_init();

    /* set URAM output to known state, so branch_cond registers is reset
     * Need to keep the simulation (hardware too???) from generating unknown */
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM0);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM1);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM2);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM3);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM4);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM5);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM6);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM7);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM8);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM9);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM10);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM11);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM12);
    /*dummy =*/ m_pReaderWriter->K2read(OMNI, R_PG_URAM13);

    /*wait for all writes to finish... OC 8/29/01*/
    /* change read from R_OM_RST to read from R_OM_VP_RAM0 because rst is write-only..LH 6/28/02 */
    /*dummy =*/ m_pReaderWriter->K2read(OMNI0, R_OM_VP_RAM0);

    // cko
    // EMU controller set up

    pg_set_lvm_addr_min(OMNI, 0); // Added by Lisa, 10/4/2004

    pg_set_lvm_addr_max(OMNI, 0xffffffff); // Added by Lisa, 10/4/2004
    
    pg_set_ecr_addr_min(OMNI, 0); // Added by Lisa, 10/4/2004

    pg_set_ecr_addr_max(OMNI, 0xffffffff); // Added by Lisa, 10/4/2004
    
    pg_set_emu_addr_main_mod(OMNI, RT_EMU_MOD_LVM );

    pg_set_emu_data_main_mod(OMNI, RT_EMU_ALL, RT_EMU_MOD_LVM );

    pg_set_emu_addr_alt_mod(OMNI, RT_EMU_MOD_ECR );

    // cko set port 4 to capture memory (DRAM Receive Site) 
    //pg_set_emu_data_alt_mod(OMNI, RT_EMU_ALL, RT_EMU_MOD_LVM );

    pg_set_emu_data_alt_mod(OMNI, RT_EMU0, RT_EMU_MOD_LVM );

    pg_set_emu_data_alt_mod(OMNI, RT_EMU1, RT_EMU_MOD_ECR );
 
    pg_set_emu_xae_en(OMNI, FALSE); // Added by Lisa, 10/4/2004

    // RT_EMU_CFG0 means EM_FF_EX_MX0 for this function
    // Note DPIN96 doesn't use EM_FF_ES_MX1, EM_FF_ES_MX2, EM_FF_ES_MX3
    pg_set_emu_ftset_sel(OMNI, RT_EMU_CFG_ALL, FALSE);
      
    // Note D96 doesn't use PG_DBM_DATA
    RtEmuDataMuxLvm sel;

    sel.lvm_m= 0;
    sel.lvm_n= 1;
    sel.lvm_o= 2;
    sel.lvm_p= 3;
    pg_set_emu_data_mux_lvm( OMNI, RT_EMU_CFG_ALL, sel);

    // cko
    // set OMNI to arm fist cycle
    m_pHistoryRam->hist_set_arm_first_cyc(OMNI, 1 );

    // cko
    // set OMNI to trigger first cycle
    m_pHistoryRam->hist_set_trig_first_cyc(OMNI, 1);

    // cko
    // set cycle counter to 63
    m_pHistoryRam->hist_set_cyc_ctr(OMNI, 63);

    return OK;
}

//##ModelId=418ACA3B017A
STATUS
DPIN96PatternGeneratorRT::uram_init()
{
    unsigned int nAddr;
    unsigned int *pData;
    unsigned int i;

    /* simulation:    load uram with defaults for the first 20 locations
     * real hardware: load uram with defaults for all locations */
    if (g_tester_mapped==FALSE)
        nAddr=20;
    else
        nAddr=S_PGURAM;

    /*
     * Create the data
     */
    pData = new unsigned int[nAddr];
    for (i=0; i<nAddr; i++)
        pData[i] = 0;

    /*
     * Fill the memory
     */
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM0,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM1,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM2,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM3,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM4,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM5,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM6,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM7,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM8,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM9,  0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM10, 0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM11, 0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM12, 0, nAddr, pData);
    m_pReaderWriter->K2burstwrite(OMNI, R_PG_URAM13, 0, nAddr, pData);

    /*
     * Cleanup
     */
    delete [] pData;

    return OK;
}

#if 0
//##ModelId=418ACA3B0178
STATUS
DPIN96PatternGeneratorRT::pg_clear_comm_ram(unsigned int omni)
{
    unsigned int i;
    unsigned int pData[S_PG_COM_RAM0];

    if (!is_valid_omni(TRUE, omni, "pg_clear_comm_ram"))
        return ERROR;

    for (i=0; i<S_PG_COM_RAM0; i++) {
        pData[i] = 0;
    }

    m_pReaderWriter->K2burstwrite(omni, R_PG_COM_RAM0, 0, S_PG_COM_RAM0, pData);
    m_pReaderWriter->K2burstwrite(omni, R_PG_COM_RAM1, 0, S_PG_COM_RAM0, pData);

    return OK;
}

#endif

//##ModelId=418ACA3B0182
STATUS
DPIN96PatternGeneratorRT::pg_set_lvm_addr_min(unsigned int omni, unsigned int val)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_lvm_addr_min"))
          return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_LVM_ADD_MIN, val);

    return OK;
}

//##ModelId=418ACA3B018C
STATUS
DPIN96PatternGeneratorRT::pg_set_lvm_addr_max(unsigned int omni, unsigned int val)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_lvm_addr_max"))
        return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_LVM_ADD_MAX, val);

    return OK;
}

//##ModelId=418ACA3B01A1
STATUS
DPIN96PatternGeneratorRT::pg_set_ecr_addr_min(unsigned int omni, unsigned int val)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_ecr_addr_min"))
        return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_ECR_ADD_MIN, val);

    return OK;
}

//##ModelId=418ACA3B0196
STATUS
DPIN96PatternGeneratorRT::pg_set_ecr_addr_max(unsigned int omni, unsigned int val)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_ecr_addr_max"))
        return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_ECR_ADD_MAX, val);

    return OK;
}

//##ModelId=418ACA3B01AB
STATUS
DPIN96PatternGeneratorRT::pg_set_emu_addr_main_mod(unsigned int omni, RtEmuMod mod)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_emu_addr_main_mod"))
        return ERROR;

    if (!is_valid_value((unsigned int) mod, RT_EMU_MOD_ECR, "mod",
        "pg_set_emu_addr_main_mod"))
        return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_EM_MAIN_ADD_MOD, mod);

    return OK;
}

STATUS
DPIN96PatternGeneratorRT::pg_set_emu_addr_alt_mod(unsigned int omni, RtEmuMod mod)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_emu_addr_alt_mod"))
        return ERROR;

    if (!is_valid_value((unsigned int) mod, RT_EMU_MOD_ECR, "mod",
        "pg_set_emu_addr_alt_mod"))
        return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_EM_ALT_ADD_MOD, mod);

    return OK;
}

//##ModelId=418ACA3B01B5
STATUS
DPIN96PatternGeneratorRT::pg_set_emu_data_main_mod(unsigned int omni, RtEmu emu, RtEmuMod mod)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_emu_data_main_mod"))
        return ERROR;

    if (!is_valid_resource(TRUE, emu, "emu", RT_EMU_ALL,
        "pg_set_emu_data_main_mod"))
        return ERROR;

    if (!is_valid_value((unsigned int) mod, RT_EMU_MOD_ECR, "mod",
        "pg_set_emu_data_main_mod"))
        return ERROR;

    if (emu & RT_EMU0)
        m_pReaderWriter->K2write(omni, R_PG_EM0_MAIN_DAT_MOD, mod);

    if (emu & RT_EMU1)
        m_pReaderWriter->K2write(omni, R_PG_EM1_MAIN_DAT_MOD, mod);

    return OK;
}

//##ModelId=418ACA3B01D2
STATUS
DPIN96PatternGeneratorRT::pg_set_emu_data_alt_mod(unsigned int omni, RtEmu emu, RtEmuMod mod)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_emu_data_alt_mod"))
        return ERROR;

    if (!is_valid_resource(TRUE, emu, "emu", RT_EMU_ALL,
        "pg_set_emu_data_alt_mod"))
        return ERROR;

    if (!is_valid_value((unsigned int) mod, RT_EMU_MOD_ECR, "mod",
        "pg_set_emu_data_alt_mod"))
        return ERROR;

    if (emu & RT_EMU0)
        m_pReaderWriter->K2write(omni, R_PG_EM0_ALT_DAT_MOD, mod);

    if (emu & RT_EMU1)
        m_pReaderWriter->K2write(omni, R_PG_EM1_ALT_DAT_MOD, mod);

    return OK;
}

//##ModelId=418ACA3B01DD
STATUS
DPIN96PatternGeneratorRT::pg_set_emu_xae_en(unsigned int omni, bool xae_en)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_emu_xae_en"))
                  return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_K2_XA, xae_en? 1 : 0);

    return OK;
}

//##ModelId=418ACA3B01E8
STATUS
DPIN96PatternGeneratorRT::pg_set_emu_ftset_sel(unsigned int omni, unsigned int cfg, bool emu1)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_emu_ftset_sel"))
        return ERROR;

    if (!is_valid_resource(TRUE, cfg, "cfg", RT_EMU_CFG_ALL,
        "pg_set_emu_ftset_sel"))
        return ERROR;

    if (cfg & RT_EMU_CFG0)
        m_pReaderWriter->K2write(omni, R_PG_EM_FF_ES_MX0, emu1? 1 : 0);

    if (cfg & RT_EMU_CFG1)
        m_pReaderWriter->K2write(omni, R_PG_EM_FF_ES_MX1, emu1? 1 : 0);

    if (cfg & RT_EMU_CFG2)
        m_pReaderWriter->K2write(omni, R_PG_EM_FF_ES_MX2, emu1? 1 : 0);

    if (cfg & RT_EMU_CFG3)
        m_pReaderWriter->K2write(omni, R_PG_EM_FF_ES_MX3, emu1? 1 : 0);

    return OK;
}

//##ModelId=418ACA3B01FA
STATUS 
DPIN96PatternGeneratorRT::pg_set_emu_data_mux_lvm(unsigned int omni, unsigned int cfg, RtEmuDataMuxLvm sel)
{
    if (!is_valid_omni(TRUE, omni, "pg_set_emu_data_mux_lvm"))
         return ERROR;

    if (!is_valid_resource(TRUE, cfg, "cfg", RT_EMU_CFG_ALL, 
        "pg_set_emu_data_mux_lvm"))
        return ERROR;
	
    if (!is_valid_value(sel.lvm_m, MAX_LVM_M, "sel.lvm_m", 
        "pg_set_emu_data_mux_lvm"))
        return ERROR;

    if (!is_valid_value(sel.lvm_n, MAX_LVM_N, "sel.lvm_n", 
        "pg_set_emu_data_mux_lvm"))
        return ERROR;

    if (!is_valid_value(sel.lvm_o, MAX_LVM_O, "sel.lvm_o", 
        "pg_set_emu_data_mux_lvm"))
        return ERROR;

    if (!is_valid_value(sel.lvm_p, MAX_LVM_P, "sel.lvm_p", 
        "pg_set_emu_data_mux_lvm"))
        return ERROR;

    if (cfg & RT_EMU_CFG0) {
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_M_MX0, sel.lvm_m);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_N_MX0, sel.lvm_n);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_O_MX0, sel.lvm_o);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_P_MX0, sel.lvm_p);
    }

    if (cfg & RT_EMU_CFG1) {
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_M_MX1, sel.lvm_m);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_N_MX1, sel.lvm_n);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_O_MX1, sel.lvm_o);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_P_MX1, sel.lvm_p);
    }

    if (cfg & RT_EMU_CFG2) {
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_M_MX2, sel.lvm_m);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_N_MX2, sel.lvm_n);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_O_MX2, sel.lvm_o);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_P_MX2, sel.lvm_p);
    }

    if (cfg & RT_EMU_CFG3) {
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_M_MX3, sel.lvm_m);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_N_MX3, sel.lvm_n);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_O_MX3, sel.lvm_o);
        m_pReaderWriter->K2write(omni, R_PG_EM_LVM_P_MX3, sel.lvm_p);
    }
    return OK;
}

