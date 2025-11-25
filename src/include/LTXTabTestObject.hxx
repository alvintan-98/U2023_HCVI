
#ifndef LTX_TAB_TEST_OBJ_HXX
#define LTX_TAB_TEST_OBJ_HXX

#include <stdio.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/time.h>

#include <Xm/Xm.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>
#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>
#include "expat.h"
  
#include <SwTestObject.hxx>
#include <evm_tab_manager.hxx>

class LTXTabTestObject : public TabTestObject
{
protected:
    evm_tab_manager * _tabby;

    // tab manager recognizes these things
    
    // get selected tab number
    virtual GART_ERR_CODE getSelectedTab(TestData * , char ** );

    // get the number of tabs
    virtual GART_ERR_CODE numTabs(TestData * , char ** );

    // given tab number, get tab string
    virtual GART_ERR_CODE getTabText(TestData * , char ** );

    // given tab number, get tab location
    virtual GART_ERR_CODE getTabCoords(TestData * , char ** );

    // given tab string, get tab number
    virtual GART_ERR_CODE getTabNumber(TestData * , char ** );

    // get location of close box
    virtual GART_ERR_CODE getCloseCoords(TestData * , char ** );

    // given tab number, is tab sensitive
    virtual GART_ERR_CODE isSensitive(TestData * , char ** );

    virtual Widget getWidget() { return _tabby?_tabby->get_manager(): NULL; }

public:
    LTXTabTestObject(  SwTestObject * swTest, evm_tab_manager * tm);
    ~LTXTabTestObject() {};
    virtual Boolean ItsMe( Widget widget ) { return _tabby?_tabby->get_manager() == widget: False;}
    virtual GART_ERR_CODE DoTab( TestData *, char ** );
};


#endif
