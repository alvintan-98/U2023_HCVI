/////////////////////////////////////////////////////////////////////////////
// Name:        IdePlotConfig.cpp
// Purpose:     Data Analysis and Display Text configuration viewing components
// Author:      Val Greene
// Licence:	LTXC Licence
/////////////////////////////////////////////////////////////////////////////
#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif
 
#ifndef IDEPLOTTER_H
#endif

#ifndef DAHANDLE_H
#endif

#ifndef ICONSUPPORTH
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/arrimpl.cpp>
#include <wx/datetime.h>
#include <wx/choice.h> 
#include <wx/listbox.h>


 
bool ColorIsDark ( int color_index )
{
  if ( color_index >= 0 && color_index < DEFINED_COLORS+ADD_COLORS ) 
    {
      return PLCOLOR_DARK[color_index];
    }
  return false; // fallback
}


//==========================================================================
//
// plot defaults dialog
//
//==========================================================================

BEGIN_EVENT_TABLE( DefDialog, guibuilderDialog )
  EVT_CLOSE(DefDialog::OnClose)
  END_EVENT_TABLE()


  DefDialog::DefDialog( wxWindow* parent, 
			wxWindowID id, 
			const wxString& title, 
			const wxPoint& pos, 
			const wxSize& size, 
			signed int style, 
			const wxString& name )  
    : guibuilderDialog (parent, id, title, pos, size, style, name)
{
}

DefDialog::~DefDialog() 
{ 
  wxChoice *dd3 = (wxChoice *)FindWindowById ( GetHandle("dd3"), this ); 
  if (dd3)dd3->Destroy();
  wxChoice *dd8 = (wxChoice *)FindWindowById ( GetHandle("dd8"), this ); 
  if (dd8)dd8->Destroy();
  wxChoice *dd11 = (wxChoice *)FindWindowById ( GetHandle("dd11"), this ); 
  if (dd11) dd11->Destroy();
}

void DefDialog::OnClose( wxCloseEvent& event ) 
{
  //should we push out all text control changes?
  Destroy();  // kill this dialog
}


void DefDialog::OnCheck( wxCommandEvent& event )
{ 
  // wxLogMessage( wxT("DefDialog::OnCheck(%d) ischecked = %d"), event.GetId(), event.IsChecked() );
  daadPanel *daad = (daadPanel *)GetParent();  // if parent == daad ...
  if ( daad )
    {
      DAPlotDefaults dpd = daad->GetDefaults();
      if (event.GetId() == GetHandle("dd9")) dpd.EnableVertGrid = event.IsChecked();
      if (event.GetId() == GetHandle("dd10")) dpd.EnableHorizGrid = event.IsChecked();
      daad->SetDefaults(dpd);
    }
  
}

void DefDialog::OnCombo( wxCommandEvent& event )
{ 
  // wxLogMessage( wxT("DefDialog::OnCombo(%d) selection = %d"), event.GetId(), event.GetSelection() );
  daadPanel *daad = (daadPanel *)GetParent();  // if parent == daad ...
  if ( daad )
    {
      DAPlotDefaults dpd = daad->GetDefaults();
      if (event.GetId() == GetHandle("dd3")) dpd.AxisMode = (PLOT_AXIS_MODE)event.GetSelection();
      if (event.GetId() == GetHandle("dd8")) dpd.BGColor = event.GetSelection(); 
      if (event.GetId() == GetHandle("dd11")) dpd.Legend = (PLOT_LEGEND)event.GetSelection();     
      daad->SetDefaults(dpd);
    }
}

void DefDialog::OnText( wxCommandEvent& event )
{ 
  // wxLogMessage( wxT("DefDialog::OnText(%d)"), event.GetId() );
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)))
    {
      wxTextCtrl *textControl = (wxTextCtrl*)eventobject;
      // wxLogMessage( wxT("DefDialog::OnText() = ") + textControl->GetValue() );
      int value = atoi ( textControl->GetValue().c_str() );
      daadPanel *daad = (daadPanel *)GetParent();  // if parent == daad ...
      if ( daad )
	{
	  DAPlotDefaults dpd = daad->GetDefaults();
	  if (event.GetId() == GetHandle("dd1")) dpd.TextWidth = value;
	  if (event.GetId() == GetHandle("dd2")) dpd.TextPrecision = value;
	  if (event.GetId() == GetHandle("dd4")) dpd.AxisTotalTicks = value;
	  if (event.GetId() == GetHandle("dd5")) dpd.AxisNumMajorTicks = value;
	  if (event.GetId() == GetHandle("dd6")) dpd.AxisWidth = value;
	  if (event.GetId() == GetHandle("dd7")) dpd.AxisPrecision = value;
	  daad->SetDefaults(dpd);
	}
    }
}

void DefDialog::MapDialog()
{ 
  wxCheckBox *dd9 = ( wxCheckBox*)FindWindowById ( GetHandle("dd9"), this ); 
  wxCheckBox *dd10 = ( wxCheckBox*)FindWindowById ( GetHandle("dd10"), this ); 
  wxTextCtrl *dd1 = ( wxTextCtrl *)FindWindowById ( GetHandle("dd1"), this ); 
  wxTextCtrl *dd2 = ( wxTextCtrl *)FindWindowById ( GetHandle("dd2"), this ); 
  wxTextCtrl *dd4 = ( wxTextCtrl *)FindWindowById ( GetHandle("dd4"), this ); 
  wxTextCtrl *dd5 = ( wxTextCtrl *)FindWindowById ( GetHandle("dd5"), this ); 
  wxTextCtrl *dd6 = ( wxTextCtrl *)FindWindowById ( GetHandle("dd6"), this ); 
  wxTextCtrl *dd7 = ( wxTextCtrl *)FindWindowById ( GetHandle("dd7"), this ); 
  wxChoice *dd3 = (wxChoice *)FindWindowById ( GetHandle("dd3"), this ); 
  wxChoice *dd8 = (wxChoice *)FindWindowById ( GetHandle("dd8"), this ); 
  wxChoice *dd11 = (wxChoice *)FindWindowById ( GetHandle("dd11"), this ); 
  
  dd9->Connect( dd9->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(DefDialog::OnCheck), NULL, this);
  dd10->Connect( dd10->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(DefDialog::OnCheck), NULL, this);
  
  // set this flag to make wxTextCtrls created without it to respond to the Enter key  
  dd1->SetWindowStyle( wxTE_PROCESS_ENTER );
  dd2->SetWindowStyle( wxTE_PROCESS_ENTER );
  dd4->SetWindowStyle( wxTE_PROCESS_ENTER );
  dd5->SetWindowStyle( wxTE_PROCESS_ENTER );
  dd6->SetWindowStyle( wxTE_PROCESS_ENTER );
  dd7->SetWindowStyle( wxTE_PROCESS_ENTER );
  
  dd1->Connect( dd1->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(DefDialog::OnText), NULL, this );
  dd2->Connect( dd2->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(DefDialog::OnText), NULL, this );
  dd4->Connect( dd4->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(DefDialog::OnText), NULL, this );
  dd5->Connect( dd5->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(DefDialog::OnText), NULL, this );
  dd6->Connect( dd6->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(DefDialog::OnText), NULL, this );
  dd7->Connect( dd7->GetId(), wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(DefDialog::OnText), NULL, this );
  
  dd3->Connect( dd3->GetId(), wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(DefDialog::OnCombo), NULL, this );
  dd8->Connect( dd8->GetId(), wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(DefDialog::OnCombo), NULL, this );
  dd11->Connect( dd11->GetId(), wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(DefDialog::OnCombo), NULL, this );
  
  dd1->SetToolTip ("Width size in\nSpreadsheet view");
  dd2->SetToolTip ("Precision in\nSpreadsheet view");
  dd4->SetToolTip ("Total number of ticks on axis");
  dd5->SetToolTip ("Number of major ticks on axis");
  dd6->SetToolTip ("Value width on scale");
  dd7->SetToolTip ("Value Precision on scale");
  dd3->SetToolTip ("How the axis ranges are determined.");
  dd8->SetToolTip ("Background color for\nplot area");
  dd11->SetToolTip ("Legend enable and placement");
  dd9->SetToolTip ("Vertical grid on\naxis major setting");
  dd10->SetToolTip ("Horizontal grid on\naxis major setting");
  
//  dd3->Enable (false);  // no code yet
//  dd6->Enable (false);  // no code yet
//  dd7->Enable (false);  // no code yet
  
  daadPanel *daad = (daadPanel *)GetParent();  // if parent == daad ...
  if ( daad )
    {
      DAPlotDefaults dpd = daad->GetDefaults();
      dd1->SetValue ( wxString::Format ( "%d", dpd.TextWidth ) );
      dd2->SetValue ( wxString::Format ( "%d", dpd.TextPrecision ) );
      dd3->Select ( (int)dpd.AxisMode );  // set the choices
      dd4->SetValue ( wxString::Format ( "%d", dpd.AxisTotalTicks ) );
      dd5->SetValue ( wxString::Format ( "%d", dpd.AxisNumMajorTicks ) );
      dd6->SetValue ( wxString::Format ( "%d", dpd.AxisWidth ) );
      dd7->SetValue ( wxString::Format ( "%d", dpd.AxisPrecision ) );
      dd8->Select ( dpd.BGColor );
      dd9->SetValue ( dpd.EnableVertGrid );
      dd10->SetValue ( dpd.EnableHorizGrid );
      dd11->Select ( (int)dpd.Legend);      
    }
}





//==========================================================================
//
// wave settings dialog
//
//==========================================================================

BEGIN_EVENT_TABLE( WaveDialog, guibuilderDialog )
  EVT_CLOSE( WaveDialog::OnClose)
END_EVENT_TABLE()


WaveDialog::WaveDialog( plot_proxy_object *plot,
			flexiPanel *panel,
			daadPanel *parent, 
			wxWindowID id, 
			const wxString& title, 
			const wxPoint& pos, 
			const wxSize& size, 
			signed int style, 
			const wxString& name ) 
  : guibuilderDialog (parent, id, title, pos, size, style, name),
    m_plot(plot),
    m_panel(panel)
{ 
}

WaveDialog::~WaveDialog() 
{ 
  // wxLogMessage( wxT("WaveDialog::~WaveDialog() = %d "), GetId() );
  wxChoice *dw2 = (wxChoice *)FindWindowById ( GetHandle("dw2"), this ); 
  if (dw2) dw2->Destroy();
  wxChoice *dw3 = (wxChoice *)FindWindowById ( GetHandle("dw3"), this ); 
  if (dw3) dw3->Destroy();
//  wxChoice *dw11 = (wxChoice *)FindWindowById ( GetHandle("dw11"), this ); 
//  if (dw11) dw11->Destroy();
  wxChoice *dw12 = (wxChoice *)FindWindowById ( GetHandle("dw12"), this ); 
  if (dw12) dw12->Destroy();
  wxChoice *dw24 = (wxChoice *)FindWindowById ( GetHandle("dw24"), this ); 
  if (dw24) dw24->Destroy();
  wxChoice *dw27 = (wxChoice *)FindWindowById ( GetHandle("dw27"), this ); 
  if (dw27) dw27->Destroy();
  wxListBox *dw1 = (wxListBox *)FindWindowById ( GetHandle("dw1"), this ); 
  if (dw1)
    {
      dw1->Disconnect(-1, wxEVT_COMMAND_LISTBOX_SELECTED, wxCommandEventHandler(WaveDialog::OnList), NULL, this );
      dw1->Disconnect(-1, wxEVT_COMMAND_LISTBOX_DOUBLECLICKED, wxCommandEventHandler(WaveDialog::OnMoveVar), NULL, this );
      dw1->Destroy();
    }
  wxListBox *dw10 = (wxListBox *)FindWindowById ( GetHandle("dw10"), this ); 
  if (dw10)
    { 
      dw10->Disconnect(-1, wxEVT_COMMAND_LISTBOX_SELECTED, wxCommandEventHandler(WaveDialog::OnList), NULL, this );
      dw10->Destroy();
    }
}

void WaveDialog::OnClose( wxCloseEvent& event ) 
{
  //should we push out all text control changes?
  Destroy();  // kill this dialog
}

void WaveDialog::GetAxisSelection ( std::vector<AxisSelection> &axis_selections )
{
    wxListBox *dw10 = (wxListBox *)FindWindowById ( GetHandle("dw10"), this ); 
    if (dw10)
    {
        wxArrayInt vsels;
        int num = dw10->GetSelections(vsels);
        if ( num > 0 )
        {
            for ( int nn=0; nn < vsels.GetCount(); nn++)
            {
                PLOT_AXIS curax = (PLOT_AXIS)-1;
                int curindex = -1;
                wxString curstr = dw10->GetString( vsels[nn] ); // and parse the entry to find out what we should collect...
                if (curstr.IsEmpty() )
                    continue;
                wxString myax = curstr.BeforeFirst(' '); // we'll get X|Y|Z ...
                if ( myax.Cmp( "X" ) == 0 ) curax = X_PLOT_AXIS;
                if ( myax.Cmp( "Y" ) == 0 ) curax = Y_PLOT_AXIS;
                if ( myax.Cmp( "Z" ) == 0 ) curax = Z_PLOT_AXIS;
                
                wxString myind = curstr.AfterLast(' '); // we'll get 0..N  
                curindex = atoi ( myind.c_str() );
                if (curax >= 0 && curindex >= 0)
                    axis_selections.push_back(AxisSelection(curax, curindex));
            }
        }
    }
}

void WaveDialog::OnCheck( wxCommandEvent& event )  
{ 
    //  wxLogMessage( wxT("WaveDialog::OnCheck(%d) ischecked = %d "), event.GetId(), event.IsChecked() );
    plot_proxy_object *ppo = GetPTObject();
    if (ppo)
    {
        if (event.GetId() == GetHandle("dw25") || event.GetId() == GetHandle("dw26") ||
            event.GetId() == GetHandle("dw29"))
        {
            DAPlotConfig plotcfg = ppo->GetConfig();
            if (event.GetId() == GetHandle("dw25")) plotcfg.EnableVertGrid = event.IsChecked();
            if (event.GetId() == GetHandle("dw26")) plotcfg.EnableHorizGrid = event.IsChecked();
            if (event.GetId() == GetHandle("dw29")) 
            {
                plotcfg.SwapXandY = event.IsChecked();
                UpdatePlot(); // reset zoom factor
            }
            ppo->SetConfig (plotcfg );
        }
        if (event.GetId() == GetHandle("dw31")) // display axis logarithmically
        {
            std::vector<AxisSelection> axis_selections;
            GetAxisSelection (axis_selections);
            for (std::vector<AxisSelection>::iterator axis_sel = axis_selections.begin(); 
                axis_sel != axis_selections.end(); axis_sel++)
            {
                PLOT_AXIS curax = axis_sel->first;
                int curindex = axis_sel->second;
                DAPlotAxisConfig axiscfg = ppo->GetAxisConfig ( curax, curindex );
                axiscfg.DisplayAsLog = event.IsChecked();
                ppo->SetAxisConfig ( curax, curindex, axiscfg );
            }
            UpdatePlot(); // reset zoom factor
        }
    }
}

void WaveDialog::OnCombo( wxCommandEvent& event ) 
{ 
  //wxLogMessage( wxT("WaveDialog::OnCombo(%d) selection = %d "), event.GetId(), event.GetSelection() );
  plot_proxy_object *ppo = GetPTObject();
  if (ppo)
    {
      if ( event.GetId() == GetHandle("dw24") || event.GetId() == GetHandle("dw27") ) // plotcfg
	{
	  DAPlotConfig plotcfg = ppo->GetConfig();
	  if (event.GetId() == GetHandle("dw24"))
	    {
	      if (event.GetSelection() == 0 ) 
		plotcfg.BGColor = -1;
	      else 
		plotcfg.BGColor = event.GetSelection(); // bg color
	    }
	  if (event.GetId() == GetHandle("dw27") ) plotcfg.Legend = (PLOT_LEGEND)event.GetSelection(); // legend
	  ppo->SetConfig (plotcfg );
	}
      
      if (event.GetId() == GetHandle("dw2") || event.GetId() == GetHandle("dw3")) // on selected var(s)
	{
	  wxListBox *dw1 = (wxListBox *)FindWindowById ( GetHandle("dw1"), this ); 
	  if (dw1)
	    {
	      wxArrayInt vsels;
	      int num = dw1->GetSelections(vsels);
	      if ( num > 0 )
		{
		  int nn=0;
		  for ( nn=0; nn<vsels.GetCount(); nn++)
		    {
		      DAPlotDataConfig varcfg = ppo->GetElementConfig ( vsels[nn] ); 
		      if (event.GetId() == GetHandle("dw2"))  // plot type -- for all selected vars
                      {
                          varcfg.Type = (PLOT_DISPLAY_TYPE)event.GetSelection();
                          UpdatePlot(); // reset zoom factor
                      }
		      if (event.GetId() == GetHandle("dw3"))  // line color -- for all selected vars
			{
			  if (event.GetSelection() == 0 ) 
			    varcfg.Color = -1;
			  else 
			    varcfg.Color = event.GetSelection();
			}
		      ppo->SetElementConfig ( vsels[nn], varcfg );
		    }
		}
 	    }
	}
      
      if (event.GetId() == GetHandle("dw12")) //axis type / mode -- for all selected axes
        {
            std::vector<AxisSelection> axis_selections;
            GetAxisSelection (axis_selections);
            for (std::vector<AxisSelection>::iterator axis_sel = axis_selections.begin(); 
                axis_sel != axis_selections.end(); axis_sel++)
            {
                PLOT_AXIS curax = axis_sel->first;
                int curindex = axis_sel->second;
                DAPlotAxisConfig axiscfg = ppo->GetAxisConfig ( curax, curindex );
                if (event.GetId() == GetHandle("dw12"))
                    axiscfg.Mode = (PLOT_AXIS_MODE) event.GetSelection();
                ppo->SetAxisConfig ( curax, curindex, axiscfg );
            }
        }
    }
}   

void WaveDialog::OnText( wxCommandEvent& event ) 
{ 
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  plot_proxy_object *ppo = GetPTObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)) && ppo )
    {
      wxTextCtrl *textControl = (wxTextCtrl*)eventobject;
      if ( event.GetId() == GetHandle("dw22") || event.GetId() == GetHandle("dw23") ) // plotcfg
	{
	  DAPlotConfig plotcfg = ppo->GetConfig();
	  if (event.GetId() == GetHandle("dw22")) plotcfg.Title = textControl->GetValue().c_str();
	  if (event.GetId() == GetHandle("dw23") ) plotcfg.SubTitle = textControl->GetValue().c_str();
	  ppo->SetConfig (plotcfg );
	}
      
      if (event.GetId() == GetHandle("dw4") || event.GetId() == GetHandle("dw5")   // on selected var(s)
	  || event.GetId() == GetHandle("dw6") || event.GetId() == GetHandle("dw7")
	  || event.GetId() == GetHandle("dw8") || event.GetId() == GetHandle("dw9") 
          || event.GetId() == GetHandle("dw32"))  
	{
	  wxListBox *dw1 = (wxListBox *)FindWindowById ( GetHandle("dw1"), this ); 
	  if (dw1)
	    {
	      wxArrayInt vsels;
	      int num = dw1->GetSelections(vsels);
	      if ( num > 0 )
		{
		  int nn=0;
		  for ( nn=0; nn<vsels.GetCount(); nn++)
		    {
			  //TestTool is not crashed. SPR144491 Lidia 25.02.2015
		      DAPlotDataConfig varcfg = ppo->GetElementConfig ( vsels[nn] ); 
		      if (event.GetId() == GetHandle("dw4")) { // xai
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
					  dialog.ShowModal();
					  textControl->SetValue(wxString::Format(wxT("%i"), varcfg.XAxisSetting));
					  return;
				  }
				  varcfg.XAxisSetting = atoi(textControl->GetValue().c_str());
			  }
 		      if (event.GetId() == GetHandle("dw5")) { // yai
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
					  dialog.ShowModal();
					  textControl->SetValue(wxString::Format(wxT("%i"), varcfg.YAxisSetting));
					  return;
				  }
				  varcfg.YAxisSetting = atoi(textControl->GetValue().c_str());
			  }
		      if (event.GetId() == GetHandle("dw6")) { // zai
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
					  dialog.ShowModal();
					  textControl->SetValue(wxString::Format(wxT("%i"), varcfg.ZAxisSetting));
					  return;
				  }
				  varcfg.ZAxisSetting = atoi(textControl->GetValue().c_str());
			  }
		      if (event.GetId() == GetHandle("dw7")) { // width
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
					  dialog.ShowModal();
					  textControl->SetValue(wxString::Format(wxT("%i"), varcfg.Width));
					  return;
				  }
				  varcfg.Width  = atoi(textControl->GetValue().c_str());
			  }
		      if (event.GetId() == GetHandle("dw8")) { // precision
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
					  dialog.ShowModal();
					  textControl->SetValue(wxString::Format(wxT("%i"), varcfg.Precision));
					  return;
				  }
				  varcfg.Precision = atoi(textControl->GetValue().c_str());
			  }
              if (event.GetId() == GetHandle("dw9")) { // units
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
					  dialog.ShowModal();
					  textControl->SetValue(varcfg.Units);
					  return;
				  }
				  varcfg.Units = textControl->GetValue().c_str();
			  }
              if (event.GetId() == GetHandle("dw32"))  // bin count
              {
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
					  dialog.ShowModal();
					  textControl->SetValue(wxString::Format(wxT("%i"), varcfg.HistogramBinCount));
					  return;
				  }
				  varcfg.HistogramBinCount = atoi(textControl->GetValue().c_str());
                  UpdatePlot(); // reset zoom factor
			  }
 		      ppo->SetElementConfig ( vsels[nn], varcfg );
		    }
		}
 	    }
	}
      
      if (event.GetId() == GetHandle("dw13") || event.GetId() == GetHandle("dw14")   // on selected axis(s)
	  || event.GetId() == GetHandle("dw15") || event.GetId() == GetHandle("dw16")
	  || event.GetId() == GetHandle("dw17") || event.GetId() == GetHandle("dw18")
	  || event.GetId() == GetHandle("dw19") || event.GetId() == GetHandle("dw20") 
            || event.GetId() == GetHandle("dw21") || event.GetId() == GetHandle("dw30"))
        {
            std::vector<AxisSelection> axis_selections;
            GetAxisSelection (axis_selections);
            for (std::vector<AxisSelection>::iterator axis_sel = axis_selections.begin(); 
                axis_sel != axis_selections.end(); axis_sel++)
            {
                PLOT_AXIS curax = axis_sel->first;
                int curindex = axis_sel->second;
                DAPlotAxisConfig axiscfg = ppo->GetAxisConfig ( curax, curindex );
				//TestTool is not crashed. SPR144491 Lidia 25.02.2015
                if (event.GetId() == GetHandle("dw13")) { // label
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(axiscfg.Label);
						return;
					}
					axiscfg.Label = textControl->GetValue().c_str();
				}
                if (event.GetId() == GetHandle("dw14")) { // units
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(axiscfg.Units);
						return;
					}
					axiscfg.Units = textControl->GetValue().c_str();
				}
                if (event.GetId() == GetHandle("dw15")) { // mul
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%g"), axiscfg.Multiplier));
						return;
					}
					axiscfg.Multiplier = atof(textControl->GetValue().c_str());
				}
                if (event.GetId() == GetHandle("dw16")) { // tticks
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%i"), axiscfg.TotalTicks));
						return;
					}
					axiscfg.TotalTicks = atoi(textControl->GetValue().c_str());
				}
                if (event.GetId() == GetHandle("dw17")) { // mticks
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%i"), axiscfg.NumMajorTicks));
						return;
					}
					axiscfg.NumMajorTicks = atoi(textControl->GetValue().c_str());
				}
                if (event.GetId() == GetHandle("dw18")) { // min
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%g"), axiscfg.Min));
						return;
					}
					axiscfg.Min = atof(textControl->GetValue().c_str());
				}
                if (event.GetId() == GetHandle("dw19")) { // max
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%g"), axiscfg.Max));
						return;
					}
					axiscfg.Max = atof(textControl->GetValue().c_str());
				}
                if (event.GetId() == GetHandle("dw20")) { // width
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%i"), axiscfg.Width));
						return;
					}
					axiscfg.Width = atoi(textControl->GetValue().c_str());
				}
                if (event.GetId() == GetHandle("dw21")) { // prec
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%i"), axiscfg.Precision));
						return;
					}
					axiscfg.Precision = atoi(textControl->GetValue().c_str());
				}
                if (event.GetId() == GetHandle("dw30")) { // Offset
					if (atoi(textControl->GetValue().c_str()) > 20) {
						wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
											  wxString( "Error", *wxConvCurrent ),
											  wxOK | wxICON_ERROR );
            SharedMemory::reverse_lock reverseShmLock;
						dialog.ShowModal();
						textControl->SetValue(wxString::Format(wxT("%g"), axiscfg.Offset));
						return;
					}
					axiscfg.Offset = atof(textControl->GetValue().c_str());
				}
                ppo->SetAxisConfig (curax, curindex, axiscfg );
            }
        }
    }
}

void WaveDialog::OnMoveVar( wxCommandEvent& event )  // proof of concept method
{ 
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  plot_proxy_object *ppo = GetPTObject();
  if( eventobject && eventobject->IsKindOf(CLASSINFO(wxListBox)) && ppo )
    {
      wxListBox *lb = (wxListBox *)eventobject;
      wxArrayInt sels;
      int num = lb->GetSelections(sels);
      if ( lb && event.GetId() == GetHandle("dw1")) // vars
	{
 	  if ( num > 0 ) // take the 1st selected and fill the data config section
	    {
	      int mine = sels[0];
	      DAPlotDataConfig varcfg = ppo->GetElementConfig ( mine ); 
	      SetVarUI (varcfg);

	      // bring up a selection of destinations...
	      IdeApplication *app = (IdeApplication *)wxTheApp;
 	      wxString caption = wxString::Format ( "Move Variable from plot %d", ppo->GetHandle() ); 
	      wxArrayString plots;
	      int nn = 0;
	      for ( nn=0; nn<app->NumPlots(); nn++ )
		{
		  plot_proxy_object *myppo = app->GetPlotFromIndex(nn);
		  if ( myppo )
		    {
		      if ( myppo->GetHandle() != ppo->GetHandle() )
			{
			  plots.Add( wxString::Format ( "%s:%s [%d]", 
							myppo->GetGroup().c_str(),
							myppo->GetName().c_str(),
							app->GetPlotFromIndex(nn)->GetHandle()
							) );
			}
		    }
		}
	      
	      wxString got = wxGetSingleChoice( "Select destination plot for variable",
						caption,
						plots,
						eventobject ); 
	      // unused args...
	      //int x = -1, int y = -1,
	      //bool centre = true,
	      //int width=150, int height=200);
	      
	      if (!got.IsEmpty())
		{
		  wxString gotnum = got.AfterFirst('[');
		  gotnum = gotnum.BeforeLast(']');
		  long desthandle = -1;
		  if ( gotnum.ToLong ( &desthandle ) ) // convert it to a number
		    {
		      app->MovePlotVar ( ppo->GetHandle(), mine, desthandle );
		    }
                  UpdatePlot(); // reset zoom factor
		}
	    }
 	}
    }
}

void WaveDialog::OnList( wxCommandEvent& event ) 
{ 
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  plot_proxy_object *ppo = GetPTObject();
  if( eventobject && eventobject->IsKindOf(CLASSINFO(wxListBox)) && ppo )
    {
      wxListBox *lb = (wxListBox *)eventobject;
      wxArrayInt sels;
      int num = lb->GetSelections(sels);
      if ( lb && event.GetId() == GetHandle("dw1")) // vars
	{
 	  if ( num > 0 ) // take the 1st selected and fill the data config section
	    {
	      int mine = sels[0];
	      DAPlotDataConfig varcfg = ppo->GetElementConfig ( mine ); 
	      SetVarUI (varcfg);
	    }
	  else // clear  the data config section
	    {
	    }
 	}
      
        std::vector<AxisSelection> axis_selections;
        GetAxisSelection (axis_selections);
        for (std::vector<AxisSelection>::iterator axis_sel = axis_selections.begin(); 
            axis_sel != axis_selections.end(); axis_sel++)
        {
            PLOT_AXIS curax = axis_sel->first;
            int curindex = axis_sel->second;
            DAPlotAxisConfig axiscfg = ppo->GetAxisConfig ( curax, curindex );
            SetAxisUI (axiscfg);
        }
    }
}

void WaveDialog::OnButton( wxCommandEvent& event ) 
{ 
  // wxLogMessage( wxT("WaveDialog::OnButton (%d)"), event.GetId()  );
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  plot_proxy_object *ppo = GetPTObject();
  if(eventobject && event.GetId() == GetHandle("dw28") && ppo )
    {
      daadPanel *daad = dynamic_cast<daadPanel*>( GetParent() );  // go find some controls...
      wxListBox *dw1 = (wxListBox *)FindWindowById ( GetHandle("dw1"), this ); 
      if (dw1)
	{ 
 	  wxArrayInt vsels;
	  int num = dw1->GetSelections(vsels);
	  if ( num > 0 )
	    {
	      int nn=0;
	      for ( nn=0; nn<vsels.GetCount(); nn++)
		{
		  if (daad) 
		    {
		      flexiDesktop *dtn = NULL;
		      int nn= 0, ndt = daad->NumDesktops();
		      for ( nn=0; nn<ndt; nn++)
			{
			  dtn = daad->GetDesktop( nn ); 
			  if (dtn)
			    {
			      plot_element *pex= ppo->GetArrayVar( vsels[nn] );
			      if ( pex && pex->GetVar())
				dtn->RemovingElement( pex->GetVar() );
			    }
			}
		    }
 		  ppo->DeleteVar ( vsels[nn] );
 		}

	      // need to fix the entrys in the list ctrl too...
	      wxArrayString varnames;
	      int na = 0, nv = ppo->NumVars();
	      for ( nn=0; nn<nv; nn++)
		varnames.Add( ppo->GetVariableName ( nn ));
	      dw1->Set( varnames );
	      if ( nv > 0 ) 
		{
		  dw1->Select(0);  // select the fist in the list.
		  DAPlotDataConfig varcfg = ppo->GetElementConfig ( 0 ); 
		  SetVarUI(varcfg);
		}
	    }
	  UpdatePlot(); // reset zoom factor
	}
    }
}

void WaveDialog::MapDialog() 
{ 
  wxCheckBox *dw25 = ( wxCheckBox*)FindWindowById ( GetHandle("dw25"), this ); 
  wxCheckBox *dw26 = ( wxCheckBox*)FindWindowById ( GetHandle("dw26"), this ); 
  wxCheckBox *dw29 = ( wxCheckBox*)FindWindowById ( GetHandle("dw29"), this ); 
  wxCheckBox *dw31 = ( wxCheckBox*)FindWindowById ( GetHandle("dw31"), this ); 
  wxTextCtrl *dw4 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw4"), this ); 
  wxTextCtrl *dw5 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw5"), this ); 
  wxTextCtrl *dw6 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw6"), this ); 
  wxTextCtrl *dw7 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw7"), this ); 
  wxTextCtrl *dw8 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw8"), this ); 
  wxTextCtrl *dw9 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw9"), this ); 
  wxTextCtrl *dw13 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw13"), this ); 
  wxTextCtrl *dw14 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw14"), this ); 
  wxTextCtrl *dw15 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw15"), this ); 
  wxTextCtrl *dw16 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw16"), this ); 
  wxTextCtrl *dw17 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw17"), this ); 
  wxTextCtrl *dw18 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw18"), this ); 
  wxTextCtrl *dw19 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw19"), this ); 
  wxTextCtrl *dw20 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw20"), this ); 
  wxTextCtrl *dw21 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw21"), this ); 
  wxTextCtrl *dw22 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw22"), this ); 
  wxTextCtrl *dw23 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw23"), this ); 
  wxTextCtrl *dw30 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw30"), this ); 
  wxTextCtrl *dw32 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw32"), this ); 
  wxChoice *dw2 = (wxChoice *)FindWindowById ( GetHandle("dw2"), this ); 
  wxChoice *dw3 = (wxChoice *)FindWindowById ( GetHandle("dw3"), this ); 
//  wxChoice *dw11 = (wxChoice *)FindWindowById ( GetHandle("dw11"), this ); 
  wxChoice *dw12 = (wxChoice *)FindWindowById ( GetHandle("dw12"), this ); 
  wxChoice *dw24 = (wxChoice *)FindWindowById ( GetHandle("dw24"), this ); 
  wxChoice *dw27 = (wxChoice *)FindWindowById ( GetHandle("dw27"), this ); 
  wxListBox *dw1 = (wxListBox *)FindWindowById ( GetHandle("dw1"), this ); 
  wxListBox *dw10 = (wxListBox *)FindWindowById ( GetHandle("dw10"), this ); 
  wxButton *dw28 = (wxButton *)FindWindowById ( GetHandle("dw28"), this ); 

  dw25->Connect( -1, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(WaveDialog::OnCheck), NULL, this);
  dw26->Connect( -1, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(WaveDialog::OnCheck), NULL, this);
  dw28->Connect( -1,wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler (WaveDialog::OnButton), NULL, this);
  dw29->Connect( -1, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(WaveDialog::OnCheck), NULL, this);
  dw31->Connect( -1, wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(WaveDialog::OnCheck), NULL, this);

  // set this flag to make wxTextCtrls created without it to respond to the Enter key  
  dw4->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw5->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw6->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw7->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw8->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw9->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw13->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw14->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw15->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw16->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw17->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw18->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw19->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw20->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw21->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw22->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw23->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw30->SetWindowStyle( wxTE_PROCESS_ENTER );
  dw32->SetWindowStyle( wxTE_PROCESS_ENTER );
 
  dw4->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw5->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw6->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw7->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw8->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw9->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw13->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw14->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw15->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw16->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw17->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw18->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw19->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw20->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw21->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw22->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
  dw23->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );  
  dw30->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );  
  dw32->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(WaveDialog::OnText), NULL, this );
 
  dw2->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(WaveDialog::OnCombo), NULL, this );
  dw3->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(WaveDialog::OnCombo), NULL, this );
//  dw11->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(WaveDialog::OnCombo), NULL, this );
  dw12->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(WaveDialog::OnCombo), NULL, this );
  dw24->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(WaveDialog::OnCombo), NULL, this );
  dw27->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(WaveDialog::OnCombo), NULL, this );

  dw1->Connect(-1, wxEVT_COMMAND_LISTBOX_SELECTED, wxCommandEventHandler(WaveDialog::OnList), NULL, this );
  dw1->Connect(-1, wxEVT_COMMAND_LISTBOX_DOUBLECLICKED, wxCommandEventHandler(WaveDialog::OnMoveVar), NULL, this );
  dw10->Connect(-1, wxEVT_COMMAND_LISTBOX_SELECTED, wxCommandEventHandler(WaveDialog::OnList), NULL, this );
 
  dw1->SetToolTip ("Variables in the plot");
  dw2->SetToolTip ("plot type for selected variables");
  dw3->SetToolTip ("Line and marker color");
  dw4->SetToolTip ("X Axis association\nwhen multiple are defined");
  dw5->SetToolTip ("Y Axis association\nwhen multiple are defined");
  dw6->SetToolTip ("Z Axis association\nwhen multiple are defined");
  dw7->SetToolTip ("Width size in\n Spreadsheet view");
  dw8->SetToolTip ("Precision in\n Spreadsheet view ");
  dw9->SetToolTip ("Unit string for\n Spreadsheet values");
  dw10->SetToolTip ("Axis for plot");
//  dw11->SetToolTip ("Axis scale type");
  dw12->SetToolTip ("Axis scale mode");
  dw13->SetToolTip ("Description label for axis");
  dw14->SetToolTip ("Unit string for Axis values");
  dw15->SetToolTip ("Value to multiply data or\naxis value by for axis values");
  dw16->SetToolTip ("Total number of ticks on axis");
  dw17->SetToolTip ("Number of major ticks on axis");
  dw18->SetToolTip ("Minimum value for non-autoscale axis");
  dw19->SetToolTip ("Maximum value for non-autoscale axis");
  dw20->SetToolTip ("Value width on scale");
  dw21->SetToolTip ("Value Precision on scale");
  dw22->SetToolTip ("Plot title string");
  dw23->SetToolTip ("plot subtitle string");
  dw24->SetToolTip ("Background color for\nplot area");
  dw26->SetToolTip ("Vertical grid on\naxis major setting");
  dw26->SetToolTip ("Horizontal grid on\naxis major setting");
  dw27->SetToolTip ("Legend enable and placement");
  dw28->SetToolTip ("Delete selected data entries");
  dw29->SetToolTip ("Swap X data and Y data");
  dw30->SetToolTip ("Value to add to axis labels");
  dw31->SetToolTip ("Display axis logarithmically");
  dw32->SetToolTip ("Number of bins on Historgram plot type");

  
  dw4->Enable (false);  // no code yet
  dw5->Enable (false);  // no code yet
  dw6->Enable (false);  // no code yet
  // dw7->Enable (false);  //fixed width -- must get moved over to the text area...
  // dw8->Enable (false);  //precision -- must get moved over to the text area...
  // dw9->Enable (false);  //units -- must get moved over to the text area...
//  dw11->Enable (false);  // no code yet -- get to log axis
//  dw12->Enable (false);  // no code yet
//  dw14->Enable (false);  // no code yet
//  dw15->Enable (false);  // no code yet
//  dw18->Enable (false);  // no code yet
//  dw19->Enable (false);  // no code yet
//  dw20->Enable (false);  // no code yet
//  dw21->Enable (false);  // no code yet  


  //add data
  // the DAPlotConfig m_config; is in the plot_proxy_object
  // DAPlotAxisConfig GetAxisConfig (PLOT_AXIS axis, int idx = 0); is delagated in the plot_proxy_object
  // DAPlotDataConfig GetElementConfig ( int idx ); 
  plot_proxy_object *ppo = GetPTObject();
  if (ppo)
    {
      wxArrayString varnames;
      int nn=0, na = 0, nv = ppo->NumVars();
      for ( nn=0; nn<nv; nn++)
	varnames.Add( ppo->GetVariableName ( nn ));
      dw1->Set( varnames );

      if ( nv > 0 ) 
	{
	  dw1->Select(0);  // select the fist in the list.
	  DAPlotDataConfig varcfg = ppo->GetElementConfig ( 0 ); 
	  SetVarUI(varcfg);
	}
      
      DAPlotConfig plotcfg = ppo->GetConfig();
      dw24->Select ( (int)plotcfg.BGColor);
      dw22->SetValue ( plotcfg.Title );
      dw23->SetValue ( plotcfg.SubTitle );
      dw25->SetValue ( plotcfg.EnableVertGrid );
      dw26->SetValue ( plotcfg.EnableHorizGrid );
      dw27->Select ( (int) plotcfg.Legend );      
      dw29->SetValue ( plotcfg.SwapXandY );
 
      wxArrayString axnames;
      na = ppo->GetNumAxisConfig ( X_PLOT_AXIS );
      for ( nn=0; nn<na; nn++) axnames.Add( wxString::Format ( "X Axis %d", nn ) );
      na = ppo->GetNumAxisConfig ( Y_PLOT_AXIS );
      for ( nn=0; nn<na; nn++) axnames.Add( wxString::Format ( "Y Axis %d", nn ) );
      na = ppo->GetNumAxisConfig ( Z_PLOT_AXIS );
      for ( nn=0; nn<na; nn++) axnames.Add( wxString::Format ( "Z Axis %d", nn ) );

      dw10->Set( axnames );
      if (axnames.GetCount() > 0 )
	{
	  dw10->Select (0); 
	}
      
        std::vector<AxisSelection> axis_selections;
        GetAxisSelection (axis_selections);
        for (std::vector<AxisSelection>::iterator axis_sel = axis_selections.begin(); 
            axis_sel != axis_selections.end(); axis_sel++)
        {
            PLOT_AXIS curax = axis_sel->first;
            int curindex = axis_sel->second;
            DAPlotAxisConfig axiscfg = ppo->GetAxisConfig ( curax, curindex );
            SetAxisUI (axiscfg);
        }
    }
}   

void WaveDialog::SetVarUI ( DAPlotDataConfig varcfg )
{
  wxChoice *dw2 = (wxChoice *)FindWindowById ( GetHandle("dw2"), this ); 
  dw2->Select ((int)varcfg.Type );
  wxChoice *dw3 = (wxChoice *)FindWindowById ( GetHandle("dw3"), this ); 
  if ((int)varcfg.Color == -1 )
    dw3->Select ( 0 );
  else
    dw3->Select ( (int)varcfg.Color );
  wxTextCtrl *dw7 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw7"), this ); 
  dw7->SetValue ( wxString::Format ( "%d", varcfg.Width ) );
  wxTextCtrl *dw8 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw8"), this ); 
  dw8->SetValue ( wxString::Format ( "%d", varcfg.Precision ) );
  wxTextCtrl *dw9 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw9"), this ); 
  dw9->SetValue ( varcfg.Units ); 
  wxTextCtrl *dw4 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw4"), this ); 
  dw4->SetValue ( wxString::Format ( "%d", varcfg.XAxisSetting ) );
  wxTextCtrl *dw5 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw5"), this ); 
  dw5->SetValue ( wxString::Format ( "%d", varcfg.YAxisSetting ) );
  wxTextCtrl *dw6 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw6"), this ); 
  dw6->SetValue ( wxString::Format ( "%d", varcfg.ZAxisSetting ) );
  wxTextCtrl *dw32 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw32"), this ); 
  dw32->SetValue ( wxString::Format ( "%d", varcfg.HistogramBinCount ) );
}


void WaveDialog::SetAxisUI ( DAPlotAxisConfig axiscfg ) 
{
//  wxChoice *dw11 = (wxChoice *)FindWindowById ( GetHandle("dw11"), this ); 
//  dw11->Select ( (int)axiscfg.Type );
  wxChoice *dw12 = (wxChoice *)FindWindowById ( GetHandle("dw12"), this ); 
  dw12->Select ( (int)axiscfg.Mode );
  wxTextCtrl *dw13 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw13"), this ); 
  dw13->SetValue ( axiscfg.Label );
  wxTextCtrl *dw14 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw14"), this ); 
  dw14->SetValue ( axiscfg.Units );
  wxTextCtrl *dw15 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw15"), this ); 
  dw15->SetValue ( wxString::Format ( "%f", axiscfg.Multiplier ) );
  wxTextCtrl *dw16 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw16"), this ); 
  dw16->SetValue ( wxString::Format ( "%d", axiscfg.TotalTicks ) );
  wxTextCtrl *dw17 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw17"), this ); 
  dw17->SetValue ( wxString::Format ( "%d", axiscfg.NumMajorTicks ) );
  wxTextCtrl *dw20 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw20"), this ); 
  dw20->SetValue ( wxString::Format ( "%d", axiscfg.Width) );
  wxTextCtrl *dw21 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw21"), this ); 
  dw21->SetValue ( wxString::Format ( "%d", axiscfg.Precision) );
  wxTextCtrl *dw18 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw18"), this ); 
  dw18->SetValue ( wxString::Format ( "%f", axiscfg.Min) );
  wxTextCtrl *dw19 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw19"), this ); 
  dw19->SetValue ( wxString::Format ( "%f", axiscfg.Max) );
  wxTextCtrl *dw30 = ( wxTextCtrl *)FindWindowById ( GetHandle("dw30"), this ); 
  dw30->SetValue ( wxString::Format ( "%f", axiscfg.Offset) );
  wxCheckBox *dw31 = (wxCheckBox *)FindWindowById ( GetHandle("dw31"), this ); 
  dw31->SetValue ( axiscfg.DisplayAsLog );
}


//
// some config changes are going to change the plot so radically that
// we really should reset the zoom factor, even if the axis config
// says only autoscale on the first update. Call this function to make
// that happen.
void WaveDialog::UpdatePlot() 
{
  PLPlotwindow *plot = (m_panel) ? m_panel->get_plot() : NULL;
  if (plot)
  {
      plot->InitRenderer(); // reset the zoom factor on the plot
  }
}









//==========================================================================
//
// text settings dialog
//
//==========================================================================
BEGIN_EVENT_TABLE( TextDialog, guibuilderDialog )
  EVT_CLOSE( TextDialog::OnClose)
  END_EVENT_TABLE()


  TextDialog::TextDialog( plot_proxy_object *plot,
			  flexiPanel *panel,
			  daadPanel *parent, 
			  wxWindowID id, 
			  const wxString& title, 
			  const wxPoint& pos, 
			  const wxSize& size, 
			  signed int style, 
			  const wxString& name)
    : guibuilderDialog (parent, id, title, pos, size, style, name),
      m_plot(plot),
      m_panel(panel)
{
}

TextDialog::~TextDialog()
{
  wxChoice *dt2 = (wxChoice *)FindWindowById ( GetHandle("dt2"), this ); 
  if (dt2) dt2->Destroy();
  wxChoice *dt8 = (wxChoice *)FindWindowById ( GetHandle("dt8"), this ); 
  if (dt8) dt8->Destroy();
  wxListBox *dt1 = (wxListBox *)FindWindowById ( GetHandle("dt1"), this ); 
  if (dt1)
    { // the freeking LisBox emits some events when its being destroyed! take the phone off the hook...
      dt1->Disconnect(-1, wxEVT_COMMAND_LISTBOX_SELECTED, wxCommandEventHandler(TextDialog::OnList), NULL, this );
      dt1->Destroy();
    }
}

void TextDialog::OnClose( wxCloseEvent& event ) 
{
  // wxLogMessage( wxT("TextDialog::OnClose(%d) "), event.GetId() );
  //should we push out all text control changes?
  Destroy();  // kill this dialog
}

void TextDialog::MapDialog()
{
  wxListBox *dt1 = (wxListBox *)FindWindowById ( GetHandle("dt1"), this ); 
  wxChoice *dt2 = (wxChoice *)FindWindowById ( GetHandle("dt2"), this ); 
  wxTextCtrl *dt3 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt3"), this ); 
  wxTextCtrl *dt4 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt4"), this ); 
  wxTextCtrl *dt5 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt5"), this ); 
  wxTextCtrl *dt6 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt6"), this ); 
  wxTextCtrl *dt7 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt7"), this ); 
  wxChoice *dt8 = (wxChoice *)FindWindowById ( GetHandle("dt8"), this ); 
  wxButton *dt9 = (wxButton *)FindWindowById ( GetHandle("dt9"), this ); 

  dt9->Connect( -1,wxEVT_COMMAND_BUTTON_CLICKED,wxCommandEventHandler(TextDialog::OnButton), NULL, this);

  dt3->SetWindowStyle( wxTE_PROCESS_ENTER );
  dt4->SetWindowStyle( wxTE_PROCESS_ENTER );
  dt5->SetWindowStyle( wxTE_PROCESS_ENTER );
  dt6->SetWindowStyle( wxTE_PROCESS_ENTER );
  dt7->SetWindowStyle( wxTE_PROCESS_ENTER );
  dt3->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( TextDialog::OnText), NULL, this );
  dt4->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( TextDialog::OnText), NULL, this );
  dt5->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( TextDialog::OnText), NULL, this );
  dt6->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( TextDialog::OnText), NULL, this );
  dt7->Connect(-1, wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( TextDialog::OnText), NULL, this );
  dt2->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( TextDialog::OnCombo), NULL, this );
  dt8->Connect(-1, wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( TextDialog::OnCombo), NULL, this );
  dt1->Connect(-1, wxEVT_COMMAND_LISTBOX_SELECTED, wxCommandEventHandler( TextDialog::OnList), NULL, this );

  dt1->SetToolTip ("Variables in the Spreadsheet");
  dt2->SetToolTip ("Text format type");
  dt3->SetToolTip ("Unit string for values");
  dt4->SetToolTip ("Width size");
  dt5->SetToolTip ("Precision");
  dt6->SetToolTip ("Title string");
  dt7->SetToolTip ("Subtitle string");
  dt8->SetToolTip ("Background color");
  dt9->SetToolTip ("Delete selected data entries");

  //  dt2->Enable (false);  // no code yet  
  //  dt3->Enable (false);  // no code yet  
  //  dt4->Enable (false);  // no code yet  
  //  dt5->Enable (false);  // no code yet

  plot_proxy_object *ppo = GetPTObject();
  if (ppo)
    {
      wxArrayString varnames;
      int nn=0, nv = ppo->NumVars();
      for ( nn=0; nn<nv; nn++)
	varnames.Add( ppo->GetVariableName ( nn ));
      dt1->Set( varnames ); 
      if ( nv> 0) 
	{
	  dt1->Select(0);  // select the fist in the list.
	  DAPlotDataConfig varcfg = ppo->GetElementConfig ( 0 ); 
	  SetVarUI (varcfg);  
 	}
      
      DAPlotConfig plotcfg = ppo->GetConfig();
      dt8->Select ( (int)plotcfg.BGColor );
      dt6->SetValue ( plotcfg.Title );
      dt7->SetValue ( plotcfg.SubTitle );
    }
}

void TextDialog::OnCombo( wxCommandEvent& event )
{
  // wxLogMessage( wxT("TextDialog::OnCombo(%d) selection = %d"), event.GetId(), event.GetSelection() );
  plot_proxy_object *ppo = GetPTObject();
  if (ppo)
    { 
      if (event.GetId() == GetHandle("dt2")) // on selected var(s)
	{
	  wxListBox *dt1 = (wxListBox *)FindWindowById ( GetHandle("dt1"), this ); 
	  if (dt1)
	    {
	      wxArrayInt vsels;
	      int num = dt1->GetSelections(vsels);
	      if ( num > 0 )
		{
		  int nn=0;
		  for ( nn=0; nn<vsels.GetCount(); nn++)
		    {
		      DAPlotDataConfig varcfg = ppo->GetElementConfig ( vsels[nn] ); 
		      varcfg.Type = (PLOT_DISPLAY_TYPE)event.GetSelection();
		      ppo->SetElementConfig ( vsels[nn], varcfg );
		    }
		}
	      UpdatePlot();
 	    }
	}
      else if ( event.GetId() == GetHandle("dt8") ) // plotcfg
	{
	  DAPlotConfig plotcfg = ppo->GetConfig();
	  plotcfg.BGColor = event.GetSelection(); // bg color
	  ppo->SetConfig (plotcfg );
	  UpdatePlot();
	}      
    }
}

void TextDialog::OnText( wxCommandEvent& event )
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  plot_proxy_object *ppo = GetPTObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)) && ppo )
    {
      wxTextCtrl *textControl = (wxTextCtrl*)eventobject;
      if ( event.GetId() == GetHandle("dt6") || event.GetId() == GetHandle("dt7") ) // plotcfg
	{
	  DAPlotConfig plotcfg = ppo->GetConfig();
	  if (event.GetId() == GetHandle("dt6")) plotcfg.Title = textControl->GetValue().c_str();
	  if (event.GetId() == GetHandle("ddt7")) plotcfg.SubTitle = textControl->GetValue().c_str();
	  ppo->SetConfig (plotcfg);
	  UpdatePlot();
	}
      
      if (event.GetId() == GetHandle("dt3") || event.GetId() == GetHandle("dt4")   // on selected var(s)
	  || event.GetId() == GetHandle("dt5") )  
	{
	  wxListBox *dt1 = (wxListBox *)FindWindowById ( GetHandle("dt1"), this ); 
	  if (dt1)
	    {
	      wxArrayInt vsels;
	      int num = dt1->GetSelections(vsels);
	      if ( num > 0 )
		{
		  int nn=0;
		  for ( nn=0; nn<vsels.GetCount(); nn++)
		    {
		      DAPlotDataConfig varcfg = ppo->GetElementConfig ( vsels[nn]  );
			  //TestTool is not crashed. SPR144491 Lidia 25.02.2015
		      if (event.GetId() == GetHandle("dt4")) { // width 
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
          SharedMemory::reverse_lock reverseShmLock;
					dialog.ShowModal();
					textControl->SetValue(wxString::Format(wxT("%i"), varcfg.Width));
					return;
				  }
				  varcfg.Width  = atoi(textControl->GetValue().c_str());
			  }
		      if (event.GetId() == GetHandle("dt5")) { // precision
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
          SharedMemory::reverse_lock reverseShmLock;
					dialog.ShowModal();
					textControl->SetValue(wxString::Format(wxT("%i"), varcfg.Precision));
					return;
				  }
				  varcfg.Precision = atoi(textControl->GetValue().c_str());
			  }
		      if (event.GetId() == GetHandle("dt3")) { // units
				  if (atoi(textControl->GetValue().c_str()) > 20) {
					  wxMessageDialog dialog( 0, wxString( "The maximum value is 20", *wxConvCurrent ),
										  wxString( "Error", *wxConvCurrent ),
										  wxOK | wxICON_ERROR );
          SharedMemory::reverse_lock reverseShmLock;
					dialog.ShowModal();
					textControl->SetValue(varcfg.Units);
					return;
				  }
				  varcfg.Units = textControl->GetValue().c_str();
			  }
 		      ppo->SetElementConfig ( vsels[nn], varcfg );
		    }
		}
	      UpdatePlot();
	    }
	}
    }
}

void TextDialog::OnList( wxCommandEvent& event ) 
{ 
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  plot_proxy_object *ppo = GetPTObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxListBox)) && ppo )
    {
      wxListBox *lb = (wxListBox *)eventobject;
      wxArrayInt sels;
      int num = lb->GetSelections(sels);
      if (lb && event.GetId() == GetHandle("dt1")) // vars
	{
 	  if ( num > 0 ) // take the 1st selected and fill the data config section
	    {
	      int mine = sels[0];
	      DAPlotDataConfig varcfg = ppo->GetElementConfig ( mine ); 
	      SetVarUI(varcfg);
	    }
	  else // clear  the data config section
	    {
	    }
 	}
    }
}

void TextDialog::OnButton( wxCommandEvent& event ) 
{ 
  //  wxLogMessage( wxT("TextDialog::OnButton (%d)"), event.GetId() );
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  plot_proxy_object *ppo = GetPTObject();
  if(eventobject && event.GetId() == GetHandle("dt9") && ppo )
    {
      daadPanel *daad = dynamic_cast<daadPanel*>( GetParent() );  // go find some controls...
      wxListBox *dt1 = (wxListBox *)FindWindowById ( GetHandle("dt1"), this ); 
      if (dt1)
	{ 
 	  wxArrayInt vsels;
	  int num = dt1->GetSelections(vsels);
	  if ( num > 0 )
	    {
	      int nn=0;
	      for ( nn=0; nn<vsels.GetCount(); nn++)
		{
		  if (daad) 
		    {
		      flexiDesktop *dtn = NULL;
		      int nn= 0, ndt = daad->NumDesktops();
		      for ( nn=0; nn<ndt; nn++)
			{
			  dtn = daad->GetDesktop( nn ); 
			  if (dtn)
			    {
			      plot_element *pex= ppo->GetArrayVar( vsels[nn] );
			      if ( pex && pex->GetVar())
				dtn->RemovingElement( pex->GetVar() );
			    }
			}
		    }
 		  ppo->DeleteVar ( vsels[nn] );
		  // need to delete the entry in the list ctrl too...
		}
	      
	      // need to fix the entrys in the list ctrl too...
	      wxArrayString varnames;
	      int na = 0, nv = ppo->NumVars();
	      for ( nn=0; nn<nv; nn++)
		varnames.Add( ppo->GetVariableName ( nn ));
	      dt1->Set( varnames );
	      if ( nv > 0 ) 
		{
		  dt1->Select(0);  // select the fist in the list.
		  DAPlotDataConfig varcfg = ppo->GetElementConfig ( 0 ); 
		  SetVarUI(varcfg);
		}
	    }
	  UpdatePlot();
	}
    }
}

void TextDialog::SetVarUI ( DAPlotDataConfig varcfg )
{
  wxChoice *dt2 = (wxChoice *)FindWindowById ( GetHandle("dt2"), this ); 
  dt2->Select ((int)varcfg.Type );
  wxTextCtrl *dt4 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt4"), this ); 
  dt4->SetValue ( wxString::Format ( "%d", varcfg.Width ) );
  wxTextCtrl *dt5 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt5"), this ); 
  dt5->SetValue ( wxString::Format ( "%d", varcfg.Precision ) );
  wxTextCtrl *dt3 = ( wxTextCtrl *)FindWindowById ( GetHandle("dt3"), this ); 
  dt3->SetValue ( varcfg.Units ); 
}


void TextDialog::UpdatePlot() 
{
  if (m_panel)
    {
      m_panel->refreshView();
    } 
}






int invoke_defaults_dialog( wxWindow *frame )
{
  int returncode = wxID_ANY;  // the results of the dialog box interaction
  signed int def_x = -1, def_y = -1, def_w = 640, def_h = 400;
  
  DefDialog *dlg = new DefDialog ( frame, -1, 
				   "Defaults",
				   wxPoint(def_x,def_y),
				   wxSize(def_w,def_h),
				   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  
  // $substitutes support 
  wxArrayString sub1list; //axis mode
  sub1list.Add( "Scale On First" );
  sub1list.Add( "Autoscale" );
  sub1list.Add( "Dont AutoScale" );
 
  wxArrayString sub2list; // colors
  sub2list.Add( "Default" );
  sub2list.Add(	"Red");
  sub2list.Add(	"Yellow");
  sub2list.Add(	"Green");
  sub2list.Add(	"Aquamarine");
  sub2list.Add(	"Pink");
  sub2list.Add(	"Wheat");
  sub2list.Add(	"Gray");
  sub2list.Add(	"Brown");
  sub2list.Add(	"Blue");
  sub2list.Add( "Blue Violet");
  sub2list.Add( "Cyan");
  sub2list.Add( "Turquoise");
  sub2list.Add( "Magenta");
  sub2list.Add( "Salmon");
  sub2list.Add( "White");
  sub2list.Add( "Black");
  sub2list.Add( "White");
  sub2list.Add( "Red");
  sub2list.Add( "Navy");
  sub2list.Add( "Lemon");
  sub2list.Add( "Olive");
  sub2list.Add( "Lime");
  sub2list.Add( "Maroon");
  sub2list.Add( "Deep Pink");
  sub2list.Add( "Orange");
  sub2list.Add( "Khaki");
  sub2list.Add( "Thistle");
  sub2list.Add( "Spring Green");
  sub2list.Add( "Powder Blue");
  sub2list.Add( "Wheat");
  sub2list.Add( "Goldenrod");
  
  wxArrayString sub3list; //legend
  sub3list.Add( "None" );
  sub3list.Add( "Top" );
  sub3list.Add( "Bottom" );
  sub3list.Add( "Left" );
  sub3list.Add( "Right" );
  sub3list.Add( "Top Left" );
  sub3list.Add( "Top Right" );
  sub3list.Add( "Bottom Left" );
  sub3list.Add( "Bottom Right" ); 
  
  const char *gostr = "V{ %s.0a "
    "G(1,4){ %s.0a 'Data Fixed Width'>  [-----]+:dd1 'Data Precision'> [-----]+:dd2 }+  "
    "<hdiv>+ "
    "G(1,4){ %s.0a 'Axis Mode'> $1:dd3  ' ' ' ' }+  "
    "G(1,4){ %s.0a 'Major Tics'> [-----]+:dd5 'Minor Ticks'> [-----]+:dd4 }+  "
    "G(1,4){ %s.0a 'Axis Fixed Width'> [-----]+:dd6 'Axis Precision'> [-----]+:dd7 }+ "
    "<hdiv>+ "
    "G(,4){ %s.0a 'Background Color'> $2:dd8  [X]  'Vertical Grid'>:dd9  [X] 'Horizontal Grid'>:dd10  }+  "
    "G(,4){ %s.0a 'Legend'> $3:dd11 '' '' }+  "
    "} ";

  wxGuiBuilder gbf( gostr ); // construct the base dialog
  
  wxTextCtrl *dd1=NULL, *dd2=NULL, *dd4=NULL, *dd5=NULL, *dd6=NULL, *dd7=NULL;
  wxCheckBox *dd9=NULL, *dd10=NULL;  
  
  gbf << wxGbTextCtrl  (wxT("dd1"), &dd1 ); 
  gbf << wxGbTextCtrl  (wxT("dd2"), &dd2 ); 
  gbf << wxGbTextCtrl  (wxT("dd4"), &dd4 ); 
  gbf << wxGbTextCtrl  (wxT("dd5"), &dd5 ); 
  gbf << wxGbTextCtrl  (wxT("dd6"), &dd6 ); 
  gbf << wxGbTextCtrl  (wxT("dd7"), &dd7 );
  gbf << wxGbCheckBox(wxT("dd9"), &dd9 ); 
  gbf << wxGbCheckBox(wxT("dd10"), &dd10 ); 
  
  // crete substitutes 
  wxChoice *sub1 = new wxChoice( dlg, wxID_ANY, 
				 wxDefaultPosition, wxDefaultSize,
				 sub1list, 
				 0, wxDefaultValidator, "dd3" );
  
  wxChoice *sub2 = new wxChoice( dlg, wxID_ANY,  
				 wxDefaultPosition, wxDefaultSize,
				 sub2list, 
				 0, wxDefaultValidator, "dd8" );
  
  wxChoice *sub3 = new wxChoice( dlg, wxID_ANY, 
				 wxDefaultPosition, wxDefaultSize,
				 sub3list, 
				 0, wxDefaultValidator, "dd11" );
  
  gbf << wxGbWindowStub(1, sub1 );
  gbf << wxGbWindowStub(2, sub2 );
  gbf << wxGbWindowStub(3, sub3 );
     
  if( dlg && gbf.Build(dlg, wxID_ANY))
    {
      dlg->SetSizerAndFit( gbf.GetSizer());
      dlg->Centre(); 
      
      // register our controls of interest ( are the ids valid earlier?)
      dlg->RegisterControl ( "dd1", dd1->GetId() );
      dlg->RegisterControl ( "dd2", dd2->GetId() );
      dlg->RegisterControl ( "dd3", sub1->GetId() );
      dlg->RegisterControl ( "dd4", dd4->GetId() );
      dlg->RegisterControl ( "dd5", dd5->GetId() );
      dlg->RegisterControl ( "dd6", dd6->GetId() );
      dlg->RegisterControl ( "dd7", dd7->GetId() );
      dlg->RegisterControl ( "dd8", sub2->GetId() );
      dlg->RegisterControl ( "dd9", dd9->GetId() );
      dlg->RegisterControl ( "dd10", dd10->GetId() );
      dlg->RegisterControl ( "dd11", sub3->GetId() ); 
      // call the map method, preset states, assign event handlers
      dlg->MapDialog();


#if 0
      returncode = dlg->ShowModal();  // show dialog and capture results 
      // to do a non-modal dialog do :  dlg->Show(); // it does not not return a value. 
            
      if ( returncode == wxID_CANCEL ) // cancel  
	{
	  //  wxLogMessage( wxT("dialog returncode was wxID_CANCEL") );
	}
      else if (  returncode == wxID_ANY ) //  escape
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_ANY (escape) ") );
	}
      else if ( returncode == wxID_OK ) // let it fall thru to the text control's value
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_OK")  );
	}
      else
	{
	  //	  wxLogMessage( wxT("dialog returncode was unknown %d"), returncode  );
	}
      dlg->Destroy();
      return returncode;
#else
      dlg->Show();
      return 0;
#endif
    }
  return 0;
}

 

int invoke_plot_dialog( plot_proxy_object *plot, daadPanel *frame, flexiPanel *panel )
{
  if ( plot == NULL || frame == NULL || panel == NULL ) return 0;
  int returncode = wxID_ANY;  // the results of the dialog box interaction
  signed int def_x = -1, def_y = -1, def_w = 640, def_h = 400;
  wxString title = plot->GetName();
  title.Append ( " Plot Configuration" ); 
  
  WaveDialog *dlg = new WaveDialog ( plot, panel, frame, -1, 
				     title,
				     wxPoint(def_x,def_y),
				     wxSize(def_w,def_h),
				     wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );

  // $substitutes 
  wxArrayString sub1list;
  sub1list.Add("Variable1");
  sub1list.Add("Variable2");
  sub1list.Add("Variable3");
  sub1list.Add("Variable4"); 
  
  wxArrayString sub2list;
  sub2list.Add("Default");
  sub2list.Add("Scatter");
  sub2list.Add("Line");
  sub2list.Add("Line + Scatter");
  sub2list.Add("Step");
  sub2list.Add("Pairs Plus");
  sub2list.Add("Pairs Circle");
  sub2list.Add("Pairs Line");
  sub2list.Add("Pairs Line Plus");
  sub2list.Add("Pairs Line Circle");
  sub2list.Add("Spectrum");
  sub2list.Add("Histogram");
  sub2list.Add("3D Scatter");
  sub2list.Add("3D Surface");
  //   sub2list.Add("Text: Binary integer / unsigned");
  //   sub2list.Add("Text: Octal integer / unsigned");
  //   sub2list.Add("Text: Decimal integer / unsigned");
  //   sub2list.Add("Text: Hexadecimal integer / unsigned");
  //   sub2list.Add("Text: Scientific float");
  //   sub2list.Add("Text: Engineering format with units");
  //   sub2list.Add("Text: Variable width string");
  //   sub2list.Add("Text: Fixed width string");
  //   sub2list.Add("Text: HTML formatted string");
  
  wxArrayString sub3list; // colors
  sub3list.Add( "Default" );
  sub3list.Add(	"Red");
  sub3list.Add(	"Yellow");
  sub3list.Add(	"Green");
  sub3list.Add(	"Aquamarine");
  sub3list.Add(	"Pink");
  sub3list.Add(	"Wheat");
  sub3list.Add(	"Gray");
  sub3list.Add(	"Brown");
  sub3list.Add(	"Blue");
  sub3list.Add( "Blue Violet");
  sub3list.Add( "Cyan");
  sub3list.Add( "Turquoise");
  sub3list.Add( "Magenta");
  sub3list.Add( "Salmon");
  sub3list.Add( "White");
  sub3list.Add( "Black");
  sub3list.Add( "White");
  sub3list.Add( "Red");
  sub3list.Add( "Navy");
  sub3list.Add( "Silver");
  sub3list.Add( "Olive");
  sub3list.Add( "Lime");
  sub3list.Add( "Maroon");
  sub3list.Add( "Deep Pink");
  sub3list.Add( "Orange");
  sub3list.Add( "Khaki");
  sub3list.Add( "Thistle");
  sub3list.Add( "Spring Green");
  sub3list.Add( "Powder Blue");
  sub3list.Add( "Wheat");
  sub3list.Add( "Goldenrod");

  wxArrayString sub4list;
  sub4list.Add("X Axis 0");
  sub4list.Add("Y Axis 0");
  sub4list.Add("Y Axis 1");
  sub4list.Add("---"); 
//  wxArrayString sub5list; 
//  sub5list.Add("Index");
//  sub5list.Add( "Linear");
//  sub5list.Add( "Logarithmic");
  wxArrayString sub6list; //axis mode
  sub6list.Add( "Scale On First" );
  sub6list.Add( "Autoscale" );
  sub6list.Add( "Dont AutoScale" );
  wxArrayString sub7list; // colors
  sub7list.Add( "Default" );
  sub7list.Add(	"Red");
  sub7list.Add(	"Yellow");
  sub7list.Add(	"Green");
  sub7list.Add(	"Aquamarine");
  sub7list.Add(	"Pink");
  sub7list.Add(	"Wheat");
  sub7list.Add(	"Gray");
  sub7list.Add(	"Brown");
  sub7list.Add(	"Blue");
  sub7list.Add( "Blue Violet");
  sub7list.Add( "Cyan");
  sub7list.Add( "Turquoise");
  sub7list.Add( "Magenta");
  sub7list.Add( "Salmon");
  sub7list.Add( "White");
  sub7list.Add( "Black");
  sub7list.Add( "White");
  sub7list.Add( "Red");
  sub7list.Add( "Navy");
  sub7list.Add( "Silver");
  sub7list.Add( "Olive");
  sub7list.Add( "Lime");
  sub7list.Add( "Maroon");
  sub7list.Add( "Deep Pink");
  sub7list.Add( "Orange");
  sub7list.Add( "Khaki");
  sub7list.Add( "Thistle");
  sub7list.Add( "Spring Green");
  sub7list.Add( "Powder Blue");
  sub7list.Add( "Wheat");
  sub7list.Add( "Goldenrod");
  wxArrayString sub8list; //legend
  sub8list.Add( "None" );
  sub8list.Add( "Top" );
  sub8list.Add( "Bottom" );
  sub8list.Add( "Left" );
  sub8list.Add( "Right" );
  sub8list.Add( "Top Left" );
  sub8list.Add( "Top Right" );
  sub8list.Add( "Bottom Left" );
  sub8list.Add( "Bottom Right" );
  
  
  const char *gostr = "V{ %s.0a "
    "   H{ "
    "       V{ 'Data Selection'  $1+,3:dw1 ['Delete']:dw28 }+,1  "
    "       V{ "
    "        G(1,4){ %s.0a 'Data Type'> $2:dw2  'Line Color'> $3:dw3 }+  "
    "        G(1,6){ %s.0a 'X Axis Index'> [---]:dw4 'Y Axis Index'> [---]:dw5 'Z Axis Index'> [---]:dw6 }+ "
    "	G(1,4){ %s.0a 'Fixed Width'> [---]+:dw7 'Precision'> [---]+:dw8 }+  "
    "	G(,4){ %s.0a 'Units'> [---]:dw9 'Histogram Bins'> [---]:dw32 }+  "
    "       } "
    "   }+,1 "
    "    <hdiv>+ "
    "   H{ "
    "       V{'Axis Selection'  $4+,3:dw10 }+,1  "
    "       V{ "
    "        G(1,4){ %s.0a 'Axis Mode'> $6:dw12 [X] 'Logarithmic'>:dw31}+  "
    "        G(1,4){ %s.0a 'Label'> [---]:dw13 'Units'> [---]:dw14 }+  "
    "        G(1,4){ %s.0a 'Multiplier'> [---]:dw15 'Offset'> [---]:dw30 }+  "
    "	G(1,4){ %s.0a 'Major Ticks'> [---]+:dw17 'Minor Ticks'> [---]+:dw16 }+  "
    "	G(1,4){ %s.0a 'Min Value'> [---]+:dw18 'Max Value'> [---]+:dw19 }+  "
    "	G(1,4){ %s.0a 'Fixed Width'> [---]+:dw20 'Precision'> [---]+:dw21 }+  "
    "       } "
    "   }+,1 "
    "    <hdiv>+ "
    "   H{  '  Plot Title'  [---------------------]+,1:dw22 }+  "
    "   H{  '  Plot Subtitle' [-------------------]+,1:dw23 }+ "
    "   G(,4){ %s.0a 'Background Color'> $7:dw24 [X] 'Vertical Grid'>:dw25  [X] 'Horizontal Grid'>:dw26  }+ "
    "   G(,4){ %s.0a 'Legend'> $8:dw27  [X] 'Swap X and Y'>:dw29 }+  "
    "} ";
 
  wxGuiBuilder gbf( gostr  ); // construct the base dialog

  wxTextCtrl *dw4=NULL, *dw5=NULL, *dw6=NULL, *dw7=NULL, *dw8=NULL, *dw9=NULL;
  wxTextCtrl *dw13=NULL, *dw14=NULL, *dw15=NULL, *dw16=NULL, *dw17=NULL, *dw18=NULL;
  wxTextCtrl *dw19=NULL, *dw20=NULL, *dw21=NULL, *dw22=NULL, *dw23=NULL, *dw30=NULL;
  wxTextCtrl *dw32=NULL;
  wxCheckBox *dw25=NULL, *dw26=NULL, *dw29=NULL, *dw31=NULL;  
  wxButton *dw28=NULL;  

  gbf << wxGbTextCtrl(wxT("dw4"), &dw4 ); 
  gbf << wxGbTextCtrl(wxT("dw5"), &dw5 ); 
  gbf << wxGbTextCtrl(wxT("dw6"), &dw6 ); 
  gbf << wxGbTextCtrl(wxT("dw7"), &dw7 ); 
  gbf << wxGbTextCtrl(wxT("dw8"), &dw8 ); 
  gbf << wxGbTextCtrl(wxT("dw9"), &dw9 ); 
  gbf << wxGbTextCtrl(wxT("dw13"), &dw13 ); 
  gbf << wxGbTextCtrl(wxT("dw14"), &dw14 ); 
  gbf << wxGbTextCtrl(wxT("dw15"), &dw15 ); 
  gbf << wxGbTextCtrl(wxT("dw16"), &dw16 ); 
  gbf << wxGbTextCtrl(wxT("dw17"), &dw17 ); 
  gbf << wxGbTextCtrl(wxT("dw18"), &dw18 ); 
  gbf << wxGbTextCtrl(wxT("dw19"), &dw19 ); 
  gbf << wxGbTextCtrl(wxT("dw20"), &dw20 ); 
  gbf << wxGbTextCtrl(wxT("dw21"), &dw21 ); 
  gbf << wxGbTextCtrl(wxT("dw22"), &dw22 ); 
  gbf << wxGbTextCtrl(wxT("dw23"), &dw23 ); 
  gbf << wxGbCheckBox(wxT("dw25"), &dw25 ); 
  gbf << wxGbCheckBox(wxT("dw26"), &dw26 ); 
  gbf << wxGbButton(wxT("dw28"), &dw28 );    
  gbf << wxGbCheckBox(wxT("dw29"), &dw29 ); 
  gbf << wxGbTextCtrl(wxT("dw30"), &dw30 ); 
  gbf << wxGbCheckBox(wxT("dw31"), &dw31 ); 
  gbf << wxGbTextCtrl(wxT("dw32"), &dw32 ); 

  wxListBox *sub1 = new wxListBox ( dlg, wxID_ANY, wxDefaultPosition, wxDefaultSize,  
				    sub1list, wxLB_EXTENDED, 
				    wxDefaultValidator, wxT("dw1"));
  
  wxChoice *sub2 = new wxChoice( dlg, wxID_ANY, 
				 wxDefaultPosition, wxDefaultSize,
				 sub2list, 
				 0, wxDefaultValidator, "dw2" );
  
  wxChoice *sub3 = new wxChoice( dlg, wxID_ANY,  
				 wxDefaultPosition, wxDefaultSize,
				 sub3list, 
				 0, wxDefaultValidator, "dw3" );
  
  wxListBox *sub4 = new wxListBox ( dlg, wxID_ANY, wxDefaultPosition, wxDefaultSize,  
				    sub4list, wxLB_EXTENDED, 
				    wxDefaultValidator, wxT("dw10"));
  
  wxChoice *sub6 = new wxChoice( dlg, wxID_ANY,  
				 wxDefaultPosition, wxDefaultSize,
				 sub6list, 
				 0, wxDefaultValidator, "dw12" );
  
  wxChoice *sub7 = new wxChoice(  dlg, wxID_ANY, 
				  wxDefaultPosition, wxDefaultSize,
				  sub7list, 
				  0, wxDefaultValidator, "dw24" );
  
  wxChoice *sub8 = new wxChoice(  dlg, wxID_ANY, 
				  wxDefaultPosition, wxDefaultSize,
				  sub8list, 
				  0, wxDefaultValidator, "dw27" );
  
  gbf << wxGbWindowStub(1, sub1 );
  gbf << wxGbWindowStub(2, sub2 );
  gbf << wxGbWindowStub(3, sub3 );
  gbf << wxGbWindowStub(4, sub4 );
  gbf << wxGbWindowStub(6, sub6 );
  gbf << wxGbWindowStub(7, sub7 );
  gbf << wxGbWindowStub(8, sub8 );

  if( dlg && gbf.Build(dlg, wxID_ANY))
    {
      dlg->SetSizerAndFit(gbf.GetSizer());
      dlg->Centre(); 
       
      dlg->RegisterControl ( "dw1", sub1->GetId() );
      dlg->RegisterControl ( "dw2", sub2->GetId() );
      dlg->RegisterControl ( "dw3", sub3->GetId() );
      dlg->RegisterControl ( "dw4", dw4->GetId() );
      dlg->RegisterControl ( "dw5", dw5->GetId() );
      dlg->RegisterControl ( "dw6", dw6->GetId() );
      dlg->RegisterControl ( "dw7", dw7->GetId() );
      dlg->RegisterControl ( "dw8", dw8->GetId() );
      dlg->RegisterControl ( "dw9", dw9->GetId() );
      dlg->RegisterControl ( "dw10", sub4->GetId() );
//      dlg->RegisterControl ( "dw11", sub5->GetId() );
      dlg->RegisterControl ( "dw12", sub6->GetId() );
      dlg->RegisterControl ( "dw13", dw13->GetId() );
      dlg->RegisterControl ( "dw14", dw14->GetId() );
      dlg->RegisterControl ( "dw15", dw15->GetId() );
      dlg->RegisterControl ( "dw16", dw16->GetId() );
      dlg->RegisterControl ( "dw17", dw17->GetId() );
      dlg->RegisterControl ( "dw18", dw18->GetId() );
      dlg->RegisterControl ( "dw19", dw19->GetId() );
      dlg->RegisterControl ( "dw20", dw20->GetId() );
      dlg->RegisterControl ( "dw21", dw21->GetId() );
      dlg->RegisterControl ( "dw22", dw22->GetId() );
      dlg->RegisterControl ( "dw23", dw23->GetId() );
      dlg->RegisterControl ( "dw24", sub7->GetId() );
      dlg->RegisterControl ( "dw25", dw25->GetId() );
      dlg->RegisterControl ( "dw26", dw26->GetId() );
      dlg->RegisterControl ( "dw27", sub8->GetId() );
      dlg->RegisterControl ( "dw28", dw28->GetId() );
      dlg->RegisterControl ( "dw29", dw29->GetId() );
      dlg->RegisterControl ( "dw30", dw30->GetId() );
      dlg->RegisterControl ( "dw31", dw31->GetId() );
      dlg->RegisterControl ( "dw32", dw32->GetId() );
  
      // call the map method, preset states, assign event handlers
      dlg->MapDialog();

#if 0
      returncode = dlg->ShowModal();  // show dialog and capture results 
      // to do a non-modal dialog do :  dlg->Show(); // it does not not return a value. 
            
      if ( returncode == wxID_CANCEL ) // cancel  
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_CANCEL") );
	}
      else if (  returncode == wxID_ANY ) //  escape
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_ANY (escape) ") );
	}
      else if ( returncode == wxID_OK ) // let it fall thru to the text control's value
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_OK")  );
	}
      else
	{
	  //	  wxLogMessage( wxT("dialog returncode was unknown %d"), returncode  );
	}

      dlg->Destroy();

      return returncode;
#else
      dlg->Show();
      return 0;
#endif
    }
  return 0;
}


int invoke_text_dialog( plot_proxy_object *plot, daadPanel *frame, flexiPanel *panel ) 
{
  if ( plot == NULL || frame == NULL || panel == NULL ) return 0;
    
  // check the project state -- it should be good! 
  int returncode = wxID_ANY;  // the results of the dialog box interaction

  signed int def_x = -1, def_y = -1, def_w = 640, def_h = 400;
  
  wxString title = plot->GetName();
  title.Append ( " Text Configuration" ); 

  TextDialog *dlg = new TextDialog ( plot,  panel, frame, -1, 
				     title,
				     wxPoint(def_x,def_y),
				     wxSize(def_w,def_h),
				     wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  
  // $substitutes support 
  wxArrayString sub1list;
  sub1list.Add("Variable1");
  sub1list.Add("Variable2");
  sub1list.Add("Variable3");
  sub1list.Add("Variable4"); 

  wxArrayString sub2list;
  sub2list.Add("Default");
  sub2list.Add("Scatter");
  sub2list.Add("Line");
  sub2list.Add("Line + Scatter");
  sub2list.Add("Step");
  sub2list.Add("Pairs Plus");
  sub2list.Add("Pairs Circle");
  sub2list.Add("Pairs Line");
  sub2list.Add("Pairs Line Plus");
  sub2list.Add("Pairs Line Circle");
  sub2list.Add("Spectrum");
  sub2list.Add("Histogram");
  sub2list.Add("3D Scatter");
  sub2list.Add("3D Surface");
  sub2list.Add("Binary");
  sub2list.Add("Octal");
  sub2list.Add("Decimal");
  sub2list.Add("Hexadecimal");
  sub2list.Add("Scientific");
  sub2list.Add("Engineering");
  sub2list.Add("Variable width");
  sub2list.Add("Fixed width");
  sub2list.Add("HTML");
  //   sub2list.Add("Text: Binary integer / unsigned");
  //   sub2list.Add("Text: Octal integer / unsigned");
  //   sub2list.Add("Text: Decimal integer / unsigned");
  //   sub2list.Add("Text: Hexadecimal integer / unsigned");
  //   sub2list.Add("Text: Scientific float");
  //   sub2list.Add("Text: Engineering format with units");
  //   sub2list.Add("Text: Variable width string");
  //   sub2list.Add("Text: Fixed width string");
  //   sub2list.Add("Text: HTML formatted string");
  wxArrayString sub3list; // colors
  sub3list.Add( "Default" );
  sub3list.Add(	"Red");
  sub3list.Add(	"Yellow");
  sub3list.Add(	"Green");
  sub3list.Add(	"Aquamarine");
  sub3list.Add(	"Pink");
  sub3list.Add(	"Wheat");
  sub3list.Add(	"Gray");
  sub3list.Add(	"Brown");
  sub3list.Add(	"Blue");
  sub3list.Add( "Blue Violet");
  sub3list.Add( "Cyan");
  sub3list.Add( "Turquoise");
  sub3list.Add( "Magenta");
  sub3list.Add( "Salmon");
  sub3list.Add( "White");
  sub3list.Add( "Black");
  sub3list.Add( "White");
  sub3list.Add( "Red");
  sub3list.Add( "Navy");
  sub3list.Add( "Silver");
  sub3list.Add( "Olive");
  sub3list.Add( "Lime");
  sub3list.Add( "Maroon");
  sub3list.Add( "Deep Pink");
  sub3list.Add( "Orange");
  sub3list.Add( "Khaki");
  sub3list.Add( "Thistle");
  sub3list.Add( "Spring Green");
  sub3list.Add( "Powder Blue");
  sub3list.Add( "Wheat");
  sub3list.Add( "Goldenrod");
 
  const char *gostr = "V{ %s.0a                                                "
    "H{                                                                        "
    "  V{ 'Data Selection' $1+,3:dt1 ['Delete']:dt9 }+,1                       "
    "  V{                                                                      "
    "      G(1,4){ %s.0a 'Data Type'> $2:dt2  'Units'> [---]:dt3 }+            "
    "      G(1,4){ %s.0a 'Fixed Width'> [---]+:dt4 'Precision'> [---]+:dt5 }+  "
    "      H{ '' }                                                             "
    "      H{ '' }                                                             "
    "     }                                                                    "
    "   }+,1                                                                   "
    "   <hdiv>+                                                                "
    "   H{  '  Plot Title'  [---------------------]+,1:dt6 }+                  "
    "   H{  '  Plot Subtitle' [-------------------]+,1:dt7 }+                  "
    "   G(,4){ %s.0a 'Background Color'> $3:dt8 '' '' }+                       "
    "}                                                                         ";

  wxGuiBuilder gbf( gostr ); // construct the base dialog

  wxTextCtrl *dt3=NULL, *dt4=NULL, *dt5=NULL, *dt6=NULL, *dt7=NULL;
  wxButton *dt9=NULL;  
 
  gbf << wxGbTextCtrl (wxT("dt3"), &dt3 );
  gbf << wxGbTextCtrl (wxT("dt4"), &dt4 ); 
  gbf << wxGbTextCtrl (wxT("dt5"), &dt5 ); 
  gbf << wxGbTextCtrl (wxT("dt6"), &dt6 ); 
  gbf << wxGbTextCtrl (wxT("dt7"), &dt7 ); 
  gbf << wxGbButton(wxT("dt9"), &dt9 );    
   
  // crete substitutes 
  wxListBox *sub1 = new wxListBox ( dlg, wxID_ANY, wxDefaultPosition, wxDefaultSize,  
				    sub1list, wxLB_EXTENDED, 
				    wxDefaultValidator, wxT("dt1"));
  
  wxChoice *sub2 = new wxChoice( dlg, wxID_ANY, 
				 wxDefaultPosition, wxDefaultSize,
				 sub2list, 
				 0, wxDefaultValidator, "dt2" );
  
  wxChoice *sub3 = new wxChoice( dlg, wxID_ANY, 
				 wxDefaultPosition, wxDefaultSize,
			         sub3list, 
				 0, wxDefaultValidator, "dt8" );
  
  gbf << wxGbWindowStub(1, sub1 );
  gbf << wxGbWindowStub(2, sub2 );
  gbf << wxGbWindowStub(3, sub3 );
  
  if( dlg && gbf.Build(dlg, wxID_ANY))
    {
      dlg->SetSizerAndFit(gbf.GetSizer());
      dlg->Centre(); 
       
      // register our controls of interest ( are the ids valid earlier?)
      dlg->RegisterControl ( "dt1", sub1->GetId() );
      dlg->RegisterControl ( "dt2", sub2->GetId() );
      dlg->RegisterControl ( "dt3", dt3->GetId() );
      dlg->RegisterControl ( "dt4", dt4->GetId() );
      dlg->RegisterControl ( "dt5", dt5->GetId() );
      dlg->RegisterControl ( "dt6", dt6->GetId() );
      dlg->RegisterControl ( "dt7", dt7->GetId() );
      dlg->RegisterControl ( "dt8", sub3->GetId() );
      dlg->RegisterControl ( "dt9", dt9->GetId() );
  
      // call the map method, preset states, assign event handlers
      dlg->MapDialog();

#if 0
      returncode = dlg->ShowModal();  // show dialog and capture results 
      // to do a non-modal dialog do :  dlg->Show(); // it does not not return a value. 
            
      if ( returncode == wxID_CANCEL ) // cancel  
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_CANCEL") );
	}
      else if (  returncode == wxID_ANY ) //  escape
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_ANY (escape) ") );
	}
      else if ( returncode == wxID_OK ) // let it fall thru to the text control's value
	{
	  //	  wxLogMessage( wxT("dialog returncode was wxID_OK")  );
	}
      else
	{
	  //	  wxLogMessage( wxT("dialog returncode was unknown %d"), returncode  );
	}
      dlg->Destroy();
      return returncode;
#else
      dlg->Show();
      return 0;
#endif
    }
  return 0;
}



