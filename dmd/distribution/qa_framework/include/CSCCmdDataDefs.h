#ifndef __CSC_CMD_DATA_DEFS___
#define __CSC_CMD_DATA_DEFS___

namespace cscCmdData {
enum eXMLObjectType {
	CmdCharCollection,
	CmdStringCollection,
	CmdIntCollection,
	CmdLongLongCollection,
	CmdDoubleCollection,
	CmdUintStringMap,
	CmdStringStringMap,
	QaCriteriaOptions,
	QafFilterOptions,
	XML_UNKNOWN
};

enum MULT {
	MULT_NONE = 0,
	MULT_PICO,
	MULT_NANO,
	MULT_MICRO,
	MULT_MILI,
	MULT_KILO,
	MULT_MEGA,
	MULT_GIGA
};

enum UNIT {
	UNIT_NONE = 0,
	UNIT_AMP,
	UNIT_SECOND,
	UNIT_VOLT
};

}; // namespace

#endif
