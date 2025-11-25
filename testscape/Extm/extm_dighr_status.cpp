//--------------------------------------------------------------------------------------------------------------------
// extm_dighr_status.c
//--------------------------------------------------------------------------------------------------------------------
// 
// 2005-09-14 jvf   SPR 103545     - added waveform support
// 2004-05-05 jvf   SPR 81994      - update channel mapping for CXe
// 2003-09-12 jvf   SPR 77890      - change status display handling 
// 2003-02-26 jvf   SPR LTXun25859 - fix inventory implementation
// 2003-02-18 jvf   SPR LTXun25723 - fix generic code
//--------------------------------------------------------------------------------------------------------------------



//--------------------------------------------------------------------------------------------------------------------
// INCLUDES
//--------------------------------------------------------------------------------------------------------------------
// wrapper
#include "extm_dighr_driver.h"

// core
#include "StepBusIo.h"
#include "extm_tm_types.h"

// driver
#include "DspHr/DigHrIDriver.h"
#include "DspHr/DspHrBoard.h"



//--------------------------------------------------------------------------------------------------------------------
// GLOBAL
//--------------------------------------------------------------------------------------------------------------------
bool                registers_switch = false;

typedef enum        { EXTM_DRIVER_DIGHR = 11 } EXTM_DRIVERS;



//--------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES 
//--------------------------------------------------------------------------------------------------------------------
extern CHANNEL_MAP  dighr_map[DIGHR_MAX_CHANS];

extern void         IncrementTMCount (void);



//--------------------------------------------------------------------------------------------------------------------
// PROTOTYPES
//--------------------------------------------------------------------------------------------------------------------
int               channel_info(void);
int               waveforms_info(void);
int               registers_info(void);



//--------------------------------------------------------------------------------------------------------------------
// STATUS DISPLAY CALLS 
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// INIT_EXTM_STATUS
//--------------------------------------------------------------------------------------------------------------------
int init_extm_status()
{
  // install driver (if simulator)
  if (EXTM_SIM == 1)
    IncrementTMCount();

  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// GET_EXTM_STATUS
//--------------------------------------------------------------------------------------------------------------------
int gen_extm_status()
{
  if (channel_info() != EXTM_PASS)
    return DIGHR_DRIVER_ERROR_STS;

  waveforms_info();

  if (registers_switch)
    return DIGHR_DRIVER_ERROR_STS;

  return EXTM_PASS;
}


//--------------------------------------------------------------------------------------------------------------------
// EXTM_SWITCHES
//--------------------------------------------------------------------------------------------------------------------
int extm_switches(char *ap)
{
  // -registers switch
  registers_switch = false;
  if (strstr(ap, " -registers"))
    registers_switch = true;
 
  return EXTM_PASS;
}



//--------------------------------------------------------------------------------------------------------------------
// LOCAL CALLS 
//--------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------
// CHANNEL INFO 
//--------------------------------------------------------------------------------------------------------------------
int channel_info(void)
{
  // local variables
  char *clock[]      = {"SCB", "DDS A", "DDS B", "", "", "", "", "", "SYNC1", "SYNC2", "SYNC3", "SYNC4", "SYNC5", "SYNC6", "SYNC7", "SYNC8"};
  char *range[]      = {"6V", "3V", "1.5V", "0.75V", "0.375V"};
  char *filter[]     = {"OFF", "ANTIALIAS", "NOISE REDUCTION", "NOTCH", "ANTIALIAS + NOTCH",
                        "NOISE REDUCTION + NOTCH"};
  char *connection[] = {"DUT SE+", "DUT SE-", "DUT BAL", "AUX SE+", "AUX SE-", "AUX BAL", "ANA BUS SE+", "ANA BUS SE-",
                        "ANA BUS BAL", "CAL BUS SE+", "CAL BUS SE-", "CAL BUS BAL", "DISCONNECTED"};
  char *trigger[]    = {"CPU", "SYNC1", "SYNC2", "SYNC3", "SYNC4", "SYNC5", "SYNC6", "SYNC7", "SYNC8", "SOFTWARE"};
  char *mode[]       = {"SINEWAVE", "SQUAREWAVE", "OFF"};
  char *marker[]     = {"DISABLED", "1", "2", "BOTH"};

  short chan, slot, pin;
                        
  // channel info table
  // caption
  sd_printf("<caption>High Resolution Digitizer</caption>");

  // table header
  sd_printf("<chan_header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Status&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Points&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Clock&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Frequency&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Offset&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Range&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Filter&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Connection&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Trigger&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;PClock Mode&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;PClock Frequency&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Marker&nbsp</th>");
  sd_printf("</chan_header>");

  // channel info
  for (chan = 1 ; chan <= DIGHR_MAX_CHANS ; chan++)
  {
    // for available channels 
    if (dighr_map[chan-1].slot > 0)
    {
      // get hardware info
      slot = dighr_map[chan-1].slot;
      pin = dighr_map[chan-1].pin;

      // channel number
      sd_printf("<chan id=%d>", chan);

      // status
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", DigHrBoard(slot)->GetRunning(pin) ? "ACTIVE" : "IDLE");

      // points
      sd_printf("<td><center>&nbsp;");
      if (0 != DigHrBoard(slot)->GetPoints(pin))
        sd_printf("%d", DigHrBoard(slot)->GetPoints(pin));
      else
        sd_printf("N/A");
      sd_printf("&nbsp</center></td>");

      // clock
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", clock[DigHrBoard(slot)->GetClock(pin)]);

      // clock frequency
      sd_printf("<td><center>&nbsp;");
      if (DSPHR_CLOCK_A == DigHrBoard(slot)->GetClock(pin))
        sd_printf("%lfHz", DigHrBoard(slot)->GetFrequency(DSPHR_DDS_A));
      else if (DSPHR_CLOCK_B == DigHrBoard(slot)->GetClock(pin))
        sd_printf("%lfHz", DigHrBoard(slot)->GetFrequency(DSPHR_DDS_B));
      else if (DSPHR_CLOCK_SCB == DigHrBoard(slot)->GetClock(pin))
        sd_printf("N/A");
      else
        sd_printf("EXTERNAL");
      sd_printf("&nbsp</center></td>");

      // offset
      sd_printf("<td><center>&nbsp;%fV&nbsp</center></td>", DigHrBoard(slot)->GetOffset(pin));

      // range
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", range[DigHrBoard(slot)->GetRange(pin)]);

      // filter
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", filter[DigHrBoard(slot)->GetFilter(pin)]);

      // connection
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", connection[DigHrBoard(slot)->GetConnection(pin)]);

      // trigger
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", trigger[DigHrBoard(slot)->GetTrigger(pin)]);

      // pclock mode
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", mode[DigHrBoard(slot)->GetMode()]);

      // pclock frequency
      sd_printf("<td><center>&nbsp;%lfHz&nbsp</center></td>", DigHrBoard(slot)->GetFrequency(DSPHR_DDS_P));

      // markers
      sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", marker[DigHrBoard(slot)->GetMarker(pin)]);

      sd_printf("</chan>");
    }
  }
  
  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// WAVEFORMS INFO
//---------------------------------------------------------------------------------------------------------------------
int waveforms_info(void)
{
  // check for waveforms
  bool waveforms = false;
  for (short chan = 1 ; chan <= DIGHR_MAX_CHANS ; chan++)
    if (dighr_map[chan-1].slot > 0)
      if (DigHrBoard(dighr_map[chan-1].slot)->GetWaveforms(dighr_map[chan-1].pin) > 0)
      {
        waveforms = true;
        break;
      }
        
  // if we have waveforms
  if (waveforms)
  {
    // caption
    sd_printf("&nbsp;<br><br><caption>Waveforms</caption>");

    // header
    sd_printf("<chan_header>");
    sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Waveform&nbsp</th>");
    sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Points&nbsp</th>");
    sd_printf("</chan_header>");

    // for each channel
    for (short chan = 1 ; chan <= DIGHR_MAX_CHANS ; chan++)
    {
      // check if channel is present and if there are waveforms
      if (dighr_map[chan-1].slot > 0)
      {
        // get hardware info
        short slot = dighr_map[chan-1].slot;
        short pin = dighr_map[chan-1].pin;

        // for each waveform
        for (short index = 0 ; index < DigHrBoard(slot)->GetWaveforms(pin) ; index++)
        {
          // channel info
          sd_printf("<chan id=%d>", chan);

          // name
          sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", DigHrBoard(slot)->GetWaveformName(pin, index));

          // points
          sd_printf("<td><center>&nbsp;%ld&nbsp</center></td>", DigHrBoard(slot)->GetWaveformPoints(pin, index));

          sd_printf("</chan>");
        }
      }
    }
  }

  return EXTM_PASS;
}


//---------------------------------------------------------------------------------------------------------------------
// REGISTERS INFO
//---------------------------------------------------------------------------------------------------------------------
int registers_info(void)
{
  // local variables
  unsigned short  reg;
  short           chan, i, j;
  char            s[20];
 
  struct regmap
  {
    char name[50];
    unsigned short address;
    unsigned short value;
    unsigned short mask;
  };

  struct regmap regs[] = {{"Board ID",                              0x0000, 0x009E, 0xFFFF},
                          {"Board Inventory EEPROM",                0x0001, 0x0000, 0xFF86},
                          {"Board Interrupt Enable",                0x0002, 0x0000, 0x0006},
                          {"Board Interrupt",                       0x0003, 0x0000, 0x0007},
                          {"Board Control",                         0x0008, 0x0000, 0x0101},
                          {"SyncBus Transceiver Direction Control", 0x0009, 0x0000, 0x00FF},
                          {"Waveform Memory",                       0x000A, 0x0000, 0x000F},
                          {"Waveform Memory Data",                  0x000B, 0x0000, 0x00FF},
                          {"Waveform Memory Wait Count Select",     0x000C, 0x000A, 0x001F},
                          {"PLL Configuration",                     0x000D, 0x0000, 0x0107},
                          {"DUT Relay",                             0x0046, 0x003F, 0x003F},
                          {"Analog Bus Relay",                      0x0047, 0x000F, 0x000F},
                          {"Cal Bus Relay",                         0x0048, 0x007F, 0x007F},
                          {"Channel Sample Clock Select",           0x0080, 0x0000, 0x000F},
                          {"Channel DMA Control",                   0x0081, 0x0000, 0x0007},
                          {"Channel DMA Address Low",               0x0082, 0x0000, 0xFFFF},
                          {"Channel DMA Address High",              0x0083, 0x0000, 0x0007},
                          {"Channel DMA Data Low",                  0x0084, 0x0000, 0xFFFF},
                          {"Channel DMA Data High",                 0x0085, 0x0000, 0x0003},
                          {"Channel SyncBus Control",               0x0086, 0x0000, 0x00FF},
                          {"Digitizer Source Code Version",         0x0100, 0x0000, 0x00FF},
                          {"Digitizer Control",                     0x0101, 0x0000, 0x03FF},
                          {"Digitizer Starting Address Low",        0x0102, 0x0000, 0xFFFF},
                          {"Digitizer Starting Address High",       0x0103, 0x0000, 0x0003},
                          {"Digitizer Length Low",                  0x0104, 0x0000, 0xFFFF},
                          {"Digitizer Length High",                 0x0105, 0x0000, 0x0003},
                          {"Digitizer Status",                      0x0106, 0x0000, 0x0001},
                          {"Digitizer Offset DAC",                  0x0142, 0x8000, 0xFFFF},
                          {"Digitizer Relay",                       0x0143, 0x10E7, 0xFFFF}};  
  
  // caption
  sd_printf("&nbsp;<br><caption>Registers</caption>");

  // table header
  sd_printf("<header>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Channel&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Name&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Address&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Init Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;HEX Value&nbsp</th>");
  sd_printf("<th bgcolor=#00FF00 align=center>&nbsp;Binary Value&nbsp</th>");
  sd_printf("</header>");
  
  // for every channel 
  for (chan = 1 ; chan <= DIGHR_MAX_CHANS ; chan++)
  {
    // if channel is present
    if (dighr_map[chan-1].slot > 0)
    {
      // channel number
      sd_printf("<tr><td valign=middle rowspan=29><center>&nbsp;%d&nbsp</center></td>", chan);

      // for every register
      for (i = 0 ; i < 29 ; i++)
      {
        // register name
        sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", regs[i].name);

        // register address
        sd_printf("<td><center>&nbsp;%04X&nbsp</center></td>", regs[i].address);

        // default register value
        sd_printf("<td><center>&nbsp;%04X&nbsp</center></td>", regs[i].value);
          
        // read register
        ReadRegister(dighr_map[chan-1].slot, regs[i].address, &reg);

        // hex value
        sd_printf("<td><center>&nbsp;%04X&nbsp</center></td>", reg);

        // binary value
        strcpy(s, "");
        for (j = 15 ; j >= 0 ; j--)
        {
          strcat(s, (regs[i].mask & (1 << j) ? ((reg & (1 << j)) ? "1" : "0") : "-"));
          if (!(j % 4))
            strcat(s, " ");
        }
        sd_printf("<td><center>&nbsp;%s&nbsp</center></td>", s);

        sd_printf("</tr>");
      }
    }
  }
  
  return EXTM_PASS;
}
