#ifndef MODEVAR_H
#define MODEVAR_H

#include <string.h>

typedef enum 
{
    MODEV_BOOL,
    MODEV_INT,
    MODEV_FLOAT,
	MODEV_STRING
} MODEVARIABLE_TYPE;

#ifdef __cplusplus
class StiModeVariable 
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    const char * GetName (void) const {return m_name;}
    void SetName (const char*    in) {strncpy(m_name, in, 255);m_name[255]='\0';}
    int  GetIntValue (void) const {return m_intValue;}
    void SetIntValue (int in)     {m_intValue = in; SetType(MODEV_INT); }
    double GetFloatValue (void) const {return m_floatValue;}
    void SetFloatValue (double in)     {m_floatValue = in; SetType(MODEV_FLOAT); }
    const char * GetStringValue (void) const {return m_stringValue;}
    void SetStringValue (const char * in)     {strncpy(m_stringValue, in, 255);m_stringValue[255]='\0'; SetType(MODEV_STRING); }
	MODEVARIABLE_TYPE GetType (void) const {return m_type;}
    void SetType (MODEVARIABLE_TYPE in) {m_type = in;}

    StiModeVariable ();
	StiModeVariable (const char *name);
	StiModeVariable (const StiModeVariable&);
    StiModeVariable& operator = (const StiModeVariable&);

	// Serialization support items
//	DECLARE_SERIAL(StiModeVariable)
//	void Serialize(CArchive& ar);
    private:
    char m_name[256];
    MODEVARIABLE_TYPE m_type;
    int     m_intValue;
    double  m_floatValue;
	char m_stringValue[256];
};

typedef struct StiModeVarNode_t StiModeVarNode;
 
struct StiModeVarNode_t
{
	StiModeVariable*	var;
	StiModeVarNode*		next;
};



class StiModeVariableList 
{
    public:
    StiModeVariable* GetHeadVar (void);
    StiModeVariable* GetNextVar (void);
    StiModeVariable* GetModeVariable (const char*);
    StiModeVariable* AddVariable(StiModeVariable& var);
    void Empty (void);
	int LoadList(const char * filename, int label=0, const char * prefix = NULL); 
    StiModeVariableList ();
	~StiModeVariableList ();
	const char * GetLabel (void) const {return m_label;}
    private:
	StiModeVarNode* m_head;
	StiModeVarNode* m_current;
	StiModeVarNode* m_tail;
    char m_label[512];
};
#endif

#endif
