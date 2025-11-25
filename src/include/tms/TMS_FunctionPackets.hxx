#ifndef TMS_FUNCTION_PACKETS_HXX
#define TMS_FUNCTION_PACKETS_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1999.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Global TMS Function Packets
//  History:     
//    03/23/99 EvB Created
//
//**************************************************************************
#ifndef TMS_IGNORE_INCLUDES
#include <tms/TMSPacket.hxx>
#include <tms/TMSPacketExt.hxx>
#include <tms/TMSTransport.hxx>
#include <tms/TMS_PacketTypes.hxx>
#include <Multisite.hxx>
#endif

// TMS Base Packet Level
// -------------------------------------------------------------------------------------

class evt_TMS_FunctionPacket : public evt_TMSFunctionPacket {
	private:
		evt_TMS_FunctionPacket();
	protected:
		evt_TMS_FunctionPacket(evt_TMS_FunctionPacketID fpid) :
			evt_TMSFunctionPacket(PCID_TMS, fpid) { }
	public:
		~evt_TMS_FunctionPacket() { };
};

// TMS Function Packet Level
// -------------------------------------------------------------------------------------

class evt_TMS_ErrorFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_ErrorFPacket();
	public:
		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_ErrorFPacket,
			evt_ErrorExt,        ReplyError  // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_ErrorFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);
		~evt_TMS_ErrorFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_PinMapFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_PinMapFPacket();
	public:
		int                     PinMapPgid;    // Pin Group/Pin Map ID

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_PinMapFPacket,
			evt_ArrayExt<int>,  PinMapArr	   // Pin Group/Pin Map array
		);
		EXT_INTERFACE();
	public:
		evt_TMS_PinMapFPacket(int Pgid, int *PinMap, int Len);
		~evt_TMS_PinMapFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_NewContextFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_NewContextFPacket();
	public:
		int                     ContextTCID;			//	network byte order
		int                     ContextTestHead;		//	network byte order

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_TMS_NewContextFPacket );
		EXT_INTERFACE();
	public:
		evt_TMS_NewContextFPacket(int tcid, int test_head);
		~evt_TMS_NewContextFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_SetContextFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_SetContextFPacket();
	public:
		int                     ContextTCID;			//	network byte order

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_TMS_SetContextFPacket );
		EXT_INTERFACE();
	public:
		evt_TMS_SetContextFPacket(int tcid);
		~evt_TMS_SetContextFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_DeleteContextFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_DeleteContextFPacket();
	public:
		int                     ContextTCID;			//	network byte order

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_TMS_SetContextFPacket );
		EXT_INTERFACE();
	public:
		evt_TMS_DeleteContextFPacket(int tcid);
		~evt_TMS_DeleteContextFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_SetActiveSitesFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_SetActiveSitesFPacket();
	public:
		// We can't directly sent the site info because the class changes sizes
		// between exec_lib and tpa.
		LWORD        SiteInfo[SiteArrayWords];  // Site info data	network byte order
		
		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_TMS_SetActiveSitesFPacket );
		EXT_INTERFACE();
	public:
		evt_TMS_SetActiveSitesFPacket(ev_SiteInfo &active_site_info);
		~evt_TMS_SetActiveSitesFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_SetLoadedSitesFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_SetLoadedSitesFPacket();
	public:
		LWORD        SiteInfo[SiteArrayWords];  // Site info data	network byte order

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_TMS_SetLoadedSitesFPacket );
		EXT_INTERFACE();
	public:
		evt_TMS_SetLoadedSitesFPacket(ev_SiteInfo &loaded_site_info);
		~evt_TMS_SetLoadedSitesFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_LoadModuleFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_LoadModuleFPacket();
	public:
        int                        SiteNumber;     // Site number this applies to
        int                        ModuleHandle;   // Unique number close to zero used as reload id */

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE2( evt_TMS_LoadModuleFPacket,
			evt_StringExt,         ModuleName,	   // Name of the module
			evt_StringExt,         ModuleData	   // Text stream which is the module data
		);
		EXT_INTERFACE();
	public:
		evt_TMS_LoadModuleFPacket(int module_handle, char *module_name,
			int site_number, char *module_data);
		~evt_TMS_LoadModuleFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_LoadModuleReplyFPacket : public evt_TMS_FunctionPacket {
	public:

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_LoadModuleReplyFPacket,
			evt_ErrorExt,      ReplyError   // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_LoadModuleReplyFPacket();
		evt_TMS_LoadModuleReplyFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);

		~evt_TMS_LoadModuleReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_ReloadModuleFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_ReloadModuleFPacket();
	public:
        int                        SiteNumber;     // Site number this applies to
        int                        ModuleHandle;   // Unique number close to zero used as reload id */

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE2( evt_TMS_ReloadModuleFPacket,
			evt_StringExt,         ModuleName,	   // Name of the module
			evt_StringExt,         ModuleData	   // Text stream which is the module data
		);
		EXT_INTERFACE();
	public:
		evt_TMS_ReloadModuleFPacket(int module_handle, char *module_name,
			int site_number, char *module_data);
		~evt_TMS_ReloadModuleFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_ReloadModuleReplyFPacket : public evt_TMS_FunctionPacket {
	public:

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_ReloadModuleReplyFPacket,
			evt_ErrorExt,      ReplyError   // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_ReloadModuleReplyFPacket();
		evt_TMS_ReloadModuleReplyFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);

		~evt_TMS_ReloadModuleReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};
class evt_TMS_ExecCalcFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_ExecCalcFPacket();
	public:
		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_ExecCalcFPacket,
			evt_StringExt,         CalcName	   	// Name of the calc
		);
		EXT_INTERFACE();
	public:
		evt_TMS_ExecCalcFPacket(char *calc_name);
		~evt_TMS_ExecCalcFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_ExecCalcReplyFPacket : public evt_TMS_FunctionPacket {
	public:

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_ExecCalcReplyFPacket,
			evt_ErrorExt,      ReplyError   // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_ExecCalcReplyFPacket();
		evt_TMS_ExecCalcReplyFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);

		~evt_TMS_ExecCalcReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_EnableModuleFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_EnableModuleFPacket();
	public:
		int ModuleHandle;

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE0( evt_TMS_EnableModuleFPacket );
		EXT_INTERFACE();
	public:
		evt_TMS_EnableModuleFPacket(int module_handle);
		~evt_TMS_EnableModuleFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_CompileResetFPacket : public evt_TMS_FunctionPacket {
    	public:
    		EXT_DEFINE0( evt_TMS_CompileResetFPacket );
		EXT_INTERFACE();

	public:
		evt_TMS_CompileResetFPacket();
		~evt_TMS_CompileResetFPacket() {}

		void Execute(evt_TMSActionPacket &reply_packet );
};

class evt_TMS_RecompileAllFPacket : public evt_TMS_FunctionPacket {
    	public:
    		EXT_DEFINE0( evt_TMS_RecompileAllFPacket );
		EXT_INTERFACE();

	public:
		evt_TMS_RecompileAllFPacket();
		~evt_TMS_RecompileAllFPacket() {}

		void Execute(evt_TMSActionPacket &reply_packet );
};

class evt_TMS_RecompileAllReplyFPacket : public evt_TMS_FunctionPacket {
	public:

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_RecompileAllReplyFPacket,
			evt_ErrorExt,      ReplyError   // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_RecompileAllReplyFPacket();
		evt_TMS_RecompileAllReplyFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);

		~evt_TMS_RecompileAllReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_CompileModuleFPacket : public evt_TMS_FunctionPacket {
	private:
    		evt_TMS_CompileModuleFPacket();
    	public:
    		EXT_DEFINE1( evt_TMS_CompileModuleFPacket,
			     evt_StringExt, ModuleName
			    );
		EXT_INTERFACE();

	public:
		evt_TMS_CompileModuleFPacket( char *module_name);
		~evt_TMS_CompileModuleFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet );
};

class evt_TMS_CompileModuleReplyFPacket : public evt_TMS_FunctionPacket {
	public:

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_CompileModuleReplyFPacket,
			evt_ErrorExt,      ReplyError   // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_CompileModuleReplyFPacket();
		evt_TMS_CompileModuleReplyFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);

		~evt_TMS_CompileModuleReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

// For variables

#define VTYPE_Array      0x8000000

enum evt_TMS_VariableType {
	VTYPE_Invalid =      -2,
	VTYPE_Unknown =      -1,
	VTYPE_Integer =       0,
	VTYPE_Float,
	VTYPE_Double,
	VTYPE_ArrayInteger = VTYPE_Integer | VTYPE_Array,
	VTYPE_ArrayFloat   = VTYPE_Float | VTYPE_Array,
	VTYPE_ArrayDouble  = VTYPE_Double | VTYPE_Array
};

class evt_TMS_SetVariableFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_SetVariableFPacket();
	public:
		int                     SiteNumber;	// Associated site number
		int                     DataLen;    // 
		evt_TMS_VariableType    VarType;    // Variable type
		int                     Pass;       // Internal knowledge of passes (for cached events)

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE2( evt_TMS_SetVariableFPacket,
			evt_StringExt,      VarName,     // Name of the variable
			evt_ArrayExt<char>, VarData      // Data storage (use char since we don't know)
		);
		EXT_INTERFACE();
	public:
		evt_TMS_SetVariableFPacket(char *var_name, int site_num,
			evt_TMS_VariableType var_type, char *data, int length);
		~evt_TMS_SetVariableFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_GetVariableFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_GetVariableFPacket();
	public:
		int                     SiteNumber;	// Associated site number
		char                   *VarBlock;   // Pointer in memory for reply block

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_GetVariableFPacket,
			evt_StringExt,      VarName     // Name of the variable
		);
		EXT_INTERFACE();
	public:
		evt_TMS_GetVariableFPacket(char *var_name, int site_number, char *reply_ptr);
		~evt_TMS_GetVariableFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_GetVariableReplyFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_GetVariableReplyFPacket();
	public:
		int                      SiteNumber;  // Associated site number
		char                    *VarBlock;    // Pointer in memory for reply block
		int                      DataLen;     // Length of data
		evt_TMS_VariableType     VarType;     // Variable type

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE2( evt_TMS_GetVariableReplyFPacket,
			evt_ArrayExt<char>,  VarData,     // Data storage (use char since we don't know)
			evt_ErrorExt,        ReplyError   // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_GetVariableReplyFPacket(int site_num, char *reply_ptr, int data_len,
			evt_TMS_VariableType var_type, void *data );
		evt_TMS_GetVariableReplyFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);
		~evt_TMS_GetVariableReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};


class evt_TMS_ExportVariableFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_ExportVariableFPacket();
	public:
		int                     SiteNumber;	// Associated site number
		int                     TypeOfVar;   	// the type of the requested variable 

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE1( evt_TMS_ExportVariableFPacket,
			evt_StringExt,      VarName     // Name of the variable
		);
		EXT_INTERFACE();
	public:
		evt_TMS_ExportVariableFPacket(char *var_name, int site_number,  int var_type);
		~evt_TMS_ExportVariableFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};

class evt_TMS_ExportVariableReplyFPacket : public evt_TMS_FunctionPacket {
	private:
		evt_TMS_ExportVariableReplyFPacket();
	public:
		int                      SiteNumber;  // Associated site number
		int			 ByteLen;     // the length if the data in bytes

		// Parts of these macros chance the access level, so make sure to put them
		// at the end of each access scope or else you may get some suprises.
		EXT_DEFINE2( evt_TMS_ExportVariableReplyFPacket,
			evt_ArrayExt<char>,  VarData,     // Data storage (use char since we don't know)
			evt_ErrorExt,        ReplyError   // An error if we have one
		);
		EXT_INTERFACE();
	public:
		evt_TMS_ExportVariableReplyFPacket(int site_num, int byte_len, void *data );

		evt_TMS_ExportVariableReplyFPacket(evt_ErrorLevel err_lvl,
			evt_ErrorCode err_code, const char *err);
		~evt_TMS_ExportVariableReplyFPacket() { }

		void Execute(evt_TMSActionPacket &reply_packet);
};


#if !defined(TMS)
// Callbacks from TMS to specific instrument handlers.

void evt_GetVariableReply (int site, evt_TMS_VariableType, void *data, int data_len);
void evt_ReportError (evt_ErrorLevel, evt_ErrorCode, const char *);

#endif

#endif

