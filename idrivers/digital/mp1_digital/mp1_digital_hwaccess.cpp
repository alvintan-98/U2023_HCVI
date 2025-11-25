#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"

#include "mp1_digital_hwaccess.h"
#include "registers/PHX_MP1.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

void MP_DigitalHwAccess::setDriveMode(Core::Register &reg, DIGITAL_DRV_MODE drvMode) const
{
  switch (drvMode) {
  case DIGITAL_DRV_MODE_PATTERN:
    // Data path control
    reg.write(PE_CH_DA_PATH_CTL, 
      PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE  |
        PE_CH_DA_PATH_CTL_SEL_PAT_DA     // synch data path(write 1)
    );

    // Enable path control
    reg.write(PE_CH_EN_PATH_CTL,
      PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE |
        PE_CH_EN_PATH_CTL_SEL_SYNC_EN  | // synch central channel enable(write 1) ????
      PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE  |
        PE_CH_EN_PATH_CTL_SEL_PAT_EN     // synch enable path(write 1)     
    );

    // pin direction - Input
    reg.write(DUT_PIN_CFG, 0x0);

    break;
  case DIGITAL_DRV_MODE_LOW:
    // Data path control
    reg.write(PE_CH_DA_PATH_CTL,
      PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE	| // diag channel data(write 0)
      PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE   | // asynch data path(write 0)
      PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE   | // diag enable path(write 0)
      PE_CH_DA_PATH_CTL_SP_D_WE           // drive data low (write 0)
    );

    // Enable path control
    reg.write(PE_CH_EN_PATH_CTL,
      PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE | // asynch channel enable(write 0)
      PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE   | // asynch enable path(write 0)
      PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE  | // diag enable path(write 0)
      PE_CH_EN_PATH_CTL_SP_EN_WE        |
        PE_CH_EN_PATH_CTL_SP_EN           //drive data(low/high) enable(write 1)
    );

    // pin direction - Input
    reg.write(PHX_MP1::SEG1::PAT::DUT_PIN_CFG, 0x0);
    break;
  case DIGITAL_DRV_MODE_HIGH:
    // Data path control
    reg.write(PE_CH_DA_PATH_CTL,
      PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE | // diag channel data(write 0)
      PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE   | // asynch data path(write 0)
      PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE   | // diag enable path(write 0)
      PE_CH_DA_PATH_CTL_SP_D_WE         |
        PE_CH_DA_PATH_CTL_SP_D            // drive data high (write 1)
    );

    // Enable path control
    reg.write(PE_CH_EN_PATH_CTL,
      PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE	| // asynch channel enable(write 0)
      PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE   | // asynch enable path(write 0)
      PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE  | // diag enable path(write 0)
      PE_CH_EN_PATH_CTL_SP_EN_WE        |
        PE_CH_EN_PATH_CTL_SP_EN           // drive data(low/high) enable(write 1)
    );

    // pin direction - Input
    reg.write(DUT_PIN_CFG, 0x0);
    break;
  case DIGITAL_DRV_MODE_ON:
    reg.write(PE_CH_DA_PATH_CTL, 
      PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE  |
        PE_CH_DA_PATH_CTL_SEL_PAT_DA     // synch data path(write 1)
    );
    // Enable path control
    reg.write(PE_CH_EN_PATH_CTL,
      PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE  | // asynch channel enable(write 0)
      PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE    | // asynch enable path(write 0)
      PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE   | // diag enable path(write 0)
      PE_CH_EN_PATH_CTL_SP_EN_WE         |
        PE_CH_EN_PATH_CTL_SP_EN            // enable drive data(write 1)
    );

    //pin direction - Input
    reg.write(DUT_PIN_CFG, 0x0);
    break;
  case DIGITAL_DRV_MODE_OFF:
    // Enable path control
    reg.write(PE_CH_EN_PATH_CTL,
      PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE  | // asynch channel enable(write 0)
      PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE    | // asynch enable path(write 0)
      PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE   | // diag enable path(write 0)
      PE_CH_EN_PATH_CTL_SP_EN_WE           // disable drive data(write 0)
    );

    //pin direction - Output
    reg.write(DUT_PIN_CFG, 0x1);
    break;
  default:
    break;
  }
}

void MP_DigitalHwAccess::getDriveMode(unsigned int regEnPath, unsigned int regDaPath, DIGITAL_DRV_MODE & drvMode)
{
  if (regEnPath & PE_CH_EN_PATH_CTL_SEL_PAT_EN  &&
      //regEnPath & PE_CH_EN_PATH_CTL_SEL_SYNC_EN &&
      regDaPath & PE_CH_DA_PATH_CTL_SEL_PAT_DA) { // pattern enable
    drvMode = DIGITAL_DRV_MODE_PATTERN;
  } else {
    if (!(regEnPath & PE_CH_EN_PATH_CTL_SEL_PAT_EN) && regEnPath & PE_CH_EN_PATH_CTL_SP_EN) { // driver-enable: on, high, or low
      if (regDaPath & PE_CH_DA_PATH_CTL_SEL_PAT_DA)
        drvMode = DIGITAL_DRV_MODE_ON;
      else if (regDaPath & PE_CH_DA_PATH_CTL_SP_D)
        drvMode = DIGITAL_DRV_MODE_HIGH;
      else
        drvMode = DIGITAL_DRV_MODE_LOW;
    } else { // driver-off
      drvMode = DIGITAL_DRV_MODE_OFF;
    }
  }
}

void MP_DigitalHwAccess::setLoadMode(Core::Register &reg, DIGITAL_LOAD_MODE loadMode) const
{
  switch (loadMode) {
  case DIGITAL_LD_MODE_VTT:
    // Data path control
    reg.write(PE_CH_DA_PATH_CTL,
      PE_CH_DA_PATH_CTL_HIZ_MD_WE |
      PE_CH_DA_PATH_CTL_HIZ_MD      // VTT mode - 50 Ohm termination(write 1)
    );
    break;
  case DIGITAL_LD_MODE_OFF:
    // Data path control
    reg.write(PE_CH_DA_PATH_CTL,
      PE_CH_DA_PATH_CTL_HIZ_MD_WE  // Hi_Z mode - no termination(write 0)
    );
    break;
  default:
    break;
  }
}

void MP_DigitalHwAccess::getLoadMode(unsigned int regData, DIGITAL_LOAD_MODE & loadMode)
{
  if (regData & PE_CH_DA_PATH_CTL_HIZ_MD)
    loadMode = DIGITAL_LD_MODE_VTT;
  else
    loadMode = DIGITAL_LD_MODE_OFF;
}


void MP_DigitalHwAccess::setDCLConnect(Core::Register &reg, CONNECT_STATE connectState) const
{
  if (connectState == CONNECT_ON)
  {
    reg.write(PE_DRV_CTL, PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON);
  }
  else
  {
    reg.write(PE_DRV_CTL, PE_DRV_CTL_DIG_CON_WE);
  }
}

void MP_DigitalHwAccess::setDiffMode(Core::Register &reg, DIGITAL_DIFF_MODE diffMode) const
{
  switch(diffMode)
  {
    case DIGITAL_DIFF_INPUT:
    {
      // Data path control
      reg.write(PE_CH_DA_PATH_CTL,
        PE_CH_DA_PATH_CTL_1_2_POL_WE |
          PE_CH_DA_PATH_CTL_1_2_POL    // differential driver mode (write 1)
      );
      reg.write(PE_CH_PWR_DN3,
        PE_CH_PWR_DN3_DIFF_COMP_ON_WE); // differential comparator off (write 0)
      reg.write(PE_CH_CMP_PATH_CTL,
        PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE); // single ended comparator mode (write 0)
    }
    break;
    case DIGITAL_DIFF_OUTPUT:
    {
      reg.write(PE_CH_DA_PATH_CTL,
        PE_CH_DA_PATH_CTL_1_2_POL_WE);  // differential driver mode off (write 0)
      reg.write(PE_CH_PWR_DN3,
        PE_CH_PWR_DN3_DIFF_COMP_ON_WE |
          PE_CH_PWR_DN3_DIFF_COMP_ON    // differential comparator on (write 1)
      );
      // Comparator A path control
      reg.write(PE_CH_CMP_PATH_CTL,
        PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE |
          PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC    // differential comparator mode (write 1)
      );
    }
    break;
    case DIGITAL_DIFF_BIDIRECT:
    {
      // Data path control
      reg.write(PE_CH_DA_PATH_CTL,
        PE_CH_DA_PATH_CTL_1_2_POL_WE |
          PE_CH_DA_PATH_CTL_1_2_POL    // differential driver mode (write 1)
      );
      reg.write(PE_CH_PWR_DN3,
        PE_CH_PWR_DN3_DIFF_COMP_ON_WE |
          PE_CH_PWR_DN3_DIFF_COMP_ON    // differential comparator on (write 1)
      );
      // Comparator A path control
      reg.write(PE_CH_CMP_PATH_CTL,
        PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE |
          PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC    // differential comparator mode (write 1)
      );
    }
    break;
    case DIGITAL_DIFF_NONE:
    {
      // Data path control
      reg.write(PE_CH_DA_PATH_CTL,
        PE_CH_DA_PATH_CTL_1_2_POL_WE); // differential driver mode off (write 0)
      reg.write(PE_CH_PWR_DN3,
        PE_CH_PWR_DN3_DIFF_COMP_ON_WE); // differential comparator off (write 0)
      // Comparator A path control
      reg.write(PE_CH_CMP_PATH_CTL,
        PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE); // single ended comparator mode(write 0)
    }
    break;
    default:
    break;
  }
}

void MP_DigitalHwAccess::getDiffMode(
  unsigned int regDaPath,
  unsigned int regPwrDn3,
  unsigned int regCmpPath,
  DIGITAL_DIFF_MODE & diffMode)
{
  if (regDaPath & PE_CH_DA_PATH_CTL_1_2_POL  &&
      regPwrDn3 & PE_CH_PWR_DN3_DIFF_COMP_ON &&
      regCmpPath & PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC) {
    diffMode = DIGITAL_DIFF_BIDIRECT;
  } else if (regPwrDn3 & PE_CH_PWR_DN3_DIFF_COMP_ON &&
             regCmpPath & PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC) {
    diffMode = DIGITAL_DIFF_OUTPUT;
  } else if (regDaPath & PE_CH_DA_PATH_CTL_1_2_POL) {
    diffMode = DIGITAL_DIFF_INPUT;
  } else {
    diffMode = DIGITAL_DIFF_NONE;
  }
}

void MP_DigitalHwAccess::setDriveState(
  Core::Register &reg,
  DIGITAL_DRV_STATE drvState) const
{
  switch (drvState) {
  case DIGITAL_DRV_STATE_OFF:
    // Pin state control
    reg.write(PIN_STATE, PIN_STATE_DRV_EN_WE); // driver off state (write 0)
    break;
  case DIGITAL_DRV_STATE_LOW:
    // Pin state control
    reg.write(PIN_STATE,
      PIN_STATE_DRV_EN_WE |
      PIN_STATE_DRV_EN    |
      PIN_STATE_DRV_DAT_WE  // driver low state (write 0)
    );
    break;
  case DIGITAL_DRV_STATE_HIGH:
    // Pin state control
      reg.write(PIN_STATE,
      PIN_STATE_DRV_EN_WE  |
        PIN_STATE_DRV_EN   |
      PIN_STATE_DRV_DAT_WE |
        PIN_STATE_DRV_DAT    //driver high state (write 1)
      );
    break;
  default:
    break;
  }
}

void MP_DigitalHwAccess::getDriveState(unsigned int regData, DIGITAL_DRV_STATE & drvState)
{
  if (regData & PIN_STATE_DRV_DAT && regData & PIN_STATE_DRV_EN) {
    drvState = DIGITAL_DRV_STATE_HIGH;
  } else if (regData & PIN_STATE_DRV_EN) {
    drvState = DIGITAL_DRV_STATE_LOW;
  } else {
    drvState = DIGITAL_DRV_STATE_OFF;
  }
}

