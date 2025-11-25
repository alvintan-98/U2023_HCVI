/*
cmiService -t /u/vsargsya/synchro_sim/vsargsya_DMDx_sim/unison_pwrup/user_config -noload -server& 
==========================================================================================

regTalk

-------------------------------------------------------------
cap = TesterBus.CAP.CapArea("")
lbrsrc = cap.newArea("TesterBus.Resource")
lbrsrc.setS("Name","LoadBoardHandler")
lbrsrc.getI("NumItems")

lbitr = lbrsrc.getArea("SlotRsrcIter")
while not lbitr.getB("AtEnd"):
	lbitr.getB("CAP.AdapterBoard.ReDetect")
	lbitr.getB("CAP.AdapterBoard.IsPresent")
	lbitr.getArea("CAP.AdapterBoard.Instrument").getS("FullName")
	sdu = lbitr.getArea("CAP.AdapterBoard.Provider")
	sdu.getI("SlotId")
	lbitr.getB("IncNext")
-------------------------------------------------------------

cap = TesterBus.CAP.CapArea("")
lbrsrc = cap.newArea("TesterBus.Resource")
lbrsrc.setS("Name","LoadBoardHandler")
adp = TesterBus.CAP.CapArea("AdapterBoard")
adp.setS("HWContext.Resource","LoadBoardHandler[0]")
adp.setSarray("SimulationId",0,"PartName=YourLbrdName")
adp.getB("redetect")
*/

#include "CapArea.h"

using namespace LTXC;
using namespace Cosmos;
using namespace std;

void testerInventory()
{
	cout<< endl << "=== Tester Inventory ==="<< endl;

	try {
		Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
		Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
		string ResourceName="AllSystemResources";
		Resource->setS( "Name" , ResourceName);
		int numItems;
		Resource->getI("NumItems",numItems);
		cout << endl << Resource->getAreaName()<< ":" << ResourceName << ":"<< numItems <<endl;

		Cosmos::ArrayOfString listSlots;
		Resource->getSarray("ListSlots", listSlots, 0, 0);
		for (int i = 0; i < listSlots.size();i++) {
			Resource->setS( "Name" , listSlots[i]);

			int slot;
			Resource->getI("SlotId", slot);

			Cosmos::CapArea::Pointer Instrument(Resource->getArea("Instrument"));
			string strFullName;
			Instrument->getS( "FullName" , strFullName);

			Cosmos::CapArea::Pointer InstrId(Instrument->getArea("InstrId"));
			string strName;
			Instrument->getS( "Name" , strName);
			string partNum;
			InstrId->getS( "PartNum" , partNum);
			string serialNum;
			InstrId->getS( "SerialNum" , serialNum);

			cout <<"SlotId = "<< slot;
			cout << ", FullName = "<< strFullName ;
			cout << ", Name = "<< strName ;
			cout << ", PartNum = "<< partNum;
			cout << ", SerialNum = "<< serialNum << endl;
		}
	} catch (Cosmos::RuntimeError& err) {
		cout << "TesterBus Error:" << err.getErrorData().getDetail().c_str() << endl;
	}
}



void loadBoardHandlers()
{
	cout<< endl << "=== Loadboard Handlers ==="<< endl;

	try {
		Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
		Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
		string ResourceName="LoadBoardHandler";
		cout << "Resource->setS( \"Name\" , ResourceName); ..." << endl;
		Resource->setS( "Name" , ResourceName);
		cout << "Resource->setS( \"Name\" , ResourceName); done" << endl;
		int numItems;
		Resource->getI("NumItems",numItems);
		cout << endl << Resource->getAreaName()<< ":" << ResourceName << ":"<< numItems <<endl;

		Cosmos::CapArea::Pointer lbitr(Resource->getArea("SlotRsrcIter"));
		cout << "Resource->getArea(\"SlotRsrcIter\") done" << endl;
		bool valid;
		for(lbitr->getB("IsValid",valid); valid; lbitr->getB("IncNext",valid)) {
			int iterIndex;
			lbitr->getI("IterIndex", iterIndex);
			cout << "IterIndex=" << iterIndex << endl;
			bool dummyB, hasLbrd;
			cout << "lbitr->getB(\"CAP.AdapterBoard.ReDetect\", dummyB); ..." << endl;
			lbitr->getB("CAP.AdapterBoard.ReDetect", dummyB);
			cout << "CAP.AdapterBoard.ReDetect=" << dummyB << endl;
			lbitr->getB("CAP.AdapterBoard.IsPresent", hasLbrd);
			cout << "CAP.AdapterBoard.IsPresent=" << hasLbrd << endl;

			Cosmos::CapArea::Pointer sduInfo(lbitr->getArea("CAP.AdapterBoard.Provider"));    
			cout << "CAP.AdapterBoard.Provider done" << endl;
			int iHandlerSlot;
			sduInfo->getI("SlotId",iHandlerSlot);

			Cosmos::CapArea::Pointer lbrd(lbitr->getArea("CAP.AdapterBoard.Instrument"));
			cout << "CAP.AdapterBoard.Instrument done" << endl;

			int lbSlot;
			lbrd->getI("SlotId", lbSlot);
			string lbFullName;
			lbrd->getS("FullName",lbFullName);
			string lbName;
			lbrd->getS("Name",lbName);

			Cosmos::CapArea::Pointer lid( lbrd->getArea("InstrId"));
			string lbPartNum;
			lid->getS( "PartNum" , lbPartNum);
			string lbSerialNum;
			lid->getS( "SerialNum" , lbSerialNum);

			cout
			<< "IterIndex:"<< iterIndex
			<<", Handler:"<<iHandlerSlot
			<<", hasLbrd:"<<hasLbrd
			<<", LB: Slot:"<<lbSlot
			<<", FullName:"<<lbFullName
			<<", Name:"<<lbName
			<<", PartNum:"<<lbPartNum
			<<", SerialNum:"<<lbSerialNum
			<<endl;
		}
	} catch (Cosmos::RuntimeError& err) {
		cout << "TesterBus Error:" << err.getErrorData().getDetail().c_str() << endl;
	}
}

void loadBoards()
{
	cout<< endl << "=== Loadboards ==="<< endl;

	try {
		Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
		Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
		std::string ResourceName="LoadBoard";
		Resource->setS( "Name" , ResourceName);
		int numItems;
		Resource->getI("NumItems",numItems);
		cout << endl << Resource->getAreaName()<< ":" << ResourceName << ":"<< numItems <<endl;

		Cosmos::CapArea::Pointer lbitr(Resource->getArea("SlotRsrcIter"));
		bool valid;
		for(lbitr->getB("IsValid",valid); valid; lbitr->getB("IncNext",valid)) {
			int iterIndex;
			lbitr->getI("IterIndex", iterIndex);
			bool dummyB;
			lbitr->getB("CAP.AdapterBoard.ReDetect", dummyB);

			Cosmos::CapArea::Pointer sduInfo(lbitr->getArea("CAP.AdapterBoard.Provider"));    
			int iHandlerSlot;
			sduInfo->getI("SlotId",iHandlerSlot);

			Cosmos::CapArea::Pointer lbrd(lbitr->getArea("CAP.AdapterBoard.Instrument"));
			int lbSlot;
			lbrd->getI("SlotId", lbSlot);
			string lbFullName;
			lbrd->getS("FullName",lbFullName);
			string lbName;
			lbrd->getS("Name",lbName);

			Cosmos::CapArea::Pointer lid( lbrd->getArea("InstrId"));
			string lbPartNum;
			lid->getS( "PartNum" , lbPartNum);
			string lbSerialNum;
			lid->getS( "SerialNum" , lbSerialNum);

			cout
			<< "IterIndex:"<< iterIndex
			<<", LB: Slot:"<<lbSlot
			<<", FullName:"<<lbFullName
			<<", Name:"<<lbName
			<<", PartNum:"<<lbPartNum
			<<", SerialNum:"<<lbSerialNum
			<<", Handler:"<<iHandlerSlot
			<<endl;
		}
	} catch (Cosmos::RuntimeError& err) {
		cout << "TesterBus Error:" << err.getErrorData().getDetail().c_str() << endl;
	}
}


void changeLoadboard(int iLbHandler, const char* partName)
{
	cout<< endl << "*** Change Loadboard ***"<< endl;
	cout
	<< "Lb Handler num:"<< iLbHandler
	<<", Lb partName:"<< partName
	<<endl;

	try {
		Cosmos::CapArea::Pointer testerBus(Cosmos::CapArea::rootArea("TesterBus"));
		Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
		string ResourceName="LoadBoardHandler";
		Resource->setS( "Name" , ResourceName);

		Cosmos::CapArea::Pointer adp( testerBus->getArea("AdapterBoard"));

		char buf[32]={0};
		sprintf(buf, "LoadBoardHandler[%d]", iLbHandler);
		adp->setS("HWContext.Resource",buf);  

		Cosmos::ArrayOfString sarr(1);  
		sarr[0] = "PartName=";
		sarr[0] += partName;
		adp->setSarray("SimulationId",0,sarr);

		bool dummyB, hasLbrd;
		adp->getB("ReDetect", dummyB);
		adp->getB("IsPresent", hasLbrd);

    } catch (Cosmos::RuntimeError& err) {
		cout << "TesterBus Error:" << err.getErrorData().getDetail().c_str() << endl;
	}
}


int main()
{
	testerInventory();

	for(;;) {
		loadBoardHandlers();
		loadBoards();
		int iHandler=0;
		string strLb;
		cout <<endl;
		cout << "!!! Enter loadboard handler index:" <<endl;
		cin >> iHandler; 
		cout << "!!! Enter loadboard name (\"Remove\" to remove loadboard):" << endl;
		cin >> strLb;

		if(!strLb.compare("Remove"))
			strLb.clear();

		changeLoadboard(iHandler, strLb.c_str()); //MAINSTREET
	}

	return 0;
}



