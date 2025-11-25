#ifndef _CORE_TESTERBUS_CAP_EVENT_H_
#define _CORE_TESTERBUS_CAP_EVENT_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    TesterBus.Event             system area.
 *    TesterBus.Event.Debug       debug area. Usage triggers eventFolder/eventMessage collection activities.
 *    TesterBus.Event.Capability
 *    TesterBus.Event.Folder
 *    TesterBus.Event.Message
 *    TesterBus.Event.TimeMark
 *
*/
#include "testerbus/eventbus/EventHandler.h"
#include "testerbus/eventbus/EventDebugClient.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus { namespace Cap {
                
			//-----------------------------------------------------------------------
			// Event.Capability driver
			class EventCblCap : public Cosmos::CapDriver {
				const EventHandler::SystemCapabilities &_sysCaps;
				const EventLink::Capability::AttributeSet *_attrVals;
				const EventLink::Capability *_selectedCap;
				std::string _selectedAttr;
				
				//----------------------------------------------------
				~EventCblCap(); // Only deleted by base-class definition.

				EventCblCap(Cosmos::CapContext&, const EventHandler::SystemCapabilities&);
				//----------------------------------------------------

				void setName (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getNames(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				void setAttr (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getAttr (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getAttrs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getVals (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				void _display(const Core::Resource&, std::ostream&);
				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory, private TesterItf {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EventCblCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				EventCblCap(const EventCblCap&);
				EventCblCap &operator=(const EventCblCap&);
			};

			//-----------------------------------------------------------------------
			// Event Debug client area 
            class EventDbgCap : public Cosmos::CapDriver {
                Core::TesterBus::EventDebugClient _dbgClient;
				std::string _fldName;
                double _waitTout;
                bool _clrOnChk;
                bool _clrOnGet;

				~EventDbgCap(); // Only deleted by base-class definition.
				EventDbgCap(Cosmos::CapContext&);

				//----------------------------------------------------
				void getValFolders(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getActFolders(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);                
				void getDelFolders(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				void fldrName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getFName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void isFldKwn(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getFoldr(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				void enActCnts(const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
				void clrActCnt(const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
				void getActCnt(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getActCnts(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
                
				void regMark(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
                void getMark(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
                void clrMkMsg(const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
				void clrMkCnt(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
                void getMkCnt(const Cosmos::Token&, int&, Cosmos::CapContext&);

                void waitTout(const Cosmos::Token&, double, Cosmos::CapContext&, bool); // Wait timeout
                void getTout (const Cosmos::Token&, double&, Cosmos::CapContext&);
                void waitFMrk(const Cosmos::Token&, bool&, Cosmos::CapContext&); // Wait for timeout
				void clrOnGet(const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
				void getMkMsg(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
                
			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory, private TesterItf {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EventDbgCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

					Factory(const Factory&) = delete; // No assignment.
					Factory &operator=(const Factory&) = delete; // No Copies.
				};

				EventDbgCap(const EventDbgCap&) = delete; // No assignment.
				EventDbgCap &operator=(const EventDbgCap&) = delete;// No copies
			};

			//-----------------------------------------------------------------------
			// Event.Folder driver
			class EventFldCap : public Cosmos::CapDriver {

				Cosmos::CapContext &_cxt;  // Used in destruction.

				std::string _selectS; // Navigation selection data.
				int         _selectI;

				const Core::EventFolder *_view; // Pointer to the folder being viewed.
				Core::EventFolder *_build;  // Pointer to the folder being built.

				Cosmos::ManagedObjectPointer<Core::EventFolder::WaitForEvent> _waiter;
				int _waitIndex;	// Last timeMark waited on.

				//----------------------------------------------------
				~EventFldCap(); // Only deleted by base-class definition.
				void _cleanout(Cosmos::CapContext&);
				void _noObjErr(const Cosmos::Token&, Cosmos::CapContext&, bool isBuild);

				EventFldCap(Cosmos::CapContext&, const Core::EventFolder *viewFld = 0);
				//----------------------------------------------------

				// Name of active folders in this thread.
				void getNames(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				// Generic I & S select.  (I select used for msg and time mark indexing).
				void selectI(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void selectS(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				void findFolder(const Cosmos::Token&, bool &val, Cosmos::CapContext&);
				void newFolder(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				
				void setName (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void getTId  (const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext&);

				void getFId  (const Cosmos::Token&, int &val, Cosmos::CapContext&);
				void getFIds (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);

				void isActive(const Cosmos::Token&, bool &val, Cosmos::CapContext&);

				void setTimeout(const Cosmos::Token&, double,  Cosmos::CapContext&, bool);
				void getTimeout(const Cosmos::Token&, double&, Cosmos::CapContext&);

				// Invoke methods.
				void doAllocate(const Cosmos::Token&, Cosmos::CapContext&);
				void doRegister(const Cosmos::Token&, Cosmos::CapContext&);
				void doRelease (const Cosmos::Token&, Cosmos::CapContext&);
				
				void getMsgs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getMIds(const Cosmos::Token&, Cosmos::ArrayOfInt&,    int,int, Cosmos::CapContext&);

				const Cosmos::CapRoute::Node *getMsg (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *newMsgA(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void newMsgS(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				void genMsgS(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void genMsgA(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				void waitMsgS(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void waitMsgA(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void waitAny(const Cosmos::Token&, bool&, Cosmos::CapContext&);

				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

                void getMsgHwId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
                void getMsgAllIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);

				void getNumMarks (const Cosmos::Token&, int&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getTimeMark (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void clrHistory(const Cosmos::Token&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EventFldCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const Core::EventFolder&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				EventFldCap(const EventFldCap&);
				EventFldCap &operator=(const EventFldCap&);
			};

			//-----------------------------------------------------------------------
			// Event.Intent driver, used to build / view an EventMessage::Intent object.
			//  An Intent object once created is a const object.
			//  For building the EventIntCap contains working
			//    intentName and attribMap objects.  
			//  These are moved (and cleared) to a const Intent object when the intent is taken.
			class EventIntCap : public Cosmos::CapDriver {
				const EventMessage::Intent *_view;
				std::string _selectedAtt; // Navigation into aMap;

				// Build structs, Rsrc in obtained from the getHWC.getResource area.
				std::string _buildName;
				EventMessage::Intent::AttributeMap _buildMap;

				//----------------------------------------------------
				~EventIntCap(); // Only deleted by base-class definition.

				EventIntCap(const EventMessage::Intent*);
				//----------------------------------------------------

				const EventMessage::Intent *_makeIntent(Cosmos::CapContext&);

				void bldName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void setAttr(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getAttr (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getAttrs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				void parseVal(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void addVal (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void addVals(const Cosmos::Token&, const Cosmos::ConstArrayOfString&, int,int, Cosmos::CapContext&, bool);
				void getVals (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				
				void _display(std::ostream&, const Core::Resource&);
				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EventIntCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Core::EventMessage::Intent *makeIntent(Cosmos::CapContext&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const EventMessage::Intent&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				EventIntCap(const EventIntCap&);
				EventIntCap &operator=(const EventIntCap&);
			};

			//-----------------------------------------------------------------------
			// Event.Message driver
			class EventMsgCap : public Cosmos::CapDriver {
				const EventMessage &_msg;
				EventMessage *_wmsg;
				Cosmos::PooledString _intentName;
				std::string _dispOffs;
                bool _rdClr;

				//----------------------------------------------------
				~EventMsgCap(); // Only deleted by base-class definition.

				EventMsgCap(EventMessage&);
				EventMsgCap(const EventMessage&);
				//----------------------------------------------------

				const EventMessage &_getMsg() { return _msg; }
				EventMessage *_getWMsg() { return _wmsg; }

				void getTId  (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
				void getUId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getEHwId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getType (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void isRecded(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void isCpuGen(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void hasOcred(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void setRdClr(const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
				void hasOcrHw(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void mkQuiet (const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
				void isQuiet (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void lastOcrd(const Cosmos::Token&, int&,  Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *lastOcrd(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				void setDispOffs(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDispActs(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getDispGens(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void clrDepend(const Cosmos::Token&, bool, Cosmos::CapContext&, bool);
				void hasDepend(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void setDepend(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getDepend(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

                void clrIntnt(const Cosmos::Token&, Cosmos::CapContext&);
				void setIName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getIName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void intentActs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getActor(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void addActor(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				void intentGens(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getGenerator(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void addGenerator(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

                void getActions(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

                void cpuGen(const Cosmos::Token&, Cosmos::CapContext&);

				void _display(const Core::Resource&, std::ostream&);
				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EventMsgCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static Core::EventMessage &getMsg(Cosmos::CapContext&);
					static const Core::EventMessage &getConstMsg(Cosmos::CapContext&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, EventMessage&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const EventMessage&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				EventMsgCap(const EventMsgCap&);
				EventMsgCap &operator=(const EventMsgCap&);
			};

			//-----------------------------------------------------------------------
			// Event system area 
            class EventSysCap : public Cosmos::CapDriver {
                Core::TesterBus::EventHandler &_par;
				std::string _selS;
                int _selI;

				~EventSysCap(); // Only deleted by base-class definition.
				EventSysCap(Cosmos::CapContext&, Core::TesterBus::EventHandler&);

				//----------------------------------------------------
				void syncStat(const Cosmos::Token&, Cosmos::CapContext&);

                void _display(const Cosmos::Token&, std::ostream&);
				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory, private TesterItf {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EventSysCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

					Factory(const Factory&) = delete; // No assignment.
					Factory &operator=(const Factory&) = delete; // No Copies.
				};

				EventSysCap(const EventSysCap&) = delete; // No assignment.
				EventSysCap &operator=(const EventSysCap&) = delete;// No copies
			};

			//-----------------------------------------------------------------------
			// Event.TimeMark driver
			class EventTmkCap : public Cosmos::CapDriver {
				const EventTimeMark _tMark;

				//----------------------------------------------------
				~EventTmkCap(); // Only deleted by base-class definition.

				EventTmkCap(const EventTimeMark&);
				//----------------------------------------------------

				void getTid  (const Cosmos::Token&,    Cosmos::long64&, Cosmos::CapContext&);
				void getEid  (const Cosmos::Token&,    int&, Cosmos::CapContext&);
				void isCpuGen(const Cosmos::Token&,   bool&, Cosmos::CapContext&);
				void getTime (const Cosmos::Token&, double&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					EventTmkCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const EventTimeMark&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				EventTmkCap(const EventTmkCap&);
				EventTmkCap &operator=(const EventTmkCap&);
			};

			//-----------------------------------------------------------------------
		}}
	}
}
#endif //_CORE_TESTERBUS_CAP_EVENT_H_
