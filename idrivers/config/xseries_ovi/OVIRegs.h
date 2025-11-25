#include "testerbus/xdb/RegTypes.h"

#ifdef INSTALL_REGTABLE
#define defReg(regName,regAddr)	 \
  myRegs.add(new XDB::RegisterInfo(#regName, regAddr, 0, 0xffff))
#else
#define defReg(regName,regAddr)	 \
  const XDB::REG_ADDR_TYPE regName = regAddr
#endif

namespace LTXC {
  namespace XSeries_OVI {
    namespace BIG {
      namespace OVI {
   // Begin Module Big_Address
#ifdef INSTALL_REGTABLE
	void installRegTable(XDB::RegisterTable *tbl) {
	  XDB::RegisterTable &myRegs = tbl->addLevel("OVI");
#endif
	  defReg(BOARD_ID, 0x0000);
	  defReg(INVENTORY_EEPROM, 0x0001);
	  defReg(VI_SYNCBUS_CONTROL, 0x0008);
	  defReg(VI_CONTROL_STATUS, 0x0009);
	  defReg(ALARM_REGISTER, 0x000A);
	  defReg(AVERAGE_DELAY, 0x000B);
	  defReg(AVERAGE_NUMBER, 0x000C);
	  defReg(SAMPLE_COUNT, 0x000D);
	  defReg(MUX_CONTROL_REGISTER, 0x000E);
	  defReg(TEMPERATURE_REGISTER, 0x000F);
	  defReg(DATAFIFO, 0x0020);
	  defReg(ADC_DIAGNOSTICS, 0x0021);
	  defReg(FORCE_RELAYS, 0x0048);
	  defReg(SENSE_RELAYS, 0x0049);
	  defReg(CALIBRATION_RELAYS, 0x004A);
	  defReg(CBITS, 0x004B);
	  defReg(ANALOG_BUS_RELAYS, 0x004C);
	  defReg(CHANNEL0_CONTROL, 0x0050);
	  defReg(CHANNEL1_CONTROL, 0x0051);
	  defReg(CHANNEL2_CONTROL, 0x0052);
	  defReg(CHANNEL3_CONTROL, 0x0053);
	  defReg(CHANNEL4_CONTROL, 0x0054);
	  defReg(CHANNEL5_CONTROL, 0x0055);
	  defReg(CHANNEL6_CONTROL, 0x0056);
	  defReg(CHANNEL7_CONTROL, 0x0057);
	  defReg(FORCE0_DAC, 0x0058);
	  defReg(FORCE1_DAC, 0x0059);
	  defReg(FORCE2_DAC, 0x005A);
	  defReg(FORCE3_DAC, 0x005B);
	  defReg(FORCE4_DAC, 0x005C);
	  defReg(FORCE5_DAC, 0x005D);
	  defReg(FORCE6_DAC, 0x005E);
	  defReg(FORCE7_DAC, 0x005F);
	  defReg(CLAMP0A_DAC, 0x0060);
	  defReg(CLAMP0B_DAC, 0x0061);
	  defReg(CLAMP1A_DAC, 0x0062);
	  defReg(CLAMP1B_DAC, 0x0063);
	  defReg(CLAMP2A_DAC, 0x0064);
	  defReg(CLAMP2B_DAC, 0x0065);
	  defReg(CLAMP3A_DAC, 0x0066);
	  defReg(CLAMP3B_DAC, 0x0067);
	  defReg(CLAMP4A_DAC, 0x0068);
	  defReg(CLAMP4B_DAC, 0x0069);
	  defReg(CLAMP5A_DAC, 0x006A);
	  defReg(CLAMP5B_DAC, 0x006B);
	  defReg(CLAMP6A_DAC, 0x006C);
	  defReg(CLAMP6B_DAC, 0x006D);
	  defReg(CLAMP7A_DAC, 0x006E);
	  defReg(CLAMP7B_DAC, 0x006F);
#ifdef INSTALL_REGTABLE
	return;
	}
#endif
      } // namespace OVI
#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        OVI::installRegTable(tbl);

        return;
      }
#endif // INSTALL_REGTABLE
    }
  }
}
