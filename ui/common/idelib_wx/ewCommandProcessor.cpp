//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: xbin.cxx
// Created: Jun 02, 2005
// Description:  source code for the re-engineered docview
//   framework to make the core be non-file based.
//

#ifndef EWDOCVIEWH
#include "EWDocView.h"
#endif
 
#ifndef _WX_APP_H_BASE_
#include "wx/app.h"
#endif
#ifndef   _WX_CONFBASE_H_
#include "wx/confbase.h"
#endif
#ifndef _WX_FILEH__
#include "wx/file.h"
#endif
#ifndef   _WX_FFILE_H_
#include "wx/ffile.h"
#endif
#ifndef _WX_FILEDLG_H_BASE_
#include "wx/filedlg.h"
#endif
#ifndef _WX_INTL_H_
#include "wx/intl.h"
#endif
#ifndef _WX_LOG_H_
#include "wx/log.h"
#endif
#ifndef _WX_MENU_H_BASE_
#include "wx/menu.h"
#endif
#ifndef _WX_PRINTDLG_H_BASE_
#include "wx/printdlg.h"
#endif
#ifndef _WX_PRNTBASEH__
#include "wx/prntbase.h"
#endif
#ifndef _WX_WXSTRINGH__
#include "wx/string.h"
#endif
#ifndef _WX_UTILSH__
#include "wx/utils.h"
#endif
#ifndef _WX_MSGDLG_H_BASE_
#include "wx/msgdlg.h"
#endif
#ifndef _WX_CHOICDLG_H_BASE_
#include "wx/choicdlg.h"
#endif
#ifndef _WX_DC_H_BASE_
#include "wx/dc.h"
#endif
#ifndef _WX_DIALOG_H_BASE_
#include "wx/dialog.h"
#endif


#if wxUSE_STD_IOSTREAM
#include "wx/ioswrap.h"
#if wxUSE_IOSTREAMH
#include <fstream.h>
#else
#include <fstream>
#endif
#else
#include "wx/wfstream.h"
#endif

// ----------------------------------------------------------------------------
// wxWidgets macros
// ----------------------------------------------------------------------------
 
IMPLEMENT_CLASS(ewCommand, wxObject)
IMPLEMENT_DYNAMIC_CLASS(ewCommandProcessor, wxObject)
 
// ----------------------------------------------------------------------------
// ewCommand
// ----------------------------------------------------------------------------

ewCommand::ewCommand(bool canUndoIt, const wxString& name)
{
    m_canUndo = canUndoIt;
    m_commandName = name;
}

// ----------------------------------------------------------------------------
// Command processor
// ----------------------------------------------------------------------------

ewCommandProcessor::ewCommandProcessor(int maxCommands)
  : 
  m_maxNoCommands(maxCommands),
  m_commandEditMenu (NULL),
  m_undoAccelerator(),
  m_redoAccelerator(),
  m_undo_menu_id (wxID_UNDO), // 119334 allow for using custom menu ids
  m_redo_menu_id(wxID_REDO) // 119334
{

    m_undoAccelerator = wxT("\tCtrl+Z");
    m_redoAccelerator = wxT("\tCtrl+Y");

    m_lastSavedCommand =
    m_currentCommand = wxList::compatibility_iterator();
}

ewCommandProcessor::~ewCommandProcessor()
{
    ClearCommands();
}

bool ewCommandProcessor::DoCommand(ewCommand& cmd)
{
    return cmd.Do();
}

bool ewCommandProcessor::UndoCommand(ewCommand& cmd)
{
    return cmd.Undo();
}

// Pass a command to the processor. The processor calls Do();
// if successful, is appended to the command history unless
// storeIt is false.
bool ewCommandProcessor::Submit(ewCommand *command, bool storeIt)
{
    wxCHECK_MSG( command, false, _T("no command in ewCommandProcessor::Submit") );

    if ( !DoCommand(*command) )
    {
        // the user code expects the command to be deleted anyhow
        delete command;

        return false;
    }

    if ( storeIt )
        Store(command);
    else
        delete command;

    return true;
}

void ewCommandProcessor::Store(ewCommand *command)
{
    wxCHECK_RET( command, _T("no command in ewCommandProcessor::Store") );

    if ( (int)m_commands.GetCount() == m_maxNoCommands )
    {
        wxList::compatibility_iterator firstNode = m_commands.GetFirst();
        ewCommand *firstCommand = (ewCommand *)firstNode->GetData();
        delete firstCommand;
        m_commands.Erase(firstNode);

        // Make sure m_lastSavedCommand won't point to freed memory
        if ( m_lastSavedCommand == firstNode )
            m_lastSavedCommand = wxList::compatibility_iterator();
    }

    // Correct a bug: we must chop off the current 'branch'
    // so that we're at the end of the command list.
    if (!m_currentCommand)
        ClearCommands();
    else
    {
        wxList::compatibility_iterator node = m_currentCommand->GetNext();
        while (node)
        {
            wxList::compatibility_iterator next = node->GetNext();
            delete (ewCommand *)node->GetData();
            m_commands.Erase(node);

            // Make sure m_lastSavedCommand won't point to freed memory
            if ( m_lastSavedCommand == node )
                m_lastSavedCommand = wxList::compatibility_iterator();

            node = next;
        }
    }

    m_commands.Append(command);
    m_currentCommand = m_commands.GetLast();
    SetMenuStrings();
}

bool ewCommandProcessor::Undo()
{
    ewCommand *command = GetCurrentCommand();
    if ( command && command->CanUndo() )
    {
        if ( UndoCommand(*command) )
        {
// 145634 vsargsya 2013_11_07
			if (m_currentCommand)
				m_currentCommand = m_currentCommand->GetPrevious();

            SetMenuStrings();
            return true;
        }
    }

    return false;
}

bool ewCommandProcessor::Redo()
{
    ewCommand *redoCommand = (ewCommand *) NULL;
    wxList::compatibility_iterator redoNode
#if !wxUSE_STL
        = NULL          // just to avoid warnings
#endif // !wxUSE_STL
        ;

    if ( m_currentCommand )
    {
        // is there anything to redo?
        if ( m_currentCommand->GetNext() )
        {
            redoCommand = (ewCommand *)m_currentCommand->GetNext()->GetData();
            redoNode = m_currentCommand->GetNext();
        }
    }
    else // no current command, redo the first one
    {
        if (m_commands.GetCount() > 0)
        {
            redoCommand = (ewCommand *)m_commands.GetFirst()->GetData();
            redoNode = m_commands.GetFirst();
        }
    }

    if (redoCommand)
    {
        bool success = DoCommand(*redoCommand);
        if (success)
        {
            m_currentCommand = redoNode;
            SetMenuStrings();
            return true;
        }
    }
    return false;
}

bool ewCommandProcessor::CanUndo() const
{
    ewCommand *command = GetCurrentCommand();

    return command && command->CanUndo();
}

bool ewCommandProcessor::CanRedo() const
{
    if (m_currentCommand && !m_currentCommand->GetNext())
        return false;

    if (m_currentCommand && m_currentCommand->GetNext())
        return true;

    if (!m_currentCommand && (m_commands.GetCount() > 0))
        return true;

    return false;
}

void ewCommandProcessor::Initialize()
{
    m_currentCommand = m_commands.GetLast();
    SetMenuStrings();
}

void ewCommandProcessor::SetMenuStrings()
{
    if (m_commandEditMenu)
    {
        wxString undoLabel = GetUndoMenuLabel();
        wxString redoLabel = GetRedoMenuLabel();
	int undoid = GetUndoMenuId();
	int redoid = GetRedoMenuId();

        m_commandEditMenu->SetLabel( undoid, undoLabel);
        m_commandEditMenu->Enable( undoid, CanUndo());

        m_commandEditMenu->SetLabel( redoid, redoLabel);
        m_commandEditMenu->Enable( redoid, CanRedo());
    }
}

// Gets the current Undo menu label.
wxString ewCommandProcessor::GetUndoMenuLabel() const
{
    wxString buf;
    if (m_currentCommand)
    {
        ewCommand *command = (ewCommand *)m_currentCommand->GetData();
        wxString commandName(command->GetName());
        if (commandName.empty()) commandName = _("Unnamed command");
        bool canUndo = command->CanUndo();
        if (canUndo)
            buf = wxString(_("&Undo ")) + commandName + m_undoAccelerator;
        else
            buf = wxString(_("Can't &Undo ")) + commandName + m_undoAccelerator;
    }
    else
    {
        buf = _("&Undo") + m_undoAccelerator;
    }

    return buf;
}

// Gets the current Undo menu label.
wxString ewCommandProcessor::GetRedoMenuLabel() const
{
    wxString buf;
    if (m_currentCommand)
    {
        // We can redo, if we're not at the end of the history.
        if (m_currentCommand->GetNext())
        {
            ewCommand *redoCommand = (ewCommand *)m_currentCommand->GetNext()->GetData();
            wxString redoCommandName(redoCommand->GetName());
            if (redoCommandName.empty()) redoCommandName = _("Unnamed command");
            buf = wxString(_("&Redo ")) + redoCommandName + m_redoAccelerator;
        }
        else
        {
            buf = _("&Redo") + m_redoAccelerator;
        }
    }
    else
    {
        if (m_commands.GetCount() == 0)
        {
            buf = _("&Redo") + m_redoAccelerator;
        }
        else
        {
            // currentCommand is NULL but there are commands: this means that
            // we've undone to the start of the list, but can redo the first.
            ewCommand *redoCommand = (ewCommand *)m_commands.GetFirst()->GetData();
            wxString redoCommandName(redoCommand->GetName());
            if (redoCommandName.empty()) redoCommandName = _("Unnamed command");
            buf = wxString(_("&Redo ")) + redoCommandName + m_redoAccelerator;
        }
    }
    return buf;
}

void ewCommandProcessor::ClearCommands()
{
    wxList::compatibility_iterator node = m_commands.GetFirst();
    while (node)
    {
        ewCommand *command = (ewCommand *)node->GetData();
        delete command;
        m_commands.Erase(node);
        node = m_commands.GetFirst();
    }

    m_currentCommand = wxList::compatibility_iterator();
    m_lastSavedCommand = wxList::compatibility_iterator();
}

// 119334 allow for using custom menu ids
void ewCommandProcessor::SetCustomMenuIds ( int undo_id, int redo_id ) 
{
  m_undo_menu_id = undo_id; 
  m_redo_menu_id = redo_id; 
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
