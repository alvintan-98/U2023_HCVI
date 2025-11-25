// ModalDialogDescription.h: interface for the ModalDialogDescription class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MODALDIALOGDESCRIPTION_H__F1954CD1_8888_11D2_9C54_0000B46A9987__INCLUDED_)
#define AFX_MODALDIALOGDESCRIPTION_H__F1954CD1_8888_11D2_9C54_0000B46A9987__INCLUDED_

#include "misc.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class ModalDialogDescription : public StoredObject  
{
public:

	ModalDialogDescription()
	{
		m_status = 0;
	}

	~ModalDialogDescription()
	{
		return;
	}

	long GetStorageSizeBytes (void)
	{
		long n = 0;
		
		n += sizeof (m_status);

		n +=  m_dialog_window_text.GetStorageSizeBytes ();
		n +=  m_edit_field_left_side_text.GetStorageSizeBytes ();
		n +=  m_edit_field_initialization_text.GetStorageSizeBytes ();
		n +=  m_edit_field_right_side_text.GetStorageSizeBytes ();
		n +=  m_top_message_text.GetStorageSizeBytes ();
		n +=  m_bottom_message_text.GetStorageSizeBytes ();
		n +=  m_edit_field_text.GetStorageSizeBytes ();

		return n;
	}

	long SaveToBuffer (void *v)
	{
		BYTE *b = (BYTE *) v;
		long i = 0;

		MemMove (v,&m_status,sizeof(m_status));
		i += sizeof (m_status);

		i +=  m_dialog_window_text.SaveToBuffer (b+i);
		i +=  m_edit_field_left_side_text.SaveToBuffer (b+i);
		i +=  m_edit_field_initialization_text.SaveToBuffer (b+i);
		i +=  m_edit_field_right_side_text.SaveToBuffer (b+i);
		i +=  m_top_message_text.SaveToBuffer (b+i);
		i +=  m_bottom_message_text.SaveToBuffer (b+i);
		i +=  m_edit_field_text.SaveToBuffer (b+i);

		return i;
	}

	long LoadFromBuffer (const void *v)
	{
		const BYTE *b = (const BYTE *) v;
		long i = 0;

		MemMove (&m_status,v,sizeof(m_status));
		i += sizeof (m_status);

		i +=  m_dialog_window_text.LoadFromBuffer (b+i);
		i +=  m_edit_field_left_side_text.LoadFromBuffer (b+i);
		i +=  m_edit_field_initialization_text.LoadFromBuffer (b+i);
		i +=  m_edit_field_right_side_text.LoadFromBuffer (b+i);
		i +=  m_top_message_text.LoadFromBuffer (b+i);
		i +=  m_bottom_message_text.LoadFromBuffer (b+i);
		i +=  m_edit_field_text.LoadFromBuffer (b+i);

		return i;
	}

	////////////////////////////////////////////////////////////////////
	// Dialog initialization and readback of initialization settings

	void SetStatusYesButtonHasBeenPushed (BOOL status)
	{
		m_yes_button_has_been_pushed = status;
	}

	void SetStatusNoButtonHasBeenPushed (BOOL status)
	{
		m_no_button_has_been_pushed = status;
	}

	void SetStatusOKButtonHasBeenPushed (BOOL status)
	{
		m_ok_button_has_been_pushed = status;
	}

	void SetStatusCancelButtonHasBeenPushed (BOOL status)
	{
		m_cancel_button_has_been_pushed = status;
	}

	void SetStatusDialogHasYesButton (BOOL status)
	{
		m_dialog_has_yes_button = status;
	}

	void SetStatusDialogHasNoButton (BOOL status)
	{
		m_dialog_has_no_button = status;
	}

	void SetStatusDialogHasCancelButton (BOOL status)
	{
		m_dialog_has_cancel_button = status;
	}

	void SetStatusDialogHasOKButton (BOOL status)
	{
		m_dialog_has_ok_button = status;
	}

	BOOL GetStatusDialogHasYesButton (void)
	{
		return m_dialog_has_yes_button;
	}

	BOOL GetStatusDialogHasNoButton (void)
	{
		return m_dialog_has_no_button;
	}

	BOOL GetStatusDialogHasCancelButton (void)
	{
		return m_dialog_has_cancel_button;
	}

	BOOL GetStatusDialogHasOKButton (void)
	{
		return m_dialog_has_ok_button;
	}

	void SetDialogWindowText (const char *s)
	{
		m_dialog_window_text = s;
	}

	void SetDialogEditFieldLeftSideText (const char *s)
	{
		m_edit_field_left_side_text = s;
	}

	void SetDialogEditFieldInitializationText (const char *s)
	{
		m_edit_field_initialization_text = s;
	}

	void SetDialogEditFieldRightSideText (const char *s)
	{
		m_edit_field_right_side_text = s;
	}

	void SetDialogTopMessage (const char *s)
	{
		m_top_message_text = s;
	}

	void SetDialogBottomMessage (const char *s)
	{
		m_bottom_message_text = s;
	}

	const char *GetDialogWindowText (void)
	{
		return m_dialog_window_text;
	}

	const char *GetDialogEditFieldLeftSideText (void)
	{
		return m_edit_field_left_side_text;
	}

	const char *GetDialogEditFieldInitializationText (void)
	{
		return m_edit_field_initialization_text;
	}

	const char *GetDialogEditFieldRightSideText (void)
	{
		return m_edit_field_right_side_text;
	}

	const char *GetDialogTopMessage (void)
	{
		return m_top_message_text;
	}

	const char *GetDialogBottomMessage (void)
	{
		return m_bottom_message_text;
	}

	////////////////////////////////////////////////////////////////////////
	// Return of data
	BOOL GetStatusDialogYesButtonHasBeenPushed (void)
	{
		return m_yes_button_has_been_pushed;
	}

	BOOL GetStatusDialogNoButtonHasBeenPushed (void)
	{
		return m_no_button_has_been_pushed;
	}

	BOOL GetStatusDialogCancelButtonHasBeenPushed (void)
	{
		return m_cancel_button_has_been_pushed;
	}

	BOOL GetStatusDialogOKButtonHasBeenPushed (void)
	{
		return m_ok_button_has_been_pushed;
	}

	const char *GetEditFieldText (void)
	{
		return m_edit_field_text;
	}

	void SetEditFieldText (const char *s)
	{
		m_edit_field_text = s;
	}

protected:

	union
	{
		DWORD m_status;

		struct
		{
			DWORD m_reserved				 : 4;

			DWORD m_dialog_has_yes_button    : 1;
			DWORD m_dialog_has_no_button     : 1;
			DWORD m_dialog_has_cancel_button : 1;
			DWORD m_dialog_has_ok_button     : 1;

			DWORD m_yes_button_has_been_pushed    : 1;
			DWORD m_no_button_has_been_pushed     : 1;
			DWORD m_cancel_button_has_been_pushed : 1;
			DWORD m_ok_button_has_been_pushed     : 1;
		};
	};

	STRING m_dialog_window_text;
	STRING m_edit_field_left_side_text;
	STRING m_edit_field_initialization_text;
	STRING m_edit_field_right_side_text;
	STRING m_top_message_text;
	STRING m_bottom_message_text;

	STRING m_edit_field_text;
};



#endif // !defined(AFX_MODALDIALOGDESCRIPTION_H__F1954CD1_8888_11D2_9C54_0000B46A9987__INCLUDED_)
