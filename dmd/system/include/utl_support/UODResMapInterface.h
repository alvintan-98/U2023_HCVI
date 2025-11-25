#pragma once
#ifndef _UODResMapInterface_INCLUDE_
#define _UODResMapInterface_INCLUDE_

#include "dev/UTLSystem.h"

/** This is class to load diamond resource. It fills up the resMap and load it to hardware.
*/
class UODResMapInterface
{
public:
    /** top interface to load the diamond resource. It will call diamond service layer code.
    /par this function also create the map between Pgid to SignalID.
    /param [in] pinML - the PinML for the pin map. It includes all channel in this adapter board.
    /param [in] adapterBoard - The adapter board object. In has all information for the adapter board.
    /return void
    */
    static UODResMapInterface *Instance();

    void LoadDiamondResource(const utl_IPinML &pinML/*, const Adapterboard &adapterBoard*/);
    void LoadDiamondPinGroup(const utl_IPinML &pinML, bool filtered = false);

	// return nilSignalID pgid and associated hwtype it was created with
	int getNilSignalIDPgid(int &hwType);
        // return ResID for given slot
        int getResID(int slot);  
        
	// save the current signal info for the pinML.
	void saveSigInfo(const utl_IPinML &pinML, int filteredPgid, bool restoreAll = true);
	void restoreSigInfo(const utl_IPinML &pinML); // restore last saving sig info.
	void restoreSigInfo();                        // restore all sig info.

	void printResMap(std::ostream&);

	void clear(); // Clear out PinMap related tables.
	
private:
	UODResMapInterface(); // singleton: constructor/destructor is private
	~UODResMapInterface(); // Heap allocated object is never destroyed.
	UODResMapInterface(UODResMapInterface const &); // disallow copy constructor
	UODResMapInterface &operator=(UODResMapInterface const &); // disallow assignment operator
};
#endif

