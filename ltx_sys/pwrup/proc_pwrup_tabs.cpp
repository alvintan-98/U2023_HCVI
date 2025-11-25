/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1989, LTX Corporation.
 */
/*
 *  proc_pwrup_tabs.c   --  System configuration data.
 *
 *
 *  Revision History:                                                   
 *
 *  02-04-26    yux     Removed all tables that are no longer used in Fusion HF tester
 *  02-04-24    yux     Corrected the SMS slot104/108 power supply level
 *  02-04-22    yux     Made all SLOT_INFO tables ordered by slot number to facilitate binary search.
 *                      for some of the tables, slot number is the row index
 *  02-04-11    yux     Changed name to be proc_pwrup_tabs.c to be used by new process model.
 *                      Added boards for digital crates
 *  01-11-15    jvf     SPR LTXun19128 - Added New SMS Digital borad
 *  01-06-07    jvf     SPR LTXun17139 - Added SMS IF Analog Board
 *  01-04-27    dlr     Modified VX4 hf_th_vx4_config
 *  01-03-08    yam     Added TH_HF_16_MOD 
 *  01-01-07    vas     Added TEMPORARY code for VX4 boards for VX config debug purposes
 *  00-08-16    dlr     Added  TH_RFMP_BIDIR_MODULE 
 *  00-07-19    dlr     Added RFMP tm
 *  00-06-29    alam    Added Action Bus
 *  00-01-04    pssm    SPR LTXun07581 - tmid_config_tab changed -> included channel information
 *                      about the controller
 *  99-12-08    yam     Added slot 301 to the SCANAII in order to accomodate two tm_ena
 *                      in one slot (for cbits_64_64).
 *  99-10-08    aday    Added SMS_ANALOG_Hx_xO boards for hardware licensing
 *  99-10-04    yam     Added TH_SMHT_64_CRATE as one of  ht head configurations
 *                      to accomodate 64AP/32DP setting.
 *  99-09-23    yam     Changed thp dps channel distribution in SCANAII
 *  99-07-29    yam     Added SCANAII crate and its modules
 *  98-11-02    gjr     Add RFP tm.
 *  97-09-11    pk      add PPC603 base board controller support
 *  98-08-25    ll      Addres lines' numbers corrected for SM2 .. SM5 in HF powerup tabs
 *  98-06-25    cheil   Added PM Combo to tmid_config.
 *  98-05-03    cheil   Added Fusion HF Test Head Power Crate.
 *  98-04-23    cheil   Added Fusion HF Test Head.
 *  97-09-11    pk      add PPC603 base board controller support
 *  97-07-28    gjr     Added TYPE_UTH_HT_VMS_MUX to all the ht, hit, and cs_ht user slots
 *  97-04-08    pk      fix data line problem with CS test head slot #8
 *  97-03-17    pk      change Synchro/CS testhead SB, SA Data lines per Dick McCarthy
 *  97-03-05    pk      update Synchro CS test head for more socket module slots
 *  96-11-21    rtp     For hsdp, added TYPE_MASTER_CLK_CIF_HS and 
 *                      removed TYPE_MASTER_CLK_CIF_PLUS to s_pat_m_clk_cif_bds[]
 *  96-10-13    pk      add Synchro-CS test head, backplane, pin cards
 *  96-10-01  tbuswell  Added large comments marking two lines that are in error.
 *                      The effected tables are ana_a_config, ana_b_config, scana_config.
 *  96-08-29    jec     For hsdp, added TYPE_MASTER_CLK_CIF_PLUS to s_pat_m_clk_cif_bds[]
 *  96-04-19    gjr     Added DEV_UTM_DTM_CONTROL to the TM_CONFIG table for spr 6673
 *  96-04-09    gjr     Added in TYPE_UTH_ATTEN_GAIN to s_hms_th_user_c_bds and s_hms_th_rf_user_bds
 *                           for spr 8609
 *  96-03-07    gjr     Made the following adjustments to bring the pwrup.h
 *                           file into agreement with pwrup_types.h:
 *                            Obsoleted board/crate       New board/crate
 *                            ---------------------       ---------------
 *                            TYPE_CBITS_64               TYPE_CBITS              
 *                            TYPE_DIG_FMT_CIFD_HSC       TYPE_DIG_HSC_CIFD
 *                            TYPE_DIG_FMT_CRATE          TYPE_FORMATTER_CRATE         
 *                            TYPE_DIG_FMT_CRATE_W_CDM    TYPE_FORMATTER_CRATE_W_CDM
 *                            TYPE_DIG_FMT_PLUS_CRATE     TYPE_FORMATTER_CRATE_PLUS
 *                            TYPE_PM_COUNT               TYPE_PM_COUNTER              
 *                            TYPE_PSH_48V_48V_0V         
 *                            TYPE_PWR_BOARD              TYPE_POWER_BOARD
 *                            TYPE_SM_CRATE_CTRL          TYPE_SM_CRATE_CONTROL
 *                            TYPE_TH_RF01                TYPE_TH_RF01_PIN
 *                            TYPE_TH_SM_HPC_CRATE        TYPE_TH_SMHPC_CRATE
 *                            TYPE_TVIF01_CTRL            TYPE_TVIF01_CONTROL           
 *                            TYPE_TH_AP                  TYPE_TH_ANALOG_PIN
 *
 *  96-02-29    gjr     SPR #5313 - added TYPE_TH_HT_USER_TEST to s_hms_th_dsp_buf_bds
 *  96-02-29    gjr     SPR #8320 - added TYPE_UTH_WBS_HT to HT user slots 19 & 20 (s_hms_th_user_c_bds)
 *  96-02-29    gjr     SPR #8296 - added TYPE_DPS100 to all valid DPS slots
 *  96-01-29    pk      SPR# 8110 - add EXACT_MATCH_REQUIRED bit flag to those backplanes which
 *                          share the same part number, but are not electrically equivalent, and
 *                          differ only in variation; this flag is used to tell check_if_legal()
 *                          what type of comparison ( ==, or >= ) to use when checking backplanes
 *  95-06-08    JEC     SPR #6884 - Added TYPE_TH_MATRIX to s_hms_th_user_a_bds[],
 *                      s_hms_th_user_b_bds[], s_hms_th_user_c_bds[], s_hms_th_user_d_bds[],
 *                      and s_hms_th_rf_user_bds[].
 *  95-05-01    pk      SPR #6662 - SCANA crate slot P5 changed from TM_EN 2 -> NO_EN
 *  95-04-06    RTP     SPR 6533 Assign assoc_first and assoc_last for igens
 *                      save igen's in igen_sim_set not igen_count
 *  95-03-22    pk      SPR #6470 - make SCANA crate slot P8 equivalent to SCANA crate slot
 *                          P2
 *  03/14/95    pk      SPR #6280 - P110 slot En0 -> En2 in AC versions of Big Cut test head
 *                          power crates
 *  03/07/95    pk      SPR #6280 - redo TM enables in scana crate to reflect actual
 *                          TM enable distribution on scana backplane
 *  02/07/95    pk      SPR #6280 - add Big Cut Th Crate Changes
 *  02/03/95    pk      add TYPE_TH_TMU_MUX to slot P60 in AC96, AC160 test head crates
 *  01/19/95    pk      SPR #6185 - add Time Analyzer test head card
 *  11/30/94    bkd     Fixed last fix to now allow variation 0 to still work.
 *  11/23/94    bkd     Changed s_96pin_bp_bds[] to allow variation number of 0 or 1,
 *                          to enable new ap backplane to work.
 *  08/04/94    pk      SPR #5760 - add new CBX/CIF board types to formatter crate
 *  07/11/94    pk      add TC_CRATE_2
 *  06/28/94    pk      Add PVI_PSC to slot P2, PVI_CONTROL to slot P3 of the
 *                          SCANA Crate
 *  06/24/94    pk      Update Scana Crate TM enables per newly furnished information
 *                          from the hardware engineer
 *  04/13/94    pk      SPR #5305 - fix DP head card entries in AC_160 test head
 *                          tables - pins > 96 didn't work correctly
 *  04/04/94    pk      SPR #5240 - add  IGEN_CIF_2 support
 *  03/22/04    pk      clean up errors in single bay digital crate structures
 *  03/10/94    pk      add Single Bay Digital Crate variations, add PSK_5V_12V_2 to slots
 *                          103, 108 of the AP96 crate
 *  03/07/94    pk      add SCANA crate definitions
 *  03/01/94    pk      SPR #4986 - add 15V_15V PSK to slots 105,106,11,112 in the
 *                          option crate for RF family board option
 *  02/14/94    pk      add SYNC_AC_160 test head tables
 *  01/04/94    pk      SPR #4119 - add high voltage ring applications boards
 *  11/23/93 Dan & bkd  Added pin_96_config[] crate and the following board arrays:
 *                          s_96pin_bp_bds[], s_pin_ap_oct_src_bds[], s_psk_48v_48v_2_bds [] 
 *                          s_pin_cbits_option_bds[], s_pin_ap_ctrl_cif_bds[].
 *  11/08/93    pk      SPR #3943 - add TVIF01_CTRL, TVIF01_PSK to OPTION_CRATE
 *  11/04/93    pk      SPR #4234  - add UTH_FILTER_AC_1_CHAN, UTH_FILTER_AC_2_CHAN to AC to
 *                          HPC test head crates user th card board lists
 *  10/01/93    pk      SPR #4042 - change minimum variation for HT and AC versions
 *                          of TYPE_PSH_3X_24V to 0
 *  07-15-93    Dan     Added TYPE_TH_SM_VMS320_JUMPER to s_sm_th_dsp_usr_bds[].
 *  06-18-93    Dan     Created the new formatter crate fmt_plus_config[]. Restored the
 *                      fmt_wcd_config[] crate to make slots 110 & 112 spares again.
 *                      See comment below from 6/16/93.
 *  06-16-93    Dan     Temporarily allowed (s_psh_3x_5v_bds) power supplies in slots
 *                      110 & 112 of the formatter crate. These will be removed
 *                      once I create a new formatter crate type for the Synchro-Plus.
 *  02-22-93    JEC     Added hiper pin and SSD cards to slot definitions.
 *  05-05-92    FLB     Added TYPE_AC_TH_TIME_ANA variation 0 to AC and HPC test head
 *                          user slot configurations.
 *  05-04-92    FLB     Modified table tmid_config_tab to configure the RF02 per SPR2367.
 *  04-28-92    FLB     Modified table hpc_th_240_config as follows:
 *                          SLOT_N54 eeprom TH_EN1 was TH_EN2
 *                               and tm_en THC_EN7 was THC_EN6
 *                          SLOT_N55 eeprom TH_EN2 was TH_EN1
 *                               and tm_en THC_EN6 was THC_EN7
 *                      Modified table hpc_th_288_config as follows:
 *                          SLOT_N54 tm_en THC_EN7 was THC_EN6
 *                          SLOT_N55 tm_en THC_EN6 was THC_EN7
 *  03-11-92    FLB     Added TYPE_HMS_TH_DP_TERMINATOR to s_hms_th_dp_bds.
 *  02-18-92    RTP For VMSHR:
 *                      Added 'TYPE_DSP_HR_CIF_ANALOG,    0,' to s_pat_dsp_cif_ana_bds
 *                      Added 'TYPE_HMS_TH_DSP_HR_BUFFER, 0,' to s_hms_th_dsp_buf_bds
 *                      Added 'TYPE_HMS_TH_DSP_HR_BUFFER, 0,' to s_hms_th_user_d_bds
 *                      Added 'TYPE_TH_SM_DSP_HR_BUFFER,  0,' to s_sm_th_dsp_usr_bds
 *                      Added 'TYPE_TH_SM_DSP_HR_BUFFER,  0,' to s_sm_th_dsp_bds
 *  02-14-92    FLB     Changed macros Slot_Legal and Slot_BD_CT to account for the
 *                          fact that the legal_type field of a SLOT_INFO struct has
 *                          been changed from (LWORD *) to (WORD *).  As it has always
 *                          been, it is still considered an array of (id,variation)
 *                          pairs of WORDs.  The algorithm has changed preventing them
 *                          from being compaired as LWORDs.
 *  01-30-92    FLB     Added TYPE_WBS_PADDLE variation 0 to s_ana_tm_mtx_bds.
 *                      Added TYPE_AC_TH_WBS variation 0 to s_sm_th_user_bds.
 *                      Created s_sm_hpc_th_ap_wbs_bds by copying s_sm_hpc_th_ap_bds 
 *                          and added TYPE_AC_TH_WBS variation 0 to it.
 *                      Changed slots N27 and N30 of hpc_th_288_config to use
 *                          s_sm_hpc_th_ap_wbs_bds rather than s_sm_hpc_th_ap_bds.
 *                      Added variation 1 of TYPE_MASTER_CLK to s_pat_m_clk_bds and
 *                          variation 1 of TYPE_MASTER_CLK_CIF to s_pat_m_clk_cif_bds.
 *  12-12-91    FLB     Added variations 1 and 2 of TYPE_DIG_FMT_CIFD_HSC to s_fmt_dig_cifd_bds.
 *  12-03-91    pk      Added s_opt_slotF_bds for PVI.
 *  11-14-91    jfs     ANSI Conversion.
 *  11-02-91    FLB     Added TYPE_DIG_FMT_CIFD_HSC to s_fmt_dig_cifd_bds.
 *                      Added pin number information to tables fmt_config 
 *                          and fmt_wcd_config.
 *  10-29-91    RTP     Changed assoc_first assoc_last for vms (dsp) formatters, 
 *                          cbx, cif, and pincards
 *  10-17-91    SKIP    Modified sm_th_a_config[] table SLOT_P43, SLOT_P44 first pin on 
 *                          card entries. They were both 44 and are 45.
 *  10-01-91    FLB     Added variation 02 of TYPE_TH_POWER_BACKPLANE to table
 *                          s_sm_th_pwr_bp_bds per spr1585.
 *                      Added variation 02 of TYPE_HMS_TH_DP to table
 *                          s_hms_th_dp_bds per spr1583.
 *                      Added variation 00 of TYPE_UTH_VREF_SERVO and TYPE_UTH_FILTER 
 *                          to tables s_hms_th_user_a_bds, s_hms_th_user_b_bds, 
 *                          s_hms_th_user_c_bds, s_hms_th_user_d_bds, and
 *                          s_hms_th_rf_user_bds per spr1544 
 *                          and conversation with Eric Norton.
 *  09-03-91    FLB     Changed EEPROM CLocK of SLOT_P10 in option_config 
 *                          from CLK1 to CLK2 to match RF01_config and the hardware.
 *  09-03-91    FLB     Deleted extra SLOT_P101 entries from option_config since they
 *                          serve only to confuse everything.  They are actually
 *                          listed in option_lines.
 *  08-30-91    pk      Fix SPR 1509 (EN lines for PVI/RF01 incorrect)
 *  08-21-91    FLB     Added variations 3..5 of TYPE_VMS_20_FMT and 2..5 of
 *                          TYPE_VMS_08_FMT to table s_pat_dig_fmt_bds because
 *                          there is need for further expansion.
 *                      Added TYPE_HPC_TH_AP_JUMPER (var 0) to table s_sm_hpc_th_ap_bds.
 *                      Added new macros Slot_Legal and Slot_Legal_ALL to help reduce 
 *                          errors in table entries caused by using a different table 
 *                          for the size and the actual table.
 *                      Added TYPE_TH_HT_USER_TEST to tables s_hit_th_user_bds,
 *                          s_hms_th_user_a_bds, s_hms_th_user_b_bds, 
 *                          s_hms_th_user_c_bds, s_hms_th_user_d_bds.
 *                      Added TYPE_TH_SM_USER_TEST to tables s_sm_th_user_bds, 
 *                          s_sm_th_rf_user_bds, s_sm_hpc_th_user_bds and
 *                          s_sm_hpc_th_rf_user_bds.
 *                      Added TYPE_RF01_GEN_IF_II to tables s_rf_gen_if_bds,
 *                          s_opt_slotC_bds and s_opt_slot_E_bds
 *                      Added TYPE_TH_SM_RF02 to tables s_sm_th_rf_user_bds and
 *                          s_sm_hpc_th_rf_user_bds.
 *                      Created tables s_hit_th_rf_user_bds and s_hms_th_rf_user_bds 
 *                          from s_hit_th_user_bds and s_hms_th_user_c_bds respectively
 *                          and then added TYPE_TH_HT_RF02 to these new tables.
 *                      Changed slots P38 & P40 in table th_96_config to use table
 *                          s_hit_th_rf_user_bds rather than s_hit_th_user_bds so that
 *                          RF02 would not be legal in the other slots.
 *                      Changed slots P38 & P40 in tables hms_th_48_config, 
 *                          hms_th_72_config and hms_th_96_config to use table
 *                          s_hms_th_rf_user_bds rather than s_hms_th_user_c_bds so that
 *                          RF02 would not be legal in the other slots.
 *  08-04-91    pk      Make changes to TH_PVI enable, data select fields
 *  05-14-91    AMM     Added TYPE_UTH_ATTEN_GAIN and TYPE_UTH_TRIM_LOAD to 
 *                          s_hit_th_user_bds[], s_hms_th_user_b_bds[] and
 *                          s_hms_th_user_d_bds[] test head board tables.
 *  05-03-91    TGA     Added tables for option crate (PVI,RF). Added PVI board slots
 *                          to all 3 HMS test heads.
 *  04-11-91    FLB     Changed tables s_pat_tcal_bds and s_pat_tcal_cif_bds to
 *                          s_pat_spg_bds and s_pat_spg_cif_bds respectively and
 *                          their contents from TYPE_TCAL and TYPE_TCAL_CIF 
 *                          variation 0 to TYPE_SPG_64K and TYPE_SPG_CIF respectively
 *                          while adding variation 1.
 *                      Changed table pat_config as required for above change.
 *  04-01-91    AMM     Changed s_pat_dig_fmt_bds to allow variations 2 on
 *                          TYPE_VMS_20_FMT and variation 1 on TYPE_VMS_08_FMT
 *  03-26-91    FLB     Changed tables s_dps_ctrl_bds and s_pin_ap_ctrl_bds to allow
 *                          variation 1 for TYPE_AP_CONTROL.
 *  02-19-91    FLB     Changed table s_fmt_dig_cifd_bds to allow variations 0 & 2
 *                          of new board TYPE_DIG_FMT_CIFD_DTM.
 *  02-06-91    FLB     Changed table s_sm_th_ap_bds to allow variation 0 of
 *                          new board TYPE_AC_TH_AP_CBIT_JUMPER.
 *  01-31-91    FLB     Changed table s_hit_th_user_bds to allow variation 1 of
 *                          TYPE_TH_RF01 per instructions from Tom Farcus.
 *                      Changed table s_hms_th_user_c_bds to allow variation 2 of
 *                          TYPE_TH_RF01 per instructions from Tom Farcus.
 *                      Changed tables hpc_th_288_config and hpc_th_240_config
 *                          from using SLOT_SA0 .. SLOT_SA2 and SLOT_SB0 .. SLOT_SB3 
 *                          to using SLOT_SB, SLOT_SA and SLOT_SM1 .. SLOT_SM6
 *                          per new convention published earlier than the HPC project.
 *                      Changed tables sm_th_a_config and sm_th_1_config to also
 *                          have SLOT_SM1 .. SLOT_SM6 as published in summer 1990.
 *                      Changed tables hpc_th_288_config and hpc_th_240_config
 *                          from using tables s_sm_th_user_bds and s_sm_th_rf_user_bds
 *                          to using new tables s_sm_hpc_th_user_bds and s_sm_hpc_th_rf_user_bds
 *                          These new tables are the same as the old with 
 *                          TYPE_TH_SM_HPC_MTX_32 and TYPE_TH_SM_HPC_VMS_MTX_16 added.
 *  01-25-91    FLB     Changed table s_sm_th_dp_bds to allow variation 0 of
 *                          TYPE_TH_SM_HPC_DIGITAL_PIN rather than variations 1..3
 *                          since only variation 0 exists.
 *  01-24-91    FLB     Changed table s_sm_th_dsp_buf_bds to also include
 *                          variation 0 of TYPE_TH_SM_HPC_USER so that this blank
 *                          board can be used to fill the slots when buffers are
 *                          not required.
 *  01-23-91    FLB     Changed table s_sm_hpc_th_ap_bds to allow variations 0..8 of 
 *                          TYPE_TH_SM_USER and TYPE_TH_SM_HPC_USER so that they are
 *                          legal boards in all HPC style test heads.
 *                      Changed table s_sm_th_dp_bds to allow variations 0..3 of
 *                          TYPE_TH_SM_HPC_DIGITAL_PIN because another part number has
 *                          been created for HPC.  Also added variation 1 of
 *                          TYPE_TH_SM_DP_JUMPER for HPC.
 *                      Changed table s_sm_th_user_bds to allow variations 0..8 of
 *                          TYPE_TH_SM_HPC_USER because another part number has
 *                          been created for HPC.
 *                      Changed table s_sm_th_tmu_buf_bds to allow variation 1 of
 *                          TYPE_TH_SM_TMU_BUFFER because another variation has
 *                          been created for HPC.
 *                      Changed table s_sm_th_ms_buf_bds to allow variation 1 of
 *                          TYPE_TH_SM_MS_BUFFER because another variation has
 *                          been created for HPC.
 *                      Changed table s_sm_th_dsp_buf_bds to allow variation 1 of
 *                          TYPE_TH_SM_DSP_BUFFER because another variation has
 *                          been created for HPC.
 *                      Changed table s_hit_th_user_bds to allow variation 2 of
 *                          TYPE_TH_RF01 because another part number has
 *                          been created.
 *                      Changed table s_hms_th_user_c_bds to allow variations 0..1 of
 *                          TYPE_TH_RF01 because another part number has
 *                          been created.
 *                      Created table s_sm_th_rf_user_bds from s_sm_th_user_bds and
 *                          added TYPE_TH_SM_RF01 variation 0 since this new part
 *                          number has been created for use in AC type heads.
 *                      Changed tables sm_th_a_config and sm_th_1_config
 *                          slots 63 and 64 to use s_sm_th_rf_user_bds in place of 
 *                          s_sm_th_user_bds so that these slots will also allow rf01.
 *                      Changed tables hpc_th_288_config and hpc_th_240_config
 *                          slots N10 and N11 to use s_sm_th_rf_user_bds in place of 
 *                          s_sm_th_user_bds so that these slots will also allow rf01.
 *  01-14-91    FLB     Changed table s_sm_th_dp_bds to allow variation 3 of 
 *                          TYPE_TH_SM_DIGITAL_PIN so that it is a legal board in all
 *                          AC style test heads.
 *  01-09-91    FLB     Changed table s_ana_tmu_ctrl_bds to allow variation 1 of
 *                          TYPE_TMU_CONTROL so that the larger tmu controller needed
 *                          for muxed heads stored states is legal.
 *  12-11-90    FLB     Added table s_ana_b_utm_cif_bds to identify the boards which
 *                          can now be legally attached to the back side of the analog
 *                          crate.
 *                      Added slots P202 and P204 to table ana_b_config so that the
 *                          new DTM boards can be identified and inventoried.
 *                      Changed slots P2..P5 of ana_b_config to use the a_ana_b_utm...
 *                          legal list tables.  Previously a typo caused them to use
 *                          these tables for the legal_ct only which has the potential
 *                          for catastrophic problems in the future.
 *                      Added TYPE_UTM_DTM_MH_CONTROL to table s_ana_b_utm_bds so that
 *                          this new muxable board is legal.
 *  11-12-90    FLB     Added table s_psh_hvp_pwr_hd_bds and replaced the use of
 *                          s_psh_24v24v15v_hd_bds in HMS TH tables with use of this 
 *                          new table to indicate dual possibilities for powering the
 *                          High Voltage Pin cards.
 *  11-05-90    FLB     Changed hpc_th_288_config and hpc_th_240_config such that slot
 *                          SLOT_BPS uses clk14:data2 rather than clk12:data0 for its
 *                          eeprom address per BRM request.
 *                      Changed s_pat_igen_bds to allow variation 02 for both IGEN 
 *                          board types.
 *  10-31-90    FLB     Changed the EEPROM address of all Crate BACKPLANEs from a
 *                          dummy {0,0,0} to the actual constant definition so that it
 *                          would become known that this constant exists and hopefully
 *                          all future backplanes will use the correct constant
 *                          address for their backplanes.
 *  10-25-90    FLB     Changed tables hpc_th_288_config and hpc_th_240_config such
 *                          that eeprom addresses for slots N54 and N55 are correct.
 *                          The enables were reversed.
 *                      Added new slot P999 to tables hpc_th_288_config and 
 *                          hpc_th_240_config to contain the sm_hpc_th_bif board(s).
 *                      Placed the 'assoc' field of all SLOT_INFO data in {}'s
 *                          so that the data is properly placed in the union.
 *  10-19-90    FLB     Added new formatter crate fmt_wcd_config and new board sets
 *                          s_fmt_w_cdm_bp_bds and s_fmt_cdm_cif_bds to support new 
 *                          crate.
 *  10-02-90    FLB     Altered tables of SLOT_INFO records to contain the data
 *                          which described their associations.
 *                      Altered the TMID_CONFIG table to provide NULL config_rtn's
 *                          until there are some defined.
 *                      Changed tmid_config entry for banks 1 & 2 of both DEV_MS_CONTROL
 *                          and DEV_TMU_CONTROL to declare a mtm_ctrl_id rather than
 *                          TM_ILLEGAL since it is expected that there will be
 *                          multiple MSs and TMUs in the future.
 *  09-25-90    FLB     Added card TYPE_HMS_TH_DP_HV to s_hms_th_dp_bds.
 *                      Added variation 2 of card TYPE_TH_SM_DIGITAL_PIN to
 *                          s_sm_th_dp_bds.
 *  09-05-90    AMM     Changed all HPC slots and backplanes to a 'North/South' reference
 *  08-27-90 AMM & FLB  Added tables s_sm_hpc_th_bp_bds, 
 *                          s_sm_th_dsp_bds, s_sm_hpc_th_ap_bds, 
 *                          s_sm_hpc_th_bus_if_bds, 
 *                          hpc_th_288_config and hpc_th_240_config
 *                          to support the new HPC test head.
 *  08-20-90    FLB     Changed table tmid_config to allot AP controller banks 5..16.
 *  08-15-90    FLB     Added, to tables s_pat_cbxa_bds and s_fmt_dig_cbxa_bds,
 *                          variations 1 through 7 of TYPE_DIG_FMT_CBXA.
 *                      Added, to tables s_pat_cbxb_bds and s_fmt_dig_cbxb_bds,
 *                          variations 1 through 7 of TYPE_DIG_FMT_CBXB.
 *                      Added, to tables s_pat_cbxc_bds and s_fmt_dig_cbxc_bds,
 *                          variations 1 through 7 of TYPE_DIG_FMT_CBXC.
 *                      Added, to tables s_pat_cbxd_bds and s_fmt_dig_cbxd_bds,
 *                          variations 1 through 7 of TYPE_DIG_FMT_CBXD.
 *                      Added, to tables s_fmt_dig_cifa_bds
 *                          variations 1 through 7 of TYPE_DIG_FMT_CIFA.
 *                      Added, to tables s_fmt_dig_cifb_bds
 *                          variations 1 through 7 of TYPE_DIG_FMT_CIFB.
 *                      Added, to tables s_fmt_dig_cifc_bds
 *                          variations 1 through 7 of TYPE_DIG_FMT_CIFC.
 *                      Added, to tables s_fmt_dig_cifd_bds
 *                          variations 1 through 7 of TYPE_DIG_FMT_CIFD.
 *  06-22-90    FLB     Added, to tables s_pat_dig_fmt_bds and s_fmt_dig_fmt_bds, 
 *                          variations 2 through 7 of TYPE_DIG_FMT.
 *  06-19-90    FLB     Added, to table s_hit_th96_bp_bds, TYPE_RF_TH_96_CRATE which 
 *                          is the correct backplane for a HiT with RF01 option.
 *                      Deleted definitions obsoleted 10-23-89 since they are obviously
 *                          no longer needed, and they serve only to confuse maintenance
 *                          presonnel and make the file excessively large.
 *  05-08-90    FLB     Added TYPE_RF01_AUDIO_IF_II to s_rf_audio_if_bds.
 *                      Added TYPE_RF01_UTM_CONTROL_II to s_rf_ctrl_bds.
 *  03-14-90    FLB     Changed tmen for SLOT_P17 in tables tc_a_config[] and 
 *                          tc_b_config[] from 0 to 1 so that the base address
 *                          would be calculated correctly.  The PaceMaker actually
 *                          responds to TM ENables 1..4 but not 0!
 *  03-06-90    FLB     Added 'TYPE_IGEN, 1' to s_pat_igen_bds because this is the
 *                          new 64k IGEN part number.
 *                      Added all variations of 'TYPE_TH_SM_ATTEN_GAIN' to
 *                          s_sm_th_user_bds.
 *  12-08-89    FLB     Added support for TYPE_TH_SM_PROTO_BIG and added variations
 *                          1..8 for TYPE_TH_SM_USER and 1..8 TYPE_TH_SM_PROTO so that
 *                          they can be burned properly.
 *                      Added variation 01 to TYPE_VMS_20_FMT boards allowed in
 *                          pattern crates.
 *  12-04-89    FLB     Added variation 01 to TYPE_DIG_FMT boards allowed in pattern
 *                          and formatter crates.
 *  11-27-89    FLB     Added TYPE_IGEN_64K to s_pat_igen_bds because there are now two
 *                          part numbers for IGEN boards.
 *  11-22-89    FLB     Changed s_hms_th_dp_bds to allow variation 01 rather than 00
 *                          since that is what the silk-screen says on the board.
 *  11-21-89    FLB     Changed the eeprom enable for slot 22 in pin_b_config from
 *                          EN2 to EN5 so that it matches the schematic.
 *  11-17-89    FLB     Reconfigured from having just CRATE_TH_HMS and CRATE_TH_96_HMS
 *                          to having CRATE_TH_48_HMS, CRATE_TH_72_HMS and
 *                          CRATE_TH_96_HMS, with 3 separate config tables to better
 *                          protect the boards from fatal voltages which exist after 
 *                          they have been rewired.
 *  11-09-89    FLB     Added entries for up to 16 TM_TH_MATRIXes to tmid_config since 
 *                          that is what is allowed by TM_TYPES.H.
 *  11-08-89    FLB     Added definitions to allow TYPE_LASER_IF to be installed in
 *                          slot 22 of a pin_b crate and have the tc-based LASER
 *                          driver enabled.
 *  11-07-89    FLB     Added SLOT_SA and SLOT_SB to all test head tables so that their
 *                          enable masks would be automatically included in all
 *                          interfaces with the TC where inventories, etc are concerned.
 *                          The check_inventory routine has been altered to not check
 *                          the inventory returned for these slots, therefore they
 *                          need not have any legal types data.
 *                          Masks for these slots have been deleted from pwrup.h so
 *                          that this is now the only source of them.
 *  10-23-89    FLB     Created all s_%_bds to contain the legal list of boards
 *                          for all types of slots in the configuration tables so that
 *                          tcif_pwrup is more table driven, and does not have to be
 *                          altered each time a crate table is added.  This makes the
 *                          crate tables READ ONLY since there is no longer a need to
 *                          install the legal_types_pointers.  
 *                          This method also allows slots to be identified by usage
 *                          groups and provides for maintenance of these groups by
 *                          modifying only one table rather than having to modify each 
 *                          slot entry individually.
 *                      Created macro Slot_BD_CT so that the size of the slot_%_boards
 *                          tables would automatically update themselves eliminating
 *                          another major source of maintenance errors.
 *                      Obsoleted tables tc_a_legal_types, tc_b_legal_types, 
 *                          ang_b_legal_types, ang_b_legal_types, pin_a_legal_types,
 *                          pin_b_legal_types, dps_legal_types, pat_legal_types,
 *                          fmt_legal_types, rf_legal_types, th_a_legal_types,
 *                          th_b_legal_types, th_96_legal_types, hms_th_legal_types,
 *                          sm_th_a_legal_types, sm_th_1_legal_types
 *                          since they have been replaced by the new s_%_bds 
 *                          tables.
 *                      Changed the legal set of boards for PSH controllers from
 *                              { TYPE_PSH_CONTROL, 0, TYPE_PS_CONTROL,  0 }
 *                          to
 *                              { TYPE_PSH_CONTROL, 1, TYPE_PS_CONTROL,  0 }
 *                          per instructions from Howard Berman because PSH_CONTROL
 *                          variation 0 is a PS_CONTROL with an adapter board such
 *                          that the eeprom will read PS_CONTROL which is why it is a
 *                          member of the legal set of boards.
 *                      Added variation 1 to the legal set of boards for synchromaster
 *                          TYPE_TH_POWER_BACKPLANE slots per Bruce MacDonald's
 *                          instructions.
 *                      Changed the names of tables ang_a_config, ang_b_config,
 *                          ang_pwr and ang_lines to ana_a_config, ana_b_config,
 *                          ana_pwr and ana_lines since ang is better known
 *                          as the abbreviation for angle or some derrivative thereof
 *                          while ana is a better known abbreviation for analog.
 *                      Deleted SLOTs P201, P202 and P203 from the tables for
 *                          sm_th_a_config and sm_th_1_config since they don't
 *                          actually exist according to Howard Berman.
 *                      Obsoleted the board counts since they should no longer be
 *                          needed.
 *                      Made all 'config' tables private since they should be
 *                          accessed through the pointers in crate_info_tab.
 *  10-18-89    FLB     Added objects and tables to support HSM test head crates:
 *                          hms_th_lines, hms_th_config, hms_th_legal_types,
 *                          pshctrl_pwr, dps_pwr, pat_pwr, fmt_pwr, hms_th_pwr,
 *                          pshctrl_pwr_ct, dps_pwr_ct, fmt_pwr_ct, hms_th_pwr_ct
 *                      Changed pat_pwr_ct from {0} to appropriate calculation since
 *                          the appripriate table now exists.
 *                      Changed psctrl_pwr entry with vm# 65 to vm# 64 per my
 *                          instructions from BRM.
 *                      Changed sm_th_pwr entries with vm# 13 & 14 were labeled with
 *                          slots 105 & 103 respectively now corrected to 104 & 104
 *                          per my instructions from BRM.
 *                      Changed crate_info_tab to include entries for CRATE_TH_HMS
 *                          and CRATE_TH_96_HMS
 *                      Added macros BD_CT and PS_CT and changed all '_ct' objects
 *                          to use them.
 *                          Added use of these new macros in crate_info_tab rather than
 *                          relying upon defined constants from "include/pwrup.h" which
 *                          would have to be changed each time a table's size is altered,
 *                          and may accidently be incorrect.
 *  08-18-89    FLB     Changed tmid_config to allow DPS to be muxed.
 *  07-26-89    FLB     Changed TYPE_PM_PLL to TYPE_PM_CLK_GEN since it is more than
 *                          just a PLL so its identification has been changed.
 *  07-12-89    FLB     Changed tmid_config to indicate that the rf01 can be a
 *                          multiple tm just as is the utm.
 *  07-06-89    FLB     Added tables for the RF Crate.
 *                      Altered slots 18 & 19 of the 96 pin test head tables to allow
 *                          RF cards.
 *                      Changed table fmt_legal_types:
 *                              P202 from TYPE_DIG_FMT_CBXB to TYPE_TCAL_RMT_CIF
 *                              P204 from TYPE_SPARE        to TYPE_DIG_FMT_CBXB
 *                          as required per Howard Berman and Jim Coyne.
 *                      Changed table pat_legal_types slots P9 through P12 from allowing
 *                          TYPE_DSP_FMT and TYPE_DIG_FMT to allowing TYPE_DIG_FMT,
 *                          TYPE_VMS_20_FMT and TYPE_VMS_08_FMT per Howard Berman,
 *                          Jim Coyne and Paul Kelley.  Note that TYPE_VMS_20_FMT is a
 *                          synonym for TYPE_DSP_FMT in file pwrup.h.
 *                      Altered slots 9,10,18,19,20,21,30,37,38,39,40 of table 
 *                          th_96_legal_types to also allow variations 0, 1 and 2 of
 *                          TYPE_UTH_MATRIX, TYPE_UTH_HSXMIT, 
 *                          TYPE_UTH_LSXMIT, TYPE_UTH_RECV, TYPE_UTH_HSDR, 
 *                          TYPE_UTH_QDCL, TYPE_UTH_SAMPVM, TYPE_UTH_SERVO_CMP, and 
 *                          TYPE_UTH_VREF as requested by Ed Paulson so that these
 *                          boards can now have correctly programmed eeproms.
 *                      Altered slots 2 and 4 of table ang_b_legal_types by adding 
 *                          variations 0, 1, and 2 of TYPE_UTM_DTM_CONTROL 
 *                          as requested by Ed Paulson so that these
 *                          boards can now have correctly programmed eeproms.
 *                      Altered slots 3 and 5 of table ang_b_legal_types by adding 
 *                          variations 0, 1, and 2 of TYPE_UTM_DTM_ANA and 
 *                          TYPE_UTM_DTM_ANA2 as requested by Ed Paulson so that these
 *                          boards can now have correctly programmed eeproms.
 *  06-14-89    FLB     Changed the tc_a_config and tc_b_config tables to expect
 *                          boards in slots P14..P20 rather than P1..P7 so that
 *                          the user_config file will match the labelling on the tester.
 *                      Switched to using the new clock and enable definitions
 *                          for test head card busses in th_a_config and th_b_config
 *                          since Howard B. says they are the same as th_96_config for
 *                          the slots they have.
 *  06-05-89    FLB     Added include of head_util.h since it is now required.
 *  05-22-89    FLB     Switched to using the new clock and enable definitions
 *                          for test head card busses in th_96_config and sm_th_?_config.
 *                          The other TH CONFIG tables will have to be filled in later
 *                          when their architecture has been decoded.
 *                      Added comments to most SLOT_INFOand legal_types tables to
 *                          identify the data each field should contain.
 *                      Changed from using hard coded numbers to using the SLOT
 *                          definitions in pwrup_slots.h to ensure total agreement.
 *                          Proper agreement was assumed when making the assignments
 *                          since it all works at the moment.
 *                      Removed the TYPE_TH_MATRIX from th_95_legal_types for slots
 *                          P9, P10, P18, P19, P20, P21, P37, P38, P39, and P40 since
 *                          it is not compatible with how these slots are wired.
 *                      Added tc_based, sgl_head_only, and mtm_ctrl_id fields to the
 *                          TMID_CONFIG table since these fields have been added to
 *                          the structure definition.
 *                      Replaced the entry for TM_TH_MATRIX in the TMID_CONFIG table
 *                          with entries for TM_TH_MATRIX_01 and TM_TH_MATRIX_02 since
 *                          it is now considered a multiple TM.
 *                      Deleted MTAB_ENTRY tables ap_entry and dps_entry since the
 *                          structure definition for them has been replaced with
 *                          another which is designed for dynamic allocation of
 *                          such tables.
 *                      Added DEV_LBIF to the TMID_CONFIG table so that a fixrrt record
 *                          would be generated for the TM_SYS_GPIB.
 *  05-09-89    Ross    Formatter slot 14 changed from CLK7 EN0 to CLK7 EN4 
 *  05-02-89    Ross    Added REV_C entries to crate_info_tab
 *  01-17-89    Ross    Mods for synchrmaster test head
 *  09-26-88    Dean    Correct PSH in pattern crate slot 102
 *  08-12-88    Dean    Moved token tables out
 *  08-12-88    Dean    Mods per Izzy request for proto pattern crate
 *  08-04-88    Sumi    Added Pattern Crate Data and reorganized
 *  07-27-88    Sumi    Added additional legal boards
 */

#include  <setjmp.h>


#include  "include/ps.h"
#include  "include/pwrup.h"
#include  "include/pwrup_types.h"
#include  "pwrup/proc_pwrup_tabs.h"
#include "include/pwrup_slots.h"
#include  "include/proc_env_lib.hxx"

/************************************************************************************
 *      SPECIAL CLOCK/ENABLE LINES
 ************************************************************************************
 *
 *                [ mux_clk, power_ff_clk, adc_clk, other_ena ]
 */

static LINES tc_lines    = { CLK3, CLK2, CLK1, EN7 } ;
static LINES ana_lines   = { CLK1, CLK2, CLK3, EN4 } ;
static LINES rf_lines    = { CLK1, CLK2, CLK3, EN4 } ;
static LINES option_lines= { CLK1, CLK2, CLK3, EN4 } ;
static LINES pin_lines   = { CLK0, CLK1, CLK2, EN7 } ;
static LINES dps_lines   = { CLK1, CLK2, CLK3, EN5 } ;
static LINES pat_lines   = { CLK7, CLK6, CLK5, EN3 } ;    
static LINES fmt_lines   = { CLK7, CLK6, CLK5, EN3 } ;    /***** Ross ****/
//static LINES sm_th_lines = { CLK7, CLK6, CLK5, EN3 } ;
static LINES hms_th_lines= { CLK7, CLK6, CLK5, EN3 } ;
static LINES hf_th_lines = { CLK7, CLK6, CLK5, EN3 } ;
static LINES vme_lines   = { CLK3, CLK2, CLK4, EN0 } ;
static LINES cool_lines  = { CLK3, CLK2, CLK4, EN1 } ;
static LINES dig0_lines  = { CLK3, CLK2, CLK4, EN2 } ;
static LINES dig1_lines  = { CLK3, CLK2, CLK4, EN3 } ;
static LINES dig2_lines  = { CLK3, CLK2, CLK4, EN4 } ;
static LINES dig3_lines  = { CLK3, CLK2, CLK4, EN5 } ;
static LINES sms_lines   = { CLK7, CLK6, CLK5, EN4 } ; 
static LINES anaII_lines = { CLK2, CLK1, CLK0, EN7 } ; 

/*************************************************************************************
 *      SLOT TABLES
 *************************************************************************************
 *
 *  Each record is one LWORD made up of two WORDS.  
 *  Tables are searched using an LWORD.
 *
 *  Tables are private since pointers to them are exported from within the Crate tables.
 *
 *      { device part num, variation num }
 */

#define Slot_BD_CT(stab)    ( (sizeof(stab) / sizeof(WORD)) / 2 )
#define Slot_Legal(tbl)     Slot_BD_CT(tbl), tbl
#define Slot_Legal_ALL      0, NULL

/*------------------------------------------------------------------------------------
 * Start with a generic spare slot which should never contain more than 1 entry.
 *------------------------------------------------------------------------------------
 */
static WORD s_spare_bds []         = { TYPE_SPARE,         0 } ;

/*------------------------------------------------------------------------------------
 *  Most crates contain a slot for a crate controller; its slots board table is first.
 *------------------------------------------------------------------------------------
 */
static WORD s_cr_control_bds []    = { TYPE_CRATE_CONTROL,     0 } ;
static WORD s_dig_cr_control_bds []= 
    {
        TYPE_SM_CRATE_CONTROL, 0, TYPE_CRATE_CONTROL, 0
    } ;
/*------------------------------------------------------------------------------------
 *  Most crates contain a set of power supplies defined by type; they are next.
 *------------------------------------------------------------------------------------
 */
static WORD s_psk_control_bds []   = { TYPE_PS_CONTROL,        0 } ;
static WORD s_psk_2v_5v_bds []     = { TYPE_PSK_2V_5V,         0 } ;
static WORD s_psk_5v_5v_bds []     = { TYPE_PSK_5V_5V,         0 } ;
static WORD s_psk_5v_12v_bds []    = 
    { 
        TYPE_PSK_5V_12V,    0, TYPE_PSK_5V_12V,    1
    } ;
static WORD s_psk_all_5v_12v_bds []    = 
    { 
        TYPE_PSK_5V_12V,    0, TYPE_PSK_5V_12V_2, 0
    } ;
static WORD s_psk_5v_48v_bds []    = 
    { 
        TYPE_PSK_5V_48V,    0, TYPE_PSK_5V_48V_2,  0
    } ;
static WORD s_psk_15v_15v_bds []      = { TYPE_PSK_15V_15V,       0 } ;
static WORD s_psk_15v_15v_hd_bds []   = { TYPE_PSK_15V_15V_HD,    0 } ;
static WORD s_psk_40v_40v_bds []      = { TYPE_PSK_40V_40V,       0 } ;
static WORD s_psk_48v_48v_bds []      = 
    { 
        TYPE_PSK_48V_48V,   0, TYPE_PSK_48V_48V_2, 0
    } ;
static WORD s_psk_95v_95V_bds []   =
    {
        TYPE_PSK_95V_95V,   0, TYPE_PSK_95V_95V_A, 0
    } ;
static WORD s_psk_opt_slot105bds []   = { TYPE_PSK_12V_12V,       0 , TYPE_TVIF01_PSK, 0,  TYPE_PSK_15V_15V, 0} ;
static WORD s_psk_opt_12_15_bds []   = { TYPE_PSK_12V_12V,       0 , TYPE_PSK_15V_15V, 0} ;

static WORD s_psh_control_bds []   = 
    { 
        TYPE_PS_CONTROL,    0, TYPE_PSH_CONTROL,   0, TYPE_PSH_CONTROL,   1
    } ;

static WORD s_psh_3x_2v_bds []     = { TYPE_PSH_3X_2V,         0 } ;
static WORD s_psh_3x_5v_bds []     = { TYPE_PSH_3X_5V,         0 } ;
static WORD s_psh_3x_8v_bds []     = { TYPE_PSH_3X_8V,         0 } ;
static WORD s_psh_3x_15v_bds []    = { TYPE_PSH_3X_15V,        0 } ;
static WORD s_psh_15v_15v_bds []   = { TYPE_PSH_15V_15V,       0 } ;
static WORD s_psh_v1_v2_v3_bds []  = { TYPE_PSH_V1_V2_V3,      0 } ;
static WORD s_psh_48v_48v_bds []   = { TYPE_PSH_48V_48V,       0 } ;
static WORD s_psh_24v24v15v_bds [] = { TYPE_PSH_24V_24V_15V,   0 } ;
static WORD s_psh_2x_5_3_bds []    = { TYPE_PSH_2X_5_3,        0 } ;
static WORD s_psh_2x_2v_bds []     = { TYPE_PSH_2X_2V,         0 } ;
static WORD s_psh_24v_17v_0v_bds []= { TYPE_PSH_24V_17V_0V,    0 } ;


/*------------------------------------------------------------------------------------
 *  Power supply slots for powered heads.
 *------------------------------------------------------------------------------------
 */
/* generic test head power slots
 */
static WORD s_psh_15v15v5v_hd_bds[]= { TYPE_PSH_15V_15V_5V_HD,  0 } ;
static WORD s_psh_24v24v15v_hd_bds[]={ TYPE_PSH_24V_24V_15V_HD, 0 } ;
static WORD s_psh_48v48v15v_hd_bds[]={ TYPE_PSH_48V_48V_15V_HD, 0 } ;

#ifdef FUSION_HT
/*
 * HiT Mixed Signal head power slots
 */
static WORD s_hms_th_pwr_bp_bds [] = { TYPE_TH_POWER_BACKPLANE,2 } ;
static WORD s_hms_3x_6pt5v_hd_bds[]= { TYPE_PSH_3X_6PT5V_HD,   1 } ;
static WORD s_hms_th_3x_24v_bds [] = { TYPE_PSH_3X_24V,        0 } ;
static WORD s_hms_th_sm_reg_bds [] = { TYPE_PSH_TH_SM_REG,     1 } ;
static WORD s_hms_3x_10v_hd_bds [] = { TYPE_PSH_3X_10V_HD,     1 } ;
static WORD s_psh_hvp_pwr_hd_bds[] = 
    { 
        TYPE_PSH_24V_24V_15V_HD, 0, TYPE_PSH_29V_24V_15V_HD, 0
    } ;
#endif

/*
 * Synchromaster head power slots - not supported
 */
#ifdef SYNCHRO_MASTER
static WORD s_sm_th_pwr_bp_bds []  = 
    { 
        TYPE_TH_POWER_BACKPLANE, 0, TYPE_TH_POWER_BACKPLANE, 1, TYPE_TH_POWER_BACKPLANE, 2
    } ;
static WORD s_sm_th_pwr_160_bp_bds []  = 
    { 
        TYPE_SYNC_AC_160_TH_PWR_BKPLN, 0
    } ;
static WORD s_sm_3x_6pt5v_hd_bds []= { TYPE_PSH_3X_6PT5V_HD,   0 } ;
static WORD s_sm_3x_6pt5h_hd_bds []= { TYPE_PSH_3X_6PT5H_HD,   0 } ;
static WORD s_sm_th_3x_24v_bds []  = { TYPE_PSH_3X_24V,        0 } ;
static WORD s_sm_th_3x_24h_bds []  = { TYPE_PSH_3X_24H,        0 } ;
static WORD s_sm_th_3x_17h_bds []  = { TYPE_PSH_3X_17H,        0 } ;
static WORD s_sm_th_sm_reg_bds []  = { TYPE_PSH_TH_SM_REG,     0 } ;
static WORD s_sm_th_sm_reg_160_bds []  = { TYPE_PSH_SM_TH_REG_160,     0 } ;
static WORD s_sm_3x_10v_hd_bds []  = { TYPE_PSH_3X_10V_HD,     0 } ;
#endif
/*------------------------------------------------------------------------------------
 *  Crate specific power supply slots which may have more global usage.
 *------------------------------------------------------------------------------------
 */
static WORD s_tc_psk_2v_5v_bds []  = 
    { 
        TYPE_PSK_2V_5V,         0, TYPE_PSK_2V_5V_A,       0
    } ;
static WORD s_tc_psk_5v_5v_bds []  = 
    { 
        TYPE_PSK_5V_5V,         0, TYPE_PSK_5V_5V_A,       0
    } ;
static WORD s_tc_psk_tc_bds []     = 
    { 
        TYPE_PSK_TC,            0, TYPE_PSK_TC_A,          0
    } ;
static WORD s_ana_psk_mss_bds []   = 
    { 
        TYPE_PSK_MSS,           0, TYPE_PSK_MSS_2,         0
    } ;
static WORD s_ana_psk_msm_bds []   = 
    { 
        TYPE_PSK_MSM,           0, TYPE_PSK_MSM_2,         0
    } ;
static WORD s_pin_psk_th_bds []    = { TYPE_PSK_TH,            0 } ;
static WORD s_pin_psk_utm_bds []   = { TYPE_PSK_USER_TM,       0 } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the TC CRATE
 *------------------------------------------------------------------------------------
 */

static WORD s_tc_bp_bds []         = { TYPE_TC_CRATE,      0 } ;
static WORD s_tc_lbif_bds []       = { TYPE_LBIF,          0 } ;
static WORD s_tc_ebif_bds []       = { TYPE_EBIF,          0 } ;
static WORD s_tc_pm_event_bds []   = { TYPE_PM_EVENT,      0 } ;
static WORD s_tc_pm_count_bds []   = { TYPE_PM_COUNTER,      0 } ;
static WORD s_tc_pm_clk_gen_bds [] = { TYPE_PM_CLK_GEN,    0 } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the new TC 2 CRATE
 *------------------------------------------------------------------------------------
 */
static WORD s_tc_2_bp_bds []         = { TYPE_TC_CRATE_2,      0 } ;
static WORD s_tc_2_psc_bds []        = { TYPE_TC_CRATE_2_PSC,  0 } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the FUSION VME CRATE
 *------------------------------------------------------------------------------------
 */
static WORD s_vme_bp_bds []              = { TYPE_FUSION_VME_CRATE,       0 } ;
static WORD s_vme_action_bus_dist_bds [] = { TYPE_ACTION_BUS_DIST_BOARD,  0 } ;
static WORD s_vme_glbif_bds []           = { TYPE_GLBIF,                  0 } ;
static WORD s_vme_ps_control_bds []      = { TYPE_FUSION_VME_PS_CONTROL,  0,
                                              TYPE_VX4_VME_PS_CONTROL,     0  } ;
static WORD s_vme_pm_count_bds []        = { TYPE_PM_COUNTER,             0 } ;
static WORD s_vme_pm_combo_bds []        = { TYPE_PM_COMBO,               0 } ;
static WORD s_vme_pm_clk_gen_bds []      = { TYPE_PM_CLK_GEN,             0 } ;
static WORD s_vme_pm_event_bds []        = { TYPE_PM_EVENT,               0,
                                              TYPE_PM_CLK_DISTRIBUTION,    0 } ;
static WORD s_vme_pm_combo_cif_bds []    = { TYPE_PM_COMBO_CIF,           0 } ;
static WORD s_vme_tlbd3_bds []           = { TYPE_VX4_TLBD3,              0 } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the ANALOG CRATE
 *------------------------------------------------------------------------------------
 */
static WORD s_ana_bp_bds []        = { TYPE_ANALOG_CRATE,      0 } ;
static WORD s_ana_spare_bds []     = { TYPE_USER_TM_CONTROL,   0 } ;
static WORD s_ana_a_utm_bds []     = { TYPE_USER_TM_CONTROL,   0 } ;
static WORD s_ana_b_utm_bds []     = 
    { 
        TYPE_USER_TM_CONTROL,   0, TYPE_UTM_DTM_MH_CONTROL, 0,
        TYPE_UTM_DTM_CONTROL,   0, TYPE_UTM_DTM_CONTROL,    1, TYPE_UTM_DTM_CONTROL,  2,
        TYPE_HVR_UTM_CONTROL,   0
    } ;
static WORD s_ana_a_utm_ana_bds [] = { TYPE_USER_TM,           0 } ;
static WORD s_ana_b_utm_ana_bds [] = 
    { 
        TYPE_USER_TM,           0, TYPE_UTM_DTM_ANA,       0, TYPE_UTM_DTM_ANA,       1,
        TYPE_UTM_DTM_ANA,       2, TYPE_UTM_DTM_ANA2,      0, TYPE_UTM_DTM_ANA2,      1,
        TYPE_UTM_DTM_ANA2,      2, TYPE_HVR_UTM_ANALOG,     0
    } ;
static WORD s_ana_b_utm_cif_bds [] = { TYPE_DTM_CIF,           0 } ;
static WORD s_ana_tmu_ctrl_bds []  = 
    {
        TYPE_TMU_CONTROL,       0, TYPE_TMU_CONTROL,       1
    } ;
static WORD s_ana_tmu_dig_bds []   = { TYPE_TMU_DIGITAL,       0 } ;
static WORD s_ana_tmu_ana_bds []   = { TYPE_TMU_ANALOG,        0 } ;
static WORD s_ana_tm_mtx_bds []    = 
    {
        TYPE_TM_MATRIX,         0, TYPE_WBS_PADDLE, 0
    } ;
static WORD s_ana_ms_relay_bds []  = { TYPE_MS_RELAY,          0 } ;
static WORD s_ana_ms_ana_bds []    = 
    { 
        TYPE_MS_ANALOG,         0, TYPE_MS_ANALOG,         1,
    } ;
static WORD s_ana_ms_ctrl_bds []   = 
    { 
        TYPE_MS_CONTROL,        0, TYPE_MS_CONTROL,        1,
    } ;
static WORD s_ana_ms_accel_bds []  = { TYPE_MS_ACCELERATOR,    0 } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the DPS CRATE
 *------------------------------------------------------------------------------------
 *  These are also shared by the analog crate except for the crate backplane.
 */
static WORD s_dps_bp_bds []        = { TYPE_DPS_CRATE,         0 } ;
static WORD s_dps_ctrl_bds []      = /* s_pin_ap_ctrl_bds */
    {
        TYPE_AP_CONTROL,        0, TYPE_AP_CONTROL,        1
    } ;
static WORD s_dps_src_bds []       =
    {
    TYPE_DPS,               0, TYPE_DPS100,            0
    } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the PIN CRATE
 *------------------------------------------------------------------------------------
 */
static WORD s_pin_bp_bds []        = { TYPE_PIN_CRATE,         0 } ;
static WORD s_pin_ap_src_bds []    = 
    { 
        TYPE_AP_SOURCE,         0, TYPE_AP_SOURCE_A,       0
    } ;
static WORD s_pin_ap_ctrl_bds []   = 
    {
        TYPE_AP_CONTROL,        0, TYPE_AP_CONTROL,        1
    } ;
static WORD s_pin_matrix_bds []    = { TYPE_PIN_MATRIX,        0 } ;
static WORD s_pin_cbits_bds []     = { TYPE_CBITS,          0 } ;
static WORD s_pin_ph_ctrl_bds []   = { TYPE_PH_CONTROL,        0 } ;
static WORD s_pin_spare_bds []     = { TYPE_USER_TM_CONTROL,   0 } ;
static WORD s_pin_laser_bds []     = 
    {
        TYPE_USER_TM_CONTROL,   0, TYPE_LASER_IF,          0 
    } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the AP 96PIN CRATE
 *------------------------------------------------------------------------------------
 */
static WORD s_96pin_bp_bds [] = 
    { 
    TYPE_AP_96PIN_CRATE, 0, 
    TYPE_AP_96PIN_CRATE, 1 
    } ;
static WORD s_pin_ap_oct_src_bds [] = { TYPE_AP_OCTAL_SOURCE,         0 } ;

static WORD s_pin_cbits_option_bds  []     = 
    {
        TYPE_CBITS,          0, TYPE_USER_TM_CONTROL,     0,
        TYPE_LASER_IF,          0 
    } ;

static WORD s_psk_48v_48v_2_bds []     = { TYPE_PSK_48V_48V_2,   0 } ;
static WORD s_pin_ap_ctrl_cif_bds []   = { TYPE_APC_CIF,         0 } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the RF CRATE
 *------------------------------------------------------------------------------------
 */
static WORD s_rf_bp_bds []         = { TYPE_RF_CRATE,          0 | EXACT_MATCH_REQUIRED} ;
static WORD s_rf_gen_if_bds []     = 
    {
        TYPE_RF01_GEN_IF,       0, TYPE_RF01_GEN_IF_II,     0 
    } ;
static WORD s_rf_ctrl_bds []       = 
    { 
        TYPE_RF01_UTM_CONTROL,  0, TYPE_RF01_UTM_CONTROL_II, 0
    } ;
static WORD s_rf_audio_if_bds []   = 
    { 
        TYPE_RF01_AUDIO_IF,     0, TYPE_RF01_AUDIO_IF_II,    0 
    } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the OPTION CRATE
 *------------------------------------------------------------------------------------
 */
static WORD s_opt_bp_bds []      = { TYPE_OPTION_CRATE, 1 } ;
static WORD s_opt_slotA_bds []   = 
    { 
        TYPE_RF01_UTM_CONTROL,  0, TYPE_RF01_UTM_CONTROL_II,  0, TYPE_PVI_PSC,  0,
        TYPE_RF_PM_GPIB_INTFC,  0
    } ;
static WORD s_opt_slotB_bds []   = 
    { 
        TYPE_RF01_AUDIO_IF,     0, TYPE_RF01_AUDIO_IF_II,     0, TYPE_PVI_CONTROL, 0,
        TYPE_RF_CNTRL_PPC603,   0, TYPE_PPC603_CONTROL,       0, TYPE_RFMP_CNTRL_PPC603, 0 
    } ;
static WORD s_opt_slotC_bds []   = 
    {
        TYPE_RF01_GEN_IF,       0, TYPE_RF01_GEN_IF_II,     0 
    } ;
static WORD s_opt_slotE_bds []   = 
    {
        TYPE_RF01_GEN_IF,       0, TYPE_RF01_GEN_IF_II,     0 
    } ;
static WORD s_opt_slotF_bds[] =                           
    {                                                      
    TYPE_PVI_UMUX_240_50,   0,  TYPE_PVI_NMUX_240_50,   0  
    };                                                     
static WORD s_opt_slot7_bds[] = { TYPE_TVIF01_CONTROL, 0};
static WORD s_opt_ps_ch_240_50 []  = { TYPE_PVI_PS_CH_240_50, 0 } ;
static WORD s_opt_ps_120_25 []     = { TYPE_PVI_PS_120_25,    0 } ;
static WORD s_opt_umux_240_50 []   = { TYPE_PVI_UMUX_240_50,  0 } ;

/*------------------------------------------------------------------------------------
 *      Slots for the TEST HEAD CRATES
 *------------------------------------------------------------------------------------
 */
#ifdef FUSION_HT
/* The HiT 48 pin Test Head rev A is special and probably should be deleted.
 * Slots special to the HiT 48 A head will be first.
 */
static WORD s_hit_th48a_ap_bds []  = 
    {
        TYPE_TH_ANALOG_PIN,         0,  TYPE_TH_ANALOG_PIN,         1,  TYPE_TH_AP_A,       0
    } ;
static WORD s_hit_th48_bp_bds []   = 
    {
        TYPE_TH_CRATE,      0,  TYPE_TH_CRATE,      1,
    } ;
static WORD s_hit_th48_user_bds [] = 
    {
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_TH_MATRIX,     0,  TYPE_TH_MATRIX,     1,  TYPE_TH_MATRIX,     2,
        TYPE_THI_1,         0,  TYPE_HVR_UTH,       0,  TYPE_UTH_HT_VMS_MUX,    0,
    } ;
/* Next is the HiT 96 pin head slot tables
 */
static WORD s_hit_th96_bp_bds []   = 
    {
        TYPE_TH_96_CRATE,       0,  TYPE_TH_96_CRATE,       1,  
        TYPE_RF_TH_96_CRATE,    0,  TYPE_RF_TH_96_CRATE,    1
    } ;
/* Next are those generic to at least most HiT test heads.
 */
static WORD s_hit_th_matrix_bds [] =
    {
        TYPE_TH_MATRIX,     0,  TYPE_TH_MATRIX,     1
    } ;
static WORD s_hit_th_bus_if_bds [] = { TYPE_TH_BUS_IF,     0 } ;
static WORD s_hit_th_ap_bds []     =
    {
        TYPE_TH_ANALOG_PIN,         0,  TYPE_TH_ANALOG_PIN,         1,
    } ;
static WORD s_hit_th_ms_buf_bds [] = { TYPE_TH_MS_BUFFER,  0 } ;
static WORD s_hit_th_tmu_bds []    = { TYPE_TH_TMU,        0 } ;
static WORD s_hit_th_user_bds []   = 
    {
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,    1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,    1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,      1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_RF01,      0,  TYPE_UTH_RF01,      1,  TYPE_UTH_RF01,      2,
                                TYPE_TH_RF01_PIN,       1,  TYPE_TH_RF01_PIN,       2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,      1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,    1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,      1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,    1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP, 1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,      1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_ATTEN_GAIN,0,  TYPE_UTH_TRIM_LOAD, 0,  TYPE_TH_HT_USER_TEST, 0,
        TYPE_HVR_UTH,       0,  TYPE_UTH_HT_VMS_MUX,    0,
    } ;
static WORD s_hit_th_rf_user_bds []   =    /* s_hit_th_user_bds + RF02 */
    {
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,    1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,    1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,      1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_RF01,      0,  TYPE_UTH_RF01,      1,  TYPE_UTH_RF01,      2,
                                TYPE_TH_RF01_PIN,       1,  TYPE_TH_RF01_PIN,       2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,      1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,    1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,      1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,    1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP, 1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,      1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_ATTEN_GAIN,0,  TYPE_UTH_TRIM_LOAD, 0,  TYPE_TH_HT_USER_TEST, 0,
        TYPE_TH_SM_RF02,    0,  TYPE_UTH_HT_VMS_MUX,    0,
    } ;
/* HiT Mixed Signal (Synchromaster HT) is also considered a HiT head for the
 * purposes of these definitions since it has a HiT like head which shares
 * some of the card type slots defined above.
 */
static WORD s_hms_th_48_bp_bds []  = { TYPE_HMS_TH_CRATE,  1 | EXACT_MATCH_REQUIRED} ;
static WORD s_hms_th_72_bp_bds []  = { TYPE_HMS_TH_CRATE,  2 | EXACT_MATCH_REQUIRED } ;
static WORD s_hms_th_96_bp_bds []  = { TYPE_HMS_TH_CRATE,  3 | EXACT_MATCH_REQUIRED } ;
static WORD s_hms_th_64_bp_bds []  = { TYPE_HMS_TH_CRATE,  4 | EXACT_MATCH_REQUIRED } ;

static WORD s_hms_th_ap_bds []     = { TYPE_HMS_TH_AP,     0 } ;
static WORD s_hms_th_dsp_buf_bds []= { TYPE_HMS_TH_DSP_BUFFER,    0,
                                        TYPE_HMS_TH_DSP_HR_BUFFER, 0,
                                        TYPE_TH_SMS_HT_HS,         0,
                                        TYPE_TH_HT_USER_TEST,      0,
                                        TYPE_TH_SMS_HT_IF,         0,
                                        TYPE_TH_SMS_HT_HS2,        0
                                      } ;
static WORD s_hms_th_matrix_bds [] = { TYPE_HMS_TH_MATRIX, 0 } ;
static WORD s_hms_th_bus_if_bds [] = { TYPE_HMS_TH_BUS_IF, 0 } ;
static WORD s_hms_th_pwr_adpt_bds[]= { TYPE_HMS_TH_PWR_ADAPTER_A, 0 } ;

static WORD s_hms_th_dp_bds []     = 
    {
        TYPE_HMS_TH_DP,     1,  TYPE_HMS_TH_DP,     2,  
        TYPE_HMS_TH_DP_HV,  1,  TYPE_HMS_TH_DP_TERMINATOR, 0,
        TYPE_HMS_TH_HIPER_DIG_PIN, 0
    } ;

static WORD s_hms_th_user_a_bds [] = /* s_hit_th_user_bds + 1st line */
    {
        TYPE_HMS_TH_MATRIX, 0,
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,    1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,    1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,      1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,      1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,    1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,      1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,    1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP, 1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,      1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,0,  TYPE_UTH_FILTER,    0,  
        TYPE_TH_HT_USER_TEST, 0,  TYPE_TH_VMATRIX,  0,  TYPE_UTH_HT_VMS_MUX,    0,  
    } ;
static WORD s_hms_th_user_b_bds [] = /* s_hms_th_user_a_bds + 1st line */
    {
/*        TYPE_UTH_DTM,       0, not known right now !!!! */
        TYPE_HMS_TH_MATRIX, 0,
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,    1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,    1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,      1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,      1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,    1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,      1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,    1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP, 1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,      1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,0,  TYPE_UTH_FILTER,    0,
        TYPE_UTH_ATTEN_GAIN,0,  TYPE_UTH_TRIM_LOAD, 0,  TYPE_TH_HT_USER_TEST, 0,
        TYPE_HVR_UTH,       0,  TYPE_TH_VMATRIX,    0,  TYPE_UTH_HT_VMS_MUX,    0,
    } ;
static WORD s_hms_th_user_c_bds [] = /* s_hms_th_user_a_bds + 1st line */
    {
        TYPE_UTH_RF01,      0,  TYPE_UTH_RF01,      1,  TYPE_UTH_RF01,      2,
        TYPE_TH_RF01_PIN,       0,  TYPE_TH_RF01_PIN,       1,  TYPE_TH_RF01_PIN,       2,
        TYPE_HMS_TH_MATRIX, 0,
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,    1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,    1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,      1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,      1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,    1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,      1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,    1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP, 1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,      1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,0,  TYPE_UTH_FILTER,    0,  TYPE_UTH_WBS_HT,    0,
        TYPE_TH_HT_USER_TEST, 0,  TYPE_HVR_UTH,     0,  TYPE_TH_VMATRIX,    0,
        TYPE_UTH_ATTEN_GAIN,0,  TYPE_UTH_HT_VMS_MUX,    0,
    } ;
static WORD s_hms_th_rf_user_bds [] = /* s_hms_th_user_c_bds + RF02 */
    {
        TYPE_UTH_RF01,      0,  TYPE_UTH_RF01,      1,  TYPE_UTH_RF01,      2,
        TYPE_TH_RF01_PIN,   0,  TYPE_TH_RF01_PIN,   1,  TYPE_TH_RF01_PIN,   2,
        TYPE_HMS_TH_MATRIX, 0,
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,    1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,    1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,      1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,      1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,    1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,      1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,    1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP, 1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,      1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,0,  TYPE_UTH_FILTER,    0,  TYPE_UTH_WBS_HT,    0,
        TYPE_TH_HT_USER_TEST, 0,  TYPE_HVR_UTH,     0,  TYPE_TH_VMATRIX,    0,
        TYPE_UTH_ATTEN_GAIN,0,  TYPE_TH_HT_RF02,    0,  TYPE_UTH_HT_VMS_MUX,    0,
    } ;
static WORD s_hms_th_user_d_bds [] = /* s_hms_th_user_a_bds + 1st line */
    {
        TYPE_HMS_TH_DSP_BUFFER,    0,
        TYPE_HMS_TH_DSP_HR_BUFFER, 0,
        TYPE_HMS_TH_MATRIX,        0,
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,      1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,      4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,      1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,      1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,        1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,        1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,      1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,        1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,      1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP,   1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,        1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,0,  TYPE_UTH_FILTER,      0,
        TYPE_UTH_ATTEN_GAIN,0,  TYPE_UTH_TRIM_LOAD,   0, TYPE_TH_HT_USER_TEST, 0,
        TYPE_TH_VMATRIX,    0,  TYPE_UTH_HT_VMS_MUX,  0, TYPE_TH_SMS_HT_HS,    0,
        TYPE_TH_SMS_HT_IF,  0,  TYPE_TH_SMS_HT_HS2,   0
    } ;

static WORD s_hms_th_pvi_bpif_bds [] = { TYPE_TH_PVI_BUS_IF,    0,
                                          TYPE_TH_PPS_DVM_EEBIF, 0 } ;

static WORD s_hms_th_pvi_lbp_bds []  = { TYPE_TH_LEFT_PVI_BP,  0 } ;
static WORD s_hms_th_pvi_rbp_bds []  = { TYPE_TH_RIGHT_PVI_BP, 0 } ;
static WORD s_hms_th_pvi_ret_bds []  = { TYPE_TH_PVI_RET_AMP,  0 } ;

/*      SLOTS for PVI may also contain PPS or CPS pins */
static WORD s_ht_th_pvi_pps_hd_amp []  = { TYPE_TH_PVI_20A_PIN, 0,
                                            TYPE_TH_PPS_5A_PIN,  0,
                                            TYPE_TH_CPS_5A_PIN,  0,
                                            TYPE_TH_ECPS_PROTO_PIN, 0,
                                            TYPE_TH_ECPS_60A_PIN, 0 } ;

static WORD s_ht_th_rfp_port_mod [] = { TYPE_TH_RF3500_BIDIR_MODULE, 0,
                                         TYPE_TH_RFMP_BIDIR_MODULE  , 0,
                                         TYPE_TH_RF_6GHZ_BIDIR_MODULE  , 0
                                       };
#endif //if FUSION_HT
/*
 *      SLOTS for the Synchromaster TEST HEAD CRATE
 */
#ifdef SYNCHRO_MASTER
static WORD s_sm_th_bp_bds []      = { TYPE_TH_SM_CRATE,   0 } ;
static WORD s_sm_th_160_bp_bds []  = { TYPE_TH_AC_160_CRATE,   0 } ;
static WORD s_sm_th_bus_if_bds []  = { TYPE_SM_TH_BUS_IF,  0 } ;
static WORD s_sm_th_user_bds []    = 
    { 
        TYPE_TH_SM_USER,            0, TYPE_TH_SM_USER,             1, TYPE_TH_SM_USER,         2,
        TYPE_TH_SM_USER,            3, TYPE_TH_SM_USER,             4, TYPE_TH_SM_USER,         5,
        TYPE_TH_SM_USER,            6, TYPE_TH_SM_USER,             7, TYPE_TH_SM_USER,         8,
        TYPE_TH_SM_PROTO,           0, TYPE_TH_SM_PROTO,            1, TYPE_TH_SM_PROTO,        2,
        TYPE_TH_SM_PROTO,           3, TYPE_TH_SM_PROTO,            4, TYPE_TH_SM_PROTO,        5,
        TYPE_TH_SM_PROTO,           6, TYPE_TH_SM_PROTO,            7, TYPE_TH_SM_PROTO,        8,
        TYPE_TH_SM_PROTO_BIG,       0, TYPE_TH_SM_PROTO_BIG,        1, TYPE_TH_SM_PROTO_BIG,    2,
        TYPE_TH_SM_PROTO_BIG,       3, TYPE_TH_SM_PROTO_BIG,        4, TYPE_TH_SM_PROTO_BIG,    5,
        TYPE_TH_SM_PROTO_BIG,       6, TYPE_TH_SM_PROTO_BIG,        7, TYPE_TH_SM_PROTO_BIG,    8,
        TYPE_TH_SM_ATTEN_GAIN,      0, TYPE_TH_SM_ATTEN_GAIN,       1, TYPE_TH_SM_ATTEN_GAIN,   2,

        TYPE_TH_SM_HPC_USER,        0, TYPE_TH_SM_HPC_USER,         1, TYPE_TH_SM_HPC_USER,     2,
        TYPE_TH_SM_HPC_USER,        3, TYPE_TH_SM_HPC_USER,         4, TYPE_TH_SM_HPC_USER,     5,
        TYPE_TH_SM_HPC_USER,        6, TYPE_TH_SM_HPC_USER,         7, TYPE_TH_SM_HPC_USER,     8,
        TYPE_TH_SM_USER_TEST,       0, TYPE_AC_TH_WBS,              0, TYPE_AC_TH_TIME_ANA,     0,
        TYPE_UTH_FILTER_AC_1_CHAN,  0,  TYPE_UTH_FILTER_AC_2_CHAN,  0
    } ;

static WORD s_sm_th_p2_user_bds []    =                                                          
    {                                                                                             
        TYPE_TH_SM_USER,            0, TYPE_TH_SM_USER,             1, TYPE_TH_SM_USER,         2,
        TYPE_TH_SM_USER,            3, TYPE_TH_SM_USER,             4, TYPE_TH_SM_USER,         5,
        TYPE_TH_SM_USER,            6, TYPE_TH_SM_USER,             7, TYPE_TH_SM_USER,         8,
        TYPE_TH_SM_PROTO,           0, TYPE_TH_SM_PROTO,            1, TYPE_TH_SM_PROTO,        2,
        TYPE_TH_SM_PROTO,           3, TYPE_TH_SM_PROTO,            4, TYPE_TH_SM_PROTO,        5,
        TYPE_TH_SM_PROTO,           6, TYPE_TH_SM_PROTO,            7, TYPE_TH_SM_PROTO,        8,
        TYPE_TH_SM_PROTO_BIG,       0, TYPE_TH_SM_PROTO_BIG,        1, TYPE_TH_SM_PROTO_BIG,    2,
        TYPE_TH_SM_PROTO_BIG,       3, TYPE_TH_SM_PROTO_BIG,        4, TYPE_TH_SM_PROTO_BIG,    5,
        TYPE_TH_SM_PROTO_BIG,       6, TYPE_TH_SM_PROTO_BIG,        7, TYPE_TH_SM_PROTO_BIG,    8,
        TYPE_TH_SM_ATTEN_GAIN,      0, TYPE_TH_SM_ATTEN_GAIN,       1, TYPE_TH_SM_ATTEN_GAIN,   2,
                                                                                                  
        TYPE_TH_SM_HPC_USER,        0, TYPE_TH_SM_HPC_USER,         1, TYPE_TH_SM_HPC_USER,     2,
        TYPE_TH_SM_HPC_USER,        3, TYPE_TH_SM_HPC_USER,         4, TYPE_TH_SM_HPC_USER,     5,
        TYPE_TH_SM_HPC_USER,        6, TYPE_TH_SM_HPC_USER,         7, TYPE_TH_SM_HPC_USER,     8,
        TYPE_TH_SM_USER_TEST,       0, TYPE_AC_TH_WBS,              0, TYPE_AC_TH_TIME_ANA,     0,
        TYPE_UTH_FILTER_AC_1_CHAN,  0,  TYPE_UTH_FILTER_AC_2_CHAN,  0, TYPE_TH_TIME_ANALYZER,   0 
    } ;                                                                                           

static WORD s_sm_th_rf_user_bds []    = 
    { 
        TYPE_TH_SM_USER,        0,  TYPE_TH_SM_USER,            1,  TYPE_TH_SM_USER,            2,
        TYPE_TH_SM_USER,        3,  TYPE_TH_SM_USER,            4,  TYPE_TH_SM_USER,            5,
        TYPE_TH_SM_USER,        6,  TYPE_TH_SM_USER,            7,  TYPE_TH_SM_USER,            8,
        TYPE_TH_SM_PROTO,       0,  TYPE_TH_SM_PROTO,           1,  TYPE_TH_SM_PROTO,           2,
        TYPE_TH_SM_PROTO,       3,  TYPE_TH_SM_PROTO,           4,  TYPE_TH_SM_PROTO,           5,
        TYPE_TH_SM_PROTO,       6,  TYPE_TH_SM_PROTO,           7,  TYPE_TH_SM_PROTO,           8,
        TYPE_TH_SM_PROTO_BIG,   0,  TYPE_TH_SM_PROTO_BIG,       1,  TYPE_TH_SM_PROTO_BIG,       2,
        TYPE_TH_SM_PROTO_BIG,   3,  TYPE_TH_SM_PROTO_BIG,       4,  TYPE_TH_SM_PROTO_BIG,       5,
        TYPE_TH_SM_PROTO_BIG,   6,  TYPE_TH_SM_PROTO_BIG,       7,  TYPE_TH_SM_PROTO_BIG,       8,
        TYPE_TH_SM_ATTEN_GAIN,  0,  TYPE_TH_SM_ATTEN_GAIN,      1,  TYPE_TH_SM_ATTEN_GAIN,      2,

        TYPE_TH_SM_HPC_USER,    0,  TYPE_TH_SM_HPC_USER,        1,  TYPE_TH_SM_HPC_USER,        2,
        TYPE_TH_SM_HPC_USER,    3,  TYPE_TH_SM_HPC_USER,        4,  TYPE_TH_SM_HPC_USER,        5,
        TYPE_TH_SM_HPC_USER,    6,  TYPE_TH_SM_HPC_USER,        7,  TYPE_TH_SM_HPC_USER,        8,
        TYPE_TH_SM_RF01,        0,  TYPE_TH_SM_RF02,            0,  TYPE_TH_RF02_AC_PLUS_PIN,   0,
        TYPE_TH_SM_USER_TEST,   0, 
        TYPE_AC_TH_TIME_ANA,    0,  TYPE_UTH_FILTER_AC_1_CHAN,  0,  TYPE_UTH_FILTER_AC_2_CHAN,  0
    } ;
static WORD s_sm_th_dsp_usr_bds [] = 
    { 
        TYPE_TH_SM_DSP_BUFFER,    0,
        TYPE_TH_SM_DSP_HR_BUFFER, 0,
        TYPE_TH_SM_USER,          0,
        TYPE_TH_SM_PROTO,         0,
        TYPE_TH_SMS_AC_HS,        0,
        TYPE_TH_SM_VMS320_JUMPER, 0
    } ;
static WORD s_sm_th_apj_bds []     = { TYPE_TH_SM_AP_JUMPER, 0 } ;
static WORD s_sm_th_ap_bds []      = 
    { 
        TYPE_TH_SM_ANALOG_PIN,  0,  TYPE_TH_SM_USER,        0,  TYPE_TH_SM_PROTO,   0,
        TYPE_TH_SM_AP_JUMPER,   0,  TYPE_AC_TH_AP_CBIT_JUMPER, 0,
        TYPE_TH_SM_DSP_HR_BUFFER, 0,  TYPE_TH_SMS_AC_HS, 0
    } ;
static WORD s_sm_th_dpj_bds []     = { TYPE_TH_SM_DP_JUMPER, 0 } ;
static WORD s_sm_th_dp_bds []      = 
    { 
        TYPE_TH_SM_DIGITAL_PIN,     1,  TYPE_TH_SM_DIGITAL_PIN,   2,  TYPE_TH_SM_DIGITAL_PIN, 3,
        TYPE_TH_SM_USER,            0,  TYPE_TH_SM_PROTO,         0,  
        TYPE_TH_SM_DP_JUMPER,       0,  TYPE_TH_SM_DP_JUMPER,     1,
        TYPE_TH_SM_HPC_DIGITAL_PIN, 0,  TYPE_TH_SM_HIPER_DIG_PIN, 0,
        TYPE_TH_SM_DSP_HR_BUFFER,   0,  TYPE_TH_SMS_AC_HS,        0
    } ;
static WORD s_sm_th_tmu_buf_bds [] = 
    { 
        TYPE_TH_SM_TMU_BUFFER,  0,  TYPE_TH_SM_TMU_BUFFER,  1,  
        TYPE_TH_SM_USER,        0,  TYPE_TH_SM_PROTO,   0
    } ;
static WORD s_sm_th_tmu_dir_bds [] = 
    { 
        TYPE_TH_SM_TMU_DIRECT,  0,  TYPE_TH_SM_USER,        0,  TYPE_TH_SM_PROTO,   0,
        TYPE_TH_SM_TMU_MUX,     0
    } ;
static WORD s_sm_th_ms_buf_bds []  = 
    { 
        TYPE_TH_SM_MS_BUFFER,   0,  TYPE_TH_SM_MS_BUFFER,   1,  
        TYPE_TH_SM_USER,        0,  TYPE_TH_SM_PROTO,   0
    } ;
static WORD s_sm_th_cb_bds []      = { TYPE_TH_SM_CB,      0 } ;
static WORD s_sm_th_dsp_bds [] = 
    { 
        TYPE_TH_SM_DSP_BUFFER,    0,
        TYPE_TH_SM_DSP_BUFFER,    1,
        TYPE_TH_SM_DSP_HR_BUFFER, 0,
        TYPE_TH_SM_HPC_USER,      0
    } ;

/* Next is the HPC 288 pin head slot tables
 */
static WORD s_sm_hpc_th_bp_bds []      = { TYPE_TH_SMHPC_CRATE,   0 } ;
static WORD s_sm_hpc_th_bus_if_bds []  = { TYPE_SM_HPC_TH_BUS_IF,  0 } ;
static WORD s_sm_hpc_th_ap_bds []      = 
    { 
        TYPE_TH_SM_HPC_ANALOG_PIN,  0,  TYPE_TH_SM_HPC_AP_JUMPER,   0, 
        TYPE_TH_SM_USER,        0, TYPE_TH_SM_USER,        1, TYPE_TH_SM_USER,      2,
        TYPE_TH_SM_USER,        3, TYPE_TH_SM_USER,        4, TYPE_TH_SM_USER,      5,
        TYPE_TH_SM_USER,        6, TYPE_TH_SM_USER,        7, TYPE_TH_SM_USER,      8,
        TYPE_TH_SM_HPC_USER,    0, TYPE_TH_SM_HPC_USER,    1, TYPE_TH_SM_HPC_USER,  2,
        TYPE_TH_SM_HPC_USER,    3, TYPE_TH_SM_HPC_USER,    4, TYPE_TH_SM_HPC_USER,  5,
        TYPE_TH_SM_HPC_USER,    6, TYPE_TH_SM_HPC_USER,    7, TYPE_TH_SM_HPC_USER,  8,
        TYPE_HPC_TH_AP_JUMPER,  0
    } ;
static WORD s_sm_hpc_th_ap_wbs_bds []  = 
    { 
        TYPE_TH_SM_HPC_ANALOG_PIN,  0,  TYPE_TH_SM_HPC_AP_JUMPER,   0, 
        TYPE_TH_SM_USER,        0, TYPE_TH_SM_USER,        1, TYPE_TH_SM_USER,      2,
        TYPE_TH_SM_USER,        3, TYPE_TH_SM_USER,        4, TYPE_TH_SM_USER,      5,
        TYPE_TH_SM_USER,        6, TYPE_TH_SM_USER,        7, TYPE_TH_SM_USER,      8,
        TYPE_TH_SM_HPC_USER,    0, TYPE_TH_SM_HPC_USER,    1, TYPE_TH_SM_HPC_USER,  2,
        TYPE_TH_SM_HPC_USER,    3, TYPE_TH_SM_HPC_USER,    4, TYPE_TH_SM_HPC_USER,  5,
        TYPE_TH_SM_HPC_USER,    6, TYPE_TH_SM_HPC_USER,    7, TYPE_TH_SM_HPC_USER,  8,
        TYPE_HPC_TH_AP_JUMPER,  0, TYPE_AC_TH_WBS,         0
    } ;
static WORD s_sm_hpc_th_user_bds []    = 
    { 
        TYPE_TH_SM_USER,        0,  TYPE_TH_SM_USER,            1, TYPE_TH_SM_USER,             2,
        TYPE_TH_SM_USER,        3,  TYPE_TH_SM_USER,            4, TYPE_TH_SM_USER,             5,
        TYPE_TH_SM_USER,        6,  TYPE_TH_SM_USER,            7, TYPE_TH_SM_USER,             8,
        TYPE_TH_SM_PROTO,       0,  TYPE_TH_SM_PROTO,           1, TYPE_TH_SM_PROTO,            2,
        TYPE_TH_SM_PROTO,       3,  TYPE_TH_SM_PROTO,           4, TYPE_TH_SM_PROTO,            5,
        TYPE_TH_SM_PROTO,       6,  TYPE_TH_SM_PROTO,           7, TYPE_TH_SM_PROTO,            8,
        TYPE_TH_SM_PROTO_BIG,   0,  TYPE_TH_SM_PROTO_BIG,       1, TYPE_TH_SM_PROTO_BIG,        2,
        TYPE_TH_SM_PROTO_BIG,   3,  TYPE_TH_SM_PROTO_BIG,       4, TYPE_TH_SM_PROTO_BIG,        5,
        TYPE_TH_SM_PROTO_BIG,   6,  TYPE_TH_SM_PROTO_BIG,       7, TYPE_TH_SM_PROTO_BIG,        8,
        TYPE_TH_SM_ATTEN_GAIN,  0,  TYPE_TH_SM_ATTEN_GAIN,      1, TYPE_TH_SM_ATTEN_GAIN,       2,

        TYPE_TH_SM_HPC_USER,    0,  TYPE_TH_SM_HPC_USER,        1, TYPE_TH_SM_HPC_USER,         2,
        TYPE_TH_SM_HPC_USER,    3,  TYPE_TH_SM_HPC_USER,        4, TYPE_TH_SM_HPC_USER,         5,
        TYPE_TH_SM_HPC_USER,    6,  TYPE_TH_SM_HPC_USER,        7, TYPE_TH_SM_HPC_USER,         8,
        TYPE_TH_SM_HPC_MTX_32,  0,  TYPE_TH_SM_HPC_VMS_MTX_16,  0,  TYPE_TH_SM_USER_TEST,       0, 
        TYPE_AC_TH_TIME_ANA,    0,  TYPE_UTH_FILTER_AC_1_CHAN,  0,  TYPE_UTH_FILTER_AC_2_CHAN,  0

    } ;
static WORD s_sm_hpc_th_rf_user_bds []    = 
    { 
        TYPE_TH_SM_USER,        0,  TYPE_TH_SM_USER,            1, TYPE_TH_SM_USER,             2,
        TYPE_TH_SM_USER,        3,  TYPE_TH_SM_USER,            4, TYPE_TH_SM_USER,             5,
        TYPE_TH_SM_USER,        6,  TYPE_TH_SM_USER,            7, TYPE_TH_SM_USER,             8,
        TYPE_TH_SM_PROTO,       0,  TYPE_TH_SM_PROTO,           1, TYPE_TH_SM_PROTO,            2,
        TYPE_TH_SM_PROTO,       3,  TYPE_TH_SM_PROTO,           4, TYPE_TH_SM_PROTO,            5,
        TYPE_TH_SM_PROTO,       6,  TYPE_TH_SM_PROTO,           7, TYPE_TH_SM_PROTO,            8,
        TYPE_TH_SM_PROTO_BIG,   0,  TYPE_TH_SM_PROTO_BIG,       1, TYPE_TH_SM_PROTO_BIG,        2,
        TYPE_TH_SM_PROTO_BIG,   3,  TYPE_TH_SM_PROTO_BIG,       4, TYPE_TH_SM_PROTO_BIG,        5,
        TYPE_TH_SM_PROTO_BIG,   6,  TYPE_TH_SM_PROTO_BIG,       7, TYPE_TH_SM_PROTO_BIG,        8,
        TYPE_TH_SM_ATTEN_GAIN,  0,  TYPE_TH_SM_ATTEN_GAIN,      1, TYPE_TH_SM_ATTEN_GAIN,       2,

        TYPE_TH_SM_HPC_USER,    0,  TYPE_TH_SM_HPC_USER,        1, TYPE_TH_SM_HPC_USER,         2,
        TYPE_TH_SM_HPC_USER,    3,  TYPE_TH_SM_HPC_USER,        4, TYPE_TH_SM_HPC_USER,         5,
        TYPE_TH_SM_HPC_USER,    6,  TYPE_TH_SM_HPC_USER,        7, TYPE_TH_SM_HPC_USER,         8,
        TYPE_TH_SM_RF01,        0,  TYPE_TH_SM_RF02,            0, TYPE_TH_RF02_AC_PLUS_PIN,    0,
        TYPE_TH_SM_HPC_MTX_32,  0,  TYPE_TH_SM_HPC_VMS_MTX_16,  0,  TYPE_TH_SM_USER_TEST,       0, 
        TYPE_AC_TH_TIME_ANA,    0,  TYPE_UTH_FILTER_AC_1_CHAN,  0,  TYPE_UTH_FILTER_AC_2_CHAN,  0
    } ;                             
#endif
/*************************************************************************************
 *      CRATE TABLES
 *************************************************************************************
 *
 *      [ slot, tmen, eeprom_mask, legal_ct, *legal ]
 */

/*------------------------------------------------------------------------------------
 *      TC CRATE
 *------------------------------------------------------------------------------------
 */
static SLOT_INFO tc_a_config [] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_tc_bp_bds           ), {        0},         0,         0 }, /* Backplane  */ 
        { SLOT_P14,  NO_EN, (EN0 + CLK0), Slot_Legal(s_tc_lbif_bds         ), {        0},         0,         0 }, /* LBIF       */ 
        { SLOT_P15,  NO_EN, (EN0 + CLK1), Slot_Legal(s_tc_ebif_bds         ), {        0},         0,         0 }, /* EBIF       */ 
        { SLOT_P16,  NO_EN, (EN0 + CLK2), Slot_Legal(s_tc_ebif_bds         ), {        0},         0,         0 }, /* EBIF       */ 
        { SLOT_P17,      1, (EN0 + CLK3), Slot_Legal(s_tc_pm_event_bds     ), { SLOT_P17},  SLOT_P17,  SLOT_P20 }, /* PM event   (1st bd) */ 
        { SLOT_P18,  NO_EN, (EN0 + CLK4), Slot_Legal(s_tc_pm_count_bds     ), { SLOT_P17},         2,         2 }, /* PM counter (2nd bd) */ 
        { SLOT_P19,  NO_EN, (EN0 + CLK5), Slot_Legal(s_tc_pm_clk_gen_bds   ), { SLOT_P17},         3,         3 }, /* PM clk gen (3rd bd) */ 
        { SLOT_P20,  NO_EN, (EN0 + CLK7), Slot_Legal(s_spare_bds           ), { SLOT_P17},         4,         4 }, /* spare      (4th bd) */ 
        { SLOT_P101, NO_EN, (EN1 + CLK0), Slot_Legal(s_psk_control_bds     ), {SLOT_P101}, SLOT_P101, SLOT_P108 }, /* PS control */ 
        { SLOT_P102, NO_EN, (EN1 + CLK1), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P103, NO_EN, (EN1 + CLK2), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P104, NO_EN, (EN1 + CLK3), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P105, NO_EN, (EN1 + CLK4), Slot_Legal(s_tc_psk_tc_bds       ), {        0},         0,         0 }, /* psk tc     */ 
        { SLOT_P106, NO_EN, (EN1 + CLK5), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P107, NO_EN, (EN1 + CLK6), Slot_Legal(s_tc_psk_2v_5v_bds    ), {        0},         0,         0 }, /* psk 2v 5v  */ 
        { SLOT_P108, NO_EN, (EN1 + CLK7), Slot_Legal(s_tc_psk_2v_5v_bds    ), {        0},         0,         0 }  /* psk 2v 5v  */ 
    } ;

static SLOT_INFO tc_b_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_tc_bp_bds           ), {        0},         0,         0 }, /* Backplane  */ 
        { SLOT_P14,  NO_EN, (EN0 + CLK0), Slot_Legal(s_tc_lbif_bds         ), {        0},         0,         0 }, /* LBIF       */ 
        { SLOT_P15,  NO_EN, (EN0 + CLK1), Slot_Legal(s_tc_ebif_bds         ), {        0},         0,         0 }, /* EBIF       */ 
        { SLOT_P16,  NO_EN, (EN0 + CLK2), Slot_Legal(s_tc_ebif_bds         ), {        0},         0,         0 }, /* EBIF       */ 
        { SLOT_P17,      1, (EN0 + CLK3), Slot_Legal(s_tc_pm_event_bds     ), { SLOT_P17},  SLOT_P17,  SLOT_P20 }, /* PM event   */ 
        { SLOT_P18,  NO_EN, (EN0 + CLK4), Slot_Legal(s_tc_pm_count_bds     ), { SLOT_P17},         2,         2 }, /* PM counter */ 
        { SLOT_P19,  NO_EN, (EN0 + CLK5), Slot_Legal(s_tc_pm_clk_gen_bds   ), { SLOT_P17},         3,         3 }, /* PM clk gen */ 
        { SLOT_P20,  NO_EN, (EN0 + CLK7), Slot_Legal(s_spare_bds           ), { SLOT_P17},         4,         4 }, /* spare      */ 
        { SLOT_P101, NO_EN, (EN1 + CLK0), Slot_Legal(s_psk_control_bds     ), {SLOT_P101}, SLOT_P101, SLOT_P108 }, /* PS control */ 
        { SLOT_P102, NO_EN, (EN1 + CLK1), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P103, NO_EN, (EN1 + CLK2), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P104, NO_EN, (EN1 + CLK3), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P105, NO_EN, (EN1 + CLK4), Slot_Legal(s_tc_psk_tc_bds       ), {        0},         0,         0 }, /* psk tc     */ 
        { SLOT_P106, NO_EN, (EN1 + CLK5), Slot_Legal(s_tc_psk_5v_5v_bds    ), {        0},         0,         0 }, /* psk 5v 5v  */ 
        { SLOT_P107, NO_EN, (EN1 + CLK6), Slot_Legal(s_tc_psk_2v_5v_bds    ), {        0},         0,         0 }, /* psk 2v 5v  */ 
        { SLOT_P108, NO_EN, (EN1 + CLK7), Slot_Legal(s_tc_psk_2v_5v_bds    ), {        0},         0,         0 }  /* psk 2v 5v  */ 
    } ;

/*------------------------------------------------------------------------------------
 *      TC 2 CRATE
 *------------------------------------------------------------------------------------
 */
static SLOT_INFO tc_2_config [] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_tc_2_bp_bds         ), {        0},         0,         0 }, /* Backplane  */ 
        { SLOT_P8,   NO_EN, (EN1 + CLK0), Slot_Legal(s_tc_2_psc_bds        ), {        0},         0,         0 }, /* PS Control */

        { SLOT_P9,   NO_EN, (EN0 + CLK0), Slot_Legal(s_tc_lbif_bds         ), {        0},         0,         0 }, /* LBIF       */ 
        { SLOT_P10,  NO_EN, (EN0 + CLK1), Slot_Legal(s_tc_ebif_bds         ), {        0},         0,         0 }, /* EBIF       */ 
        { SLOT_P11,      1, (EN0 + CLK3), Slot_Legal(s_tc_pm_event_bds     ), { SLOT_P11},  SLOT_P11,  SLOT_P13 }, /* PM event   (1st bd) */ 
        { SLOT_P12,  NO_EN, (EN0 + CLK4), Slot_Legal(s_tc_pm_count_bds     ), { SLOT_P11},         2,         2 }, /* PM counter (2nd bd) */ 
        { SLOT_P13,  NO_EN, (EN0 + CLK5), Slot_Legal(s_tc_pm_clk_gen_bds   ), { SLOT_P11},         3,         3 }, /* PM clk gen (3rd bd) */ 
    } ;

//Digital boards in Fusion VME Crate
//VME crate TPAT boards
static WORD hf_dig_vme_tpat_bds[] =
{ TYPE_TPAT2_BD,  0,
  TYPE_TPAT2A_BD, 0,
  TYPE_TPATHF_BD, 0,
  TYPE_TPATNT_BD, 0
};

//VME crate TLBD boards
static WORD hf_dig_vme_tlbd_bds[] =
{ TYPE_TLBD_BD,  0,
  TYPE_TLBD2_BD, 0
};

/*------------------------------------------------------------------------------------
 *      FUSION VME CRATE
 *------------------------------------------------------------------------------------
 */
static SLOT_INFO vme_config [] =
    {
        /* slot,      tm_en,   eeprom,      legal_ct, legal_list_pointer*/
        { SLOT_BP,    NO_EN,  EE_BACKPLANE, Slot_Legal(s_vme_bp_bds           ),   {        0},         0,         0 }, /* Backplane  */
        //digital boards - TPAT and TLBD, TLBD2
        { SLOT_P6,    NO_EN, 0,            Slot_Legal(hf_dig_vme_tpat_bds), {0}, 0, 0 },  //tpat
        { SLOT_P7,    NO_EN, 0,            Slot_Legal(hf_dig_vme_tlbd_bds), {0}, 0, 0 },   //tlbd
        { SLOT_P9,    NO_EN, (EN2 + CLK0), Slot_Legal(s_vme_action_bus_dist_bds),  {        0},         0,         0 }, /* ACTION_BUS_DIST_BOARD */
        { SLOT_P10,   NO_EN, (EN0 + CLK0), Slot_Legal(s_vme_glbif_bds       ),     {        0},         0,         0 }, /* GLBIF */
        { SLOT_P11,   NO_EN, (EN1 + CLK0), Slot_Legal(s_vme_ps_control_bds  ),     {        0},         0,         0 }, /* FUSION_VME_PS_CONTROL */
        { SLOT_P12,   1,     (EN6 + CLK0), Slot_Legal(s_vme_pm_combo_bds     ),    { SLOT_P12},         0,         0 }, /* PM_COMBO */
        { SLOT_P13,   NO_EN, (EN5 + CLK0), Slot_Legal(s_vme_pm_clk_gen_bds   ),    { SLOT_P13},         0,         0 }, /* PM_CLK_GEN  */ 
        { SLOT_P14,   1,     (EN3 + CLK0), Slot_Legal(s_vme_pm_event_bds ),        { SLOT_P14},         0,         0 }, /* PM_EVENT, PM_CLK_DISTRIBUTION, etc */  
        { SLOT_P15,   NO_EN, (EN4 + CLK0), Slot_Legal(s_vme_pm_count_bds     ),    { SLOT_P15},         0,         0 }, /* PM_COUNTER */ 
        { SLOT_P212,  NO_EN, (EN7 + CLK0), Slot_Legal(s_vme_pm_combo_cif_bds),     { SLOT_P212},        0,         0 } /* PM_COMBO_CIF */
    } ;


/*------------------------------------------------------------------------------------
 *      ANALOG CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO ana_a_config[] =
    { 
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_ana_bp_bds          ), {         0},         0,         0 },  /* Analog backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 },  /* Crate Controller */
        { SLOT_P2,       0, (EN0 + CLK1), Slot_Legal(s_ana_a_utm_bds       ), {TM_USER_TM},   SLOT_P2,   SLOT_P3 },  /* User TM Control #1 */
        { SLOT_P3,   NO_EN, (EN0 + CLK2), Slot_Legal(s_ana_a_utm_ana_bds   ), {   SLOT_P2},         0,         0 },  /* User TM Analog #1 */
        { SLOT_P4,       1, (EN0 + CLK3), Slot_Legal(s_ana_a_utm_bds       ), {TM_USER_TM},   SLOT_P4,   SLOT_P5 },  /* User TM Control #2 */
        { SLOT_P5,   NO_EN, (EN0 + CLK4), Slot_Legal(s_ana_a_utm_ana_bds   ), {   SLOT_P4},         0,         0 },  /* User TM Analog #2 */
        { SLOT_P6,       2, (EN0 + CLK5), Slot_Legal(s_ana_spare_bds       ), {TM_USER_TM},   SLOT_P6,   SLOT_P6 },  /* Spare (User TM) */
        { SLOT_P7,       3, (EN0 + CLK6), Slot_Legal(s_dps_ctrl_bds        ), {    TM_DPS},   SLOT_P7,   SLOT_P9 },  /* DPS (Analog) Pin Control */
        /*
         ****************************************
         * The following two lines are incorrect.
         * DPS source boards give you two channels
         * per board, not 4 as is indicated here.
         *
         * This mistake is being overlooked since
         * it is unknown what will break.
         ****************************************
         */
        { SLOT_P8,   NO_EN, (EN0 + CLK7), Slot_Legal(s_dps_src_bds         ), {   SLOT_P7},         1,         4 },  /* DPS #1 */
        { SLOT_P9,   NO_EN, (EN1 + CLK0), Slot_Legal(s_dps_src_bds         ), {   SLOT_P7},         5,         8 },  /* DPS #2 */
        { SLOT_P10,      4, (EN1 + CLK1), Slot_Legal(s_ana_tmu_ctrl_bds    ), {    TM_TMU},  SLOT_P10,  SLOT_P12 },  /* TMU Control */
        { SLOT_P11,  NO_EN, (EN1 + CLK2), Slot_Legal(s_ana_tmu_dig_bds     ), {  SLOT_P10},         0,         0 },  /* TMU Digital */
        { SLOT_P12,  NO_EN, (EN1 + CLK3), Slot_Legal(s_ana_tmu_ana_bds     ), {  SLOT_P10},         0,         0 },  /* TMU Analog */
        { SLOT_P13,      6, (EN1 + CLK4), Slot_Legal(s_ana_tm_mtx_bds      ), {         0},         0,         0 },  /* TM Matrix #1 */
        { SLOT_P14,      7, (EN1 + CLK5), Slot_Legal(s_ana_tm_mtx_bds      ), {         0},         0,         0 },  /* TM Matrix #2 */
        { SLOT_P15,  NO_EN, (EN1 + CLK6), Slot_Legal(s_ana_ms_relay_bds    ), {  SLOT_P17},         0,         0 },  /* MS Relay */
        { SLOT_P16,  NO_EN, (EN1 + CLK7), Slot_Legal(s_ana_ms_ana_bds      ), {  SLOT_P17},         0,         0 },  /* MS Analog */
        { SLOT_P17,      8, (EN2 + CLK0), Slot_Legal(s_ana_ms_ctrl_bds     ), {    TM_MS},   SLOT_P15,  SLOT_P18 },  /* MS Control */
        { SLOT_P18,  NO_EN, (EN2 + CLK1), Slot_Legal(s_ana_ms_accel_bds    ), {  SLOT_P17},         0,         0 },  /* MS Accelerator */
        { SLOT_P101, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 },  /* PS CONTROL */
        { SLOT_P102, NO_EN, (EN2 + CLK3), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V */      
        { SLOT_P103, NO_EN, (EN2 + CLK4), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V */
        { SLOT_P104, NO_EN, (EN2 + CLK5), Slot_Legal(s_psk_5v_48v_bds      ), {         0},         0,         0 },  /* PSK_5V_48V */
        { SLOT_P105, NO_EN, (EN2 + CLK6), Slot_Legal(s_psk_5v_48v_bds      ), {         0},         0,         0 },  /* PSK_5V_48V */
        { SLOT_P106, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V */
        { SLOT_P107, NO_EN, (EN3 + CLK0), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V */
        { SLOT_P108, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_48v_48v_bds     ), {         0},         0,         0 },  /* PSK_48V_48V */
        { SLOT_P109, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V */
        { SLOT_P110, NO_EN, (EN3 + CLK3), Slot_Legal(s_ana_psk_mss_bds     ), {         0},         0,         0 },  /* PSK_MS_S */
        { SLOT_P111, NO_EN, (EN3 + CLK4), Slot_Legal(s_ana_psk_msm_bds     ), {         0},         0,         0 },  /* PSK_MS_M */
        { SLOT_P112, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 }   /* PSK_5V_5V */
    } ;

static SLOT_INFO ana_b_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_ana_bp_bds          ), {         0},         0,         0 },  /* Analog backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 },  /* Crate Controller */
        { SLOT_P2,       0, (EN0 + CLK1), Slot_Legal(s_ana_b_utm_bds       ), {TM_USER_TM},   SLOT_P2,   SLOT_P3 },  /* User TM Control #1 */
        { SLOT_P3,   NO_EN, (EN0 + CLK2), Slot_Legal(s_ana_b_utm_ana_bds   ), {   SLOT_P2},         0,         0 },  /* User TM Analog #1 */
        { SLOT_P4,       1, (EN0 + CLK3), Slot_Legal(s_ana_b_utm_bds       ), {TM_USER_TM},   SLOT_P4,   SLOT_P5 },  /* User TM Control #2 */
        { SLOT_P5,   NO_EN, (EN0 + CLK4), Slot_Legal(s_ana_b_utm_ana_bds   ), {   SLOT_P4},         0,         0 },  /* User TM Analog #2 */
        { SLOT_P6,       2, (EN0 + CLK5), Slot_Legal(s_ana_spare_bds       ), {TM_USER_TM},   SLOT_P6,   SLOT_P6 },  /* Spare */
        { SLOT_P7,       3, (EN0 + CLK6), Slot_Legal(s_dps_ctrl_bds        ), {    TM_DPS},   SLOT_P7,   SLOT_P9 },  /* Analog Pin Control */
        /*
         ****************************************
         * The following two lines are incorrect.
         * DPS source boards give you two channels
         * per board, not 4 as is indicated here.
         *
         * This mistake is being overlooked since
         * it is unknown what will break.
         ****************************************
         */
        { SLOT_P8,   NO_EN, (EN0 + CLK7), Slot_Legal(s_dps_src_bds         ), {   SLOT_P7},         1,         4 },  /* DPS #1 */
        { SLOT_P9,   NO_EN, (EN1 + CLK0), Slot_Legal(s_dps_src_bds         ), {   SLOT_P7},         5,         8 },  /* DPS #2 */
        { SLOT_P10,      4, (EN1 + CLK1), Slot_Legal(s_ana_tmu_ctrl_bds    ), {    TM_TMU},  SLOT_P10,  SLOT_P12 },  /* TMU Control */
        { SLOT_P11,  NO_EN, (EN1 + CLK2), Slot_Legal(s_ana_tmu_dig_bds     ), {  SLOT_P10},         0,         0 },  /* TMU Digital */
        { SLOT_P12,  NO_EN, (EN1 + CLK3), Slot_Legal(s_ana_tmu_ana_bds     ), {  SLOT_P10},         0,         0 },  /* TMU Analog */
        { SLOT_P13,      6, (EN1 + CLK4), Slot_Legal(s_ana_tm_mtx_bds      ), {         0},         0,         0 },  /* TM Matrix #1 */
        { SLOT_P14,      7, (EN1 + CLK5), Slot_Legal(s_ana_tm_mtx_bds      ), {         0},         0,         0 },  /* TM Matrix #2 */
        { SLOT_P15,  NO_EN, (EN1 + CLK6), Slot_Legal(s_ana_ms_relay_bds    ), {  SLOT_P17},         0,         0 },  /* MS Relay */
        { SLOT_P16,  NO_EN, (EN1 + CLK7), Slot_Legal(s_ana_ms_ana_bds      ), {  SLOT_P17},         0,         0 },  /* MS Analog */
        { SLOT_P17,      8, (EN2 + CLK0), Slot_Legal(s_ana_ms_ctrl_bds     ), {    TM_MS},   SLOT_P15,  SLOT_P18 },  /* MS Control */
        { SLOT_P18,  NO_EN, (EN2 + CLK1), Slot_Legal(s_ana_ms_accel_bds    ), {  SLOT_P17},         0,         0 },  /* MS Accelerator */
        { SLOT_P101, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 },  /* PS CONTROL */
        { SLOT_P102, NO_EN, (EN2 + CLK3), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V */      
        { SLOT_P103, NO_EN, (EN2 + CLK4), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V */
        { SLOT_P104, NO_EN, (EN2 + CLK5), Slot_Legal(s_psk_5v_48v_bds      ), {         0},         0,         0 },  /* PSK_5V_48V */
        { SLOT_P105, NO_EN, (EN2 + CLK6), Slot_Legal(s_psk_5v_48v_bds      ), {         0},         0,         0 },  /* PSK_5V_48V */
        { SLOT_P106, NO_EN, (EN2 + CLK7), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V */
        { SLOT_P107, NO_EN, (EN3 + CLK0), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V */
        { SLOT_P108, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_48v_48v_bds     ), {         0},         0,         0 },  /* PSK_48V_48V */
        { SLOT_P109, NO_EN, (EN2 + CLK2), Slot_Legal(s_psk_48v_48v_bds     ), {         0},         0,         0 },  /* PSK_48V_48V */
        { SLOT_P110, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V */
        { SLOT_P111, NO_EN, (EN3 + CLK3), Slot_Legal(s_ana_psk_mss_bds     ), {         0},         0,         0 },  /* PSK_MS_S */
        { SLOT_P112, NO_EN, (EN3 + CLK4), Slot_Legal(s_ana_psk_msm_bds     ), {         0},         0,         0 },  /* PSK_MS_M */
        { SLOT_P113, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V */
        { SLOT_P202, NO_EN, (EN7 + CLK1), Slot_Legal(s_ana_b_utm_cif_bds   ), {TM_USER_TM},   SLOT_P2,   SLOT_P2 },  /* User TM Control #1 CIF*/
        { SLOT_P204, NO_EN, (EN7 + CLK3), Slot_Legal(s_ana_b_utm_cif_bds   ), {TM_USER_TM},   SLOT_P4,   SLOT_P4 },  /* User TM Control #2 CIF*/
    } ;

/*------------------------------------------------------------------------------------
 *      PIN CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO pin_a_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_pin_bp_bds          ), {         0},         0,         0 },  /* Pin backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 },  /* Crate Control */
        { SLOT_P2,   NO_EN, (EN0 + CLK1), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},         1,         4 },  /* Analog Pin Source:   1-4  */
        { SLOT_P3,   NO_EN, (EN0 + CLK2), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},         5,         8 },  /* Analog Pin Source:   5-8  */
        { SLOT_P4,   NO_EN, (EN0 + CLK3), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},         9,        12 },  /* Analog Pin Source:   9-12 */
        { SLOT_P5,       0, (EN0 + CLK4), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P2,  SLOT_P8 },  /* Analog Pin Control:  1-24 */
        { SLOT_P6,   NO_EN, (EN0 + CLK5), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},        13,        16 },  /* Analog Pin Source:  13-16 */
        { SLOT_P7,   NO_EN, (EN0 + CLK6), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},        17,        20 },  /* Analog Pin Source:  17-20 */
        { SLOT_P8,   NO_EN, (EN0 + CLK7), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},        21,        24 },  /* Analog Pin Source:  21-24 */
        { SLOT_P9,   NO_EN, (EN1 + CLK0), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #1 */
        { SLOT_P10,  NO_EN, (EN1 + CLK1), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #2 */
        { SLOT_P11,  NO_EN, (EN1 + CLK2), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #3 */
        { SLOT_P12,  NO_EN, (EN1 + CLK3), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #4 */
        { SLOT_P13,  NO_EN, (EN1 + CLK4), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},         1,         4 },  /* Analog Pin Source:  25-28 */
        { SLOT_P14,  NO_EN, (EN1 + CLK5), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},         5,         8 },  /* Analog Pin Source:  29-32 */
        { SLOT_P15,  NO_EN, (EN1 + CLK6), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},         9,        12 },  /* Analog Pin Source:  30-36 */
        { SLOT_P16,      1, (EN1 + CLK7), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P13, SLOT_P19},  /* Analog Pin Control: 25-28 */
        { SLOT_P17,  NO_EN, (EN2 + CLK0), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},        13,        16 },  /* Analog Pin Source:  37-40 */
        { SLOT_P18,  NO_EN, (EN2 + CLK1), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},        17,        20 },  /* Analog Pin Source:  41-44 */
        { SLOT_P19,  NO_EN, (EN2 + CLK2), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},        21,        24 },  /* Analog Pin Source:  45-48 */
        { SLOT_P20,      2, (EN2 + CLK3), Slot_Legal(s_pin_cbits_bds       ), {         0},         0,         0 },  /* C-Bits 64 */
        { SLOT_P21,      3, (EN2 + CLK4), Slot_Legal(s_pin_spare_bds       ), {         0},         0,         0 },  /* Spare-1 */
        { SLOT_P22,      4, (EN2 + CLK5), Slot_Legal(s_pin_ph_ctrl_bds     ), {         0},         0,         0 },  /* PH Control */ 
        { SLOT_P101, NO_EN, (EN2 + CLK6), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 },  /* PS_CONTROL  */
        { SLOT_P102, NO_EN, (EN2 + CLK7), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V    */
        { SLOT_P103, NO_EN, (EN3 + CLK0), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V   */
        { SLOT_P104, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_95v_95V_bds     ), {         0},         0,         0 },  /* PSK_95V_95V  */
        { SLOT_P105, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V    */
        { SLOT_P106, NO_EN, (EN3 + CLK3), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V  */
        { SLOT_P107, NO_EN, (EN3 + CLK4), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V    */
        { SLOT_P108, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_95v_95V_bds     ), {         0},         0,         0 },  /* PSK_95V_95V  */
        { SLOT_P109, NO_EN, (EN3 + CLK6), Slot_Legal(s_psk_40v_40v_bds     ), {         0},         0,         0 },  /* PSK_40V_40V  */
        { SLOT_P110, NO_EN, (EN3 + CLK7), Slot_Legal(s_pin_psk_th_bds      ), {         0},         0,         0 },  /* PSK_TH       */
        { SLOT_P111, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V   */
        { SLOT_P112, NO_EN, (EN4 + CLK1), Slot_Legal(s_pin_psk_utm_bds     ), {         0},         0,         0 }   /* PSK_USER_TM  */
    } ;

static SLOT_INFO pin_b_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_pin_bp_bds          ), {         0},         0,         0 },  /* Pin backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 },  /* Crate Control */
        { SLOT_P2,   NO_EN, (EN0 + CLK1), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},         1,         4 },  /* Analog Pin Source:   1-4  */
        { SLOT_P3,   NO_EN, (EN0 + CLK2), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},         5,         8 },  /* Analog Pin Source:   5-8  */
        { SLOT_P4,   NO_EN, (EN0 + CLK3), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},         9,        12 },  /* Analog Pin Source:   9-12 */
        { SLOT_P5,       0, (EN0 + CLK4), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P2,  SLOT_P8 },  /* Analog Pin Control:  1-24 */
        { SLOT_P6,   NO_EN, (EN0 + CLK5), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},        13,        16 },  /* Analog Pin Source:  13-16 */
        { SLOT_P7,   NO_EN, (EN0 + CLK6), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},        17,        20 },  /* Analog Pin Source:  17-20 */
        { SLOT_P8,   NO_EN, (EN0 + CLK7), Slot_Legal(s_pin_ap_src_bds      ), {   SLOT_P5},        21,        24 },  /* Analog Pin Source:  21-24 */
        { SLOT_P9,   NO_EN, (EN1 + CLK0), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #1 */
        { SLOT_P10,  NO_EN, (EN1 + CLK1), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #2 */
        { SLOT_P11,  NO_EN, (EN1 + CLK2), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #3 */
        { SLOT_P12,  NO_EN, (EN1 + CLK3), Slot_Legal(s_pin_matrix_bds      ), {         0},         0,         0 },  /* Pin Matrix 4x24 #4 */
        { SLOT_P13,  NO_EN, (EN1 + CLK4), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},         1,         4 },  /* Analog Pin Source:  25-28 */
        { SLOT_P14,  NO_EN, (EN1 + CLK5), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},         5,         8 },  /* Analog Pin Source:  29-32 */
        { SLOT_P15,  NO_EN, (EN1 + CLK6), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},         9,        12 },  /* Analog Pin Source:  30-36 */
        { SLOT_P16,      1, (EN1 + CLK7), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P13, SLOT_P19},  /* Analog Pin Control: 25-28 */
        { SLOT_P17,  NO_EN, (EN2 + CLK0), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},        13,        16 },  /* Analog Pin Source:  37-40 */
        { SLOT_P18,  NO_EN, (EN2 + CLK1), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},        17,        20 },  /* Analog Pin Source:  41-44 */
        { SLOT_P19,  NO_EN, (EN2 + CLK2), Slot_Legal(s_pin_ap_src_bds      ), {  SLOT_P16},        21,        24 },  /* Analog Pin Source:  45-48 */
        { SLOT_P20,      2, (EN2 + CLK3), Slot_Legal(s_pin_cbits_bds       ), {         0},         0,         0 },  /* C-Bits 64 */
        { SLOT_P21,      3, (EN2 + CLK4), Slot_Legal(s_pin_spare_bds       ), {         0},         0,         0 },  /* Spare-1 */
        { SLOT_P22,      5, (EN5 + CLK5), Slot_Legal(s_pin_laser_bds       ), {         0},         0,         0 },  /* Laser InterFace */
        { SLOT_P23,      4, (EN5 + CLK4), Slot_Legal(s_pin_ph_ctrl_bds     ), {         0},         0,         0 },  /* PH CONTROL */
        { SLOT_P101, NO_EN, (EN2 + CLK6), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P113 },  /* PS_CONTROL  */
        { SLOT_P102, NO_EN, (EN2 + CLK7), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V    */
        { SLOT_P103, NO_EN, (EN3 + CLK0), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V   */
        { SLOT_P104, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_95v_95V_bds     ), {         0},         0,         0 },  /* PSK_95V_95V  */
        { SLOT_P105, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V    */
        { SLOT_P106, NO_EN, (EN3 + CLK3), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V  */
        { SLOT_P107, NO_EN, (EN3 + CLK4), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 },  /* PSK_5V_5V    */
        { SLOT_P108, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_95v_95V_bds     ), {         0},         0,         0 },  /* PSK_95V_95V  */
        { SLOT_P109, NO_EN, (EN3 + CLK6), Slot_Legal(s_psk_40v_40v_bds     ), {         0},         0,         0 },  /* PSK_40V_40V  */
        { SLOT_P110, NO_EN, (EN3 + CLK7), Slot_Legal(s_pin_psk_th_bds      ), {         0},         0,         0 },  /* PSK_TH       */
        { SLOT_P111, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V   */
        { SLOT_P112, NO_EN, (EN4 + CLK1), Slot_Legal(s_pin_psk_utm_bds     ), {         0},         0,         0 },  /* PSK_USER_TM  */
        { SLOT_P113, NO_EN, (EN5 + CLK1), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 }   /* PSK_5V_5V */
    } ;

static SLOT_INFO pin_96_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_96pin_bp_bds        ), {         0},         0,         0 },  /* Pin backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 },  /* Crate Control */
        { SLOT_P2,       0, (EN0 + CLK1), Slot_Legal(s_pin_cbits_option_bds), {         0},         0,         0 },  /* C-Bits 64 or option slot  */
        { SLOT_P3,       1, (EN0 + CLK2), Slot_Legal(s_pin_ph_ctrl_bds     ), {         0},         0,         0 },  /* PH CONTROL */
        { SLOT_P4,       2, (EN0 + CLK3), Slot_Legal(s_pin_cbits_option_bds), {         0},         0,         0 },  /* C-Bits 64 or option slot  */
        { SLOT_P5,       3, (EN0 + CLK4), Slot_Legal(s_pin_ph_ctrl_bds     ), {         0},         0,         0 },  /* PH CONTROL */
        { SLOT_P6,       4, (EN0 + CLK5), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P7,  SLOT_P9 },  /* Analog Pin Control: 1-24 */
        { SLOT_P7,   NO_EN, (EN0 + CLK6), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P6},         1,         8 },  /* Analog Pin Source:  1-8  */
        { SLOT_P8,   NO_EN, (EN0 + CLK7), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P6},         9,        16 },  /* Analog Pin Source:  9-16 */
        { SLOT_P9,   NO_EN, (EN1 + CLK0), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P6},        17,        24 },  /* Analog Pin Source: 17-24 */
        { SLOT_P10,      5, (EN1 + CLK1), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P11, SLOT_P13},  /* Analog Pin Control:25-48 */
        { SLOT_P11,  NO_EN, (EN1 + CLK2), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P10},        1,         8 },  /* Analog Pin Source: 25-32 */
        { SLOT_P12,  NO_EN, (EN1 + CLK3), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P10},        9,        16 },  /* Analog Pin Source: 33-40 */
        { SLOT_P13,  NO_EN, (EN1 + CLK4), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P10},       17,        24 },  /* Analog Pin Source: 41-48 */
        { SLOT_P14,      6, (EN1 + CLK5), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P15, SLOT_P17},  /* Analog Pin Control:49-72 */
        { SLOT_P15,  NO_EN, (EN1 + CLK6), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P14},        1,         8 },  /* Analog Pin Source: 49-56 */
        { SLOT_P16,  NO_EN, (EN1 + CLK7), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P14},        9,        16 },  /* Analog Pin Source: 57-64 */
        { SLOT_P17,  NO_EN, (EN2 + CLK0), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P14},       17,        24 },  /* Analog Pin Source: 65-72 */
        { SLOT_P18,      7, (EN2 + CLK1), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P19, SLOT_P21},  /* Analog Pin Control:73-96 */
        { SLOT_P19,  NO_EN, (EN2 + CLK2), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P18},        1,         8 },  /* Analog Pin Source: 73-80 */
        { SLOT_P20,  NO_EN, (EN2 + CLK3), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P18},        9,        16 },  /* Analog Pin Source: 81-88 */
        { SLOT_P21,  NO_EN, (EN2 + CLK4), Slot_Legal(s_pin_ap_oct_src_bds  ), {   SLOT_P18},       17,        24 },  /* Analog Pin Source: 89-96 */
        { SLOT_P101, NO_EN, (EN2 + CLK6), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P113 },  /* PS_CONTROL     */
        { SLOT_P102, NO_EN, (EN2 + CLK7), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V      */
        { SLOT_P103, NO_EN, (EN3 + CLK0), Slot_Legal(s_psk_all_5v_12v_bds  ), {         0},         0,         0 },  /* PSK_5V_12V     */
        { SLOT_P104, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_15v_15v_hd_bds  ), {         0},         0,         0 },  /* PSK_15V_15V_HD */
        { SLOT_P105, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_48v_48v_2_bds   ), {         0},         0,         0 },  /* PSK_48V_48V    */
        { SLOT_P106, NO_EN, (EN3 + CLK3), Slot_Legal(s_psk_48v_48v_2_bds   ), {         0},         0,         0 },  /* PSK_48V_48V    */
        { SLOT_P107, NO_EN, (EN3 + CLK4), Slot_Legal(s_psk_40v_40v_bds     ), {         0},         0,         0 },  /* PSK_40V_40V    */
        { SLOT_P108, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_all_5v_12v_bds  ), {         0},         0,         0 },  /* PSK_5V_12V     */
        { SLOT_P109, NO_EN, (EN3 + CLK6), Slot_Legal(s_psk_48v_48v_2_bds   ), {         0},         0,         0 },  /* PSK_48V_48V    */
        { SLOT_P110, NO_EN, (EN3 + CLK7), Slot_Legal(s_psk_48v_48v_2_bds   ), {         0},         0,         0 },  /* PSK_48V_48V    */
        { SLOT_P111, NO_EN, (EN4 + CLK0), Slot_Legal(s_pin_psk_th_bds      ), {         0},         0,         0 },  /* PSK_TH         */
        { SLOT_P112, NO_EN, (EN4 + CLK1), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V     */
        { SLOT_P113, NO_EN, (EN5 + CLK1), Slot_Legal(s_pin_psk_utm_bds     ), {         0},         0,         0 },  /* PSK_USER_TM    */
        { SLOT_P206, NO_EN, (EN4 + CLK2), Slot_Legal(s_pin_ap_ctrl_cif_bds ), {TM_ANALOG_PIN},SLOT_P6,   SLOT_P6 },  /* AP Control CIF 1-24  */
        { SLOT_P210, NO_EN, (EN4 + CLK3), Slot_Legal(s_pin_ap_ctrl_cif_bds ), {TM_ANALOG_PIN},SLOT_P10,  SLOT_P10},  /* AP Control CIF 25-48 */
        { SLOT_P214, NO_EN, (EN4 + CLK4), Slot_Legal(s_pin_ap_ctrl_cif_bds ), {TM_ANALOG_PIN},SLOT_P14,  SLOT_P14},  /* AP Control CIF 49-72 */
        { SLOT_P218, NO_EN, (EN4 + CLK5), Slot_Legal(s_pin_ap_ctrl_cif_bds ), {TM_ANALOG_PIN},SLOT_P18,  SLOT_P18},  /* AP Control CIF 73-96 */
    } ;

/*------------------------------------------------------------------------------------
 *      DPS CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO dps_config [] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_dps_bp_bds          ), {         0},         0,         0 }, /* Backplane  */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 }, /* crate ctrl */
        { SLOT_P2,   NO_EN, (EN1 + CLK0), Slot_Legal(s_dps_src_bds         ), {   SLOT_P4},         1,         2 }, /* DPS src    */
        { SLOT_P3,   NO_EN, (EN1 + CLK1), Slot_Legal(s_dps_src_bds         ), {   SLOT_P4},         3,         4 }, /* DPS src    */
        { SLOT_P4,       0, (EN1 + CLK2), Slot_Legal(s_dps_ctrl_bds        ), {    TM_DPS},   SLOT_P2,   SLOT_P6 }, /* DPS ctrl   */
        { SLOT_P5,   NO_EN, (EN1 + CLK3), Slot_Legal(s_dps_src_bds         ), {   SLOT_P4},         5,         6 }, /* DPS src    */
        { SLOT_P6,   NO_EN, (EN1 + CLK4), Slot_Legal(s_dps_src_bds         ), {   SLOT_P4},         7,         8 }, /* DPS src    */
        { SLOT_P7,   NO_EN, (EN1 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P8,   NO_EN, (EN1 + CLK6), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P9,   NO_EN, (EN2 + CLK0), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P10,      1, (EN2 + CLK1), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P11,  NO_EN, (EN2 + CLK2), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P12,  NO_EN, (EN2 + CLK3), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P13,  NO_EN, (EN2 + CLK4), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P14,  NO_EN, (EN2 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P15,  NO_EN, (EN2 + CLK6), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P101, NO_EN, (EN3 + CLK0), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P113 }, /* PS control */
        { SLOT_P102, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 }, /* psk 5v12v  */
        { SLOT_P103, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 }, /* psk 2v5v   */
        { SLOT_P104, NO_EN, (EN3 + CLK3), Slot_Legal(s_psk_5v_5v_bds       ), {         0},         0,         0 }, /* psk 5v5v   */
        { SLOT_P105, NO_EN, (EN3 + CLK4), Slot_Legal(s_psk_48v_48v_bds     ), {         0},         0,         0 }, /* psk 48v48v */
        { SLOT_P106, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_48v_48v_bds     ), {         0},         0,         0 }, /* psk 48v48v */
        { SLOT_P107, NO_EN, (EN3 + CLK6), Slot_Legal(s_psk_48v_48v_bds     ), {         0},         0,         0 }, /* psk 48v48v */
        { SLOT_P108, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_48v_48v_bds     ), {         0},         0,         0 }, /* psk 48v48v */
        { SLOT_P109, NO_EN, (EN4 + CLK1), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 }, /* psk 15v15v */
        { SLOT_P110, NO_EN, (EN4 + CLK2), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P111, NO_EN, (EN4 + CLK3), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P112, NO_EN, (EN4 + CLK4), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
        { SLOT_P113, NO_EN, (EN4 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* spare      */
    } ;

/*------------------------------------------------------------------------------------
 *      RF CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO rf_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_rf_bp_bds           ), {         0},         0,         0 },  /* RF backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 },  /* Crate Controller */
        { SLOT_P2,       0, (EN0 + CLK1), Slot_Legal(s_rf_ctrl_bds         ), {TM_USER_TM},   SLOT_P2,   SLOT_P8 },  /* RF01 UTM Control #A */
        { SLOT_P3,   NO_EN, (EN0 + CLK2), Slot_Legal(s_rf_audio_if_bds     ), {   SLOT_P2},         2,         2 },  /* RF01 Audio Interface #A */
        { SLOT_P4,   NO_EN, (EN0 + CLK3), Slot_Legal(s_rf_gen_if_bds       ), {   SLOT_P2},         3,         3 },  /* RF01 Generator Interface #1A */
        { SLOT_P5,   NO_EN, (EN0 + CLK4), Slot_Legal(s_spare_bds           ), {   SLOT_P2},         4,         4 },  /* RF Spare #1A */
        { SLOT_P6,   NO_EN, (EN0 + CLK5), Slot_Legal(s_rf_gen_if_bds       ), {   SLOT_P2},         5,         5 },  /* RF01 Generator Interface #2A */
        { SLOT_P7,   NO_EN, (EN0 + CLK6), Slot_Legal(s_spare_bds           ), {   SLOT_P2},         6,         6 },  /* RF Spare #2A */
        { SLOT_P8,   NO_EN, (EN0 + CLK7), Slot_Legal(s_spare_bds           ), {   SLOT_P2},         7,         7 },  /* RF Spare #3A */
        { SLOT_P9,       1, (EN1 + CLK1), Slot_Legal(s_rf_ctrl_bds         ), {TM_USER_TM},   SLOT_P9,  SLOT_P15 },  /* RF01 UTM Control #B */
        { SLOT_P10,  NO_EN, (EN1 + CLK2), Slot_Legal(s_rf_audio_if_bds     ), {   SLOT_P9},         2,         2 },  /* RF01 Audio Interface #B */
        { SLOT_P11,  NO_EN, (EN1 + CLK3), Slot_Legal(s_rf_gen_if_bds       ), {   SLOT_P9},         3,         3 },  /* RF01 Generator Interface #1B */
        { SLOT_P12,  NO_EN, (EN1 + CLK4), Slot_Legal(s_spare_bds           ), {   SLOT_P9},         4,         4 },  /* RF Spare #1B */
        { SLOT_P13,  NO_EN, (EN1 + CLK5), Slot_Legal(s_rf_gen_if_bds       ), {   SLOT_P9},         5,         5 },  /* RF01 Generator Interface #2B */
        { SLOT_P14,  NO_EN, (EN1 + CLK6), Slot_Legal(s_spare_bds           ), {   SLOT_P9},         6,         6 },  /* RF Spare #2B */
        { SLOT_P15,  NO_EN, (EN1 + CLK7), Slot_Legal(s_spare_bds           ), {   SLOT_P9},         7,         7 },  /* RF Spare #3B */
        { SLOT_P101, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P113 },  /* PS CONTROL */
        { SLOT_P102, NO_EN, (EN2 + CLK3), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V */      
        { SLOT_P103, NO_EN, (EN2 + CLK4), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V */
        { SLOT_P104, NO_EN, (EN2 + CLK5), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V */
        { SLOT_P105, NO_EN, (EN2 + CLK6), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /* PSK_Undetermined */
        { SLOT_P106, NO_EN, (EN2 + CLK7), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /* PSK_Undetermined */
        { SLOT_P107, NO_EN, (EN3 + CLK0), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /* PSK_Undetermined */
        { SLOT_P108, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V */
        { SLOT_P109, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V */
        { SLOT_P110, NO_EN, (EN3 + CLK3), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V */
        { SLOT_P111, NO_EN, (EN3 + CLK4), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /* PSK_Undetermined */
        { SLOT_P112, NO_EN, (EN3 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /* PSK_Undetermined */
        { SLOT_P113, NO_EN, (EN3 + CLK6), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }   /* PSK_Undetermined */
    } ;

/*------------------------------------------------------------------------------------
 *      OPTION CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO option_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_opt_bp_bds          ), {         0},         0,         0 },  /* option crate backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds      ), {         0},         0,         0 },  /* Crate Controller */
        { SLOT_P2,       0, (EN0 + CLK1), Slot_Legal(s_opt_slotA_bds       ), {      0xff},   SLOT_P2,   SLOT_P8 },  /* RF01 UTM Control or PVI PS Control #A */
        { SLOT_P3,       2, (EN0 + CLK2), Slot_Legal(s_opt_slotB_bds       ), {   SLOT_P2},         2,         2 },  /* RF01 Audio Interface or PVI TM Control #A */
        { SLOT_P4,   NO_EN, (EN0 + CLK3), Slot_Legal(s_opt_slotC_bds       ), {   SLOT_P2},         3,         3 },  /* RF01 Generator Interface #1A */
        { SLOT_P5,   NO_EN, (EN0 + CLK4), Slot_Legal(s_spare_bds           ), {   SLOT_P2},         4,         4 },  /* RF Spare #1A */
        { SLOT_P6,   NO_EN, (EN0 + CLK5), Slot_Legal(s_opt_slotE_bds       ), {   SLOT_P2},         5,         5 },  /* RF01 Generator Interface #2A */
        { SLOT_P7,       0, (EN0 + CLK6), Slot_Legal(s_opt_slot7_bds       ), {   SLOT_P7},   SLOT_P7,   SLOT_P7 },  /* TVIF01 control*/
        { SLOT_P8,   NO_EN, (EN0 + CLK7), Slot_Legal(s_spare_bds           ), {   SLOT_P2},         7,         7 },  /* RF Spare #3A */

        { SLOT_P9,       1, (EN1 + CLK1), Slot_Legal(s_opt_slotA_bds       ), {      0xff},   SLOT_P9,  SLOT_P15 },  /* RF01 UTM Control or PVI PS Control #B */
        { SLOT_P10,      3, (EN1 + CLK2), Slot_Legal(s_opt_slotB_bds       ), {   SLOT_P9},         9,         9 },  /* RF01 Audio Interface or PVI TM Control #B */
        { SLOT_P11,  NO_EN, (EN1 + CLK3), Slot_Legal(s_opt_slotC_bds       ), {   SLOT_P9},        10,        10 },  /* RF01 Generator Interface #1B */
        { SLOT_P12,  NO_EN, (EN1 + CLK4), Slot_Legal(s_spare_bds           ), {   SLOT_P9},        11,        11 },  /* RF Spare #1B */
        { SLOT_P13,  NO_EN, (EN1 + CLK5), Slot_Legal(s_opt_slotE_bds       ), {   SLOT_P9},        12,        12 },  /* RF01 Generator Interface #2B */
        { SLOT_P14,  NO_EN, (EN1 + CLK6), Slot_Legal(s_spare_bds           ), {   SLOT_P9},        13,        13 },  /* RF Spare #2B */
        { SLOT_P15,  NO_EN, (EN1 + CLK7), Slot_Legal(s_spare_bds           ), {   SLOT_P9},        14,        14 },  /* RF Spare #3B */

        { SLOT_P101, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P113 },  /* PS CONTROL */
        { SLOT_P102, NO_EN, (EN2 + CLK3), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V */      
        { SLOT_P103, NO_EN, (EN2 + CLK4), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V */
        { SLOT_P104, NO_EN, (EN2 + CLK5), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V */
        { SLOT_P105, NO_EN, (EN2 + CLK6), Slot_Legal(s_psk_opt_slot105bds  ), {         0},         0,         0 },  /* PSK_12V_12V, or TVIF01_PSK, or PSK_15V_15V */
        { SLOT_P106, NO_EN, (EN2 + CLK7), Slot_Legal(s_psk_opt_12_15_bds   ), {         0},         0,         0 },  /* PSK_12V_12V, or PSK_15V_15V */
        { SLOT_P107, NO_EN, (EN3 + CLK0), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /* PSK_Undetermined */
        { SLOT_P108, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_5v_12v_bds      ), {         0},         0,         0 },  /* PSK_5V_12V */
        { SLOT_P109, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_2v_5v_bds       ), {         0},         0,         0 },  /* PSK_2V_5V */
        { SLOT_P110, NO_EN, (EN3 + CLK3), Slot_Legal(s_psk_15v_15v_bds     ), {         0},         0,         0 },  /* PSK_15V_15V */
        { SLOT_P111, NO_EN, (EN3 + CLK4), Slot_Legal(s_psk_opt_12_15_bds   ), {         0},         0,         0 },  /* PSK_12V_12V, or PSK_15V_15V */
        { SLOT_P112, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_opt_12_15_bds   ), {         0},         0,         0 },  /* PSK_12V_12V, or PSK_15V_15V */
        { SLOT_P113, NO_EN, (EN3 + CLK6), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /* PSK_Undetermined */

        { SLOT_P200, NO_EN, (EN5 + CLK0), Slot_Legal(s_opt_ps_ch_240_50    ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P201, NO_EN, (EN5 + CLK1), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P202, NO_EN, (EN5 + CLK2), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P203, NO_EN, (EN5 + CLK3), Slot_Legal(s_opt_slotF_bds       ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P204, NO_EN, (EN5 + CLK4), Slot_Legal(s_opt_umux_240_50     ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P205, NO_EN, (EN5 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /*  */

        { SLOT_P206, NO_EN, (EN6 + CLK0), Slot_Legal(s_opt_ps_ch_240_50    ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P207, NO_EN, (EN6 + CLK1), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P208, NO_EN, (EN6 + CLK2), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P209, NO_EN, (EN6 + CLK3), Slot_Legal(s_opt_slotF_bds       ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P210, NO_EN, (EN6 + CLK4), Slot_Legal(s_opt_umux_240_50     ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P211, NO_EN, (EN6 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }   /*  */
    } ;

/*------------------------------------------------------------------------------------
 *      SLOTS for the SCANA CRATE
 *------------------------------------------------------------------------------------
 */                         
static WORD scana_bp_bds[] =
    {
        TYPE_SCANA_CRATE,   0
    };
static WORD scana_p2_bds[] =
    {
        TYPE_RF01_UTM_CONTROL,  0, TYPE_RF01_UTM_CONTROL_II,    0, TYPE_USER_TM_CONTROL,   0, TYPE_UTM_DTM_MH_CONTROL, 0, 
        TYPE_UTM_DTM_CONTROL,   0, TYPE_UTM_DTM_CONTROL,        1, TYPE_UTM_DTM_CONTROL,    2,
        TYPE_HVR_UTM_CONTROL,   0, TYPE_PVI_PSC,                0, TYPE_RF_PM_GPIB_INTFC,   0,
        TYPE_CPS_CONTROL,       0, TYPE_PPS_CONTROL,            0, TYPE_CPS_CONTROL_800,    0, TYPE_PPS_CONTROL_800,   0
    };
static WORD scana_p3_bds[] =
    {
        TYPE_RF01_AUDIO_IF,     0, TYPE_RF01_AUDIO_IF_II,    0, TYPE_PVI_CONTROL, 0,
        TYPE_RF_CNTRL_PPC603,   0, TYPE_PPC603_CONTROL,       0, TYPE_RFMP_CNTRL_PPC603, 0 
    };
static WORD scana_p4_bds[] =
    {
        TYPE_RF01_GEN_IF,       0, TYPE_RF01_GEN_IF_II,     0 
    };
static WORD scana_p5_bds[] =
    {
        TYPE_USER_TM,           0, TYPE_UTM_DTM_ANA,       0, TYPE_UTM_DTM_ANA,       1,
        TYPE_UTM_DTM_ANA,       2, TYPE_UTM_DTM_ANA2,      0, TYPE_UTM_DTM_ANA2,      1,
        TYPE_UTM_DTM_ANA2,      2, TYPE_HVR_UTM_ANALOG,     0
    };
static WORD scana_p6_bds[] =
    {
        TYPE_RF01_GEN_IF,       0
    };
static WORD scana_p9_bds[] =
    {
        TYPE_RF01_AUDIO_IF,     0, TYPE_RF01_AUDIO_IF_II,     0, TYPE_PVI_CONTROL, 0,
        TYPE_RF_CNTRL_PPC603,   0, TYPE_PPC603_CONTROL,       0, TYPE_RFMP_CNTRL_PPC603, 0 
    };
static WORD scana_p10_bds[] =
    {
        TYPE_RF01_GEN_IF_II,     0 
    };
static WORD scana_p12_bds[] =
    {
        TYPE_AP_CONTROL,        0
    };
static WORD scana_p21_bds[] =
    {
    TYPE_WBS_PADDLE, 0
    };
static WORD scana_p22_bds[] =
    {
    TYPE_DC100, 0
    };/*jrm*/
static WORD scana_p104_bds []    = 
    { 
        TYPE_PSK_5V_48V_2,  0
    } ;
static WORD scana_p111_bds[]   = 
    { 
        TYPE_PSK_MSS_2,         0
    } ;
static WORD scana_p112_bds []   = 
    { 
        TYPE_PSK_MSM_2,         0
    } ;

/*------------------------------------------------------------------------------------
 *      SCANA CRATE
 *------------------------------------------------------------------------------------
 */               
static SLOT_INFO scana_config[] =
    {
/*             slot, tm_en,       eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(scana_bp_bds       ),  {         0},          0,         0},   /* SCANA crate backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_cr_control_bds   ),  {         0},          0,         0},   /* Crate Controller */
        { SLOT_P2,       0, (EN0 + CLK1), Slot_Legal(scana_p2_bds       ),  {      0xff},    SLOT_P2,   SLOT_P6},   /* RF01 Controller, User TM Control Variations, or PVI PSC */ 
        { SLOT_P3,       1, (EN0 + CLK2), Slot_Legal(scana_p3_bds       ),  {   SLOT_P2},          2,         2},   /* RF01 Audio Interface, or PVI control */ 
        { SLOT_P4,   NO_EN, (EN0 + CLK3), Slot_Legal(scana_p4_bds       ),  {   SLOT_P2},          3,         3},   /* RF01 Generator Interface, RF02 System Interface */ 
        { SLOT_P5,   NO_EN, (EN0 + CLK4), Slot_Legal(scana_p5_bds       ),  {   SLOT_P2},          4,         4},   /* User TM Analog variations */ 
        { SLOT_P6,   NO_EN, (EN0 + CLK5), Slot_Legal(scana_p6_bds       ),  {   SLOT_P2},          5,         5},   /* RF01 Generator Interface */ 
        { SLOT_P7,       3, (EN0 + CLK6), Slot_Legal(s_pin_ph_ctrl_bds  ),  {         0},          0,         0},   /* PH Control #1 */ 
        { SLOT_P8,       4, (EN0 + CLK7), Slot_Legal(scana_p2_bds       ),  {      0xff},    SLOT_P8,  SLOT_P10},   /* RF01 TM Control, or PVI PSC */        
        { SLOT_P9,       5, (EN1 + CLK2), Slot_Legal(scana_p9_bds       ),  {   SLOT_P8},          8,         8},   /* RF01 Audio Interface, or PVI Control */ 
        { SLOT_P10,  NO_EN, (EN1 + CLK1), Slot_Legal(scana_p10_bds      ),  {   SLOT_P8},          9,         9},   /* RF02 System Interface */ 
        { SLOT_P11,      6, (EN1 + CLK0), Slot_Legal(s_pin_ph_ctrl_bds  ),  {         0},          0,         0},   /* PH Control #2 */ 
        { SLOT_P12,      7, (EN1 + CLK3), Slot_Legal(scana_p12_bds      ),  {    TM_DPS},   SLOT_P12,  SLOT_P14},   /* DPS Control */ 
        /*
         ****************************************
         * The following two lines are incorrect.
         * DPS source boards give you two channels
         * per board, not 4 as is indicated here.
         *
         * This mistake is being overlooked since
         * it is unknown what will break.
         ****************************************
         */
        { SLOT_P13,      8, (EN1 + CLK4), Slot_Legal(s_dps_src_bds      ),  {  SLOT_P12},          1,         4},   /* DPS Source #1 */
        { SLOT_P14,      9, (EN1 + CLK5), Slot_Legal(s_dps_src_bds      ),  {  SLOT_P12},          5,         8},   /* DPS Source #2 */
        { SLOT_P15,     10, (EN1 + CLK6), Slot_Legal(s_ana_tmu_ctrl_bds ),  {   TM_TMU},    SLOT_P15,  SLOT_P17},   /* TMU Control */ 
        { SLOT_P16,     11, (EN1 + CLK7), Slot_Legal(s_ana_tmu_dig_bds  ),  { SLOT_P15},           0,         0},   /* TMU Digital */ 
        { SLOT_P17,  NO_EN, (EN2 + CLK0), Slot_Legal(s_ana_tmu_ana_bds  ),  { SLOT_P15},           0,         0},   /* TMU Analog  */ 
        { SLOT_P18,  NO_EN, (EN2 + CLK1), Slot_Legal(s_ana_ms_relay_bds ),  { SLOT_P20},           0,         0},   /* MS Relay */ 
        { SLOT_P19,  NO_EN, (EN2 + CLK2), Slot_Legal(s_ana_ms_ana_bds   ),  { SLOT_P20},           0,         0},   /* MS Analog */ 
        { SLOT_P20,     12, (EN2 + CLK3), Slot_Legal(s_ana_ms_ctrl_bds  ),  {   TM_MS },    SLOT_P18,  SLOT_P20},   /* MS Control */ 
        { SLOT_P21,  NO_EN, (EN2 + CLK4), Slot_Legal(scana_p21_bds      ),  {        0},           0,         0 },  /* WBS Paddle */        
        { SLOT_P22,  NO_EN, (EN7 + CLK3), Slot_Legal(scana_p22_bds      ),  { SLOT_P12},           1,         4 },  /* DC100 *//*jrm*/    
                                                                                                                  

        { SLOT_P101, NO_EN, (EN4 + CLK0), Slot_Legal(s_psk_control_bds      ),  { SLOT_P101}, SLOT_P101, SLOT_P113 },   /* PS CONTROL */
        { SLOT_P102, NO_EN, (EN2 + CLK5), Slot_Legal(s_psk_all_5v_12v_bds   ),  {         0},         0,         0 },   /* PSK_5V_12V, or PSK_5V_12V_2 */
        { SLOT_P103, NO_EN, (EN2 + CLK6), Slot_Legal(s_psk_2v_5v_bds        ),  {         0},         0,         0 },   /* PSK_2V_5V */
        { SLOT_P104, NO_EN, (EN2 + CLK7), Slot_Legal(scana_p104_bds         ),  {         0},         0,         0 },   /* PSK_5V_48V_2 */
        { SLOT_P105, NO_EN, (EN3 + CLK0), Slot_Legal(s_psk_opt_12_15_bds    ),  {         0},         0,         0 },   /* PSK_12V_12V, or _PSK_15V_15V */
        { SLOT_P106, NO_EN, (EN3 + CLK1), Slot_Legal(s_psk_opt_12_15_bds    ),  {         0},         0,         0 },   /* PSK_12V_12V, or _PSK_15V_15V */
        { SLOT_P107, NO_EN, (EN3 + CLK2), Slot_Legal(s_psk_15v_15v_bds      ),  {         0},         0,         0 },   /* PSK_15V_15V */
        { SLOT_P108, NO_EN, (EN3 + CLK3), Slot_Legal(s_psk_48v_48v_2_bds    ),  {         0},         0,         0 },   /* PSK_5V_48V_2 */
        { SLOT_P109, NO_EN, (EN3 + CLK4), Slot_Legal(s_psk_48v_48v_2_bds    ),  {         0},         0,         0 },   /* PSK_5V_48V_2 */
        { SLOT_P110, NO_EN, (EN3 + CLK5), Slot_Legal(s_psk_5v_5v_bds        ),  {         0},         0,         0 },   /* PSK_5V_5V */
        { SLOT_P111, NO_EN, (EN3 + CLK6), Slot_Legal(scana_p111_bds         ),  {         0},         0,         0 },   /* PSK_MSS_2 */
        { SLOT_P112, NO_EN, (EN3 + CLK7), Slot_Legal(scana_p112_bds         ),  {         0},         0,         0 },   /* PSK_MSM_2 */
        { SLOT_P113, NO_EN, (EN4 + CLK7), Slot_Legal(s_psk_5v_5v_bds        ),  {         0},         0,         0 },   /* PSK_5V_5V */

        { SLOT_P200, NO_EN, (EN5 + CLK0), Slot_Legal(s_opt_ps_ch_240_50    ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P201, NO_EN, (EN5 + CLK1), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P202, NO_EN, (EN5 + CLK2), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P203, NO_EN, (EN5 + CLK3), Slot_Legal(s_opt_slotF_bds       ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P204, NO_EN, (EN5 + CLK4), Slot_Legal(s_opt_umux_240_50     ), {   SLOT_P2},         2,         2 },  /*  */
        { SLOT_P205, NO_EN, (EN5 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 },  /*  */

        { SLOT_P206, NO_EN, (EN6 + CLK0), Slot_Legal(s_opt_ps_ch_240_50    ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P207, NO_EN, (EN6 + CLK1), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P208, NO_EN, (EN6 + CLK2), Slot_Legal(s_opt_ps_120_25       ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P209, NO_EN, (EN6 + CLK3), Slot_Legal(s_opt_slotF_bds       ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P210, NO_EN, (EN6 + CLK4), Slot_Legal(s_opt_umux_240_50     ), {   SLOT_P9},         9,         9 },  /*  */
        { SLOT_P211, NO_EN, (EN6 + CLK5), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }   /*  */
    };


/*------------------------------------------------------------------------------------
 *      HSS BUS CRATES
 *
 * What's going on here?
 *
 *   The HSS bus does not use the eeprom bus, and does not contain TM controllers.
 *   It is used for TC-based TM hardware.
 *
 *   Each hardware item is addressed by means of box/address offset.  Since we
 *   don't need ee_enable and tm_enable lines, we overload those fields with the
 *   box offset and Kbyte offset.
 *
 *   Each type of HSS crate type uses the combination of box/address differently.
 *   An explanation of the offset terms is below.
 *
 *       Kbyte offset - The number of kilobytes (1024 bytes) we offset to talk to this
 *                      piece of hardware.  This is a 16-bit field, so by using Kilobyte
 *                      offset, we can deal with up to a 64MB offset.  Currently, there
 *                      are no boards that need this functionality, but it can be
 *                      provided if needed.
 *                    Ex. :
 *                        base box     = 160
 *                        Kbyte offset = 10
 *                    So we talk to box 160, addr 10 * 0x400
 *------------------------------------------------------------------------------------
 */
static WORD hss_bus_bds []   =     {  TYPE_ANY_BOARD_OK, 0  } ;

static SLOT_INFO hss_bus_config[] =
    {
/*        slot        ,         , Kbyte_offset, legal_ct, legal_list_pointer  */             
        { SLOT_BOX_0  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_1  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_2  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_3  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_4  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_5  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_6  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_7  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_8  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_9  ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_10 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_11 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_12 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_13 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_14 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_15 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_16 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_17 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_18 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_19 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_20 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},     
        { SLOT_BOX_21 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_22 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_23 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_24 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_25 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_26 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_27 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_28 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_29 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_30 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_31 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_32 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_33 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_34 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_35 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_36 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_37 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_38 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_39 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_40 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_41 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_42 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_43 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_44 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_45 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_46 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_47 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_48 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_49 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_50 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_51 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_52 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_53 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_54 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_55 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_56 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_57 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_58 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_59 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_60 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_61 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_62 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_63 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_64 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_65 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_66 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_67 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_68 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_69 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_70 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_71 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_72 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},     
        { SLOT_BOX_73 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_74 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_75 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_76 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_77 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_78 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_79 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_80 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_81 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_82 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_83 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_84 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_85 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_86 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_87 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_88 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_89 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_90 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_91 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_92 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_93 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_94 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_95 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_96 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_97 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_98 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_99 ,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_100,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_101,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_102,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_103,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_104,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_105,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_106,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_107,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_108,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_109,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_110,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_111,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_112,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_113,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_114,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_115,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_116,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_117,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_118,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_119,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_120,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_121,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_122,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_123,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_124,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},     
        { SLOT_BOX_125,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_126,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_127,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_128,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_129,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_130,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_131,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_132,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_133,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_134,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_135,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_136,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_137,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_138,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_139,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_140,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_141,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_142,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_143,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_144,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_145,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_146,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_147,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_148,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_149,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_150,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_151,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_152,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_153,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_154,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_155,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_156,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_157,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_158,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_159,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_160,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_161,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_162,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_163,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_164,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_165,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_166,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_167,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_168,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_169,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_170,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_171,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_172,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_173,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_174,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_175,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_176,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},     
        { SLOT_BOX_177,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_178,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_179,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_180,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_181,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_182,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_183,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_184,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_185,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_186,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_187,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_188,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_189,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_190,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_191,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_192,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_193,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_194,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_195,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_196,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_197,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_198,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_199,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_200,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_201,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_202,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_203,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_204,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_205,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_206,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_207,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_208,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_209,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_210,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_211,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_212,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_213,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_214,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_215,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_216,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_217,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_218,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_219,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_220,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_221,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_222,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_223,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_224,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_225,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_226,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_227,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_228,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},     
        { SLOT_BOX_229,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_230,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_231,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_232,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_233,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_234,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_235,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_236,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_237,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_238,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_239,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_256,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_272,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_288,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_304,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_320,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_336,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_352,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_368,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_384,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_400,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_416,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_432,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_448,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_464,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_480,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_496,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_512,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
        { SLOT_BOX_768,        0,            0, Slot_Legal(hss_bus_bds),  {         0},          0,         0},   
    };


#ifdef ACIENT_HEADS //very old head types
/*------------------------------------------------------------------------------------
 *      TEST HEAD CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO th_a_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hit_th48_bp_bds     ), {         0},         0,         0 }, /* Backplane  */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* th ap      */
        { SLOT_P7,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hit_th_matrix_bds   ), {         0},         0,         0 }, /* TH matrix  */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hit_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if  */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm     */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm     */
        { SLOT_P21,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm     */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {         0},         0,         0 }, /* ms buffer  */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P24,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P25,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P28,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th48a_ap_bds    ), {         0},         0,         0 }, /* TH ap      */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {         0},         0,         0 }, /* TH tmu     */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm     */
        { SLOT_SB,                 NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,                 NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;

static SLOT_INFO th_b_config [] =
    {
/*                              slot,                 tm_en,     eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hit_th48_bp_bds     ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hit_th_matrix_bds   ), {         0},         0,         0 }, /* TH matrix   */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hit_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {         0},         0,         0 }, /* MS buffer   */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P28,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {         0},         0,         0 }, /* TH ap       */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {         0},         0,         0 }, /* TH tmu      */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th48_user_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_SB,                 NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,                 NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;

/*------------------------------------------------------------------------------------
 *      96 PIN TEST HEAD CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO th_96_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hit_th96_bp_bds     ), {         0},         0,         0 }, /* Backplane */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap     */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap     */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap     */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap     */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap     */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap     */
        { SLOT_P7,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hit_th_matrix_bds   ), {         0},         0,         0 }, /* TH matrix */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hit_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        49,        52 }, /* TH ap     */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        53,        56 }, /* TH ap     */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        57,        60 }, /* TH ap     */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        61,        64 }, /* TH ap     */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        65,        68 }, /* TH ap     */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        69,        72 }, /* TH ap     */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hit_th_matrix_bds   ), {         0},         0,         0 }, /* TH matrix */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P21, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* MS buffer */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap     */
        { SLOT_P24,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap     */
        { SLOT_P25,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap     */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap     */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap     */
        { SLOT_P28,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap     */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu    */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        73,        76 }, /* TH ap     */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        77,        80 }, /* TH ap     */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        81,        84 }, /* TH ap     */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        85,        88 }, /* TH ap     */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        89,        92 }, /* TH ap     */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hit_th_ap_bds       ), {  TM_ANPIN},        93,        96 }, /* TH ap     */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hit_th_user_bds     ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hit_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hit_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm    */
        { SLOT_SB,                 NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,                 NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;

/*------------------------------------------------------------------------------------
 *      HMS TEST HEAD CRATES
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO hms_th_48_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_48_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         1,         1 }, /* TH dsp buf  */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        45,        48 }, /* TH dp       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        41,        44 }, /* TH dp       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        37,        40 }, /* TH dp       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        33,        36 }, /* TH dp       */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        29,        32 }, /* TH dp       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        25,        28 }, /* TH dp       */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         2,         2 }, /* TH dsp buf  */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        21,        24 }, /* TH dp       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        17,        20 }, /* TH dp       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        13,        16 }, /* TH dp       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         9,        12 }, /* TH dp       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         5,         8 }, /* TH dp       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         1,         4 }, /* TH dp       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         3,         3 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         4,         4 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */

        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_bp_bds   ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, /* th pwr bckplne*/
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 }, /* psh control   */
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_3x_6pt5v_hd_bds ), {         0},         0,         0 }, /* psh 3x 6.5 hd */
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_th_3x_24v_bds   ), {         0},         0,         0 }, /* psh 3x 24     */
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_th_sm_reg_bds   ), {         0},         0,         0 }, /* psh th sm reg */
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_th_3x_24v_bds   ), {         0},         0,         0 }, /* psh 3x 24     */
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_3x_6pt5v_hd_bds ), {         0},         0,         0 }, /* psh 3x 6.5 hd */
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_3x_10v_hd_bds   ), {         0},         0,         0 }, /* psh 3x 10 hd  */
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_hvp_pwr_hd_bds  ), {         0},         0,         0 }, /* psh for HVPin hd*/
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd*/
        {SLOT_P110,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd */
        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd */
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd*/
        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;


static SLOT_INFO hms_th_64_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_64_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         1,         1 }, /* TH dsp buf  */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        49,        52 }, /* TH ap       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        53,        56 }, /* TH ap       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        57,        60 }, /* TH ap       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        61,        64 }, /* TH ap       */

        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        29,        32 }, /* TH dp       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        25,        28 }, /* TH dp       */

        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         2,         2 }, /* TH dsp buf  */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        21,        24 }, /* TH dp       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        17,        20 }, /* TH dp       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        13,        16 }, /* TH dp       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         9,        12 }, /* TH dp       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         5,         8 }, /* TH dp       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         1,         4 }, /* TH dp       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         3,         3 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         4,         4 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */

        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_bp_bds   ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, /* th pwr bckplne*/
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 }, /* psh control   */
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_3x_6pt5v_hd_bds ), {         0},         0,         0 }, /* psh 3x 6.5 hd */
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_th_3x_24v_bds   ), {         0},         0,         0 }, /* psh 3x 24     */
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_th_sm_reg_bds   ), {         0},         0,         0 }, /* psh th sm reg */
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_th_3x_24v_bds   ), {         0},         0,         0 }, /* psh 3x 24     */
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_3x_6pt5v_hd_bds ), {         0},         0,         0 }, /* psh 3x 6.5 hd */
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_3x_10v_hd_bds   ), {         0},         0,         0 }, /* psh 3x 10 hd  */
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_hvp_pwr_hd_bds  ), {         0},         0,         0 }, /* psh for HVPin hd*/
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd*/
        {SLOT_P110,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd */
        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd */
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd*/
        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;




static SLOT_INFO hms_th_72_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_72_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         1,         1 }, /* TH dsp buf  */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        49,        52 }, /* TH ap       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        53,        56 }, /* TH ap       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        57,        60 }, /* TH ap       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        61,        64 }, /* TH ap       */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        65,        68 }, /* TH ap       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        69,        72 }, /* TH ap       */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         2,         2 }, /* TH dsp buf  */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        21,        24 }, /* TH dp       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        17,        20 }, /* TH dp       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        13,        16 }, /* TH dp       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         9,        12 }, /* TH dp       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         5,         8 }, /* TH dp       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         1,         4 }, /* TH dp       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         3,         3 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         4,         4 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */

        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_bp_bds   ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, /* th pwr bckplne*/
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 }, /* psh control   */
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_3x_6pt5v_hd_bds ), {         0},         0,         0 }, /* psh 3x 6.5 hd */
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_th_3x_24v_bds   ), {         0},         0,         0 }, /* psh 3x 24     */
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(s_hms_th_sm_reg_bds   ), {         0},         0,         0 }, /* psh th sm reg */
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_th_3x_24v_bds   ), {         0},         0,         0 }, /* psh 3x 24     */
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_3x_6pt5v_hd_bds ), {         0},         0,         0 }, /* psh 3x 6.5 hd */
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(s_hms_3x_10v_hd_bds   ), {         0},         0,         0 }, /* psh 3x 10 hd  */
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_hvp_pwr_hd_bds  ), {         0},         0,         0 }, /* psh for HVPin hd*/
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd*/
        {SLOT_P110,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd */
        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd */
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd*/
        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;

static SLOT_INFO hms_th_96_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_96_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* TH spare    */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        49,        52 }, /* TH ap       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        53,        56 }, /* TH ap       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        57,        60 }, /* TH ap       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        61,        64 }, /* TH ap       */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        65,        68 }, /* TH ap       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        69,        72 }, /* TH ap       */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* TH spare    */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        73,        76 }, /* TH ap       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        77,        80 }, /* TH ap       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        81,        84 }, /* TH ap       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        85,        88 }, /* TH ap       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        89,        92 }, /* TH ap       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        93,        96 }, /* TH ap       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;

#endif //if ACIENT_HEADS

/*------------------------------------------------------------------------------------
 *      Synchromaster TEST HEAD CRATE
 *------------------------------------------------------------------------------------
 */
#ifdef SYNCHRO_MASTER
static SLOT_INFO sm_th_a_config[] =
    {                                            
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_sm_th_bp_bds        ), {         0},         0,         0 }, /* Backplane       */
        { SLOT_P1,  (THC_CLK0 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P2,  (THC_CLK0 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_p2_user_bds   ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         1,         1 }, /* TH dsp/utm      */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         2,         2 }, /* TH dsp/utm      */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         3,         3 }, /* TH dsp/utm      */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         4,         4 }, /* TH dsp/utm      */
        { SLOT_P7,  (THC_CLK1 + THC_EN0), (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         1,         4 }, /* TH ap           */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         1,         4 }, /* TH dp           */
        { SLOT_P9,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         5,         8 }, /* TH dp           */
        { SLOT_P10, (THC_CLK1 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         5,         8 }, /* TH ap           */
        { SLOT_P11, (THC_CLK1 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         9,        12 }, /* TH ap           */
        { SLOT_P12,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         9,        12 }, /* TH dp           */
        { SLOT_P13,                NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        13,        16 }, /* TH dp           */
        { SLOT_P14, (THC_CLK1 + THC_EN3), (TH_EN1 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        13,        16 }, /* TH ap           */
        { SLOT_P15, (THC_CLK1 + THC_EN4), (TH_EN2 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        17,        20 }, /* TH ap           */
        { SLOT_P16,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        17,        20 }, /* TH dp           */
        { SLOT_P17,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        21,        24 }, /* TH dp           */
        { SLOT_P18, (THC_CLK1 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        21,        24 }, /* TH ap           */
        { SLOT_P19, (THC_CLK1 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P20, (THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P21, (THC_CLK3 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        49,        52 }, /* TH ap           */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        49,        52 }, /* TH dp           */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        53,        56 }, /* TH dp           */
        { SLOT_P24, (THC_CLK3 + THC_EN1), (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        53,        56 }, /* TH ap           */
        { SLOT_P25, (THC_CLK3 + THC_EN2), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        57,        60 }, /* TH ap           */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        57,        60 }, /* TH dp           */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        61,        64 }, /* TH dp           */
        { SLOT_P28, (THC_CLK3 + THC_EN3), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        61,        64 }, /* TH ap           */
        { SLOT_P29, (THC_CLK3 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        65,        68 }, /* TH ap           */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        65,        68 }, /* TH dp           */
        { SLOT_P31,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        69,        72 }, /* TH dp           */
        { SLOT_P32, (THC_CLK3 + THC_EN5), (TH_EN3 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        69,        72 }, /* TH ap           */
        { SLOT_P33, (THC_CLK2 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        25,        28 }, /* TH ap           */
        { SLOT_P34,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        25,        28 }, /* TH dp           */
        { SLOT_P35,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        29,        32 }, /* TH dp           */
        { SLOT_P36, (THC_CLK2 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        29,        32 }, /* TH ap           */
        { SLOT_P37, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        33,        36 }, /* TH ap           */
        { SLOT_P38,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        33,        36 }, /* TH dp           */
        { SLOT_P39,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        37,        40 }, /* TH dp           */
        { SLOT_P40, (THC_CLK2 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        37,        40 }, /* TH ap           */
        { SLOT_P41, (THC_CLK2 + THC_EN4), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        41,        44 }, /* TH ap           */
        { SLOT_P42,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        41,        44 }, /* TH dp           */
        { SLOT_P43,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        45,        48 }, /* TH dp           */
        { SLOT_P44, (THC_CLK2 + THC_EN5), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        45,        48 }, /* TH ap           */
        { SLOT_P45, (THC_CLK2 + THC_EN6), (TH_EN0 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P46, (THC_CLK4 + THC_EN6), (TH_EN1 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P47, (THC_CLK4 + THC_EN0), (TH_EN2 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        73,        76 }, /* TH ap           */
        { SLOT_P48,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        73,        76 }, /* TH dp           */
        { SLOT_P49,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        77,        80 }, /* TH dp           */
        { SLOT_P50, (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        77,        80 }, /* TH ap           */
        { SLOT_P51, (THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        81,        84 }, /* TH ap           */
        { SLOT_P52,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        81,        84 }, /* TH dp           */
        { SLOT_P53,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        85,        88 }, /* TH dp           */
        { SLOT_P54, (THC_CLK4 + THC_EN3), (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        85,        88 }, /* TH ap           */
        { SLOT_P55, (THC_CLK4 + THC_EN4), (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        89,        92 }, /* TH ap           */
        { SLOT_P56,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        89,        92 }, /* TH dp           */
        { SLOT_P57,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        93,        96 }, /* TH dp           */
        { SLOT_P58, (THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        93,        96 }, /* TH ap           */
        { SLOT_P59, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_buf_bds   ), {    TM_TMU},         1,         1 }, /* TH tmu buffer   */
        { SLOT_P60, (THC_CLK0 + THC_EN3), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_dir_bds   ), {    TM_TMU},         2,         2 }, /* TH tmu direct   */
        { SLOT_P61,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_bus_if_bds    ), {         0},         0,         0 }, /* TH bus if       */
        { SLOT_P62, (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_ms_buf_bds    ), {     TM_MS},         0,         0 }, /* MS buffer       */
        { SLOT_P63, (THC_CLK0 + THC_EN5), (TH_EN2 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P64, (THC_CLK0 + THC_EN6), (TH_EN3 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(s_sm_th_pwr_bp_bds    ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, /* TH pwr backplane*/
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 }, /* psh control     */
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd   */
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24       */
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_sm_reg_bds    ), {         0},         0,         0 }, /* psh sm th reg   */
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24       */
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd   */
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_10v_hd_bds    ), {         0},         0,         0 }, /* psh 3x 10 hd    */
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_24v24v15v_hd_bds), {         0},         0,         0 }, /* psh 24 24 15 hd */
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd */
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd  */
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd  */
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd */
        { SLOT_P200,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(s_sm_th_cb_bds        ), {         0},         0,         0 }, /* TH CB           */
/*      { SLOT_P201,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA2), Slot_Legal(??),  },
 *      { SLOT_P202,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 *      { SLOT_P203,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 */
/*      { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 },*//* TH swap block    */
/*      { SLOT_SA,                 NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 } *//* TH socket adpter */

        { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK5 + THC_EN6), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */

        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 6 */
    } ;                                                                                                      

static SLOT_INFO sm_th_1_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_sm_th_bp_bds        ), {         0},         0,         0 }, /* Backplane       */
        { SLOT_P1,  (THC_CLK0 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P2,  (THC_CLK0 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_p2_user_bds   ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         1,         1 }, /* TH dsp/utm      */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         2,         2 }, /* TH dsp/utm      */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         3,         3 }, /* TH dsp/utm      */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         4,         4 }, /* TH dsp/utm      */
        { SLOT_P7,  (THC_CLK1 + THC_EN0), (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         1,         4 }, /* TH ap           */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         1,         4 }, /* TH dp           */
        { SLOT_P9,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         5,         8 }, /* TH dp           */
        { SLOT_P10, (THC_CLK1 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         5,         8 }, /* TH ap           */
        { SLOT_P11, (THC_CLK1 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         9,        12 }, /* TH ap           */
        { SLOT_P12,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         9,        12 }, /* TH dp           */
        { SLOT_P13,                NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        13,        16 }, /* TH dp           */
        { SLOT_P14, (THC_CLK1 + THC_EN3), (TH_EN1 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        13,        16 }, /* TH ap           */
        { SLOT_P15, (THC_CLK1 + THC_EN4), (TH_EN2 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        17,        20 }, /* TH ap           */
        { SLOT_P16,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        17,        20 }, /* TH dp           */
        { SLOT_P17,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        21,        24 }, /* TH dp           */
        { SLOT_P18, (THC_CLK1 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        21,        24 }, /* TH ap           */
        { SLOT_P19, (THC_CLK1 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P20, (THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P21, (THC_CLK3 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        49,        52 }, /* TH ap           */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        49,        52 }, /* TH dp           */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        53,        56 }, /* TH dp           */
        { SLOT_P24, (THC_CLK3 + THC_EN1), (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        53,        56 }, /* TH ap           */
        { SLOT_P25, (THC_CLK3 + THC_EN2), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        57,        60 }, /* TH ap           */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        57,        60 }, /* TH dp           */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        61,        64 }, /* TH dp           */
        { SLOT_P28, (THC_CLK3 + THC_EN3), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        61,        64 }, /* TH ap           */
        { SLOT_P29, (THC_CLK3 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        65,        68 }, /* TH ap           */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        65,        68 }, /* TH dp           */
        { SLOT_P31,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        69,        72 }, /* TH dp           */
        { SLOT_P32, (THC_CLK3 + THC_EN5), (TH_EN3 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        69,        72 }, /* TH ap           */
        { SLOT_P33, (THC_CLK2 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        25,        28 }, /* TH ap           */
        { SLOT_P34,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        25,        28 }, /* TH dp           */
        { SLOT_P35,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        29,        32 }, /* TH dp           */
        { SLOT_P36, (THC_CLK2 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        29,        32 }, /* TH ap           */
        { SLOT_P37, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        33,        36 }, /* TH ap           */
        { SLOT_P38,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        33,        36 }, /* TH dp           */
        { SLOT_P39,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        37,        40 }, /* TH dp           */
        { SLOT_P40, (THC_CLK2 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        37,        40 }, /* TH ap           */
        { SLOT_P41, (THC_CLK2 + THC_EN4), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        41,        44 }, /* TH ap           */
        { SLOT_P42,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        41,        44 }, /* TH dp           */
        { SLOT_P43,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dpj_bds       ), {         0},         0,         0 }, /* TH dp jumper    */
        { SLOT_P44, (THC_CLK2 + THC_EN5), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_apj_bds       ), {         0},         0,         0 }, /* TH ap jumper    */
        { SLOT_P45, (THC_CLK2 + THC_EN6), (TH_EN0 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P46, (THC_CLK4 + THC_EN6), (TH_EN1 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P47, (THC_CLK4 + THC_EN0), (TH_EN2 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        73,        76 }, /* TH ap           */
        { SLOT_P48,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        73,        76 }, /* TH dp           */
        { SLOT_P49,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        77,        80 }, /* TH dp           */
        { SLOT_P50, (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        77,        80 }, /* TH ap           */
        { SLOT_P51, (THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        81,        84 }, /* TH ap           */
        { SLOT_P52,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        81,        84 }, /* TH dp           */
        { SLOT_P53,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        85,        88 }, /* TH dp           */
        { SLOT_P54, (THC_CLK4 + THC_EN3), (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        85,        88 }, /* TH ap           */
        { SLOT_P55, (THC_CLK4 + THC_EN4), (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        89,        92 }, /* TH ap           */
        { SLOT_P56,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        89,        92 }, /* TH dp           */
        { SLOT_P57,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        93,        96 }, /* TH dp           */
        { SLOT_P58, (THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        93,        96 }, /* TH ap           */
        { SLOT_P59, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_buf_bds   ), {    TM_TMU},         1,         1 }, /* TH tmu buf      */
        { SLOT_P60, (THC_CLK0 + THC_EN3), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_dir_bds   ), {    TM_TMU},         2,         2 }, /* TH tmu buf      */
        { SLOT_P61,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_bus_if_bds    ), {         0},         0,         0 }, /* TH bus if       */
        { SLOT_P62, (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_ms_buf_bds    ), {     TM_MS},         0,         0 }, /* MS buffer       */
        { SLOT_P63, (THC_CLK0 + THC_EN5), (TH_EN2 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P64, (THC_CLK0 + THC_EN6), (TH_EN3 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(s_sm_th_pwr_bp_bds    ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, /* TH pwr backplane*/
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 }, /* psh control     */
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd   */
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24       */
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_sm_reg_bds    ), {         0},         0,         0 }, /* psh sm th reg   */
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24       */
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd   */
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_10v_hd_bds    ), {         0},         0,         0 }, /* psh 3x 10 hd    */
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_24v24v15v_hd_bds), {         0},         0,         0 }, /* psh 24 24 15 hd */
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd */
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd  */
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd  */
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd */
        { SLOT_P200,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(s_sm_th_cb_bds        ), {         0},         0,         0 }, /* TH CB           */
/*      { SLOT_P201,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA2), Slot_Legal(??), },
 *      { SLOT_P202,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal(??), },
 *      { SLOT_P203,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA3), Slot_Legal(??), },
 */
        { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK5 + THC_EN6), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */

        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 6 */
    } ;
/*------------------------------------------------------------------------------------
 * Sunchromaster AC/160 Test Head Crate
 *------------------------------------------------------------------------------------
 */
static SLOT_INFO sm_th_160_config[] =
    {                                            
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_sm_th_160_bp_bds    ), {         0},         0,         0 }, /* Backplane       */
        { SLOT_P1,  (THC_CLK0 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P2,  (THC_CLK0 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_p2_user_bds   ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         1,         1 }, /* TH dsp/utm      */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         2,         2 }, /* TH dsp/utm      */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         3,         3 }, /* TH dsp/utm      */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         4,         4 }, /* TH dsp/utm      */
        { SLOT_P7,  (THC_CLK1 + THC_EN0), (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         1,         4 }, /* TH ap           */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         1,         4 }, /* TH dp           */
        { SLOT_P9,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         5,         8 }, /* TH dp           */
        { SLOT_P10, (THC_CLK1 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         5,         8 }, /* TH ap           */
        { SLOT_P11, (THC_CLK1 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         9,        12 }, /* TH ap           */
        { SLOT_P12,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         9,        12 }, /* TH dp           */
        { SLOT_P13,                NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        13,        16 }, /* TH dp           */
        { SLOT_P14, (THC_CLK1 + THC_EN3), (TH_EN1 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        13,        16 }, /* TH ap           */
        { SLOT_P15, (THC_CLK1 + THC_EN4), (TH_EN2 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        17,        20 }, /* TH ap           */
        { SLOT_P16,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        17,        20 }, /* TH dp           */
        { SLOT_P17,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        21,        24 }, /* TH dp           */
        { SLOT_P18, (THC_CLK1 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        21,        24 }, /* TH ap           */
        { SLOT_P19, (THC_CLK1 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P20, (THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P21, (THC_CLK3 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        97,       100 }, /* TH dp  (97-100) */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        49,        52 }, /* TH dp           */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        53,        56 }, /* TH dp           */
        { SLOT_P24, (THC_CLK3 + THC_EN1), (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       101,       104 }, /* TH dp (101-104) */
        { SLOT_P25, (THC_CLK3 + THC_EN2), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       105,       108 }, /* TH dp (105-108) */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        57,        60 }, /* TH dp           */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        61,        64 }, /* TH dp           */
        { SLOT_P28, (THC_CLK3 + THC_EN3), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       109,       112 }, /* TH dp (109-112) */
        { SLOT_P29, (THC_CLK3 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       113,       116 }, /* TH dp (113-116) */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        65,        68 }, /* TH dp           */
        { SLOT_P31,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        69,        72 }, /* TH dp           */
        { SLOT_P32, (THC_CLK3 + THC_EN5), (TH_EN3 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       117,       120 }, /* TH dp (117-120) */
        { SLOT_P33, (THC_CLK2 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        25,        28 }, /* TH ap           */
        { SLOT_P34,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        25,        28 }, /* TH dp           */
        { SLOT_P35,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        29,        32 }, /* TH dp           */
        { SLOT_P36, (THC_CLK2 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        29,        32 }, /* TH ap           */
        { SLOT_P37, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       145,       148 }, /* TH dp (145-148) */
        { SLOT_P38,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        33,        36 }, /* TH dp           */
        { SLOT_P39,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        37,        40 }, /* TH dp           */
        { SLOT_P40, (THC_CLK2 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       149,       152 }, /* TH dp (149-152) */
        { SLOT_P41, (THC_CLK2 + THC_EN4), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       153,       156 }, /* TH dp (153-156) */
        { SLOT_P42,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        41,        44 }, /* TH dp           */
        { SLOT_P43,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        45,        48 }, /* TH dp           */
        { SLOT_P44, (THC_CLK2 + THC_EN5), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       157,       160 }, /* TH dp (157-160) */
        { SLOT_P45, (THC_CLK2 + THC_EN6), (TH_EN0 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P46, (THC_CLK4 + THC_EN6), (TH_EN1 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P47, (THC_CLK4 + THC_EN0), (TH_EN2 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       121,       124 }, /* TH dp (121-124) */
        { SLOT_P48,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        73,        76 }, /* TH dp           */
        { SLOT_P49,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        77,        80 }, /* TH dp           */
        { SLOT_P50, (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       125,       128 }, /* TH dp (125-128) */
        { SLOT_P51, (THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       129,       132 }, /* TH dp (129-132) */
        { SLOT_P52,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        81,        84 }, /* TH dp           */
        { SLOT_P53,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        85,        88 }, /* TH dp           */
        { SLOT_P54, (THC_CLK4 + THC_EN3), (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       133,       136 }, /* TH dp (133-136) */
        { SLOT_P55, (THC_CLK4 + THC_EN4), (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       137,       140 }, /* TH dp (137-140) */
        { SLOT_P56,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        89,        92 }, /* TH dp           */
        { SLOT_P57,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        93,        96 }, /* TH dp           */
        { SLOT_P58, (THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       141,       144 }, /* TH dp (141-144) */
        { SLOT_P59, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_buf_bds   ), {    TM_TMU},         1,         1 }, /* TH tmu buffer   */
        { SLOT_P60, (THC_CLK0 + THC_EN3), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_dir_bds   ), {    TM_TMU},         2,         2 }, /* TH tmu direct   */
        { SLOT_P61,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_bus_if_bds    ), {         0},         0,         0 }, /* TH bus if       */
        { SLOT_P62, (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_ms_buf_bds    ), {     TM_MS},         0,         0 }, /* MS buffer       */
        { SLOT_P63, (THC_CLK0 + THC_EN5), (TH_EN2 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P64, (THC_CLK0 + THC_EN6), (TH_EN3 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(s_sm_th_pwr_160_bp_bds), { SLOT_P100}, SLOT_P100, SLOT_P112 }, /* TH pwr backplane*/
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_P101}, SLOT_P101, SLOT_P112 }, /* psh control     */
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_3x_6pt5h_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd   */
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_3x_17h_bds    ), {         0},         0,         0 }, /* psh 3x 17       */
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_sm_reg_160_bds), {         0},         0,         0 }, /* psh sm th reg   */
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24       */
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd   */
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_10v_hd_bds    ), {         0},         0,         0 }, /* psh 3x 10 hd    */
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_24v24v15v_hd_bds), {         0},         0,         0 }, /* psh 24 24 15 hd */
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd */
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd  */
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd  */
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd */
        { SLOT_P200,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(s_sm_th_cb_bds        ), {         0},         0,         0 }, /* TH CB           */
/*      { SLOT_P201,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA2), Slot_Legal(??),  },
 *      { SLOT_P202,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 *      { SLOT_P203,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 */
/*      { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 },*//* TH swap block    */
/*      { SLOT_SA,                 NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 } *//* TH socket adpter */

        { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK5 + THC_EN6), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */

        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 6 */
    } ;                                                                                                      


/*------------------------------------------------------------------------------------
 *      Synchromaster HPC TEST HEAD CRATE
 *------------------------------------------------------------------------------------
 */

static SLOT_INFO hpc_th_288_config[] =
    {                                            
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BPN,                NO_EN,                   TH_BACKPLANE, Slot_Legal(s_sm_hpc_th_bp_bds    ), {         0},         0,         0 }, /* Backplane        */
        { SLOT_N1,                 NO_EN, (TH_EN0 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        73,        76 }, /* TH dp            */
        { SLOT_N2,                 NO_EN, (TH_EN1 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        73,        80 }, /* TH ap            */
        { SLOT_N3,                 NO_EN, (TH_EN2 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        77,        80 }, /* TH dp            */
        { SLOT_N4,                 NO_EN, (TH_EN3 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        81,        84 }, /* TH dp            */
        { SLOT_N5,                 NO_EN, (TH_EN0 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        81,        88 }, /* TH ap            */
        { SLOT_N6,                 NO_EN, (TH_EN1 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        85,        88 }, /* TH dp            */
        { SLOT_N7,                 NO_EN, (TH_EN2 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        89,        92 }, /* TH dp            */
        { SLOT_N8,                 NO_EN, (TH_EN3 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        89,        96 }, /* TH ap            */
        { SLOT_N9,                 NO_EN, (TH_EN0 +  TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        93,        96 }, /* TH dp            */
                                                                                                            
        { SLOT_N10, (THC_CLK0 + THC_EN0), (TH_EN1 +  TH_CLK0 + TH_DATA2),Slot_Legal(s_sm_hpc_th_rf_user_bds), {         0},         0,         0 }, /* TH utm & rf01    */
        { SLOT_N11, (THC_CLK0 + THC_EN1), (TH_EN2 +  TH_CLK0 + TH_DATA2),Slot_Legal(s_sm_hpc_th_rf_user_bds), {         0},         0,         0 }, /* TH utm & rf01    */

        { SLOT_N12,                NO_EN, (TH_EN3 +  TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       241,       244 }, /* TH dp            */
        { SLOT_N13, (THC_CLK1 + THC_EN0), (TH_EN0 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       241,       248 }, /* TH ap            */
        { SLOT_N14,                NO_EN, (TH_EN1 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       245,       248 }, /* TH dp            */
        { SLOT_N15,                NO_EN, (TH_EN2 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       249,       252 }, /* TH dp            */
        { SLOT_N16, (THC_CLK1 + THC_EN1), (TH_EN3 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       249,       256 }, /* TH ap            */
        { SLOT_N17,                NO_EN, (TH_EN0 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       253,       256 }, /* TH dp            */
        { SLOT_N18,                NO_EN, (TH_EN1 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       257,       260 }, /* TH dp            */
        { SLOT_N19, (THC_CLK1 + THC_EN2), (TH_EN2 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       257,       264 }, /* TH ap            */
        { SLOT_N20,                NO_EN, (TH_EN3 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       261,       264 }, /* TH dp            */

        { SLOT_N21, (THC_CLK0 + THC_EN2), (TH_EN0 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N22, (THC_CLK0 + THC_EN3), (TH_EN1 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */

        { SLOT_N23,                NO_EN, (TH_EN2 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       265,       268 }, /* TH dp            */
        { SLOT_N24, (THC_CLK1 + THC_EN3), (TH_EN3 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       265,       272 }, /* TH ap            */
        { SLOT_N25,                NO_EN, (TH_EN0 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       269,       272 }, /* TH dp            */
        { SLOT_N26,                NO_EN, (TH_EN1 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       273,       276 }, /* TH dp            */
        { SLOT_N27, (THC_CLK1 + THC_EN4), (TH_EN2 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_wbs_bds), {  TM_ANPIN},       273,       280 }, /* TH ap            */
        { SLOT_N28,                NO_EN, (TH_EN3 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       277,       280 }, /* TH dp            */
        { SLOT_N29,                NO_EN, (TH_EN0 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       281,       284 }, /* TH dp            */
        { SLOT_N30, (THC_CLK1 + THC_EN5), (TH_EN1 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_wbs_bds), {  TM_ANPIN},       281,       288 }, /* TH ap            */
        { SLOT_N31,                NO_EN, (TH_EN2 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       285,       288 }, /* TH dp            */
                                                                                                              
        { SLOT_N32,                NO_EN, (TH_EN3 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         1,         1 }, /* TH dsp           */
        { SLOT_N33,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         2,         2 }, /* TH dsp           */

        { SLOT_N34,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         1,         4 }, /* TH dp            */
        { SLOT_N35,                NO_EN, (TH_EN2 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},         1,         8 }, /* TH ap            */
        { SLOT_N36,                NO_EN, (TH_EN3 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         5,         8 }, /* TH dp            */
        { SLOT_N37,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         9,        12 }, /* TH dp            */
        { SLOT_N38,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},         9,        16 }, /* TH ap            */
        { SLOT_N39,                NO_EN, (TH_EN2 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        13,        16 }, /* TH dp            */
        { SLOT_N40,                NO_EN, (TH_EN3 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        17,        20 }, /* TH dp            */
        { SLOT_N41,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        17,        24 }, /* TH ap            */
        { SLOT_N42,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        21,        24 }, /* TH dp            */   

        { SLOT_N43, (THC_CLK0 + THC_EN4), (TH_EN2 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N44, (THC_CLK0 + THC_EN5), (TH_EN3 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */

        { SLOT_N45,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        25,        28 }, /* TH dp            */   
        { SLOT_N46,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        25,        32 }, /* TH ap            */
        { SLOT_N47,                NO_EN, (TH_EN2 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        29,        32 }, /* TH dp            */
        { SLOT_N48,                NO_EN, (TH_EN3 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        33,        36 }, /* TH dp            */
        { SLOT_N49,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        33,        40 }, /* TH ap            */
        { SLOT_N50,                NO_EN, (TH_EN1 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        37,        40 }, /* TH dp            */
        { SLOT_N51,                NO_EN, (TH_EN2 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        41,        44 }, /* TH dp            */
        { SLOT_N52,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        41,        48 }, /* TH ap            */
        { SLOT_N53,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        45,        48 }, /* TH dp            */

        { SLOT_N54, (THC_CLK0 + THC_EN6), (TH_EN1 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ms_buf_bds    ), {     TM_MS},         0,         1 }, /* MS buffer        */
        { SLOT_N55, (THC_CLK0 + THC_EN7), (TH_EN2 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_tmu_buf_bds   ), {    TM_TMU},         0,         1 }, /* TH tmu buffer    */

        { SLOT_N56,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       193,       196 }, /* TH dp            */
        { SLOT_N57,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       193,       200 }, /* TH ap            */
        { SLOT_N58,                NO_EN, (TH_EN1 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       197,       200 }, /* TH dp            */
        { SLOT_N59,                NO_EN, (TH_EN2 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       201,       204 }, /* TH dp            */
        { SLOT_N60,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       201,       208 }, /* TH ap            */
        { SLOT_N61,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       205,       208 }, /* TH dp            */
        { SLOT_N62,                NO_EN, (TH_EN1 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       209,       212 }, /* TH dp            */
        { SLOT_N63,                NO_EN, (TH_EN2 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       209,       216 }, /* TH ap            */
        { SLOT_N64,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       213,       216 }, /* TH dp            */

        { SLOT_N100,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA3), Slot_Legal(s_sm_th_pwr_bp_bds    ), { SLOT_N100}, SLOT_N100, SLOT_N112 }, /* TH pwr backplane */
        { SLOT_N101,               NO_EN, (TH_EN0 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_N101}, SLOT_N101, SLOT_N112 }, /* psh control      */
        { SLOT_N102,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_N103,               NO_EN, (TH_EN2 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_N104,               NO_EN, (TH_EN3 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_sm_reg_bds    ), {         0},         0,         0 }, /* psh sm th reg    */
        { SLOT_N105,               NO_EN, (TH_EN0 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_N106,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_N107,               NO_EN, (TH_EN2 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_10v_hd_bds    ), {         0},         0,         0 }, /* psh 3x 10 hd     */
        { SLOT_N108,               NO_EN, (TH_EN3 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_24v24v15v_hd_bds), {         0},         0,         0 }, /* psh 24 24 15 hd  */
        { SLOT_N109,               NO_EN, (TH_EN0 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd  */
        { SLOT_N110,               NO_EN, (TH_EN2 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_N111,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_N112,               NO_EN, (TH_EN3 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd  */
        /* middle */
        { SLOT_P999,               NO_EN, (TH_EN1 +  TH_CLK4 + TH_DATA1), Slot_Legal(s_sm_hpc_th_bus_if_bds), {         0},         0,         0 }, /* TH Bus Interface */

        { SLOT_SB,                 NO_EN, (TH_EN3 +  TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK5 + THC_EN6), (TH_EN2 +  TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */

        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 +  TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 +  TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 +  TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 +  TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 +  TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 +  TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 },  /* TH socket module 6 */
/* South backplane
 */
        { SLOT_BPS,                NO_EN, (TH_EN0 + TH_CLK14 + TH_DATA2), Slot_Legal(s_sm_hpc_th_bp_bds    ), {         0},         0,         0 }, /* Backplane        */

        { SLOT_S1,                 NO_EN, (TH_EN0 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       217,       220 }, /* TH dp            */
        { SLOT_S2,                 NO_EN, (TH_EN1 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       217,       224 }, /* TH ap            */
        { SLOT_S3,                 NO_EN, (TH_EN2 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       221,       224 }, /* TH dp            */
        { SLOT_S4,                 NO_EN, (TH_EN3 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       225,       228 }, /* TH dp            */
        { SLOT_S5,                 NO_EN, (TH_EN0 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       225,       232 }, /* TH ap            */
        { SLOT_S6,                 NO_EN, (TH_EN1 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       229,       232 }, /* TH dp            */
        { SLOT_S7,                 NO_EN, (TH_EN2 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       233,       236 }, /* TH dp            */
        { SLOT_S8,                 NO_EN, (TH_EN3 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       233,       240 }, /* TH ap            */
        { SLOT_S9,                 NO_EN, (TH_EN0 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       237,       240 }, /* TH dp            */
                                                    
        { SLOT_S10, (THC_CLK4 + THC_EN0), (TH_EN1 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_S11, (THC_CLK4 + THC_EN1), (TH_EN2 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
                                                    
        { SLOT_S12,                NO_EN, (TH_EN3 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        97,       100 }, /* TH dp            */
        { SLOT_S13, (THC_CLK5 + THC_EN1), (TH_EN0 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        97,       104 }, /* TH ap            */
        { SLOT_S14,                NO_EN, (TH_EN1 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       101,       104 }, /* TH dp            */
        { SLOT_S15,                NO_EN, (TH_EN2 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       105,       108 }, /* TH dp            */
        { SLOT_S16, (THC_CLK5 + THC_EN1), (TH_EN3 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       105,       112 }, /* TH ap            */
        { SLOT_S17,                NO_EN, (TH_EN0 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       109,       112 }, /* TH dp            */
        { SLOT_S18,                NO_EN, (TH_EN1 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       113,       116 }, /* TH dp            */
        { SLOT_S19, (THC_CLK5 + THC_EN2), (TH_EN2 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       113,       120 }, /* TH ap            */
        { SLOT_S20,                NO_EN, (TH_EN3 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       117,       120 }, /* TH dp            */
                                                    
        { SLOT_S21, (THC_CLK4 + THC_EN2), (TH_EN0 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_S22, (THC_CLK4 + THC_EN3), (TH_EN1 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
                                                    
        { SLOT_S23,                NO_EN, (TH_EN2 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       121,       124 }, /* TH dp            */
        { SLOT_S24, (THC_CLK5 + THC_EN3), (TH_EN3 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       121,       128 }, /* TH ap            */
        { SLOT_S25,                NO_EN, (TH_EN0 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       125,       128 }, /* TH dp            */
        { SLOT_S26,                NO_EN, (TH_EN1 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       129,       132 }, /* TH dp            */
        { SLOT_S27, (THC_CLK5 + THC_EN4), (TH_EN2 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       129,       136 }, /* TH ap            */
        { SLOT_S28,                NO_EN, (TH_EN3 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       133,       136 }, /* TH dp            */
        { SLOT_S29,                NO_EN, (TH_EN0 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       137,       140 }, /* TH dp            */
        { SLOT_S30, (THC_CLK5 + THC_EN5), (TH_EN1 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       137,       144 }, /* TH ap            */
        { SLOT_S31,                NO_EN, (TH_EN2 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       141,       144 }, /* TH dp            */
                                                    
        { SLOT_S32,                NO_EN, (TH_EN3 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         3,         3 }, /* TH dsp           */
        { SLOT_S33,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         4,         4 }, /* TH dsp           */

        { SLOT_S34,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       145,       148 }, /* TH dp            */
        { SLOT_S35,                NO_EN, (TH_EN2 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       145,       152 }, /* TH ap            */
        { SLOT_S36,                NO_EN, (TH_EN3 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       149,       152 }, /* TH dp            */
        { SLOT_S37,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       153,       156 }, /* TH dp            */
        { SLOT_S38,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       153,       160 }, /* TH ap            */
        { SLOT_S39,                NO_EN, (TH_EN2 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       157,       160 }, /* TH dp            */
        { SLOT_S40,                NO_EN, (TH_EN3 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       161,       164 }, /* TH dp            */
        { SLOT_S41,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       161,       168 }, /* TH ap            */
        { SLOT_S42,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       165,       168 }, /* TH dp            */   

        { SLOT_S43, (THC_CLK4 + THC_EN4), (TH_EN2 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_S44, (THC_CLK4 + THC_EN5), (TH_EN3 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */

        { SLOT_S45,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       169,       172 }, /* TH dp            */   
        { SLOT_S46,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       169,       176 }, /* TH ap            */
        { SLOT_S47,                NO_EN, (TH_EN2 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       173,       176 }, /* TH dp            */
        { SLOT_S48,                NO_EN, (TH_EN3 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       177,       180 }, /* TH dp            */
        { SLOT_S49,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       177,       184 }, /* TH ap            */
        { SLOT_S50,                NO_EN, (TH_EN1 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       181,       184 }, /* TH dp            */
        { SLOT_S51,                NO_EN, (TH_EN2 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       185,       188 }, /* TH dp            */
        { SLOT_S52,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       185,       192 }, /* TH ap            */
        { SLOT_S53,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       189,       192 }, /* TH dp            */

        { SLOT_S54, (THC_CLK4 + THC_EN6), (TH_EN1 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {     TM_MS},         2,         2 }, /* TH utm           */
        { SLOT_S55, (THC_CLK4 + THC_EN7), (TH_EN2 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {    TM_TMU},         2,         2 }, /* TH utm           */

        { SLOT_S56,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        49,        52 }, /* TH dp            */
        { SLOT_S57,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        49,        56 }, /* TH ap            */
        { SLOT_S58,                NO_EN, (TH_EN1 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        53,        56 }, /* TH dp            */
        { SLOT_S59,                NO_EN, (TH_EN2 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        57,        60 }, /* TH dp            */
        { SLOT_S60,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        57,        64 }, /* TH ap            */
        { SLOT_S61,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        61,        64 }, /* TH dp            */
        { SLOT_S62,                NO_EN, (TH_EN1 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        65,        68 }, /* TH dp            */
        { SLOT_S63,                NO_EN, (TH_EN2 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        65,        72 }, /* TH ap            */
        { SLOT_S64,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        69,        72 }, /* TH dp            */

        { SLOT_S100,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA3), Slot_Legal(s_sm_th_pwr_bp_bds    ), { SLOT_S100}, SLOT_S100, SLOT_S112 }, /* TH pwr backplane */
        { SLOT_S101,               NO_EN, (TH_EN0 + TH_CLK15 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_S101}, SLOT_S101, SLOT_S112 }, /* psh control      */
        { SLOT_S102,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA0), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_S103,               NO_EN, (TH_EN2 + TH_CLK15 + TH_DATA0), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_S104,               NO_EN, (TH_EN3 + TH_CLK15 + TH_DATA0), Slot_Legal(s_sm_th_sm_reg_bds    ), {         0},         0,         0 }, /* psh sm th reg    */
        { SLOT_S105,               NO_EN, (TH_EN0 + TH_CLK15 + TH_DATA1), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_S106,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA1), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_S107,               NO_EN, (TH_EN2 + TH_CLK15 + TH_DATA1), Slot_Legal(s_sm_3x_10v_hd_bds    ), {         0},         0,         0 }, /* psh 3x 10 hd     */
        { SLOT_S108,               NO_EN, (TH_EN3 + TH_CLK15 + TH_DATA1), Slot_Legal(s_psh_24v24v15v_hd_bds), {         0},         0,         0 }, /* psh 24 24 15 hd  */
        { SLOT_S109,               NO_EN, (TH_EN0 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd  */
        { SLOT_S110,               NO_EN, (TH_EN2 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_S111,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_S112,               NO_EN, (TH_EN3 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }  /* psh 48 48 15 hd  */
    } ;                                                                                                      

static SLOT_INFO hpc_th_240_config[] =
    {                                            
/*             slot,               tm_en,                         eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BPN,                NO_EN,                   TH_BACKPLANE, Slot_Legal(s_sm_hpc_th_bp_bds    ), {         0},         0,         0 }, /* Backplane        */
        { SLOT_N1,                 NO_EN, (TH_EN0 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        73,        76 }, /* TH dp            */
        { SLOT_N2,                 NO_EN, (TH_EN1 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        73,        80 }, /* TH ap            */
        { SLOT_N3,                 NO_EN, (TH_EN2 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        77,        80 }, /* TH dp            */
        { SLOT_N4,                 NO_EN, (TH_EN3 +  TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        81,        84 }, /* TH dp            */
        { SLOT_N5,                 NO_EN, (TH_EN0 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        81,        88 }, /* TH ap            */
        { SLOT_N6,                 NO_EN, (TH_EN1 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        85,        88 }, /* TH dp            */
        { SLOT_N7,                 NO_EN, (TH_EN2 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        89,        92 }, /* TH dp            */
        { SLOT_N8,                 NO_EN, (TH_EN3 +  TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        89,        96 }, /* TH ap            */
        { SLOT_N9,                 NO_EN, (TH_EN0 +  TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        93,        96 }, /* TH dp            */
                                                                                                                                              
        { SLOT_N10, (THC_CLK0 + THC_EN0), (TH_EN1 +  TH_CLK0 + TH_DATA2),Slot_Legal(s_sm_hpc_th_rf_user_bds), {         0},         0,         0 }, /* TH utm & rf01    */
        { SLOT_N11, (THC_CLK0 + THC_EN1), (TH_EN2 +  TH_CLK0 + TH_DATA2),Slot_Legal(s_sm_hpc_th_rf_user_bds), {         0},         0,         0 }, /* TH utm & rf01    */
                                                    
        { SLOT_N12,                NO_EN, (TH_EN3 +  TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         1,         1 }, /* TH dsp           */
        { SLOT_N13, (THC_CLK1 + THC_EN0), (TH_EN0 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N14,                NO_EN, (TH_EN1 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         2,         2 }, /* TH dsp           */
        { SLOT_N15,                NO_EN, (TH_EN2 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         3,         3 }, /* TH dsp           */
        { SLOT_N16, (THC_CLK1 + THC_EN1), (TH_EN3 +  TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N17,                NO_EN, (TH_EN0 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dsp_bds       ), {    TM_DPC},         4,         4 }, /* TH dsp           */
        { SLOT_N18,                NO_EN, (TH_EN1 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_N19, (THC_CLK1 + THC_EN2), (TH_EN2 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N20,                NO_EN, (TH_EN3 +  TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
                                                    
        { SLOT_N21, (THC_CLK0 + THC_EN2), (TH_EN0 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N22, (THC_CLK0 + THC_EN3), (TH_EN1 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
                                                    
        { SLOT_N23,                NO_EN, (TH_EN2 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_N24, (THC_CLK1 + THC_EN3), (TH_EN3 +  TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N25,                NO_EN, (TH_EN0 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_N26,                NO_EN, (TH_EN1 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_N27, (THC_CLK1 + THC_EN4), (TH_EN2 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N28,                NO_EN, (TH_EN3 +  TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_N29,                NO_EN, (TH_EN0 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_N30, (THC_CLK1 + THC_EN5), (TH_EN1 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N31,                NO_EN, (TH_EN2 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
                                                    
        { SLOT_N32,                NO_EN, (TH_EN3 +  TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_N33,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
                                                    
        { SLOT_N34,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         1,         4 }, /* TH dp            */
        { SLOT_N35,                NO_EN, (TH_EN2 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},         1,         8 }, /* TH ap            */
        { SLOT_N36,                NO_EN, (TH_EN3 +  TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         5,         8 }, /* TH dp            */
        { SLOT_N37,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         9,        12 }, /* TH dp            */
        { SLOT_N38,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},         9,        16 }, /* TH ap            */
        { SLOT_N39,                NO_EN, (TH_EN2 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        13,        16 }, /* TH dp            */
        { SLOT_N40,                NO_EN, (TH_EN3 +  TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        17,        20 }, /* TH dp            */
        { SLOT_N41,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        17,        24 }, /* TH ap            */
        { SLOT_N42,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        21,        24 }, /* TH dp            */   
                                                                                                                                              
        { SLOT_N43, (THC_CLK0 + THC_EN4), (TH_EN2 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_N44, (THC_CLK0 + THC_EN5), (TH_EN3 +  TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
                                                                                                                                              
        { SLOT_N45,                NO_EN, (TH_EN0 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        25,        28 }, /* TH dp            */   
        { SLOT_N46,                NO_EN, (TH_EN1 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        25,        32 }, /* TH ap            */
        { SLOT_N47,                NO_EN, (TH_EN2 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        29,        32 }, /* TH dp            */
        { SLOT_N48,                NO_EN, (TH_EN3 +  TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        33,        36 }, /* TH dp            */
        { SLOT_N49,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        33,        40 }, /* TH ap            */
        { SLOT_N50,                NO_EN, (TH_EN1 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        37,        40 }, /* TH dp            */
        { SLOT_N51,                NO_EN, (TH_EN2 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        41,        44 }, /* TH dp            */
        { SLOT_N52,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        41,        48 }, /* TH ap            */
        { SLOT_N53,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        45,        48 }, /* TH dp            */
                                                                                                                                              
        { SLOT_N54, (THC_CLK0 + THC_EN6), (TH_EN1 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ms_buf_bds    ), {     TM_MS},         0,         1 }, /* MS buffer        */
        { SLOT_N55, (THC_CLK0 + THC_EN7), (TH_EN2 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_tmu_buf_bds   ), {    TM_TMU},         0,         1 }, /* TH tmu buffer    */
                                                                                                                                              
        { SLOT_N56,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       193,       196 }, /* TH dp            */
        { SLOT_N57,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       193,       200 }, /* TH ap            */
        { SLOT_N58,                NO_EN, (TH_EN1 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       197,       200 }, /* TH dp            */
        { SLOT_N59,                NO_EN, (TH_EN2 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       201,       204 }, /* TH dp            */
        { SLOT_N60,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       201,       208 }, /* TH ap            */
        { SLOT_N61,                NO_EN, (TH_EN0 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       205,       208 }, /* TH dp            */
        { SLOT_N62,                NO_EN, (TH_EN1 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       209,       212 }, /* TH dp            */
        { SLOT_N63,                NO_EN, (TH_EN2 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       209,       216 }, /* TH ap            */
        { SLOT_N64,                NO_EN, (TH_EN3 +  TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       213,       216 }, /* TH dp            */
                                                                                                                                              
        { SLOT_N100,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA3), Slot_Legal(s_sm_th_pwr_bp_bds    ), { SLOT_N100}, SLOT_N100, SLOT_N112 }, /* TH pwr backplane */
        { SLOT_N101,               NO_EN, (TH_EN0 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_N101}, SLOT_N101, SLOT_N112 }, /* psh control      */
        { SLOT_N102,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_N103,               NO_EN, (TH_EN2 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_N104,               NO_EN, (TH_EN3 +  TH_CLK7 + TH_DATA0), Slot_Legal(s_sm_th_sm_reg_bds    ), {         0},         0,         0 }, /* psh sm th reg    */
        { SLOT_N105,               NO_EN, (TH_EN0 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_N106,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_N107,               NO_EN, (TH_EN2 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_sm_3x_10v_hd_bds    ), {         0},         0,         0 }, /* psh 3x 10 hd     */
        { SLOT_N108,               NO_EN, (TH_EN3 +  TH_CLK7 + TH_DATA1), Slot_Legal(s_psh_24v24v15v_hd_bds), {         0},         0,         0 }, /* psh 24 24 15 hd  */
        { SLOT_N109,               NO_EN, (TH_EN0 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd  */
        { SLOT_N110,               NO_EN, (TH_EN2 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_N111,               NO_EN, (TH_EN1 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_N112,               NO_EN, (TH_EN3 +  TH_CLK7 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd  */
        /* middle */
        { SLOT_P999,               NO_EN, (TH_EN1 +  TH_CLK4 + TH_DATA1), Slot_Legal(s_sm_hpc_th_bus_if_bds), {         0},         0,         0 }, /* TH Bus Interface */
                                                                                                                                               
        { SLOT_SB,                 NO_EN, (TH_EN3 +  TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK5 + THC_EN6), (TH_EN2 +  TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */

        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 +  TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 +  TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 +  TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 +  TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 +  TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 +  TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
/* South backplane                                  
 */                                                 
        { SLOT_BPS,                NO_EN, (TH_EN0 + TH_CLK14 + TH_DATA2), Slot_Legal(s_sm_hpc_th_bp_bds    ), {         0},         0,         0 }, /* Backplane        */
                                                                                                                                              
        { SLOT_S1,                 NO_EN, (TH_EN0 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       217,       220 }, /* TH dp            */
        { SLOT_S2,                 NO_EN, (TH_EN1 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       217,       224 }, /* TH ap            */
        { SLOT_S3,                 NO_EN, (TH_EN2 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       221,       224 }, /* TH dp            */
        { SLOT_S4,                 NO_EN, (TH_EN3 +  TH_CLK8 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       225,       228 }, /* TH dp            */
        { SLOT_S5,                 NO_EN, (TH_EN0 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       225,       232 }, /* TH ap            */
        { SLOT_S6,                 NO_EN, (TH_EN1 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       229,       232 }, /* TH dp            */
        { SLOT_S7,                 NO_EN, (TH_EN2 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       233,       236 }, /* TH dp            */
        { SLOT_S8,                 NO_EN, (TH_EN3 +  TH_CLK8 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       233,       240 }, /* TH ap            */
        { SLOT_S9,                 NO_EN, (TH_EN0 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       237,       240 }, /* TH dp            */
                                                                                                                                              
        { SLOT_S10, (THC_CLK4 + THC_EN0), (TH_EN1 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_S11, (THC_CLK4 + THC_EN1), (TH_EN2 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
                                                                                                                                              
        { SLOT_S12,                NO_EN, (TH_EN3 +  TH_CLK8 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        97,       100 }, /* TH dp            */
        { SLOT_S13, (THC_CLK5 + THC_EN1), (TH_EN0 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        97,       104 }, /* TH ap            */
        { SLOT_S14,                NO_EN, (TH_EN1 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       101,       104 }, /* TH dp            */
        { SLOT_S15,                NO_EN, (TH_EN2 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       105,       108 }, /* TH dp            */
        { SLOT_S16, (THC_CLK5 + THC_EN1), (TH_EN3 +  TH_CLK8 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       105,       112 }, /* TH ap            */
        { SLOT_S17,                NO_EN, (TH_EN0 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       109,       112 }, /* TH dp            */
        { SLOT_S18,                NO_EN, (TH_EN1 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       113,       116 }, /* TH dp            */
        { SLOT_S19, (THC_CLK5 + THC_EN2), (TH_EN2 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       113,       120 }, /* TH ap            */
        { SLOT_S20,                NO_EN, (TH_EN3 +  TH_CLK9 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       117,       120 }, /* TH dp            */
                                                                                                                                              
        { SLOT_S21, (THC_CLK4 + THC_EN2), (TH_EN0 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_S22, (THC_CLK4 + THC_EN3), (TH_EN1 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
                                                                                                                                              
        { SLOT_S23,                NO_EN, (TH_EN2 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       121,       124 }, /* TH dp            */
        { SLOT_S24, (THC_CLK5 + THC_EN3), (TH_EN3 +  TH_CLK9 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       121,       128 }, /* TH ap            */
        { SLOT_S25,                NO_EN, (TH_EN0 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       125,       128 }, /* TH dp            */
        { SLOT_S26,                NO_EN, (TH_EN1 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       129,       132 }, /* TH dp            */
        { SLOT_S27, (THC_CLK5 + THC_EN4), (TH_EN2 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       129,       136 }, /* TH ap            */
        { SLOT_S28,                NO_EN, (TH_EN3 +  TH_CLK9 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       133,       136 }, /* TH dp            */
        { SLOT_S29,                NO_EN, (TH_EN0 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       137,       140 }, /* TH dp            */
        { SLOT_S30, (THC_CLK5 + THC_EN5), (TH_EN1 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       137,       144 }, /* TH ap            */
        { SLOT_S31,                NO_EN, (TH_EN2 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       141,       144 }, /* TH dp            */

        { SLOT_S32,                NO_EN, (TH_EN3 +  TH_CLK9 + TH_DATA3), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
        { SLOT_S33,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_th_dsp_bds       ), {TM_ILLEGAL},         0,         0 }, /* TH dsp           */
                                                                                                          
        { SLOT_S34,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       145,       148 }, /* TH dp            */
        { SLOT_S35,                NO_EN, (TH_EN2 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       145,       152 }, /* TH ap            */
        { SLOT_S36,                NO_EN, (TH_EN3 + TH_CLK10 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       149,       152 }, /* TH dp            */
        { SLOT_S37,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       153,       156 }, /* TH dp            */
        { SLOT_S38,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       153,       160 }, /* TH ap            */
        { SLOT_S39,                NO_EN, (TH_EN2 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       157,       160 }, /* TH dp            */
        { SLOT_S40,                NO_EN, (TH_EN3 + TH_CLK10 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       161,       164 }, /* TH dp            */
        { SLOT_S41,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       161,       168 }, /* TH ap            */
        { SLOT_S42,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       165,       168 }, /* TH dp            */   
                                                                                                                                               
        { SLOT_S43, (THC_CLK4 + THC_EN4), (TH_EN2 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
        { SLOT_S44, (THC_CLK4 + THC_EN5), (TH_EN3 + TH_CLK10 + TH_DATA2), Slot_Legal(s_sm_hpc_th_user_bds  ), {         0},         0,         0 }, /* TH utm           */
                                                                                                                                               
        { SLOT_S45,                NO_EN, (TH_EN0 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       169,       172 }, /* TH dp            */   
        { SLOT_S46,                NO_EN, (TH_EN1 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       169,       176 }, /* TH ap            */
        { SLOT_S47,                NO_EN, (TH_EN2 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       173,       176 }, /* TH dp            */
        { SLOT_S48,                NO_EN, (TH_EN3 + TH_CLK10 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       177,       180 }, /* TH dp            */
        { SLOT_S49,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       177,       184 }, /* TH ap            */
        { SLOT_S50,                NO_EN, (TH_EN1 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       181,       184 }, /* TH dp            */
        { SLOT_S51,                NO_EN, (TH_EN2 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       185,       188 }, /* TH dp            */
        { SLOT_S52,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA0), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},       185,       192 }, /* TH ap            */
        { SLOT_S53,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       189,       192 }, /* TH dp            */
                                                                                                                                               
        { SLOT_S54, (THC_CLK4 + THC_EN6), (TH_EN1 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {     TM_MS},         2,         2 }, /* TH utm           */
        { SLOT_S55, (THC_CLK4 + THC_EN7), (TH_EN2 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_hpc_th_user_bds  ), {    TM_TMU},         2,         2 }, /* TH utm           */
                                                                                                                                               
        { SLOT_S56,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        49,        52 }, /* TH dp            */
        { SLOT_S57,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        49,        56 }, /* TH ap            */
        { SLOT_S58,                NO_EN, (TH_EN1 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        53,        56 }, /* TH dp            */
        { SLOT_S59,                NO_EN, (TH_EN2 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        57,        60 }, /* TH dp            */
        { SLOT_S60,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA2), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        57,        64 }, /* TH ap            */
        { SLOT_S61,                NO_EN, (TH_EN0 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        61,        64 }, /* TH dp            */
        { SLOT_S62,                NO_EN, (TH_EN1 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        65,        68 }, /* TH dp            */
        { SLOT_S63,                NO_EN, (TH_EN2 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_hpc_th_ap_bds    ), {  TM_ANPIN},        65,        72 }, /* TH ap            */
        { SLOT_S64,                NO_EN, (TH_EN3 + TH_CLK11 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        69,        72 }, /* TH dp            */
                                                                                                                                               
        { SLOT_S100,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA3), Slot_Legal(s_sm_th_pwr_bp_bds    ), { SLOT_S100}, SLOT_S100, SLOT_S112 }, /* TH pwr backplane */
        { SLOT_S101,               NO_EN, (TH_EN0 + TH_CLK15 + TH_DATA0), Slot_Legal(s_psh_control_bds     ), { SLOT_S101}, SLOT_S101, SLOT_S112 }, /* psh control      */
        { SLOT_S102,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA0), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_S103,               NO_EN, (TH_EN2 + TH_CLK15 + TH_DATA0), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_S104,               NO_EN, (TH_EN3 + TH_CLK15 + TH_DATA0), Slot_Legal(s_sm_th_sm_reg_bds    ), {         0},         0,         0 }, /* psh sm th reg    */
        { SLOT_S105,               NO_EN, (TH_EN0 + TH_CLK15 + TH_DATA1), Slot_Legal(s_sm_th_3x_24v_bds    ), {         0},         0,         0 }, /* psh 3x 24        */
        { SLOT_S106,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA1), Slot_Legal(s_sm_3x_6pt5v_hd_bds  ), {         0},         0,         0 }, /* psh 3x 6.5 hd    */
        { SLOT_S107,               NO_EN, (TH_EN2 + TH_CLK15 + TH_DATA1), Slot_Legal(s_sm_3x_10v_hd_bds    ), {         0},         0,         0 }, /* psh 3x 10 hd     */
        { SLOT_S108,               NO_EN, (TH_EN3 + TH_CLK15 + TH_DATA1), Slot_Legal(s_psh_24v24v15v_hd_bds), {         0},         0,         0 }, /* psh 24 24 15 hd  */
        { SLOT_S109,               NO_EN, (TH_EN0 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }, /* psh 48 48 15 hd  */
        { SLOT_S110,               NO_EN, (TH_EN2 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_S111,               NO_EN, (TH_EN1 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_15v15v5v_hd_bds ), {         0},         0,         0 }, /* psh 15 15 5 hd   */
        { SLOT_S112,               NO_EN, (TH_EN3 + TH_CLK15 + TH_DATA2), Slot_Legal(s_psh_48v48v15v_hd_bds), {         0},         0,         0 }  /* psh 48 48 15 hd  */
    } ;
#endif  //if SYNCHRO_MASTER

/************************************************************************************
*   Big Cut Synchro Test Heads
*
*       The following test heads are new versions of the existing HT 48/48, HT 72/24,
*           HT 96/0, AC 96, and AC 160 test heads with new test head power crates
*           implemented for the Big Cut project (SPR #6280)...The _bc_ stands for
*           'big cut'
************************************************************************************/
//#ifdef BIG_CUT_HEAD //according to Chris - all HF testers are essentially Big Cut, although those
//are only used in the "proto" HF testers, I'll keep them because I don't know if those "proto"
//HF testers even exist, we can revisit this later
//#ifdef PRE_FUSION //those boards are for pre-Fusion testers - HT, CS, HF_PROTO, HF_VMS
static WORD th_bc_bp_bds[] =
    {
    TYPE_TH_LAMBDA_PWR_BP,  0
    };

static WORD th_hms_bc_p101_bds[] =
    {
    TYPE_TH_PDC_25_25_CL,   0
    };

static WORD th_hms_bc_p102_bds[] =
    {
    TYPE_TH_PDC_15_15_CL,   0
    };

static WORD th_hms_bc_p103_bds[] =
    {
    TYPE_TH_PDC_5P3_5P1_CL, 0
    };

static WORD th_hms_bc_p104_bds[] =
    {
    TYPE_TH_PDC_12_4P8_CL,  0
    };

static WORD th_hms_bc_p105_bds[] =
    {
    TYPE_TH_PDC_25_25,  0
    };

static WORD th_hms_bc_p106_bds[] =
    {
    TYPE_TH_PDC_15_15,  0
    };

static WORD th_hms_bc_p107_bds[] =
    {
    TYPE_TH_PDC_11P8_5P2,   0
    };

static WORD th_hms_bc_p108_bds[] =
    {
    TYPE_TH_PDC_5P1,    0
    };

static WORD th_hms_bc_p109_bds[] =
    {
    TYPE_TH_PDC_12_14,  0
    };

static WORD th_hms_bc_p111_bds[] =
    {
    TYPE_TH_PDC_5P3,    0
    };

static WORD th_hms_bc_p112_bds[] =
    {
    TYPE_LAMBDA_PS_CTRL,    0
    };
//#endif  //pre_Fusion

#ifdef FUSION_HT
static SLOT_INFO th_ht_48_bc_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_48_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         1,         1 }, /* TH dsp buf  */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        45,        48 }, /* TH dp       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        41,        44 }, /* TH dp       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        37,        40 }, /* TH dp       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        33,        36 }, /* TH dp       */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        29,        32 }, /* TH dp       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        25,        28 }, /* TH dp       */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         2,         2 }, /* TH dsp buf  */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        21,        24 }, /* TH dp       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        17,        20 }, /* TH dp       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        13,        16 }, /* TH dp       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         9,        12 }, /* TH dp       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         5,         8 }, /* TH dp       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         1,         4 }, /* TH dp       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         3,         3 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         4,         4 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */

        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },
                            
        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;



static SLOT_INFO th_ht_64_bc_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_64_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         1,         1 }, /* TH dsp buf  */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        49,        52 }, /* TH ap       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        53,        56 }, /* TH ap       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        57,        60 }, /* TH ap       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        61,        64 }, /* TH ap       */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        29,        32 }, /* TH dp       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        25,        28 }, /* TH dp       */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         2,         2 }, /* TH dsp buf  */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        21,        24 }, /* TH dp       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        17,        20 }, /* TH dp       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        13,        16 }, /* TH dp       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         9,        12 }, /* TH dp       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         5,         8 }, /* TH dp       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         1,         4 }, /* TH dp       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         3,         3 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         4,         4 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */


        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },


        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;





static SLOT_INFO th_ht_72_bc_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_72_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         1,         1 }, /* TH dsp buf  */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        49,        52 }, /* TH ap       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        53,        56 }, /* TH ap       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        57,        60 }, /* TH ap       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        61,        64 }, /* TH ap       */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        65,        68 }, /* TH ap       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        69,        72 }, /* TH ap       */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_hms_th_dsp_buf_bds  ), {    TM_DPC},         2,         2 }, /* TH dsp buf  */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        21,        24 }, /* TH dp       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        17,        20 }, /* TH dp       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},        13,        16 }, /* TH dp       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         9,        12 }, /* TH dp       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         5,         8 }, /* TH dp       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_dp_bds       ), {    TM_DPC},         1,         4 }, /* TH dp       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         3,         3 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_d_bds   ), {    TM_DPC},         4,         4 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */


        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },


        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;

static SLOT_INFO th_ht_96_bc_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_hms_th_96_bp_bds    ), {         0},         0,         0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         1,         4 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         5,         8 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},         9,        12 }, /* TH ap       */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        13,        16 }, /* TH ap       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        17,        20 }, /* TH ap       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        21,        24 }, /* TH ap       */
        { SLOT_P7,  (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* TH spare    */
        { SLOT_P8,  (THC_CLK0 + THC_EN0), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P9,  (THC_CLK1 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P10, (THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P11,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        49,        52 }, /* TH ap       */
        { SLOT_P12,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        53,        56 }, /* TH ap       */
        { SLOT_P13,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        57,        60 }, /* TH ap       */
        { SLOT_P14,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        61,        64 }, /* TH ap       */
        { SLOT_P15,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        65,        68 }, /* TH ap       */
        { SLOT_P16,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        69,        72 }, /* TH ap       */
        { SLOT_P17, (THC_CLK2 + THC_EN1), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_a_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P18, (THC_CLK0 + THC_EN1), (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P19, (THC_CLK1 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P20, (THC_CLK3 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_hms_th_user_c_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds   ), {     TM_MS},         0,         0 }, /* TH MS buf   */
        { SLOT_P22,                NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        25,        28 }, /* TH ap       */
        { SLOT_P23,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        29,        32 }, /* TH ap       */
        { SLOT_P24,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        33,        36 }, /* TH ap       */
        { SLOT_P25,                NO_EN, (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        37,        40 }, /* TH ap       */
        { SLOT_P26,                NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        41,        44 }, /* TH ap       */
        { SLOT_P27,                NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        45,        48 }, /* TH ap       */
        { SLOT_P28, (THC_CLK4 + THC_EN2), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds           ), {         0},         0,         0 }, /* TH spare    */
        { SLOT_P29,                NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(s_hit_th_tmu_bds      ), {    TM_TMU},         0,         0 }, /* TH tmu      */
        { SLOT_P30, (THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P31,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        73,        76 }, /* TH ap       */
        { SLOT_P32,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        77,        80 }, /* TH ap       */
        { SLOT_P33,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        81,        84 }, /* TH ap       */
        { SLOT_P34,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        85,        88 }, /* TH ap       */
        { SLOT_P35,                NO_EN, (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        89,        92 }, /* TH ap       */
        { SLOT_P36,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_ap_bds       ), {  TM_ANPIN},        93,        96 }, /* TH ap       */
        { SLOT_P37, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P38, (THC_CLK1 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(s_hms_th_user_b_bds   ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P39, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */
        { SLOT_P40, (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(s_hms_th_rf_user_bds  ), {         0},         0,         0 }, /* TH utm      */

        { SLOT_P62,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds   ), {         0},         0,         0 }, /* TH bus if   */


        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },

        {SLOT_P400, (THC_CLK5 + THC_EN0), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_bpif_bds ), {         0},         0,         0 }, /* pvi thbus if  */
        {SLOT_P401,                NO_EN, (TH_EN1 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_lbp_bds  ), {         0},         0,         0 }, /* pvi left bp   */
        {SLOT_P402,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA3), Slot_Legal(s_hms_th_pvi_rbp_bds  ), {         0},         0,         0 }, /* pvi right bp  */
        {SLOT_P501,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         1,         4 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P502,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         5,         8 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P503,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},         9,        12 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P504,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        13,        16 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P505,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        17,        20 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P506,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        21,        24 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P507,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        25,        28 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P508,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(s_ht_th_pvi_pps_hd_amp), {         0},        29,        32 }, /* pvi 20A, pps/cps 5A pin */
        {SLOT_P509,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/
        {SLOT_P510,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(s_hms_th_pvi_ret_bds  ), {         0},         0,         0 }, /* pvi th ret amp*/

        {SLOT_P601,                NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         1,         7 }, /* rfp head module */
        {SLOT_P602,                NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         2,         8 }, /* rfp head module */
        {SLOT_P603,                NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},         9,        15 }, /* rfp head module */
        {SLOT_P604,                NO_EN, (TH_EN3 + TH_CLK6 + TH_DATA1), Slot_Legal(s_ht_th_rfp_port_mod  ), {         0},        10,        16 }, /* rfp head module */

        { SLOT_SB,                 NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket adpter */
    } ;


static WORD th_ac_bc_p101_bds[] =
    {
    TYPE_TH_PDC_25_25_CL,   0
    };

static WORD th_ac_bc_p102_bds[] =
    {
    TYPE_TH_PDC_15_15_CL,   0
    };

static WORD th_ac_bc_p103_bds[] =
    {
    TYPE_TH_PDC_5P3_5P1_CL, 0
    };

static WORD th_ac_bc_p104_bds[] =
    {
    TYPE_TH_PDC_12_4P8_CL,  0
    };

static WORD th_ac_bc_p105_bds[] =
    {
    TYPE_TH_PDC_25_25,  0
    };

static WORD th_ac_bc_p106_bds[] =
    {
    TYPE_TH_PDC_15_15,  0
    };

static WORD th_ac_bc_p107_bds[] =
    {
    TYPE_TH_PDC_11P7_5P1,   0
    };

static WORD th_ac_bc_p108_bds[] =
    {
    TYPE_TH_PDC_5P1,    0
    };

static WORD th_ac_bc_p110_bds[] =
    {
    TYPE_TH_PDC_24_24,  0
    };

static WORD th_ac_bc_p111_bds[] =
    {
    TYPE_TH_PDC_5P3_5P3,    0
    };

static WORD th_ac_bc_p112_bds[] =
    {
    TYPE_LAMBDA_PS_CTRL,    0
    };


static SLOT_INFO th_sm_ac96_bc_config[] =
    {                                            
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_sm_th_bp_bds        ), {         0},         0,         0 }, /* Backplane       */
        { SLOT_P1,  (THC_CLK0 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P2,  (THC_CLK0 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         1,         1 }, /* TH dsp/utm      */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         2,         2 }, /* TH dsp/utm      */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         3,         3 }, /* TH dsp/utm      */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         4,         4 }, /* TH dsp/utm      */
        { SLOT_P7,  (THC_CLK1 + THC_EN0), (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         1,         4 }, /* TH ap           */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         1,         4 }, /* TH dp           */
        { SLOT_P9,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         5,         8 }, /* TH dp           */
        { SLOT_P10, (THC_CLK1 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         5,         8 }, /* TH ap           */
        { SLOT_P11, (THC_CLK1 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         9,        12 }, /* TH ap           */
        { SLOT_P12,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         9,        12 }, /* TH dp           */
        { SLOT_P13,                NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        13,        16 }, /* TH dp           */
        { SLOT_P14, (THC_CLK1 + THC_EN3), (TH_EN1 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        13,        16 }, /* TH ap           */
        { SLOT_P15, (THC_CLK1 + THC_EN4), (TH_EN2 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        17,        20 }, /* TH ap           */
        { SLOT_P16,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        17,        20 }, /* TH dp           */
        { SLOT_P17,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        21,        24 }, /* TH dp           */
        { SLOT_P18, (THC_CLK1 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        21,        24 }, /* TH ap           */
        { SLOT_P19, (THC_CLK1 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P20, (THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P21, (THC_CLK3 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        49,        52 }, /* TH ap           */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        49,        52 }, /* TH dp           */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        53,        56 }, /* TH dp           */
        { SLOT_P24, (THC_CLK3 + THC_EN1), (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        53,        56 }, /* TH ap           */
        { SLOT_P25, (THC_CLK3 + THC_EN2), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        57,        60 }, /* TH ap           */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        57,        60 }, /* TH dp           */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        61,        64 }, /* TH dp           */
        { SLOT_P28, (THC_CLK3 + THC_EN3), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        61,        64 }, /* TH ap           */
        { SLOT_P29, (THC_CLK3 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        65,        68 }, /* TH ap           */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        65,        68 }, /* TH dp           */
        { SLOT_P31,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        69,        72 }, /* TH dp           */
        { SLOT_P32, (THC_CLK3 + THC_EN5), (TH_EN3 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        69,        72 }, /* TH ap           */
        { SLOT_P33, (THC_CLK2 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        25,        28 }, /* TH ap           */
        { SLOT_P34,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        25,        28 }, /* TH dp           */
        { SLOT_P35,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        29,        32 }, /* TH dp           */
        { SLOT_P36, (THC_CLK2 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        29,        32 }, /* TH ap           */
        { SLOT_P37, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        33,        36 }, /* TH ap           */
        { SLOT_P38,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        33,        36 }, /* TH dp           */
        { SLOT_P39,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        37,        40 }, /* TH dp           */
        { SLOT_P40, (THC_CLK2 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        37,        40 }, /* TH ap           */
        { SLOT_P41, (THC_CLK2 + THC_EN4), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        41,        44 }, /* TH ap           */
        { SLOT_P42,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        41,        44 }, /* TH dp           */
        { SLOT_P43,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        45,        48 }, /* TH dp           */
        { SLOT_P44, (THC_CLK2 + THC_EN5), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        45,        48 }, /* TH ap           */
        { SLOT_P45, (THC_CLK2 + THC_EN6), (TH_EN0 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P46, (THC_CLK4 + THC_EN6), (TH_EN1 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P47, (THC_CLK4 + THC_EN0), (TH_EN2 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        73,        76 }, /* TH ap           */
        { SLOT_P48,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        73,        76 }, /* TH dp           */
        { SLOT_P49,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        77,        80 }, /* TH dp           */
        { SLOT_P50, (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        77,        80 }, /* TH ap           */
        { SLOT_P51, (THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        81,        84 }, /* TH ap           */
        { SLOT_P52,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        81,        84 }, /* TH dp           */
        { SLOT_P53,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        85,        88 }, /* TH dp           */
        { SLOT_P54, (THC_CLK4 + THC_EN3), (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        85,        88 }, /* TH ap           */
        { SLOT_P55, (THC_CLK4 + THC_EN4), (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        89,        92 }, /* TH ap           */
        { SLOT_P56,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        89,        92 }, /* TH dp           */
        { SLOT_P57,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        93,        96 }, /* TH dp           */
        { SLOT_P58, (THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        93,        96 }, /* TH ap           */
        { SLOT_P59, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_buf_bds   ), {    TM_TMU},         1,         1 }, /* TH tmu buffer   */
        { SLOT_P60, (THC_CLK0 + THC_EN3), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_dir_bds   ), {    TM_TMU},         2,         2 }, /* TH tmu direct   */
        { SLOT_P61,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_bus_if_bds    ), {         0},         0,         0 }, /* TH bus if       */
        { SLOT_P62, (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_ms_buf_bds    ), {     TM_MS},         0,         0 }, /* MS buffer       */
        { SLOT_P63, (THC_CLK0 + THC_EN5), (TH_EN2 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P64, (THC_CLK0 + THC_EN6), (TH_EN3 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */

        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P110,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(th_ac_bc_p110_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_ac_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_ac_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },

        { SLOT_P200,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(s_sm_th_cb_bds        ), {         0},         0,         0 }, /* TH CB           */
/*      { SLOT_P201,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA2), Slot_Legal(??),  },
 *      { SLOT_P202,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 *      { SLOT_P203,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 */
/*      { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 },*//* TH swap block    */
/*      { SLOT_SA,                 NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 } *//* TH socket adpter */

        { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK5 + THC_EN6), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */

        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 6 */
    } ;                                                                                                      


static SLOT_INFO th_sm_ac160_bc_config[] =
    {                                            
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(s_sm_th_160_bp_bds    ), {         0},         0,         0 }, /* Backplane       */
        { SLOT_P1,  (THC_CLK0 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P2,  (THC_CLK0 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         1,         1 }, /* TH dsp/utm      */
        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         2,         2 }, /* TH dsp/utm      */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         3,         3 }, /* TH dsp/utm      */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dsp_usr_bds   ), {    TM_DPC},         4,         4 }, /* TH dsp/utm      */
        { SLOT_P7,  (THC_CLK1 + THC_EN0), (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         1,         4 }, /* TH ap           */
        { SLOT_P8,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         1,         4 }, /* TH dp           */
        { SLOT_P9,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         5,         8 }, /* TH dp           */
        { SLOT_P10, (THC_CLK1 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         5,         8 }, /* TH ap           */
        { SLOT_P11, (THC_CLK1 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},         9,        12 }, /* TH ap           */
        { SLOT_P12,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},         9,        12 }, /* TH dp           */
        { SLOT_P13,                NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        13,        16 }, /* TH dp           */
        { SLOT_P14, (THC_CLK1 + THC_EN3), (TH_EN1 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        13,        16 }, /* TH ap           */
        { SLOT_P15, (THC_CLK1 + THC_EN4), (TH_EN2 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        17,        20 }, /* TH ap           */
        { SLOT_P16,                NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        17,        20 }, /* TH dp           */
        { SLOT_P17,                NO_EN, (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        21,        24 }, /* TH dp           */
        { SLOT_P18, (THC_CLK1 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        21,        24 }, /* TH ap           */
        { SLOT_P19, (THC_CLK1 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P20, (THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P21, (THC_CLK3 + THC_EN0), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        97,       100 }, /* TH dp  (97-100) */
        { SLOT_P22,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        49,        52 }, /* TH dp           */
        { SLOT_P23,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        53,        56 }, /* TH dp           */
        { SLOT_P24, (THC_CLK3 + THC_EN1), (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       101,       104 }, /* TH dp (101-104) */
        { SLOT_P25, (THC_CLK3 + THC_EN2), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       105,       108 }, /* TH dp (105-108) */
        { SLOT_P26,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        57,        60 }, /* TH dp           */
        { SLOT_P27,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        61,        64 }, /* TH dp           */
        { SLOT_P28, (THC_CLK3 + THC_EN3), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       109,       112 }, /* TH dp (109-112) */
        { SLOT_P29, (THC_CLK3 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       113,       116 }, /* TH dp (113-116) */
        { SLOT_P30,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        65,        68 }, /* TH dp           */
        { SLOT_P31,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        69,        72 }, /* TH dp           */
        { SLOT_P32, (THC_CLK3 + THC_EN5), (TH_EN3 + TH_CLK1 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       117,       120 }, /* TH dp (117-120) */
        { SLOT_P33, (THC_CLK2 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        25,        28 }, /* TH ap           */
        { SLOT_P34,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        25,        28 }, /* TH dp           */
        { SLOT_P35,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        29,        32 }, /* TH dp           */
        { SLOT_P36, (THC_CLK2 + THC_EN1), (TH_EN3 + TH_CLK2 + TH_DATA0), Slot_Legal(s_sm_th_ap_bds        ), {  TM_ANPIN},        29,        32 }, /* TH ap           */
        { SLOT_P37, (THC_CLK2 + THC_EN2), (TH_EN0 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       145,       148 }, /* TH dp (145-148) */
        { SLOT_P38,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        33,        36 }, /* TH dp           */
        { SLOT_P39,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        37,        40 }, /* TH dp           */
        { SLOT_P40, (THC_CLK2 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       149,       152 }, /* TH dp (149-152) */
        { SLOT_P41, (THC_CLK2 + THC_EN4), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       153,       156 }, /* TH dp (153-156) */
        { SLOT_P42,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        41,        44 }, /* TH dp           */
        { SLOT_P43,                NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        45,        48 }, /* TH dp           */
        { SLOT_P44, (THC_CLK2 + THC_EN5), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       157,       160 }, /* TH dp (157-160) */
        { SLOT_P45, (THC_CLK2 + THC_EN6), (TH_EN0 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P46, (THC_CLK4 + THC_EN6), (TH_EN1 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_user_bds      ), {         0},         0,         0 }, /* TH utm          */
        { SLOT_P47, (THC_CLK4 + THC_EN0), (TH_EN2 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       121,       124 }, /* TH dp (121-124) */
        { SLOT_P48,                NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA3), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        73,        76 }, /* TH dp           */
        { SLOT_P49,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        77,        80 }, /* TH dp           */
        { SLOT_P50, (THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       125,       128 }, /* TH dp (125-128) */
        { SLOT_P51, (THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       129,       132 }, /* TH dp (129-132) */
        { SLOT_P52,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA0), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        81,        84 }, /* TH dp           */
        { SLOT_P53,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        85,        88 }, /* TH dp           */
        { SLOT_P54, (THC_CLK4 + THC_EN3), (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       133,       136 }, /* TH dp (133-136) */
        { SLOT_P55, (THC_CLK4 + THC_EN4), (TH_EN2 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       137,       140 }, /* TH dp (137-140) */
        { SLOT_P56,                NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA1), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        89,        92 }, /* TH dp           */
        { SLOT_P57,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},        93,        96 }, /* TH dp           */
        { SLOT_P58, (THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_dp_bds        ), {    TM_DPC},       141,       144 }, /* TH dp (141-144) */
        { SLOT_P59, (THC_CLK0 + THC_EN2), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_buf_bds   ), {    TM_TMU},         1,         1 }, /* TH tmu buffer   */
        { SLOT_P60, (THC_CLK0 + THC_EN3), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(s_sm_th_tmu_dir_bds   ), {    TM_TMU},         2,         2 }, /* TH tmu direct   */
        { SLOT_P61,                NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_bus_if_bds    ), {         0},         0,         0 }, /* TH bus if       */
        { SLOT_P62, (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_ms_buf_bds    ), {     TM_MS},         0,         0 }, /* MS buffer       */
        { SLOT_P63, (THC_CLK0 + THC_EN5), (TH_EN2 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */
        { SLOT_P64, (THC_CLK0 + THC_EN6), (TH_EN3 + TH_CLK3 + TH_DATA3), Slot_Legal(s_sm_th_rf_user_bds   ), {         0},         0,         0 }, /* TH utm & rf01   */


        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_ac_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_ac_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P110,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(th_ac_bc_p110_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_ac_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_ac_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },

        { SLOT_P200,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(s_sm_th_cb_bds        ), {         0},         0,         0 }, /* TH CB           */
/*      { SLOT_P201,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA2), Slot_Legal(??),  },
 *      { SLOT_P202,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 *      { SLOT_P203,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA3), Slot_Legal(??),  },
 */
/*      { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 },*//* TH swap block    */
/*      { SLOT_SA,                 NO_EN, (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 } *//* TH socket adpter */

        { SLOT_SB,                 NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK5 + THC_EN6), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */

        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 6 */
    } ;                                                                                                      
#endif

/************************************************************************************
 *
 *      SYNCHRO CS TEST HEAD
 *
 ***********************************************************************************/
#ifdef SYNCHRO_CS
/* CS Test Head, Slot 0 (Backplane */
static WORD sync_cs_th_24_04_bds[] =
    {
    TYPE_SYNCH_CS_TH_BP,    1 | EXACT_MATCH_REQUIRED

    };

static WORD sync_cs_th_24_16_bds[] =
    {
    TYPE_SYNCH_CS_TH_BP,    2 | EXACT_MATCH_REQUIRED

    };

/* CS Test Head, SLots 1,2,3 */
static WORD sync_cs_th_ap_bds[] = 
    {
    TYPE_CS_TH_OCTAL_AP,    0
    };                       

/* CS Test Head Slots 5,6,7 (User Cards) */
static WORD sync_cs_th_user_bds[] =
    {
    TYPE_CS_TH_USER_1,  0,
    TYPE_CS_TH_USER_2,  0,
    };

/* CS Test Head Slots 4 (on 24_04), or Slots 4,5,6,7 (24_16)*/
static WORD sync_cs_th_dp_bds[] =
    {
    TYPE_HMS_TH_DP,             1,
    TYPE_HMS_TH_DP_HV,          2,
    TYPE_HMS_TH_DP_TERMINATOR,  0,
    TYPE_HMS_TH_HIPER_DIG_PIN,  0
    };

/* CS Test Head, Slots 8,9 */
static WORD sync_cs_th_ht_user_bds [] =
    {
/*        TYPE_UTH_DTM,       0, not known right now !!!! */
        TYPE_HMS_TH_MATRIX, 0,
        TYPE_TH_USER_TM,    0,  TYPE_TH_USER_TM,    1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,    3,  TYPE_TH_USER_TM,    4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,    0,  TYPE_UTH_HSXMIT,    1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,    0,  TYPE_UTH_LSXMIT,    1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,      0,  TYPE_UTH_RECV,      1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,      0,  TYPE_UTH_HSDR,      1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,    0,  TYPE_UTH_MATRIX,    1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,      0,  TYPE_UTH_QDCL,      1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,    0,  TYPE_UTH_SAMPVM,    1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP, 0,  TYPE_UTH_SERVO_CMP, 1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,      0,  TYPE_UTH_VREF,      1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,0,  TYPE_UTH_FILTER,    0,
        TYPE_UTH_ATTEN_GAIN,0,  TYPE_UTH_TRIM_LOAD, 0,  TYPE_TH_HT_USER_TEST, 0,
        TYPE_HVR_UTH,       0,  TYPE_TH_VMATRIX,    0,  TYPE_UTH_HT_VMS_MUX,    0,

        TYPE_HMS_TH_DSP_BUFFER,     0,
        TYPE_HMS_TH_DSP_HR_BUFFER,  0,
        TYPE_TH_SMS_HT_HS,          0,
        TYPE_TH_HT_USER_TEST,       0,
        TYPE_TH_SMS_HT_IF,          0,
        TYPE_TH_SMS_HT_HS2,         0

    } ;

/* CS Test Head Slot 10 */
    /* uses s_hit_th_tmu_bds */

/* CS Test Head Slot 11 */
    /* uses s_hit_th_ms_buf_bds */

/* CS Test Head Slot 20 */
static WORD sync_cs_th_rf_src_bds[] =
    {
    TYPE_CS_TH_RF_SOURCE,   0
    };

/* CS Test Head Slot 21 */
static WORD sync_cs_th_rf_meas_bds[] =
    {
    TYPE_CS_TH_RF_MEASURE,  0
    };

/* CS Test Head Slot 22 */
    /* uses s_hms_th_buf_if_bds */

/* CS Test Head Slot 1000 */
/* CS Test Head Slot 1001 */

static SLOT_INFO cs_th_24_04_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */    
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(sync_cs_th_24_04_bds    ), {           0},   0,  0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_ap_bds       ), {    TM_ANPIN},   1,  8 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_ap_bds       ), {    TM_ANPIN},   9, 16 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_ap_bds       ), {    TM_ANPIN},  17, 24 }, /* TH ap       */

        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_dp_bds       ), {    TM_DPC  },   1,  4 }, /* TH dp       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(sync_cs_th_user_bds     ), {         0  },   0,  0 }, /* TH dp       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(sync_cs_th_user_bds     ), {         0  },   0,  0}, /* TH dp       */
        { SLOT_P7,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(sync_cs_th_user_bds     ), {         0  },   0,  0}, /* TH dp  */

        { SLOT_P8,  (THC_CLK4 + THC_EN1), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(sync_cs_th_ht_user_bds  ), {    TM_DPC  },   1,  1 }, /* TH dsp buf, or user  */
        { SLOT_P9,  (THC_CLK4 + THC_EN1), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(sync_cs_th_ht_user_bds  ), {    TM_DPC  },   2,  2 }, /* TH dsp buf, or user  */
        { SLOT_P10,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th_tmu_bds        ), {    TM_TMU  },   0,  0 }, /* TH tmu      */
        { SLOT_P11,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds     ), {    TM_MS   },   0,  0 }, /* TH MS buf   */

        { SLOT_P20,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(sync_cs_th_rf_src_bds   ), {    TM_RF3G },   0,  0 }, /* TH RF Source */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(sync_cs_th_rf_meas_bds  ), {    TM_RF3G },   0,  0 }, /* TH RF Measure */
        { SLOT_P22,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds     ), {          0 },   0,  0 }, /* TH bus if   */

        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },
        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */


        { SLOT_SB,  (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 6 */
    } ;


static SLOT_INFO cs_th_24_16_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer
 */    
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(sync_cs_th_24_16_bds    ), {           0},   0,  0 }, /* Backplane   */
        { SLOT_P1,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_ap_bds       ), {    TM_ANPIN},   1,  8 }, /* TH ap       */
        { SLOT_P2,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_ap_bds       ), {    TM_ANPIN},   9, 16 }, /* TH ap       */
        { SLOT_P3,                 NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_ap_bds       ), {    TM_ANPIN},  17, 24 }, /* TH ap       */

        { SLOT_P4,                 NO_EN, (TH_EN3 + TH_CLK0 + TH_DATA0), Slot_Legal(sync_cs_th_dp_bds       ), {    TM_DPC  },   1,  4 }, /* TH dp       */
        { SLOT_P5,                 NO_EN, (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal(sync_cs_th_dp_bds       ), {    TM_DPC  },   5,  8 }, /* TH dp       */
        { SLOT_P6,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA1), Slot_Legal(sync_cs_th_dp_bds       ), {    TM_DPC  },   9, 12 }, /* TH dp       */
        { SLOT_P7,                 NO_EN, (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(sync_cs_th_dp_bds       ), {    TM_DPC  },  13, 16 }, /* TH dp  */

        { SLOT_P8,  (THC_CLK4 + THC_EN1), (TH_EN2 + TH_CLK1 + TH_DATA1), Slot_Legal(sync_cs_th_ht_user_bds  ), {    TM_DPC  },   1,  1 }, /* TH dsp buf, or user  */
        { SLOT_P9,  (THC_CLK4 + THC_EN1), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(sync_cs_th_ht_user_bds  ), {    TM_DPC  },   2,  2 }, /* TH dsp buf, or user  */
        { SLOT_P10,                NO_EN, (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(s_hit_th_tmu_bds        ), {    TM_TMU  },   0,  0 }, /* TH tmu      */
        { SLOT_P11,                NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA1), Slot_Legal(s_hit_th_ms_buf_bds     ), {    TM_MS   },   0,  0 }, /* TH MS buf   */

        { SLOT_P20,                NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA0), Slot_Legal(sync_cs_th_rf_src_bds   ), {    TM_RF3G },   0,  0 }, /* TH RF Source */
        { SLOT_P21,                NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA0), Slot_Legal(sync_cs_th_rf_meas_bds  ), {    TM_RF3G },   0,  0 }, /* TH RF Measure */
        { SLOT_P22,                NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(s_hms_th_bus_if_bds     ), {          0 },   0,  0 }, /* TH bus if   */

        {SLOT_P100,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(th_bc_bp_bds      ), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        {SLOT_P101,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds), {         0},         0,         0 }, 
        {SLOT_P102,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds), {         0},         0,         0 }, 
        {SLOT_P103,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds), {         0},         0,         0 }, 
        {SLOT_P104,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds), {         0},         0,         0 }, 
        {SLOT_P105,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p105_bds), {         0},         0,         0 }, 
        {SLOT_P106,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds), {         0},         0,         0 }, 
        {SLOT_P107,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds), {         0},         0,         0 }, 
        {SLOT_P108,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds), {         0},         0,         0 }, 
        {SLOT_P109,                NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds), {         0},         0,         0 }, 

        {SLOT_P111,                NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds), {         0},         0,         0  },
        {SLOT_P112,                NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds), { SLOT_P112}, SLOT_P101, SLOT_P112  },
        {SLOT_P314,                NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(s_hms_th_pwr_adpt_bds ), {         0},         0,         0 },/* cable adapter  */


        { SLOT_SB,  (THC_CLK3 + THC_EN2), (TH_EN1 + TH_CLK6 + TH_DATA3), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK5 + THC_EN7), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK6 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK6 + THC_EN7), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5,                NO_EN, (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 6 */
    } ;

#endif   //if SYNCHRO_CS

/***********************************************************************************/
/*                                                                                 */
/*      FUSION HF VX250/VX500 Digital Crate 0                                      */
/*                                                                                 */
/***********************************************************************************/
//first define valid board types(using part number) for each slot

//FARM boards
static WORD hf_dig_crate_farm_bds[] =
{ TYPE_FARMCT_BD,  0,
  TYPE_FARMNT_BD,  0,
  TYPE_FARM500_BD, 0
};

//DWBF boards
static WORD hf_dig_crate_dwbf_bds[] =
{ TYPE_DWBFCT_BD,  0,
  TYPE_DWBFNT_BD,  0,
  TYPE_DWBFNTa_BD, 0
};

//dpro boards
static WORD hf_dig_crate_dpro_bds[] =
{ TYPE_DPROL_BD,  0,
  TYPE_DPROPL_BD, 0
};

//TSI boards
static WORD hf_dig_crate_tsi_bds[] =
{ TYPE_TSICT_BD,  0,
  TYPE_TSINT_BD,  0,
  TYPE_TSI500_BD, 0,
  TYPE_TSINTa_BD, 0,
  TYPE_TSI3_BD,   0
};
//CBIF boards
static WORD hf_dig_crate_cbif_bds[] =
{ TYPE_CBIFNT_BD,  0,
  TYPE_CBIFGL2_BD, 0
};

//TRIG boards
static WORD hf_dig_crate_trig_bds[] =
{ TYPE_TRIGNT_BD, 0 };

    
// TEST HEAD
//test head pec cards
static WORD hf_dig_head_pec_bds[] =
{ TYPE_PECCT_BD,  0,
  TYPE_PECHF_BD,  0,
  TYPE_PECHV_BD,  0,
  TYPE_HSDC_BD,   0
};

//this is a pseudo backplane for fusion HF digital crate
static WORD  hf_dig0_bp_bds []            = { TYPE_DIGITAL_CRATE,   2 };
static WORD  hf_dig1_bp_bds []            = { TYPE_DIGITAL_CRATE,   3 };
static WORD  hf_dig2_bp_bds []            = { TYPE_DIGITAL_CRATE,   4 };
static WORD  hf_dig3_bp_bds []            = { TYPE_DIGITAL_CRATE,   5 };

//here is the table, all those digital slots are not controlled by eeprom, so all
//tm_en and eeprom are '0'; the pin is the digital pin number, only dpro boards have
//a valid tmid
static SLOT_INFO hf_dig0_config[] =
{
    /* slot      RegName     eeprom  ct     legal_type                  tmid     first_pin   last_pin */
    { SLOT_BP,    0,           0,       Slot_Legal(hf_dig0_bp_bds),          0,        0,           255  }, //pseudo backplane
    { SLOT_J01,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        0,           15   }, //FARM board 0
    { SLOT_J02,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        16,          31   }, //FARM 1
    { SLOT_J03,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        32,          47   }, //FARM 2
    { SLOT_J04,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        48,          63   }, //FARM 3
    { SLOT_J05,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   TM_DPRO,  0,           127  }, //DPRO board 0
    { SLOT_J06,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        0,           127  }, //DWBF boards 0
    { SLOT_J07,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        64,          79   }, //FARM 4
    { SLOT_J08,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        80,          95   }, //FARM 5
    { SLOT_J09,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        96,          111  }, //FARM 6
    { SLOT_J10,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        112,         127  }, //FARM 7
    //spare
    { SLOT_J12,   CBIFID,      0,       Slot_Legal(hf_dig_crate_cbif_bds),   0,        0,           255  }, //CBIF - only 1 in a crate

    //the other half in this crate
    { SLOT_J13,   TSIID,       0,       Slot_Legal(hf_dig_crate_tsi_bds),    0,        0,           255  }, //TSI - only 1
    { SLOT_J14,   TRIGID,      0,       Slot_Legal(hf_dig_crate_trig_bds),   0,        0,           255  }, //TRIG - only 1
    { SLOT_J15,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        128,         143  }, //FARM 8
    { SLOT_J16,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        144,         159  }, //FARM 9
    { SLOT_J17,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        160,         175  }, //FARM 10
    { SLOT_J18,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        176,         191  }, //FARM 11
    { SLOT_J19,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        128,         255  }, //DWBF 1
    { SLOT_J20,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   0,        128,         255  }, //DPRO 1
    { SLOT_J21,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        192,         207  }, //FARM 12
    { SLOT_J22,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        208,         223  }, //FARM 13
    { SLOT_J23,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        224,         239  }, //FARM 14
    { SLOT_J24,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        240,         255  }  //FARM 15
};

//the other 3 digital crate will be just like the first one, the only difference is the pin number
//associated with each board
static SLOT_INFO hf_dig1_config[] =
{
    /* slot      RegName     eeprom  ct     legal_type                  tmid     first_pin   last_pin */
    { SLOT_BP,    0,           0,       Slot_Legal(hf_dig1_bp_bds),          0,        0,           511  }, //pseudo backplane    
    { SLOT_J01,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        256,         271  }, //FARM board 0
    { SLOT_J02,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        272,         287  }, //FARM 1
    { SLOT_J03,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        288,         303  }, //FARM 2
    { SLOT_J04,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        304,         319  }, //FARM 3
    { SLOT_J05,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   TM_DPRO,  256,         383  }, //DPRO board 0
    { SLOT_J06,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        256,         383  }, //DWBF boards 0
    { SLOT_J07,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        320,         335  }, //FARM 4
    { SLOT_J08,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        336,         351  }, //FARM 5
    { SLOT_J09,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        352,         367  }, //FARM 6
    { SLOT_J10,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        368,         383  }, //FARM 7
    //spare
    { SLOT_J12,   CBIFID,      0,       Slot_Legal(hf_dig_crate_cbif_bds),   0,        256,         511  }, //CBIF - only 1 in a crate

    //the other half in this crate
    { SLOT_J13,   TSIID,       0,       Slot_Legal(hf_dig_crate_tsi_bds),    0,        256,         511  }, //TSI - only 1
    //TRIGNT board should only be in the first digital crate, if we detected it in any other digital crate, error!
    //{ SLOT_J14,   TRIGID,      0,       Slot_Legal(hf_dig_crate_trig_bds),   0,        256,         511  }, //TRIG - only 1
    { SLOT_J15,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        384,         399  }, //FARM 8
    { SLOT_J16,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        400,         415  }, //FARM 9
    { SLOT_J17,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        416,         431  }, //FARM 10
    { SLOT_J18,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        432,         447  }, //FARM 11
    { SLOT_J19,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        384,         511  }, //DWBF 1
    { SLOT_J20,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   0,        384,         511  }, //DPRO 1
    { SLOT_J21,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        448,         463  }, //FARM 12
    { SLOT_J22,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        464,         479  }, //FARM 13
    { SLOT_J23,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        480,         495  }, //FARM 14
    { SLOT_J24,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        496,         511  }  //FARM 15
};

static SLOT_INFO hf_dig2_config[] =
{
    /* slot       Regname      eeprom  ct     legal_type                  tmid     first_pin   last_pin */
    { SLOT_BP,    0,           0,       Slot_Legal(hf_dig2_bp_bds),          0,        0,           687  }, //pseudo backplane    
    { SLOT_J01,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        512,         527  }, //FARM board 0
    { SLOT_J02,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        528,         543  }, //FARM 1
    { SLOT_J03,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        544,         559  }, //FARM 2
    { SLOT_J04,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        560,         575  }, //FARM 3
    { SLOT_J05,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   TM_DPRO,  512,         639  }, //DPRO board 0
    { SLOT_J06,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        512,         639  }, //DWBF boards 0
    { SLOT_J07,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        576,         591  }, //FARM 4
    { SLOT_J08,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        592,         607  }, //FARM 5
    { SLOT_J09,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        608,         623  }, //FARM 6
    { SLOT_J10,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        624,         639  }, //FARM 7
    //spare
    { SLOT_J12,   CBIFID,      0,       Slot_Legal(hf_dig_crate_cbif_bds),   0,        512,         767  }, //CBIF - only 1 in a crate

    //the other half in this crate
    { SLOT_J13,   TSIID,       0,       Slot_Legal(hf_dig_crate_tsi_bds),    0,        512,         767  }, //TSI - only 1
    //{ SLOT_J14,   TRIGID,      0,       Slot_Legal(hf_dig_crate_trig_bds),   0,        512,         767  }, //TRIG - only 1
    { SLOT_J15,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        640,         655  }, //FARM 8
    { SLOT_J16,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        656,         671  }, //FARM 9
    { SLOT_J17,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        672,         687  }, //FARM 10
    { SLOT_J18,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        688,         703  }, //FARM 11
    { SLOT_J19,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        640,         767  }, //DWBF 1
    { SLOT_J20,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   0,        640,         767  }, //DPRO 1
    { SLOT_J21,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        704,         719  }, //FARM 12
    { SLOT_J22,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        720,         735  }, //FARM 13
    { SLOT_J23,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        736,         751  }, //FARM 14
    { SLOT_J24,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        752,         767  }  //FARM 15
};

static SLOT_INFO hf_dig3_config[] =
{
    /* slot      tm_en      eeprom  ct     legal_type                  tmid     first_pin   last_pin */
    { SLOT_BP,    0,           0,       Slot_Legal(hf_dig3_bp_bds),          0,        0,           1023  }, //pseudo backplane    
    { SLOT_J01,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        768,         783  }, //FARM board 0
    { SLOT_J02,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        784,         799  }, //FARM 1
    { SLOT_J03,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        800,         815  }, //FARM 2
    { SLOT_J04,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        816,         831  }, //FARM 3
    { SLOT_J05,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   TM_DPRO,  768,         895  }, //DPRO board 0
    { SLOT_J06,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        768,         895  }, //DWBF boards 0
    { SLOT_J07,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        832,         847  }, //FARM 4
    { SLOT_J08,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        848,         863  }, //FARM 5
    { SLOT_J09,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        864,         879  }, //FARM 6
    { SLOT_J10,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        880,         895  }, //FARM 7
    //spare
    { SLOT_J12,   CBIFID,      0,       Slot_Legal(hf_dig_crate_cbif_bds),   0,        768,         1023 }, //CBIF - only 1 in a crate

    //the other half in this crate
    { SLOT_J13,   TSIID,       0,       Slot_Legal(hf_dig_crate_tsi_bds),    0,        768,         1023 }, //TSI - only 1
    //{ SLOT_J14,   TRIGID,      0,       Slot_Legal(hf_dig_crate_trig_bds),   0,        768,         1023 }, //TRIG - only 1
    { SLOT_J15,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        896,         911  }, //FARM 8
    { SLOT_J16,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        912,         127  }, //FARM 9
    { SLOT_J17,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        928,         943  }, //FARM 10
    { SLOT_J18,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        944,         959  }, //FARM 11
    { SLOT_J19,   DWBFID,      0,       Slot_Legal(hf_dig_crate_dwbf_bds),   0,        896,         1023 }, //DWBF 1
    { SLOT_J20,   DPROLID,     0,       Slot_Legal(hf_dig_crate_dpro_bds),   0,        896,         1023 }, //DPRO 1
    { SLOT_J21,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        960,         975  }, //FARM 12
    { SLOT_J22,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        976,         991  }, //FARM 13
    { SLOT_J23,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        992,         1007 }, //FARM 14
    { SLOT_J24,   FARMID,      0,       Slot_Legal(hf_dig_crate_farm_bds),   0,        1008,        1023 }  //FARM 15
};
/***********************************************************************************/
/*                                                                                 */
/*      FUSION HF TEST HEAD                                                        */
/*                                                                                 */
/***********************************************************************************/
  

static WORD fusion_th_hf_bp_bds [] =
    {
        TYPE_TH_FUSION_HF_CRATE, 0
    } ;
static WORD fusion_th_hf_16_mod_bp_bds [] =
    {
        TYPE_TH_FUSION_HF_CRATE, 0,
        TYPE_TH_FUSION_HF_16_MOD_CRATE, 0
    } ;

static WORD fusion_th_hf_digital_bp [] =
    {
        TYPE_TH_FUSION_HF_DIGITAL_BP, 0
    } ;

static WORD fusion_th_hf_thbdhf_bds [] =
    {
        TYPE_HF_TH_THBDHF, 0
    } ;

static WORD fusion_th_hf_rf_bds [] =
    {
        TYPE_UTH_RF01,        0,  TYPE_UTH_RF01,        1,  TYPE_UTH_RF01,      2,
        TYPE_TH_RF01_PIN,     0,  TYPE_TH_RF01_PIN,     1,  TYPE_TH_RF01_PIN,   2,
        TYPE_HMS_TH_MATRIX,   0,
        TYPE_TH_USER_TM,      0,  TYPE_TH_USER_TM,      1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,      3,  TYPE_TH_USER_TM,      4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,      0,  TYPE_UTH_HSXMIT,      1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,      0,  TYPE_UTH_LSXMIT,      1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,        0,  TYPE_UTH_RECV,        1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,        0,  TYPE_UTH_HSDR,        1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,      0,  TYPE_UTH_MATRIX,      1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,        0,  TYPE_UTH_QDCL,        1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,      0,  TYPE_UTH_SAMPVM,      1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP,   0,  TYPE_UTH_SERVO_CMP,   1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,        0,  TYPE_UTH_VREF,        1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,  0,  TYPE_UTH_FILTER,      0,  TYPE_UTH_WBS_HT,    0,
        TYPE_TH_HT_USER_TEST, 0,  TYPE_HVR_UTH,         0,  TYPE_TH_VMATRIX,    0,
        TYPE_UTH_ATTEN_GAIN,  0,  TYPE_UTH_HT_VMS_MUX,  0,  TYPE_UTH_SMS_WBFE_HF,   0,
        TYPE_UTH_AUXGEN_JMP,  0
    } ;

static WORD fusion_th_hf_tmu_bds [] =
    {
        TYPE_TH_TMU, 0
    } ;

static WORD fusion_th_hf_sms_bds [] =
    {
        TYPE_TH_SMS_HS_BUFFER, 0, TYPE_TH_SMS_HR_BUFFER, 0, TYPE_TH_SMS_IF_BUFFER, 0, TYPE_TH_SMS_HS2_BUFFER, 0 
    } ;

static WORD fusion_th_hf_vms_bds [] =
    {
        TYPE_TH_DSP_BUFFER, 0, TYPE_TH_DSP_HR_BUFFER, 0 
    } ;
    
static WORD fusion_th_hf_ap_bds [] =
    {
        TYPE_CS_TH_OCTAL_AP, 0
    } ;

static WORD fusion_th_hf_ms_buf_bds [] =
    {
        TYPE_TH_MS_BUFFER, 0
    } ;

static WORD fusion_th_hf_thbif_bds [] =
    {
        TYPE_HF_TH_BUS_IF, 0
    } ;

static WORD fusion_th_hf_modules[] =
    {
    TYPE_TH_PPS_5A_PIN,          0,    TYPE_TH_CPS_5A_PIN,    0,
    TYPE_TH_RF3500_BIDIR_MODULE, 0, TYPE_TH_RFMP_BIDIR_MODULE, 0,
    TYPE_TH_RF_6GHZ_BIDIR_MODULE  , 0, TYPE_TH_ECPS_60A_PIN, 0,
    TYPE_TH_ECPS_PROTO_PIN, 0
    };


static WORD fusion_th_hf_aws_bds [] =
    {
        TYPE_UTH_RF01,        0,  TYPE_UTH_RF01,        1,  TYPE_UTH_RF01,      2,
        TYPE_TH_RF01_PIN,     0,  TYPE_TH_RF01_PIN,     1,  TYPE_TH_RF01_PIN,   2,
        TYPE_HMS_TH_MATRIX,   0,
        TYPE_TH_USER_TM,      0,  TYPE_TH_USER_TM,      1,  TYPE_TH_USER_TM,    2,
        TYPE_TH_USER_TM,      3,  TYPE_TH_USER_TM,      4,  TYPE_TH_USER_TM,    8,
        TYPE_UTH_HSXMIT,      0,  TYPE_UTH_HSXMIT,      1,  TYPE_UTH_HSXMIT,    2,
        TYPE_UTH_LSXMIT,      0,  TYPE_UTH_LSXMIT,      1,  TYPE_UTH_LSXMIT,    2,
        TYPE_UTH_RECV,        0,  TYPE_UTH_RECV,        1,  TYPE_UTH_RECV,      2,
        TYPE_UTH_HSDR,        0,  TYPE_UTH_HSDR,        1,  TYPE_UTH_HSDR,      2,
        TYPE_UTH_MATRIX,      0,  TYPE_UTH_MATRIX,      1,  TYPE_UTH_MATRIX,    2,
        TYPE_UTH_QDCL,        0,  TYPE_UTH_QDCL,        1,  TYPE_UTH_QDCL,      2,
        TYPE_UTH_SAMPVM,      0,  TYPE_UTH_SAMPVM,      1,  TYPE_UTH_SAMPVM,    2,
        TYPE_UTH_SERVO_CMP,   0,  TYPE_UTH_SERVO_CMP,   1,  TYPE_UTH_SERVO_CMP, 2,
        TYPE_UTH_VREF,        0,  TYPE_UTH_VREF,        1,  TYPE_UTH_VREF,      2,
        TYPE_UTH_VREF_SERVO,  0,  TYPE_UTH_FILTER,      0,  TYPE_UTH_WBS_HT,    0,
        TYPE_TH_HT_USER_TEST, 0,  TYPE_HVR_UTH,         0,  TYPE_TH_VMATRIX,    0,
        TYPE_UTH_ATTEN_GAIN,  0,  TYPE_UTH_HT_VMS_MUX,  0,  TYPE_UTH_HF_AWS1000,0
    } ;

static WORD fusion_th_hf_pwr_bp_bds[] =
    {
    TYPE_TH_LAMBDA_PWR_BP,  0
    };

static WORD fusion_th_hf_p101_bds[] =
    {
    TYPE_TH_PDC_25_25,   0,
    TYPE_TH_PDC_25_25_CE,   0
    };

static WORD fusion_th_hf_p102_bds[] =
    {
    TYPE_TH_PDC_15_15,   0,
    TYPE_TH_PDC_15_15_CE,   0
    };

static WORD fusion_th_hf_p103_bds[] =
    {
    TYPE_TH_PDC_5P3_5P1, 0,
    TYPE_TH_PDC_5P3_5P1_CE, 0
    };

static WORD fusion_th_hf_p104_bds[] =
    {
    TYPE_TH_PDC_12_75W,  0,
    TYPE_TH_PDC_12_75W_CE,  0
    };

static WORD fusion_th_hf_p105_bds[] =
    {
    TYPE_TH_PDC_25_25,   0,
    TYPE_TH_PDC_25_25_CE,   0
    };

static WORD fusion_th_hf_p106_bds[] =
    {
    TYPE_TH_PDC_15_15_10A,  0, TYPE_TH_PDC_15_15_20A, 0,
    TYPE_TH_PDC_15_15_10A_CE,  0
    };

static WORD fusion_th_hf_p107_bds[] =
    {
    TYPE_TH_PDC_5P1_75W,   0,
    TYPE_TH_PDC_5P1_75W_CE,   0
    };

static WORD fusion_th_hf_p108_bds[] =
    {
    TYPE_TH_PDC_5P1,    0,
    TYPE_TH_PDC_5P1_CE,    0
    };

static WORD fusion_th_hf_p109_bds[] =
    {
    TYPE_TH_PDC_12_75W,  0,
    TYPE_TH_PDC_12_75W_CE,  0
    };

static WORD fusion_th_hf_p110_bds[] =
    {
    TYPE_TH_PDC_2P1,  0
    };

static WORD fusion_th_hf_p111_bds[] =
    {
    TYPE_TH_PDC_5P3,    0,
    TYPE_TH_PDC_5P3_CE,    0
    };

static WORD fusion_th_hf_p112_bds[] =
    {
    TYPE_LAMBDA_PS_CTRL,    0
    };

static WORD th_hf_pwr_adapt_bds[] =
    {
    TYPE_HF_TH_PWR_ADAPTER, 0
    };

/* Begin VX4 TH HF stuff */


static WORD fusion_th_hf_vx4_dig_bp_bds [] =
    {
        TYPE_TH_FUSION_HF_VX4_DIGITAL_BP, 0 | EXACT_MATCH_REQUIRED,
        TYPE_TH_FUSION_HF_VX4_DIGITAL_BP, 1 | EXACT_MATCH_REQUIRED
    } ;

static WORD fusion_th_hf_pecvx_bds [] =
    {
        TYPE_TH_HF_PECVX, 0,
	TYPE_TH_HF_GTO_ML, 0,
	TYPE_TH_HF_GTO_ML_PECVX, 0,
	TYPE_TH_HF_GPCB, 0 
    } ;

static WORD fusion_th_hf_tmbd_bds [] =
    {
        TYPE_TH_HF_TMBD,  0,
        TYPE_TH_HF_TMBD2, 0
    } ;

static WORD fusion_th_hf_power_bds [] =
    {
        TYPE_TH_HF_POWER_BD, 0
    } ;

static WORD fusion_th_hf_facb_bds [] =
    {
        TYPE_TH_HF_FACB, 0
    } ;

static WORD fusion_th_hf_ftbp_bds [] =
    {
        TYPE_TH_HF_FTBP, 0
    } ;

static WORD fusion_th_hf_vxbuf_bds [] =
    {
        TYPE_TH_HF_VXBUF, 0
    } ;

static WORD fusion_th_hf_vx4_thbif_bds [] =
    {
        TYPE_TH_HF_VX4_THBIF, 0
    } ;

static WORD fusion_th_hf_vx4_p112_bds[] =
    {
        TYPE_LAMBDA_VX4_PS_CTRL,   0,
        TYPE_LAMBDA_VX4_PS_CTRL_2, 0
    };

/* End VX4 stuff */

/* Begin VX5 TH HF stuff */

static WORD fusion_th_hf_vx5_dig_bp_bds [] =
    {
	TYPE_TH_FUSION_HF_VX5_DIGITAL_BP, 0
    } ;

static WORD fusion_th_hf_jpec_bds [] =
    {
        TYPE_TH_HF_JPEC, 0 ,
	TYPE_TH_HF_PECVX, 5, 
	TYPE_TH_HF_GTO_ML, 0,
	TYPE_TH_HF_GTO_ML_JPEC, 0, 
	TYPE_TH_HF_GTO_ML_PECVX, 0,
	TYPE_TH_HF_GPCB, 0 
    } ;

/* VX4 Defintions for vx5 backplane */ 

static WORD fusion_th_hf_vx4_2_dig_bp_bds [] =
	{ 
	TYPE_TH_FUSION_HF_VX4_DIGITAL_BP, 2  | EXACT_MATCH_REQUIRED
	} ;

static WORD fusion_th_hf_pecvx_bds_04 [] =
	{
	TYPE_TH_HF_PECVX, 4, 	
	TYPE_TH_HF_GTO_ML, 0,
	TYPE_TH_HF_GTO_ML_PECVX, 0,
	TYPE_TH_HF_GPCB, 0 
	} ;


/* End VX5 stuff */

/* Begin VX5_EPC TH HF stuff */

    
static WORD fusion_th_hf_vx5_epcbif_bds [] =
    {
	TYPE_TH_HF_VX5_EPCBIF_BP, 0
    } ;

static WORD fusion_th_hf_jpec_epc_bds [] =
    {
        TYPE_TH_HF_JPEC, 3
    } ;

static WORD fusion_th_hf_vxbuf_epc_bds [] =
    {
        TYPE_TH_HF_VXBUF_EPC, 0
    } ;
  
static WORD fusion_th_hf_facb_epc_bds [] =
       {
           TYPE_TH_HF_FACB_EPC, 0
       } ;

static WORD fusion_th_hf_tmbd_epc_bds [] =
    {
        TYPE_TH_HF_TMBD_EPC,  0
    } ; 

static WORD fusion_th_hf_dpb_1_bds [] =
    {
        TYPE_TH_DBP_1,  0
    } ;

static WORD fusion_th_hf_dpb_2_bds [] =
    {
        TYPE_TH_DBP_2,  0
    } ;

/* End VX5_EPC stuff */

/* Begin VX6 TH HF stuff */

static WORD fusion_th_hf_vx6_dig_bp_bds [] =
    {
	TYPE_TH_FUSION_HF_VX6_DIGITAL_BP, 0
    } ;

static WORD fusion_th_hf_cpec_bds [] =
    {
    TYPE_TH_HF_CPEC, 0
    } ;
	
static WORD fusion_th_hf_faxb_bds [] =
	{
	TYPE_TH_HF_FAXB, 0
	} ;

static WORD fusion_th_hf_tmxb_bds [] =
	{
    TYPE_TH_HF_TMXB, 0
	} ;
   
static WORD fusion_th_hf_vx6_ftbp_bds [] =
    {
    TYPE_TH_HF_FTBPX, 0
    } ;

static WORD fusion_th_hf_vx6_power_bds [] =
    {
    TYPE_TH_HF_FTBPX_POWER_BOARD, 0
    } ;

/* End VX6 stuff */

/* Begin HF proto test head */
static SLOT_INFO hf_th_proto_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_bp_bds    ), {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  13, 13 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  14, 14 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  15, 15 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  16, 16 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds     ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds     ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds     ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds     ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds     ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds     ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds     ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds     ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds     ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds     ), { SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 8 */
    } ;
 
static SLOT_INFO hf_th_proto_vms_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_bp_bds    ), {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   1,  1 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   2,  2 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   3,  3 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   4,  4 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), { SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p101_bds     ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p102_bds     ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p103_bds     ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(th_hms_bc_p104_bds     ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p106_bds     ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p107_bds     ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(th_hms_bc_p108_bds     ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p109_bds     ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p111_bds     ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(th_hms_bc_p112_bds     ), { SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 8 */
    } ;

static SLOT_INFO hf_th_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_bp_bds    ), {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  13, 13 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  14, 14 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  15, 15 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  16, 16 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), {   SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p101_bds  ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p102_bds  ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p103_bds  ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p104_bds  ), {           0},   0,  0 }, 
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p105_bds  ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p106_bds  ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p107_bds  ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p108_bds  ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p109_bds  ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p111_bds  ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p112_bds  ), {   SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 },  /* TH socket module 8 */

        //digital pec cards - the eeprom is not used at all (HF head pec card not based on eeprom), so we don't care
        //the second member is the digital register name to read, last two members are first pin/last pin associated with the card
        { SLOT_J2001,              PECID, (TH_EN0 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   0,    15 }, /* PECHF       */
        { SLOT_J2002,              PECID, (TH_EN1 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   16,   31 }, /* PECHF       */
        { SLOT_J2003,              PECID, (TH_EN2 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   32,   47 }, /* PECHF       */
        { SLOT_J2004,              PECID, (TH_EN3 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   48,   63 }, /* PECHF       */
        { SLOT_J2005,              PECID, (TH_EN4 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   64,   79 }, /* PECHF       */
        { SLOT_J2006,              PECID, (TH_EN5 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   80,   95 }, /* PECHF       */
        { SLOT_J2007,              PECID, (TH_EN6 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   96,   111 }, /* PECHF       */
        { SLOT_J2008,              PECID, (TH_EN7 + TH_CLK16 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   112,  127 }, /* PECHF       */
        { SLOT_J2009,              PECID, (TH_EN0 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   128,  143 }, /* PECHF       */
        { SLOT_J2010,              PECID, (TH_EN1 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   144,  159 }, /* PECHF       */
        { SLOT_J2011,              PECID, (TH_EN2 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   160,  175 }, /* PECHF       */
        { SLOT_J2012,              PECID, (TH_EN3 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   176,  191 }, /* PECHF       */
        { SLOT_J2013,              PECID, (TH_EN4 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   192,  207 }, /* PECHF       */
        { SLOT_J2014,              PECID, (TH_EN5 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   208,  223 }, /* PECHF       */
        { SLOT_J2015,              PECID, (TH_EN6 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   224,  239 }, /* PECHF       */
        { SLOT_J2016,              PECID, (TH_EN7 + TH_CLK17 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   240,  255 }, /* PECHF       */
        { SLOT_J2017,              PECID, (TH_EN0 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   256,  271 }, /* PECHF       */
        { SLOT_J2018,              PECID, (TH_EN1 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   272,  287 }, /* PECHF       */
        { SLOT_J2019,              PECID, (TH_EN2 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   288,  303 }, /* PECHF       */
        { SLOT_J2020,              PECID, (TH_EN3 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   304,  319 }, /* PECHF       */
        { SLOT_J2021,              PECID, (TH_EN4 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   320,  335 }, /* PECHF       */
        { SLOT_J2022,              PECID, (TH_EN5 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   336,  351 }, /* PECHF       */
        { SLOT_J2023,              PECID, (TH_EN6 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   352,  367 }, /* PECHF       */
        { SLOT_J2024,              PECID, (TH_EN7 + TH_CLK18 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   368,  383 }, /* PECHF       */
        { SLOT_J2025,              PECID, (TH_EN0 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   384,  399 }, /* PECHF       */
        { SLOT_J2026,              PECID, (TH_EN1 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   400,  415 }, /* PECHF       */
        { SLOT_J2027,              PECID, (TH_EN2 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   416,  431 }, /* PECHF       */
        { SLOT_J2028,              PECID, (TH_EN3 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   432,  447 }, /* PECHF       */
        { SLOT_J2029,              PECID, (TH_EN4 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   448,  463 }, /* PECHF       */
        { SLOT_J2030,              PECID, (TH_EN5 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   464,  479 }, /* PECHF       */
        { SLOT_J2031,              PECID, (TH_EN6 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   480,  495 }, /* PECHF       */
        { SLOT_J2032,              PECID, (TH_EN7 + TH_CLK19 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   496,  511 }, /* PECHF       */
        { SLOT_J2033,              PECID, (TH_EN0 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   512,  527 }, /* PECHF       */
        { SLOT_J2034,              PECID, (TH_EN1 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   528,  543 }, /* PECHF       */
        { SLOT_J2035,              PECID, (TH_EN2 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   544,  599 }, /* PECHF       */
        { SLOT_J2036,              PECID, (TH_EN3 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   560,  575 }, /* PECHF       */
        { SLOT_J2037,              PECID, (TH_EN4 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   576,  591 }, /* PECHF       */
        { SLOT_J2038,              PECID, (TH_EN5 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   592,  607 }, /* PECHF       */
        { SLOT_J2039,              PECID, (TH_EN6 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   608,  623 }, /* PECHF       */
        { SLOT_J2040,              PECID, (TH_EN7 + TH_CLK20 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   624,  639 }, /* PECHF       */
        { SLOT_J2041,              PECID, (TH_EN0 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   640,  655 }, /* PECHF       */
        { SLOT_J2042,              PECID, (TH_EN1 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   656,  671 }, /* PECHF       */
        { SLOT_J2043,              PECID, (TH_EN2 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   672,  687 }, /* PECHF       */
        { SLOT_J2044,              PECID, (TH_EN3 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   688,  703 }, /* PECHF       */
        { SLOT_J2045,              PECID, (TH_EN4 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   704,  719 }, /* PECHF       */
        { SLOT_J2046,              PECID, (TH_EN5 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   720,  735 }, /* PECHF       */
        { SLOT_J2047,              PECID, (TH_EN6 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   736,  751 }, /* PECHF       */
        { SLOT_J2048,              PECID, (TH_EN7 + TH_CLK21 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   752,  767 }, /* PECHF       */
        { SLOT_J2049,              PECID, (TH_EN0 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   768,  783 }, /* PECHF       */
        { SLOT_J2050,              PECID, (TH_EN1 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   784,  799 }, /* PECHF       */
        { SLOT_J2051,              PECID, (TH_EN2 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   800,  815 }, /* PECHF       */
        { SLOT_J2052,              PECID, (TH_EN3 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   816,  831 }, /* PECHF       */
        { SLOT_J2053,              PECID, (TH_EN4 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   832,  847 }, /* PECHF       */
        { SLOT_J2054,              PECID, (TH_EN5 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   848,  863 }, /* PECHF       */
        { SLOT_J2055,              PECID, (TH_EN6 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   864,  879 }, /* PECHF       */
        { SLOT_J2056,              PECID, (TH_EN7 + TH_CLK22 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   880,  895 }, /* PECHF       */
        { SLOT_J2057,              PECID, (TH_EN0 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   896,  911 }, /* PECHF       */
        { SLOT_J2058,              PECID, (TH_EN1 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   912,  927 }, /* PECHF       */
        { SLOT_J2059,              PECID, (TH_EN2 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   928,  943 }, /* PECHF       */
        { SLOT_J2060,              PECID, (TH_EN3 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   944,  959 }, /* PECHF       */
        { SLOT_J2061,              PECID, (TH_EN4 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   960,  975 }, /* PECHF       */
        { SLOT_J2062,              PECID, (TH_EN5 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   976,  991 }, /* PECHF       */
        { SLOT_J2063,              PECID, (TH_EN6 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   992,  1007 }, /* PECHF       */
        { SLOT_J2064,              PECID, (TH_EN7 + TH_CLK23 + TH_DATA0), Slot_Legal(hf_dig_head_pec_bds),  {            0},   1008, 1023 } /* PECHF       */      
        
    } ;


static SLOT_INFO hf_th_16_mod_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_16_mod_bp_bds), {        0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  13, 13 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  14, 14 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  15, 15 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  16, 16 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), {   SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p101_bds  ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p102_bds  ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p103_bds  ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p104_bds  ), {           0},   0,  0 }, 
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p105_bds  ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p106_bds  ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p107_bds  ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p108_bds  ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p109_bds  ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p111_bds  ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p112_bds  ), {   SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_J515,               NO_EN, (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J525,               NO_EN, (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J535,               NO_EN, (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J545,               NO_EN, (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J555,               NO_EN, (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J565,               NO_EN, (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J575,               NO_EN, (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J585,               NO_EN, (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 
        
        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 8 */
    } ;

/* begin VMS version of test head - instead of SMS */

static SLOT_INFO hf_th_vms_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_bp_bds    ), {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   1,  1 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   2,  2 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   3,  3 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_vms_bds   ), {      TM_DPC},   4,  4 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), {   SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p101_bds  ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p102_bds  ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p103_bds  ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p104_bds  ), {           0},   0,  0 }, 
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p105_bds  ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p106_bds  ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p107_bds  ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p108_bds  ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p109_bds  ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p111_bds  ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p112_bds  ), {   SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }  /* TH socket module 8 */
    } ;

static SLOT_INFO hf_th_vx4_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_16_mod_bp_bds),     {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_vx4_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  13, 13 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  14, 14 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  15, 15 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  16, 16 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), {   SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p101_bds  ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p102_bds  ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p103_bds  ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p104_bds  ), {           0},   0,  0 }, 
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p105_bds  ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p106_bds  ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p107_bds  ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p108_bds  ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p109_bds  ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p111_bds  ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_vx4_p112_bds  ), {   SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_J515,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  49, 52 }, 
        { SLOT_J525,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  33, 36 }, 
        { SLOT_J535,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  57, 60 }, 
        { SLOT_J545,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  41, 44 }, 
        { SLOT_J555,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  53, 56 }, 
        { SLOT_J565,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  37, 40 }, 
        { SLOT_J575,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  61, 64 }, 
        { SLOT_J585,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  45, 48 }, 


        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 8 */  
        
        
        { SLOT_J2000,              NO_EN, (TH_EN0 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vx4_dig_bp_bds), {            0},   0,  0 }, /* Dig Backplane   */ 
        { SLOT_J2001,              NO_EN, (TH_EN0 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2002,              NO_EN, (TH_EN1 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2003,              NO_EN, (TH_EN2 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2004,              NO_EN, (TH_EN3 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2005,              NO_EN, (TH_EN4 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2006,              NO_EN, (TH_EN5 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2007,              NO_EN, (TH_EN6 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2008,              NO_EN, (TH_EN7 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2009,              NO_EN, (TH_EN0 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2010,              NO_EN, (TH_EN1 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2011,              NO_EN, (TH_EN2 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2012,              NO_EN, (TH_EN3 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2013,              NO_EN, (TH_EN4 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2014,              NO_EN, (TH_EN5 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2015,              NO_EN, (TH_EN6 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2016,              NO_EN, (TH_EN7 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2017,              NO_EN, (TH_EN0 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2018,              NO_EN, (TH_EN1 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2019,              NO_EN, (TH_EN2 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2020,              NO_EN, (TH_EN3 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2021,              NO_EN, (TH_EN4 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2022,              NO_EN, (TH_EN5 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2023,              NO_EN, (TH_EN6 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2024,              NO_EN, (TH_EN7 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2025,              NO_EN, (TH_EN0 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2026,              NO_EN, (TH_EN1 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2027,              NO_EN, (TH_EN2 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2028,              NO_EN, (TH_EN3 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2029,              NO_EN, (TH_EN4 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2030,              NO_EN, (TH_EN5 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2031,              NO_EN, (TH_EN6 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2032,              NO_EN, (TH_EN7 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2033,              NO_EN, (TH_EN0 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2034,              NO_EN, (TH_EN1 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2035,              NO_EN, (TH_EN2 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2036,              NO_EN, (TH_EN3 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2037,              NO_EN, (TH_EN4 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2038,              NO_EN, (TH_EN5 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2039,              NO_EN, (TH_EN6 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2040,              NO_EN, (TH_EN7 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2041,              NO_EN, (TH_EN0 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2042,              NO_EN, (TH_EN1 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2043,              NO_EN, (TH_EN2 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2044,              NO_EN, (TH_EN3 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2045,              NO_EN, (TH_EN4 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2046,              NO_EN, (TH_EN5 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2047,              NO_EN, (TH_EN6 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2048,              NO_EN, (TH_EN7 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2049,              NO_EN, (TH_EN0 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2050,              NO_EN, (TH_EN1 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2051,              NO_EN, (TH_EN2 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2052,              NO_EN, (TH_EN3 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2053,              NO_EN, (TH_EN4 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2054,              NO_EN, (TH_EN5 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2055,              NO_EN, (TH_EN6 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2056,              NO_EN, (TH_EN7 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2057,              NO_EN, (TH_EN0 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2058,              NO_EN, (TH_EN1 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2059,              NO_EN, (TH_EN2 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2060,              NO_EN, (TH_EN3 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2061,              NO_EN, (TH_EN4 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2062,              NO_EN, (TH_EN5 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2063,              NO_EN, (TH_EN6 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2064,              NO_EN, (TH_EN7 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds),  {            0},   0,  0 }, /* PECVX       */      
        { SLOT_J2101,              NO_EN, (TH_EN1 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2102,              NO_EN, (TH_EN2 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2103,              NO_EN, (TH_EN3 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2104,              NO_EN, (TH_EN4 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2200,              NO_EN, (TH_EN0 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_ftbp_bds),   {            0},   0,  0 }, /* FTBP        */
        { SLOT_J2201,              NO_EN, (TH_EN1 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_facb_bds),   {            0},   0,  0 }, /* FACB        */
        { SLOT_J2202,              NO_EN, (TH_EN2 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_tmbd_bds),   {            0},   0,  0 }, /* TMBD        */
        { SLOT_J2203,              NO_EN, (TH_EN3 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_power_bds),  {            0},   0,  0 }  /* POWER_BD    */
    } ;

//note: it's important to keep the boards sorted by slot number
static SLOT_INFO hf_th_vx4_2_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_16_mod_bp_bds),     {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_vx4_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  13, 13 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  14, 14 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  15, 15 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  16, 16 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), {   SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p101_bds  ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p102_bds  ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p103_bds  ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p104_bds  ), {           0},   0,  0 }, 
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p105_bds  ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p106_bds  ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p107_bds  ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p108_bds  ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p109_bds  ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p111_bds  ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_vx4_p112_bds  ), {   SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_J515,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  49, 52 }, 
        { SLOT_J525,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  33, 36 }, 
        { SLOT_J535,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  57, 60 }, 
        { SLOT_J545,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  41, 44 }, 
        { SLOT_J555,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  53, 56 }, 
        { SLOT_J565,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  37, 40 }, 
        { SLOT_J575,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  61, 64 }, 
        { SLOT_J585,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  45, 48 }, 


        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 8 */  
        
        
        { SLOT_J2000,              NO_EN, (TH_EN0 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vx4_2_dig_bp_bds), {            0},   0,  0 }, /* Dig Backplane   */ 
        { SLOT_J2001,              NO_EN, (TH_EN0 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2002,              NO_EN, (TH_EN1 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2003,              NO_EN, (TH_EN2 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2004,              NO_EN, (TH_EN3 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2005,              NO_EN, (TH_EN4 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2006,              NO_EN, (TH_EN5 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2007,              NO_EN, (TH_EN6 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2008,              NO_EN, (TH_EN7 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2009,              NO_EN, (TH_EN0 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2010,              NO_EN, (TH_EN1 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2011,              NO_EN, (TH_EN2 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2012,              NO_EN, (TH_EN3 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2013,              NO_EN, (TH_EN4 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2014,              NO_EN, (TH_EN5 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2015,              NO_EN, (TH_EN6 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2016,              NO_EN, (TH_EN7 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2017,              NO_EN, (TH_EN0 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2018,              NO_EN, (TH_EN1 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2019,              NO_EN, (TH_EN2 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2020,              NO_EN, (TH_EN3 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2021,              NO_EN, (TH_EN4 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2022,              NO_EN, (TH_EN5 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2023,              NO_EN, (TH_EN6 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2024,              NO_EN, (TH_EN7 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2025,              NO_EN, (TH_EN0 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2026,              NO_EN, (TH_EN1 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2027,              NO_EN, (TH_EN2 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2028,              NO_EN, (TH_EN3 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2029,              NO_EN, (TH_EN4 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2030,              NO_EN, (TH_EN5 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2031,              NO_EN, (TH_EN6 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2032,              NO_EN, (TH_EN7 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2033,              NO_EN, (TH_EN0 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2034,              NO_EN, (TH_EN1 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2035,              NO_EN, (TH_EN2 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2036,              NO_EN, (TH_EN3 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2037,              NO_EN, (TH_EN4 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2038,              NO_EN, (TH_EN5 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2039,              NO_EN, (TH_EN6 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2040,              NO_EN, (TH_EN7 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2041,              NO_EN, (TH_EN0 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2042,              NO_EN, (TH_EN1 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2043,              NO_EN, (TH_EN2 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2044,              NO_EN, (TH_EN3 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2045,              NO_EN, (TH_EN4 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2046,              NO_EN, (TH_EN5 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2047,              NO_EN, (TH_EN6 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2048,              NO_EN, (TH_EN7 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2049,              NO_EN, (TH_EN0 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2050,              NO_EN, (TH_EN1 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2051,              NO_EN, (TH_EN2 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2052,              NO_EN, (TH_EN3 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2053,              NO_EN, (TH_EN4 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2054,              NO_EN, (TH_EN5 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2055,              NO_EN, (TH_EN6 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2056,              NO_EN, (TH_EN7 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2057,              NO_EN, (TH_EN0 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2058,              NO_EN, (TH_EN1 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2059,              NO_EN, (TH_EN2 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2060,              NO_EN, (TH_EN3 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2061,              NO_EN, (TH_EN4 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2062,              NO_EN, (TH_EN5 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2063,              NO_EN, (TH_EN6 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2064,              NO_EN, (TH_EN7 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_pecvx_bds_04),  {            0},   0,  0 }, /* PECVX       */      
        { SLOT_J2101,              NO_EN, (TH_EN1 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2102,              NO_EN, (TH_EN2 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2103,              NO_EN, (TH_EN3 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2104,              NO_EN, (TH_EN4 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2200,              NO_EN, (TH_EN0 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_ftbp_bds),   {            0},   0,  0 }, /* FTBP        */
        { SLOT_J2201,              NO_EN, (TH_EN1 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_facb_bds),   {            0},   0,  0 }, /* FACB        */
        { SLOT_J2202,              NO_EN, (TH_EN2 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_tmbd_bds),   {            0},   0,  0 }, /* TMBD        */
        { SLOT_J2203,              NO_EN, (TH_EN3 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_power_bds),  {            0},   0,  0 }  /* POWER_BD    */
    } ;

//note: it's important to keep the boards sorted by slot number, otherwise pwrup won't work
static SLOT_INFO hf_th_vx5_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_16_mod_bp_bds),     {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_vx4_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  13, 13 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  14, 14 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  15, 15 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  16, 16 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), {   SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p101_bds  ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p102_bds  ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p103_bds  ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p104_bds  ), {           0},   0,  0 }, 
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p105_bds  ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p106_bds  ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p107_bds  ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p108_bds  ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p109_bds  ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p111_bds  ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_vx4_p112_bds  ), {   SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_J515,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  49, 52 }, 
        { SLOT_J525,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  33, 36 }, 
        { SLOT_J535,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  57, 60 }, 
        { SLOT_J545,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  41, 44 }, 
        { SLOT_J555,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  53, 56 }, 
        { SLOT_J565,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  37, 40 }, 
        { SLOT_J575,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  61, 64 }, 
        { SLOT_J585,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  45, 48 }, 


        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 8 */  
        
        
        { SLOT_J2000,              NO_EN, (TH_EN0 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vx5_dig_bp_bds), {            0},   0,  0 }, /* Dig Backplane   */ 
        { SLOT_J2001,              NO_EN, (TH_EN0 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2002,              NO_EN, (TH_EN1 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2003,              NO_EN, (TH_EN2 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2004,              NO_EN, (TH_EN3 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2005,              NO_EN, (TH_EN4 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2006,              NO_EN, (TH_EN5 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2007,              NO_EN, (TH_EN6 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2008,              NO_EN, (TH_EN7 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2009,              NO_EN, (TH_EN0 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2010,              NO_EN, (TH_EN1 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2011,              NO_EN, (TH_EN2 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2012,              NO_EN, (TH_EN3 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2013,              NO_EN, (TH_EN4 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2014,              NO_EN, (TH_EN5 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2015,              NO_EN, (TH_EN6 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2016,              NO_EN, (TH_EN7 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2017,              NO_EN, (TH_EN0 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2018,              NO_EN, (TH_EN1 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2019,              NO_EN, (TH_EN2 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2020,              NO_EN, (TH_EN3 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2021,              NO_EN, (TH_EN4 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2022,              NO_EN, (TH_EN5 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2023,              NO_EN, (TH_EN6 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2024,              NO_EN, (TH_EN7 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2025,              NO_EN, (TH_EN0 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2026,              NO_EN, (TH_EN1 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2027,              NO_EN, (TH_EN2 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2028,              NO_EN, (TH_EN3 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2029,              NO_EN, (TH_EN4 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2030,              NO_EN, (TH_EN5 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2031,              NO_EN, (TH_EN6 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2032,              NO_EN, (TH_EN7 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2033,              NO_EN, (TH_EN0 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2034,              NO_EN, (TH_EN1 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2035,              NO_EN, (TH_EN2 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2036,              NO_EN, (TH_EN3 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2037,              NO_EN, (TH_EN4 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2038,              NO_EN, (TH_EN5 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2039,              NO_EN, (TH_EN6 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2040,              NO_EN, (TH_EN7 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2041,              NO_EN, (TH_EN0 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2042,              NO_EN, (TH_EN1 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2043,              NO_EN, (TH_EN2 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2044,              NO_EN, (TH_EN3 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2045,              NO_EN, (TH_EN4 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2046,              NO_EN, (TH_EN5 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2047,              NO_EN, (TH_EN6 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2048,              NO_EN, (TH_EN7 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2049,              NO_EN, (TH_EN0 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2050,              NO_EN, (TH_EN1 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2051,              NO_EN, (TH_EN2 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2052,              NO_EN, (TH_EN3 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2053,              NO_EN, (TH_EN4 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2054,              NO_EN, (TH_EN5 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2055,              NO_EN, (TH_EN6 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2056,              NO_EN, (TH_EN7 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2057,              NO_EN, (TH_EN0 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2058,              NO_EN, (TH_EN1 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2059,              NO_EN, (TH_EN2 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2060,              NO_EN, (TH_EN3 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2061,              NO_EN, (TH_EN4 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2062,              NO_EN, (TH_EN5 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2063,              NO_EN, (TH_EN6 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {            0},   0,  0 }, /* PECVX       */
        { SLOT_J2064,              NO_EN, (TH_EN7 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_bds),   {	    0},   0,  0 }, /* PECVX       */      
        { SLOT_J2101,              NO_EN, (TH_EN1 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2102,              NO_EN, (TH_EN2 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2103,              NO_EN, (TH_EN3 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2104,              NO_EN, (TH_EN4 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2200,              NO_EN, (TH_EN0 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_ftbp_bds),   {            0},   0,  0 }, /* FTBP        */
        { SLOT_J2201,              NO_EN, (TH_EN1 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_facb_bds),   {            0},   0,  0 }, /* FACB        */
        { SLOT_J2202,              NO_EN, (TH_EN2 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_tmbd_bds),   {            0},   0,  0 }, /* TMBD        */
        { SLOT_J2203,              NO_EN, (TH_EN3 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_power_bds),  {            0},   0,  0 }  /* POWER_BD    */
    } ;
	

//note: it's important to keep the boards sorted by slot number, otherwise pwrup won't work
static SLOT_INFO hf_th_vx6_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_16_mod_bp_bds),     {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_thbdhf_bds), {           0},   0,  0 },  
        { SLOT_JA02,(THC_CLK1 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   3,  3 },
        { SLOT_JA03,(THC_CLK1 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   4,  4 },
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK4 + TH_DATA0), Slot_Legal(fusion_th_hf_tmu_bds   ), {      TM_TMU},   0,  0 },
        { SLOT_JA05,(THC_CLK1 + THC_EN6), (TH_EN0 + TH_CLK4 + TH_DATA1), Slot_Legal(s_spare_bds            ), {           0},   0,  0 },
        { SLOT_JA06,(THC_CLK3 + THC_EN0), (TH_EN1 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   1,  1 },
        { SLOT_JA07,(THC_CLK3 + THC_EN1), (TH_EN2 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   2,  2 },
        { SLOT_JA08,(THC_CLK3 + THC_EN2), (TH_EN3 + TH_CLK4 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   3,  3 },
        { SLOT_JA09,(THC_CLK3 + THC_EN3), (TH_EN0 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   4,  4 },
        { SLOT_JA10,(THC_CLK3 + THC_EN4), (TH_EN1 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   9,  9 },
        { SLOT_JA11,(THC_CLK3 + THC_EN5), (TH_EN2 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  10, 10 },
        { SLOT_JA12,(THC_CLK3 + THC_EN6), (TH_EN3 + TH_CLK4 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  11, 11 },
        { SLOT_JA13,(THC_CLK3 + THC_EN7), (TH_EN0 + TH_CLK4 + TH_DATA3), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  12, 12 },
        { SLOT_JA14,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   1,  8 },
        { SLOT_JA15,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},   9, 16 },
        { SLOT_JA16,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  17, 24 },
        { SLOT_JA17,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA0), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  25, 32 },
        { SLOT_JA18,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  33, 40 },
        { SLOT_JA19,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  41, 48 },
        { SLOT_JA20,               NO_EN, (TH_EN2 + TH_CLK6 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  49, 56 },
        { SLOT_JA21,               NO_EN, (TH_EN3 + TH_CLK1 + TH_DATA1), Slot_Legal(fusion_th_hf_ap_bds    ), {    TM_ANPIN},  57, 64 },
        { SLOT_JA22,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_ms_buf_bds), {       TM_MS},   0,  0 },
        { SLOT_JA23,(THC_CLK0 + THC_EN1), (TH_EN0 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_vx4_thbif_bds ), {           0},   0,  0 },
        { SLOT_JA24,(THC_CLK2 + THC_EN0), (TH_EN1 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   5,  5 },
        { SLOT_JA25,(THC_CLK2 + THC_EN1), (TH_EN2 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   6,  6 },
        { SLOT_JA26,(THC_CLK2 + THC_EN2), (TH_EN3 + TH_CLK5 + TH_DATA0), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   7,  7 },
        { SLOT_JA27,(THC_CLK2 + THC_EN3), (TH_EN0 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},   8,  8 },
        { SLOT_JA28,(THC_CLK2 + THC_EN4), (TH_EN1 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  13, 13 },
        { SLOT_JA29,(THC_CLK2 + THC_EN5), (TH_EN2 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  14, 14 },
        { SLOT_JA30,(THC_CLK2 + THC_EN6), (TH_EN3 + TH_CLK5 + TH_DATA1), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  15, 15 },
        { SLOT_JA31,(THC_CLK2 + THC_EN7), (TH_EN0 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_sms_bds   ), {      TM_SMS},  16, 16 },
        { SLOT_JA32,(THC_CLK1 + THC_EN2), (TH_EN1 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_aws_bds   ), {      TM_AWS},   1,  1 },
        { SLOT_JA33,(THC_CLK1 + THC_EN3), (TH_EN2 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   1,  1 },
        { SLOT_JA34,(THC_CLK1 + THC_EN4), (TH_EN3 + TH_CLK5 + TH_DATA2), Slot_Legal(fusion_th_hf_rf_bds    ), {      TM_WBS},   2,  2 },
        { SLOT_JA35,(THC_CLK1 + THC_EN5), (TH_EN0 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_rf_bds    ), {           0},   0,  0 },
        { SLOT_JA99,               NO_EN, (TH_EN1 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_digital_bp), {           0},   0,  0 },

        { SLOT_P100,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_pwr_bp_bds), {   SLOT_P100}, SLOT_P100, SLOT_P112 }, 
        { SLOT_P101,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p101_bds  ), {           0},   0,  0 }, 
        { SLOT_P102,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p102_bds  ), {           0},   0,  0 }, 
        { SLOT_P103,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p103_bds  ), {           0},   0,  0 }, 
        { SLOT_P104,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA0), Slot_Legal(fusion_th_hf_p104_bds  ), {           0},   0,  0 }, 
        { SLOT_P105,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p105_bds  ), {           0},   0,  0 }, 
        { SLOT_P106,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p106_bds  ), {           0},   0,  0 }, 
        { SLOT_P107,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p107_bds  ), {           0},   0,  0 }, 
        { SLOT_P108,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA1), Slot_Legal(fusion_th_hf_p108_bds  ), {           0},   0,  0 }, 
        { SLOT_P109,               NO_EN, (TH_EN0 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p109_bds  ), {           0},   0,  0 }, 
        { SLOT_P110,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p110_bds  ), {           0},   0,  0 }, 
        { SLOT_P111,               NO_EN, (TH_EN1 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_p111_bds  ), {           0},   0,  0 },
        { SLOT_P112,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA2), Slot_Legal(fusion_th_hf_vx4_p112_bds  ), {   SLOT_P112}, SLOT_P101, SLOT_P112  },
        { SLOT_P314,               NO_EN, (TH_EN2 + TH_CLK7 + TH_DATA3), Slot_Legal(th_hf_pwr_adapt_bds    ), {           0},   0,  0 },

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  13, 16 }, 

        { SLOT_J515,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  49, 52 }, 
        { SLOT_J525,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  33, 36 }, 
        { SLOT_J535,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  57, 60 }, 
        { SLOT_J545,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK2 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  41, 44 }, 
        { SLOT_J555,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  53, 56 }, 
        { SLOT_J565,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  37, 40 }, 
        { SLOT_J575,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  61, 64 }, 
        { SLOT_J585,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK3 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ), {           0},  45, 48 }, 


        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        { SLOT_SM1, (THC_CLK0 + THC_EN6), (TH_EN1 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 1 */
        { SLOT_SM2, (THC_CLK5 + THC_EN4), (TH_EN0 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 2 */
        { SLOT_SM3, (THC_CLK5 + THC_EN6), (TH_EN0 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 3 */
        { SLOT_SM4, (THC_CLK6 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 4 */
        { SLOT_SM5, (THC_CLK6 + THC_EN5), (TH_EN0 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 5 */
        { SLOT_SM6,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 6 */
        { SLOT_SM7,                NO_EN, (TH_EN2 + TH_CLK0 + TH_DATA1), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 7 */
        { SLOT_SM8,                NO_EN, (TH_EN2 + TH_CLK1 + TH_DATA0), Slot_Legal_ALL                    , {         0},         0,         0 }, /* TH socket module 8 */  
        
        
        { SLOT_J2000,              NO_EN, (TH_EN0 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vx6_dig_bp_bds), {        0},   0,  0 }, /* Dig Backplane   */ 
        { SLOT_J2001,              NO_EN, (TH_EN0 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2002,              NO_EN, (TH_EN1 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2003,              NO_EN, (TH_EN2 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2004,              NO_EN, (TH_EN3 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2005,              NO_EN, (TH_EN4 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2006,              NO_EN, (TH_EN5 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2007,              NO_EN, (TH_EN6 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2008,              NO_EN, (TH_EN7 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2009,              NO_EN, (TH_EN0 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2010,              NO_EN, (TH_EN1 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2011,              NO_EN, (TH_EN2 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2012,              NO_EN, (TH_EN3 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2013,              NO_EN, (TH_EN4 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2014,              NO_EN, (TH_EN5 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2015,              NO_EN, (TH_EN6 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2016,              NO_EN, (TH_EN7 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2017,              NO_EN, (TH_EN0 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2018,              NO_EN, (TH_EN1 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2019,              NO_EN, (TH_EN2 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2020,              NO_EN, (TH_EN3 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2021,              NO_EN, (TH_EN4 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2022,              NO_EN, (TH_EN5 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2023,              NO_EN, (TH_EN6 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2024,              NO_EN, (TH_EN7 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2025,              NO_EN, (TH_EN0 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2026,              NO_EN, (TH_EN1 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2027,              NO_EN, (TH_EN2 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2028,              NO_EN, (TH_EN3 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2029,              NO_EN, (TH_EN4 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2030,              NO_EN, (TH_EN5 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2031,              NO_EN, (TH_EN6 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2032,              NO_EN, (TH_EN7 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2033,              NO_EN, (TH_EN0 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2034,              NO_EN, (TH_EN1 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2035,              NO_EN, (TH_EN2 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2036,              NO_EN, (TH_EN3 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2037,              NO_EN, (TH_EN4 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2038,              NO_EN, (TH_EN5 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2039,              NO_EN, (TH_EN6 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2040,              NO_EN, (TH_EN7 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2041,              NO_EN, (TH_EN0 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2042,              NO_EN, (TH_EN1 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2043,              NO_EN, (TH_EN2 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2044,              NO_EN, (TH_EN3 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2045,              NO_EN, (TH_EN4 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2046,              NO_EN, (TH_EN5 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2047,              NO_EN, (TH_EN6 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2048,              NO_EN, (TH_EN7 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2049,              NO_EN, (TH_EN0 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2050,              NO_EN, (TH_EN1 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2051,              NO_EN, (TH_EN2 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2052,              NO_EN, (TH_EN3 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2053,              NO_EN, (TH_EN4 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2054,              NO_EN, (TH_EN5 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2055,              NO_EN, (TH_EN6 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2056,              NO_EN, (TH_EN7 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2057,              NO_EN, (TH_EN0 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2058,              NO_EN, (TH_EN1 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2059,              NO_EN, (TH_EN2 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2060,              NO_EN, (TH_EN3 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2061,              NO_EN, (TH_EN4 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2062,              NO_EN, (TH_EN5 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2063,              NO_EN, (TH_EN6 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {            0},   0,  0 }, /* CPEC       */
        { SLOT_J2064,              NO_EN, (TH_EN7 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_cpec_bds),   {	        0},   0,  0 }, /* CPEC       */      
        { SLOT_J2101,              NO_EN, (TH_EN1 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2102,              NO_EN, (TH_EN2 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2103,              NO_EN, (TH_EN3 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2104,              NO_EN, (TH_EN4 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_bds),  {            0},   0,  0 }, /* VXBUF       */
        { SLOT_J2200,              NO_EN, (TH_EN0 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_vx6_ftbp_bds),   {            0},   0,  0 }, /* FTBP        */
        { SLOT_J2201,              NO_EN, (TH_EN1 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_faxb_bds),   {            0},   0,  0 }, /* FAXB        */
        { SLOT_J2202,              NO_EN, (TH_EN2 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_tmxb_bds),   {            0},   0,  0 }, /* TMXB        */
        { SLOT_J2203,              NO_EN, (TH_EN3 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_vx6_power_bds),  {            0},   0,  0 }  /* POWER_BD    */
    } ;

//note: it's important to keep the boards sorted by slot number, otherwise pwrup won't work
static SLOT_INFO hf_th_vx5_epc_config[] =
    {
/*             slot,               tm_en,                        eeprom, legal_ct, legal_list_pointer                                                    */
        { SLOT_BP,                 NO_EN,                  TH_BACKPLANE, Slot_Legal(fusion_th_hf_vx5_epcbif_bds    ),     {           0},   0,  0 }, /* Backplane   */        
        { SLOT_JA01,               NO_EN, (TH_EN0 + TH_CLK6 + TH_DATA2), Slot_Legal(fusion_th_hf_vx5_epcbif_bds    ),     {           0},   0,  0 }, /* EPCBIF      */ 
        { SLOT_JA02,               NO_EN, (TH_EN3 + TH_CLK5 + TH_DATA3), Slot_Legal(fusion_th_hf_vx5_epcbif_bds    ),     {           0},   0,  0 }, /* EPCBIF      */
        { SLOT_JA03,               NO_EN, (TH_EN4 + TH_CLK6 + TH_DATA3), Slot_Legal(fusion_th_hf_vx5_epcbif_bds    ),     {           0},   0,  0 }, /* EPCBIF      */
        { SLOT_JA04,               NO_EN, (TH_EN3 + TH_CLK7 + TH_DATA3), Slot_Legal(fusion_th_hf_vx5_epcbif_bds    ),     {           0},   0,  0 }, /* EPCBIF      */

        { SLOT_J415,(THC_CLK4 + THC_EN0), (TH_EN0 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},  17, 20 }, 
        { SLOT_J425,(THC_CLK4 + THC_EN1), (TH_EN1 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},   1,  4 }, 
        { SLOT_J435,(THC_CLK4 + THC_EN2), (TH_EN2 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},  25, 28 }, 
        { SLOT_J445,(THC_CLK4 + THC_EN3), (TH_EN3 + TH_CLK0 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},   9, 12 }, 
        { SLOT_J455,(THC_CLK4 + THC_EN4), (TH_EN0 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},  21, 24 }, 
        { SLOT_J465,(THC_CLK4 + THC_EN5), (TH_EN1 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},   5,  8 }, 
        { SLOT_J475,(THC_CLK4 + THC_EN6), (TH_EN2 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},  29, 32 }, 
        { SLOT_J485,(THC_CLK4 + THC_EN7), (TH_EN3 + TH_CLK1 + TH_DATA2), Slot_Legal(fusion_th_hf_modules   ),             {           0},  13, 16 }, 


        { SLOT_SB,  (THC_CLK0 + THC_EN5), (TH_EN0 + TH_CLK0 + TH_DATA0), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH swap block    */
        { SLOT_SA,  (THC_CLK0 + THC_EN4), (TH_EN1 + TH_CLK1 + TH_DATA1), Slot_Legal_ALL                      , {         0},     0,  0 }, /* TH socket adpter */
        
        { SLOT_J2001,              NO_EN, (TH_EN0 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2002,              NO_EN, (TH_EN1 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2003,              NO_EN, (TH_EN2 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2004,              NO_EN, (TH_EN3 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2005,              NO_EN, (TH_EN4 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2006,              NO_EN, (TH_EN5 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2007,              NO_EN, (TH_EN6 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2008,              NO_EN, (TH_EN7 + TH_CLK16 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2009,              NO_EN, (TH_EN0 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2010,              NO_EN, (TH_EN1 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2011,              NO_EN, (TH_EN2 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2012,              NO_EN, (TH_EN3 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2013,              NO_EN, (TH_EN4 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2014,              NO_EN, (TH_EN5 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2015,              NO_EN, (TH_EN6 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2016,              NO_EN, (TH_EN7 + TH_CLK17 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2017,              NO_EN, (TH_EN0 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2018,              NO_EN, (TH_EN1 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2019,              NO_EN, (TH_EN2 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2020,              NO_EN, (TH_EN3 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2021,              NO_EN, (TH_EN4 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2022,              NO_EN, (TH_EN5 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2023,              NO_EN, (TH_EN6 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2024,              NO_EN, (TH_EN7 + TH_CLK18 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2025,              NO_EN, (TH_EN0 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2026,              NO_EN, (TH_EN1 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2027,              NO_EN, (TH_EN2 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2028,              NO_EN, (TH_EN3 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2029,              NO_EN, (TH_EN4 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2030,              NO_EN, (TH_EN5 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2031,              NO_EN, (TH_EN6 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2032,              NO_EN, (TH_EN7 + TH_CLK19 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2033,              NO_EN, (TH_EN0 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2034,              NO_EN, (TH_EN1 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2035,              NO_EN, (TH_EN2 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2036,              NO_EN, (TH_EN3 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2037,              NO_EN, (TH_EN4 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2038,              NO_EN, (TH_EN5 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2039,              NO_EN, (TH_EN6 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2040,              NO_EN, (TH_EN7 + TH_CLK20 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2041,              NO_EN, (TH_EN0 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2042,              NO_EN, (TH_EN1 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2043,              NO_EN, (TH_EN2 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2044,              NO_EN, (TH_EN3 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2045,              NO_EN, (TH_EN4 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2046,              NO_EN, (TH_EN5 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2047,              NO_EN, (TH_EN6 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2048,              NO_EN, (TH_EN7 + TH_CLK21 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2049,              NO_EN, (TH_EN0 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2050,              NO_EN, (TH_EN1 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2051,              NO_EN, (TH_EN2 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2052,              NO_EN, (TH_EN3 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2053,              NO_EN, (TH_EN4 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2054,              NO_EN, (TH_EN5 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2055,              NO_EN, (TH_EN6 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2056,              NO_EN, (TH_EN7 + TH_CLK22 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2057,              NO_EN, (TH_EN0 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2058,              NO_EN, (TH_EN1 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2059,              NO_EN, (TH_EN2 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2060,              NO_EN, (TH_EN3 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2061,              NO_EN, (TH_EN4 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2062,              NO_EN, (TH_EN5 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2063,              NO_EN, (TH_EN6 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {            0},   0,  0 }, /* JPEC       */
        { SLOT_J2064,              NO_EN, (TH_EN7 + TH_CLK23 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
       
        { SLOT_J2065,              NO_EN, (TH_EN0 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */              
        { SLOT_J2066,              NO_EN, (TH_EN1 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2067,              NO_EN, (TH_EN2 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2068,              NO_EN, (TH_EN3 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2069,              NO_EN, (TH_EN4 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2070,              NO_EN, (TH_EN5 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2071,              NO_EN, (TH_EN6 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2072,              NO_EN, (TH_EN7 + TH_CLK24 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2073,              NO_EN, (TH_EN0 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2074,              NO_EN, (TH_EN1 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2075,              NO_EN, (TH_EN2 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2076,              NO_EN, (TH_EN3 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2077,              NO_EN, (TH_EN4 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2078,              NO_EN, (TH_EN5 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2079,              NO_EN, (TH_EN6 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2080,              NO_EN, (TH_EN7 + TH_CLK25 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2081,              NO_EN, (TH_EN0 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2082,              NO_EN, (TH_EN1 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2083,              NO_EN, (TH_EN2 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2084,              NO_EN, (TH_EN3 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2085,              NO_EN, (TH_EN4 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2086,              NO_EN, (TH_EN5 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2087,              NO_EN, (TH_EN6 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2088,              NO_EN, (TH_EN7 + TH_CLK26 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2089,              NO_EN, (TH_EN0 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2090,              NO_EN, (TH_EN1 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2091,              NO_EN, (TH_EN2 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2092,              NO_EN, (TH_EN3 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2093,              NO_EN, (TH_EN4 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2094,              NO_EN, (TH_EN5 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2095,              NO_EN, (TH_EN6 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        { SLOT_J2096,              NO_EN, (TH_EN7 + TH_CLK27 + TH_DATA0), Slot_Legal(fusion_th_hf_jpec_epc_bds),   {	        0},   0,  0 }, /* JPEC       */      
        
        { SLOT_J2097,              NO_EN, (TH_EN0 + TH_CLK28 + TH_DATA0), Slot_Legal(fusion_th_hf_dpb_1_bds),      {	        0},   0,  0 }, /* DPB_1       */      
        { SLOT_J2098,              NO_EN, (TH_EN1 + TH_CLK28 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_epc_bds),  {	        0},   0,  0 }, /* VXBUF_EPC    */      
        { SLOT_J2099,              NO_EN, (TH_EN2 + TH_CLK28 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_epc_bds),  {	        0},   0,  0 }, /* VXBUF_EPC    */      
        { SLOT_J2100,              NO_EN, (TH_EN3 + TH_CLK28 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_epc_bds),  {	        0},   0,  0 }, /* VXBUF_EPC    */           
        { SLOT_J2101,              NO_EN, (TH_EN4 + TH_CLK28 + TH_DATA0), Slot_Legal(fusion_th_hf_vxbuf_epc_bds),  {            0},   0,  0 }, /* VXBUF_EPC    */
        
        { SLOT_J2105,              NO_EN, (TH_EN0 + TH_CLK29 + TH_DATA0), Slot_Legal(fusion_th_hf_dpb_2_bds),      {            0},   0,  0 }, /* DPB_2        */       
        { SLOT_J2106,              NO_EN, (TH_EN1 + TH_CLK29 + TH_DATA0), Slot_Legal(fusion_th_hf_ftbp_bds),       {            0},   0,  0 }, /* FTBP         */
        { SLOT_J2107,              NO_EN, (TH_EN2 + TH_CLK29 + TH_DATA0), Slot_Legal(fusion_th_hf_facb_epc_bds),   {            0},   0,  0 }, /* FACB_EPC     */
        { SLOT_J2108,              NO_EN, (TH_EN3 + TH_CLK29 + TH_DATA0), Slot_Legal(fusion_th_hf_tmbd_epc_bds),   {            0},   0,  0 }, /* TMBD_EPC     */
        { SLOT_J2109,              NO_EN, (TH_EN4 + TH_CLK29 + TH_DATA0), Slot_Legal(fusion_th_hf_power_bds),      {            0},   0,  0 }, /* POWER_BD     */
        
    } ;
	

 /* End HF Heads */

/* begin SMS crate config */
static WORD  s_sms_bp_bds []            = { TYPE_SMS_CRATE,   0 };
static WORD  s_sms_clk_dist_bds []      = { TYPE_SMS_CLK_DIST,  0 };
static WORD  s_sms_analog_bds []        = { TYPE_SMS_ANALOG_HR,    0,
                                             TYPE_SMS_ANALOG_HR_SO, 0,
                                             TYPE_SMS_ANALOG_HR_MO, 0,
                                             TYPE_SMS_ANALOG_HS,    0,
                                             TYPE_SMS_ANALOG_HS_SO, 0,
                                             TYPE_SMS_ANALOG_HS_MO, 0,
                                             TYPE_SMS_ANALOG_IF,    0,
                                             TYPE_SMS_ANALOG_IF_SO, 0,
                                             TYPE_SMS_ANALOG_IF_MO, 0 };
static WORD  s_sms_digital_bds []       = { TYPE_SMS_DIGITAL,   0,
                                             TYPE_SMS_DIGITAL_PPMC750, 0 };

static SLOT_INFO sms_config[] =
    {
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(s_sms_bp_bds        ), {0        }, 0,         0         },  /* SMS backplane */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_dig_cr_control_bds), {0        }, 0,         0         },  /* Crate Controller */
        { SLOT_P2,       1, (EN0 + CLK1), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P2,   SLOT_P3   },  /* Digital board 1 */
        { SLOT_P3,   NO_EN, (EN1 + CLK1), Slot_Legal(s_sms_analog_bds    ), {SLOT_P2  }, 0,         0         },  /* Analog board  1 */
        { SLOT_P4,       2, (EN0 + CLK2), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P4,   SLOT_P5   },  /* Digital board 2 */
        { SLOT_P5,   NO_EN, (EN1 + CLK2), Slot_Legal(s_sms_analog_bds    ), {SLOT_P4  }, 0,         0         },  /* Analog board  2 */
        { SLOT_P6,       3, (EN0 + CLK3), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P6,   SLOT_P7   },  /* Digital board 3 */
        { SLOT_P7,   NO_EN, (EN1 + CLK3), Slot_Legal(s_sms_analog_bds    ), {SLOT_P6  }, 0,         0         },  /* Analog board  3 */
        { SLOT_P8,       4, (EN0 + CLK4), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P8,   SLOT_P9   },  /* Digital board 4 */
        { SLOT_P9,   NO_EN, (EN1 + CLK4), Slot_Legal(s_sms_analog_bds    ), {SLOT_P8  }, 0,         0         },  /* Analog board  4 */
        { SLOT_P10,      5, (EN0 + CLK5), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P10,  SLOT_P11  },  /* Digital board 5 */
        { SLOT_P11,  NO_EN, (EN1 + CLK5), Slot_Legal(s_sms_analog_bds    ), {SLOT_P10 }, 0,         0         },  /* Analog board  5 */
        { SLOT_P12,      6, (EN0 + CLK6), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P12,  SLOT_P13  },  /* Digital board 6 */
        { SLOT_P13,  NO_EN, (EN1 + CLK6), Slot_Legal(s_sms_analog_bds    ), {SLOT_P12 }, 0,         0         },  /* Analog board  6 */
        { SLOT_P14,      7, (EN0 + CLK7), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P14,  SLOT_P15  },  /* Digital board 7 */
        { SLOT_P15,  NO_EN, (EN1 + CLK7), Slot_Legal(s_sms_analog_bds    ), {SLOT_P14 }, 0,         0         },  /* Analog board  7 */
        { SLOT_P16,      8, (EN2 + CLK7), Slot_Legal(s_sms_digital_bds   ), {TM_SMS   }, SLOT_P16,  SLOT_P17  },  /* Digital board 8 */
        { SLOT_P17,  NO_EN, (EN3 + CLK7), Slot_Legal(s_sms_analog_bds    ), {SLOT_P16 }, 0,         0         },  /* Analog board  8 */
        { SLOT_P18,      9, (EN1 + CLK0), Slot_Legal(s_sms_clk_dist_bds  ), {SLOT_P18 }, 0,         0         },  /* sms clk dist board */
        { SLOT_P101, NO_EN, (EN2 + CLK0), Slot_Legal(s_psh_control_bds   ), {SLOT_P101}, SLOT_P101, SLOT_P111 },  /* PSH Control        */
        { SLOT_P102, NO_EN, (EN3 + CLK0), Slot_Legal(s_psh_24v_17v_0v_bds), {        0}, 0,         0         },
        { SLOT_P103, NO_EN, (EN2 + CLK1), Slot_Legal(s_psh_2x_2v_bds     ), {        0}, 0,         0         },
        { SLOT_P104, NO_EN, (EN3 + CLK1), Slot_Legal(s_psh_2x_5_3_bds    ), {        0}, 0,         0         },
        { SLOT_P105, NO_EN, (EN2 + CLK2), Slot_Legal(s_psh_3x_5v_bds     ), {        0}, 0,         0         },
        { SLOT_P106, NO_EN, (EN3 + CLK2), Slot_Legal(s_psh_3x_5v_bds     ), {        0}, 0,         0         },
        { SLOT_P107, NO_EN, (EN2 + CLK3), Slot_Legal(s_psh_15v_15v_bds   ), {        0}, 0,         0         },
        { SLOT_P108, NO_EN, (EN3 + CLK3), Slot_Legal(s_psh_2x_5_3_bds    ), {        0}, 0,         0         },
        { SLOT_P109, NO_EN, (EN2 + CLK4), Slot_Legal(s_psh_3x_5v_bds     ), {        0}, 0,         0         },
        { SLOT_P110, NO_EN, (EN3 + CLK4), Slot_Legal(s_psh_3x_5v_bds     ), {        0}, 0,         0         }
    };


/*------------------------------------------------------------------------------------
 *      SLOTS for the GPIB CRATE
 *------------------------------------------------------------------------------------
 */
   static WORD  s_gpib_bp_bds []              = { TYPE_GPIB_OP_CRATE       ,   0 };
   
// static WORD  s_gpib_hp3458a_bds []         = { TYPE_GPIB_HP3458A        ,   0 };
// static WORD  s_gpib_hp3457a_bds []         = { TYPE_GPIB_HP3457A        ,   0 };
// static WORD  s_gpib_re122_bds []           = { TYPE_GPIB_RE122          ,   0 };
// static WORD  s_gpib_rf_gen_smhu_bds []     = { TYPE_GPIB_RF_GEN_SMHU    ,   0 };
// static WORD  s_gpib_quad_power_sup_bds []  = { TYPE_GPIB_QUAD_POWER_SUP ,   0 };
// static WORD  s_gpib_urv_bds []             = { TYPE_GPIB_URV_5          ,   0 };
// static WORD  s_gpib_rf_gen_sme03_bds []    = { TYPE_GPIB_RF_GEN_SME03   ,   0 };
// static WORD  s_gpib_loc_osc_anritsu_bds [] = { TYPE_GPIB_LOC_OSC_ANRITSU,   0 };
// static WORD  s_gpib_aws_800_bds []         = { TYPE_GPIB_AWS_800        ,   0 };
// static WORD  s_gpib_aws_1000_bds []        = { TYPE_GPIB_AWS_1000       ,   0 };
// static WORD  s_gpib_keithley_237_bds []    = { TYPE_GPIB_KEITHLEY_237   ,   0 };
// static WORD  s_gpib_rf_gen_smiq []         = { TYPE_GPIB_RF_GEN_SMIQ    ,   0 };

static SLOT_INFO gpib_config[] =
    {
        { SLOT_BP,    NO_EN, 0, Slot_Legal(s_gpib_bp_bds       ), {0        }, 0,         0         },  /* gpib backplane */
        { SLOT_P1,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P2,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P3,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P4,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P5,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P6,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P7,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P8,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P9,    NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P10,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P11,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P12,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P13,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P14,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P15,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P16,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P17,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P18,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P19,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P20,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P21,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P22,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P23,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P24,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P25,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P26,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P27,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P28,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P29,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         },  
        { SLOT_P30,   NO_EN, 0, Slot_Legal_ALL                  , {0        }, 0,         0         }
    };

/*------------------------------------------------------------------------------------
 *      SLOTS for the SCANAII CRATE
 *------------------------------------------------------------------------------------
 */

static WORD scanaII_bp_bds []  = { TYPE_SCANAII_CRATE,     0 };

static WORD scanaII_p7_bds []  = { TYPE_PPS_CONTROL,       0, TYPE_CPS_CONTROL,    0, TYPE_PPS_CONTROL_800, 0, TYPE_CPS_CONTROL_800, 0 };
static WORD scanaII_p8_bds []  = { TYPE_RF_PM_GPIB_INTFC,  0 };
static WORD scanaII_p9_bds []  = { TYPE_RF_CNTRL_PPC603,   0, TYPE_RFMP_CNTRL_PPC603, 0 };
static WORD scanaII_p22_bds[]  = { TYPE_DC100, 0 };/*jrm*/

static WORD scanaII_p201_bds []  = { TYPE_CBITS_64_64,   0 };
static WORD scanaII_p217_bds []  = { TYPE_DC100,   0 };
 
static WORD s_psh_2x_15v_bds []    = { TYPE_PSH_2X_15V,   0 };
static WORD s_psh_12v_5v_2v_bds [] = { TYPE_PSH_12V_5V_2V, 0 } ;
static WORD s_psh_48v_48v_48v_bds [] = { TYPE_PSH_48V_48V_48V, 0 } ;


static SLOT_INFO scanaII_config[] =
    {

/*       |   slot  |tm_en |   eeprom    |          legal_ct                 |       legal_list_pointer           |                            */    
/*-------+---------+------+-------------+-----------------------------------+------------+-------------+------------+----------------------------*/
        { SLOT_BP,   NO_EN, EE_BACKPLANE, Slot_Legal(scanaII_bp_bds        ), {0        },            0,         0 }, /* Backplane               */
        { SLOT_P1,   NO_EN, (EN0 + CLK0), Slot_Legal(s_dig_cr_control_bds  ), {0        },            0,         0 }, /* Crate Controller        */
        { SLOT_P2,       1, (EN0 + CLK1), Slot_Legal(s_sms_digital_bds     ), {   TM_SMS},      SLOT_P2,   SLOT_P3 }, /* Digital board 1         */
        { SLOT_P3,   NO_EN, (EN0 + CLK2), Slot_Legal(s_sms_analog_bds      ), {  SLOT_P2},            0,         0 }, /* Analog board  1         */
        { SLOT_P4,       2, (EN0 + CLK3), Slot_Legal(s_sms_digital_bds     ), {   TM_SMS},      SLOT_P4,   SLOT_P5 }, /* Digital board 2         */
        { SLOT_P5,   NO_EN, (EN0 + CLK4), Slot_Legal(s_sms_analog_bds      ), {  SLOT_P4},            0,         0 }, /* Analog board  2         */
        { SLOT_P6,       0, (EN0 + CLK5), Slot_Legal(s_sms_clk_dist_bds    ), {  SLOT_P6},            0,         0 }, /* sms clk dist board      */
        { SLOT_P7,       3, (EN1 + CLK0), Slot_Legal(scanaII_p7_bds        ), {  SLOT_P7},            0,         0 }, /* CPS/PPS/ECPS cotrol     */
        { SLOT_P8,       4, (EN1 + CLK1), Slot_Legal(s_opt_slotA_bds       ), {     0xff},      SLOT_P8,   SLOT_P9 }, /* RF GPIB                 */
        { SLOT_P9,       5, (EN1 + CLK2), Slot_Legal(s_opt_slotB_bds       ), {  SLOT_P8},            8,         8 }, /* RF Ctrl TM              */ 
        { SLOT_P10,      6, (EN1 + CLK3), Slot_Legal(s_ana_tmu_ctrl_bds    ), {   TM_TMU},     SLOT_P10,  SLOT_P12 }, /* TMU Control             */
        { SLOT_P11,      7, (EN1 + CLK4), Slot_Legal(s_ana_tmu_dig_bds     ), { SLOT_P10},            0,         0 }, /* TMU Digital             */
        { SLOT_P12,  NO_EN, (EN1 + CLK5), Slot_Legal(s_ana_tmu_ana_bds     ), { SLOT_P10},            0,         0 }, /* TMU Analog              */
        { SLOT_P13,      8, (EN2 + CLK0), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P14,  SLOT_P16 }, /* Analog Pin Control      */
        { SLOT_P14,  NO_EN, (EN2 + CLK1), Slot_Legal(s_pin_ap_oct_src_bds  ), { SLOT_P13},            1,         8 }, /* Analog Pin Source: 1- 8 */
        { SLOT_P15,     10, (EN3 + CLK2), Slot_Legal(s_dps_src_bds         ), { SLOT_P17},            3,         4 }, /* DPS #2                  */
        { SLOT_P16,  NO_EN, (EN2 + CLK2), Slot_Legal(s_pin_ap_oct_src_bds  ), { SLOT_P13},            9,        16 }, /* Analog Pin Source: 9-16 */
        { SLOT_P17,      9, (EN3 + CLK0), Slot_Legal(s_dps_ctrl_bds        ), {   TM_DPS},     SLOT_P15,  SLOT_P18 }, /* DPS Pin Control         */
        { SLOT_P18,     11, (EN3 + CLK1), Slot_Legal(s_dps_src_bds         ), { SLOT_P17},            1,         2 }, /* DPS #1                  */
        { SLOT_P19,  NO_EN, (EN2 + CLK6), Slot_Legal(s_pin_ap_oct_src_bds  ), { SLOT_P21},           25,        32 }, /* Analog Pin Source:25-32 */
        { SLOT_P20,  NO_EN, (EN2 + CLK5), Slot_Legal(s_pin_ap_oct_src_bds  ), { SLOT_P21},           17,        24 }, /* Analog Pin Source:17-24 */
        { SLOT_P21,     12, (EN2 + CLK4), Slot_Legal(s_pin_ap_ctrl_bds     ), {TM_ANALOG_PIN}, SLOT_P20,  SLOT_P19 }, /* Analog Pin Control      */
/*-------+---------+------+-------------+-----------------------------------+------------+-------------+------------+----------------------------*/
        { SLOT_P101, NO_EN, (EN5 + CLK0), Slot_Legal(s_psh_control_bds     ), {SLOT_P101},    SLOT_P101, SLOT_P113 }, /* PSH Control             */
        { SLOT_P102, NO_EN, (EN5 + CLK1), Slot_Legal(s_psh_24v_17v_0v_bds  ), {        0},            0,         0 }, /* PSH_24V_17V_0V          */   
        { SLOT_P103, NO_EN, (EN5 + CLK2), Slot_Legal(s_psh_2x_15v_bds      ), {        0},            0,         0 }, /* PSH_2X_15V              */   
        { SLOT_P104, NO_EN, (EN5 + CLK3), Slot_Legal(s_psh_2x_15v_bds      ), {        0},            0,         0 }, /* PSH_2X_15V              */   
        { SLOT_P105, NO_EN, (EN5 + CLK4), Slot_Legal(s_psh_3x_5v_bds       ), {        0},            0,         0 }, /* PSH_3x_5v               */
        { SLOT_P106, NO_EN, (EN5 + CLK5), Slot_Legal(s_psh_3x_5v_bds       ), {        0},            0,         0 }, /* PSH_3x_5v               */
        { SLOT_P107, NO_EN, (EN5 + CLK6), Slot_Legal(s_psh_12v_5v_2v_bds   ), {        0},            0,         0 }, /* PSH_12V_5V_2V           */
        { SLOT_P108, NO_EN, (EN6 + CLK0), Slot_Legal(s_psh_48v_48v_bds     ), {        0},            0,         0 }, /* PSH_48V_48V             */
        { SLOT_P109, NO_EN, (EN6 + CLK1), Slot_Legal(s_psh_48v_48v_bds     ), {        0},            0,         0 }, /* PSH_48V_48V             */
        { SLOT_P110, NO_EN, (EN6 + CLK2), Slot_Legal(s_psh_48v_48v_48v_bds ), {        0},            0,         0 }, /* PSH_48V_48V_48V         */
        { SLOT_P111, NO_EN, (EN6 + CLK3), Slot_Legal(s_psh_48v_48v_48v_bds ), {        0},            0,         0 }, /* PSH_48V_48V_48V         */
        { SLOT_P112, NO_EN, (EN6 + CLK4), Slot_Legal(s_psh_3x_5v_bds       ), {        0},            0,         0 }, /* PSH_3x_5v               */
        { SLOT_P113, NO_EN, (EN6 + CLK5), Slot_Legal(s_psh_15v_15v_bds     ), {        0},            0,         0 }, /* psh 15v 15v             */
/*-------+---------+------+-------------+-----------------------------------+------------+-------------+------------+----------------------------*/
        { SLOT_P201,    14, (EN7 + CLK6), Slot_Legal(scanaII_p201_bds      ), {        0},            0,         0 }, /* CBITS_64_64             */
        { SLOT_P213, NO_EN, (EN2 + CLK3), Slot_Legal(s_pin_ap_ctrl_cif_bds ), {TM_ANALOG_PIN}, SLOT_P14,  SLOT_P16 }, /* APC_CIF                 */
        { SLOT_P217, NO_EN, (EN4 + CLK0), Slot_Legal(scanaII_p217_bds      ), { SLOT_P17},            1,         4 }, /* DC100                   */    
        { SLOT_P221, NO_EN, (EN2 + CLK7), Slot_Legal(s_pin_ap_ctrl_cif_bds ), {TM_ANALOG_PIN}, SLOT_P20,  SLOT_P19 }, /* APC_CIF                 */
/*-------+---------+------+-------------+-----------------------------------+------------+-------------+------------+----------------------------*/
        { SLOT_P301,    15, (EN7 + CLK6), Slot_Legal(scanaII_p201_bds      ), {        0},            0,         0 }, /* CBITS_64_64             */

    } ;

/************************************************************************************
 *      BOARD COUNTS  (does not include backplane)
 ************************************************************************************
 */

#define BD_CT(ctab) ( (sizeof(ctab) / sizeof(SLOT_INFO)) - 1 )

/***********************************************************************************
 *      TM ID TABLE
 ***********************************************************************************
 */
/* Note that the ctrl# listed in the following table is essentially the TM's bank
 * assignment.  In order for the bank assignment algorithm to function correctly,
 * they must be listed in decending order.  Bank 0 is used for the TM, generally used
 * to control multiple TMs, when it is allowed for it to be the only TM of its kind
 * listed as a single TM.  The algorithms currently assume that a multiple tm controller
 * is required when the mtm_ctrl_id field is not TM_ILLEGAL.
 */
TMID_CONFIG tmid_config_tab[] =
    {
/*                                                 tc_    sgl_hd use_               config  first_   last_    channel
 *      { dev_type,        ctrl#, tmid,            based, _only, socket mtm_ctrl_id,   _rtn,   channel, channel, _step  }
 */
        { DEV_AP_CONTROL,     16, TM_ANALOG_PIN_16,NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       361,     384,       1}, //1
        { DEV_AP_CONTROL,     15, TM_ANALOG_PIN_15,NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       337,     360,       1},
        { DEV_AP_CONTROL,     14, TM_ANALOG_PIN_14,NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       313,     336,       1},
        { DEV_AP_CONTROL,     13, TM_ANALOG_PIN_13,NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       289,     312,       1},
        { DEV_AP_CONTROL,     12, TM_ANALOG_PIN_12,NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       265,     288,       1},
        { DEV_AP_CONTROL,     11, TM_ANALOG_PIN_11,NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       241,     264,       1},
        { DEV_AP_CONTROL,     10, TM_ANALOG_PIN_10,NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       217,     240,       1},
        { DEV_AP_CONTROL,      9, TM_ANALOG_PIN_9, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       193,     216,       1},
        { DEV_AP_CONTROL,      8, TM_ANALOG_PIN_8, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       169,     192,       1},
        { DEV_AP_CONTROL,      7, TM_ANALOG_PIN_7, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       145,     168,       1},
        { DEV_AP_CONTROL,      6, TM_ANALOG_PIN_6, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,       121,     144,       1},
        { DEV_AP_CONTROL,      5, TM_ANALOG_PIN_5, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,        97,     120,       1},
        { DEV_AP_CONTROL,      4, TM_ANALOG_PIN_4, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,        73,      96,       1},
        { DEV_AP_CONTROL,      3, TM_ANALOG_PIN_3, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,        49,      72,       1},
        { DEV_AP_CONTROL,      2, TM_ANALOG_PIN_2, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,        25,      48,       1},
        { DEV_AP_CONTROL,      1, TM_ANALOG_PIN_1, NO,    YES,   NO,    TM_ANALOG_PIN, NULL,         1,      24,       1},
        { DEV_CBITS_64,        0, TM_CBITS,        YES,   YES,   NO,    TM_ILLEGAL,    NULL,         0,       0,       1}, //4
        { DEV_CBITS_64_64,     0, TM_CBITS,        YES,   NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1}, //330
        { DEV_LASER_IF,        0, TM_LASER,        YES,   YES,   NO,    TM_ILLEGAL,    NULL,         1,       1,       1}, //151
        { DEV_DPS_CONTROL,     2, TM_DPS_2,        NO,    NO,    NO,    TM_DPS,        NULL,         5,      12,       1}, //8
        { DEV_DPS_CONTROL,     1, TM_DPS_1,        NO,    NO,    NO,    TM_DPS,        NULL,         1,       4,       1},
        { DEV_MS_CONTROL,      2, TM_MS_2,         NO,    NO,    NO,    TM_MS,         NULL,         2,       2,       1}, //14
        { DEV_MS_CONTROL,      1, TM_MS_1,         NO,    NO,    NO,    TM_MS,         NULL,         1,       1,       1},
        { DEV_MS_CONTROL,      0, TM_MS,           NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        { DEV_PH_CONTROL,      0, TM_PH_CONTROL,   NO,    YES,   NO,    TM_ILLEGAL,    NULL,         0,       0,       1}, //16
        { DEV_PM_EVENT,        0, TM_PACEMAKER,    YES,   NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1}, //19
        { DEV_PM_COMBO,        0, TM_PACEMAKER,    YES,   NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1}, //284
        { DEV_LBIF,            0, TM_SYS_GPIB,     YES,   NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1}, //10
        { DEV_TH_MATRIX,      16, TM_TH_MATRIX_16, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        61,      64,       1}, //34
        { DEV_TH_MATRIX,      15, TM_TH_MATRIX_15, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        57,      60,       1},
        { DEV_TH_MATRIX,      14, TM_TH_MATRIX_14, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        53,      56,       1},
        { DEV_TH_MATRIX,      13, TM_TH_MATRIX_13, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        49,      52,       1},
        { DEV_TH_MATRIX,      12, TM_TH_MATRIX_12, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        45,      48,       1},
        { DEV_TH_MATRIX,      11, TM_TH_MATRIX_11, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        41,      44,       1},
        { DEV_TH_MATRIX,      10, TM_TH_MATRIX_10, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        37,      40,       1},
        { DEV_TH_MATRIX,       9, TM_TH_MATRIX_09, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        33,      36,       1},
        { DEV_TH_MATRIX,       8, TM_TH_MATRIX_08, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        29,      32,       1},
        { DEV_TH_MATRIX,       7, TM_TH_MATRIX_07, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        25,      28,       1},
        { DEV_TH_MATRIX,       6, TM_TH_MATRIX_06, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        21,      24,       1},
        { DEV_TH_MATRIX,       5, TM_TH_MATRIX_05, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        17,      20,       1},
        { DEV_TH_MATRIX,       4, TM_TH_MATRIX_04, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,        13,      16,       1},
        { DEV_TH_MATRIX,       3, TM_TH_MATRIX_03, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,         9,      12,       1},
        { DEV_TH_MATRIX,       2, TM_TH_MATRIX_02, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,         5,       8,       1},
        { DEV_TH_MATRIX,       1, TM_TH_MATRIX_01, YES,   YES,   NO,    TM_TH_MATRIX,  NULL,         1,       4,       1},
        { DEV_TM_MATRIX,       0, TM_TM_MATRIX,    YES,   YES,   NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        { DEV_TMU_CONTROL,     2, TM_TMU_2,        NO,    NO,    NO,    TM_TMU,        NULL,         2,       2,       1},
        { DEV_TMU_CONTROL,     1, TM_TMU_1,        NO,    NO,    NO,    TM_TMU,        NULL,         1,       1,       1},
        { DEV_TMU_CONTROL,     0, TM_TMU,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        { DEV_USER_TM_CONTROL, 8, TM_USER_TM_8,    NO,    NO,    NO,    TM_USER_TM,    NULL,         8,       8,       1},
        { DEV_USER_TM_CONTROL, 7, TM_USER_TM_7,    NO,    NO,    NO,    TM_USER_TM,    NULL,         7,       7,       1},
        { DEV_USER_TM_CONTROL, 6, TM_USER_TM_6,    NO,    NO,    NO,    TM_USER_TM,    NULL,         6,       6,       1},
        { DEV_USER_TM_CONTROL, 5, TM_USER_TM_5,    NO,    NO,    NO,    TM_USER_TM,    NULL,         5,       5,       1},
        { DEV_USER_TM_CONTROL, 4, TM_USER_TM_4,    NO,    NO,    NO,    TM_USER_TM,    NULL,         4,       4,       1},
        { DEV_USER_TM_CONTROL, 3, TM_USER_TM_3,    NO,    NO,    NO,    TM_USER_TM,    NULL,         3,       3,       1},
        { DEV_USER_TM_CONTROL, 2, TM_USER_TM_2,    NO,    NO,    NO,    TM_USER_TM,    NULL,         2,       2,       1},
        { DEV_USER_TM_CONTROL, 1, TM_USER_TM_1,    NO,    NO,    NO,    TM_USER_TM,    NULL,         1,       1,       1},
        { DEV_USER_TM_CONTROL, 0, TM_USER_TM,      NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        { DEV_RF01_UTM_CONTROL,2, TM_RF01_2,       NO,    NO,    NO,    TM_RF01,       NULL,         2,       2,       1},
        { DEV_RF01_UTM_CONTROL,1, TM_RF01_1,       NO,    NO,    NO,    TM_RF01,       NULL,         1,       1,       1},
        { DEV_RF02_UTM_CONTROL,2, TM_RF02_2,       NO,    NO,    NO,    TM_RF02,       NULL,         2,       2,       1},
        { DEV_RF02_UTM_CONTROL,1, TM_RF02_1,       NO,    NO,    NO,    TM_RF02,       NULL,         1,       1,       1},
        { DEV_DPC_PROTO,       0, TM_DPC,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        { DEV_CPS_CONTROL,     0, TM_PPS,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,      32,       1},
        { DEV_PPS_CONTROL,     0, TM_PPS,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,      32,       1},
        { DEV_CPS_CONTROL_800, 0, TM_PPS,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,      32,       1},
        { DEV_PPS_CONTROL_800, 0, TM_PPS,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,      32,       1},
        { DEV_PVI_CONTROL,     0, TM_PVI,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,       8,       1},
        { DEV_TVIF01_CONTROL,  0, TM_TVIF01,       NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        { DEV_UTM_DTM_CONTROL, 2, TM_USER_TM_2,    NO,    NO,    NO,    TM_USER_TM,    NULL,         2,       2,       1},
        { DEV_UTM_DTM_CONTROL, 1, TM_USER_TM_1,    NO,    NO,    NO,    TM_USER_TM,    NULL,         1,       1,       1},
        { DEV_RFP_CONTROL,     0, TM_RFP,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,      16,       1},
        { DEV_RFMP_CONTROL,    0, TM_RFMP,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,      16,       1},
        { DEV_RF3G_CONTROL,    0, TM_RF3G,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         1,       2,       1},
        { DEV_PPC603_CONTROL,  0, TM_PPC603,       NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        
        { DEV_SMS_DIGITAL,            16, TM_SMS_16,       NO,    NO,    NO,    TM_SMS,        NULL,        16,      16,       1},
        { DEV_SMS_DIGITAL_PPMC750,    16, TM_SMS_16,       NO,    NO,    NO,    TM_SMS,        NULL,        16,      16,       1},
        { DEV_SMS_DIGITAL,            15, TM_SMS_15,       NO,    NO,    NO,    TM_SMS,        NULL,        15,      15,       1},
        { DEV_SMS_DIGITAL_PPMC750,    15, TM_SMS_15,       NO,    NO,    NO,    TM_SMS,        NULL,        15,      15,       1},
        { DEV_SMS_DIGITAL,            14, TM_SMS_14,       NO,    NO,    NO,    TM_SMS,        NULL,        14,      14,       1},
        { DEV_SMS_DIGITAL_PPMC750,    14, TM_SMS_14,       NO,    NO,    NO,    TM_SMS,        NULL,        14,      14,       1},
        { DEV_SMS_DIGITAL,            13, TM_SMS_13,       NO,    NO,    NO,    TM_SMS,        NULL,        13,      13,       1},
        { DEV_SMS_DIGITAL_PPMC750,    13, TM_SMS_13,       NO,    NO,    NO,    TM_SMS,        NULL,        13,      13,       1},
        { DEV_SMS_DIGITAL,            12, TM_SMS_12,       NO,    NO,    NO,    TM_SMS,        NULL,        12,      12,       1},
        { DEV_SMS_DIGITAL_PPMC750,    12, TM_SMS_12,       NO,    NO,    NO,    TM_SMS,        NULL,        12,      12,       1},
        { DEV_SMS_DIGITAL,            11, TM_SMS_11,       NO,    NO,    NO,    TM_SMS,        NULL,        11,      11,       1},
        { DEV_SMS_DIGITAL_PPMC750,    11, TM_SMS_11,       NO,    NO,    NO,    TM_SMS,        NULL,        11,      11,       1},
        { DEV_SMS_DIGITAL,            10, TM_SMS_10,       NO,    NO,    NO,    TM_SMS,        NULL,        10,      10,       1},
        { DEV_SMS_DIGITAL_PPMC750,     9, TM_SMS_9,        NO,    NO,    NO,    TM_SMS,        NULL,         9,       9,       1},
        { DEV_SMS_DIGITAL,             9, TM_SMS_9,        NO,    NO,    NO,    TM_SMS,        NULL,         9,       9,       1},
        { DEV_SMS_DIGITAL_PPMC750,     8, TM_SMS_8,        NO,    NO,    NO,    TM_SMS,        NULL,         8,       8,       1},
        { DEV_SMS_DIGITAL,             8, TM_SMS_8,        NO,    NO,    NO,    TM_SMS,        NULL,         8,       8,       1},
        { DEV_SMS_DIGITAL_PPMC750,     7, TM_SMS_7,        NO,    NO,    NO,    TM_SMS,        NULL,         7,       7,       1},
        { DEV_SMS_DIGITAL,             7, TM_SMS_7,        NO,    NO,    NO,    TM_SMS,        NULL,         7,       7,       1},
        { DEV_SMS_DIGITAL_PPMC750,     6, TM_SMS_6,        NO,    NO,    NO,    TM_SMS,        NULL,         6,       6,       1},
        { DEV_SMS_DIGITAL,             6, TM_SMS_6,        NO,    NO,    NO,    TM_SMS,        NULL,         6,       6,       1},
        { DEV_SMS_DIGITAL_PPMC750,     5, TM_SMS_5,        NO,    NO,    NO,    TM_SMS,        NULL,         5,       5,       1},
        { DEV_SMS_DIGITAL,             5, TM_SMS_5,        NO,    NO,    NO,    TM_SMS,        NULL,         5,       5,       1},
        { DEV_SMS_DIGITAL_PPMC750,     4, TM_SMS_4,        NO,    NO,    NO,    TM_SMS,        NULL,         4,       4,       1},
        { DEV_SMS_DIGITAL,             4, TM_SMS_4,        NO,    NO,    NO,    TM_SMS,        NULL,         4,       4,       1},
        { DEV_SMS_DIGITAL_PPMC750,     3, TM_SMS_3,        NO,    NO,    NO,    TM_SMS,        NULL,         3,       3,       1},
        { DEV_SMS_DIGITAL,             3, TM_SMS_3,        NO,    NO,    NO,    TM_SMS,        NULL,         3,       3,       1},
        { DEV_SMS_DIGITAL_PPMC750,     2, TM_SMS_2,        NO,    NO,    NO,    TM_SMS,        NULL,         2,       2,       1},
        { DEV_SMS_DIGITAL,             2, TM_SMS_2,        NO,    NO,    NO,    TM_SMS,        NULL,         2,       2,       1},
        { DEV_SMS_DIGITAL_PPMC750,     1, TM_SMS_1,        NO,    NO,    NO,    TM_SMS,        NULL,         1,       1,       1},
        { DEV_SMS_DIGITAL,             1, TM_SMS_1,        NO,    NO,    NO,    TM_SMS,        NULL,         1,       1,       1},
        { DEV_SMS_DIGITAL_PPMC750,     0, TM_SMS,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1},
        { DEV_SMS_DIGITAL,             0, TM_SMS,          NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       1}, 
        { DEV_DPROL,                   7, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0}, //hack on dpro
        //{ DEV_DPROL,                 5, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROL,                 4, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROL,                 3, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROL,                 2, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROL,                 1, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROL,                 0, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        { DEV_DPROPL,                  7, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0}, //hack on dpro
        //{ DEV_DPROPL,                5, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROPL,                4, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROPL,                3, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROPL,                2, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROPL,                1, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0},
        //{ DEV_DPROPL,                0, TM_DPRO,         NO,    NO,    NO,    TM_ILLEGAL,    NULL,         0,       0,       0}
    } ;

COUNT tmid_config_ct = {sizeof(tmid_config_tab)/sizeof(TMID_CONFIG)} ;
TMID_CONFIG *tmid_config = &tmid_config_tab[0];

/************************************************************************************
 *      POWER SOURCE TABLES
 ************************************************************************************
 */
        
static PS_INFO psctrl_pwr [] =
/*        vm# slot  level         adc_setup          tolerance   */
    {   { 56,  101, -5.0,  (IN7 | SEL6 | NEG | R8V),   1.0 },
        { 57,  101, -2.0,  (IN0 | SEL7 | NEG | R4V),   1.0 },
        { 58,  101,  5.0,  (IN1 | SEL7 | POS | R8V),   1.0 },
        { 59,  101, 50.5,  (IN2 | SEL7 | POS | R64V),  7.5 },
        { 60,  101,  0.0,  (IN3 | SEL7 | POS | R4V),   1.0 },
        { 61,  101,  2.5,  (IN4 | SEL7 | POS | R4V),   1.0 },
        { 62,  101,  2.5,  (IN5 | SEL7 | POS | R16V),  1.0 },
        { 63,  101,  2.5,  (IN6 | SEL7 | POS | R64V),  1.0 },
        { 64,  101, -2.5,  (IN7 | SEL7 | NEG | R4V),   2.0 },
        { 66,  101,  2.5,   ADC_INPUT,                 1.0 },
        { 67,  101,  0.0,   ADC_GND,                   1.0 },
        { 69,  101,  0.0,   CALIB,                     1.0 }
    } ;

static PS_INFO tc_pwr [] =
/*        vm#  slot  level         adc_setup          tolerance   */
    {   {  4,  102,   5.0,  (IN3 | SEL0 | POS | R8V),   1.0 },
        {  5,  102,   5.0,  (IN4 | SEL0 | POS | R8V),   1.0 },
        {  6,  103,   5.0,  (IN5 | SEL0 | POS | R8V),   1.0 },
        {  7,  103,   5.0,  (IN6 | SEL0 | POS | R8V),   1.0 },
        {  8,  104,   5.0,  (IN7 | SEL0 | POS | R8V),   1.0 },
        {  9,  104,   5.0,  (IN0 | SEL1 | POS | R8V),   1.0 },
        { 10,  105,  12.0,  (IN1 | SEL1 | POS | R16V),  2.0 },
        { 11,  105, -12.0,  (IN2 | SEL1 | NEG | R16V),  2.0 },
        { 12,  105,  15.0,  (IN3 | SEL1 | POS | R16V),  2.0 },
        { 13,  105, -15.0,  (IN4 | SEL1 | NEG | R16V),  2.0 },
        { 14,  105,  40.0,  (IN5 | SEL1 | POS | R64V),  5.0 },
        { 15,  106,   5.0,  (IN6 | SEL1 | POS | R8V),   1.0 },
        { 16,  106,   5.0,  (IN7 | SEL1 | POS | R8V),   1.0 },
        { 17,  107,  -2.8,  (IN0 | SEL2 | NEG | R4V),   1.0 },
        { 18,  107,  -5.2,  (IN1 | SEL2 | NEG | R8V),   1.0 },
        { 19,  107,  -2.8,  (IN2 | SEL2 | NEG | R4V),   1.0 },
        { 20,  107,  -5.2,  (IN3 | SEL2 | NEG | R8V),   1.0 } 
    } ;

static PS_INFO ana_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  3,  102,   5.0,  (IN2 | SEL0 | POS | R8V),   1.0 },
        {  4,  102,  12.0,  (IN3 | SEL0 | POS | R16V),  2.0 },
        {  5,  103,  -2.0,  (IN4 | SEL0 | NEG | R4V),   1.0 },
        {  6,  103,  -5.2,  (IN5 | SEL0 | NEG | R8V),   1.0 },
        {  7,  104,   5.0,  (IN6 | SEL0 | POS | R8V),   1.0 },
        {  8,  105,   5.0,  (IN7 | SEL0 | POS | R8V),   1.0 },
        {  9,  106,  -5.2,  (IN0 | SEL1 | NEG | R8V),   1.0 },
        { 10,  106,  -5.2,  (IN1 | SEL1 | NEG | R8V),   1.0 },
        { 11,  107,  15.0,  (IN2 | SEL1 | POS | R16V),  2.0 },
        { 12,  107, -15.0,  (IN3 | SEL1 | NEG | R16V),  2.0 },
        { 13,  110,   5.0,  (IN4 | SEL1 | POS | R8V),   1.0 },
        { 14,  110,   5.0,  (IN5 | SEL1 | POS | R8V),   1.0 },
        { 15,  113,   5.0,  (IN6 | SEL1 | POS | R8V),   1.0 },
        { 16,  113,   5.0,  (IN7 | SEL1 | POS | R8V),   1.0 },
        { 17,  GRD,   0.0,  (IN0 | SEL2 | POS | R4V),   1.0 }
    } ;
 
static PS_INFO pin_pwr [] =
/*       vm#   slot  level         adc_setup          tolerance   */
    {   {  1,  102,  -2.0,  (IN0 | SEL0 | NEG | R4V),   1.0 },
        {  2,  102,  -5.2,  (IN1 | SEL0 | NEG | R8V),   1.0 },    
        {  3,  103,   5.0,  (IN2 | SEL0 | POS | R8V),   1.0 },
        {  4,  103,  12.0,  (IN3 | SEL0 | POS | R16V),  2.0 },
        {  7,  105,   5.0,  (IN6 | SEL0 | POS | R8V),   1.0 },
        {  8,  105,   5.0,  (IN7 | SEL0 | POS | R8V),   1.0 },
        { 11,  107,   5.0,  (IN2 | SEL1 | POS | R8V),   1.0 },
        { 12,  107,   5.0,  (IN3 | SEL1 | POS | R8V),   1.0 },
        { 19,  GRD,   0.0,  (IN2 | SEL2 | POS | R4V),   1.0 },
        { 22,  GRD,   0.0,  (IN5 | SEL2 | POS | R4V),   1.0 },
        { 24,  GRD,   0.0,  (IN7 | SEL2 | POS | R4V),   1.0 },
        { 27,  GRD,   0.0,  (IN2 | SEL3 | POS | R4V),   1.0 },
        { 29,  GRD,   0.0,  (IN4 | SEL3 | POS | R4V),   1.0 },
        { 31,  112,   0.0,  (IN6 | SEL3 | POS | R4V),   1.0 },
        { 34,  GRD,   0.0,  (IN1 | SEL4 | POS | R4V),   1.0 },
        { 38,  GRD,   0.0,  (IN5 | SEL4 | POS | R4V),   1.0 },
        { 39,  GRD,   0.0,  (IN6 | SEL4 | POS | R4V),   1.0 },
        { 40,  GRD,   0.0,  (IN7 | SEL4 | POS | R4V),   1.0 },
        { 42,  GRD,   0.0,  (IN1 | SEL5 | POS | R4V),   1.0 },
        { 43,  GRD,   0.0,  (IN2 | SEL5 | POS | R4V),   1.0 },
        { 44,  113,   5.0,  (IN3 | SEL5 | POS | R8V),   1.0 },
        { 45,  113,  -5.2,  (IN4 | SEL5 | NEG | R8V),   1.0 }
    } ;

static PS_INFO rf_pwr [] =
/*       vm#   slot  level         adc_setup          tolerance   */
    {   {  1,  102,   5.0,  (IN0 | SEL0 | POS | R8V),   1.0 },
        {  2,  102,  12.0,  (IN1 | SEL0 | POS | R16V),  2.0 },    
        {  3,  103,  -2.0,  (IN2 | SEL0 | NEG | R4V),   1.0 },
        {  4,  103,  -5.2,  (IN3 | SEL0 | NEG | R8V),   1.0 },
        {  5,  104,  15.0,  (IN4 | SEL0 | POS | R16V),  2.0 },
        {  6,  104, -15.0,  (IN5 | SEL0 | NEG | R16V),  2.0 },
        { 13,  108,   5.0,  (IN4 | SEL1 | POS | R8V),   1.0 },
        { 14,  108,  12.0,  (IN5 | SEL1 | POS | R16V),  2.0 },
        { 15,  109,  -2.0,  (IN6 | SEL1 | NEG | R4V),   1.0 },
        { 16,  109,  -5.2,  (IN7 | SEL1 | NEG | R8V),   1.0 },
        { 17,  110,  15.0,  (IN0 | SEL2 | POS | R16V),  2.0 },
        { 18,  110, -15.0,  (IN1 | SEL2 | NEG | R16V),  2.0 }
    } ;

static PS_INFO option_pwr [] =
/*       vm#   slot  level         adc_setup          tolerance   */
    {   {  1,  102,   5.0,  (IN0 | SEL0 | POS | R8V),   1.0 },
        {  2,  102,  12.0,  (IN1 | SEL0 | POS | R16V),  2.0 },    
        {  3,  103,  -2.0,  (IN2 | SEL0 | NEG | R4V),   1.0 },
        {  4,  103,  -5.2,  (IN3 | SEL0 | NEG | R8V),   1.0 },
        {  5,  104,  15.0,  (IN4 | SEL0 | POS | R16V),  2.0 },
        {  6,  104, -15.0,  (IN5 | SEL0 | NEG | R16V),  2.0 },

        {  7,  105,  12.0,  (IN1 | SEL1 | POS | R16V),  2.0 },
        {  8,  105,  12.0,  (IN2 | SEL1 | POS | R16V),  2.0 },
        {  9,  106,  12.0,  (IN1 | SEL1 | POS | R16V),  2.0 },
        { 10,  106,  12.0,  (IN2 | SEL1 | POS | R16V),  2.0 },

        { 13,  108,   5.0,  (IN4 | SEL1 | POS | R8V),   1.0 },
        { 14,  108,  12.0,  (IN5 | SEL1 | POS | R16V),  2.0 },
        { 15,  109,  -2.0,  (IN6 | SEL1 | NEG | R4V),   1.0 },
        { 16,  109,  -5.2,  (IN7 | SEL1 | NEG | R8V),   1.0 },
        { 17,  110,  15.0,  (IN0 | SEL2 | POS | R16V),  2.0 },
        { 18,  110, -15.0,  (IN1 | SEL2 | NEG | R16V),  2.0 },

        { 19,  111,  12.0,  (IN1 | SEL2 | POS | R16V),  2.0 },
        { 20,  111,  12.0,  (IN2 | SEL2 | POS | R16V),  2.0 },
        { 21,  112,  12.0,  (IN1 | SEL2 | POS | R16V),  2.0 },
        { 22,  112,  12.0,  (IN2 | SEL2 | POS | R16V),  2.0 },

    } ;

static PS_INFO th_pwr [] =
/*       vm#  slot  level         adc_setup          tolerance   */
    {   {  5, 104,  95.0,  (IN4 | SEL0 | POS | R128V),10.0 },
        {  6, 104, -95.0,  (IN5 | SEL0 | NEG | R128V),10.0 },
        {  9, 106,  15.0,  (IN0 | SEL1 | POS | R16V),  2.0 },
        { 10, 106, -15.0,  (IN1 | SEL1 | NEG | R16V),  2.0 },
        { 13, 108,  95.0,  (IN4 | SEL1 | POS | R128V),10.0 },
        { 15, 108, -95.0,  (IN6 | SEL1 | NEG | R128V),10.0 },
        { 16, 109,  40.0,  (IN7 | SEL1 | POS | R64V),  5.0 },
        { 17, 109, -40.0,  (IN0 | SEL2 | NEG | R64V),  5.0 },
        { 18, 110,  20.0,  (IN1 | SEL2 | POS | R32V),  5.0 },
        { 20, 110, -20.0,  (IN3 | SEL2 | NEG | R32V),  5.0 },
        { 21, 110,  15.0,  (IN4 | SEL2 | POS | R16V),  2.0 },
        { 23, 110, -15.0,  (IN6 | SEL2 | NEG | R16V),  2.0 },
        { 25, 110,  -5.2,  (IN0 | SEL3 | NEG | R8V),   1.0 },
        { 26, 111,   5.0,  (IN1 | SEL3 | POS | R8V),   1.0 },
        { 28, 111,  12.0,  (IN3 | SEL3 | POS | R16V),  2.0 },
        { 30, 112,  15.0,  (IN5 | SEL3 | POS | R16V),  2.0 },
        { 32, 112, -15.0,  (IN7 | SEL3 | NEG | R16V),  2.0 },
        { 33, 112,  40.0,  (IN0 | SEL4 | POS | R64V),  5.0 },
        { 35, 112, -40.0,  (IN2 | SEL4 | NEG | R64V),  5.0 },
        { 36, 0,     5.0,  (IN3 | SEL4 | POS | R8V),   1.0 },
        { 37, 0,     5.0,  (IN4 | SEL4 | POS | R8V),   1.0 },
        { 41, 0,     5.0,  (IN0 | SEL5 | POS | R8V),   1.0 },
    } ; 

#ifdef SYNCHRO_MASTER  //for synchro master testhead power 
static PS_INFO sm_th_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  1,  111,   5.1,  (IN0 | SEL0 | POS | R8V),   1.0 },
        {  2,  110,  -5.3,  (IN1 | SEL0 | NEG | R8V),   1.0 },
        {  3,  111,  12.0,  (IN2 | SEL0 | POS | R16V),  2.0 },
        {  5,  110,  15.0,  (IN4 | SEL0 | POS | R16V),  2.0 },
        {  6,  110, -15.0,  (IN5 | SEL0 | NEG | R16V),  2.0 },
        {  7,  112,  40.0,  (IN6 | SEL0 | POS | R64V),  2.0 },
        {  8,  112, -40.0,  (IN7 | SEL0 | NEG | R64V),  2.0 },
        {  9,  106,   5.1,  (IN0 | SEL1 | POS | R8V),   1.0 },
        { 10,  102,  -5.3,  (IN1 | SEL1 | NEG | R8V),   1.0 },
        { 11,  107,  10.2,  (IN2 | SEL1 | POS | R16V),  2.0 },
        { 13,  105,  15.0,  (IN4 | SEL1 | POS | R16V),  2.0 },
        { 14,  103, -17.0,  (IN5 | SEL1 | NEG | R32V),  2.0 },
        { 15,  109,  15.0,  (IN6 | SEL1 | POS | R16V),  2.0 },
        { 16,  108, -15.0,  (IN7 | SEL1 | NEG | R16V),  2.0 },
        { 17,  108,  24.0,  (IN0 | SEL2 | POS | R32V),  2.0 },
        { 18,  108, -24.0,  (IN1 | SEL2 | NEG | R32V),  2.0 },
        { 19,  109,  40.0,  (IN2 | SEL2 | POS | R64V),  2.0 },
        { 20,  109, -40.0,  (IN3 | SEL2 | NEG | R64V),  2.0 },
        { 31,  104,  12.0,  (IN6 | SEL3 | POS | R16V),  2.0 },
        { 32,  104,   0.0,  (IN7 | SEL3 | POS | R4V),   1.0 }
    } ;

static PS_INFO sm_th_160_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  1,  111,   5.1,  (IN0 | SEL0 | POS | R8V),   1.0 },
        {  2,  110,  -5.3,  (IN1 | SEL0 | NEG | R8V),   1.0 },
        {  3,  111,  12.0,  (IN2 | SEL0 | POS | R16V),  2.0 },
        {  5,  110,  15.0,  (IN4 | SEL0 | POS | R16V),  2.0 },
        {  6,  110, -15.0,  (IN5 | SEL0 | NEG | R16V),  2.0 },
        {  7,  112,  40.0,  (IN6 | SEL0 | POS | R64V),  2.0 },
        {  8,  112, -40.0,  (IN7 | SEL0 | NEG | R64V),  2.0 },
        {  9,  106,   5.1,  (IN0 | SEL1 | POS | R8V),   1.0 },
        { 10,  102,  -5.3,  (IN1 | SEL1 | NEG | R8V),   1.0 },
        { 11,  107,  10.2,  (IN2 | SEL1 | POS | R16V),  2.0 },
        { 13,  105,  15.0,  (IN4 | SEL1 | POS | R16V),  2.0 },
        { 14,  103, -17.0,  (IN5 | SEL1 | NEG | R32V),  2.0 },
        { 15,  109,  15.0,  (IN6 | SEL1 | POS | R16V),  2.0 },
        { 16,  108, -15.0,  (IN7 | SEL1 | NEG | R16V),  2.0 },
        { 17,  108,  24.0,  (IN0 | SEL2 | POS | R32V),  2.0 },
        { 18,  108, -24.0,  (IN1 | SEL2 | NEG | R32V),  2.0 },
        { 19,  109,  40.0,  (IN2 | SEL2 | POS | R64V),  2.0 },
        { 20,  109, -40.0,  (IN3 | SEL2 | NEG | R64V),  2.0 },
        { 31,  104,  12.0,  (IN6 | SEL3 | POS | R16V),  2.0 },
        { 32,  104,   0.0,  (IN7 | SEL3 | POS | R4V),   1.0 }
    } ;
#endif //if SYNCHRO_MASTER

static PS_INFO pshctrl_pwr [] =
/*        vm# slot  level         adc_setup          tolerance   */
    {   { 53,  101, 53.0,  (IN4 | SEL6 | POS | R64V),  2.0 },
        { 54,  101,  0.0,  (IN5 | SEL6 | POS | R4V),   1.0 },
        { 55,  101,  0.0,  (IN5 | SEL6 | POS | R4V),   1.0 },  /* TEMP_HI */
        { 56,  101, -5.0,  (IN7 | SEL6 | NEG | R8V),   1.0 },
        { 57,  101, -2.0,  (IN0 | SEL7 | NEG | R4V),   1.0 },
        { 58,  101,  5.0,  (IN1 | SEL7 | POS | R8V),   1.0 },
        { 59,  101, 53.0,  (IN2 | SEL7 | POS | R64V),  5.0 },
        { 60,  101,  0.0,  (IN3 | SEL7 | POS | R4V),   1.0 },
        { 61,  101,  2.5,  (IN4 | SEL7 | POS | R4V),   1.0 },
        { 62,  101,  2.5,  (IN5 | SEL7 | POS | R16V),  1.0 },
        { 63,  101,  2.5,  (IN6 | SEL7 | POS | R64V),  1.0 },
        { 64,  101, -2.5,  (IN7 | SEL7 | NEG | R4V),   2.0 },
        { 66,  101,  2.5,   ADC_INPUT,                 1.0 },
        { 67,  101,  0.0,   ADC_GND,                   1.0 },
        { 69,  101,  0.0,   CALIB,                     1.0 }
    } ;                                                     

static PS_INFO dps_pwr [] =
/*       vm#   slot  level         adc_setup          tolerance   */
    {   {  1,  102,   5.0,  (IN0 | SEL0 | POS | R8V),  1.0 },
        {  2,  102,  12.0,  (IN1 | SEL0 | POS | R16V), 1.0 },    
        {  3,  103,  -2.0,  (IN2 | SEL0 | NEG | R4V),  1.0 },
        {  4,  103,  -5.2,  (IN3 | SEL0 | NEG | R8V),  2.0 },
        {  5,  104,   5.0,  (IN6 | SEL0 | POS | R8V),  1.0 },
        {  6,  104,   5.0,  (IN7 | SEL0 | POS | R8V),  1.0 },
        {  7,  105,  48.0,  (IN6 | SEL0 | POS | R64V), 2.0 },
        {  8,  105,  48.0,  (IN7 | SEL0 | POS | R64V), 2.0 },
        {  9,  106,  48.0,  (IN0 | SEL1 | POS | R64V), 1.0 },
        { 10,  106,  48.0,  (IN1 | SEL1 | POS | R64V), 1.0 },
        { 11,  107,  48.0,  (IN2 | SEL1 | POS | R64V), 2.0 },
        { 12,  107,  48.0,  (IN3 | SEL1 | POS | R64V), 2.0 },
        { 13,  108,  48.0,  (IN4 | SEL1 | POS | R64V), 2.0 },
        { 14,  108,  48.0,  (IN5 | SEL1 | POS | R64V), 2.0 },
        { 15,  109,  15.0,  (IN6 | SEL1 | POS | R16V), 2.0 },
        { 16,  109, -15.0,  (IN7 | SEL1 | NEG | R16V), 2.0 },
        { 17,  108,  0.0,   (IN0 | SEL2 | POS | R4V),  2.0 },
    } ;

#ifdef OBSOLETE
static PS_INFO pat_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  1,  102,  -2.0,  (IN0 | SEL0 | NEG | R4V),   1.0 },
        {  2,  103,  -5.3,  (IN1 | SEL0 | NEG | R8V),   1.0 },
        {  3,  105,  15.0,  (IN2 | SEL0 | POS | R16V),  2.0 },
        {  4,  105, -15.0,  (IN3 | SEL0 | NEG | R16V),  2.0 },
        {  9,  107,   5.1,  (IN0 | SEL1 | POS | R8V),   1.0 },
        { 10,  110,   8.0,  (IN1 | SEL1 | POS | R16V),  1.0 },
        { 11,  112,  24.0,  (IN2 | SEL1 | POS | R32V),  2.0 },
        { 13,  112,  24.0,  (IN4 | SEL1 | POS | R32V),  2.0 },
        { 14,  112, -15.0,  (IN5 | SEL1 | NEG | R16V),  2.0 },
        { 15,  111,  40.0,  (IN6 | SEL1 | POS | R64V),  2.0 },
        { 16,  111, -40.0,  (IN7 | SEL1 | NEG | R64V),  2.0 },
        { 17,  112,   0.0,  (IN0 | SEL2 | POS | R4V),   2.0 },
        { 19,  111,   0.0,  (IN2 | SEL2 | POS | R4V),   2.0 },
    } ;

static PS_INFO fmt_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  1,  106,  -2.0,  (IN0 | SEL0 | NEG | R4V),   1.0 },
        {  2,  102,  -5.3,  (IN1 | SEL0 | NEG | R8V),   1.0 },
        {  3,  111,  15.0,  (IN2 | SEL0 | POS | R16V),  2.0 },
        {  4,  109, -15.0,  (IN3 | SEL0 | NEG | R16V),  2.0 },
        {  9,  107,   5.1,  (IN0 | SEL1 | POS | R8V),   1.0 },
        { 10,  105,   8.0,  (IN1 | SEL1 | POS | R16V),  1.0 },
        { 11,  113,  24.0,  (IN2 | SEL1 | POS | R32V),  2.0 },
        { 13,  113,  24.0,  (IN4 | SEL1 | POS | R32V),  2.0 },
        { 14,  113, -15.0,  (IN5 | SEL1 | NEG | R16V),  2.0 },
        { 17,  113,  0.0,   (IN0 | SEL2 | POS | R4V),   2.0 },
    } ;
#endif //if OBSOLETE(no longer used)

static PS_INFO hms_th_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  1,  111,   5.1,  (IN0 | SEL0 | POS | R8V),   1.0 },
        {  2,  110,  -5.3,  (IN1 | SEL0 | NEG | R8V),   1.0 },
        {  3,  111,  12.0,  (IN2 | SEL0 | POS | R16V),  2.0 },
        {  5,  110,  15.0,  (IN4 | SEL0 | POS | R16V),  2.0 },
        {  6,  110, -15.0,  (IN5 | SEL0 | NEG | R16V),  2.0 },
        {  7,  112,  40.0,  (IN6 | SEL0 | POS | R64V),  2.0 },
        {  8,  112, -40.0,  (IN7 | SEL0 | NEG | R64V),  2.0 },
        {  9,  106,   5.1,  (IN0 | SEL1 | POS | R8V),   1.0 },
        { 10,  102,  -5.3,  (IN1 | SEL1 | NEG | R8V),   1.0 },
        { 11,  107,  10.2,  (IN2 | SEL1 | POS | R16V),  2.0 },
        { 13,  104,  15.0,  (IN4 | SEL1 | POS | R16V),  2.0 },
        { 14,  104, -17.0,  (IN5 | SEL1 | NEG | R32V),  2.0 },
        { 15,  109,  15.0,  (IN6 | SEL1 | POS | R16V),  2.0 },
        { 16,  108, -15.0,  (IN7 | SEL1 | NEG | R16V),  2.0 },
        { 17,  108,  24.0,  (IN0 | SEL2 | POS | R32V),  2.0 },
        { 18,  108, -24.0,  (IN1 | SEL2 | NEG | R32V),  2.0 },
        { 19,  109,  40.0,  (IN2 | SEL2 | POS | R64V),  2.0 },
        { 20,  109, -40.0,  (IN3 | SEL2 | NEG | R64V),  2.0 },
        { 23,  112,  12.0,  (IN6 | SEL2 | POS | R16V),  2.0 },
        { 31,  104,  24.0,  (IN6 | SEL3 | POS | R32V),  2.0 },
        { 32,  104,   0.0,  (IN7 | SEL3 | POS | R4V),   1.0 }
    } ;


static PS_INFO sms_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  1,  102,  24.0, ( IN0 | SEL0 | POS | R32V), 2.0 },
        {  2,  102, -17.0, ( IN1 | SEL0 | NEG | R32V), 2.0 },
        {  3,  103,  -2.0, ( IN2 | SEL0 | NEG | R4V) , 1.0 },
        {  4,  104,   3.3, ( IN3 | SEL0 | POS | R4V),  1.0 },
        {  5,  105,   5.0, ( IN4 | SEL0 | POS | R8V) , 1.0 },
        {  6,  106,  -5.2, ( IN5 | SEL0 | NEG | R8V) , 1.0 },
        {  7,  107,  15.0, ( IN6 | SEL0 | POS | R16V), 2.0 },
        {  8,  107, -15.0, ( IN7 | SEL0 | NEG | R16V), 2.0 },
        {  9,  108,   3.3, ( IN0 | SEL1 | POS | R4V),  1.0 },
        { 10,  109,   5.0, ( IN1 | SEL1 | POS | R8V) , 1.0 },
        { 11,  110,  -5.2, ( IN2 | SEL1 | NEG | R8V) , 1.0 },
        { 12,  111,  15.0, ( IN3 | SEL1 | POS | R16V), 2.0 },
        { 13,  111, -15.0, ( IN4 | SEL1 | NEG | R16V), 2.0 },
        { 14,  112,  -3.3, ( IN5 | SEL1 | NEG | R4V) , 2.0 },
    };

  
static PS_INFO anaII_pwr [] =
/*       vm#   slot  level         adc_setup       tolerance   */
    {   {  1,  102,  24.0, ( IN0 | SEL0 | POS | R32V), 2.0 },    /* PSH_24V_17V_0V    2752 */
        {  2,  102, -17.0, ( IN1 | SEL0 | NEG | R32V), 2.0 },
        {  3,  102,  -3.3, ( IN2 | SEL0 | NEG | R4V) , 2.0 },
        {  4,  103,  15.0, ( IN3 | SEL0 | POS | R16V), 2.0 },    /* PSH_2X_15V          92 */
        {  5,  104, -15.0, ( IN4 | SEL0 | NEG | R16V), 2.0 },    /* PSH_2X_15V          92 */
        {  6,  105,   5.0, ( IN5 | SEL0 | POS | R8V) , 1.0 },    /* PSH_3X_5V         1459 */
        {  7,  106,  -5.2, ( IN6 | SEL0 | NEG | R8V),  1.0 },    /* PSH_3X_5V         1459 */
        {  8,  107,  12.0, ( IN7 | SEL0 | POS | R16V), 2.0 },    /* PSH_12V_5V_2V       94 */
        {  9,  107,   3.3, ( IN0 | SEL1 | POS | R4V),  2.0 },
        { 10,  107,  -2.0, ( IN1 | SEL1 | NEG | R4V) , 1.0 },
        { 11,  108,  48.0,  (IN2 | SEL1 | POS | R64V), 2.0 },    /* PSH_48V_48V       1462 */
        { 13,  108,  48.0,  (IN4 | SEL1 | POS | R64V), 1.0 },
        { 15,  109,  48.0,  (IN6 | SEL1 | POS | R64V), 2.0 },    /* PSH_48V_48V       1462 */
        { 17,  109,  48.0,  (IN0 | SEL2 | POS | R64V), 2.0 },
        { 19,  110,  96.0,  (IN2 | SEL2 | POS | R128V),2.0 },    /* PSH_48V_48V_48V     91 */
        { 20,  110,  40.0,  (IN3 | SEL2 | POS | R64V), 2.0 },
        { 21,  111, -96.0,  (IN4 | SEL2 | NEG | R128V),2.0 },    /* PSH_48V_48V_48V     91 */
        { 22,  111, -40.0,  (IN5 | SEL2 | NEG | R64V), 2.0 },
        { 23,  112,   5.0, ( IN6 | SEL2 | POS | R8V) , 1.0 },    /* PSH_3X_5V         1459 */
        { 24,  113,  15.0, ( IN7 | SEL2 | POS | R16V), 2.0 },    /* PSH_15V_15V       1461 */
        { 25,  113,  15.0, ( IN0 | SEL3 | POS | R16V), 2.0 }
    };





/*************************************************************************************
 *      POWER SOURCE COUNTS
 *************************************************************************************
 */

#define PS_CT(ptab) ( sizeof(ptab) / sizeof(PS_INFO) )
#ifdef OBSOLETE
COUNT psctrl_ct     = {PS_CT (psctrl_pwr) } ;
COUNT tc_pwr_ct     = {PS_CT (tc_pwr)     } ;
COUNT ana_pwr_ct    = {PS_CT (ana_pwr)    } ;
COUNT pin_pwr_ct    = {PS_CT (pin_pwr)    } ;
COUNT th_pwr_ct     = {PS_CT (th_pwr)     } ;
COUNT sm_th_pwr_ct  = {PS_CT (sm_th_pwr)  } ;
COUNT rf_pwr_ct     = {PS_CT (rf_pwr)     } ;
COUNT option_pwr_ct = {PS_CT (option_pwr) } ;

COUNT pshctrl_pwr_ct= {PS_CT (pshctrl_pwr)} ;
COUNT dps_pwr_ct    = {PS_CT (dps_pwr)    } ;
COUNT pat_pwr_ct    = {PS_CT (pat_pwr)    } ;
COUNT fmt_pwr_ct    = {PS_CT (fmt_pwr)    } ;
COUNT hms_th_pwr_ct = {PS_CT (hms_th_pwr) } ;
COUNT sms_pwr_ct    = {PS_CT (sms_pwr)    } ;
COUNT anaII_pwr_ct    = {PS_CT (anaII_pwr)    } ;

#endif

/*************************************************************************************
 *      SYSTEM TABLE
 *************************************************************************************
 *
 * Note that the entries in the following table must be listed in ascending order of
 * rev since the last entry with the correct type will be used when the rev being
 * searched for is not found.
 *
 *   rev,     type,             pwr_lines,     bp,             board_ct,              boards,             psctrl_ct,          ps,          ps_ct,             ps
 */
        
static CRATE_INFO crate_info_table [] =
    {
    {REV_A,   CRATE_TC,         &tc_lines,     tc_a_config,         BD_CT(tc_a_config),         &tc_a_config[1],        PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(tc_pwr),         tc_pwr    },
    {REV_B,   CRATE_TC,         &tc_lines,     tc_b_config,         BD_CT(tc_b_config),         &tc_b_config[1],        PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(tc_pwr),         tc_pwr    },
    {REV_A,   CRATE_TC_2,       &tc_lines,     tc_2_config,         BD_CT(tc_2_config),         &tc_2_config[1],        0,                  0,           0,                     0    },
    {REV_A,   CRATE_FUSION_VME, &vme_lines,    vme_config,          BD_CT(vme_config),          &vme_config[1],         0,                  0,           0,                     0    },
    {REV_A,   CRATE_ANALOG,     &ana_lines,    ana_a_config,        BD_CT(ana_a_config),        &ana_a_config[1],       PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(ana_pwr),        ana_pwr   },
    {REV_B,   CRATE_ANALOG,     &ana_lines,    ana_b_config,        BD_CT(ana_b_config),        &ana_b_config[1],       PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(ana_pwr),        ana_pwr   },
    {REV_C,   CRATE_ANALOG,     &ana_lines,    ana_b_config,        BD_CT(ana_b_config),        &ana_b_config[1],       PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(ana_pwr),        ana_pwr   },
    {REV_A,   CRATE_PIN,        &pin_lines,    pin_a_config,        BD_CT(pin_a_config),        &pin_a_config[1],       PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(pin_pwr),        pin_pwr   },
    {REV_B,   CRATE_PIN,        &pin_lines,    pin_b_config,        BD_CT(pin_b_config),        &pin_b_config[1],       PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(pin_pwr),        pin_pwr   },
    {REV_C,   CRATE_PIN,        &pin_lines,    pin_b_config,        BD_CT(pin_b_config),        &pin_b_config[1],       PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(pin_pwr),        pin_pwr   },
    {REV_A,   CRATE_AP_96PIN,   &pin_lines,    pin_96_config,       BD_CT(pin_96_config),       &pin_96_config[1],      PS_CT(psctrl_pwr),  psctrl_pwr,  0,                     0         },
    //{REV_A,   CRATE_TH,         0,             th_a_config,         BD_CT(th_a_config),         &th_a_config[1],        0,                  0,           PS_CT(th_pwr),         th_pwr    },
    //{REV_B,   CRATE_TH,         0,             th_b_config,         BD_CT(th_b_config),         &th_a_config[1],        0,                  0,           PS_CT(th_pwr),         th_pwr    },
    //{REV_C,   CRATE_TH,         0,             th_b_config,         BD_CT(th_b_config),         &th_a_config[1],        0,                  0,           PS_CT(th_pwr),         th_pwr    },
    //{REV_A,   CRATE_TH_96,      0,             th_96_config,        BD_CT(th_96_config),        &th_96_config[1],       0,                  0,           PS_CT(th_pwr),         th_pwr    },
    //{REV_B,   CRATE_TH_96,      0,             th_96_config,        BD_CT(th_96_config),        &th_96_config[1],       0,                  0,           PS_CT(th_pwr),         th_pwr    },
    //{REV_C,   CRATE_TH_96,      0,             th_96_config,        BD_CT(th_96_config),        &th_96_config[1],       0,                  0,           PS_CT(th_pwr),         th_pwr    },
    {REV_A,   CRATE_DPS,        &dps_lines,    dps_config,          BD_CT(dps_config),          &dps_config[1],         PS_CT(psctrl_pwr),  psctrl_pwr,  0,                     0         },
    {REV_B,   CRATE_DPS,        &dps_lines,    dps_config,          BD_CT(dps_config),          &dps_config[1],         PS_CT(psctrl_pwr),  psctrl_pwr,  0,                     0         },
    //{REV_A,   CRATE_PAT,        &pat_lines,    pat_config,          BD_CT(pat_config),          &pat_config[1],         0,                  0,           0,                     0         },
    //{REV_B,   CRATE_PAT,        &pat_lines,    pat_config,          BD_CT(pat_config),          &pat_config[1],         0,                  0,           0,                     0         },
    //{REV_A,   CRATE_FMT,        &fmt_lines,    fmt_config,          BD_CT(fmt_config),          &fmt_config[1],         0,                  0,           0,                     0         },
    //{REV_B,   CRATE_FMT,        &fmt_lines,    fmt_config,          BD_CT(fmt_config),          &fmt_config[1],         0,                  0,           0,                     0         },
    //{REV_A,   CRATE_FMT_W_CDM,  &fmt_lines,    fmt_wcd_config,      BD_CT(fmt_wcd_config),      &fmt_wcd_config[1],     0,                  0,           0,                     0         },
    //{REV_A,   CRATE_FMT_PLUS,   &fmt_lines,    fmt_plus_config,     BD_CT(fmt_plus_config),     &fmt_plus_config[1],    0,                  0,           0,                     0         },
    {REV_A,   CRATE_RF,         &rf_lines,     rf_config,           BD_CT(rf_config),           &rf_config[1],          PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT( rf_pwr),        rf_pwr    },

    //{REV_01,  CRATE_TH_SM,      &sm_th_lines,  sm_th_1_config,      BD_CT(sm_th_1_config),      &sm_th_1_config[1],     PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sm_th_pwr),      sm_th_pwr },
    //{REV_A,   CRATE_TH_SM,      &sm_th_lines,  sm_th_a_config,      BD_CT(sm_th_a_config),      &sm_th_a_config[1],     PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sm_th_pwr),      sm_th_pwr },

    //{REV_A,   CRATE_TH_48_HMS,  &hms_th_lines, hms_th_48_config,    BD_CT(hms_th_48_config),    &hms_th_48_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    //{REV_A,   CRATE_TH_72_HMS,  &hms_th_lines, hms_th_72_config,    BD_CT(hms_th_72_config),    &hms_th_72_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    //{REV_A,   CRATE_TH_96_HMS,  0,             hms_th_96_config,    BD_CT(hms_th_96_config),    &hms_th_96_config[1],   0,                  0,           PS_CT(th_pwr),         th_pwr    },
    //{REV_A,   CRATE_TH_64_HMS,  &hms_th_lines, hms_th_64_config,    BD_CT(hms_th_64_config),    &hms_th_64_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},

    //{REV_A,   CRATE_TH_HPC,     &sm_th_lines,  hpc_th_288_config,   BD_CT(hpc_th_288_config),   &hpc_th_288_config[1],  PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sm_th_pwr),      sm_th_pwr },
    //{REV_A,   CRATE_TH_HPC_240, &sm_th_lines,  hpc_th_240_config,   BD_CT(hpc_th_240_config),   &hpc_th_240_config[1],  PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sm_th_pwr),      sm_th_pwr },
    {REV_A,   CRATE_OPTION,     &option_lines, option_config,       BD_CT(option_config),       &option_config[1],      PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT( option_pwr),    option_pwr },
    //{REV_A,   CRATE_TH_AC_160,  &sm_th_lines,  sm_th_160_config,    BD_CT(sm_th_160_config),    &sm_th_160_config[1],   PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sm_th_160_pwr),  sm_th_160_pwr },
    {REV_A,   CRATE_SCANA,      &ana_lines,    scana_config,        BD_CT(scana_config),        &scana_config[1],       PS_CT(psctrl_pwr),  psctrl_pwr,  0,                     0 },
    //{REV_A,   CRATE_SBD_DIG_16, &pat_lines,    sbdig_16_config,     BD_CT(sbdig_16_config),     &sbdig_16_config[1],    PS_CT(psctrl_pwr),  psctrl_pwr,  0,                     0 },
    //{REV_A,   CRATE_SBD_DIG_32, &pat_lines,    sbdig_32_config,     BD_CT(sbdig_32_config),     &sbdig_32_config[1],    PS_CT(psctrl_pwr),  psctrl_pwr,  0,                     0 },
    {REV_A,   CRATE_SMS,        &sms_lines,    sms_config,          BD_CT(sms_config),          &sms_config[1],         PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sms_pwr),        sms_pwr   },           

    {REV_A,   CRATE_SCANAII,    &anaII_lines,  scanaII_config,      BD_CT(scanaII_config),      &scanaII_config[1],     PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(anaII_pwr),        anaII_pwr   },           

    //{REV_A,   CRATE_TH_HT_48_BC,  &hms_th_lines, th_ht_48_bc_config,    BD_CT(th_ht_48_bc_config),    &th_ht_48_bc_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    //{REV_A,   CRATE_TH_HT_72_BC,  &hms_th_lines, th_ht_72_bc_config,    BD_CT(th_ht_72_bc_config),    &th_ht_72_bc_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    //{REV_A,   CRATE_TH_HT_96_BC,  &hms_th_lines, th_ht_96_bc_config,    BD_CT(th_ht_96_bc_config),    &th_ht_96_bc_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},

    //{REV_A,   CRATE_TH_HT_64_BC,  &hms_th_lines, th_ht_64_bc_config,    BD_CT(th_ht_64_bc_config),    &th_ht_64_bc_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    
    //{REV_A,   CRATE_TH_AC_96_BC,  &sm_th_lines,  th_sm_ac96_bc_config,  BD_CT(th_sm_ac96_bc_config),  &th_sm_ac96_bc_config[1], PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sm_th_pwr),      sm_th_pwr },
    //{REV_A,   CRATE_TH_AC_160_BC, &sm_th_lines,  th_sm_ac160_bc_config, BD_CT(th_sm_ac160_bc_config), &th_sm_ac160_bc_config[1],PS_CT(psctrl_pwr),  psctrl_pwr,  PS_CT(sm_th_160_pwr),  sm_th_160_pwr },
    //{REV_A,   CRATE_TH_CS_24_04,  &hms_th_lines, cs_th_24_04_config,    BD_CT(cs_th_24_04_config),    &cs_th_24_04_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    //{REV_A,   CRATE_TH_CS_24_16,  &hms_th_lines, cs_th_24_16_config,    BD_CT(cs_th_24_16_config),    &cs_th_24_16_config[1],   PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF,          &hf_th_lines,  hf_th_config,            BD_CT(hf_th_config),            &hf_th_config[1],           PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_PROTO_HF,    &hf_th_lines,  hf_th_proto_config,      BD_CT(hf_th_proto_config),      &hf_th_proto_config[1],     PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF_VMS,      &hf_th_lines,  hf_th_vms_config,        BD_CT(hf_th_vms_config),        &hf_th_vms_config[1],       PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_PROTO_HF_VMS,&hf_th_lines,  hf_th_proto_vms_config,  BD_CT(hf_th_proto_vms_config),  &hf_th_proto_vms_config[1], PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF_VX4,      &hf_th_lines,  hf_th_vx4_config,        BD_CT(hf_th_vx4_config),        &hf_th_vx4_config[1],       PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF_VX4_2,    &hf_th_lines,  hf_th_vx4_2_config,      BD_CT(hf_th_vx4_2_config),      &hf_th_vx4_2_config[1],    PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF_VX5,      &hf_th_lines,  hf_th_vx5_config,        BD_CT(hf_th_vx5_config),        &hf_th_vx5_config[1],       PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF_16_MOD,   &hf_th_lines,  hf_th_16_mod_config,     BD_CT(hf_th_16_mod_config),     &hf_th_16_mod_config[1],    PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF_VX6,      &hf_th_lines,  hf_th_vx6_config,        BD_CT(hf_th_vx6_config),        &hf_th_vx6_config[1],       PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {REV_A,   CRATE_TH_HF_VX5_EPC,  &hf_th_lines,  hf_th_vx5_epc_config,    BD_CT(hf_th_vx5_epc_config),    &hf_th_vx5_epc_config[1],       PS_CT(pshctrl_pwr), pshctrl_pwr, PS_CT(hms_th_pwr),     hms_th_pwr},
    {0,       CRATE_L2L_COOLER,     &cool_lines,   0,                       0,                              0,                          0,                  0,           0,                     0    },
    //VX250 digital
    {0,       CRATE_DIG0,           &dig0_lines,   hf_dig0_config,          BD_CT(hf_dig0_config),          &hf_dig0_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG1,           &dig1_lines,   hf_dig1_config,          BD_CT(hf_dig1_config),          &hf_dig1_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG2,           &dig2_lines,   hf_dig2_config,          BD_CT(hf_dig2_config),          &hf_dig2_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG3,           &dig3_lines,   hf_dig3_config,          BD_CT(hf_dig3_config),          &hf_dig3_config[1],         0,                  0,           0,                     0    },
    //VX125 digita
    {0,       CRATE_DIG4,           &dig0_lines,   hf_dig0_config,          BD_CT(hf_dig0_config),          &hf_dig0_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG5,           &dig1_lines,   hf_dig1_config,          BD_CT(hf_dig1_config),          &hf_dig1_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG6,           &dig2_lines,   hf_dig2_config,          BD_CT(hf_dig2_config),          &hf_dig2_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG7,           &dig3_lines,   hf_dig3_config,          BD_CT(hf_dig3_config),          &hf_dig3_config[1],         0,                  0,           0,                     0    },
    //VX500 digital
    {0,       CRATE_DIG8,           &dig0_lines,   hf_dig0_config,          BD_CT(hf_dig0_config),          &hf_dig0_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG9,           &dig1_lines,   hf_dig1_config,          BD_CT(hf_dig1_config),          &hf_dig1_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG10,          &dig2_lines,   hf_dig2_config,          BD_CT(hf_dig2_config),          &hf_dig2_config[1],         0,                  0,           0,                     0    },
    {0,       CRATE_DIG11,          &dig3_lines,   hf_dig3_config,          BD_CT(hf_dig3_config),          &hf_dig3_config[1],         0,                  0,           0,                     0    },
    {REV_A,   CRATE_GPIB_OP,        0,             gpib_config,             BD_CT(gpib_config),             &gpib_config[1],            0,                  0,           0,                     0    },   
    {0,       CRATE_HSS_BUS  ,      NULL,          NULL,                    BD_CT(hss_bus_config ),         &hss_bus_config [0],        0,                  0,           0,                     0    },       
    } ;

CRATE_INFO *crate_info_tab = &crate_info_table[0];
     COUNT info_tab_ct = {sizeof(crate_info_table)/sizeof(CRATE_INFO)} ;

/***********************************************************************************
 *
 *   User slot table
 *
 *   This table is used when a board is about to fail the regular powerup checks.  
 *   This table determines if it is a user slot and moves onto other checks if so.
 */
#define TH_BD_CT(x)   (sizeof (x)/sizeof (WORD))

//static WORD hit_user_slots [] = { SLOT_P8, SLOT_P9, SLOT_P10, SLOT_P17, SLOT_P18, SLOT_P19, SLOT_P20, SLOT_P30, SLOT_P37, SLOT_P38, SLOT_P39, SLOT_P40 };
//static WORD ht_user_slots  [] = { SLOT_P8, SLOT_P9, SLOT_P10, SLOT_P17, SLOT_P18, SLOT_P19, SLOT_P20, SLOT_P30, SLOT_P37, SLOT_P38, SLOT_P39, SLOT_P40 };
//static WORD cs_user_slots  [] = { SLOT_P8, SLOT_P9 };
//static WORD ac_user_slots  [] = { SLOT_P1, SLOT_P2, SLOT_P19, SLOT_P20, SLOT_P45, SLOT_P46, SLOT_P63, SLOT_P64 };
static WORD hf_user_slots  [] = { SLOT_JA06, SLOT_JA07, SLOT_JA08, SLOT_JA09,
                                   SLOT_JA10, SLOT_JA11, SLOT_JA12, SLOT_JA13,
                                   SLOT_JA24, SLOT_JA25, SLOT_JA26, SLOT_JA27,
                                   SLOT_JA28, SLOT_JA29, SLOT_JA30, SLOT_JA31,
                                   SLOT_JA32, SLOT_JA33, SLOT_JA34, SLOT_JA35 };  

static TH_USER_SLOT_DATA user_slots [] =
    {
    /*  bkpln_id,              var_min, var_max,  num_slots,                      user_slots    */
                                                                
        //{ TYPE_TH_CRATE,             0,   255,     TH_BD_CT(hit_user_slots ),      hit_user_slots  },
        //{ TYPE_TH_96_CRATE,          0,   255,     TH_BD_CT(hit_user_slots ),      hit_user_slots  },
                                                                                                 
        //{ TYPE_TH_SMHT_48_CRATE,     0,   1,       TH_BD_CT(ht_user_slots  ),      ht_user_slots   },
        //{ TYPE_TH_SMHT_72_CRATE,     2,   2,       TH_BD_CT(ht_user_slots  ),      ht_user_slots   },
        //{ TYPE_TH_SMHT_96_CRATE,     3,   255,     TH_BD_CT(ht_user_slots  ),      ht_user_slots   },
                                                                                                 
        //{ TYPE_TH_SM_CRATE,          0,   255,     TH_BD_CT(ac_user_slots  ),      ac_user_slots   },
        //{ TYPE_TH_AC_160_CRATE,      0,   255,     TH_BD_CT(ac_user_slots  ),      ac_user_slots   },
                                                                                                 
        //{ TYPE_TH_CS_24_04_CRATE,    0,    1,      TH_BD_CT(cs_user_slots  ),      cs_user_slots   },
        //{ TYPE_TH_CS_24_16_CRATE,    2,    255,    TH_BD_CT(cs_user_slots  ),      cs_user_slots   },

       { TYPE_TH_FUSION_HF_CRATE,   0,    255,    TH_BD_CT(hf_user_slots  ),      hf_user_slots   }
       
    };
        
 TH_USER_SLOT_DATA *user_slot_tab = &user_slots [0];
 COUNT             user_slot_ct   = {sizeof(user_slots)/sizeof(TH_USER_SLOT_DATA)};
