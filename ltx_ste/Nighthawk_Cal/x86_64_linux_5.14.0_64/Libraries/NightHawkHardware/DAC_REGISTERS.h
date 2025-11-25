

unsigned  SPI_WRITE = 0;
unsigned  SPI_READ  = 1;
unsigned  TEST_ADD = 0x1B;
unsigned  PAGE_ADDRESS =  0x1F;
unsigned  PAGE_DATA_DEF_VAL =  0x00;
unsigned  PAGE_DATA_H00 =  0x00;
unsigned  PAGE_DATA_H01 =  0x01;
unsigned  PAGE_DATA_H0A =  0x0A;

// ** PAGE 00 *****************************************
unsigned  COMMON_ADD=  0x00;
unsigned  TXCFG_ADD=  0x01;
unsigned  PLLCFG_ADD=  0x02;
unsigned  FREQNCO_LSB_ADD=  0x03;
unsigned  FREQNCO_LISB_ADD=  0x04;
unsigned  FREQNCO_UISB_ADD=  0x05;
unsigned  FREQNCO_MSB_ADD=  0x06;
unsigned  PHINCO_LSB_ADD=  0x07;
unsigned  PHINCO_MSB_ADD=  0x08;
// start DAC1627
unsigned  FREQNCO_B0 = 0x04;
unsigned  FREQNCO_B1 = 0x05;
unsigned  FREQNCO_B2 = 0x06;
unsigned  FREQNCO_B3 = 0x07;
unsigned  FREQNCO_B4 = 0x08;
// end DAC1627
unsigned  PH_CORR_CTL0_ADD=  0x09;
unsigned  PH_CORR_CTL1_ADD=  0x0A;
unsigned  DAC_A_DGAIN_LSB_ADD=  0x0B;
unsigned  DAC_A_DGAIN_MSB_ADD=  0x0C;
unsigned  DAC_B_DGAIN_LSB_ADD=  0x0D;
unsigned  DAC_B_DGAIN_MSB_ADD=  0x0E;

unsigned  DAC_OUT_CTRL_ADD=  0x0F;
unsigned  DAC_CLIPPING_ADD=  0x10;
unsigned  DAC_A_OFFSET_LSB_ADD=  0x11;
unsigned  DAC_A_OFFSET_MSB_ADD=  0x12;
unsigned  DAC_B_OFFSET_LSB_ADD=  0x13;
unsigned  DAC_B_OFFSET_MSB_ADD=  0x14;
unsigned  DAC_A_GAIN1_ADD=  0x17;
unsigned  DAC_A_GAIN2_ADD=  0x18;
unsigned  DAC_B_GAIN1_ADD=  0x19;
unsigned  DAC_B_GAIN2_ADD=  0x1A;
unsigned  DAC_A_AUX_MSB_ADD=  0x1B;
unsigned  DAC_A_AUX_LSB_ADD=  0x1C;
unsigned  DAC_B_AUX_MSB_ADD=  0x1D;
unsigned  DAC_B_AUX_LSB_ADD=  0x1E;

// ** PAGE 01 *****************************************
unsigned  MDS_MAIN_ADD=  0x00;
unsigned  MDS_WIN_PERIOD_A_ADD=  0x01;
unsigned  MDS_WIN_PERIOD_B_ADD=  0x02;
unsigned  MDS_MISCCNTRL0_ADD=  0x03;
unsigned  MDS_MAN_ADJUSTDLY_ADD=  0x04;
unsigned  MDS_AUTO_CYCLES_ADD=  0x05;
unsigned  MDS_MISCCNTRL1_ADD=  0x06;
unsigned  MDS_OFFSET_DLY_ADD=  0x07;
unsigned  MDS_ADJDELAY_ADD=  0x08;
unsigned  MDS_STATUS0_ADD=  0x09;
unsigned  MDS_STATUS1_ADD=  0x0A;
unsigned  DAC_CURRENT_0_ADD=  0x0F;
unsigned  DAC_CURRENT_1_ADD=  0x10;
unsigned  DAC_CURRENT_2_ADD=  0x11;
unsigned  DAC_CURRENT_3_ADD=  0x12;
unsigned  DAC_CURRENT_4_ADD=  0x13;
unsigned  DAC_CURRENT_5_ADD=  0x14;
unsigned  DAC_CURRENT_6_ADD=  0x15;
unsigned  DAC_CURRENT_7_ADD=  0x16;
unsigned  DAC_pon_sleep =  0x16;
unsigned  DAC_TEST_8_ADD=  0x17;

//** Page 0A ****************************************
unsigned  MAIN_CNTRL_ADD=  0x00;
unsigned  MAN_LDCLKDEL_ADD=  0x01;
unsigned  RST_EXT_LDCLK_ADD=  0x04;
unsigned  RST_EXT_DCLK_ADD=  0x05;
unsigned  DCMSU_PREDIV_ADD=  0x06;
unsigned  LD_POL_LSB_ADD=  0x08;
unsigned  LD_POL_MSB_ADD=  0x09;
unsigned  LD_CNTRL_ADD=  0x0A;
unsigned  MISC_CNTRL_ADD=  0x0B;
unsigned  I_DC_LVL_LSB_ADD=  0x0C;
unsigned  I_DC_LVL_MSB_ADD=  0x0D;
unsigned  Q_DC_LVL_LSB_ADD=  0x0E;
unsigned  Q_DC_LVL_MSB_ADD=  0x0F;
unsigned  DAC_VERSION_ADD=  0x1C;
unsigned  DIG_VERSION_ADD=  0x1D;
unsigned  LD_VERSION_ADD=  0x1E;
unsigned  DBG_MISC_ADD=  0x13;

unsigned IO_SELECT_2_ADD=  0x12;
unsigned IO_SELECT_0_ADD=  0x10;
unsigned IO_SELECT_1_ADD=  0x11;


unsigned  COMMON_DEF_VAL=  0x87;

unsigned  TXCFG_DEF_VAL=  0x01;
unsigned  PLLCFG_DEF_VAL=  0x21;
unsigned  FREQNCO_LSB_DEF_VAL=  0x66;
unsigned  FREQNCO_LISB_DEF_VAL=  0x66;
unsigned  FREQNCO_UISB_DEF_VAL=  0x66;
unsigned  FREQNCO_MSB_DEF_VAL=  0x26;
unsigned  PHINCO_LSB_DEF_VAL=  0x00;
unsigned  PHINCO_MSB_DEF_VAL=  0x00;
unsigned  PH_CORR_CTL0_DEF_VAL=  0x00;
unsigned  PH_CORR_CTL1_DEF_VAL=  0x00;
unsigned  DAC_A_DGAIN_LSB_DEF_VAL=  0xD4;
unsigned  DAC_A_DGAIN_MSB_DEF_VAL=  0x02;
unsigned  DAC_B_DGAIN_LSB_DEF_VAL=  0xD4;
unsigned  DAC_B_DGAIN_MSB_DEF_VAL=  0x02;

unsigned  DAC_OUT_CTRL_DEF_VAL=  0x00;
unsigned  DAC_CLIPPING_DEF_VAL=  0xFF;
unsigned  DAC_A_OFFSET_LSB_DEF_VAL=  0x00;
unsigned  DAC_A_OFFSET_MSB_DEF_VAL=  0x00;
unsigned  DAC_B_OFFSET_LSB_DEF_VAL=  0x00;
unsigned  DAC_B_OFFSET_MSB_DEF_VAL=  0x00;
unsigned  DAC_A_GAIN1_DEF_VAL=  0x40;
unsigned  DAC_A_GAIN2_DEF_VAL=  0x80;
unsigned  DAC_B_GAIN1_DEF_VAL=  0x40;
unsigned  DAC_B_GAIN2_DEF_VAL=  0x80;
unsigned  DAC_A_AUX_MSB_DEF_VAL=  0x80;
unsigned  DAC_A_AUX_LSB_DEF_VAL=  0x80;
unsigned  DAC_B_AUX_MSB_DEF_VAL=  0x80;
unsigned  DAC_B_AUX_LSB_DEF_VAL=  0x80;

unsigned  MDS_MAIN_DEF_VAL=  0x04;
unsigned  MDS_WIN_PERIOD_A_DEF_VAL=  0x80;
unsigned  MDS_WIN_PERIOD_B_DEF_VAL=  0x40;
unsigned  MDS_MISCCNTRL0_DEF_VAL=  0x10;
unsigned  MDS_MAN_ADJUSTDLY_DEF_VAL=  0x40;
unsigned  MDS_AUTO_CYCLES_DEF_VAL=  0x80;
unsigned  MDS_MISCCNTRL1_DEF_VAL=  0x0F;
unsigned  MDS_OFFSET_DLY_DEF_VAL=  0x00;
unsigned  MDS_ADJDELAY_DEF_VAL=  0x00;

// default value undefined set to 00!!
unsigned  MDS_STATUS0_DEF_VAL=  0x00;
unsigned  MDS_STATUS1_DEF_VAL=  0x00;

unsigned  DAC_CURRENT_0_DEF_VAL=  0x03;
unsigned  DAC_CURRENT_1_DEF_VAL=  0x03;
unsigned  DAC_CURRENT_2_DEF_VAL=  0x03;
unsigned  DAC_CURRENT_3_DEF_VAL=  0x03;
unsigned  DAC_CURRENT_4_DEF_VAL=  0x03;
unsigned  DAC_CURRENT_5_DEF_VAL=  0x03;
unsigned  DAC_CURRENT_6_DEF_VAL=  0x03;
unsigned  DAC_CURRENT_7_DEF_VAL=  0xBB;
unsigned  DAC_CURRENT_8_DEF_VAL=  0x02;
unsigned  MAIN_CNTRL_DEF_VAL=  0x03;
unsigned  MAN_LDCLKDEL_DEF_VAL=  0x00;
unsigned  RST_EXT_LDCLK_DEF_VAL=  0x3F;
unsigned  RST_EXT_DCLK_DEF_VAL=  0x20;
unsigned  DCMSU_PREDIV_DEF_VAL=  0x1E;
unsigned  LD_POL_LSB_DEF_VAL=  0x00;
unsigned  LD_POL_MSB_DEF_VAL=  0x00;
unsigned  LD_CNTRL_DEF_VAL=  0x03;
unsigned  MISC_CNTRL_DEF_VAL=  0x00;
unsigned  I_DC_LVL_LSB_DEF_VAL=  0x00;
unsigned  I_DC_LVL_MSB_DEF_VAL=  0x20;
unsigned  Q_DC_LVL_LSB_DEF_VAL=  0x00;
unsigned  Q_DC_LVL_MSB_DEF_VAL=  0x20;
unsigned  DAC_VERSION_DEF_VAL=  0x01;
unsigned  DIG_VERSION_DEF_VAL=  0x01;
unsigned  LD_VERSION_DEF_VAL=  0x01;

unsigned  AUX_A_PD = 1; // means AUX A power down, 1  meands power on
unsigned  AUX_B_PD = 1; // means AUX A power down, 1  meands power on

// Values for test modes
unsigned TEST_DATA = 0xAA;

//->> page 00
unsigned  COMM_x4   = 0x4;   // 4wspi , norst, 2comp coding , pd disabled , bandgap pd disabled
unsigned  COMM_x5   = 0x5;   // 4wspi , norst, 2comp coding , pd disabled , int bandgap off
unsigned  COMM_x6   = 0x6;   // 4wspi , norst, 2comp coding , all circ off , bandgap pd disabled
unsigned  COMM_x7   = 0x7;   // 4wspi , norst, 2comp coding , all circ off , int bandgap off
unsigned  COMM_x87  = 0x87;  // 3wspi , norst, 2comp coding , all circ off , int bandgap off
unsigned  COMM_3W_RST_7_xC7  = 0xC7;  // 3wspi , rst, 2comp coding , all circ off , int bandgap off


unsigned  TXCFG_x86 = 0x86; // NCO en, lp NCO dis, inv_sin_sel dis, pos uSSB , 4x
unsigned  TXCFG_x8A = 0x8A; // bench mode

unsigned  FREQNCO_LSB_x55 = 0x55;
unsigned  FREQNCO_LSB_xE3 = 0xE3;

unsigned  FREQNCO_LISB_x55 = 0x55;
unsigned  FREQNCO_LISB_x38 = 0x38;

unsigned  FREQNCO_UISB_x55 = 0x55;
unsigned  FREQNCO_UISB_x2B = 0x2B;

unsigned  FREQNCO_MSB_x35 = 0x35;
unsigned  FREQNCO_MSB_x2E = 0x2E;


unsigned  PH_CORR_CTL1_x12 = 0x12;
unsigned  DAC_CLIPPING_xF0 = 0xF0;

unsigned  PLLCFG_xA8 =  0xA8; //ext CLK, test buf pd , PLL/CKGEN ena , PLL div x4 , 0deg , PLL osc ou pd
unsigned  DAC_OUT_CTRL_x2 =  0x2; // adgain dis, bdgain dis, -3dB gain , clip cntr dis
unsigned  DAC_A_AUX_LSB_x00 =  0x0; // ?? spec says output off!! 0 means on!! A AUX out on  , value[1:0] 00
unsigned  DAC_B_AUX_LSB_x00 =  0x0; // ?? spec says output off!! 0 means on!! B AUX out on  , value[1:0] 00

//->> page 01
unsigned  MDS_MAIN_x3    =  0x3; // MDS mode to master and enable
unsigned  DAC_TEST_8_x00 =  0x0; // PLL_DIG_delay value descripion??
unsigned  DAC_TEST_8_x7 =  0x7; //

//->> page A
unsigned  MAIN_CNTRL_x00 =  0x0; // LD on, PD cntl dcmsu , CAL cntrl dcmsu, rst dclk dis , rst lclk dis
unsigned  MAIN_CNTRL_x1C =  0x1C;
unsigned  DCMSU_PREDIV_x0E =  0x0E; // div val 14
unsigned  LD_CNTRL_x30 =  0x30; // sel en LDVS en 1 , word sw norm, ldap sw norm , iq form fold , edge falling
unsigned  LD_CNTRL_x32 =  0x32;
unsigned  MISC_CNTRL_x1 = 0x1;
unsigned  MISC_CNTRL_x29 = 0x29;  // SR no act , I dc lvl , Q dc lvl ,  , cdi ^4
unsigned  RST_EXT_LCLK_ADD = 0x04;

unsigned  I_DC_LVL_LSB_xFF = 0xFF;  //
unsigned  I_DC_LVL_MSB_xFF = 0xFF ; //
unsigned  Q_DC_LVL_LSB_xFF = 0xFF;  //
unsigned  Q_DC_LVL_MSB_xFF = 0xFF;  //
unsigned  LD_CNTRL_C0 = 0xC0;  //
unsigned  LD_CNTRL_C1 = 0xC1;  //
unsigned  LD_CNTRL_B0 = 0xC1;  //
unsigned  IO_SELECT_2_CC = 0xCC;  //
unsigned  IO_SELECT_C1 = 0xC1;  //  IO0/1 low output
unsigned  IO_SELECT_C2 = 0xC2;  // IO0/1 high output
unsigned  IO_SELECT_B0 = 0xC2;  // IO0/1 input


//JAMES VALUES


