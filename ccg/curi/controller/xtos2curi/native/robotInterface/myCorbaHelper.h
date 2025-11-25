#ifndef _MY_CORBA_HELPER_INCLUDED_

#include "stdafx.h"
#include "sharedMem.h"
#include <fstream>

template <class impl_class> class myCorbaHelper {
	CORBA::ORB_var orb;
	CORBA::Object_var poaObj;
	PortableServer::POA_var poa;
	PortableServer::ObjectId_var m_class_ID;

	std::ofstream f_dbgStream;
	
	PortableServer::POAManager_var pmgr;
	impl_class *m_class;
	std::string m_sior;
	std::string m_classRef;
	bool useNS;
	
	
	
public:
	inline void stop(void) {
#ifdef _DEBUG
		if (f_dbgStream.is_open())  f_dbgStream << "Stopping CORBA listener" << std::endl;
#endif
		if (useNS) pmgr->deactivate();
		else poa->deactivate();
	}

	//	myCorbaHelper() { ic = myCorbaHelper<impl_class>; orb = NULL; m_sior = NULL; }
	myCorbaHelper(const char *classRefName) {

#ifdef _DEBUG
		try { f_dbgStream.open("c:\\curiOrbDebug.log", std::ios::out | std::ios::ate); }
	    catch (...) {}
#endif
		orb = NULL; 
		m_sior = ""; 
		m_class = NULL; 
		m_classRef = classRefName;
		useNS = false; }
	
	~myCorbaHelper()
	{

#ifdef _DEBUG
		if (f_dbgStream.is_open()) {
		    f_dbgStream << "Destroying CORBA listener" << std::endl;
		    f_dbgStream.close();
		}
#endif

		if (orb != NULL) orb->destroy();
		// if (m_sior) delete m_sior;
		//		if (m_class != NULL) delete m_class;
	}
	
	
	
	bool startIt(int argc, char **argv, bool useNameService, const char *serverName)
	{
		useNS = useNameService;
		try {
			//		orb = CORBA::ORB_init(argc, argv, serverName);
			orb = CORBA::ORB_init(argc, argv);
			poaObj = orb->resolve_initial_references("RootPOA");
			poa = PortableServer::POA::_narrow(poaObj);
		    
#ifdef _DEBUG
    		if (f_dbgStream.is_open()) f_dbgStream << "Starting CORBA listener" << std::endl;
#endif
			
			if (!useNameService) {
				pmgr = poa->the_POAManager();
				m_class = new impl_class(f_dbgStream);
				// m_class = new impl_class();
				poaObj = m_class->_this();
				
				m_sior = orb->object_to_string(poaObj);
				
#ifdef _DEBUG
		    	if (f_dbgStream.is_open()) f_dbgStream << "Starting CORBA IOR and removing reference" << std::endl;
#endif
	    		setIOR(m_sior.c_str());
				m_class->_remove_ref();
				// cerr << m_sior << endl;
				pmgr->activate();
				
			}
			else {
				m_class = new impl_class(f_dbgStream);
				// m_class = new impl_class();
				
				
				m_class_ID = poa->activate_object(m_class);
				poaObj = m_class->_this();
				m_sior = orb->object_to_string(poaObj);
				
				setIOR(m_sior.c_str());

				if (!bindObjectToName(orb, poaObj, "com-credence-apps-isg-interfaceControl", m_classRef.c_str())) return false;
				
				m_class->_remove_ref();
				
				pmgr = poa->the_POAManager();
				pmgr->activate();

				
				// cout << m_sior << endl;
				


			}
#ifdef _DEBUG
			if (f_dbgStream.is_open()) f_dbgStream << "Run the orb" << std::endl;
#endif
			orb->run();
#ifdef _DEBUG
			if (f_dbgStream.is_open()) f_dbgStream << "Destroy the orb" << std::endl;
#endif
			orb->destroy();
			
		}
		catch (CORBA::SystemException& ex) {
			
#ifdef _DEBUG
			if (f_dbgStream.is_open()) f_dbgStream << "SystemException" << std::endl;
#endif
			int i = int ( &ex);
			return false;
		}
		catch (CORBA::Exception&) {
#ifdef _DEBUG
			if (f_dbgStream.is_open()) f_dbgStream << "Exception" << std::endl;
#endif
			return false;
		}
		catch (omniORB::fatalException&) {
#ifdef _DEBUG
			if (f_dbgStream.is_open()) f_dbgStream << "fatalException" << std::endl;
#endif
			return false;
		}
		catch (...) {
#ifdef _DEBUG
			if (f_dbgStream.is_open()) f_dbgStream << "Unknown Exception" << std::endl;
#endif
			return false;
		}
		
		return true;
	}
	
private:
	char *getIOR() { if (m_sior == NULL) return ""; return m_sior; }
	bool bindObjectToName(CORBA::ORB_ptr orb, CORBA::Object_ptr objref, const char* context_id, const char * class_id)
	{
		CosNaming::NamingContext_var rootContext;
		try {
			CORBA::Object_var obj;
			obj = orb->resolve_initial_references("NameService");
			
			rootContext = CosNaming::NamingContext::_narrow(obj);
			
			if (CORBA::is_nil(rootContext)) {
				return false;
			}
		}
		catch (CORBA::ORB::InvalidName&) {
			return false;
		}
		
		try {
			CosNaming::Name contextName;
			contextName.length(1);
			
			contextName[0].id = context_id;
			contextName[0].kind = (const char *) "Context";
			CosNaming::NamingContext_var theContext;
			
			try {
				theContext = rootContext->bind_new_context(contextName);
			}
			catch (CosNaming::NamingContext::AlreadyBound&) {
				CORBA::Object_var obj;
				obj = rootContext->resolve(contextName);
				theContext = CosNaming::NamingContext::_narrow(obj);
				if (CORBA::is_nil(theContext)) {
					return false;
				}
			}
			
			CosNaming::Name objectName;
			objectName.length(1);
			objectName[0].id = (const char *) class_id;
			objectName[0].kind = (const char *) "Object";
			
			try {
				theContext->bind(objectName, objref);
			}
			catch (CosNaming::NamingContext::AlreadyBound&) {
				theContext->rebind(objectName, objref);
			}
		}
		
		catch (CORBA::COMM_FAILURE&) {
			return false;
		}
		catch (CORBA::SystemException&) {
			return 0;
		}
		return true;
	}
	
};








#define _MY_CORBA_HELPER_INCLUDED_
#endif // _MY_CORBA_HELPER_INCLUDED_
