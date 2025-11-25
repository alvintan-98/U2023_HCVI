/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:39 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */

// Library includes

// Program includes
#include "ltxTSEM.h"
#include "trace.h"


//////////////////////////////////////////////////////////////////////

ltxTSEMState::TsemState_e ltxTSEMState::m_tsemProcActive[] = 
{
	ltxTSEMState::tsemSettingUp, 
	ltxTSEMState::tsemReady,
    ltxTSEMState::tsemDieTest, 
    ltxTSEMState::tsemLotTest, 
	ltxTSEMState::tsemStopping,
	ltxTSEMState::tsemPausing,
	ltxTSEMState::tsemPaused,
	ltxTSEMState::tsemAlarmPaused,
	ltxTSEMState::tsemResetting,
	ltxTSEMState::tsemNone,
};

ltxTSEMState::TsemState_e ltxTSEMState::m_tsemProcess[] = 
{
	ltxTSEMState::tsemSettingUp, 
	ltxTSEMState::tsemReady,
    ltxTSEMState::tsemDieTest, 
    ltxTSEMState::tsemLotTest, 
	ltxTSEMState::tsemStopping,
	ltxTSEMState::tsemNone,
};

ltxTSEMState::TsemState_e ltxTSEMState::m_tsemPause[] = 
{
	ltxTSEMState::tsemPausing,
	ltxTSEMState::tsemPaused,
	ltxTSEMState::tsemAlarmPaused,
	ltxTSEMState::tsemNone,
};

ltxTSEMState::TsemState_e ltxTSEMState::m_tsemExec[] = 
{
    ltxTSEMState::tsemDieTest, 
    ltxTSEMState::tsemLotTest,
	ltxTSEMState::tsemNone,
};

struct ltxTSEMState::TsemStateTxt_t ltxTSEMState::m_TsemStateTxt[] = 
{
	{ ltxTSEMState::tsemGemReady,		"tsemGemReady"		},
	{ ltxTSEMState::tsemInit,			"tsemInit"			},
	{ ltxTSEMState::tsemInitAlarm,		"tsemInitAlarm"		},
	{ ltxTSEMState::tsemIdle,			"tsemIdle"			},
	{ ltxTSEMState::tsemIdleAlarm,		"tsemIdleAlarm"		},
	{ ltxTSEMState::tsemSettingUp,		"tsemSettingUp"		},
	{ ltxTSEMState::tsemReady,			"tsemReady"			},
	{ ltxTSEMState::tsemDieTest,		"tsemDieTest"		},
	{ ltxTSEMState::tsemLotTest,		"tsemLotTest"		},
	{ ltxTSEMState::tsemStopping,		"tsemStopping"		},
	{ ltxTSEMState::tsemPausing,		"tsemPausing"		},
	{ ltxTSEMState::tsemPaused,			"tsemPaused"		},
	{ ltxTSEMState::tsemAlarmPaused,	"tsemAlarmPaused"	},
	{ ltxTSEMState::tsemResetting,		"tsemResetting"		},
	{ ltxTSEMState::tsemNone,			"tsemNone"			},
};

ltxTSEM_GemReadyState		ltxTSEM::GemReadyState;
ltxTSEM_InitState			ltxTSEM::InitState;
ltxTSEM_InitwAlarmState		ltxTSEM::InitwAlarmState;
ltxTSEM_IdleState			ltxTSEM::IdleState;
ltxTSEM_IdlewAlarmState		ltxTSEM::IdlewAlarmState;
ltxTSEM_SettingUpState		ltxTSEM::SettingUpState;
ltxTSEM_ReadyState			ltxTSEM::ReadyState;
ltxTSEM_DieTestState		ltxTSEM::DieTestState;
ltxTSEM_LotTestState		ltxTSEM::LotTestState;
ltxTSEM_StoppingState		ltxTSEM::StoppingState;
ltxTSEM_PausingState		ltxTSEM::PausingState;
ltxTSEM_PausedState			ltxTSEM::PausedState;
ltxTSEM_AlarmPausedState	ltxTSEM::AlarmPausedState;
ltxTSEM_ResettingState		ltxTSEM::ResettingState;

//////////////////////////////////////////////////////////////////////
///	Contructor
//////////////////////////////////////////////////////////////////////
ltxTSEM::ltxTSEM ()
:
	itsState( &GemReadyState )
{

} 

//////////////////////////////////////////////////////////////////////
void 
ltxTSEM::setState
(
	ltxTSEMState& theState
) 
{
	trace(TRACEEVT,"%s -> %s",itsState->StateName(),theState.StateName());

	reportTSEMChange( itsState->StateNum(), theState.StateNum(), eTrans );
	itsState = &theState;
}

//////////////////////////////////////////////////////////////////////
void
ltxTSEM::setTrans
(
	ltxTSEMState::TsemTransition_e	newTrans
)
{
	eTrans = newTrans;

	if(newTrans == ltxTSEMState::tsem16 || newTrans == ltxTSEMState::tsem14)
	{
		savedState = itsState;
	}
	else if(newTrans == ltxTSEMState::tsem17 || newTrans == ltxTSEMState::tsem15)
	{
		//itsState = savedState;
                setState(*savedState);
	}
}

/* 
 * base class default method implementations
 */
bool
ltxTSEMState::restartTester (ltxTSEM & s) 
{
  s.FSMError ("restartTester", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::initComplete (ltxTSEM & s) 
{
  s.FSMError ("initComplete", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::PPSelect (ltxTSEM & s) 
{
  s.FSMError ("PPSelect", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::setupDone (ltxTSEM & s) 
{
  s.FSMError ("setupDone", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::start (ltxTSEM & s) 
{
  s.FSMError ("start", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::diceDoneAck (ltxTSEM & s) 
{
  s.FSMError ("diceDoneAck", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::startLot (ltxTSEM & s) 
{
  s.FSMError ("startLot", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::endLot (ltxTSEM & s) 
{
  s.FSMError ("endLot", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::unload (ltxTSEM & s) 
{
  s.FSMError ("unload", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::unloaded (ltxTSEM & s) 
{
  s.FSMError ("unloaded", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::pause (ltxTSEM & s) 
{
  s.FSMError ("pause", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::paused (ltxTSEM & s) 
{
  s.FSMError ("paused", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::resume (ltxTSEM & s) 
{
  s.FSMError ("resume", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::alarm (ltxTSEM & s) 
{
  s.FSMError ("alarm", s.GetState ().StateName ());
  return false;
} 
//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::alarmsClear (ltxTSEM & s) 
{
  s.FSMError ("alarmsClear", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::reset (ltxTSEM & s) 
{
  s.FSMError ("reset", s.GetState ().StateName ());
  return false;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEMState::resetDone (ltxTSEM & s) 
{
  s.FSMError ("resetDone", s.GetState ().StateName ());
  return false;
} 

/* 
 * ltxTSEM substates class method implementations (overridden)
 */
//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_GemReadyState::restartTester (ltxTSEM & s)
{
	s.setTrans(tsem00);
	s.setState (ltxTSEM::InitState);
	s.handleRestart();
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_InitState::initComplete (ltxTSEM & s)
{
	s.setTrans(tsem01);
	s.setState (ltxTSEM::IdleState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_InitState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem19);
	s.setState (ltxTSEM::InitwAlarmState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_InitwAlarmState::alarmsClear (ltxTSEM & s)
{
	s.setTrans(tsem20);
	s.setState (ltxTSEM::InitState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_IdleState::PPSelect (ltxTSEM & s)
{
	s.setTrans(tsem02);
	s.setState (ltxTSEM::SettingUpState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_IdleState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem22);
	s.setState (ltxTSEM::IdlewAlarmState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_IdlewAlarmState::alarmsClear (ltxTSEM & s)
{
	s.setTrans(tsem21);
	s.setState (ltxTSEM::IdleState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_SettingUpState::setupDone (ltxTSEM & s)
{
	s.setTrans(tsem03);
	s.setState (ltxTSEM::ReadyState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_SettingUpState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem16);
	s.setState (ltxTSEM::AlarmPausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_SettingUpState::unload (ltxTSEM & s)
{
	s.setTrans(tsem24);
	s.setState (ltxTSEM::StoppingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_ReadyState::start (ltxTSEM & s)
{
	s.setTrans(tsem04);
	s.setState (ltxTSEM::DieTestState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_ReadyState::startLot (ltxTSEM & s)
{
	s.setTrans(tsem06);
	s.setState (ltxTSEM::LotTestState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_ReadyState::unload (ltxTSEM & s)
{
	s.setTrans(tsem09);
	s.setState (ltxTSEM::StoppingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_ReadyState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem16);
	s.setState (ltxTSEM::AlarmPausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_DieTestState::diceDoneAck (ltxTSEM & s)
{
	s.setTrans(tsem05);
	s.setState (ltxTSEM::ReadyState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_DieTestState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem16);
	s.setState (ltxTSEM::AlarmPausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_DieTestState::reset (ltxTSEM & s)
{
	s.setTrans(tsem08);
	s.setState (ltxTSEM::ResettingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_LotTestState::pause (ltxTSEM & s)
{
	s.setTrans(tsem11);
	s.setState (ltxTSEM::PausingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_LotTestState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem16);
	s.setState (ltxTSEM::AlarmPausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_LotTestState::reset (ltxTSEM & s)
{
	s.setTrans(tsem08);
	s.setState (ltxTSEM::ResettingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_LotTestState::endLot (ltxTSEM & s)
{
	s.setTrans(tsem07);
	s.setState (ltxTSEM::ReadyState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_StoppingState::unloaded (ltxTSEM & s)
{
	s.setTrans(tsem10);
	s.setState (ltxTSEM::IdleState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_StoppingState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem16);
	s.setState (ltxTSEM::AlarmPausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_PausingState::paused (ltxTSEM & s)
{
	s.setTrans(tsem12);
	s.setState (ltxTSEM::PausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_PausingState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem14);
	s.setState (ltxTSEM::AlarmPausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_PausingState::reset (ltxTSEM & s)
{
	s.setTrans(tsem18);
	s.setState (ltxTSEM::ResettingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_PausedState::resume (ltxTSEM & s)
{
	s.setTrans(tsem13);
	s.setState (ltxTSEM::LotTestState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_PausedState::alarm (ltxTSEM & s)
{
	s.setTrans(tsem14);
	s.setState (ltxTSEM::AlarmPausedState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_PausedState::reset (ltxTSEM & s)
{
	s.setTrans(tsem18);
	s.setState (ltxTSEM::ResettingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_AlarmPausedState::alarmsClear (ltxTSEM & s)
{
	s.setTrans(tsem17);
//	s.setState (ltxTSEM::ResumeState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_AlarmPausedState::reset (ltxTSEM & s)
{
	s.setTrans(tsem18);
	s.setState (ltxTSEM::ResettingState);
	return true;
} 

//////////////////////////////////////////////////////////////////////
bool
ltxTSEM_ResettingState::resetDone (ltxTSEM & s) 
{
	s.setTrans(tsem19);
	s.setState (ltxTSEM::ReadyState);
	return true;
} 

/*
 * util methods
 */
bool  
ltxTSEMState::InTsemProcActive  (TsemState_e state ) 
{
	for (int ii = 0; m_tsemProcActive[ii] != tsemNone; ii++)
    {
		if (m_tsemProcActive[ii] == state)
		{
			return true;
		}
    }
	return false;
}

//////////////////////////////////////////////////////////////////////
bool  
ltxTSEMState::InTsemProcess  (TsemState_e state ) 
{
	for (int ii = 0; m_tsemProcess[ii] != tsemNone; ii++)
	{
		if (m_tsemProcess[ii] == state)
		{
		  return true;
		}
	}
  return false;
}

//////////////////////////////////////////////////////////////////////
bool  
ltxTSEMState::InTsemPause  (TsemState_e state ) 
{
	for (int ii = 0; m_tsemPause[ii] != tsemNone; ii++)
	{
		if (m_tsemPause[ii] == state)
		{
			return true;
		}
	}
	return false;
}

//////////////////////////////////////////////////////////////////////
bool  
ltxTSEMState::InTsemExec  (TsemState_e state ) 
{
	for (int ii = 0; m_tsemExec[ii] != tsemNone; ii++)
	{
		if (m_tsemExec[ii] == state)
		{
			return true;
		}
	}
	return false;
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////

