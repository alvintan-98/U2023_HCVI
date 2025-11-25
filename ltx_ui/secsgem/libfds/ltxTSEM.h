#ifndef _H_ltxTSEM
#define _H_ltxTSEM
#include <stddef.h>
#include <set>

#include "ltxContext.h"
#include "fusion.h"

class ltxTSEM;

/* 
 * state base class
 */
class ltxTSEMState {
public:

	enum TsemState_e
	{
		tsemGemReady,
		tsemInit,
		tsemInitAlarm,
		tsemIdle,
		tsemIdleAlarm,
		tsemSettingUp,
		tsemReady,
		tsemDieTest,
		tsemLotTest,
		tsemStopping,
		tsemPausing,
		tsemPaused,
		tsemAlarmPaused,
		tsemResetting,
		tsemNone
	};

	struct TsemStateTxt_t
	{
		TsemState_e			eState;
		const char *			pcText;
	};

	static struct TsemStateTxt_t m_TsemStateTxt[];

	enum TsemTransition_e
	{
		tsem00 = ProcessStateModelEvent00,
		tsem01,
		tsem02,
		tsem03,
		tsem04,
		tsem05,
		tsem06,
		tsem07,
		tsem08,
		tsem09,
		tsem10,
		tsem11,
		tsem12,
		tsem13,
		tsem14,
		tsem15,
		tsem16,
		tsem17,
		tsem18,
		tsem19,
		tsem20,
		tsem21,
		tsem22,
		tsem23,
		tsem24
	};

	static TsemState_e		m_tsemProcActive[];

	static TsemState_e		m_tsemProcess[];

	static TsemState_e		m_tsemPause[];

	static TsemState_e		m_tsemExec[];

	ltxTSEMState(TsemState_e eState = tsemNone) : m_eState( eState ) {};
	
	static
	bool
	InTsemProcActive
	(
		TsemState_e			eState
	);

	static
	bool
	InTsemProcess
	(
		TsemState_e			eState
	);

	static
	bool
	InTsemPause
	(
		TsemState_e			eState
	);
	
	static
	bool
	InTsemExec
	(
		TsemState_e			eState
	);
	
	const char * 
	StateName() 
	{ 
		return(m_TsemStateTxt[m_eState].pcText); 
	}

	const ltxTSEMState::TsemState_e	
	StateNum()
	{ 
		return m_eState; 
	}

	virtual bool restartTester(ltxTSEM& s);				// event 0
	virtual bool initComplete(ltxTSEM& s);				// event 1
	virtual bool PPSelect(ltxTSEM& s);					// event 2
	virtual bool setupDone(ltxTSEM& s);					// event 3
	virtual bool start(ltxTSEM& s);						// event 4
	virtual bool diceDoneAck(ltxTSEM& s);				// event 5
	virtual bool startLot(ltxTSEM& s);					// event 7
	virtual bool unload(ltxTSEM& s);					// event 8
	virtual bool unloaded(ltxTSEM& s);					// event 9
	virtual bool pause(ltxTSEM& s);						// event 10
	virtual bool paused(ltxTSEM& s);					// event 11
	virtual bool resume(ltxTSEM& s);					// event 12
	virtual bool alarm(ltxTSEM& s);						// event 13
	virtual bool alarmsClear(ltxTSEM& s);				// event 14
	virtual bool reset(ltxTSEM& s);						// event 15
	virtual bool resetDone(ltxTSEM& s);					// event 16
	virtual bool endLot(ltxTSEM& s);					// event 17

private:
	TsemState_e				m_eState;
};

/* 
 * state machine process states class declarations
 */
class ltxTSEM_GemReadyState : public ltxTSEMState {
public:
	ltxTSEM_GemReadyState() : ltxTSEMState( tsemGemReady ){};

	/* event methods this state will handle
	 */
	virtual bool restartTester(ltxTSEM&);
};

class ltxTSEM_InitState : public ltxTSEMState {
public:
	ltxTSEM_InitState() : ltxTSEMState( tsemInit ){};

	/* event methods this state will handle
	 */
	virtual bool alarm(ltxTSEM&);
	virtual bool initComplete(ltxTSEM&);
};

class ltxTSEM_InitwAlarmState : public ltxTSEMState {
public:
	ltxTSEM_InitwAlarmState() : ltxTSEMState( tsemInitAlarm ){};

	/* event methods this state will handle
	 */
	virtual bool alarmsClear(ltxTSEM&);
};

class ltxTSEM_IdleState : public ltxTSEMState {
public:
	ltxTSEM_IdleState() : ltxTSEMState( tsemIdle ){};

	/* event methods this state will handle
	 */
	virtual bool alarm(ltxTSEM&);
	virtual bool PPSelect(ltxTSEM&);
//	virtual bool restartTester(ltxTSEM&);
};

class ltxTSEM_IdlewAlarmState : public ltxTSEMState {
public:
	ltxTSEM_IdlewAlarmState() : ltxTSEMState( tsemIdleAlarm ){};

	/* event methods this state will handle
	 */
	virtual bool alarmsClear(ltxTSEM&);
};

class ltxTSEM_SettingUpState : public ltxTSEMState {
public:
	ltxTSEM_SettingUpState() : ltxTSEMState( tsemSettingUp ){};

	/* event methods this state will handle
	 */
	virtual bool setupDone(ltxTSEM&);
	virtual bool unload(ltxTSEM&);
	virtual bool alarm(ltxTSEM&);
};

class ltxTSEM_ReadyState : public ltxTSEMState {
public:
	ltxTSEM_ReadyState() : ltxTSEMState( tsemReady ){};

	/* event methods this state will handle
	 */
	virtual bool start(ltxTSEM&);
	virtual bool startLot(ltxTSEM&);
	virtual bool unload(ltxTSEM&);
	virtual bool alarm(ltxTSEM&);
};

class ltxTSEM_DieTestState : public ltxTSEMState {
public:
	ltxTSEM_DieTestState() : ltxTSEMState( tsemDieTest ){};

	/* event methods this state will handle
	 */
	virtual bool diceDoneAck(ltxTSEM&);
	virtual bool alarm(ltxTSEM&);
	virtual bool reset(ltxTSEM&);
};

class ltxTSEM_LotTestState : public ltxTSEMState {
public:
	ltxTSEM_LotTestState() : ltxTSEMState( tsemLotTest ){};

	/* event methods this state will handle
	 */
	virtual bool pause(ltxTSEM& s);
	virtual bool alarm(ltxTSEM&);
	virtual bool reset(ltxTSEM&);
	virtual bool endLot(ltxTSEM&);
};

class ltxTSEM_StoppingState : public ltxTSEMState {
public:
	ltxTSEM_StoppingState() : ltxTSEMState( tsemStopping ){};

	/* event methods this state will handle
	 */
	virtual bool unloaded(ltxTSEM&);
	virtual bool alarm(ltxTSEM&);
};

class ltxTSEM_PausingState : public ltxTSEMState {
public:
	ltxTSEM_PausingState() : ltxTSEMState( tsemPausing ){};

	/* event methods this state will handle
	 */
	virtual bool alarm(ltxTSEM&);
	virtual bool paused(ltxTSEM& s);
	virtual bool reset(ltxTSEM&);
};

class ltxTSEM_PausedState : public ltxTSEMState {
public:
	ltxTSEM_PausedState() : ltxTSEMState( tsemPaused ){};

	/* event methods this state will handle
	 */
	virtual bool alarm(ltxTSEM&);
	virtual bool resume(ltxTSEM&);
	virtual bool reset(ltxTSEM&);
};

class ltxTSEM_AlarmPausedState : public ltxTSEMState {
public:
	ltxTSEM_AlarmPausedState() : ltxTSEMState( tsemAlarmPaused ){};

	/* event methods this state will handle
	 */
	virtual bool alarmsClear(ltxTSEM&);
	virtual bool reset(ltxTSEM&);
};

class ltxTSEM_ResettingState : public ltxTSEMState {
public:
	ltxTSEM_ResettingState() : ltxTSEMState( tsemResetting ){};

	/* event methods this state will handle
	 */
	virtual bool resetDone(ltxTSEM&);
};

class ltxTSEM : public ltxContext {
public:
	static ltxTSEM_GemReadyState	GemReadyState;
	static ltxTSEM_InitState		InitState;
	static ltxTSEM_InitwAlarmState	InitwAlarmState;
	static ltxTSEM_IdleState		IdleState;
	static ltxTSEM_IdlewAlarmState	IdlewAlarmState;
	static ltxTSEM_SettingUpState	SettingUpState;
	static ltxTSEM_ReadyState		ReadyState;
	static ltxTSEM_DieTestState		DieTestState;
	static ltxTSEM_LotTestState		LotTestState;
	static ltxTSEM_StoppingState	StoppingState;
	static ltxTSEM_PausingState		PausingState;
	static ltxTSEM_PausedState		PausedState;
	static ltxTSEM_AlarmPausedState	AlarmPausedState;
	static ltxTSEM_ResettingState	ResettingState;

	ltxTSEM();// default constructor

	bool alarmsClear() 
	{
		return itsState->alarmsClear(*this);
	}
	bool diceDoneAck() 
	{
		return itsState->diceDoneAck(*this);
	}
	bool start() 
	{
		return itsState->start(*this);
	}
	bool startLot() 
	{
		return itsState->startLot(*this);
	}
	bool endLot() 
	{
		return itsState->endLot(*this);
	}
	bool setupDone() 
	{
		return itsState->setupDone(*this);
	}
	bool reset() 
	{
		return itsState->reset(*this);
	}
	bool resetDone() 
	{
		return itsState->resetDone(*this);
	}
	bool PPSelect() 
	{
		return itsState->PPSelect(*this);
	}
	bool alarm() 
	{
		return itsState->alarm(*this);
	}
	bool initComplete() 
	{
		return itsState->initComplete(*this);
	}
	bool restartTester() 
	{
		return itsState->restartTester(*this);
	}
	bool unload() 
	{
		return itsState->unload(*this);
	}
	bool unloaded() 
	{
		return itsState->unloaded(*this);
	}
	bool pause() 
	{
		return itsState->pause(*this);
	}
	bool paused() 
	{
		return itsState->paused(*this);
	}
	bool resume() 
	{
		return itsState->resume(*this);
	}

	void 
	setState
	(
		ltxTSEMState& theState
	); 

	void
	setTrans
	(
		ltxTSEMState::TsemTransition_e	newTrans
	);

	ltxTSEMState& GetState() const 
	{
		return *itsState;
	};

	private:
		ltxTSEMState*					itsState;
		ltxTSEMState*					savedState;
		ltxTSEMState::TsemTransition_e	eTrans;
};
#endif
