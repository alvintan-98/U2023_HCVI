#ifndef SUSPEND_STATE_HXX
#define SUSPEND_STATE_HXX
 
#include <symtab.hxx>
#include <MasterCellList.hxx>
#include <array_typedefs.hxx>

class EVO_SuspendState : public BaseSymbol {
private:
	boolean		ss_up_to_date;
	int		num_setup_objs;
	BaseSymbolArray setup_objs;
	EV_Mcl		mcl;
	
public:
	EVO_SuspendState (const char *name = NULL);
	EVO_SuspendState (const EVO_SuspendState &other);
	~EVO_SuspendState ();

	boolean AddSetupObj (int index, BaseSymbol *setup_obj); //add a suspend state setup object
								//at location index
	boolean RemoveSetupObj (int index);	//remove a suspend state setup object from location index.
						//the setup objects array is not compressed
	BaseSymbol *GetSetupObj (int index) const;	//retrieve a suspend state setup object
	int SqueezeSuspendObjs (int index = 0);	// Move everything to the right of
						// cell index one cell to the left
						// squeezing out position index.
	
	EV_Mcl &GetMcl ();
	int NumSetupObj () const;

	// the following routines deals with ascii i/o and shmem dumps
	boolean PutSetupObject (BaseSymbol *sym, int which);
   protected:
        virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
      virtual void SetAncChange__vtl( BaseStatusObj*    the_obj,
                                      const EVO_Status& the_status,
                                      EVO_StatusData*   the_data );

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
        virtual boolean Execute__vtl();
#endif
};

#endif
