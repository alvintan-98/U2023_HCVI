////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//     Confidential and Proprietary.  Copyright (C) 2009 by LTX-Credence          //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX-Credence reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 10-8-2009 VG
//
// refactor the enum/combo system to handle both legacy and UTL gdt systems.
//
//


#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#ifndef _SHEET_FRAMES_HXX_
#endif

//
//
//   legacy combo code - now for reference only...
//
//
//
//

combodata::combodata() : m_combolist(NULL),
			 m_num(0),
			 m_gdttype(EVD_GDT_FIRST_INSTRUMENT),
			 m_property_number(-1),
			 m_guid(INVALID_GUID)
{
}

combodata::~combodata()
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_14,0, "combodata::~combodata()" );
  if (m_combolist)
    {
      int nn = 0;
      for ( nn=0; nn<m_num; nn++)
	{
	  delete [] m_combolist[nn];
	  m_combolist[nn] = NULL;
	}
      delete [] m_combolist;
      m_combolist = NULL;
      m_num = 0;
    }
}

void combodata::create_combodata (int num, EVD_GDT_TYPE ngdt, int nproperty, guid npin )
{
  int nn = 0;
  TR_DEBUG4( OPERATOR_TOOL, BIT_14,0, "combodata::create_combodata(%d,%d,%d, %d)",
	     num, (int)ngdt, nproperty, (int)npin );

  if ( m_combolist != NULL ) // clear old contents
    {
      for ( nn=0; nn<m_num; nn++)
 	{
 	  if (m_combolist[nn])
 	    delete [] m_combolist[nn];
 	}
      delete [] m_combolist;
      m_combolist = NULL;
      m_num = 0;
    }

  m_gdttype = ngdt;
  m_property_number = nproperty;
  m_guid = npin;
  m_num = num;

  if ( m_num > 0 ) // initialize container
    {
      m_combolist = new char *[m_num];
      for ( nn=0; nn<m_num; nn++)
	m_combolist[nn] = NULL;
    }
}

int combodata::am_i ( EVD_GDT_TYPE ngdt, int nproperty, guid npin )
{
  //   if ( npin == ALL_COMBO_PINS)
  //     {
  //       if ( ngdt == gdt_number
  // 	   && nproperty == property_number ) return True;
  //     }
  //   else

  if ( ngdt == m_gdttype
       && nproperty == m_property_number
       && npin == m_guid )
    return True;

  return False;
}

void combodata::set_entry ( int num, const char *str )
{
  TR_DEBUG5( OPERATOR_TOOL, BIT_14,0, "combodata::set_entry(%d,%s)keys t=%d, p=%d, g=%d",
	     num, EV_NS(str), (int)m_gdttype, m_property_number, (int)m_guid );
  if ( num >= 0 && num < m_num && str && m_combolist )
    {
      int len = strlen (str );
      if ( m_combolist[num] )  // compare or blast?
	{
	  delete [] m_combolist[num];
	  m_combolist[num] = NULL;
	}
      m_combolist[num] = new char [len+1];
      strcpy ( m_combolist[num], str );
    }
}

const char *combodata::get_entry ( int num )
{
  if ( num >= 0 && num < m_num && m_combolist )
    {
      TR_DEBUG5( OPERATOR_TOOL, BIT_14,0, "combodata::get_entry(%d) keys t=%d, p=%d, g=%d = %s",
		 num, (int)m_gdttype, m_property_number, (int)m_guid, EV_NS(m_combolist[num] ) );
      return m_combolist[num];
    }
  return NULL;
}


void combodata::Dump() 
{
  fprintf ( stderr, "combodata 0x%tX keys t=%d, p=%d, g=%d\n",
	    (uintptr_t)this, (int)m_gdttype, m_property_number, (int)m_guid );	// 32_to_64_porting
  int nn=0;
  if (m_combolist)
    for ( nn=0; nn<m_num; nn++ )
      fprintf ( stderr, "[%d of %d] = %s\n",
		nn, m_num,
		m_combolist[nn]?m_combolist[nn]:"NULL" );
  fprintf ( stderr, "\n"  );
}


// expandable array of combodatas
combo_list::combo_list() : pointer_base ()
{
}

combo_list::~combo_list()
{
  TR_DEBUG0( OPERATOR_TOOL, BIT_15,0, "combo_list::~combo_list()" );
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

int combo_list::get_next()  // get next handle
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_15,0, "combo_list::get_next()=%d", get_last()+1 );
  return get_last()+1;
}

combodata *combo_list::alloc_node ()
{
  return new combodata;
}

void combo_list::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      combodata* temp = (combodata*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

void combo_list::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  calculate_internals();
  void_ptr_length = 0; //SPR 158393
  TR_DEBUG1( OPERATOR_TOOL, BIT_15,0, "combo_list::Zap() num=%d", get_last()  );
}

combodata* combo_list::get_combodata ( int nn )
{
  if ( nn >= 0 && nn < void_ptr_length )
    {
      return ((combodata *)void_ptr[nn] );
    }
  return ( (combodata *)NULL );
}

void combo_list::create_list ( int nn, int mm, EVD_GDT_TYPE ngdt, int nprop, guid npin ) // convience routines
{
  combodata *cl = get_combodata ( nn );
  TR_DEBUG6( OPERATOR_TOOL, BIT_15,0, "combo_list::create_list(%d,%d)keys t=%d,p=%d,g=%d = 0x%X",
	     nn, mm, (int)ngdt, nprop, (int)npin, cl );
  if ( cl == NULL )
    {
      cl = alloc_node();
      cl->create_combodata ( mm, ngdt, nprop, npin );
      set_index( nn, cl);  // insert_index( nn, cl); //
      calculate_internals();
    }
  else
    cl->create_combodata ( mm, ngdt, nprop, npin );
}

int combo_list::get_length (int nn)
{
  combodata *cl = get_combodata ( nn );
  if ( cl)
    return cl->get_length();
  return 0;
}

void combo_list::set_entry ( int nn, int mm, const char *str )
{
  combodata *cl = get_combodata ( nn );
  if (cl)
    {
      TR_DEBUG3( OPERATOR_TOOL, BIT_15,0, "combo_list::set_entry (%d,%d) = %s", nn, mm, EV_NS(str));
      cl->set_entry( mm, str );
    }
}

const char* combo_list::get_entry ( int nn, int mm )
{
  combodata *cl = get_combodata ( nn );
  if ( cl)
    return cl->get_entry( mm );
  return NULL;
}

const char **combo_list::get_list (int nn)
{
   combodata *cl = get_combodata ( nn ) ;
   if ( cl)
     return cl->get_list();
   return NULL;
}


int combo_list::get_gdtprop_index ( EVD_GDT_TYPE ngdt, int nprop, guid npin )
{
  combodata *cd = NULL;
  int nn =0;
  for ( nn= 0; nn < void_ptr_length; nn++ )
    {
      cd = get_combodata ( nn );
      if ( cd && cd->am_i( ngdt, nprop, npin) )
	return nn;
    }
  return -1;
}

//
//
// enum support
//
//
// enum support

void gdt_tree_house::zap_combolists()
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_21, 0,
	     "gdt_tree_house::zap_combolists()m_combostrings=%x",m_combostrings );

  if (m_combostrings)
    m_combostrings->Zap();
}

void gdt_tree_house::fetch_combolists()
{
  TR_DEBUG1( OPERATOR_TOOL, BIT_21, 0,
	     "gdt_tree_house::fetch_combolists()m_combostrings=%x",m_combostrings );

  extract_combo ((gdt_tree_node *)get_root_node() );
}

int gdt_tree_house::get_comboindex ( EVD_GDT_TYPE gtype, int propn, guid gpin )
{
  if (m_combostrings)
    return m_combostrings->get_gdtprop_index( gtype, propn, gpin );
  return -1;
}

const char **gdt_tree_house::get_combolist( int indec )
{
  if (m_combostrings)
    return m_combostrings->get_list(indec);
  return NULL;
}

const char *gdt_tree_house::get_comboentry( int index, int entryn )
{
  if (m_combostrings)
    return m_combostrings->get_entry (index,entryn);
  return NULL;
}

int gdt_tree_house::num_combolist( int index )
{
  if (m_combostrings)
    return m_combostrings->get_length (index);
  return 0;
}

combo_list *gdt_tree_house::get_combolist() const ///< returns combo cache
{
  return m_combostrings;
}

void gdt_tree_house::extract_combo(gdt_tree_node *what)
{
  gdt_tree_node *paren = (gdt_tree_node *)get_parent_folder (what);
  while ( what != NULL )
    {
      if ( m_gdt ) //  && m_combostrings ) // if there is something there, unpack it
	{
	  SharedMemory::lock shmLock; // get semaphore
	  int coren= 0, cmax = 0, rvp = 0, vpmax = 0, prs = 0;
	  GDTPropertyRef* cxp = NULL; // the property
	  int xx = 0, ex = -1, ee=0, emax = 0, ppmax = 0, propn= 0;
	  int parray = 0, ppenum = 0, nenum = 0;
	  int row = 0, nrows = 0;

 	  EV_GDTCore *core = what->get_core();
	  if (core && what->get_handle() > INVALID_GUID ) // this will fail for pins,groups :(
	    {
	      ppmax = core->NumProperties();              // number of properties for this gdt
 	      for ( propn = 0; propn<ppmax; propn++ )     // do all properties in a core
		{
		  cxp = core->GetProperty (propn);        // get the property
		  if (cxp && ( cxp->GetType() == GDT_PROPERTY_TYPE_ENUM
			       ||  cxp->GetType() == GDT_PROPERTY_TYPE_TABLE ) ) // slam dunk, its an enum, process it
		    {
		      nenum = cxp->get_pin_enumeration( what->get_handle());

		      //ex = m_combostrings->get_gdtprop_index ( what->get_gdttype(), propn, what->get_handle() ); // is there?
		      ex = -1; //SPR 158393
		      TR_DEBUG3( OPERATOR_TOOL, BIT_19,0,
				 "gdt_tree_house::extract_combo()1 = %s, num=%d, index=%d ",
				 what->tostring(), nenum, ex );
		      if (ex==-1) // not created yet, do it now.
			{
			  emax = cxp->getNumEnum(nenum); // who many enum strings?
			  ex = m_combostrings->get_next();  // get the next avaliable handle
			  TR_DEBUG5( OPERATOR_TOOL, BIT_19,0,
				     "gdt_tree_house::extract_combo()2 create combo %d, num = %d for %s prop%d guid%d",
				     ex, emax, core->GetTypeName(), propn, what->get_handle() );
			  if (ex >= 0 && emax > 0 )
			    {

			      m_combostrings->create_list (ex, emax, what->get_gdttype(), propn, what->get_handle() );
			      for ( xx=0; xx<emax; xx++)
				{
				  m_combostrings->set_entry(ex, xx, cxp->getEnumElement(xx, nenum) );
				}
			    }
			}
		    }
		}
	    }
	}

      if ( what->get_type() == TF_TREE_FOLDER ) // walk into children
	{
	  gdt_tree_node *child = (gdt_tree_node *)what->get_child();
	  if ( child != NULL ) extract_combo ( child );
	}
      what = (gdt_tree_node *)what->get_next();
    }
}


