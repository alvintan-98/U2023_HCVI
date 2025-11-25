//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// extm_dctm_driver.c
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// 2007-03-30 jvf   SPR 113322 - created 
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <math.h>
#include "dctm/extm_wrapper_auto.h"
#include "Dctm/Dctm.h"
#include "InitTester.h"
#include "IDrivers.h"
#include "tester_resource.h"


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS / DECLARATIONS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver
#define dctm                ((Dctm*)GetIDriverPointer(TH_SLOT_DCTM))

// slot and pin
#define SLOT(c)             (dctm->GetSlotFromPin(c, TH_SLOT_DCTM))
#define PIN(c)              ((((c - 1) / 4) % 4) + 1)

// resources (4 per channel)
#define DCTM_RES(c,n) (((c - 1) % 4) == n)
#define HF_RES(c)     DCTM_RES(c,0)
#define LF_RES(c)     DCTM_RES(c,1)
#define MH_RES(c)     DCTM_RES(c,2)
#define ML_RES(c)     DCTM_RES(c,3)

extern iDctm idctm;


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// check_dctm_chan_list
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int check_dctm_chan_list(const unsigned short* channel, const unsigned short num_channels, bool src, bool msr)
{
  // create temporary list
  unsigned short* chan_list = new unsigned short[num_channels];

  // sort channel list
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if ((PIN(channel[i]) <= 0) || (PIN(channel[i]) > DCTM_CHANNELS_PER_SLOT) || SLOT(channel[i]) <= 0)
    {
      delete [] chan_list;
      return DCTM_INVALID_CHANNEL_STS;
    }

    // check source clause against pins
    if (src && ((MH_RES(channel[i]) || ML_RES(channel[i]))))
    {
      delete [] chan_list;
      return DCTM_INVALID_MSR_STS;
    }

    // check measure clause against pins
    if (msr && ((HF_RES(channel[i]) || LF_RES(channel[i]))))
    {
      delete [] chan_list;
      return DCTM_INVALID_SRC_STS;
    }

    // add channel in order
    short j = 0;
    for (j = 0 ; j < i ; j++)
      if (channel[i] < chan_list[j])
        break;
    for (short k = (i-1) ; k >= j ; k--)
      chan_list[k+1] = chan_list[k];
    chan_list[j] = channel[i];
  }

  // check differential pins
  for (short i = 0 ; i < (num_channels - 1) ; i++)
    if ((chan_list[i] % 2) && (chan_list[i + 1] == (chan_list[i] + 1)))
    {
      delete [] chan_list;
      return DCTM_INVALID_DIFF_CONN_STS;
    }

  // delete chan list
  delete [] chan_list;

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// disconnect_dctm_dc_relays
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned long long disconnect_dctm_dc_relays(unsigned short channel)
{
  // define relays to disconnect
  unsigned long long relays = 0LL;
  if (HF_RES(channel) || LF_RES(channel)) 
    relays = (DCTM_DC_CONN_DUT_SRC_HI | DCTM_DC_CONN_DUT_SRC_LO | DCTM_DC_CONN_RELAY_AB_BHF | DCTM_DC_CONN_RELAY_AB_BLF); 
  else if (MH_RES(channel) || ML_RES(channel)) 
    relays = (DCTM_DC_CONN_DUT_MSR_HI | DCTM_DC_CONN_DUT_MSR_LO | DCTM_DC_CONN_RELAY_AB_BMH | DCTM_DC_CONN_RELAY_AB_BML); 
  relays |= (DCTM_DC_CONN_AB13(PIN(channel)) | DCTM_DC_CONN_AB24(PIN(channel)) | DCTM_DC_CONN_AB13_AB24(PIN(channel)));

  // return relays
  return relays;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CADENCE WRAPPER
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONNECT
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONNECT
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm to analog bus
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_abus_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_abus *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for kelvin
  bool kelvin = fp->flags & flag_connect_dctm_abus_kelvin;

  // create temporary list
  unsigned short* chan_list = new unsigned short[num_channels];

  // sort channel list
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if ((PIN(channel[i]) <= 0) || (PIN(channel[i]) > DCTM_CHANNELS_PER_SLOT) || SLOT(channel[i]) <= 0)
    {
      delete [] chan_list;
      return DCTM_INVALID_CHANNEL_STS;
    }

    // add channel in order
    short j = 0;
    for (j = 0 ; j < i ; j++)
      if (channel[i] < chan_list[j])
        break;
    for (short k = (i-1) ; k >= j ; k--)
      chan_list[k+1] = chan_list[k];
    chan_list[j] = channel[i];
  }

  // check differential pins
  for (short i = 0 ; i < (num_channels - 1) ; i++)
    if ((chan_list[i] % 2) && (chan_list[i + 1] == (chan_list[i] + 1)) && kelvin)
    {
      delete [] chan_list;
      return DCTM_INVALID_DIFF_CONN_STS;
    }

  // delete temporary list
  delete [] chan_list;

  // check for differential
  bool diff = fp->flags & flag_connect_dctm_abus_diff;

  // loop channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // dut to analog bus connections
    unsigned long long relays = 0LL;
    if (HF_RES(channel[i]) || (LF_RES(channel[i]) && diff)) 
      relays |= (DCTM_DC_CONN_RELAY_AB_BHF | DCTM_DC_CONN_AB13(PIN(channel[i])) | (kelvin ? DCTM_DC_CONN_AB24(PIN(channel[i])) : 0));
    if (LF_RES(channel[i]) || (HF_RES(channel[i]) && diff)) 
      relays |= (DCTM_DC_CONN_RELAY_AB_BLF | DCTM_DC_CONN_AB24(PIN(channel[i])) | (kelvin ? DCTM_DC_CONN_AB13(PIN(channel[i])) : 0));
    if (MH_RES(channel[i]) || (ML_RES(channel[i]) && diff)) 
      relays |= (DCTM_DC_CONN_RELAY_AB_BMH | DCTM_DC_CONN_AB24(PIN(channel[i])) | (kelvin ? DCTM_DC_CONN_AB13(PIN(channel[i])) : 0));
    if (ML_RES(channel[i]) || (MH_RES(channel[i]) && diff)) 
      relays |= (DCTM_DC_CONN_RELAY_AB_BML | DCTM_DC_CONN_AB13(PIN(channel[i])) | (kelvin ? DCTM_DC_CONN_AB24(PIN(channel[i])) : 0));

    // analog bus to analog bus connection
    if (kelvin)
      relays |= DCTM_DC_CONN_AB13_AB24(PIN(channel[i]));

    // make disconnections
    dctm->DisconnectDC(SLOT(channel[i]), PIN(channel[i]), disconnect_dctm_dc_relays(channel[i]));

    // make connections
    dctm->ConnectDC(SLOT(channel[i]), PIN(channel[i]), relays);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm to dc
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_dc_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_dc *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for source/measure
  bool src = fp->flags & flag_connect_dctm_dc_source;
  bool msr = fp->flags & flag_connect_dctm_dc_measure;

  // reject differential resources or src/msr mismatch
  int status = check_dctm_chan_list(channel, num_channels, src, msr);
  if (status != EXTM_PASS)
    return status;

  // check for diff and pseudo
  bool diff = fp->flags & flag_connect_dctm_dc_diff;
  bool pseudo = fp->flags & flag_connect_dctm_dc_pseudo;

  // for all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // make source connection
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
    {
      // define connection
      DCTM_DSRC_CONN conn;
      if (pseudo)
        conn = DCTM_DSRC_CONN_DUT_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_DSRC_CONN_DUT_DIFF;
      else if (HF_RES(channel[i]))
        conn =  DCTM_DSRC_CONN_DUT_SE_POS;
      else 
        conn = DCTM_DSRC_CONN_DUT_SE_NEG;

      // make connection
      dctm->SetDCSrcConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }

    // make measure connection
    else if (MH_RES(channel[i]) || ML_RES(channel[i]))
    {
      // define connection
      DCTM_DMSR_CONN conn;
      if (pseudo)
        conn = DCTM_DMSR_CONN_DUT_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_DMSR_CONN_DUT_DIFF;
      else if (MH_RES(channel[i]))
        conn =  DCTM_DMSR_CONN_DUT_SE_POS;
      else if (ML_RES(channel[i]))
        conn =  DCTM_DMSR_CONN_DUT_SE_NEG;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetDCMsrConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm dc to analog bus
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_dc_abus_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_dc_abus *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for source/measure
  bool src = fp->flags & flag_connect_dctm_dc_abus_source;
  bool msr = fp->flags & flag_connect_dctm_dc_abus_measure;

  // reject differential resources or src/msr mismatch
  int status = check_dctm_chan_list(channel, num_channels, src, msr);
  if (status != EXTM_PASS)
    return status;

  // define flags
  bool diff = fp->flags & flag_connect_dctm_dc_abus_diff;
  bool pseudo = fp->flags & flag_connect_dctm_dc_abus_pseudo;
  bool shorted = fp->flags & flag_connect_dctm_dc_abus_shorted;

  // for all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // make source connection
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
    {
      // define connection
      DCTM_DSRC_CONN conn;
      if (pseudo)
        conn = DCTM_DSRC_CONN_AB_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_DSRC_CONN_AB_DIFF;
      else if (HF_RES(channel[i]))
        if (shorted)
          conn = DCTM_DSRC_CONN_AB_SE_POS_SHORT;
        else
          conn = DCTM_DSRC_CONN_AB_SE_POS;
      else if (LF_RES(channel[i]))
        if (shorted)
          conn = DCTM_DSRC_CONN_AB_SE_NEG_SHORT;
        else
          conn = DCTM_DSRC_CONN_AB_SE_NEG;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetDCSrcConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }

    // make measure connection
    else if (MH_RES(channel[i]) || ML_RES(channel[i]))
    {
      // define connection
      DCTM_DMSR_CONN conn;
      if (pseudo)
        conn = DCTM_DMSR_CONN_AB_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_DMSR_CONN_AB_DIFF;
      else if (MH_RES(channel[i]))
        if (shorted)
          conn = DCTM_DMSR_CONN_AB_SE_POS_SHORT;
        else
          conn = DCTM_DMSR_CONN_AB_SE_POS;
      else if (ML_RES(channel[i]))
        if (shorted)
          conn = DCTM_DMSR_CONN_AB_SE_NEG_SHORT;
        else
          conn = DCTM_DMSR_CONN_AB_SE_NEG;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetDCMsrConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm dc to loopback
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_dc_loopback_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_dc_loopback *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for source/measure
  bool src = fp->flags & flag_connect_dctm_dc_loopback_source;
  bool msr = fp->flags & flag_connect_dctm_dc_loopback_measure;

  // reject differential resources or src/msr mismatch
  int status = check_dctm_chan_list(channel, num_channels, src, msr);
  if (status != EXTM_PASS)
    return status;

  // define flags
  bool diff = fp->flags & flag_connect_dctm_dc_loopback_diff;
  bool pseudo = fp->flags & flag_connect_dctm_dc_loopback_pseudo;

  // for all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // make source connection
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
    {
      // define connection
      DCTM_DSRC_CONN conn;
      if (pseudo)
        conn = DCTM_DSRC_CONN_LOOP_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_DSRC_CONN_LOOP_DIFF;
      else if (HF_RES(channel[i]))
        conn = DCTM_DSRC_CONN_LOOP_SE_POS;
      else if (LF_RES(channel[i]))
        conn = DCTM_DSRC_CONN_LOOP_SE_NEG;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetDCSrcConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }

    // make measure connection
    else if (MH_RES(channel[i]) || ML_RES(channel[i]))
    {
      // define connection
      DCTM_DMSR_CONN conn;
      if (pseudo)
        conn = DCTM_DMSR_CONN_LOOP_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_DMSR_CONN_LOOP_DIFF;
      else if (MH_RES(channel[i]))
        conn = DCTM_DMSR_CONN_LOOP_SE_POS;
      else if (ML_RES(channel[i]))
        conn = DCTM_DMSR_CONN_LOOP_SE_NEG;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetDCMsrConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm to ac
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_ac_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_ac *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for source/measure
  bool src = fp->flags & flag_connect_dctm_ac_source;
  bool msr = fp->flags & flag_connect_dctm_ac_measure;

  // reject differential resources or src/msr mismatch
  int status = check_dctm_chan_list(channel, num_channels, src, msr);
  if (status != EXTM_PASS)
    return status;

  // check for diff and pseudo
  bool diff = fp->flags & flag_connect_dctm_ac_diff;
  bool pseudo = fp->flags & flag_connect_dctm_ac_pseudo;

  // for all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // make source connection
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
    {
      // define connection
      DCTM_ASRC_CONN_OUT conn;
      if (pseudo) 
        conn = DCTM_ASRC_CONN_DUT_PSEUDO_DIFF;
      else if (diff) 
        conn = DCTM_ASRC_CONN_DUT_DIFF;
      else if (HF_RES(channel[i]))
        conn =  DCTM_ASRC_CONN_DUT_SE_POS;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetACSrcConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }

    // make measure connection
    else if (MH_RES(channel[i]) || ML_RES(channel[i]))
    {
      // define connection
      DCTM_AMSR_CONN conn;
      if (pseudo)
        conn = DCTM_AMSR_CONN_DUT_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_AMSR_CONN_DUT_DIFF;
      else if (MH_RES(channel[i]))
        conn = DCTM_AMSR_CONN_DUT_SE_POS;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetACMsrConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm ac to analog bus
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_ac_abus_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_ac_abus *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for source/measure
  bool src = fp->flags & flag_connect_dctm_ac_abus_source;
  bool msr = fp->flags & flag_connect_dctm_ac_abus_measure;

  // reject differential resources or src/msr mismatch
  int status = check_dctm_chan_list(channel, num_channels, src, msr);
  if (status != EXTM_PASS)
    return status;

  // define flags
  bool diff = fp->flags & flag_connect_dctm_ac_abus_diff;
  bool pseudo = fp->flags & flag_connect_dctm_ac_abus_pseudo;
  bool shorted = fp->flags & flag_connect_dctm_ac_abus_shorted;

  // for all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // make source connection
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
    {
      // define connection
      DCTM_ASRC_CONN_OUT conn;
      if (pseudo)
        conn = DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF;
      else if (diff)
        conn = DCTM_ASRC_CONN_ABUS_DIFF;
      else if (HF_RES(channel[i]))
        if (shorted)
          conn = DCTM_ASRC_CONN_ABUS_SE_POS_SHORT;
        else
          conn = DCTM_ASRC_CONN_ABUS_SE_POS;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetACSrcConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }

    // make measure connection
    else if (MH_RES(channel[i]) || ML_RES(channel[i]))
    {
      // define connection
      DCTM_AMSR_CONN conn;
      if (pseudo)
        conn = DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF;
      if (diff)
        conn = DCTM_AMSR_CONN_ABUS_DIFF;
      else if (MH_RES(channel[i]))
        if (shorted)
          conn = DCTM_AMSR_CONN_ABUS_SE_POS_SHORT;
        else
          conn = DCTM_AMSR_CONN_ABUS_SE_POS;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetACMsrConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm ac to loopback
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_ac_loopback_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_ac_loopback *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for source/measure
  bool src = fp->flags & flag_connect_dctm_ac_loopback_source;
  bool msr = fp->flags & flag_connect_dctm_ac_loopback_measure;

  // reject differential resources or src/msr mismatch
  int status = check_dctm_chan_list(channel, num_channels, src, msr);
  if (status != EXTM_PASS)
    return status;

  // define flags
  bool diff = fp->flags & flag_connect_dctm_ac_loopback_diff;
  bool pseudo = fp->flags & flag_connect_dctm_ac_loopback_pseudo;

  // for all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // make source connection
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
    {
      // define connection
      DCTM_ASRC_CONN_OUT conn;
      if (pseudo)
        conn = DCTM_ASRC_CONN_ABUS_PSEUDO_DIFF_LOOP;
      else if (diff)
        conn = DCTM_ASRC_CONN_ABUS_DIFF_LOOP;
      else if (HF_RES(channel[i]))
        conn = DCTM_ASRC_CONN_ABUS_SE_POS_LOOP;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetACSrcConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }

    // make measure connection
    else if (MH_RES(channel[i]) || ML_RES(channel[i]))
    {
      // define connection
      DCTM_AMSR_CONN conn;
      if (pseudo)
        conn = DCTM_AMSR_CONN_ABUS_PSEUDO_DIFF_LOOP;
      else if (diff)
        conn = DCTM_AMSR_CONN_ABUS_DIFF_LOOP;
      else if (MH_RES(channel[i]))
        conn = DCTM_AMSR_CONN_ABUS_SE_POS_LOOP;
      else
        return DCTM_INVALID_CONN_STS;

      // make connection
      dctm->SetACMsrConnection(SLOT(channel[i]), PIN(channel[i]), conn);
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect dctm test point
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int connect_dctm_test_point_s(const unsigned short* channel, const unsigned short num_channels, const FP_connect_dctm_test_point *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define selection
  DCTM_TEST_POINT_SELECTION selection;
  if (fp->flags & flag_connect_dctm_test_point_delay)
    selection = DCTM_TEST_POINT_SELECTION_DC_MSR_DELAY;
  else if (fp->flags & flag_connect_dctm_test_point_acquire)
    selection = DCTM_TEST_POINT_SELECTION_DC_MSR_ACQUIRE;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // connect test point
    if (dctm->ConnectTestPoint(SLOT(channel[i]), PIN(channel[i]), (DCTM_TEST_POINT)(fp->point), selection) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXECUTE
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// execute dctm dc cal
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int execute_dctm_dsrc_cal_s(const unsigned short* channel, const unsigned short num_channels, const FP_execute_dctm_dsrc_cal *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  PUSH_START(num_channels * sizeof(unsigned short));
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // execute calibration
    STISTATUS status = dctm->ExecuteDCSrcCal(SLOT(channel[i]), PIN(channel[i]));
    if (status == STISTATUS_ERROR)
      return DCTM_DRIVER_ERROR_STS;

    // execute verify if passed calibration
    if (status == STISTATUS_OK)
    {
      status = dctm->ExecuteDCSrcCal(SLOT(channel[i]), PIN(channel[i]), false);
      if (status == STISTATUS_ERROR)
        return DCTM_DRIVER_ERROR_STS;
    }

    // return status
    PUSH_BOOL(status == STISTATUS_OK);
  }
  PUSH_END();

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DISCONNECT
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// disconnect dctm
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int disconnect_dctm___s(const unsigned short* channel, const unsigned short num_channels, const FP_disconnect_dctm__ *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if ((PIN(channel[i]) <= 0) || (PIN(channel[i]) > DCTM_CHANNELS_PER_SLOT) || SLOT(channel[i]) <= 0)
      return EXTM_FAULT;

    // make dc disconnections
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
      dctm->SetDCSrcConnection(SLOT(channel[i]), PIN(channel[i]), DCTM_DSRC_CONN_NONE);
    else
      dctm->SetDCMsrConnection(SLOT(channel[i]), PIN(channel[i]), DCTM_DMSR_CONN_NONE);

    // make ac disconnections
    if (HF_RES(channel[i]) || LF_RES(channel[i]))
      dctm->SetACSrcConnection(SLOT(channel[i]), PIN(channel[i]), DCTM_ASRC_CONN_NONE);
    else
      dctm->SetACMsrConnection(SLOT(channel[i]), PIN(channel[i]), DCTM_AMSR_CONN_NONE);
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GENERATE
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// generate dctm 
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int generate_dctm___s(const unsigned short* channel, const unsigned short num_channels, const FP_generate_dctm__ *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return EXTM_FAULT;

    // generate triggers
    dctm->GenerateDCSelfTestTriggers(SLOT(channel[i]), PIN(channel[i]));
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INITIALIZE
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initialize dctm 
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int initialize_dctm___s(const unsigned short* channel, const unsigned short num_channels, const FP_initialize_dctm__ *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check for channels
  if (num_channels)
    // loop all channels
    for (short i = 0 ; i < num_channels ; i++)
    {
      // check if valid channel
      if (!PIN(channel[i]))
        return DCTM_INVALID_CHANNEL_STS;

      // initialize dc stage
      if (!(fp->flags & flag_initialize_dctm___ac))
        if (dctm->SetDCDefault(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
          return DCTM_DRIVER_ERROR_STS;

      // initialize ac stage
      if (!(fp->flags & flag_initialize_dctm___dc))
        if (dctm->SetACDefault(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
          return DCTM_DRIVER_ERROR_STS;
    }
  else
  {
    // initialize all boards
    dctm->AllBoardInit();
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MEASURE
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// measure dctm
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int measure_dctm___s(const unsigned short* channel, const unsigned short num_channels, const FP_measure_dctm__ *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define range (default is 16V)
  double range = (fp->flags & flag_measure_dctm___max ? fp->max : 16.0);

  // define # points (default is 768)
  unsigned long points = (fp->flags & flag_measure_dctm___points ? fp->points : 768);

  // define utp average (default is 1)
  unsigned short utp_average = (fp->flags & flag_measure_dctm___utp ? fp->utp : 1);

  // define wait for marker (default is false)
  bool wait_marker = (fp->flags & flag_measure_dctm___wait ? true : false);

  // arrays for saving config
  struct info
  {
    DCTM_AMSR_FILTER filter;
    double range;
    DCTM_AMSR_CLOCK clock;
    bool marker;
    unsigned long points;
    double tone;
    unsigned short utp_average;
    double frequency;
    double amplitude;
    double phase;
    double dc;
  };
  info* saved = new info[num_channels];

  // loop channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return EXTM_FAULT;

    // set measure filter to bypass
    saved[i].filter = dctm->GetBoard(SLOT(channel[i]))->GetACMsrFilter(PIN(channel[i]));
    if (dctm->SetACMsrFilter(SLOT(channel[i]), PIN(channel[i]), DCTM_AMSR_FILTER_BYPASS) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set measure range
    saved[i].range = dctm->GetBoard(SLOT(channel[i]))->GetACMsrRange(PIN(channel[i]));
    if (dctm->SetACMsrRange(SLOT(channel[i]), PIN(channel[i]), range) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set measure clock
    saved[i].clock = dctm->GetBoard(SLOT(channel[i]))->GetACMsrClock(PIN(channel[i]));
    saved[i].marker = dctm->GetBoard(SLOT(channel[i]))->GetACMsrMarker(PIN(channel[i]));
    if (dctm->SetACMsrClock(SLOT(channel[i]), PIN(channel[i]), DCTM_AMSR_CLOCK_SOURCE, wait_marker) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set measure capture
    saved[i].points = dctm->GetBoard(SLOT(channel[i]))->GetACMsrPoints(PIN(channel[i]));
    saved[i].tone = dctm->GetBoard(SLOT(channel[i]))->GetACMsrFrequency(PIN(channel[i]));
    saved[i].utp_average = dctm->GetBoard(SLOT(channel[i]))->GetACMsrUTPAverage(PIN(channel[i]));
    if (dctm->SetACMsrCapture(SLOT(channel[i]), PIN(channel[i]), points, fp->tone, utp_average) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // if source already running with same frequency, do not touch it
    //saved[i].running = dctm->GetBoard(SLOT(channel[i]))->GetACMsrPoints(PIN(channel[i]));
    if (dctm->GetBoard(SLOT(channel[i]))->GetACSrcRunning(PIN(channel[i])) && dctm->GetBoard(SLOT(channel[i]))->GetACSrcFrequency(PIN(channel[i])) == fp->tone)
      continue;

    // set source waveform
    //saved[i].amplitude = dctm->GetBoard(SLOT(channel[i]))->GetACSrcAmplitude(PIN(channel[i]));
    //saved[i].phase = dctm->GetBoard(SLOT(channel[i]))->GetACSrcPhase(PIN(channel[i]));
    //saved[i].dc = dctm->GetBoard(SLOT(channel[i]))->GetACSrcDC(PIN(channel[i]));
    if (dctm->SetACSrcFundamental(SLOT(channel[i]), PIN(channel[i]), fp->tone, 0.0, 0.0, 0.0) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // start source
    if (dctm->StartACSrc(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  // wait
  IDriver::WaitmSec(fp->flags & flag_measure_dctm___delay ? (unsigned int)(fp->delay * 1e3) : 4);

  // start measure 
  for (short i = 0 ; i < num_channels ; i++)
    if (dctm->StartACMsr(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

  // read back data
  double* amplitude = new double[num_channels];
  double* phase = new double[num_channels];
  for (short i = 0 ; i < num_channels ; i++)
  {
    // read data
    if (dctm->GetACMsrAmplitudePhase(SLOT(channel[i]), PIN(channel[i]), amplitude, phase) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  // return amplitude
  PUSH_START(num_channels * sizeof(double));
  for (short i = 0 ; i < num_channels ; i++)
    PUSH_DOUBLE(amplitude[i]);
  PUSH_END();

  // return phase
  PUSH_START(num_channels * sizeof(double));
  for (short i = 0 ; i < num_channels ; i++)
    PUSH_DOUBLE(phase[i]);
  PUSH_END();

  // delete amplitude and phase arrays
  delete [] amplitude;
  delete [] phase;

  // restore setup
  for (short i = 0 ; i < num_channels ; i++)
  {
    // set filter
    if (dctm->SetACMsrFilter(SLOT(channel[i]), PIN(channel[i]), saved[i].filter) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set measure range
    if (dctm->SetACMsrRange(SLOT(channel[i]), PIN(channel[i]), saved[i].range) != STISTATUS_OK)
    return DCTM_DRIVER_ERROR_STS;

    // set measure clock
    if (dctm->SetACMsrClock(SLOT(channel[i]), PIN(channel[i]), saved[i].clock, saved[i].marker) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set measure capture
    if (dctm->SetACMsrCapture(SLOT(channel[i]), PIN(channel[i]), saved[i].points, saved[i].tone, saved[i].utp_average) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set source waveform
    //if (dctm->SetACSrcFundamental(SLOT(channel[i]), PIN(channel[i]), saved[i].frequency, saved[i].amplitude, saved[i].phase, saved[i].dc) != STISTATUS_OK)
    //  return DCTM_DRIVER_ERROR_STS;
  }

  // delete info array
  delete [] saved;

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// READ
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm cal
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_cal_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_cal *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // define cal mode
  DCTM_CAL_MODE cal_mode = (fp->flags & flag_read_dctm_cal_enhanced ? DCTM_CAL_MODE_ENHANCED : DCTM_CAL_MODE_STANDARD);  

  // read cal status 
  if (fp->flags & flag_read_dctm_cal_status)
  {
    PUSH_START(num_channels * sizeof(unsigned short));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_BOOL(dctm->GetBoard(SLOT(channel[i]))->GetCalStatus(cal_mode));
    PUSH_END();
  }

  // read cal interval 
  if (fp->flags & flag_read_dctm_cal_interval)
  {
    PUSH_START(num_channels * sizeof(float));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_FLOAT(dctm->GetBoard(SLOT(channel[i]))->GetCalInterval(cal_mode));
    PUSH_END();
  }

  // read cal age
  if (fp->flags & flag_read_dctm_cal_age)
  {
    PUSH_START(num_channels * sizeof(float));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_FLOAT(dctm->GetBoard(SLOT(channel[i]))->GetCalAge());
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc source setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dsrc_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dsrc_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read dc source range 
  if (fp->flags & flag_read_dctm_dsrc_setup_range)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(idctm.GetDCSrcRangeVoltage(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcRange(PIN(channel[i]))));
    PUSH_END();
  }

  // read dc source common mode offset
  if (fp->flags & flag_read_dctm_dsrc_setup_offset)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcOffset(PIN(channel[i])));
    PUSH_END();
  }

  // read dc source output
  if (fp->flags & flag_read_dctm_dsrc_setup_output)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStart(PIN(channel[i])));
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac source setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_asrc_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_asrc_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read ac source range 
  if (fp->flags & flag_read_dctm_asrc_setup_range)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(idctm.GetACSrcRangeVoltage(dctm->GetBoard(SLOT(channel[i]))->GetACSrcRange(PIN(channel[i]))));
    PUSH_END();
  }

  // read ac source common mode offset
  if (fp->flags & flag_read_dctm_asrc_setup_offset)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcOffset(PIN(channel[i])));
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc source waveform setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dsrc_waveform_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dsrc_waveform_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read dc source waveform mode
  if (fp->flags & flag_read_dctm_dsrc_waveform_setup_mode)
  {
    PUSH_START(num_channels * sizeof(short));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_WORD(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcWaveform(PIN(channel[i])));
    PUSH_END();
  }

  // read dc source waveform start
  if (fp->flags & flag_read_dctm_dsrc_waveform_setup_start)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStart(PIN(channel[i])));
    PUSH_END();
  }

  // read dc source waveform stop
  if (fp->flags & flag_read_dctm_dsrc_waveform_setup_stop)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStop(PIN(channel[i])));
    PUSH_END();
  }

  // read dc source waveform # of steps
  if (fp->flags & flag_read_dctm_dsrc_waveform_setup_steps)
  {
    PUSH_START(num_channels * sizeof(long));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_LWORD(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcSteps(PIN(channel[i])));
    PUSH_END();
  }

  // read dc source waveform step size
  if (fp->flags & flag_read_dctm_dsrc_waveform_setup_step)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStep(PIN(channel[i])));
    PUSH_END();
  }

  // read dc source waveform trigger line
  if (fp->flags & flag_read_dctm_dsrc_waveform_setup_trigger)
  {
    PUSH_START(num_channels * sizeof(short));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_WORD(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcTrigger(PIN(channel[i]))-DCTM_DSRC_TRIGGER_SYNC1+1);
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac source waveform setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_asrc_waveform_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_asrc_waveform_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read ac source fundamental frequency
  if (fp->flags & flag_read_dctm_asrc_waveform_setup_frequency)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcFrequency(PIN(channel[i])));
    PUSH_END();
  }

  // read ac source fundamental amplitude
  if (fp->flags & flag_read_dctm_asrc_waveform_setup_amplitude)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcAmplitude(PIN(channel[i])));
    PUSH_END();
  }

  // read ac source fundamental phase
  if (fp->flags & flag_read_dctm_asrc_waveform_setup_phase)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcPhase(PIN(channel[i])));
    PUSH_END();
  }

  // read ac source waveform trigger line
  if (fp->flags & flag_read_dctm_asrc_waveform_setup_trigger)
  {
    PUSH_START(num_channels * sizeof(short));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_WORD(dctm->GetBoard(SLOT(channel[i]))->GetACSrcTrigger(PIN(channel[i]))-DCTM_ASRC_TRIGGER_SYNC1+1);
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc source constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dsrc_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dsrc_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read output constraints
  if (fp->flags & flag_read_dctm_dsrc_constraints_range)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcRangeMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcRangeMax());
    }
    PUSH_END();
  }

  // read common mode offset constraints
  if (fp->flags & flag_read_dctm_dsrc_constraints_offset)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcOffsetMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcOffsetMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac source constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_asrc_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_asrc_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read common mode offset constraints
  if (fp->flags & flag_read_dctm_asrc_constraints_offset)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcOffsetMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcOffsetMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc source waveform constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dsrc_waveform_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dsrc_waveform_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read number of steps constraints
  if (fp->flags & flag_read_dctm_dsrc_waveform_constraints_steps)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    PUSH_START(num_channels * sizeof(long) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_LWORD(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStepsMin());
      PUSH_LWORD(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStepsMax());
    }
    PUSH_END();
  }

  // read number of steps constraints
  if (fp->flags & flag_read_dctm_dsrc_waveform_constraints_step)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStepMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCSrcStepMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac source waveform constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_asrc_waveform_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_asrc_waveform_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read tone constraints
  if (fp->flags & flag_read_dctm_asrc_waveform_constraints_frequency)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcFrequencyMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcFrequencyMax());
    }
    PUSH_END();
  }

  // read amplitude constraints
  if (fp->flags & flag_read_dctm_asrc_waveform_constraints_amplitude)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcAmplitudeMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcAmplitudeMax());
    }
    PUSH_END();
  }

  // read dc constraints
  if (fp->flags & flag_read_dctm_asrc_waveform_constraints_dc)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcDifferentialOffsetMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACSrcDifferentialOffsetMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc measure capture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dmsr_capture_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dmsr_capture *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check timeout (default = 1s)
  double wait = 1.0;
  if (fp->flags & flag_read_dctm_dmsr_capture_timeout)
    wait = fp->timeout;

  // alloc data storage for timeout
  bool* timeout = NULL;
  if (fp->flags & flag_read_dctm_dmsr_capture_timeout)
    timeout = new bool[num_channels];

  // alloc data storage for overrange
  bool* clipping = NULL;
  if (fp->flags & flag_read_dctm_dmsr_capture_clipping)
    clipping = new bool[num_channels * 4];

  // # of samples acquired from first channel (average mode = 1)
  unsigned long samples_acquired = 1;
  if (dctm->GetBoard(SLOT(channel[0]))->GetDCMsrCaptureMode(PIN(channel[0])) == DCTM_DMSR_CAPTURE_MODE_ACQUIRE)
    samples_acquired =  dctm->GetBoard(SLOT(channel[0]))->GetDCMsrSamples(PIN(channel[0]));

  // # of points from first channel from first channel
  unsigned long points = dctm->GetBoard(SLOT(channel[0]))->GetDCMsrPoints(PIN(channel[0])) * samples_acquired;

  // check for dut values
  bool dut = fp->flags & flag_read_dctm_dmsr_capture_dut;

  // return combined data (ss+hi-lo)
  if (fp->flags & flag_read_dctm_dmsr_capture_diff)
  {
    // alloc data storage for all channels
    double* data = new double[num_channels * points];

    // loop all channels
    for (short i = 0 ; i < num_channels ; i++)
    {
      // check if valid channel
      if (!PIN(channel[i]))
        return DCTM_INVALID_CHANNEL_STS;

      // read data
      STISTATUS status = dctm->ReadDCMsrCapture(SLOT(channel[i]), PIN(channel[i]), &data[i * points], wait, clipping ? &clipping[i * 4] : NULL, dut);
      if (status == STISTATUS_ERROR)
      {
        // delete data storage
        delete [] data;
        if (timeout)
          delete [] timeout;
        if (clipping)
          delete [] clipping;

        return DCTM_DRIVER_ERROR_STS;
      }

      // check timeout
      if (fp->flags & flag_read_dctm_dmsr_capture_timeout)
      {
        timeout[i] = false;
        if (status == STISTATUS_WARNING)
          timeout[i] = true;
      }
    }

    // push data
    PUSH_START(num_channels * points * sizeof(double));
    PUSH_BLOCK((void*)data, num_channels * points * sizeof(double));
    PUSH_END();

    // remove data storage
    delete [] data;
  }

  // return individual data (hi, lo and src)
  else
  {
    // alloc data storage for all channels
    double* hi_data = new double[num_channels * points];
    double* lo_data = new double[num_channels * points];
    double* ss_data = new double[num_channels * points];

    // loop all channels
    for (short i = 0 ; i < num_channels ; i++)
    {
      // check if valid channel
      if (!PIN(channel[i]))
        return DCTM_INVALID_CHANNEL_STS;

      // read data
      STISTATUS status = dctm->ReadDCMsrCapture(SLOT(channel[i]), PIN(channel[i]), &hi_data[i * points], &lo_data[i * points], &ss_data[i * points], wait, clipping ? &clipping[i * 4] : NULL, dut);
      if (status == STISTATUS_ERROR)
      {
        // remove data storage
        delete [] hi_data;
        delete [] lo_data;
        delete [] ss_data;
        if (timeout)
          delete [] timeout;
        if (clipping)
          delete [] clipping;

        return DCTM_DRIVER_ERROR_STS;
      }

      // check timeout
      if (fp->flags & flag_read_dctm_dmsr_capture_timeout)
      {
        timeout[i] = false;
        if (status == STISTATUS_WARNING)
          timeout[i] = true;
      }
    }

    // push hi
    PUSH_START(num_channels * points * sizeof(double));
    PUSH_BLOCK((void*)hi_data, num_channels * points * sizeof(double));
    PUSH_END();

    // push lo
    PUSH_START(num_channels * points * sizeof(double));
    PUSH_BLOCK((void*)lo_data, num_channels * points * sizeof(double));
    PUSH_END();

    // push ss
    PUSH_START(num_channels * points * sizeof(double));
    PUSH_BLOCK((void*)ss_data, num_channels * points * sizeof(double));
    PUSH_END();

    // remove data storage
    delete [] hi_data;
    delete [] lo_data;
    delete [] ss_data;
  }

  // push actual number of points captured
  if (fp->flags & flag_read_dctm_dmsr_capture_points)
  {
    PUSH_START(num_channels* sizeof(long));
    for (short i = 0 ; i < num_channels ; i++)
    {
      unsigned long points_captured;
      if (dctm->GetDCMsrPointsCaptured(SLOT(channel[i]), PIN(channel[i]), &points_captured) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
      points_captured *= samples_acquired;
      PUSH_LWORD(points_captured);
    }
    PUSH_END();
  }

  // push timeout
  if (fp->flags & flag_read_dctm_dmsr_capture_timeout)
  {
    PUSH_START(num_channels * sizeof(unsigned short));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_BOOL(timeout[i]);
    PUSH_END();
    delete [] timeout;
  }

  // push clipping
  if (fp->flags & flag_read_dctm_dmsr_capture_clipping)
  {
    PUSH_START(num_channels * 4 * sizeof(unsigned short));
    for (short i = 0 ; i < (num_channels * 4) ; i++)
      PUSH_BOOL(clipping[i]);
    PUSH_END();
    delete [] clipping;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac measure capture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_amsr_capture_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_amsr_capture *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check timeout (default = 1s)
  double wait = 1.0;
  if (fp->flags & flag_read_dctm_amsr_capture_timeout)
    wait = fp->timeout;

  // alloc data storage for timeout
  bool* timeout = NULL;
  if (fp->flags & flag_read_dctm_amsr_capture_timeout)
    timeout = new bool[num_channels];

  // alloc data storage for clipping
  bool* clipping = NULL;
  if (fp->flags & flag_read_dctm_dmsr_capture_clipping)
    clipping = new bool[num_channels * 2];

  // # of points (from first channel)
  unsigned long points = dctm->GetBoard(SLOT(channel[0]))->GetACMsrPointsSaved(PIN(channel[0]));

  // alloc data storage for all channels
  double* data = new double[num_channels * points];

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // read data
    STISTATUS status = dctm->ReadACMsrCapture(SLOT(channel[i]), PIN(channel[i]), &data[i * points], wait, clipping ? &clipping[i * 2] : NULL);
    if (status == STISTATUS_ERROR)
    {
      // delete data storage
      delete [] data;
      if (timeout)
        delete [] timeout;
      if (clipping)
        delete [] clipping;

      return DCTM_DRIVER_ERROR_STS;
    }

    // check timeout
    if (timeout)
    {
      timeout[i] = false;
      if (status == STISTATUS_WARNING)
        timeout[i] = true;
    }
  }

  // push data
  PUSH_START(num_channels * points * sizeof(double));
  PUSH_BLOCK((void*)data, num_channels * points * sizeof(double));
  PUSH_END();

  // remove data storage
  delete [] data;

  // push timeout
  if (timeout)
  {
    PUSH_START(num_channels * sizeof(unsigned short));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_BOOL(timeout[i]);
    PUSH_END();
    delete [] timeout;
  }

  // push clipping
  if (fp->flags & flag_read_dctm_dmsr_capture_clipping)
  {
    PUSH_START(num_channels * 2 * sizeof(unsigned short));
    for (short i = 0 ; i < (num_channels * 2) ; i++)
      PUSH_BOOL(clipping[i]);
    PUSH_END();
    delete [] clipping;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc measure setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dmsr_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dmsr_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read dc measure range
  if (fp->flags & flag_read_dctm_dmsr_setup_range)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(idctm.GetDCMsrRangeVoltage(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrRange(PIN(channel[i]))));
    PUSH_END();
  }

  // read dc measure low pass filter
  if (fp->flags & flag_read_dctm_dmsr_setup_filter)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(idctm.GetDCMsrFilterFrequency(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrFilter(PIN(channel[i]))));
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac measure setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_amsr_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_amsr_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read ac measure range
  if (fp->flags & flag_read_dctm_amsr_setup_range)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(idctm.GetACMsrRangeVoltage(dctm->GetBoard(SLOT(channel[i]))->GetACMsrRange(PIN(channel[i]))));
    PUSH_END();
  }

  // read ac measure filter
  if (fp->flags & flag_read_dctm_amsr_setup_filter)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(idctm.GetACMsrFilterFrequency(dctm->GetBoard(SLOT(channel[i]))->GetACMsrFilter(PIN(channel[i]))));
    PUSH_END();
  }

  // read ac measure capture delay
  if (fp->flags & flag_read_dctm_amsr_setup_delay)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrDelay(PIN(channel[i])));
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc measure capture setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dmsr_capture_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dmsr_capture_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read dc measure capture points
  if (fp->flags & flag_read_dctm_dmsr_capture_setup_points)
  {
    PUSH_START(num_channels * sizeof(long));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_LWORD(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrPoints(PIN(channel[i])));
    PUSH_END();
  }

  // read dc measure capture average/acquire
  if (fp->flags & flag_read_dctm_dmsr_capture_setup_average || fp->flags & flag_read_dctm_dmsr_capture_setup_acquire)
  {
    PUSH_START(num_channels * sizeof(long));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_LWORD(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrSamples(PIN(channel[i])));
    PUSH_END();
  }

  // read dc measure capture delay
  if (fp->flags & flag_read_dctm_dmsr_capture_setup_delay)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrDelay(PIN(channel[i])));
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac measure capture setup
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_amsr_capture_setup_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_amsr_capture_setup *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read ac measure capture sample rate
  if (fp->flags & flag_read_dctm_amsr_capture_setup_rate)
  {
    PUSH_START(num_channels * sizeof(double));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrSampleRate());
    PUSH_END();
  }

  // read ac measure capture points
  if (fp->flags & flag_read_dctm_amsr_capture_setup_points)
  {
    PUSH_START(num_channels * sizeof(long));
    for (short i = 0 ; i < num_channels ; i++)
      PUSH_LWORD(dctm->GetBoard(SLOT(channel[i]))->GetACMsrPoints(PIN(channel[i])));
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc measure constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dmsr_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dmsr_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read range constraints
  if (fp->flags & flag_read_dctm_dmsr_constraints_range)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrRangeMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrRangeMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac measure constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_amsr_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_amsr_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read range constraints
  if (fp->flags & flag_read_dctm_amsr_constraints_range)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrRangeMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrRangeMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm dc measure capture constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_dmsr_capture_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_dmsr_capture_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read measure capture points constraints
  if (fp->flags & flag_read_dctm_dmsr_capture_constraints_points)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrPointsMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrPointsMax());
    }
    PUSH_END();
  }

  // read measure capture average/acquire constraints
  if (fp->flags & flag_read_dctm_dmsr_capture_constraints_average || fp->flags & flag_read_dctm_dmsr_capture_constraints_acquire)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrSamplesMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrSamplesMax());
    }
    PUSH_END();
  }

  // read measure capture delay constraints
  if (fp->flags & flag_read_dctm_dmsr_capture_constraints_delay)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrDelayMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetDCMsrDelayMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// read dctm ac measure capture constraints
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int read_dctm_amsr_capture_constraints_s(const unsigned short* channel, const unsigned short num_channels, const FP_read_dctm_amsr_capture_constraints *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // check channel boards
  for (short i = 0 ; i < num_channels ; i++)
    if (!(dctm->GetBoard(SLOT(channel[i]))))
      return DCTM_DRIVER_NOT_FOUND_STS;

  // read measure capture samples constraints
  if (fp->flags & flag_read_dctm_amsr_capture_constraints_points)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrPointsMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrPointsMax());
    }
    PUSH_END();
  }

  // read measure capture delay constraints
  if (fp->flags & flag_read_dctm_amsr_capture_constraints_delay)
  {
    PUSH_START(num_channels * sizeof(double) * 2);
    for (short i = 0 ; i < num_channels ; i++)
    {
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrDelayMin());
      PUSH_DOUBLE(dctm->GetBoard(SLOT(channel[i]))->GetACMsrDelayMax());
    }
    PUSH_END();
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SET
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm dc measure config
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// this is an obsolete syntax kept for compatibility
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_dmsr_config_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dmsr_config *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define config and mode
  DCTM_DMSR_MODE mode = fp->flags & flag_set_dctm_dmsr_config_direct ? DCTM_DMSR_MODE_DIRECT : DCTM_DMSR_MODE_NULL;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set mode
    if (dctm->SetDCMsrMode(SLOT(channel[i]), PIN(channel[i]), mode) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac measure config
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_amsr_config_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_amsr_config *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define config
  DCTM_AMSR_MODE mode = fp->flags & flag_set_dctm_amsr_config_direct ? DCTM_AMSR_MODE_DIRECT : DCTM_AMSR_MODE_NULL;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // check for measure resources
    if (!(MH_RES(channel[i]) || ML_RES(channel[i])))
      return DCTM_INVALID_SRC_STS;

    // check for redundancy
    if (dctm->GetBoard(SLOT(channel[i]))->GetACMsrMode(PIN(channel[i])) != mode)
    {
      // set config
      if (dctm->SetACMsrMode(SLOT(channel[i]), PIN(channel[i]), mode) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;

      // calculate new amplitude 
      double amplitude = dctm->GetBoard(SLOT(channel[i]))->GetACSrcAmplitude(PIN(channel[i])) * (mode == DCTM_AMSR_MODE_DIRECT ? 1.0/1.1 : 1.1);

      // reset range (if needed)
      if (dctm->SetACSrcRange(SLOT(channel[i]), PIN(channel[i]), fabs(amplitude), true) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;

      // reset amplitude
      if (dctm->SetACSrcAmplitude(SLOT(channel[i]), PIN(channel[i]), amplitude) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm dc source offset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_dsrc_offset_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dsrc_offset *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // if common mode to ground
    if (fp->flags & flag_set_dctm_dsrc_offset_ground)
    {
      // set common mode offset to ground
      if (dctm->SetDCSrcOffsetToGround(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }

    // if not to ground
    else
    {
      // set common mode offset
      if (dctm->SetDCSrcOffset(SLOT(channel[i]), PIN(channel[i]), fp->value) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
  }

  return EXTM_PASS;
}

int set_dctm_dsrc_offset_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dsrc_offset fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call site less version
    set_dctm_dsrc_offset_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac source offset
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_asrc_offset_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_asrc_offset *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set common mode offset
    if (dctm->SetACSrcOffset(SLOT(channel[i]), PIN(channel[i]), fp->offset) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

int set_dctm_asrc_offset_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_asrc_offset fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_asrc_offset_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm dc source output
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_dsrc_output_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dsrc_output *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // first assume auto ranging
  double range = fp->to;

  // check for explicit range
  if (fp->flags & flag_set_dctm_dsrc_output_max)
  {
    // check range against source level
    if (fabs(fp->max) < fabs(fp->to))
      return DCTM_INVALID_RANGE_STS;

    // define new range
    range = fp->max;
  }

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return EXTM_FAULT;

    // set dc source range
    if (dctm->SetDCSrcRange(SLOT(channel[i]), PIN(channel[i]), range) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set dc source output
    if (dctm->SetDCSrcOutput(SLOT(channel[i]), PIN(channel[i]), fp->to) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

int set_dctm_dsrc_output_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dsrc_output fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_dsrc_output_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm dc source waveform
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_dsrc_waveform_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dsrc_waveform *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define waveform
  DCTM_DSRC_WAVEFORM waveform = fp->flags & flag_set_dctm_dsrc_waveform_ramp ? DCTM_DSRC_WAVEFORM_RAMP : DCTM_DSRC_WAVEFORM_TRIANGLE;

  // define stop
  double stop = fp->flags & flag_set_dctm_dsrc_waveform_stop ? fp->stop : fp->start + fp->steps * fp->step;

  // define steps
  unsigned long steps = fp->flags & flag_set_dctm_dsrc_waveform_steps ? fp->steps : (unsigned long)((stop - fp->start) / fp->step);

  // define step
  double step = fp->flags & flag_set_dctm_dsrc_waveform_step ? fp->step : step = (stop - fp->start) / (double)steps;

  // first assume auto range
  double range = fabs(fp->start) > fabs(stop) ? fp->start : stop;

  // then check for max value
  if (fp->flags & flag_set_dctm_dsrc_waveform_max)
  {
    // check max against start and stop levels
    if (fabs(fp->max) < range)
      return DCTM_INVALID_RANGE_STS;

    // define new range
    range = fp->max;
  }

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set range
    if (dctm->SetDCSrcRange(SLOT(channel[i]), PIN(channel[i]), range) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set signal generator
    if (dctm->SetDCSrcSignalGenerator(SLOT(channel[i]), PIN(channel[i]), waveform, fp->start, steps, step) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

int set_dctm_dsrc_waveform_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dsrc_waveform fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_dsrc_waveform_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac source waveform
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_asrc_waveform_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_asrc_waveform *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define phase
  double phase = fp->flags & flag_set_dctm_asrc_waveform_phase ? fp->phase : 0.0;

  // define dc
  double dc = fp->flags & flag_set_dctm_asrc_waveform_dc ? fp->dc : 0.0;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // check for null or direct mode
    bool null = dctm->GetBoard(SLOT(channel[i]))->GetACMsrMode(PIN(channel[i])) != DCTM_AMSR_MODE_DIRECT;

    // calculate amplitude
    double amplitude = fp->amplitude * (null ? 1.1 : 1.0);

    // calculate range
    double range = fabs(amplitude) + fabs(dc);

    // then check for max value
    if (fp->flags & flag_set_dctm_asrc_waveform_max)
    {
      // check max against amplitude combined with differential offset
      if (fabs(fp->max) < range && !null)
        return DCTM_INVALID_RANGE_STS;

      // define new range
      range = fp->max;
    }

    // set range
    if (dctm->SetACSrcRange(SLOT(channel[i]), PIN(channel[i]), range, true) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set signal generator
    if (dctm->SetACSrcFundamental(SLOT(channel[i]), PIN(channel[i]), fp->frequency, amplitude, phase, dc) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

int set_dctm_asrc_waveform_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_asrc_waveform fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_asrc_waveform_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm dc measure range
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_dmsr_range_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dmsr_range *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // set dc measure range
    if (dctm->SetDCMsrRange(SLOT(channel[i]), PIN(channel[i]), fp->range) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

int set_dctm_dmsr_range_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dmsr_range fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_dmsr_range_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac measure range
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_amsr_range_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_amsr_range *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // set dc measure range
    DCTM_AMSR_MODE mode = dctm->GetBoard(SLOT(channel[i]))->GetACMsrMode(PIN(channel[i]));
    if (dctm->SetACMsrRange(SLOT(channel[i]), PIN(channel[i]), fp->range * (mode == DCTM_AMSR_MODE_DIRECT ? 1.0 : 10.0)) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

int set_dctm_amsr_range_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_amsr_range fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_amsr_range_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm dc measure filter
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_dmsr_filter_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dmsr_filter *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set filter
    for (DCTM_DMSR_FILTER filter = (DCTM_DMSR_FILTER)0 ; filter < DCTM_DMSR_FILTER_NUM ; ++filter)
      if (fp->filter <= idctm.GetDCMsrFilterFrequency(filter))
      {
        if (dctm->SetDCMsrFilter(SLOT(channel[i]), PIN(channel[i]), filter) != STISTATUS_OK)
          return DCTM_DRIVER_ERROR_STS;
        break;
      }
  }

  return EXTM_PASS;
}

int set_dctm_dmsr_filter_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dmsr_filter fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_dmsr_filter_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac measure filter
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_amsr_filter_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_amsr_filter *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set filter
    for (DCTM_AMSR_FILTER filter = (DCTM_AMSR_FILTER)0 ; filter < DCTM_AMSR_FILTER_NUM ; ++filter)
      if (fp->filter <= idctm.GetACMsrFilterFrequency(filter))
      {
        if (dctm->SetACMsrFilter(SLOT(channel[i]), PIN(channel[i]), filter) != STISTATUS_OK)
          return DCTM_DRIVER_ERROR_STS;
        break;
      }
  }

  return EXTM_PASS;
}

int set_dctm_amsr_filter_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_amsr_filter fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_amsr_filter_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm dc measure capture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_dmsr_capture_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_dmsr_capture *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set dc measure points
    if (dctm->SetDCMsrCapture(SLOT(channel[i]), PIN(channel[i]), fp->points, fp->flags & flag_set_dctm_dmsr_capture_average ? DCTM_DMSR_CAPTURE_MODE_AVERAGE : 
                              DCTM_DMSR_CAPTURE_MODE_ACQUIRE, fp->samples, fp->delay) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac measure clock
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_amsr_clock_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_amsr_clock *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set ac measure clock
    if (dctm->SetACMsrClock(SLOT(channel[i]), PIN(channel[i]), fp->flags & flag_set_dctm_amsr_clock_source ? DCTM_AMSR_CLOCK_SOURCE : DCTM_AMSR_CLOCK_MEASURE,
                            fp->flags & flag_set_dctm_amsr_clock_wait ? true : false) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;

    // set ac measure sample rate if measure clock (board based)
    if (fp->flags & flag_set_dctm_amsr_clock_at)
      if (dctm->SetACMsrSampleRate(SLOT(channel[i]), fp->at) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac measure capture
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_amsr_capture_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_amsr_capture *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define tone
  double tone = fp->flags & flag_set_dctm_amsr_capture_tone ? fp->tone : 0.0;

  // define utp average
  unsigned short utp_average = fp->flags & flag_set_dctm_amsr_capture_utp ? fp->utp : 1;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set ac measure samples and delay
    if (dctm->SetACMsrCapture(SLOT(channel[i]), PIN(channel[i]), fp->points, tone, utp_average) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// START
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// start dctm dc
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int start_dctm_dc_s(const unsigned short* channel, const unsigned short num_channels, const FP_start_dctm_dc *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define sync line
  SYNCBUS_LINE line = SYNCBUS_LINE_DISABLED;
  if (fp->flags & flag_start_dctm_dc_sync)
    line = (SYNCBUS_LINE)(fp->sync - 1);
  else if (fp->flags & flag_start_dctm_dc_syncref)
    line = SYNCBUS_LINE_1;	//	evm_get_syncref_destination_line(fp->syncref, DCTM_1_HF + *channel - 1) - 1);

  // define # of triggers
  unsigned long triggers = 0;
  if (fp->flags & flag_start_dctm_dc_times)
    triggers = fp->triggers;
  else if (fp->flags & flag_start_dctm_dc_forever)
    triggers = 0xFFFFFFFF;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // start dc src or msr
    if (fp->flags & flag_start_dctm_dc_source)
    {
      if (dctm->StartDCSrc(SLOT(channel[i]), PIN(channel[i]), line, triggers, fp->every) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
    else
    {
      if (dctm->StartDCMsr(SLOT(channel[i]), PIN(channel[i]), line, triggers, fp->every) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// start dctm ac source
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int start_dctm_ac_src_s(const unsigned short* channel, const unsigned short num_channels, const FP_start_dctm_ac_src *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define sync line
  SYNCBUS_LINE line = SYNCBUS_LINE_DISABLED;
  if (fp->flags & flag_start_dctm_ac_src_sync)
    line = (SYNCBUS_LINE)(fp->sync - 1);
  else if (fp->flags & flag_start_dctm_ac_src_syncref)
    line = SYNCBUS_LINE_1;	//	evm_get_syncref_destination_line(fp->syncref, DCTM_1_HF + *channel - 1) - 1);

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // start source
    if (dctm->StartACSrc(SLOT(channel[i]), PIN(channel[i]), line) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// start dctm ac measure
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int start_dctm_ac_msr_s(const unsigned short* channel, const unsigned short num_channels, const FP_start_dctm_ac_msr *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // define sync line
  SYNCBUS_LINE line = SYNCBUS_LINE_DISABLED;
  if (fp->flags & flag_start_dctm_ac_msr_sync)
    line = (SYNCBUS_LINE)(fp->sync - 1);
  else if (fp->flags & flag_start_dctm_ac_msr_syncref)
    line = SYNCBUS_LINE_1;	//	evm_get_syncref_destination_line(fp->syncref, DCTM_1_HF + *channel - 1) - 1);

  // define delay
  double delay = (fp->flags & flag_start_dctm_ac_msr_delay ? fp->delay : 0.0);

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // start measure
    if (dctm->StartACMsr(SLOT(channel[i]), PIN(channel[i]), line, delay) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STOP
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stop dctm dc
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int stop_dctm_dc_s(const unsigned short* channel, const unsigned short num_channels, const FP_stop_dctm_dc *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // check for dc src or msr
    if (fp->flags & flag_stop_dctm_dc_source)
    {
      // stop dc source
      if (dctm->StopDCSrc(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
    else
    {
      // stop dc measure
      if (dctm->StopDCMsr(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stop dctm ac
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int stop_dctm_ac_s(const unsigned short* channel, const unsigned short num_channels, const FP_stop_dctm_ac *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;
  
    // stop ac src or msr
    if (fp->flags & flag_stop_dctm_ac_source)
    {
      if (dctm->StopACSrc(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
    else
    {
      if (dctm->StopACMsr(SLOT(channel[i]), PIN(channel[i])) != STISTATUS_OK)
        return DCTM_DRIVER_ERROR_STS;
    }
  }

  return EXTM_PASS;
}



//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LTX ONLY CADENCE WRAPPER
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enable dctm paths
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern bool DctmPathsEnabled;
int enable_dctm_ltx_paths_s(const FP_enable_dctm_ltx_paths *fp)
{
  // enable paths
  DctmPathsEnabled = true;

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac source dac mute
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_ltx_mute_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_ltx_mute *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set range
    if (dctm->SetACSrcDACMute(SLOT(channel[i]), PIN(channel[i]), fp->flags & flag_set_dctm_ltx_mute_sine ? DCTM_ASRC_DAC_SINE : DCTM_ASRC_DAC_CORRECTION, 
                              fp->flags & flag_set_dctm_ltx_mute_on ? true : false) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac source dds
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_ltx_dds_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_ltx_dds *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set dds
    dctm->SetupACDDS(SLOT(channel[i]), DCTM_AC_DDS_SRC, fp->dds, fp->flags & flag_set_dctm_ltx_dds_reset);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm ac source filter
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_ltx_filter_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_ltx_filter *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // define filter
    DCTM_ASRC_NOTCH filter;
    if (fp->flags & flag_set_dctm_ltx_filter_bypass)
      filter = DCTM_ASRC_NOTCH_BYPASS;
    else if (fp->flags & flag_set_dctm_ltx_filter_none)
      filter = DCTM_ASRC_NOTCH_NONE;
    else
      filter = (fp->frequency == 10000.0 ? DCTM_ASRC_NOTCH_10KHZ : DCTM_ASRC_NOTCH_1KHZ);

    // set filter
    if (dctm->SetACSrcFilter(SLOT(channel[i]), (DCTM_ASRC_NOTCH)filter) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm harmonic
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_ltx_harmonic_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_ltx_harmonic *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set range
    if (dctm->SetACSrcHarmonic(SLOT(channel[i]), PIN(channel[i]), fp->harmonic, fp->amplitude, fp->flags & flag_set_dctm_ltx_harmonic_phase ? fp->phase : 0.0) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

int set_dctm_ltx_harmonic_m(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_ltx_harmonic fp[])
{
  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // call siteless version
    set_dctm_ltx_harmonic_s(&channel[i], 1, &fp[i]);
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm waveform
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_ltx_waveform_s(const unsigned short* channel, const unsigned short num_channels, const FP_set_dctm_ltx_waveform *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // loop all channels
  for (short i = 0 ; i < num_channels ; i++)
  {
    // check if valid channel
    if (!PIN(channel[i]))
      return DCTM_INVALID_CHANNEL_STS;

    // set range
    if (dctm->SetACSrcWaveform(SLOT(channel[i]), PIN(channel[i]), fp->frequency, fp->amplitude, fp->phase, fp->wave, 
                               fp->flags & flag_set_dctm_ltx_waveform_sine ? DCTM_ASRC_DAC_SINE : DCTM_ASRC_DAC_CORRECTION) != STISTATUS_OK)
      return DCTM_DRIVER_ERROR_STS;
  }

  return EXTM_PASS;
}

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// set dctm debug
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int set_dctm_ltx_debug_s(const FP_set_dctm_ltx_debug *fp)
{
  // check driver
  if (!dctm)
    return DCTM_DRIVER_NOT_FOUND_STS;

  // set debug
  if (fp->flags & flag_set_dctm_ltx_debug_on)
    dctm->SetDebug(DCTM_DEBUG_ON);
  else if (fp->flags & flag_set_dctm_ltx_debug_data)
    dctm->SetDebug(DCTM_DEBUG_DATA);
  else if (fp->flags & flag_set_dctm_ltx_debug_reg)
    dctm->SetDebug(DCTM_DEBUG_REGISTERS);
  else if (fp->flags & flag_set_dctm_ltx_debug_cal)
    dctm->SetDebug(DCTM_DEBUG_CAL_FACTORS);
  else
    dctm->SetDebug(DCTM_DEBUG_OFF);


  return EXTM_PASS;
}

