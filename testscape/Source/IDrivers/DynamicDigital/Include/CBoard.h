#ifndef CBOARD_H
#define CBOARD_H

#include "DdpCommon.h"
#include "Source/IDrivers/DynamicDigital/Include/DdpDllApi.h"

#define register_t unsigned short

typedef struct _BoardRegDef {
	short		id;
	short		page;
	short		offset;
} BoardRegDef;

typedef struct _BoardRegDef * PBoardRegDef;

class DDPDLL_API CBoard
{
public:

	CBoard();

// Low Level Register Control: basic register access

    void Init(void) {};
	const PBoardRegDef GetRegAddr (int reg) { return &((RegisterTable())[reg]); };

	virtual void AssignSlot ( unsigned short slot );

// Low Level Register Control: pin register access

// Pin Card General Control

protected:
	
	virtual const unsigned short Base ( void );	// Just in case we would need to change it

	// Note that next functions should be overwritten in order to use class.

	virtual const PBoardRegDef RegisterTable ( void ) = 0;	
	virtual const unsigned short PageShift ( void ) = 0;
	virtual const unsigned short PageOffset ( void ) = 0;

protected:
	unsigned short		m_slotNum;
//    unsigned short      m_ExecMode; // 0 - hw, 1 -emul
//    unsigned short      m_PageVal;  // page shadow
//	unsigned short		board_no;	// I think this one was slotNum

//	dpc_cal_table		cal_table;
//	dpc_nvram_info		*nvram_info;
};

#define BOARD_FLAG_ALLOW_AUTOINCREMENT		0x0001
#define DPC_BOARD_FLAG_ALLOW_AUTOINCREMENT	0x0001
#define DSQ_BOARD_FLAG_ALLOW_AUTOINCREMENT	0x0001

class DDPDLL_API BaseReference
{
public:
    virtual ~BaseReference() {}

	virtual void SetBaseBoard ( const CBoard * base );
	virtual const CBoard * GetBaseBoard ( void );

private:
	CBoard * baseBoard;
};

#endif //CBOARD_H

