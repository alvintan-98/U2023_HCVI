#include "ModeVar.h"
#include <strings.h>
#include <fstream>
#include <stdio.h>


StiModeVariable::StiModeVariable ()
{
   SetIntValue (0);
   SetFloatValue (0.0);
   SetStringValue("");
   SetType(MODEV_BOOL);
}

StiModeVariable::StiModeVariable (const char *name)
{
   SetName(name);
   SetIntValue (0);
   SetFloatValue (0.0);
   SetStringValue("");
   SetType(MODEV_BOOL);
}

StiModeVariable& StiModeVariable::operator = (const StiModeVariable& source)
{
   SetName       (source.GetName());
   SetType       (source.GetType());

   MODEVARIABLE_TYPE typeSave = GetType();  //SPR 131725 - Save current type

   SetIntValue   (source.GetIntValue());
   SetFloatValue (source.GetFloatValue());
   SetStringValue (source.GetStringValue());

   //SPR 131725  Put back saved var type.  Previous changes to
   //the Set<type>Value functions are causing the type to be set
   //to the incorrect value.
   SetType(typeSave);
   return *this;
}

/*
StiModeVariable::Serialize (CArchive& ar)
{
// Not implemented yet
}
*/


StiModeVariableList::StiModeVariableList ()
{
	m_head=NULL;
	m_tail=NULL;
	m_current=NULL;
	strcpy(m_label,"");
}


StiModeVariableList::~StiModeVariableList ()
{
	Empty();
}

StiModeVariable* StiModeVariableList::GetHeadVar (void)
{
	StiModeVariable* var;
	m_current=m_head;
	if (m_head==NULL) return NULL;
	var=m_current->var;
	m_current=m_current->next;
	return var;
}


StiModeVariable* StiModeVariableList::GetNextVar (void)
{
	StiModeVariable* var;
	if (m_current==NULL) return NULL;
	var=m_current->var;
	m_current=m_current->next;
	return var;
}


StiModeVariable* StiModeVariableList::GetModeVariable (const char* name)
{
	StiModeVariable* var;
	var=GetHeadVar();
	while (var!=NULL && strcmp(var->GetName(),name)!=0) 
		var=GetNextVar();
	return var;
}

// It is the caller's responsibility not to add duplicate variable names
StiModeVariable* StiModeVariableList::AddVariable(StiModeVariable& var)
{
	StiModeVarNode * node;
	node=new StiModeVarNode;
	node->var=new StiModeVariable;
	node->next=NULL;
	*(node->var)=var;
	if (m_head==NULL)
	{
		m_head=node;
		m_tail=node;
	}
	else
	{
		// Lost the tail.
		// Find it again to prevent returning NULL and crashing.
		if (m_tail==NULL) {
			m_tail = m_head;
			while (m_tail->next) m_tail = m_tail->next;
		}
		m_tail->next=node;
		m_tail=node;
	}
	return node->var;
}

void StiModeVariableList::Empty (void)
{
	StiModeVarNode * node;
	while (m_head!=NULL)
	{
		node=m_head;
		delete node->var;
		m_head=node->next;
		delete node;
	}
	m_tail=NULL;
	m_current=NULL;
}


int StiModeVariableList::LoadList(const char * filename, int label, const char * prefix)
{
	StiModeVariable var;
	std::fstream file;
//	char name[256];
//	char type[256];
//	char value[512];
	char buf[512];
	int int_val;
	float float_val;
	bool exitCond = false;
	int file_label=0;

	Empty();
	file.open(filename, std::ios::in);
	if (!file.good())
		exitCond = true;

	strcpy(m_label,"ModeVar");

	while ((file.good()) /*&& (!exitCond)*/)
	{
		file.getline(buf,512);

		if (buf[0]=='\0') //empty string
			continue;
		if (strstr(buf,"--")==buf) //comment line
			continue;

		char * tname;
		char * ttype;
		char * tvalue;
		const char seps[]   = " \t\n";
		const char seps2[]   = "\n\0";

		char *lasts(0);
		tname=strtok_r(buf,seps, &lasts);
		if (!tname)
			continue;
		if (prefix!=NULL)
		{
			if (strcmp(tname,prefix))
				continue; // prefix doesn't match
			else
				tname=strtok_r(NULL,seps, &lasts);
		}
		ttype=strtok_r(NULL,seps, &lasts);
		tvalue=strtok_r(NULL,seps2, &lasts);

//		if (sscanf(buf,"%s %s %[^\n\0]",name, type,value)!=3)
		if (!tname || !ttype || !tvalue)
			continue;

		if (strcmp(ttype,"label")==0)
		{
			if (sscanf(tvalue,"%d",&int_val)!=1)
				exitCond = true;
			else
			{
				file_label=int_val;
				strcpy(m_label,tname);			
			}
			continue;
		}
		if (file_label!=label)
			continue;

		if (strcmp(ttype,"bool")==0)
		{
			if (sscanf(tvalue,"%d",&int_val)!=1)
			{
				exitCond = true;
				continue;
			}
			var.SetName(tname);
			var.SetIntValue(int_val);
			var.SetType(MODEV_BOOL);
		}
		else
		if (strcmp(ttype,"int")==0)
		{
			if (sscanf(tvalue,"%d",&int_val)!=1)
			{
				exitCond = true;
				continue;
			}
			var.SetName(tname);
			var.SetType(MODEV_INT);
			var.SetIntValue(int_val);
		}
		else
		if (strcmp(ttype,"float")==0)
		{
			if (sscanf(tvalue,"%f",&float_val)!=1)
			{
				exitCond = true;
				continue;
			}
			var.SetName(tname);
			var.SetType(MODEV_FLOAT);
			var.SetFloatValue(float_val);
		}
		else
		if (strcmp(ttype,"string")==0)
		{
			char string_val[256];
			const char sepsstr[]   = "\"";
			int t_start=0;
			int t_end=0;
			while (tvalue[t_start]!='\"' && tvalue[t_start]!='\0' && t_start<256)
				t_start++;
			if (tvalue[t_start]!='\"')
			{
				exitCond = true;
				continue;
			}
			else
			{
				t_start++;
				while (tvalue[t_end+t_start]!='\"' && tvalue[t_start+t_end]!='\0' && t_end<256)
				{
					string_val[t_end]=tvalue[t_end+t_start];
					t_end++;
				}
				if (tvalue[t_end+t_start]!='\"')
				{
					exitCond = true;
					continue;
				}
				else
				{
					string_val[t_end]='\0';
					var.SetName(tname);
					var.SetType(MODEV_STRING);
					var.SetStringValue(string_val);
				}
			}
/*			
	// Doesn't work as expected therefore bulky scheme avobe is used.
			if ((string_val=strtok_r(tvalue,sepsstr, &lasts))==NULL)
				exitCond = true;
			else
//			if ((string_val=strtok_r(NULL,sepsstr, &lasts))==NULL)
//				exitCond = true;
//			else
			{	
				var.SetName(tname);
				var.SetType(MODEV_STRING);
				var.SetStringValue(string_val);
			}
			*/
		}
		else
		{
//			file.getline(buf,512);
			exitCond = true;
			continue;
		}
		AddVariable(var);
	}
	file.close();
	
	if (exitCond)	
	{
		//there were errors during parsing
		return 0;
	}
	return 1;
}
