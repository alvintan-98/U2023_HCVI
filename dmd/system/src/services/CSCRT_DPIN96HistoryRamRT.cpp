/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96HistoryRamRT - low level RT library methods.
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
//##ModelId=418ACA3A02CB
#include "CSCRT_DPIN96HistoryRamRT.h"


DPIN96HistoryRamRT::DPIN96HistoryRamRT(DPIN96ReaderWriterRT *pReaderWriter, DPIN96VirtualPinmapRT *pVPRT) :
    m_pReaderWriter(pReaderWriter), m_pVPRT(pVPRT)
 
{
 
}

//##ModelId=418ACA3A02DF
DPIN96HistoryRamRT::~DPIN96HistoryRamRT()
{

}

//##ModelId=418ACA3A02E0
STATUS
DPIN96HistoryRamRT::hist_get_tg(unsigned int *vplist, unsigned int startaddr, unsigned int endaddr,
    unsigned int *datalist, DPIN96VirtualPinmapRT* pVPRT)
{
    unsigned int size=endaddr - startaddr + 1; /*number of locations per history ram resource*/
    unsigned int cur_loc=0;
    unsigned int i;
       
    if (!is_valid_ram_offsets(startaddr, endaddr, S_TG_HST_RAM, " hist_get_tg"))
        return ERROR;
    if (!is_valid_vplist(FALSE, vplist, "hist_get_tg"))
        return ERROR;
    if (is_null_pointer(datalist, "datalist", "hist_get_tg"))
        return ERROR;

    for (i=0; i<vplist[0]; ++i) {
        if (pVPRT->vp_set_vp(vplist[i+1]) == ERROR)
            return ERROR;
        m_pReaderWriter->K2burstread(get_omni_section(vplist[i+1]), R_TG_HST_RAM,
            startaddr, size, datalist + cur_loc); 
        cur_loc += size;
    }
    pVPRT->vp_set_vp(RT_VP_NULL);

    return OK;
};

//##ModelId=418ACA3A02F3
STATUS
DPIN96HistoryRamRT::hist_get_pg(unsigned int omni, unsigned int histPg, unsigned int startaddr, unsigned int endaddr,
    unsigned int *datalist)
{

    unsigned int size=endaddr - startaddr + 1; /*number of locations per history ram resource*/
    unsigned int cur_loc=0;

    if (!is_valid_omni(FALSE, omni, "hist_get_pg"))
        return ERROR;
    if (!is_valid_resource(TRUE, histPg, "histPg", RT_HIST_PG_ALL, "hist_get_pg"))
        return ERROR;	
    if (!is_valid_ram_offsets(startaddr, endaddr, S_PGHRAM, " hist_get_pg"))
        return ERROR;
    if (is_null_pointer(datalist, "datalist", "hist_get_pg")) 
        return ERROR;

    if (histPg & RT_HIST_CCTR) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_CYC_CNTR, startaddr, size, datalist);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_LC0) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_LC0, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_LC1) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_LC1, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_LC2) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_LC2, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_LC3) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_LC3, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_RPT) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_RPT, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_REF) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_REF, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_LVM_ADDR) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_LVM_ADD, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_LVM_CCTR) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_LVM_CYC, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_MATCH_URAM) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_MAT_URAM, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_DATA0) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_DAT0, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_DATA1) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_DAT1, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_DATA2) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_DAT2, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }

    if (histPg & RT_HIST_DATA3) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_DAT3, startaddr, size, datalist + cur_loc);
        cur_loc += size; 
    }
	
    if (histPg & RT_HIST_DATA4) {
        m_pReaderWriter->K2burstread(omni, R_PG_HST_DAT4, startaddr, size, datalist + cur_loc);
    }

    return OK;
}

//##ModelId=418ACA3A0309
STATUS
DPIN96HistoryRamRT::hist_clear(unsigned int omni)
{
    unsigned int data[S_PG_HST_RAM_ALL];
    unsigned int i;

    if (!is_valid_omni(TRUE, omni, "hist_clear")){
        return ERROR;
    }

    for (i=0; i<S_PG_HST_RAM_ALL; ++i){
        data[i]=0; /*prepare an x-element array of all 0's*/
    }
    m_pReaderWriter->K2burstwrite(omni, R_PG_HST_RAM_ALL, 0, S_PG_HST_RAM_ALL, data);

    /*set vp to all channels*/
    m_pVPRT->vp_set_vp(RT_VP_ALL_CH);
    m_pReaderWriter->K2burstwrite(omni, R_TG_HST_RAM, 0, S_TG_HST_RAM, data);
    m_pVPRT->pg_set_null_vp();

    return OK;
}

//##ModelId=418ACA3A0312
STATUS
DPIN96HistoryRamRT::hist_set_arm_first_cyc(unsigned int omni, bool first_cyc)
{
    if (!is_valid_omni(TRUE, omni, "hist_set_arm_first_cyc"))
        return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_ARM_MOD, first_cyc ? 1 : 0);

    return OK;
}

//##ModelId=418ACA3A031C
STATUS
DPIN96HistoryRamRT::hist_set_trig_first_cyc(unsigned int omni, bool first_cyc)
{
    if (!is_valid_omni(TRUE, omni, "hist_set_trig_first_cyc"))
        return ERROR;

    m_pReaderWriter->K2write(omni, R_PG_TRIG_MOD, first_cyc ? 1 : 0);

    return OK;
}

//##ModelId=418ACA3A0326
STATUS
DPIN96HistoryRamRT::hist_set_cyc_ctr(unsigned int omni, unsigned int cyc_cnt)
{
    if (!is_valid_omni(TRUE, omni, "hist_set_cyc_ctr"))
        return ERROR;
    if (!is_valid_value(cyc_cnt, M_PG_HST_STOP_CNTR, "cyc_cnt", "hist_set_cyc_ctr"))
        return ERROR;

    g_hist_stop_cyc_cnt=cyc_cnt; /*assign to global variable for showbitz*/

    m_pReaderWriter->K2write(omni, R_PG_HST_STOP_CNTR, cyc_cnt);

    return OK;
}

//##ModelId=418ACA3A032F
void
DPIN96HistoryRamRT::tg_clr_tg_hist_ram()
{
    unsigned int p[S_TG_HST_RAM];
    memset(p,'\0', S_TG_HST_RAM * sizeof(int));
    m_pVPRT->vp_set_vp(RT_VP_SYS_CH);
    m_pReaderWriter->K2burstwrite(ALL_OMNI, R_TG_HST_RAM, 0, S_TG_HST_RAM, p);
    m_pVPRT->vp_set_vp(RT_VP_NULL);
}

//Added by Shumei Lin to support History Ram control


STATUS
DPIN96HistoryRamRT::hist_set_arm_en(unsigned int omni, unsigned int arm, unsigned int arm_en)
{
	if (!is_valid_omni(TRUE, omni, "hist_set_arm_en"))
		return ERROR;
	if (!is_valid_value(arm, RT_HIST_ARM_ALL, "arm", "hist_set_arm_en"))
		return ERROR;	
	if (!is_valid_value(arm_en, RT_HIST_ARM_ALL, "arm_en", "hist_set_arm_en"))
		return ERROR;	
	if (arm==0) {
		return ERROR;
	}

	if (arm & RT_HIST_ARM_LC0) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC0_EN, (arm_en & RT_HIST_ARM_LC0) ? 1 : 0);

	if (arm & RT_HIST_ARM_LC1) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC1_EN, (arm_en & RT_HIST_ARM_LC1) ? 1 : 0);

	if (arm & RT_HIST_ARM_LC2) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC2_EN, (arm_en & RT_HIST_ARM_LC2) ? 1 : 0);

	if (arm & RT_HIST_ARM_LC3) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC3_EN, (arm_en & RT_HIST_ARM_LC3) ? 1 : 0);

	if (arm & RT_HIST_ARM_URAM_ADDR) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_URAM_EN, (arm_en & RT_HIST_ARM_URAM_ADDR) ? 1 : 0);

	if (arm & RT_HIST_ARM_RPT)
		m_pReaderWriter->K2write(omni, R_PG_ARM_RPT_EN, (arm_en & RT_HIST_ARM_RPT) ? 1 : 0);

	if (arm & RT_HIST_ARM_CCTR)
		m_pReaderWriter->K2write(omni, R_PG_ARM_CYC_EN, (arm_en & RT_HIST_ARM_CCTR) ? 1 : 0);

	if (arm & RT_HIST_ARM_REF) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_REF_EN, (arm_en & RT_HIST_ARM_REF) ? 1 : 0);

	if (arm & RT_HIST_ARM_STACK) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_STK_EN, (arm_en & RT_HIST_ARM_STACK) ? 1 : 0);

	if (arm & RT_HIST_ARM_LVM_ADDR) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_LVM_ADD_EN, (arm_en & RT_HIST_ARM_LVM_ADDR) ? 1 : 0);

	if (arm & RT_HIST_ARM_MATCH) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_MAT_EN, (arm_en & RT_HIST_ARM_MATCH) ? 1 : 0);

	if (arm & RT_HIST_ARM_LVM_CCTR) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_LVM_CYC_EN, (arm_en & RT_HIST_ARM_LVM_CCTR) ? 1 : 0);


	if (arm & RT_HIST_ARM_ADDR_M) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_ADD_M_EN, (arm_en & RT_HIST_ARM_ADDR_M) ? 1 : 0);

	if (arm & RT_HIST_ARM_ADDR_N) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_ADD_N_EN, (arm_en & RT_HIST_ARM_ADDR_N) ? 1 : 0);

	if (arm & RT_HIST_ARM_DATA_M) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_DAT_M_EN, (arm_en & RT_HIST_ARM_DATA_M) ? 1 : 0);

	if (arm & RT_HIST_ARM_DATA_N) 
		m_pReaderWriter->K2write(omni, R_PG_ARM_DAT_N_EN, (arm_en & RT_HIST_ARM_DATA_N) ? 1 : 0);

	return OK;
}


STATUS DPIN96HistoryRamRT::hist_set_arm_val(unsigned int omni, unsigned int arm,unsigned long long *arm_val)
{
	unsigned int i=0;

	if (!is_valid_omni(TRUE, omni, "hist_set_arm_val"))
		return ERROR;
	if (!is_valid_value(arm, RT_HIST_ARM_ALL, "arm", "hist_set_arm_val"))
		return ERROR;	
	if (is_null_pointer((unsigned int *) arm_val, "arm_val", "hist_set_arm_val")) 
		return ERROR;
	if (arm==0) {
		return ERROR;
	}

	if (arm & RT_HIST_ARM_LC0) {
  
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC0_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LC1) {
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC1_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LC2) {
  
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC2_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LC3) {
 
		m_pReaderWriter->K2write(omni, R_PG_ARM_LC3_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_URAM_ADDR) {
    
		m_pReaderWriter->K2write(omni, R_PG_ARM_URAM_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_RPT) {
		
		m_pReaderWriter->K2write(omni, R_PG_ARM_RPT_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_CCTR) {

		m_pReaderWriter->K2write(omni, R_PG_ARM_CYC_CMP, (unsigned int) arm_val[i]);
		++i;
	}
//#if 0
	if (arm & RT_HIST_ARM_REF) {
 
		m_pReaderWriter->K2write(omni, R_PG_ARM_REF_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_STACK) {

		m_pReaderWriter->K2write(omni, R_PG_ARM_STK_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LVM_ADDR) {
  
		m_pReaderWriter->K2write(omni, R_PG_ARM_LVM_ADD_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_MATCH) {

		m_pReaderWriter->K2write(omni, R_PG_ARM_MAT_CMP, (unsigned int) arm_val[i]);
		++i;
	}

	if (arm & RT_HIST_ARM_LVM_CCTR) {
		m_pReaderWriter->K2write(omni, R_PG_ARM_LVM_CYC_CMP, (unsigned int) arm_val[i]);
		++i;
	}
//#endif
	if (arm & RT_HIST_ARM_ADDR_M) {
		m_pReaderWriter->K2write(omni, R_PG_ARM_ADD_M_CMP0, (unsigned int) arm_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_ARM_ADD_M_CMP1, (unsigned int) (arm_val[i]>>32));
		++i;
	}

	if (arm & RT_HIST_ARM_ADDR_N) {

		m_pReaderWriter->K2write(omni, R_PG_ARM_ADD_N_CMP0, (unsigned int) arm_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_ARM_ADD_N_CMP1, (unsigned int) (arm_val[i]>>32));
		++i;
	}

	if (arm & RT_HIST_ARM_DATA_M) {
   
		m_pReaderWriter->K2write(omni, R_PG_ARM_DAT_M_CMP0, (unsigned int) arm_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_ARM_DAT_M_CMP1, (unsigned int) (arm_val[i]>>32));
		++i;
	}

	if (arm & RT_HIST_ARM_DATA_N) {
   
		m_pReaderWriter->K2write(omni, R_PG_ARM_DAT_N_CMP0, (unsigned int) arm_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_ARM_DAT_N_CMP1, (unsigned int) (arm_val[i]>>32));
	}

	return OK;
}


STATUS DPIN96HistoryRamRT::hist_set_trig_en(unsigned int omni, unsigned int trig, unsigned int trig_en)
{
	if (!is_valid_omni(TRUE, omni, "rt_hist_set_trig_en"))
		return ERROR;
	if (!is_valid_value(trig, RT_HIST_TRIG_ALL, "trig", "rt_hist_set_trig_en"))
		return ERROR;	
	if (!is_valid_value(trig_en, RT_HIST_TRIG_ALL, "trig_en", "rt_hist_set_trig_en"))
		return ERROR;	
	if (trig==0) {
		return ERROR;
	}

	if (trig & RT_HIST_TRIG_LC0) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC0_EN, (trig_en & RT_HIST_TRIG_LC0) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LC1) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC1_EN, (trig_en & RT_HIST_TRIG_LC1) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LC2) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC2_EN, (trig_en & RT_HIST_TRIG_LC2) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LC3) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC3_EN, (trig_en & RT_HIST_TRIG_LC3) ? 1 : 0);

	if (trig & RT_HIST_TRIG_URAM_ADDR) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_URAM_EN, (trig_en & RT_HIST_TRIG_URAM_ADDR) ? 1 : 0);

	if (trig & RT_HIST_TRIG_RPT)
		m_pReaderWriter->K2write(omni, R_PG_TRIG_RPT_EN, (trig_en & RT_HIST_TRIG_RPT) ? 1 : 0);

	if (trig & RT_HIST_TRIG_CCTR)
		m_pReaderWriter->K2write(omni, R_PG_TRIG_CYC_EN, (trig_en & RT_HIST_TRIG_CCTR) ? 1 : 0);

	if (trig & RT_HIST_TRIG_REF) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_REF_EN, (trig_en & RT_HIST_TRIG_REF) ? 1 : 0);

	if (trig & RT_HIST_TRIG_STACK) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_STK_EN, (trig_en & RT_HIST_TRIG_STACK) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LVM_ADDR) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LVM_ADD_EN, (trig_en & RT_HIST_TRIG_LVM_ADDR) ? 1 : 0);

	if (trig & RT_HIST_TRIG_MATCH) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_MAT_EN, (trig_en & RT_HIST_TRIG_MATCH) ? 1 : 0);

	if (trig & RT_HIST_TRIG_LVM_CCTR) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LVM_CYC_EN, (trig_en & RT_HIST_TRIG_LVM_CCTR) ? 1 : 0);


	if (trig & RT_HIST_TRIG_ADDR_M) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_ADD_M_EN, (trig_en & RT_HIST_TRIG_ADDR_M) ? 1 : 0);

	if (trig & RT_HIST_TRIG_ADDR_N) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_ADD_N_EN, (trig_en & RT_HIST_TRIG_ADDR_N) ? 1 : 0);

	if (trig & RT_HIST_TRIG_DATA_M) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_DAT_M_EN, (trig_en & RT_HIST_TRIG_DATA_M) ? 1 : 0);

	if (trig & RT_HIST_TRIG_DATA_N) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_DAT_N_EN, (trig_en & RT_HIST_TRIG_DATA_N) ? 1 : 0);

	if (trig & RT_HIST_TRIG_SF) 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_SF_EN, (trig_en & RT_HIST_TRIG_SF) ? 1 : 0);

	return OK;
}


STATUS DPIN96HistoryRamRT::hist_set_trig_val(unsigned int omni, unsigned int trig, unsigned long long *trig_val)
{
	unsigned int i=0;

	if (!is_valid_omni(TRUE, omni, "rt_hist_set_trig_val"))
		return ERROR;
	if (!is_valid_value(trig, RT_HIST_TRIG_ALL, "trig", "rt_hist_set_trig_val"))
		return ERROR;	
	if (trig==0) {
		return ERROR;
	}

	if (trig & RT_HIST_TRIG_LC0) {
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC0_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LC1) {
   
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC1_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LC2) {
   
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC2_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LC3) {
  
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LC3_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_URAM_ADDR) {
  
		m_pReaderWriter->K2write(omni, R_PG_TRIG_URAM_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_RPT) {
   
		m_pReaderWriter->K2write(omni, R_PG_TRIG_RPT_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_CCTR) {
  
		m_pReaderWriter->K2write(omni, R_PG_TRIG_CYC_CMP, (unsigned int) trig_val[i]);
		++i;
	}
//#if 0
	if (trig & RT_HIST_TRIG_REF) {
 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_REF_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_STACK) {
		m_pReaderWriter->K2write(omni, R_PG_TRIG_STK_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LVM_ADDR) {

		m_pReaderWriter->K2write(omni, R_PG_TRIG_LVM_ADD_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_MATCH) {
 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_MAT_CMP, (unsigned int) trig_val[i]);
		++i;
	}

	if (trig & RT_HIST_TRIG_LVM_CCTR) {
 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_LVM_CYC_CMP, (unsigned int) trig_val[i]);
		++i;
	}
//#endif
	if (trig & RT_HIST_TRIG_ADDR_M) {
  
		m_pReaderWriter->K2write(omni, R_PG_TRIG_ADD_M_CMP0, (unsigned int) trig_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_TRIG_ADD_M_CMP1, (unsigned int) (trig_val[i]>>32));
		++i;
	}

	if (trig & RT_HIST_TRIG_ADDR_N) {

		m_pReaderWriter->K2write(omni, R_PG_TRIG_ADD_N_CMP0, (unsigned int) trig_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_TRIG_ADD_N_CMP1, (unsigned int) (trig_val[i]>>32));
		++i;
	}

	if (trig & RT_HIST_TRIG_DATA_M) {
  
		m_pReaderWriter->K2write(omni, R_PG_TRIG_DAT_M_CMP0, (unsigned int) trig_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_TRIG_DAT_M_CMP1, (unsigned int) (trig_val[i]>>32));
		++i;
	}

	if (trig & RT_HIST_TRIG_DATA_N) {
 
		m_pReaderWriter->K2write(omni, R_PG_TRIG_DAT_N_CMP0, (unsigned int) trig_val[i]);
		m_pReaderWriter->K2write(omni, R_PG_TRIG_DAT_N_CMP1, (unsigned int) (trig_val[i]>>32));
	}

	return OK;
}


