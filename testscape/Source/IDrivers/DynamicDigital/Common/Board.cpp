//*****************************************************************************
//            Copyright(C) 1999 StepTech Inc.                                 *
//*****************************************************************************

//**************************************************************************
//
// PROJECT:     Dynamic Digital Pattern
// PROGRAM:     
// FILE:        Board.cpp
//
// AUTHOR:      
// DATE:        
//
// USAGE:       
//
// CONTENTS:
//              
//
// PRECONDITIONS:       
//
// POSTCONDITIONS:      
//
// PURPOSE:
//              
//
//**************************************************************************
#include "CBoard.h"


CBoard::CBoard ()
{
	m_slotNum = 1;
}

const unsigned short CBoard::Base ( void )
{
	return m_slotNum;
}

void CBoard::AssignSlot ( unsigned short slot )
{
	m_slotNum = slot;
}

void BaseReference::SetBaseBoard ( const CBoard * base )
{
	baseBoard = (CBoard *) base;
	return;
}

const CBoard * BaseReference::GetBaseBoard ( void )
{
	return baseBoard;
}

