///////////////////////////////////////////////////////////////////////////////
//
//	UTLWaveformManager - Manages lists of waveforms and sequences
//
//  Created by Gerard Walschlager - Feb 17, 2009
//
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <UTL_ModelInterface.h>
#include "UnisonDriver.h"
#include "dev/UTL_ModelSupport.h" // for UTLTestProgSupport
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

using namespace std;

//#define TRACE_WM	1

namespace UTL
{

  // Types used to define "pair" derived elements of the hash maps
typedef pair<const char*, UTL_WAVEFORM*>	WaveformHashPair;
typedef pair<const char*, UTL_SEQUENCE*>	SequenceHashPair;

typedef WaveformMap::iterator UTL_WAVEFORM_MAP_ITERATOR;
typedef SequenceMap::iterator UTL_SEQUENCE_MAP_ITERATOR;

// Pointers to instrument specific DSP instance of waveform manager
UTL_WAVEFORM_MANAGER*	UTL_WAVEFORM_MANAGER::DSPInstance = NULL;

// Pointers to instrument specific VI instance of waveform manager
UTL_WAVEFORM_MANAGER*	UTL_WAVEFORM_MANAGER::VIInstance = NULL;

// Pointers to instrument specific SERDES instance of waveform manager
UTL_WAVEFORM_MANAGER* UTL_WAVEFORM_MANAGER::SERDESInstance = NULL;

// Pointers to instrument specific RF instance of waveform manager
UTL_RF_WAVEFORM_MANAGER *UTL_RF_WAVEFORM_MANAGER::RFInstance = NULL;

UTL_SERDES_SEQUENCE::SyncWordDefs UTL_SERDES_SEQUENCE::SyncWordDefStatic(UTL_VOID, UTL_VOID);

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Constructs a waveform instance.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM::UTL_WAVEFORM(const char* name, const PinML& pins, UTL_WAVEFORM_TYPE type)
: Name(NULL), Pins(pins), Type(type), InternalPins(UTL_GetInternalPinML(Pins)), Status(UTL_WAVEFORM_STATUS_INVALID), SelectedPins(UTL_VOID)
{
	// Check for NULL waveform name pointer
	if (name == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null pointer to waveform name", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Check for empty waveform name
	int waveformNameLength = strlen(name);
	if (waveformNameLength == 0)
	{
		UTL_ReportError(UTL_ERR_INVALID_NAME, "Empty waveform name", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Check for empty pin list (this is important because the sparse array resize will cause memory errors if this isn't valid)
	if (InternalPins.GetNumPins() == 0)
	{
		UTL_ReportError(UTL_ERR_INVALID_PIN, "Empty pin list", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Save the waveform name and allocate prepared flags sparse array
	Name = new char[waveformNameLength+1];
	strcpy(Name, name);

	AllocatePreparedFlags();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Destructs a waveform instance
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM::~UTL_WAVEFORM()
{
	if (Name != NULL)
	{
		delete[] Name;
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Allocates the PreparedFlags sparse array of boolean values.  This array represents the "prepared" state for each of the pins.  The reason that it's
// implemented as a sparse array is that although an initial pin list is passed to the constructor, a subset of pins can be prepared and that subset
// is not required to be in the same order as the pins that were initially passed to the constructor.  Therefore, we must be able to find another way
// to uniquely identify each pin in this use case.  For this purpose, we use the PGID (Pin Group ID) that is a unique, per DUT pin value, that identifies
// every particular pin.  These values correspond to the ev_TesterResources enumeration in /vobs/ltx_mtp/evx_include/tester_resources.h file.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM::AllocatePreparedFlags()
{
	int 				maxPGID = -1;
	int 				minPGID = INT_MAX;
	utl_IPinMLIter		pinIter;
	SiteIter			siteIter = ActiveSites.Begin();

	// Clear the vector used as the sparse array
	//PreparedFlags = false;

	// Clear the ValidPGIDs array
	//ValidPGIDs.clear();

	// Iterate through each of the pins using the utl_IPinMLIter with the first site - any would do as the prepared flags are NOT per pin/site, just
	// per pin.  Find the minimum and maximum PGID values for this list of pins.  These values will be used to dimension and access the sparse array.
	for (pinIter = InternalPins.Begin(*siteIter); !pinIter.End(); pinIter++)
	{
		const utl_PinSRec	pinRecord = (*pinIter);
		int					pgid = pinRecord.GetPgid();

		// Record the pin's PGID into the ValidPGIDs array
		//ValidPGIDs.push_back(pgid);

		// Test the PGID against the current max and adjust max if needed
		if (pgid > maxPGID)
		{
			maxPGID = pgid;
		}

		// Test the PGID against the current min and adjust min if needed
		if (pgid < minPGID)
		{
			minPGID = pgid;
		}
	}

	// Size the sparse array by using the largest PGID to dimension the upper bound.  However, we won't allocate the sparse array starting at
	// PGID = 0 because some PGIDs (like DIGHSB) start at values of 6000 or more.  Therefore, we'll allocate a sparse array the size of which is
	// the maxPGID - minPGID + 1 and then when accessing the sparse array, we'll take the PGID of the pin to lookup and subtract the minPGID.
	Status.Resize(maxPGID - minPGID + 1, UTL_WAVEFORM_STATUS_INVALID);
	SparseArrayOffset = minPGID;

  // Iterate through each of the pins using the utl_IPinMLIter with the first site - any would do as the prepared flags are NOT per pin/site, just
  // per pin.  Find the minimum and maximum PGID values for this list of pins.  These values will be used to dimension and access the sparse array.
  for (pinIter = InternalPins.Begin(*siteIter); !pinIter.End(); pinIter++)
  {
    const utl_PinSRec	pinRecord = (*pinIter);
    Status[pinRecord.GetSite()][pinRecord.GetPgid() - minPGID] = UTL_WAVEFORM_STATUS_DEFINED;
  }

}  // AllocatePreparedFlags

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Sets waveform status
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM::SetStatus(int pgid, SITE site, UTL_WAVEFORM_STATUS status)
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
	int	index = pgid - SparseArrayOffset;
	int	arrSz	= Status.GetSize();
	if ( (index >= 0 ) && ( index < arrSz ) )
	{
		Status[ site ][ index ] = status;
	}
}  // SetStatus

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns waveform status
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM_STATUS UTL_WAVEFORM::GetStatus(int pgid, SITE site) const
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
	int	index = pgid - SparseArrayOffset;
	int	arrSz	= Status.GetSize();
	if ( (index >= 0 ) && ( index < arrSz ) )
	{
		return Status[ site ][ index ];
	}
	return UTL_WAVEFORM_STATUS_INVALID;
}  // GetStatus


//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if passed PGID represents one of the pins originally passed into constructor
//----------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_WAVEFORM::IsPinValid(int pgid) const
{
	//for (int i = 0; i < ValidPGIDs.size(); i++)
	//{
		//if (ValidPGIDs[i] == pgid)
		//{
			//return true;
		//}
	//}

	return false;
}  // IsPinValid

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Constructs a waveform manager instance
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM_MANAGER::UTL_WAVEFORM_MANAGER()
:	AllWaveforms(4096), AllSequences(4096), isPrepared(false)
{
    SelectedWaveforms.reserve(4096);
    SelectedSequences.reserve(4096);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Deletes all waveforms and sequences
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM_MANAGER::~UTL_WAVEFORM_MANAGER()
{
	Reset();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Adds a sequence object to the "AllSequences" hash map.  If a sequence with this name exists, then it's deleted first before adding
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Add(UTL_SEQUENCE* sequence)
{
	// Check for null sequence parameter
	if (sequence == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null sequence pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// If a sequence with this name does not already exist, then delete the old sequence before adding.
	UTL_SEQUENCE*	existingSequence = 	FindSequence(sequence->GetName());
	if (existingSequence)
	{
		Delete(existingSequence);
	}

	// add new sequence
		AllSequences.insert(SequenceHashPair(sequence->GetName(), sequence));
	}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Adds a waveform object to the "AllWaveforms" hash map.  If an existing waveform with this name exists, then it's deleted first.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Add(UTL_WAVEFORM* waveform)
{
	// Check for null waveform parameter
	if (waveform == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null waveform pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// If a waveform with this name already exists, then delete it first.
	UTL_WAVEFORM*	existingWaveform = 	FindWaveform(waveform->GetName());
	if (existingWaveform)
	{
		Delete(existingWaveform);
	}

	// Add the new waveform.
	AllWaveforms.insert(WaveformHashPair(waveform->GetName(), waveform));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if the "AllSequences" hash map contains the passed sequence.
//----------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_WAVEFORM_MANAGER::Contains(UTL_SEQUENCE* sequence) const
{
    return ((sequence != NULL) && (FindSequence(sequence->GetName()) != NULL));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if the "AllWaveforms" list contains the passed waveform.
//----------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_WAVEFORM_MANAGER::Contains(UTL_WAVEFORM* waveform) const
{
    return ((waveform != NULL) && (FindWaveform(waveform->GetName()) != NULL));
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Removes a sequence object from the "AllSequences" hash map and the "SelectedSequences" hash map if it exists there as well and additionally
// deletes the memory allocated for the sequence rendering it unusable.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Delete(UTL_SEQUENCE* sequence)
{
	Remove(sequence);
	delete sequence;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Deletes a waveform object from the "AllWaveforms" hash map and the "SelectedWaveforms" hash map if it exists there as well.  If the waveform is a
// "wavelet", then an error is reported to indicate that the sequence containing this wavelet must be deleted first. This method additionally
// deletes the memory allocated for the waveform rendering it unusable.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Delete(UTL_WAVEFORM* waveform)
{
	Remove(waveform);
	delete waveform;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Clears all entries in all sequence hash maps and deletes the sequence objects
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::DeleteAllSequences()
{
	UTL_SEQUENCE_MAP_ITERATOR sequenceIter;

	while ((sequenceIter = AllSequences.begin()) != AllSequences.end())
    {
		UTL_SEQUENCE*	sequence = sequenceIter->second;
        Delete (sequence);
    }

    SelectedSequences.clear();
    AllSequences.clear();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Clears all entries in all waveform and sequences hash maps and deletes all waveform and sequence objects
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::DeleteAllWaveforms()
{
	DeleteAllSequences();
	UTL_WAVEFORM_MAP_ITERATOR waveformIter;

  while ((waveformIter = AllWaveforms.begin()) != AllWaveforms.end())
    {
		UTL_WAVEFORM*	waveform = waveformIter->second;
		Delete(waveform);
    }

    SelectedWaveforms.clear();
    AllWaveforms.clear();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Finds a sequence object with passed name from the "AllSequences" hash map and returns pointer if it exists or null if it does not.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SEQUENCE* UTL_WAVEFORM_MANAGER::FindSequence(const char* sequenceName) const
{
 	UTL_CONST_SEQUENCE_MAP_ITERATOR iter = AllSequences.find(sequenceName);
	UTL_SEQUENCE* ret = (iter != AllSequences.end()) ? iter->second : NULL;
	return ret;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Finds a waveform object with passed name from the "AllWaveforms" hash map and returns pointer if it exists or null if it does not.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM* UTL_WAVEFORM_MANAGER::FindWaveform(const char* waveformName) const
{
	UTL_CONST_WAVEFORM_MAP_ITERATOR iter = AllWaveforms.find(waveformName);
	UTL_WAVEFORM* ret = (iter != AllWaveforms.end()) ? iter->second : NULL;
	return ret;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns a pointer to the DSP waveform manager instance.  Allocates on first invokation, returns pointer to existing instance after that.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM_MANAGER* UTL_WAVEFORM_MANAGER::GetDSPInstance()
{
	if (DSPInstance == NULL)
	{
		DSPInstance = new UTL_WAVEFORM_MANAGER();
	}

	return DSPInstance;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns a pointer to the VI waveform manager instance.  Allocates on first invokation, returns pointer to existing instance after that.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM_MANAGER* UTL_WAVEFORM_MANAGER::GetVIInstance()
{
	if (VIInstance == NULL)
	{
		VIInstance = new UTL_WAVEFORM_MANAGER();
	}

	return VIInstance;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns instance to use by SERDES instrument
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM_MANAGER* UTL_WAVEFORM_MANAGER::GetSERDESInstance ()
{
    if (UTL_WAVEFORM_MANAGER::SERDESInstance == NULL) {
        UTL_WAVEFORM_MANAGER::SERDESInstance = new UTL_WAVEFORM_MANAGER ();
    } // if (UTL_WAVEFORM_MANAGER::SERDESInstance == NULL)
    return (UTL_WAVEFORM_MANAGER::SERDESInstance);
} // UTL_WAVEFORM_MANAGER::GetSERDESInstance ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the first sequence in the hash map of selected sequences (or NULL if there are no selected sequences)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SEQUENCE* UTL_WAVEFORM_MANAGER::GetFirstSelectedSequence(UTL_CONST_SEQUENCE_ITERATOR& iterator) const
{
	iterator = SelectedSequences.begin();
	return GetNextSelectedSequence(iterator);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the first waveform in the hash map of selected waveforms (or NULL if there are no selected waveforms)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM* UTL_WAVEFORM_MANAGER::GetFirstSelectedWaveform(UTL_CONST_WAVEFORM_ITERATOR& iterator) const
{
	iterator = SelectedWaveforms.begin();
	return GetNextSelectedWaveform(iterator);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the first sequence in the hash map of sequences (or NULL if there are no sequences defined)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SEQUENCE* UTL_WAVEFORM_MANAGER::GetFirstSequence(UTL_CONST_SEQUENCE_MAP_ITERATOR& iterator) const
{
	iterator = AllSequences.begin();
	return GetNextSequence(iterator);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the first waveform in the hash map of waveforms (or NULL if there are no waveforms defined)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM* UTL_WAVEFORM_MANAGER::GetFirstWaveform(UTL_CONST_WAVEFORM_MAP_ITERATOR& iterator) const
{
	iterator = AllWaveforms.begin();
	return GetNextWaveform(iterator);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the sequence at passed iterator in the hash map of selected sequences (or NULL if there are no more selected sequences)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SEQUENCE* UTL_WAVEFORM_MANAGER::GetNextSelectedSequence(UTL_CONST_SEQUENCE_ITERATOR& iterator) const
{
	if (iterator != SelectedSequences.end())
	{
		UTL_SEQUENCE*	sequence = *iterator;
		iterator++;
		return sequence;
	}

	return NULL;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the waveform at passed iterator in the hash map of selected waveforms (or NULL if there are no more selected waveforms)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM* UTL_WAVEFORM_MANAGER::GetNextSelectedWaveform(UTL_CONST_WAVEFORM_ITERATOR& iterator) const
{
	if (iterator != SelectedWaveforms.end())
	{
		UTL_WAVEFORM*	waveform = *iterator;
		iterator++;
		return waveform;
	}

	return NULL;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the sequence at passed iterator in the hash map of sequences (or NULL if there are no more sequences)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SEQUENCE* UTL_WAVEFORM_MANAGER::GetNextSequence(UTL_CONST_SEQUENCE_MAP_ITERATOR& iterator) const
{
	if (iterator != AllSequences.end())
	{
		UTL_SEQUENCE*	sequence = iterator->second;
		iterator++;
		return sequence;
	}

	return NULL;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the waveform at passed iterator in the hash map of waveforms (or NULL if there are no more waveforms)
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM* UTL_WAVEFORM_MANAGER::GetNextWaveform(UTL_CONST_WAVEFORM_MAP_ITERATOR& iterator) const
{
	if (iterator != AllWaveforms.end())
	{
		UTL_WAVEFORM*	waveform = iterator->second;
		iterator++;
		return waveform;
	}

	return NULL;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if the "SelectedSequences" hash map contains the passed sequence.
//----------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_WAVEFORM_MANAGER::IsSelected(const UTL_SEQUENCE* sequence) const
{
 	return (find(SelectedSequences.begin(), SelectedSequences.end(), sequence) != SelectedSequences.end());
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if the "SelectedWaveforms" list contains the passed waveform.
//----------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_WAVEFORM_MANAGER::IsSelected(const UTL_WAVEFORM* waveform) const
{
 	return (find(SelectedWaveforms.begin(), SelectedWaveforms.end(), waveform) != SelectedWaveforms.end());
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if the waveform is being used as a "wavelet" in a sequence
//----------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_WAVEFORM_MANAGER::IsWavelet(UTL_WAVEFORM* waveform) const
{
	// Ensure that waveform pointer isn't NULL.
	if (waveform == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null waveform pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	}

	// Iterate through sequences looking for this waveform acting as a wavelet
 	UTL_CONST_SEQUENCE_MAP_ITERATOR iter;

    for (iter = AllSequences.begin(); iter != AllSequences.end(); iter++)
   	{
		UTL_SEQUENCE*	sequence = iter->second;
		if (sequence->Find(waveform))
		{
			return true;
		}
    }

    return false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Removes a sequence object from the "AllSequences" hash map and the "SelectedSequences" hash map if it exists there as well.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Remove(UTL_SEQUENCE* sequence)
{
	// Check for null sequence parameter
	if (sequence == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null sequence pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Is this a valid, existing sequence?
	if (Contains(sequence))
	{
		// Erase this element from the "AllSequences" hash map
		if (AllSequences.erase(sequence->GetName()) != 1)
		{
			UTL_ReportError(UTL_ERR_INTERNAL, "Removal of sequence from \"AllSequences\" failed.",
							UTL_VOID, NO_SITES, StringS(sequence->GetName()), __FILE__, __LINE__);
		}

		// Erase this element from the "SelectedSequences" hash map if it exists there too
		if (IsSelected(sequence))
		{
			SelectedSequences.erase(find(SelectedSequences.begin(), SelectedSequences.end(), sequence));
		}
	}
	else
	{
		// If we get here, we didn't find the sequence so report an error
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence with this name was not found in the waveform manager.",
			UTL_VOID, NO_SITES, StringS(sequence->GetName()), __FILE__, __LINE__);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Removes a waveform object from the "AllWaveforms" hash map and the "SelectedWaveforms" hash map if it exists there as well.  If the waveform is a
// "wavelet", then an error is reported to indicate that the sequence containing this wavelet must be removed first.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Remove(UTL_WAVEFORM* waveform)
{
	// Check for null waveform parameter
	if (waveform == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null waveform pointer", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Is this a valid, existing waveform?
	if (Contains(waveform))
	{
		// Is this waveform participating as a "wavelet" in a sequence?
		if (!IsWavelet(waveform))
		{
			// Erase this element from the "AllWaveforms" hash map
			if (AllWaveforms.erase(waveform->GetName()) != 1)
			{
				UTL_ReportError(UTL_ERR_INTERNAL, "Removal of waveform from \"AllWaveforms\" failed.",
								UTL_VOID, NO_SITES, StringS(waveform->GetName()), __FILE__, __LINE__);
			}

			// Erase this element from the "SelectedWaveforms" hash map if it exists there too
			if (IsSelected(waveform))
			{
				SelectedWaveforms.erase(find(SelectedWaveforms.begin(), SelectedWaveforms.end(), waveform));
			}

			// Erase from the PinsToPrepare list any selected pins of the waveform that were previously prepared
			// NOTE: The funky nested loops are due to the fact that we can only erase from PinML by index and
			// if we do that while iterating through the PinML, then our PinMLIter will be thrown off.  Therefore,
			// we do the nested looping to restart the inner loop when a pin was deleted from PinsToPrepare.  The
			// nested loops finally exit when no more selected pins from waveform are in the PinsToPrepare list.
			const PinML&	pins = waveform->GetSelectedPins();
			PinMLIter 		pinIter;
			bool			done = false;
			while (!done)
			{
				for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
				{
					int	pinIndex = PinsToPrepare.Find(*pinIter);
					if (pinIndex != -1)
					{
						ErasePinsToPrepare(pinIndex);
						break;
					}
				}

				done = pinIter.End();
			}
		}
		else
		{
			UTL_ReportError(UTL_ERR_INVALID_OBJECT, "This waveform is a \"wavelet\".  Therefore, the sequence that it resides in must be removed first.",
								UTL_VOID, NO_SITES, StringS(waveform->GetName()), __FILE__, __LINE__);
		}
	}
	else
	{
		// If we get here, we didn't find the waveform so report an error
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform with this name was not found in the waveform manager.",
			UTL_VOID, NO_SITES, StringS(waveform->GetName()), __FILE__, __LINE__);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Deletes all waveform and sequence objects from the waveform manager restoring it's state to it's intitial startup condition
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Reset()
{
	DeleteAllWaveforms();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Selects a sequence if it has already been added to the waveform manager and it hasn't already been selected.  If it was previously selected, then
// this request is silently ignored.  If the sequence was not previously added to the waveform manager, then an error is reported.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Select(UTL_SEQUENCE* sequence, const PinML& Pins)
{
    // Ensure that sequence pointer isn't NULL.
    if (sequence == NULL)
    {
        UTL_ReportError(UTL_ERR_INTERNAL, "Null sequence pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    // This sequence must have already been added to the waveform manager in order for it to be selected
    if (Contains(sequence))
    {
        // Ensure that this sequence has not already been selected, if so, then just ignore this action
        if (!IsSelected(sequence))
        {
            // add sequence to selected list
            SelectedSequences.push_back(sequence);
        }


        // Check to ensure that all pins passed in for selection are present in the set of pins the sequence was created for
        for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); ++pinIter)
        {
            const PinM	pin = (*pinIter);
            #ifdef TRACE_WM
                printf("TRACE[TRACE_WM]=> Selecting sequence '%s' for pin %s...\n", sequence->GetName(), (const char*)pin.GetName());
            #endif

            if (sequence->Pins.Find(pin) == -1)
            {
                char message[2048];
                char message2[256];

                sprintf(message, "Selected pin '%s' is not in the set of pins { ", (const char*)pin.GetName());
                for (PinMLIter pinIter = sequence->GetPins().Begin(); !pinIter.End(); ++pinIter)
                {
                    const PinM	pin = (*pinIter);
                    strcat(message, (const char*)pin.GetName());
                    strcat(message, " ");
                }
                sprintf(message2, "} for which sequence '%s' was originally defined.", sequence->GetName());
                strcat(message, message2);
                UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, message, Pins, NO_SITES, StringS(sequence->GetName()), __FILE__, __LINE__);
            }
        }

        // add pins to the selected sequence
        sequence->SetSelectedPins(Pins);

        // select all waveforms in sequence
        for (int wavelet = 0 ; wavelet < sequence->GetWaveletCount() ; wavelet++) {
            UTL_WAVELET* WaveletPtr = sequence->GetWavelet(wavelet);
            if( WaveletPtr )
                Select(WaveletPtr->GetWaveform(), Pins);
	}

		// add pins to list of pins to be prepared
		AddPinsToPrepare(Pins);

				// clear prepared flag
				SetPrepared(false);
    }
    else
    {
        UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence must be added to waveform manager before it can be selected.",
                        UTL_VOID, NO_SITES, StringS(sequence->GetName()), __FILE__, __LINE__);
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Selects a waveform if it has already been added to the waveform manager and it hasn't already been selected.  If it was previously selected, then
// this request is silently ignored.  If the waveform was not previously added to the waveform manager, then an error is reported.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::Select(UTL_WAVEFORM* waveform, const PinML& Pins)
{
	// Ensure that waveform pointer isn't NULL.
	if (waveform == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null waveform pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// This waveform must have already been added to the waveform manager in order for it to be selected
    if (Contains(waveform))
    {
		// Ensure that this waveform has not already been selected, if so, then just ignore this action
		if (!IsSelected(waveform))
		{
	        SelectedWaveforms.push_back(waveform);
    	}

   		#ifdef TRACE_WM
 			printf("TRACE[TRACE_WM]=> Waveform being selected was defined for pins { ");
			for (PinMLIter pinIter = waveform->GetPins().Begin(); !pinIter.End(); ++pinIter)
			{
				const PinM	pin = (*pinIter);
				printf("%s ", (const char*)pin.GetName());
			}
			printf("}\n");
   		#endif

		// Check to ensure that all pins passed in for selection are present in the set of pins the waveform was created for
		for (PinMLIter pinIter = Pins.Begin(); !pinIter.End(); ++pinIter)
		{
			const PinM	pin = (*pinIter);
   			#ifdef TRACE_WM
        		printf("TRACE[TRACE_WM]=> Selecting waveform %s for pin %s...\n", waveform->GetName(), (const char*)pin.GetName());
			#endif

			if (waveform->Pins.Find(pin) == -1)
			{
				char message[2048];
				char message2[256];

				sprintf(message, "Selected pin '%s' is not in the set of pins { ", (const char*)pin.GetName());
				for (PinMLIter pinIter = waveform->GetPins().Begin(); !pinIter.End(); ++pinIter)
				{
					const PinM	pin = (*pinIter);
					strcat(message, (const char*)pin.GetName());
					strcat(message, " ");
				}
				sprintf(message2, "} for which waveform '%s' was originally defined.", waveform->GetName());
				strcat(message, message2);
				UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, message, Pins, NO_SITES, StringS(waveform->GetName()), __FILE__, __LINE__);
			}
    	}

		// add pins to the selected waveform
        waveform->SetSelectedPins(Pins);

        // add pins to list of pins to be prepared
        AddPinsToPrepare(Pins);

				// clear prepared flag
				SetPrepared(false);
    }
	else
	{
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform must be added to waveform manager before it can be selected.",
							UTL_VOID, NO_SITES, StringS(waveform->GetName()), __FILE__, __LINE__);
	}
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Unselects all selected waveforms and selected sequences (but does not delete them)
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::UnselectAll()
{
	for (auto sequence : SelectedSequences)
		sequence->ClearSelectedPins();
	SelectedSequences.clear();

	for (auto waveform : SelectedWaveforms)
		waveform->ClearSelectedPins();
	SelectedWaveforms.clear();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Constructs a sequence.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::SetPrepared(bool status) 
{ 
	isPrepared = status; 
	if (status)
	{
		SelectedWaveforms.clear();
		SelectedSequences.clear();
		ClearPinsToPrepare();
	}
}
    
//----------------------------------------------------------------------------------------------------------------------------------------------------
// return names of all waveforms
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM_MANAGER::GetWaveformNames(StringS1D& Names)
{
    int preSize = AllWaveforms.size();
    int actualSize = 0;
    Names.Resize(preSize, SV_CONTENT_LOSE);

    UTL_WAVEFORM_MAP_ITERATOR waveformIter;
    for (waveformIter = AllWaveforms.begin(); waveformIter != AllWaveforms.end(); waveformIter++) {
        UTL_WAVEFORM*   waveform = waveformIter->second;
        if (waveform != NULL) {
            Names[actualSize] = waveform->GetName();
            actualSize++;
        }
    }
}
//----------------------------------------------------------------------------------------------------------------------------------------------------
// Constructs a sequence.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SEQUENCE::UTL_SEQUENCE(const char* name, const PinML& pins)
: Name(NULL), Pins(pins), InternalPins(UTL_GetInternalPinML(Pins)), Status(UTL_WAVEFORM_STATUS_INVALID)
{
	// Check for NULL sequence name pointer
	if (name == NULL)
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Null pointer to sequence name", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Check for empty sequence name
	int sequenceNameLength = strlen(name);
	if (sequenceNameLength == 0)
	{
		UTL_ReportError(UTL_ERR_INVALID_NAME, "Empty sequence name", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Check for empty pin list (this is important because the sparse array resize will cause memory errors if this isn't valid)
	if (InternalPins.GetNumPins() == 0)
	{
		UTL_ReportError(UTL_ERR_INVALID_PIN, "Empty pin list", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

	// Save the sequence name
	Name = new char[sequenceNameLength+1];
	strcpy(Name, name);
	AllocatePreparedFlags();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Destructs a sequence instance
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SEQUENCE::~UTL_SEQUENCE()
{

    vector<UTL_WAVELET*>::const_iterator   iter;
    for (iter = Wavelets.begin(); iter != Wavelets.end(); iter++)
    {
        delete (*iter);
    }

	if (Name != NULL)
	{
		delete[] Name;
	}
}




//----------------------------------------------------------------------------------------------------------------------------------------------------
// Allocates the PreparedFlags sparse array of boolean values.  This array represents the "prepared" state for each of the pins.  The reason that it's
// implemented as a sparse array is that although an initial pin list is passed to the constructor, a subset of pins can be prepared and that subset
// is not required to be in the same order as the pins that were initially passed to the constructor.  Therefore, we must be able to find another way
// to uniquely identify each pin in this use case.  For this purpose, we use the PGID (Pin Group ID) that is a unique, per DUT pin value, that identifies
// every particular pin.  These values correspond to the ev_TesterResources enumeration in /vobs/ltx_mtp/evx_include/tester_resources.h file.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SEQUENCE::AllocatePreparedFlags()
{
	int 				maxPGID = -1;
	int 				minPGID = INT_MAX;
	utl_IPinMLIter		pinIter;
	SiteIter			siteIter = ActiveSites.Begin();

	// Clear the vector used as the sparse array
	//PreparedFlags = false;

	// Clear the ValidPGIDs array
	//ValidPGIDs.clear();

	// Iterate through each of the pins using the utl_IPinMLIter with the first site (any would do as the prepared flags are NOT per pin/site, just
	// per pin.  Find the minimum and maximum PGID values for this list of pins.  These values will be used to dimension and access the sparse array.
	for (pinIter = InternalPins.Begin(*siteIter); !pinIter.End(); pinIter++)
	{
		const utl_PinSRec	pinRecord = (*pinIter);
		int					pgid = pinRecord.GetPgid();

		// Record the pin's PGID into the ValidPGIDs array
		//ValidPGIDs.push_back(pgid);

		// Test the PGID against the current max and adjust max if needed
		if (pgid > maxPGID)
		{
			maxPGID = pgid;
		}

		// Test the PGID against the current min and adjust min if needed
		if (pgid < minPGID)
		{
			minPGID = pgid;
		}
	}

	// Size the sparse array by using the largest PGID to dimension the upper bound.  However, we won't allocate the sparse array starting at
	// PGID = 0 because some PGIDs (like DIGHSB) start at values of 6000 or more.  Therefore, we'll allocate a sparse array the size of which is
	// the maxPGID - minPGID + 1 and then when accessing the sparse array, we'll take the PGID of the pin to lookup and subtract the minPGID.
	Status.Resize(maxPGID - minPGID + 1, UTL_WAVEFORM_STATUS_INVALID);
	SparseArrayOffset = minPGID;

  // Iterate through each of the pins using the utl_IPinMLIter with the first site (any would do as the prepared flags are NOT per pin/site, just
  // per pin.  Find the minimum and maximum PGID values for this list of pins.  These values will be used to dimension and access the sparse array.
  for (pinIter = InternalPins.Begin(*siteIter); !pinIter.End(); pinIter++)
  {
    const utl_PinSRec	pinRecord = (*pinIter);
    Status[pinRecord.GetSite()][pinRecord.GetPgid() - minPGID] = UTL_WAVEFORM_STATUS_DEFINED;
  }

}


//----------------------------------------------------------------------------------------------------------------------------------------------------
// Adds a wavelet object to the sequence's list of waveforms. Note that a wavelet is allowed to be in more than one place in a sequence!
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SEQUENCE::Add(UTL_WAVELET* wavelet)
{
    // Check for null wavelet
    if (wavelet == NULL)
    {
        UTL_ReportError(UTL_ERR_INTERNAL, "Null wavelet pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    // Add new wavelet to end of list
    Wavelets.push_back(wavelet);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns true if sequence contains passed UTL_WAVELET
//----------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_SEQUENCE::Contains(UTL_WAVELET* wavelet) const
{
    vector<UTL_WAVELET*>::const_iterator   iter;

    for (iter = Wavelets.begin(); iter != Wavelets.end(); iter++)
    {
        if ((*iter) == wavelet)
        {
            return true;
        }
    }

    return false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns pointer to first UTL_WAVELET if sequence contains wavelet based on passed waveform
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVELET* UTL_SEQUENCE::Find(UTL_WAVEFORM* waveform) const
{
    vector<UTL_WAVELET*>::const_iterator   iter;

    for (iter = Wavelets.begin(); iter != Wavelets.end(); iter++)
    {
        UTL_WAVELET*    wavelet = (*iter);
        if (wavelet->Waveform == waveform)
        {
            return wavelet;
        }
    }

    return NULL;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns pointer to first UTL_WAVELET if sequence contains wavelet based on passed waveform name
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVELET* UTL_SEQUENCE::Find(const char* waveformName) const
{
    vector<UTL_WAVELET*>::const_iterator   iter;

    for (iter = Wavelets.begin(); iter != Wavelets.end(); iter++)
    {
        UTL_WAVELET*    wavelet = (*iter);
        if (strcmp(wavelet->Waveform->GetName(), waveformName) == 0)
        {
            return wavelet;
        }
    }

    return NULL;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Gets a wavelet object from the sequence at a specific index.  If index is invalid, then report error.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVELET* UTL_SEQUENCE::GetWavelet(int index) const
{
   if (index >= 0 && index < Wavelets.size())
        return Wavelets[index];


    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid wavelet index specified.", UTL_VOID, NO_SITES,
                    "Invalid Index", IntS(index),
                    "First available Wavelet Index",  IntS(0),
                    "Last  available Wavelet Index",  IntS((Wavelets.size())-1),
                    __FILE__, __LINE__);

    return NULL;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns waveform status
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_WAVEFORM_STATUS UTL_SEQUENCE::GetStatus(int pgid, SITE site) const
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    return Status[site][pgid-SparseArrayOffset];
}




//-----------------------------------------------------------


void UTL_DSP_WAVEFORM::SetRange(const FloatM& range)
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    Range = range;
    SetPrepareRequired();
}

// Construction and destruction of a DSP specific sine waveform
UTL_DSP_SINE_WAVEFORM::UTL_DSP_SINE_WAVEFORM(
    const char* name,
    const PinML& pins,
    const FloatM& amplitude,
    const FloatM& offset,
    const FloatM& frequency,
    const FloatM& phase,
    const UnsignedM& points,
    const VIForceTypeS& forceType)
    : UTL_DSP_WAVEFORM(name, pins, UTL_WAVEFORM_TYPE_SINE, forceType)
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    SetPoints(points);
    Amplitude = amplitude;
    Offset = offset;
    Frequency = frequency;
    Phase = phase;
    const FloatM pointsM(points);
    SetSampleRate(frequency * pointsM);
    if (amplitude.GetDataConfig() == SV_SCALAR_S && offset.GetDataConfig() == SV_SCALAR_S) {
      double const amplitudeS(amplitude.GetScalarValue());
      double const offsetS(offset.GetScalarValue());
      SetRange(FloatM(fmax(fabs(amplitudeS + offsetS), fabs(amplitudeS - offsetS))));
    } else {
      SetRange(UTL_MATH::Max(UTL_MATH::Abs(amplitude + offset), UTL_MATH::Abs(amplitude - offset)));
    }

    bool isScalarData(
        amplitude.GetDataConfig() == SV_SCALAR_S &&
        offset.GetDataConfig()    == SV_SCALAR_S &&
        frequency.GetDataConfig() == SV_SCALAR_S &&
        phase.GetDataConfig()     == SV_SCALAR_S &&
        points.GetDataConfig()    == SV_SCALAR_S);
    SetIsSameDataForAllSites(isScalarData);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate a sine waveform data based on the amplitude, offset, phase, and points.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSP_SINE_WAVEFORM::CalculateData(
    double const & amplitude,
    double const & offset,
    double const & phase,
    unsigned int points,
    FloatS1D & dataS1D) const
{
    const double stepSize(2 * M_PI / points); // angle step size in radian
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for (int i = 0; i < points; ++i, ++dataS1DItr) {
        (*dataS1DItr) = amplitude * UTL_MATH::Sin((FloatS)(stepSize * i + phase)) + offset;
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Generate a sine waveform data based on the amplitude, offset, phase, and points.
//----------------------------------------------------------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP_SINE_WAVEFORM::GenerateData() const
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    const UnsignedM& Points(GetPoints());
    if (Amplitude.GetDataConfig() == SV_SCALAR_S &&
        Offset.GetDataConfig()    == SV_SCALAR_S &&
        Phase.GetDataConfig()     == SV_SCALAR_S &&
        Points.GetDataConfig()    == SV_SCALAR_S)
    {
        const double & amplitude(Amplitude.GetScalarValue());
        const double & offset(Offset.GetScalarValue());
        const double & phase(Phase.GetScalarValue());
        const unsigned int points(Points.GetScalarValue());
        FloatS1D dataS1D(points);
        CalculateData(amplitude, offset, phase, points, dataS1D);
        return dataS1D;
    }
    // loop through the sites to find largest # of points
    unsigned int maxPoints(0);
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        unsigned int const points(Points[*siteItr]);
        if (points > maxPoints)
            maxPoints = points;
    }
    FloatM1D dataM1D(maxPoints);
    // loop through the sites
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        const double & amplitude(Amplitude[site]);
        const double & offset(Offset[site]);
        const double & phase(Phase[site]);
        const unsigned int points(Points[site]);
        FloatS1D dataS1D(points);
        CalculateData(amplitude, offset, phase, points, dataS1D);
        dataM1D[site] = dataS1D;
    }
    return dataM1D;
}

// Construction and destruction of a DSP specific ramp waveform
UTL_DSP_RAMP_WAVEFORM::UTL_DSP_RAMP_WAVEFORM(
    const char* name,
    const PinML& pins,
    const FloatM& startLevel,
    const FloatM& stopLevel,
    const UnsignedM& points,
    const VIForceTypeS& forceType)
    : UTL_DSP_WAVEFORM(name, pins, UTL_WAVEFORM_TYPE_RAMP, forceType)
{
    SetPoints(points);
    StartLevel = startLevel;
    StopLevel = stopLevel;
    if (startLevel.GetDataConfig() == SV_SCALAR_S && stopLevel.GetDataConfig() == SV_SCALAR_S)
	{
      double const startLevelS(startLevel.GetScalarValue());
      double const stopLevelS(stopLevel.GetScalarValue());
      SetRange( FloatM( fmax( fabs( startLevelS ), fabs( stopLevelS ) ) ) );
    } else
	{
      SetRange( UTL_MATH::Max( UTL_MATH::Abs( startLevel ), UTL_MATH::Abs( stopLevel ) ) );
    }

    bool isScalarData(
        startLevel.GetDataConfig() == SV_SCALAR_S &&
        stopLevel.GetDataConfig()  == SV_SCALAR_S &&
        points.GetDataConfig()     == SV_SCALAR_S);
    SetIsSameDataForAllSites(isScalarData);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate a ramp waveform data based on the start level, stop level, and points.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSP_RAMP_WAVEFORM::CalculateData(
    double const & startLevel,
    double const & stopLevel,
    unsigned int points,
    FloatS1D & dataS1D) const
{
    const double stepSize((stopLevel - startLevel) / (points - 1)); // a step size
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for (int i = 0; i < points; ++i, ++dataS1DItr) {
        (*dataS1DItr) = startLevel + stepSize * i; // ramp up or down from start level
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Generate a ramp waveform data based on the start level, stop level, and points.
//----------------------------------------------------------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP_RAMP_WAVEFORM::GenerateData() const
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    const UnsignedM& Points(GetPoints());
    if (StartLevel.GetDataConfig() == SV_SCALAR_S &&
        StopLevel.GetDataConfig()  == SV_SCALAR_S &&
        Points.GetDataConfig()     == SV_SCALAR_S)
    {
        const double & startLevel(StartLevel.GetScalarValue());
        const double & stopLevel(StopLevel.GetScalarValue());
        const unsigned int points(Points.GetScalarValue());
        FloatS1D dataS1D(points);
        CalculateData(startLevel, stopLevel, points, dataS1D);
        return dataS1D;
    }
    // loop through the sites to find largest # of points
    unsigned int maxPoints(0);
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        unsigned int const points(Points[*siteItr]);
        if (points > maxPoints)
            maxPoints = points;
    }
    FloatM1D dataM1D(maxPoints);
    // loop through the sites
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        const double & startLevel(StartLevel[site]);
        const double & stopLevel(StopLevel[site]);
        const unsigned int points(Points[site]);
        FloatS1D dataS1D(points);
        CalculateData(startLevel, stopLevel, points, dataS1D);
        dataM1D[site] = dataS1D;
    }
    return dataM1D;
}

UTL_DSP_TRIANGLE_WAVEFORM::UTL_DSP_TRIANGLE_WAVEFORM(
	const char* name,
	const PinML& pins,
	const FloatM& startLevel,
	const FloatM& peakLevel,
	const UnsignedM& points,
	const VIForceTypeS& forceType)
	: UTL_DSP_WAVEFORM(name, pins, UTL_WAVEFORM_TYPE_TRIANGLE, forceType)
{
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        unsigned int const numOfPoints(points[*siteItr]);
        if (numOfPoints % 2) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "The number of points for a Triangle wave must be an even number.",
                UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }
    UTL_DSP_WAVEFORM::SetPoints(points);
    StartLevel = startLevel;
    PeakLevel = peakLevel;
    if (startLevel.GetDataConfig() == SV_SCALAR_S && peakLevel.GetDataConfig() == SV_SCALAR_S)
	{
      double const startLevelS(startLevel.GetScalarValue());
      double const peakLevelS(peakLevel.GetScalarValue());
      SetRange( FloatM( fmax( fabs( startLevelS ), fabs( peakLevelS ) ) ) );
    } else
	{
      SetRange( UTL_MATH::Max( UTL_MATH::Abs( startLevel ), UTL_MATH::Abs( peakLevel ) ) );
    }

    bool isScalarData(
        startLevel.GetDataConfig() == SV_SCALAR_S &&
        peakLevel.GetDataConfig()  == SV_SCALAR_S &&
        points.GetDataConfig()     == SV_SCALAR_S);
    SetIsSameDataForAllSites(isScalarData);
}

// re-implement SetPoints for Triangle waveform to check for an odd number and issue error
void UTL_DSP_TRIANGLE_WAVEFORM::SetPoints(const UnsignedM& points)
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        unsigned int const numOfPoints(points[*siteItr]);
        if (numOfPoints % 2) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "The number of points for a Triangle wave must be an even number.",
                UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }
    UTL_DSP_WAVEFORM::SetPoints(points);
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate a triangle waveform data based on the start level, peak level, and points.
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_DSP_TRIANGLE_WAVEFORM::CalculateData(
    double const & startLevel,
    double const & peakLevel,
    unsigned int points,
    FloatS1D & dataS1D) const
{
    // An odd number of points is not supported and it should report error in the contructor or SetPoints
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    int i(0);
    unsigned int const halfPoints(points / 2);
    double const stepSize((peakLevel - startLevel) / halfPoints);
    // start at the start level and end a step before the peak level
    for (i = 0; i < halfPoints; ++i) {
        const double totalStepSize(stepSize * i); // total size of i steps
        (*dataS1DItr) = startLevel + totalStepSize; // ramp up or down from the start level
        ++dataS1DItr;
    }
    // start at the peak level and end a step before the start level
    for (i = 0; i < halfPoints; ++i) {
        const double totalStepSize(stepSize * i); // total size of i steps
        (*dataS1DItr) = peakLevel - totalStepSize; // ramp down or up from the peak level
        ++dataS1DItr;
    }
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Generate a triangle waveform data based on the start level, peak level, and points.
//----------------------------------------------------------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP_TRIANGLE_WAVEFORM::GenerateData() const
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    const UnsignedM& Points(GetPoints());
    if (StartLevel.GetDataConfig() == SV_SCALAR_S &&
        PeakLevel.GetDataConfig()  == SV_SCALAR_S &&
        Points.GetDataConfig()     == SV_SCALAR_S)
    {
        const double & startLevel(StartLevel.GetScalarValue());
        const double & peakLevel(PeakLevel.GetScalarValue());
        const unsigned int points(Points.GetScalarValue());
        FloatS1D dataS1D(points);
        CalculateData(startLevel, peakLevel, points, dataS1D);
        return dataS1D;
    }
    // loop through the sites to find largest # of points
    unsigned int maxPoints(0);
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        unsigned int const points(Points[*siteItr]);
        if (points > maxPoints)
            maxPoints = points;
    }
    FloatM1D dataM1D(maxPoints);
    // loop through the sites
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        const SITE site(*siteItr);
        const double & startLevel(StartLevel[site]);
        const double & peakLevel(PeakLevel[site]);
        const unsigned int points(Points[site]);
        FloatS1D dataS1D(points);
        CalculateData(startLevel, peakLevel, points, dataS1D);
        dataM1D[site] = dataS1D;
    }
    return dataM1D;
}


//-------------------------------------------------------------------------------------------------
// Helper function that looks up a sequence name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a sequence and then dynamically casts that sequence to a UTL_DSP_SEQUENCE pointer.  It also handles
// any errors in a common fashion so this code isn't repeated everywhere.  If the waveform name isn't
// found then a "Sequence not found" error is reported.  If the dynamic cast returns NULL, then
// this would indicate an internal error where someone is using a non-DSP sequence with the DSP's
// waveform manager.
//-------------------------------------------------------------------------------------------------
UTL_DSP_SEQUENCE* FindDSPSequence(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Sequence)
{
    UTL_SEQUENCE* sequencePtr = WaveformManager->FindSequence(Sequence);
    if (sequencePtr)
    {
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequencePtr);
        return dspSequence;
    }
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);

    return NULL;
}


//-------------------------------------------------------------------------------------------------
// Helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a waveform and then dynamically casts that waveform to a UTL_DSP_WAVEFORM pointer.  It also handles
// any errors in a common fashion so this code isn't repeated everywhere.  If the waveform name isn't
// found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL, then
// this would indicate an internal error where someone is using a non-DSP waveform with the DSP's
// waveform manager.
//-------------------------------------------------------------------------------------------------
UTL_DSP_WAVEFORM* FindDSPWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform)
{
    UTL_WAVEFORM* waveform = WaveformManager->FindWaveform(Waveform);
    if (waveform)
    {
        UTL_DSP_WAVEFORM* dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);
        return dspWaveform;
    }
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform not found", UTL_VOID, NO_SITES, StringS(Waveform), __FILE__, __LINE__);

    return NULL;
}

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a waveform and then dynamically casts that waveform to a UTL_DSP_SINE_WAVEFORM pointer.  It also
// handles any errors in a common fashion so this code isn't repeated everywhere.  If the waveform
// name isn't found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL,
// then this would indicate that a waveform with this name was found, but it wasn't a ramp waveform.
//-------------------------------------------------------------------------------------------------
UTL_DSP_SINE_WAVEFORM* FindSineWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform)
{
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(WaveformManager, Waveform);
    if (waveform)
    {
        UTL_DSP_SINE_WAVEFORM* sineWaveform = dynamic_cast<UTL_DSP_SINE_WAVEFORM*>(waveform);
        if (sineWaveform)
            return sineWaveform;
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Waveform is not a sine waveform",
            UTL_VOID, NO_SITES, StringS(Waveform), __FILE__, __LINE__);
    }
    return NULL;
}

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a waveform and then dynamically casts that waveform to a UTL_DSP_RAMP_WAVEFORM pointer.  It also
// handles any errors in a common fashion so this code isn't repeated everywhere.  If the waveform
// name isn't found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL,
// then this would indicate that a waveform with this name was found, but it wasn't a ramp waveform.
//-------------------------------------------------------------------------------------------------
UTL_DSP_RAMP_WAVEFORM* FindRampWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform)
{
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(WaveformManager, Waveform);
    if (waveform)
    {
        UTL_DSP_RAMP_WAVEFORM* rampWaveform = dynamic_cast<UTL_DSP_RAMP_WAVEFORM*>(waveform);
        if (rampWaveform)
            return rampWaveform;
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Waveform is not a ramp waveform",
            UTL_VOID, NO_SITES, StringS(Waveform), __FILE__, __LINE__);
    }
    return NULL;
}

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a waveform and then dynamically casts that waveform to a UTL_DSP_TRIANGLE_WAVEFORM pointer.  It also
// handles any errors in a common fashion so this code isn't repeated everywhere.  If the waveform
// name isn't found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL,
// then this would indicate that a waveform with this name was found, but it wasn't a ramp waveform.
//-------------------------------------------------------------------------------------------------
UTL_DSP_TRIANGLE_WAVEFORM* FindTriangleWaveform(
    const UTL_WAVEFORM_MANAGER* WaveformManager,
    const StringS& Waveform)
{
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(WaveformManager, Waveform);
    if (waveform)
    {
        UTL_DSP_TRIANGLE_WAVEFORM* triangleWaveform = dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM*>(waveform);
        if (triangleWaveform)
            return triangleWaveform;
        UTL_ReportError(UTL_ERR_INVALID_OBJECT, "Waveform is not a triangle waveform",
            UTL_VOID, NO_SITES, StringS(Waveform), __FILE__, __LINE__);
    }
    return NULL;
}

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a sequence name with the UTL_WAVEFORM_MANAGER to get a pointer to 
// a sequence and then dynamically casts that sequence to a UTL_VI_SLMS_SEQUENCE pointer.
// It also handles any errors in a common fashion so this code isn't repeated everywhere.
// If the sequence name isn't found then a "Sequence not found" error is reported.
// If the dynamic cast returns NULL, then this would indicate an internal error where someone is
// using a Non-VI sequence with the VI's waveform manager.
//-------------------------------------------------------------------------------------------------
UTL_VI_SLMS_SEQUENCE* FindVISLMSSequence (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Sequence, const UTL::StringS& MethodName, bool ReportError)
{
    UTL_SEQUENCE* sequencePtr = WaveformManager -> FindSequence (Sequence);
    if (sequencePtr != NULL) {
        UTL_VI_SLMS_SEQUENCE* slmsSequence = dynamic_cast<UTL_VI_SLMS_SEQUENCE*>(sequencePtr);
        if (slmsSequence != NULL) {
            return (slmsSequence);
        } // if (slmsSequence != NULL)
    } // if (sequencePtr != NULL)
    if (ReportError == true) {
        std::stringstream errorStr;
        errorStr << "Error detected by \"" << MethodName << "\": Failed to find VI sequence name \"" << Sequence << "\".";
        UTL_ReportError (UTL_ERR_OBJECT_NOT_FOUND, errorStr.str().c_str(), UTL_VOID, NO_SITES, "Sequence", Sequence, __FILE__, __LINE__);
    } // if (ReportError)
    return (NULL);
}


//----------------------------------------------------------------------------------------------------------------------------------------------------
// Clears list of pins to be prepared
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_WAVEFORM::ClearPinsToPrepare()
{
  UTL_WAVEFORM_MANAGER::GetDSPInstance()->ClearPinsToPrepare();
}


/// Mark Prepare() as required
void UTL_WAVEFORM::SetPrepareRequired()
{ 
	UTL_WAVEFORM_MANAGER::GetDSPInstance()->SetPrepareRequired(); 
}


//----------------------------------------------------------------------------------------------------------------------------------------------------
// Clears list of pins to be prepared
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SEQUENCE::ClearPinsToPrepare()
{
  UTL_WAVEFORM_MANAGER::GetDSPInstance()->ClearPinsToPrepare();
}

/// Mark Prepare() as required
void UTL_SEQUENCE::SetPrepareRequired()
{ 
	UTL_WAVEFORM_MANAGER::GetDSPInstance()->SetPrepareRequired(); 
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Sets sequence status
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SEQUENCE::SetStatus(int pgid, SITE site, UTL_WAVEFORM_STATUS status)
{
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    Status[site][pgid-SparseArrayOffset] = status;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------------------------------------

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Constructs a Serdes waveform.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SERDES_WAVEFORM::UTL_SERDES_WAVEFORM (const StringS& waveformName,
                                          const PinML& pins,
                                          UTL_WAVEFORM_TYPE wfType,
                                          const UnsignedS& numSymbols) :
    UTL_WAVEFORM (waveformName, pins, wfType),
    NumSymbols (numSymbols)
{
    // Intentionally kept blank
} // UTL_SERDES_WAVEFORM::UTL_SERDES_WAVEFORM ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Destructs a Serdes waveform.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SERDES_WAVEFORM::~UTL_SERDES_WAVEFORM ()
{
    NumSymbols = 0;
} // UTL_SERDES_WAVEFORM::~UTL_SERDES_WAVEFORM ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the length of the waveform
//----------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_SERDES_WAVEFORM::GetNumSymbols () const
{
    return (NumSymbols);
} // UTL_SERDES_WAVEFORM::GetNumSymbols ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the dump of object
//----------------------------------------------------------------------------------------------------------------------------------------------------
const UTL::StringS UTL_SERDES_WAVEFORM::GetText () const
{
    stringstream strm;
    Print (strm);
    UTL::StringS temp = strm.str ().c_str ();
    return (temp);
} // UTL_SERDES_WAVEFORM::GetText ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Dumps the contents of the object to standard output
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SERDES_WAVEFORM::Print (std::ostream &strm) const
{
    strm << "UTL_SERDES_WAVEFORM { "
         << "Name: "         << GetName ()
         << ", Pins: "       << GetPins ().GetText ()
         << ", Type: "       << (int)GetType ()
         << ", NumSymbols: " << (int)GetNumSymbols ()
         << " }";
} // UTL_SERDES_WAVEFORM::Print ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------------------------------------

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Constructs a Serdes sequence.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SERDES_SEQUENCE::UTL_SERDES_SEQUENCE (const char* seqName,
                                          const PinML& seqPins,
                                          const SERDES_DISPARITY disparityType,
                                          const UnsignedS& symbolLength) :
    UTL_SEQUENCE (seqName, seqPins),
    DisparityType (disparityType),
    SymbolLength (symbolLength),
    SyncWordDefsVector (),
    MatchWordDefsVector ()
{
    // Intentionally kept blank
} // UTL_SERDES_SEQUENCE::UTL_SERDES_SEQUENCE

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Destructs a Serdes sequence.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SERDES_SEQUENCE::~UTL_SERDES_SEQUENCE ()
{
    vector<SyncWordDefs *>::const_iterator SyncWordDefsIter;
    for (SyncWordDefsIter = SyncWordDefsVector.begin (); SyncWordDefsIter < SyncWordDefsVector.end (); SyncWordDefsIter++) {
        delete (*SyncWordDefsIter);
    } // for (SyncWordDefsIter = SyncWordDefsVector.begin (); ...)
    vector<MatchWordDefs *>::const_iterator MatchWordDefsIter;
    for (MatchWordDefsIter = MatchWordDefsVector.begin (); MatchWordDefsIter < MatchWordDefsVector.end (); MatchWordDefsIter++) {
        delete (*MatchWordDefsIter);
    } // for (MatchWordDefsIter = MatchWordDefsVector.begin (); ...)
} // UTL_SERDES_SEQUENCE::~UTL_SERDES_SEQUENCE ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the disparity setting of the serdes sequencer
//----------------------------------------------------------------------------------------------------------------------------------------------------
SERDES_DISPARITY UTL_SERDES_SEQUENCE::GetDisparity () const
{
    return (DisparityType);
} // UTL_SERDES_SEQUENCE::GetDisparity ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the symbol length of the serdes sequencer
//----------------------------------------------------------------------------------------------------------------------------------------------------
UnsignedS UTL_SERDES_SEQUENCE::GetSymbolLength () const
{
    return (SymbolLength);
} // UTL_SERDES_SEQUENCE::GetSymbolLength ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the dump of object
//----------------------------------------------------------------------------------------------------------------------------------------------------
const UTL::StringS UTL_SERDES_SEQUENCE::GetText () const
{
    stringstream strm;
    Print (strm);
    UTL::StringS temp = strm.str ().c_str ();
    return (temp);
} // UTL_SERDES_SEQUENCE::GetText ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Add new SyncWordDef to the sequence (after some basic validation)
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SERDES_SEQUENCE::AddSyncWord (UTL_SERDES_SEQUENCE::SyncWordDefs *syncWordDef)
{
    if (syncWordDef != NULL) {
        // Step 1 : Validate the new SyncWordDef is unique and does not create any duplicates
        for (PinMLIter PinIter = syncWordDef -> Pins.Begin (); !PinIter.End (); ++PinIter) {
            PinM Pin = *PinIter;
            UTL_SERDES_SEQUENCE::SyncWordDefs *pinSyncWordDefPtr = FindSyncWordDef (Pin, false);
            if (pinSyncWordDefPtr != NULL) {
                // Error: Duplicate definition of SyncWord detected for given Pin
                EV_String errorStr;
                errorStr.sprintf ("Duplicate definition of SyncWord not allowed for Serdes Sequence '%s'. SyncWord already defined for Pin: %s, SyncWord: %s", GetName (), (const char *)(Pin.GetName ()), (const char *)(pinSyncWordDefPtr -> SyncWord));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
            } // if (pinSyncWordDefPtr != NULL)
        } // for (PinMLIter PinIter = syncWordDef -> Pins.Begin (); ...)
        // Step 2 : If we are here, means we got unique SyncWord entry, add it to the array
        SyncWordDefsVector.push_back (syncWordDef);
    } // if (syncWordDef != NULL)
} // UTL_SERDES_SEQUENCE::AddSyncWord ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Add new MatchWordDef to the sequence (after some basic validation)
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SERDES_SEQUENCE::AddMatchWord (UTL_SERDES_SEQUENCE::MatchWordDefs *matchWordDef)
{
    if (matchWordDef != NULL) {
        // Step 1 : Validate the new MatchWordDef is unique and does not create any duplicates
        for (PinMLIter PinIter = matchWordDef -> Pins.Begin (); !PinIter.End (); ++PinIter) {
            PinM Pin = *PinIter;
            UTL_SERDES_SEQUENCE::MatchWordDefs *pinMatchWordDefPtr = FindMatchWordDef (Pin, (const int)(matchWordDef -> MatchWordIndex));
            if (pinMatchWordDefPtr != NULL) {
                // Error: Duplicate definition of MatchWord detected for given Pin, MatchWordIndex
                EV_String errorStr;
                errorStr.sprintf ("Duplicate definition of MatchWord not allowed for Serdes Sequence '%s'. MatchWord already defined for Pin: %s, MatchWord: %s, MatchWordIndex: %d.", GetName (), (const char *)(Pin.GetName ()), (const char *)(pinMatchWordDefPtr -> MatchWord), (const int)(pinMatchWordDefPtr -> MatchWordIndex));
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
            } // if (pinMatchWordDefPtr != NULL)
        } // for (PinMLIter PinIter = matchWordDef -> Pins.Begin (); ...)
        // Step 2 : If we are here, means we got unique MatchWord entry, add it to the array
        MatchWordDefsVector.push_back (matchWordDef);
    } // if (matchWordDef != NULL)
} // UTL_SERDES_SEQUENCE::AddMatchWord ()


//----------------------------------------------------------------------------------------------------------------------------------------------------
// Return wavelet control setting structure given the wavelet index
//----------------------------------------------------------------------------------------------------------------------------------------------------
SerdesWaveletControlSettingsStruct &UTL_SERDES_SEQUENCE::GetWaveletStructSettings (int WaveletIndex)
{
    UTL_WAVELET *wavelet = GetWavelet(WaveletIndex);
    if (wavelet->GetWaveform()->GetType() == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
        UTL_SERDES_DATASET_WAVELET* serdesWavelet = dynamic_cast<UTL_SERDES_DATASET_WAVELET*>(wavelet);
        return serdesWavelet->GetSettings();
    }
    else {
        UTL_SERDES_WAVELET* serdesWavelet = dynamic_cast<UTL_SERDES_WAVELET*>(wavelet);
        return serdesWavelet->GetSettings();
    }
}


//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the first sync word for the given Pin, Returns NULL, if none found.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SERDES_SEQUENCE::SyncWordDefs *UTL_SERDES_SEQUENCE::FindSyncWordDef (const PinM &Pin, bool usePinTypeIfNotFound) const
{
    vector<SyncWordDefs *>::const_iterator SyncWordDefsIter;
    for (SyncWordDefsIter = SyncWordDefsVector.begin (); SyncWordDefsIter < SyncWordDefsVector.end (); SyncWordDefsIter++) {
        SyncWordDefs *syncWordDefPtr = *SyncWordDefsIter;
        if ((syncWordDefPtr != NULL) && (syncWordDefPtr -> Pins.Find (Pin) != -1)) {
            // Found it, return pointer to it
            return (syncWordDefPtr);
        } // if ((syncWordDefPtr != NULL) && ...)
    } // for (SyncWordDefsIter = SyncWordDefsVector.begin (); ...)
    // None found, return NULL pointer
    if(usePinTypeIfNotFound) {
	SyncWordDefStatic.Pins = Pin;
        SyncWordDefStatic.SyncWord = UTL_GetSerdesPinSyncWord(UTL_GetPgidFromPinM(Pin));
	return &SyncWordDefStatic;
    }
    return NULL;
} // UTL_SERDES_SEQUENCE::FindSyncWordDef ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the first match word for the given Pin, MatchWordIndex. Returns NULL, if none found.
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_SERDES_SEQUENCE::MatchWordDefs *UTL_SERDES_SEQUENCE::FindMatchWordDef (const PinM &Pin, const int MatchWordIndex) const
{
    vector<MatchWordDefs *>::const_iterator MatchWordDefsIter;
    for (MatchWordDefsIter = MatchWordDefsVector.begin (); MatchWordDefsIter < MatchWordDefsVector.end (); MatchWordDefsIter++) {
        MatchWordDefs *matchWordDefPtr = *MatchWordDefsIter;
        if ((matchWordDefPtr != NULL) && (matchWordDefPtr -> Pins.Find (Pin) != -1) && (matchWordDefPtr -> MatchWordIndex == MatchWordIndex)) {
            // Found it, return pointer to it
            return (matchWordDefPtr);
        } // if ((matchWordDefPtr != NULL) && ...)
    } // for (MatchWordDefsIter = MatchWordDefsVector.begin (); ...)
    // None found, return NULL pointer
    return (NULL);
} // UTL_SERDES_SEQUENCE::FindMatchWordDef ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Dumps the contents of the serdes sequencer to standard output
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SERDES_SEQUENCE::Print (std::ostream &strm) const
{
    strm << "UTL_SERDES_SEQUENCE { "
         << "Name: "            << GetName ()
         << ", Pins: "          << GetPins ().GetText ()
         << ", DisparityType: " << GetDisparity ()
         << ", SymbolLength: "  << (int)GetSymbolLength ()

         << ", SyncWordDefs { ";
    bool add_comma = false;
    int num_sync_word_defs = SyncWordDefsVector.size ();
    for (int ii = 0; ii < num_sync_word_defs; ii++) {
        UTL_SERDES_SEQUENCE::SyncWordDefs *sync_word_defs_ii = SyncWordDefsVector[ii];
	if (sync_word_defs_ii != NULL) {
	    if (add_comma) {
		strm << ", ";
	    } // if (add_comma)
	    strm << "[" << ii
		 << "] - Pins: "    << sync_word_defs_ii->Pins
		 << ", SyncWord: " << sync_word_defs_ii->SyncWord;
	    add_comma = true;
	} // if (sync_word_defs_ii != NULL)
    } // for (int ii = 0; ...)
    strm << " }";

    strm << ", MatchWordDefs { ";
    add_comma = false;
    int num_match_word_defs = MatchWordDefsVector.size ();
    for (int ii = 0; ii < num_match_word_defs; ii++) {
        UTL_SERDES_SEQUENCE::MatchWordDefs *match_word_defs_ii = MatchWordDefsVector[ii];
	if (match_word_defs_ii != NULL) {
	    if (add_comma) {
		strm << ", ";
	    } // if (add_comma)
	    strm << "[" << ii
		 << "] - Pins: "    << match_word_defs_ii->Pins
		 << ", MatchWord: " << match_word_defs_ii->MatchWord
		 << ", MatchWordIndex: " << match_word_defs_ii->MatchWordIndex;
	    add_comma = true;
	} // if (match_word_defs_ii != NULL)
    } // for (int ii = 0; ...)
    strm << " }";

    strm << ", Wavelets { ";
    add_comma = false;
    int num_wavelets = GetWaveletCount ();
    for (int ii = 0; ii < num_wavelets; ii++) {
        UTL_WAVELET* wavelet_ii = GetWavelet (ii);
        if (wavelet_ii != NULL) {
            // Determine what kind of wavelet we have
            UTL_WAVEFORM *genericWaveformPtr = wavelet_ii -> GetWaveform ();
            UTL_WAVEFORM_TYPE wfType = genericWaveformPtr -> GetType ();
            if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET) {
                UTL_SERDES_DATASET_WAVELET* serdes_wavelet_ii = dynamic_cast<UTL_SERDES_DATASET_WAVELET*>(wavelet_ii);
                if (serdes_wavelet_ii != NULL) {
                    if (add_comma) {
                        strm << ", ";
                    } // if (add_comma)
                    UTL_SERDES_DATASET* wavelet_datasetStruct = serdes_wavelet_ii -> GetDataset ();
                    SerdesWaveletControlSettingsStruct &setting = serdes_wavelet_ii -> GetSettings ();
                    strm << "[" << ii
                         << "] - Name: "        << setting.WaveformName
                         << ", MatchWord: "     << setting.MatchWord
                         << ", Match#1: "       << setting.MatchIndex[0]
                         << ", Match#2: "       << setting.MatchIndex[1]
                         << ", Match#3: "       << setting.MatchIndex[2]
                         << ", Match#4: "       << setting.MatchIndex[3]
                         << ", Track: "         << setting.Track
                         << ", Acquire: "       << setting.Acquire
                         << ", OutOfBand: "     << setting.OutOfBand
                         << ", Sync: "          << setting.Sync
                         << ", Jitter: "        << setting.Jitter
                         << ", Repeat: "        << setting.Repeat
                         << ", Subrate: "       << setting.Subrate
                         << ", Compare: "       << setting.Compare
                         << ", Mask: "          << setting.Mask
                         << ", EyeMask: "       << setting.EyeMask
                         << ", BuiltIn: "       << setting.BuiltIn
                         << ", SymbolCount: "   << setting.SymbolCount
                         << ", SeedValue: "      << setting.SeedValue
                         << ", KeepAlive: "     << setting.KeepAlive
                         << ", DatasetStruct Mode: " << wavelet_datasetStruct -> GetMode ()
                         << ", DatasetStruct Location: " << wavelet_datasetStruct -> GetLocation ()
                         << ", DatasetStruct BuiltIn: " << wavelet_datasetStruct -> GetBuiltInPattern ()
                         << ", DatasetStruct SegmentInstr: " << wavelet_datasetStruct -> GetSegmentInstruction ();
                    add_comma = true;
                } // if (serdes_wavelet_ii != NULL)
            } else {            
	    UTL_SERDES_WAVELET* serdes_wavelet_ii = dynamic_cast<UTL_SERDES_WAVELET*>(wavelet_ii);
            if (serdes_wavelet_ii != NULL) {
                if (add_comma) {
                    strm << ", ";
                } // if (add_comma)
                    SerdesWaveletControlSettingsStruct &setting = serdes_wavelet_ii -> GetSettings ();
                strm << "[" << ii
                     << "] - Name: "    << setting.WaveformName
                     << ", MatchWord: " << setting.MatchWord
                         << ", Match#1: "       << setting.MatchIndex[0]
                         << ", Match#2: "       << setting.MatchIndex[1]
                         << ", Match#3: "       << setting.MatchIndex[2]
                         << ", Match#4: "       << setting.MatchIndex[3]
                     << ", Track: "     << setting.Track
                     << ", Acquire: "   << setting.Acquire
                     << ", OutOfBand: " << setting.OutOfBand
                     << ", Sync: "      << setting.Sync
                     << ", Jitter: "    << setting.Jitter
                     << ", Repeat: "    << setting.Repeat
                         << ", Subrate: "       << setting.Subrate
                         << ", Compare: "       << setting.Compare
                         << ", Mask: "          << setting.Mask
                         << ", EyeMask: "       << setting.EyeMask;
                    add_comma = true;
                } // if (serdes_wavelet_ii != NULL)
            } // if (wfType == UTL_WAVEFORM_TYPE_SERDES_DATASET)
        } // if (wavelet_ii != NULL)
    } // for (int ii = 0; ...)

    strm << " } }";
    // Pending, Kui : Need to dump SyncWordDefsVector records
    // Pending, Niraj : Need to dump MatchWordDefsVector records
} // UTL_SERDES_SEQUENCE::Print ()

//-------------------------------------------------------------------------------------------------

UTL_SERDES_WAVELET::UTL_SERDES_WAVELET (UTL_SERDES_SEQUENCE *sequence, UTL_SERDES_WAVEFORM *waveform, const StringS& instructions) :
    UTL_WAVELET (waveform),
    Settings (),
    Parent (sequence),
    Instructions (instructions),
    SettingsUpdated (false)
{
    SetWaveletSettingsDefaults(Settings);
} // UTL_SERDES_WAVELET::UTL_SERDES_WAVELET ()

//-------------------------------------------------------------------------------------------------

UTL_SERDES_WAVELET::~UTL_SERDES_WAVELET ()
{
    Parent = NULL;
    SettingsUpdated = false;
} // UTL_SERDES_WAVELET::~UTL_SERDES_WAVELET ()

//-------------------------------------------------------------------------------------------------

// Returns true if the instructions are valid
bool UTL_SERDES_WAVELET::ValidateInstruction ()
{
    bool status = true;
    SerdesWaveletControlSettingsStruct tempSettings;
    SetWaveletSettingsDefaults(tempSettings);
    if ( ParseSerdesSegmentControlInstruction (Instructions,           // instructions string
                                              tempSettings,            // Settings structure
                                              UTL_SERDES_SEQUENCE_INSTRUCTION, // This is a sequence based instruction
                                              true) == 0 ) {       // Report errors
        EV_String errorStr;
        errorStr.sprintf ("Error detected while parsing user waveform instruction '%s' for waveform '%s' of sequence '%s'.",
                           (const char *)Instructions, GetWaveform () -> GetName (), Parent -> GetName ());
        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    }

    return status;
} // UTL_SERDES_WAVELET::ValidateInstruction ()

//-------------------------------------------------------------------------------------------------


SerdesWaveletControlSettingsStruct &UTL_SERDES_WAVELET::GetSettings ()

{
    UpdateSerdesSettingStruct ();
    return (Settings);
} // UTL_SERDES_WAVELET::GetSettings ()








StringS UTL_SERDES_WAVELET::GetWaveletSettings (const bool AllSettings)
{
    char szSettings[512];
    const char *OnOff[] = {"OFF", "ON"};
    const char *cMode[] = {"OFF","ACQ","CMP","MASK"};
    int cModeIndex = 0;

    UTL_WAVEFORM* waveForm = GetWaveform();
    szSettings[0] = 0;

    if (AllSettings == false)
        return Instructions;

    if (Settings.Compare)
        cModeIndex = 2;
    else if (Settings.Acquire)
        cModeIndex = 1;
    else if (Settings.Mask)
        cModeIndex = 3;
    else
        cModeIndex = 0;

    if (waveForm->GetType() == UTL_WAVEFORM_TYPE_SERDES_SEND) {
        sprintf( szSettings, "RPT %d, JITTER %s, OOB %s",
                                Settings.Repeat,
                                OnOff[Settings.Jitter == true],
                                OnOff[Settings.OutOfBand == true] );
    }
    else if (waveForm->GetType() == UTL_WAVEFORM_TYPE_SERDES_CAPTURE) {
        sprintf( szSettings, "RPT %d, SUB %d, TRACK %s, CMODE %s, SYNC %s, MATCH1 %s, MATCH2 %s, MATCH3 %s, MATCH4 %s, EYEMASK %s",
                        Settings.Repeat, Settings.Subrate,
                        OnOff[Settings.Track == true],
                        cMode[cModeIndex],
                        OnOff[Settings.Sync == true],
                        OnOff[Settings.MatchIndex[0] == true],
                        OnOff[Settings.MatchIndex[1] == true],
                        OnOff[Settings.MatchIndex[2] == true],
                        OnOff[Settings.MatchIndex[3] == true],
                        OnOff[Settings.EyeMask == true] );
    }

    StringS waveletSettings(szSettings);

    return (waveletSettings);
} // UTL_SERDES_WAVELET::GetSettings (const bool AllSettings)

//-------------------------------------------------------------------------------------------------

UnsignedS UTL_SERDES_WAVELET::GetRepeatCountSetting ()
{
    UpdateSerdesSettingStruct ();
    return (Settings.Repeat);
} // UTL_SERDES_WAVELET::GetRepeatCountSetting ()

//-------------------------------------------------------------------------------------------------

void UTL_SERDES_WAVELET::UpdateSerdesSettingStruct ()
{
    if (SettingsUpdated == false) {
        // Parse the instruction and fill in the Settings.  This is relying on the instruction having already been validated
        ParseSerdesSegmentControlInstruction (Instructions,       // instructions string
                                              Settings,           // This Wavlet's Settings structure
                                              UTL_SERDES_SEQUENCE_INSTRUCTION, // This is a sequence based instruction
                                              false);             // Report errors
        Settings.WaveformName = GetWaveform () -> GetName();
        for (int i=0; i< 4; i++) {
            if (Settings.MatchIndex[i]) {
                UTL_SERDES_SEQUENCE::MatchWordDefs *matchWordDefPtr = Parent -> FindMatchWordDef (GetWaveform () -> GetPins()[0], i+1);
                if (matchWordDefPtr != NULL) {
                    Settings.MatchWord = matchWordDefPtr -> MatchWord;
                }
            }
        }
        SettingsUpdated = true;
    } // if (SettingsUpdated == false)
} // UTL_SERDES_WAVELET::UpdateSerdesSettingStruct ()

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------
// Constructs a Serdes dataset.
//-------------------------------------------------------------------------------------------------
UTL_SERDES_DATASET::UTL_SERDES_DATASET (const StringS& datasetName,
                                        const PinML& pins,
                                        const DatasetStruct& config,
                                        const UTL_SERDES_DATATYPE_ENUM dataType,
                                        const StringS1D& symbolInstruction) :
    UTL_WAVEFORM (datasetName, pins, UTL_WAVEFORM_TYPE_SERDES_DATASET),
    NumSymbols (0),
    DatasetConfiguration (config),
    DataType(dataType),
    SymbolInstruction (symbolInstruction)
{
} // UTL_SERDES_DATASET::UTL_SERDES_DATASET ()



UTL_SERDES_DATASET::UTL_SERDES_DATASET (const StringS& datasetName,
                                        const PinML& pins,
                                        const DatasetStruct& config,
                                        const UnsignedM2D& symbolData,
                                        const StringS1D& symbolInstruction):
    UTL_WAVEFORM (datasetName, pins, UTL_WAVEFORM_TYPE_SERDES_DATASET),
    NumSymbols (0),
    DatasetConfiguration (config),
    DataType(UTL_SERDES_NO_DATA),
    SymbolInstruction (symbolInstruction)  
{
}




//-------------------------------------------------------------------------------------------------

UTL_SERDES_DATASET::~UTL_SERDES_DATASET ()
{
    NumSymbols = 0;
} // UTL_SERDES_DATASET::~UTL_SERDES_DATASET ()

//-------------------------------------------------------------------------------------------------

bool UTL_SERDES_DATASET::ValidateDatasetStructSettings ()
{
    bool status = true;

    // Step 1:  Validate the DatasetStruct
    //   Step A: Validate the Mode setting
    const char *modeSetting = DatasetConfiguration.Mode;
    if ( (strcasecmp (modeSetting, "Drive")   != 0) &&
         (strcasecmp (modeSetting, "Compare") != 0) &&
         (strcasecmp (modeSetting, "Acquire") != 0) &&
         (strcasecmp (modeSetting, "Mask")    != 0) ) {
        EV_String errorStr;
        errorStr.sprintf ("Invalid DatasetStruct setting '%s' for Mode. Valid settings are <Drive, Compare, Acquire, Mask>. Error detected while validating Dataset '%s'.", modeSetting, GetName());
        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        status = false;
    } // if ( (strcasecmp (modeSetting, "Drive")   != 0) && ...

    //   Step B: Validate the Location setting - Optional
    const char *locSetting = DatasetConfiguration.Location;
    if ( (int)strlen (locSetting) > 0 ) {
        if ( (strcasecmp (locSetting, "SRAM") != 0) &&
             (strcasecmp (locSetting, "DRAM") != 0) ) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid DatasetStruct setting '%s' for Location. Valid settings are <SRAM, DRAM>. Error detected while validating Dataset '%s'.", locSetting, GetName ());
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        } // if ( (strcasecmp (locSetting, "SRAM") != 0) && ...
    } // if ( (int)strlen (locSetting) > 0 )

    //   Step C: Validate the Built-in setting - Optional
    const char *builtInSetting = DatasetConfiguration.BuiltIn;
    if ( (int)strlen (builtInSetting) > 0 ) {
        if ( (strcasecmp (builtInSetting, "PRBS5")      != 0) &&
             (strcasecmp (builtInSetting, "PRBS7")      != 0) &&
             (strcasecmp (builtInSetting, "PRBS9")      != 0) &&
             (strcasecmp (builtInSetting, "PRBS11")     != 0) &&
             (strcasecmp (builtInSetting, "PRBS13")     != 0) &&
             (strcasecmp (builtInSetting, "PRBS15")     != 0) &&
             (strcasecmp (builtInSetting, "PRBS21")     != 0) &&
             (strcasecmp (builtInSetting, "PRBS23")     != 0) &&
             (strcasecmp (builtInSetting, "PRBS31")     != 0) &&
             (strcasecmp (builtInSetting, "PRBS5_INV")  != 0) &&
             (strcasecmp (builtInSetting, "PRBS7_INV")  != 0) &&
             (strcasecmp (builtInSetting, "PRBS9_INV")  != 0) &&
             (strcasecmp (builtInSetting, "PRBS11_INV") != 0) &&
             (strcasecmp (builtInSetting, "PRBS13_INV") != 0) &&
             (strcasecmp (builtInSetting, "PRBS15_INV") != 0) &&
             (strcasecmp (builtInSetting, "PRBS21_INV") != 0) &&
             (strcasecmp (builtInSetting, "PRBS23_INV") != 0) &&
             (strcasecmp (builtInSetting, "PRBS31_INV") != 0) &&
             (strcasecmp (builtInSetting, "TOGGLE")     != 0) &&
             (strcasecmp (builtInSetting, "ALL_ONE")    != 0) &&
             (strcasecmp (builtInSetting, "ALL_ZERO")   != 0) &&
             (strcasecmp (builtInSetting, "K28_5")      != 0)) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid DatasetStruct setting '%s' for BuiltIn. Valid settings are <PRBS5, PRBS7, PRBS9, PRBS11, PRBS13, PRBS15, PRBS21, PRBS23, PRBS31, PRBS5_INV, PRBS7_INV, PRBS9_INV, PRBS11_INV, PRBS13_INV, PRBS15_INV, PRBS21_INV, PRBS23_INV, PRBS31_INV, TOGGLE, ALL_ONE, ALL_ZERO, K28_5>. Error detected while validating Dataset '%s'.", builtInSetting, GetName ());
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            status = false;
        } // if ( (strcasecmp (builtInSetting, "PRBS5") != 0) && ...
    } // if ( (int)strlen (builtInSetting) > 0 )

    //   Step D: Validate the Segment Instruction - Optional
    SerdesWaveletControlSettingsStruct tempSettings;
    StringS instructions = DatasetConfiguration.Instr;

    SetWaveletSettingsDefaults(tempSettings);
    if (strcasecmp (modeSetting, "Drive") != 0)
        tempSettings.Track = true;
    if (strcasecmp (modeSetting, "Mask") == 0)
        tempSettings.Mask = true;

    if ( (int)strlen (instructions) > 0 ) {
        if ( ParseSerdesSegmentControlInstruction (instructions, // instructions string
                                                  tempSettings,  // Settings structure
                                                  UTL_SERDES_SEGMENT_INSTRUCTION, // This is a segment based instruction
                                                  true) == 0 ) { // Report errors
            status = false;
        } // if (ParseSerdesSegmentControlInstruction ( ...
        // Make sure the Instructions are valid for the Mode
        if (strcasecmp (modeSetting, "Drive") == 0) {
            if ( (tempSettings.Track == true)         ||
                 (tempSettings.Sync == true)          ||
                 (tempSettings.EyeMask == true)       ||
                 (tempSettings.MatchIndex[0] == true) ||
                 (tempSettings.MatchIndex[1] == true) ||
                 (tempSettings.MatchIndex[2] == true) ||
                 (tempSettings.MatchIndex[3] == true) ) {
                EV_String errorStr;
                errorStr.sprintf ("Invalid DatasetStruct Instruction setting '%s' with Mode set to 'Drive'.  Valid 'Drive' only instructions are <OOB, JITTER>. Error detected while validating Dataset '%s'.", (const char *) (instructions), GetName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
                status = false;
            } // if ( (tempSettings.Track == true) || ...
        } // if ( (strcasecmp (modeSetting, "Drive") == 0)
        else {
            if ( (tempSettings.OutOfBand == true) ||
                 (tempSettings.Jitter == true) ) {
                EV_String errorStr;
                errorStr.sprintf ("Invalid DatasetStruct Instruction setting '%s' with Mode set to 'Acquire', 'Compare', or 'Mask'.  Valid 'Acquire', 'Compare', or 'Mask' only instructions are <TRACK, SYNC, MATCH#, EYEMASK>. Error detected while validating Dataset '%s'.", (const char *) (instructions), GetName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
                status = false;
            } // if ( (tempSettings.OutOfBand == true) || ...
        } // else {
    } // if ( (int)strlen (instructions) > 0 )
    //   Step E: Validate Miscellaneous stuff
    if (NumSymbols < 1) {
        // This implies that no Symbol Data was included with this dataset.
        if ( (strcasecmp (modeSetting, "Drive") == 0) || (strcasecmp (modeSetting, "Compare") == 0) ) {
            if ( (int)strlen (builtInSetting) <= 0 ) {
                // No Built-in pattern defined either.  We need to have a Built in defined.
                EV_String errorStr;
                errorStr.sprintf ("Invalid Dataset definition.  DatasetStruct is expecting a Built In pattern defined when the Symbol Data Array is empty.  Error detected while validating Dataset '%s'.", GetName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
                status = false;
            } // if ( (int)strlen (builtInSetting) <= 0 )
            else {
                if (tempSettings.SymbolCount == -1) {
                    // We expect a symbol count to terminate the built in pattern.
                    EV_String errorStr;
                    errorStr.sprintf ("Invalid Dataset definition.  DatasetStruct is expecting a COUNT value with the Built In pattern when the Symbol Data Array is empty.  Error detected while validating Dataset '%s'.", GetName ());
                    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
                    status = false;
                } // if (tempSettings.SymbolCount == -1)
            } // else of if ( (int)strlen (builtInSetting) <= 0 )
        } // if ( (strcasecmp (modeSetting, "Drive") == 0) ...
        else {
            if (tempSettings.SymbolCount == -1) {
                // We expect a symbol count to terminate the Mask and Acquire segments.
                EV_String errorStr;
                errorStr.sprintf ("Invalid Dataset definition.  DatasetStruct is expecting a COUNT value with the Mode set to 'Mask' or 'Acquire'.  Error detected while validating Dataset '%s'.", GetName ());
                UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
                status = false;
            } // if (tempSettings.SymbolCount == -1)
        } // else of if ( (strcasecmp (modeSetting, "Drive") == 0) ...
        if (status == true) {
            // Update the NumSymbol
            NumSymbols = tempSettings.SymbolCount;
        } // if (status == true)
    } // if (NumSymbols < 1)
    else {
        // Todo: Error message if tempSettings.SymbolCount does not match NumSymbols
    }
    return status;

} // UTL_SERDES_DATASET::ValidateDatasetStructSettings ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Returns the dump of object
//----------------------------------------------------------------------------------------------------------------------------------------------------
const UTL::StringS UTL_SERDES_DATASET::GetText () const
{
    stringstream strm;
    Print (strm);
    UTL::StringS temp = strm.str ().c_str ();
    return (temp);
} // UTL_SERDES_DATASET::GetText ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// Dumps the contents of the object to standard output
//----------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_SERDES_DATASET::Print (std::ostream &strm) const
{
    strm << "UTL_SERDES_DATASET { "
         << "Name: "         << GetName ()
         << ", Pins: "       << GetPins ().GetText ()
         << ", Type: "       << (int)GetType ()
         << ", NumSymbols: " << (int)GetNumSymbols ()
         << ", DatasetType: " << GetDataType ()
         << ", Dataset Mode: " << GetMode ()
         << ", Dataset Location: " << GetLocation ()
         << ", Dataset Built In: " << GetBuiltInPattern ()
         << ", Dataset Instruction: " << GetSegmentInstruction ()
         << " }";
} // UTL_SERDES_DATASET::Print ()


//-------------------------------------------------------------------------------------------------
// Constructs a Serdes dataset containing S1D data
//-------------------------------------------------------------------------------------------------
UTL_SERDES_DATASET_S1D::UTL_SERDES_DATASET_S1D (const StringS& datasetName,
                                            const PinML& pins,
                                            const DatasetStruct& config,
                                            const UnsignedS1D& symbolData,
                                            const StringS1D& symbolInstruction) :
    UTL_SERDES_DATASET(datasetName, pins, config, UTL_SERDES_S1D_DATA, symbolInstruction),
    SymbolData(symbolData)
{
    NumSymbols = symbolData.GetSize () * 2;  // There are 2 10-bit symbols per DataArray
} // UTL_SERDES_DATASET_S1D::UTL_SERDES_DATASET_S1D ()

//-------------------------------------------------------------------------------------------------

UTL_SERDES_DATASET_S1D::~UTL_SERDES_DATASET_S1D ()
{
} // UTL_SERDES_DATASET_S1D::~UTL_SERDES_DATASET_S1D ()


//-------------------------------------------------------------------------------------------------
// Constructs a Serdes dataset containing M1D data
//-------------------------------------------------------------------------------------------------
UTL_SERDES_DATASET_M1D::UTL_SERDES_DATASET_M1D (const StringS& datasetName,
                                            const PinML& pins,
                                            const DatasetStruct& config,
                                            const UnsignedM1D& symbolData,
                                            const StringS1D& symbolInstruction) :
    UTL_SERDES_DATASET(datasetName, pins, config, UTL_SERDES_M1D_DATA, symbolInstruction),
    SymbolData(symbolData)
{
    NumSymbols = symbolData.GetSize () * 2;  // There are 2 10-bit symbols per DataArray
} // UTL_SERDES_DATASET_M1D::UTL_SERDES_DATASET_M1D ()

//-------------------------------------------------------------------------------------------------

UTL_SERDES_DATASET_M1D::~UTL_SERDES_DATASET_M1D ()
{
} // UTL_SERDES_DATASET_M1D::~UTL_SERDES_DATASET_M1D ()

//-------------------------------------------------------------------------------------------------
// Constructs a Serdes dataset containing S2D data
//-------------------------------------------------------------------------------------------------
UTL_SERDES_DATASET_S2D::UTL_SERDES_DATASET_S2D (const StringS& datasetName,
                                                const PinML& pins,
                                                const DatasetStruct& config,
                                                const UnsignedS2D& symbolData,
                                                const StringS1D& symbolInstruction) :
    UTL_SERDES_DATASET(datasetName, pins, config, UTL_SERDES_S2D_DATA, symbolInstruction),
    SymbolData(symbolData)
{
    NumSymbols = symbolData.GetSize (1) * 2;  // There are 2 10-bit symbols per DataArray
} // UTL_SERDES_DATASET_S2D::UTL_SERDES_DATASET_S2D ()


//-------------------------------------------------------------------------------------------------

UTL_SERDES_DATASET_S2D::~UTL_SERDES_DATASET_S2D ()
{
} // UTL_SERDES_DATASET_S2D::~UTL_SERDES_DATASET_S2D ()

//-------------------------------------------------------------------------------------------------
// Constructs a Serdes dataset containing M2D data
//-------------------------------------------------------------------------------------------------
UTL_SERDES_DATASET_M2D::UTL_SERDES_DATASET_M2D (const StringS& datasetName,
                                                const PinML& pins,
                                                const DatasetStruct& config,
                                                const UnsignedM2D& symbolData,
                                                const StringS1D& symbolInstruction) :
    UTL_SERDES_DATASET(datasetName, pins, config, UTL_SERDES_M2D_DATA, symbolInstruction),
    SymbolData(symbolData)
{
    NumSymbols = symbolData.GetSize (1) * 2;  // There are 2 10-bit symbols per DataArray
} // UTL_SERDES_DATASET_M2D::UTL_SERDES_DATASET_M2D ()

//-------------------------------------------------------------------------------------------------

UTL_SERDES_DATASET_M2D::~UTL_SERDES_DATASET_M2D ()
{
} // UTL_SERDES_DATASET_M2D::~UTL_SERDES_DATASET_M2D ()



//-------------------------------------------------------------------------------------------------

UTL_SERDES_DATASET_WAVELET::UTL_SERDES_DATASET_WAVELET (UTL_SERDES_SEQUENCE *sequence, UTL_SERDES_DATASET *dataset) :
    UTL_WAVELET (dataset),
    Settings (),
    Parent (sequence),
    Dataset (dataset),
    SettingsUpdated (false)
{
    SetWaveletSettingsDefaults(Settings);
    const char *modeSetting = Dataset->GetMode();
    if (strcasecmp (modeSetting, "Drive") != 0)
        Settings.Track = true;
    if (strcasecmp (modeSetting, "Mask") == 0)
        Settings.Mask = true;

} // UTL_SERDES_DATASET_WAVELET::UTL_SERDES_DATASET_WAVELET ()

//-------------------------------------------------------------------------------------------------

UTL_SERDES_DATASET_WAVELET::~UTL_SERDES_DATASET_WAVELET ()
{
    Parent = NULL;
    Dataset = NULL;
    SettingsUpdated = false;
} // UTL_SERDES_DATASET_WAVELET::~UTL_SERDES_DATASET_WAVELET ()

//-------------------------------------------------------------------------------------------------

SerdesWaveletControlSettingsStruct &UTL_SERDES_DATASET_WAVELET::GetSettings ()
{
    UpdateSerdesSettingStruct ();
    return (Settings);
} // UTL_SERDES_DATASET_WAVELET::GetSettings ()

//-------------------------------------------------------------------------------------------------

// Returns true if the wavelet is valid
bool UTL_SERDES_DATASET_WAVELET::ValidateAndProcessWavelet ()
{
    bool status = true;
    // Incomplete.  Not yet thought out.
    // Step 2: See if there are any symbol instructions, then fragment the wavelet
//    if (Dataset -> GetSymbolInstructions() != NULL) {
//        fragmentWavelet ();
//    }

    return status;

} // UTL_SERDES_DATASET_WAVELET::ValidateAndProcessWavelet ()

UnsignedS UTL_SERDES_DATASET_WAVELET::GetRepeatCountSetting ()
{
    UpdateSerdesSettingStruct ();
    return (Settings.Repeat);
} // UTL_SERDES_DATASET_WAVELET::GetRepeatCountSetting ()


//-------------------------------------------------------------------------------------------------

void UTL_SERDES_DATASET_WAVELET::UpdateSerdesSettingStruct ()
{
    if (SettingsUpdated == false) {
        StringS instructions = Dataset -> GetSegmentInstruction ();
        // Parse the instruction and fill in the Settings.  This is relying on the instruction having already been validated
        ParseSerdesSegmentControlInstruction (instructions,       // instructions string
                                              Settings,           // This Wavlet's Settings structure
                                              UTL_SERDES_SEGMENT_INSTRUCTION, // This is a segment based instruction
                                              false);             // Report errors
        Settings.WaveformName = GetWaveform () -> GetName();
        for (int i=0; i < 4; i++) {
            if (Settings.MatchIndex[i]) {
                UTL_SERDES_SEQUENCE::MatchWordDefs *matchWordDefPtr = Parent -> FindMatchWordDef (GetWaveform () -> GetPins()[0], i+1);
                if (matchWordDefPtr != NULL) {
                    Settings.MatchWord = matchWordDefPtr -> MatchWord;
                }
            }
        }

        Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_NONE;
        if ( (Dataset -> GetBuiltInPattern () != UTL_VOID) ||
             (Dataset -> GetBuiltInPattern () != "") ) {
            const char *builtInSetting = Dataset -> GetBuiltInPattern ();
            if ( strcasecmp (builtInSetting, "PRBS5")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS5;
            else if ( strcasecmp (builtInSetting, "PRBS7")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS7;
            else if ( strcasecmp (builtInSetting, "PRBS9")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS9;
            else if ( strcasecmp (builtInSetting, "PRBS11")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS11;
            else if ( strcasecmp (builtInSetting, "PRBS13")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS13;
            else if ( strcasecmp (builtInSetting, "PRBS15")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS15;
            else if ( strcasecmp (builtInSetting, "PRBS21")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS21;
            else if ( strcasecmp (builtInSetting, "PRBS23")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS23;
            else if ( strcasecmp (builtInSetting, "PRBS31")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS31;
            else if ( strcasecmp (builtInSetting, "PRBS5_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS5_INV;
            else if ( strcasecmp (builtInSetting, "PRBS7_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS7_INV;
            else if ( strcasecmp (builtInSetting, "PRBS9_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS9_INV;
            else if ( strcasecmp (builtInSetting, "PRBS11_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS11_INV;
            else if ( strcasecmp (builtInSetting, "PRBS13_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS13_INV;
            else if ( strcasecmp (builtInSetting, "PRBS15_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS15_INV;
            else if ( strcasecmp (builtInSetting, "PRBS21_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS21_INV;
            else if ( strcasecmp (builtInSetting, "PRBS23_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS23_INV;
            else if ( strcasecmp (builtInSetting, "PRBS31_INV")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_PRBS31_INV;
            else if ( strcasecmp (builtInSetting, "TOGGLE")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_TOGGLE;
            else if ( strcasecmp (builtInSetting, "ALL_ONE")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_ALL_ONE;
            else if ( strcasecmp (builtInSetting, "ALL_ZERO")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_ALL_ZERO;
            else if ( strcasecmp (builtInSetting, "K28_5")  == 0 )
                Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_K28_5;
        }

        if ( (Dataset -> GetMode () != UTL_VOID) ||
             (Dataset -> GetMode () != "") ) {
            const char *ModeSetting = Dataset -> GetMode ();
            if ( strcasecmp (ModeSetting, "Acquire")  == 0 )
                Settings.Acquire = true;
            else if ( strcasecmp (ModeSetting, "Compare")  == 0 )
                Settings.Compare = true;
            else if ( strcasecmp (ModeSetting, "Mask")  == 0 )
                Settings.Mask = true;
        }

        SettingsUpdated = true;
    } // if (SettingsUpdated == false)
} // UTL_SERDES_DATASET_WAVELET::UpdateSerdesSettingStruct ()


StringS UTL_SERDES_DATASET_WAVELET::GetWaveletSettings (const bool AllSettings)
{
    char szSettings[512];
    const char *OnOff[] = {"OFF", "ON"};
    const char *cMode[] = {"OFF","ACQ","CMP","MASK"};
    int cModeIndex = 0;

    UTL_WAVEFORM* waveForm = GetWaveform();
    szSettings[0] = 0;

    if (AllSettings == false)
        return Dataset->GetSegmentInstruction();

    if (Settings.Compare)
        cModeIndex = 2;
    else if (Settings.Acquire)
        cModeIndex = 1;
    else if (Settings.Mask)
        cModeIndex = 3;
    else
        cModeIndex = 0;

    const char *modeSetting = Dataset->GetMode();
    if (strcasecmp (modeSetting, "Drive") == 0) {
        sprintf( szSettings, "RPT %d, JITTER %s, OOB %s",
                                Settings.Repeat,
                                OnOff[Settings.Jitter == true],
                                OnOff[Settings.OutOfBand == true] );
    }
    else  {
        sprintf( szSettings, "RPT %d, SUB %d, TRACK %s, CMODE %s, SYNC %s, MATCH1 %s, MATCH2 %s, MATCH3 %s, MATCH4 %s, EYEMASK %s",
                                Settings.Repeat, Settings.Subrate,
                                OnOff[Settings.Track == true],
                                cMode[cModeIndex],
                                OnOff[Settings.Sync == true],
                                OnOff[Settings.MatchIndex[0] == true],
                                OnOff[Settings.MatchIndex[1] == true],
                                OnOff[Settings.MatchIndex[2] == true],
                                OnOff[Settings.MatchIndex[3] == true],
                                OnOff[Settings.EyeMask == true] );
    }

    StringS waveletSettings(szSettings);

    return (waveletSettings);
} // UTL_SERDES_WAVELET::GetSettings (const bool AllSettings)


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a waveform name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a waveform and then dynamically casts that waveform to a UTL_SERDES_WAVEFORM pointer.  It also handles
// any errors in a common fashion so this code isn't repeated everywhere.  If the waveform name isn't
// found then a "Waveform not found" error is reported.  If the dynamic cast returns NULL, then
// this would indicate an internal error where someone is using a Non-Serdes waveform with the SERDES's
// waveform manager.
//-------------------------------------------------------------------------------------------------
UTL_SERDES_WAVEFORM* FindSerdesWaveform (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Waveform, bool ReportError)
{
    UTL_WAVEFORM* waveform = WaveformManager -> FindWaveform (Waveform);
    if (waveform != NULL) {
        UTL_SERDES_WAVEFORM* serdesWaveform = dynamic_cast<UTL_SERDES_WAVEFORM*>(waveform);
        if (serdesWaveform != NULL) {
            return (serdesWaveform);
        } // if (serdesWaveform != NULL)
    } // if (waveform != NULL)
    if (ReportError == true) {
        UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Serdes Waveform not found.", UTL_VOID, NO_SITES, StringS(Waveform), __FILE__, __LINE__);
    } // if (ReportError)
    return (NULL);
} // FindSerdesWaveform ()

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a sequence name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a sequence and then dynamically casts that sequence to a UTL_SERDES_SEQUENCE pointer.
// It also handles any errors in a common fashion so this code isn't repeated everywhere.
// If the sequence name isn't found then a "Sequence not found" error is reported.
// If the dynamic cast returns NULL, then this would indicate an internal error where someone is
// using a Non-Serdes sequence with the SERDES's waveform manager.
//-------------------------------------------------------------------------------------------------
UTL_SERDES_SEQUENCE* FindSerdesSequence (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Sequence, bool ReportError)
{
    UTL_SEQUENCE* sequencePtr = WaveformManager -> FindSequence (Sequence);
    if (sequencePtr != NULL) {
        UTL_SERDES_SEQUENCE* serdesSequence = dynamic_cast<UTL_SERDES_SEQUENCE*>(sequencePtr);
        if (serdesSequence != NULL) {
            return (serdesSequence);
        } // if (serdesSequence != NULL)
    } // if (sequencePtr != NULL)
    if (ReportError == true) {
        UTL_ReportError (UTL_ERR_OBJECT_NOT_FOUND, "Serdes Sequence not found.", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
    } // if (ReportError)
    return (NULL);
} // FindSerdesSequence ()

//-------------------------------------------------------------------------------------------------
// Helper function that looks up a dataset name with the UTL_WAVEFORM_MANAGER to get a pointer to
// a dataset and then dynamically casts that dataset to a UTL_SERDES_DATASET pointer.  It also handles
// any errors in a common fashion so this code isn't repeated everywhere.  If the dataset name isn't
// found then a "Dataset not found" error is reported.  If the dynamic cast returns NULL, then
// this would indicate an internal error where someone is using a Non-Serdes dataset with the SERDES's
// waveform manager.
//-------------------------------------------------------------------------------------------------
UTL_SERDES_DATASET* FindSerdesDataset (const UTL_WAVEFORM_MANAGER* WaveformManager, const StringS& Dataset, bool ReportError)
{
    UTL_WAVEFORM* waveform = WaveformManager -> FindWaveform (Dataset);
    if (waveform != NULL) {
        UTL_SERDES_DATASET* serdesDataset = dynamic_cast<UTL_SERDES_DATASET*>(waveform);
        if (serdesDataset != NULL) {
            return (serdesDataset);
        } // if (serdesDataset != NULL)
    } // if (waveform != NULL)
    if (ReportError == true) {
        UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Serdes Dataset not found.", UTL_VOID, NO_SITES, StringS(Dataset), __FILE__, __LINE__);
    } // if (ReportError)
    return (NULL);
} // FindSerdesDataset ()

//-------------------------------------------------------------------------------------------------

static void Tokenize(const string& str, vector<string>& tokens, const string& delimiters = " ")
{
    // Skip delimiters at beginning.
    string::size_type lastPos = str.find_first_not_of(delimiters, 0);
    // Find first "non-delimiter".
    string::size_type pos     = str.find_first_of(delimiters, lastPos);
    // Clear the tokens before filling it
    tokens.clear();

    while ((string::npos != pos) || (string::npos != lastPos)) {
        // Found a token, add it to the vector.
        tokens.push_back(str.substr(lastPos, pos - lastPos));
        // Skip delimiters.  Note the "not_of"
        lastPos = str.find_first_not_of(delimiters, pos);
        // Find next "non-delimiter"
        pos = str.find_first_of(delimiters, lastPos);
    } // while ((string::npos != pos) || ...)
} // Tokenize ()

//-------------------------------------------------------------------------------------------------
#include <string>

static bool ParseInstructionTypeError (const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
             const char *data,
             const char *Instructions,
             const bool ReportError)
{
    if (ReportError) {
        EV_String errorStr;
        if (InstructionType == UTL_SERDES_DATASET_INSTRUCTION)
            errorStr.sprintf ("Unsupported token '%s' detected. Supported Dataset Instructions are <SUB, OOB, TRACK, JITTER, SYNC, MATCH, LOOP, ENDLOOP>. Error detected while parsing instruction '%s'.", data, Instructions);
        else if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
            errorStr.sprintf ("Unsupported token '%s' detected. Supported Segment Instructions are <RPT, COUNT, INI, KA, SUB, OOB, TRACK, JITTER, CMODE, SYNC, MATCH, EYEMASK>. Error detected while parsing instruction '%s'.", data, Instructions);
        else
            errorStr.sprintf ("Unsupported token '%s' detected. Supported Sequence Instructions are <RPT, SUB, OOB, TRACK, JITTER, CMODE, SYNC, MATCH, EYEMASK>. Error detected while parsing instruction '%s'.", data, Instructions);
        UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return false;
}


static int ParseNumericOperand (const char *data)
{
    if (index( data, 'x') == NULL)
        return (atoi(data));
    else
        return (int) strtol(data, NULL, 16);
}

static bool ParseRPT( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for RPT. Valid operands for RPT is <integer>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    if (strcasecmp (data, "INF") == 0) {
        Settings.Repeat = 0;
    }
    else {
        Settings.Repeat = ParseNumericOperand (data);
        if (Settings.Repeat == 0 && InstructionType != UTL_SERDES_SEQUENCE_INSTRUCTION) {
            // Dataset instructions
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Valid operands for RPT is INF or 1-65535. Error detected while parsing instruction '%s'.", Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
        }
    }
    return true;
}  // ParseRPT

static bool ParseSUB( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for SUB. Valid operands for SUB is <integer>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    Settings.Subrate = ParseNumericOperand(data);
    return true;
}  // ParseSUB

static bool ParseOOB( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    Settings.OutOfBandDetected = true;
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for OOB. Valid operands for OOB are <ON, OFF>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    if (strcasecmp (data, "ON") == 0) {
        Settings.OutOfBand = true;
    }
    else if (strcasecmp (data, "OFF") == 0) {
        Settings.OutOfBand = false;
    }
    else {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid instruction operand '%s' found for OOB. Valid operands for OOB are <ON, OFF>. Error detected while parsing instruction '%s'.", data, Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    return true;
}  // ParseOOB

static bool ParseTRACK( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    Settings.TrackDetected = true;
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for TRACK. Valid operands for TRACK are <ON, OFF>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }

    if (strcasecmp (data, "ON") == 0) {
        Settings.Track = true;
    }
    else if (strcasecmp (data, "OFF") == 0) {
        Settings.Track = false;
    }
    else {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid instruction operand '%s' found for TRACK. Valid operands for TRACK are <ON, OFF>. Error detected while parsing instruction '%s'.", data, Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    return true;
}  // ParseTRACK

static bool ParseJITTER( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    Settings.JitterDetected = true;
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for JITTER. Valid operands for JITTER are <ON, OFF>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }

    if (strcasecmp (data, "ON") == 0) {
        Settings.Jitter = true;
    }
    else if (strcasecmp (data, "OFF") == 0) {
        Settings.Jitter = false;
    }
    else {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid instruction operand '%s' found for JITTER. Valid operands for JITTER are <ON, OFF>. Error detected while parsing instruction '%s'.", data, Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    return true;
}  // ParseJITTER

static bool ParseSYNC( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    Settings.SyncDetected = true;
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for SYNC. Valid operands for SYNC are <ON, OFF>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    if (strcasecmp (data, "ON") == 0) {
        Settings.Sync = true;
    }
    else if (strcasecmp (data, "OFF") == 0) {
        Settings.Sync = false;
    }
    else {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid instruction operand '%s' found for SYNC. Valid operands for SYNC are <ON, OFF>. Error detected while parsing instruction '%s'.", data, Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    return true;
}  // ParseSYNC

static bool ParseMATCH( int matchNum, const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    Settings.MatchDetected = true;
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for MATCH#n. Valid operands for MATCH#n are <ON, OFF>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    if ((matchNum >= 1) && (matchNum <= 4)) {
        if (strcasecmp (data, "ON") == 0) {
            Settings.ActiveMatchIndex = matchNum - 1;
            Settings.MatchIndex[matchNum - 1] = true;
        } // if (strcasecmp (data, "ON")
        else if (strcasecmp (data, "OFF") == 0) {
            Settings.MatchIndex[matchNum - 1] = false;
            if (Settings.ActiveMatchIndex == matchNum - 1)
                Settings.ActiveMatchIndex = -1; // MATCH# OFF
        } // if (strcasecmp (data, "OFF")
        else {
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Invalid instruction operand '%s' found for MATCH#n. Valid operands for MATCH#n are <ON, OFF>. Error detected while parsing instruction '%s'.", data, Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        } // else part of if (strcasecmp (data, "OFF")
    } // if ((matchNum >= 1) && (matchNum <= 4))
    else {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid match word index '%d'. Valid index for MATCH#n are <1, 2, 3, 4>. Error detected while parsing instruction '%s'.", matchNum, Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    } // else part of if ((matchNum >= 1) && (matchNum <= 4))
    return true;
}  // ParseMATCH

static bool ParseEYEMASK( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    Settings.EyeMaskDetected = true;
    if (data == NULL) {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Missing instruction operand for EYEMASK. Valid operands for EYEMASK are <ON, OFF>. Error detected while parsing instruction '%s'.", Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    if (strcasecmp (data, "ON") == 0) {
        Settings.EyeMask = true;
    }
    else if (strcasecmp (data, "OFF") == 0) {
        Settings.EyeMask = false;
    }
    else {
        if (ReportError) {
            EV_String errorStr;
            errorStr.sprintf ("Invalid instruction operand '%s' found for EYEMASK. Valid operands for EYEMASK are <ON, OFF>. Error detected while parsing instruction '%s'.", data, Instructions);
            UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return false;
    }
    return true;
}  // ParseEYEMASK

static bool ParseCMODE( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    if (InstructionType == UTL_SERDES_SEQUENCE_INSTRUCTION) {
        if (data == NULL) {
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Missing instruction operand for CMODE. Valid operands for CMODE are <ACQ, MASK>. Error detected while parsing instruction '%s'.", Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        }
        if (strcasecmp (data, "ACQ") == 0) {
            Settings.Acquire = true;
            Settings.Compare = false;
            Settings.Mask    = false;
        }
        else if (strcasecmp (data, "MASK") == 0) {
            Settings.Acquire = false;
            Settings.Compare = false;
            Settings.Mask    = true;
        }
        else {
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Invalid instruction operand '%s' found for CMODE. Valid operands for CMODE are <ACQ, MASK>. Error detected while parsing instruction '%s'.", data, Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        }
    } // if (InstructionType == UTL_SERDES_SEQUENCE_INSTRUCTION)
    else {
        return ParseInstructionTypeError(InstructionType, data, Instructions, ReportError);
    } // end of else
    return true;
}  // ParseCMODE

static bool ParseCOUNT( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION) {
        if (data == NULL) {
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Missing instruction operand for COUNT. Valid operands for COUNT is <decimal/hexadecimal (prefix of '0x')>. Error detected while parsing instruction '%s'.", Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        }
        // Determine if this is a hex value.
        int symbolTerminate = ParseNumericOperand (data);
        Settings.SymbolCount = symbolTerminate;
    } // if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
    else {
        return ParseInstructionTypeError(InstructionType, data, Instructions, ReportError);
    } // end of else
    return true;
}  // ParseCOUNT

static bool ParseINIT( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION) {
        if (data == NULL || (Settings.SeedValue = ParseNumericOperand(data)) == 0) {
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Missing or illegal operand for INIT. Valid operands for INIT is any non-zero value. Error detected while parsing instruction '%s'.", Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        }
    } // if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
    else {
        return ParseInstructionTypeError(InstructionType, data, Instructions, ReportError);
    } // end of else
    return true;
}  // ParseINIT

static bool ParseSYMBOLADDRESS( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    if (InstructionType == UTL_SERDES_DATASET_INSTRUCTION) {
        char symbolAddress[256];
        int i=0;
        for( ; data[i] != ':'; ++i)
            symbolAddress[i] = data[i];
        symbolAddress[i] = 0;
        // Todo :  check for mod 4  and for numeric only
        Settings.SymbolAddress = atoi(symbolAddress);
    } // if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
    else {
        return ParseInstructionTypeError(InstructionType, data, Instructions, ReportError);
    }
    return true;
}  // ParseSYMBOLADDRESS

static bool ParseLOOP( const char *data,
               SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    if (InstructionType == UTL_SERDES_DATASET_INSTRUCTION) {
        if (data == NULL) {
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Missing instruction operand for LOOP. Valid operands for LOOP is <decimal/hexadecimal (prefix of '0x')>. Error detected while parsing instruction '%s'.", Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        }
        Settings.LoopNumber = ParseNumericOperand(data);
    } // if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
    else {
        return ParseInstructionTypeError(InstructionType, data, Instructions, ReportError);
    } // end of else
    return true;
}  // ParseLOOP

static bool ParseENDLOOP( SerdesWaveletControlSettingsStruct& Settings,
                    const char *Instructions,
                    const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
                    const bool ReportError)
{
    if (InstructionType == UTL_SERDES_DATASET_INSTRUCTION) {
        Settings.EndLoop = 1;
    } // if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
    else {
        return ParseInstructionTypeError(InstructionType, "LOOP", Instructions, ReportError);
    } // end of else
    return true;
}  // ParseENDLOOP

static bool ParseKA( SerdesWaveletControlSettingsStruct& Settings,
               const char *Instructions,
               const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
               const bool ReportError)
{
    Settings.KeepAliveDetected = true;
    if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION) {
        // This instruction is to set the segment in to User Keep Alive.  That means that the Repeat count
        //   needs to be set to 0.
        if (Settings.Repeat > 1) {
            // User is trying to use the repeat count and set this segment into Keep Alive.
            if (ReportError) {
                EV_String errorStr;
                errorStr.sprintf ("Invalid instruction operand found for KA. Can not set KA if RPT greater than 1 is also specified. Error detected while parsing instruction '%s'.",  Instructions);
                UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
            }
            return false;
        }
        Settings.Repeat = 0;
        Settings.KeepAlive = true;
        } // if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
    else {
        return ParseInstructionTypeError(InstructionType, "KA", Instructions, ReportError);
    }
    return true;
}  // ParseKA

void SetWaveletSettingsDefaults( SerdesWaveletControlSettingsStruct& Settings )
{
    Settings.MatchWord = "";
    Settings.Repeat       = 1;
    Settings.Subrate      = 1;
    Settings.ActiveMatchIndex = -1;
    Settings.MatchIndex[0] = false;
    Settings.MatchIndex[1] = false;
    Settings.MatchIndex[2] = false;
    Settings.MatchIndex[3] = false;
    Settings.MatchDetected = false;
    Settings.Track = false;
    Settings.TrackDetected = false;
    Settings.OutOfBand = false;
    Settings.OutOfBandDetected = false;
    Settings.Sync = false;
    Settings.SyncDetected = false;
    Settings.Jitter = false;
    Settings.JitterDetected = false;
    Settings.Acquire =  false;
    Settings.Compare = false;
    Settings.Mask = false;
    Settings.EyeMask = false;
    Settings.EyeMaskDetected = false;
    Settings.BuiltIn = UTL_SERDES_BUILTIN_PATTERN_NONE;
    Settings.SymbolCount = -1;
    Settings.SeedValue = 1;
    Settings.KeepAlive = false;
    Settings.KeepAliveDetected = false;
    Settings.SymbolAddress = -1;
    Settings.LoopNumber = -1;
    Settings.EndLoop = -1;

}  // SetWaveletSettingsDefaults

// Parse Instructions and fill-up the Settings struct.
// Return: -1 - empty instruction buffer
//          0 - parsing error(s)
//        > 0 - number of tokens parsed
int ParseSerdesSegmentControlInstruction (StringS& Instructions,
                                           SerdesWaveletControlSettingsStruct& Settings,
                                           const UTL_SERDES_INSTRUCTION_TYPE& InstructionType,
                                           const bool ReportError)
{
    bool status = true;  // No errors during parsing

    // Flag is token is detected in this parse
    Settings.OutOfBandDetected = false;
    Settings.KeepAliveDetected = false;
    Settings.TrackDetected     = false;
    Settings.JitterDetected    = false;
    Settings.SyncDetected      = false;
    Settings.EyeMaskDetected   = false;
    Settings.MatchDetected     = false;

    std::string instructionString ((const char *)Instructions);
    vector<std::string> tokens;
    Tokenize (instructionString, tokens, " ,"); // Take space and comma as token separator

    int numTokens = tokens.size();
    if (numTokens == 0)
        return -1; // empty instruction set

    for (int ii = 0; ii < numTokens; ii++) {
        const char *tokens_ii_cstr = tokens[ii].c_str();
        const char *tokens_ii_plus_1_cstr = (ii < (numTokens - 1)) ? tokens[ii + 1].c_str() : NULL;
        ii++;

        if (index( tokens_ii_cstr, ':') != NULL) {
            ii--; // no operand to process
            status = ParseSYMBOLADDRESS (tokens_ii_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        }
        else if (strcasecmp (tokens_ii_cstr, "RPT") == 0) {
            status = ParseRPT (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // if (strcasecmp (tokens_ii_cstr, "RPT") == 0)
        else if (strcasecmp (tokens_ii_cstr, "SUB") == 0) {
            status = ParseSUB (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "SUB") == 0)
        else if (strcasecmp (tokens_ii_cstr, "OOB") == 0) {
            status = ParseOOB (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "OOB") == 0)
        else if (strcasecmp (tokens_ii_cstr, "TRACK") == 0) {
            status = ParseTRACK (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "TRACK") == 0)
        else if (strcasecmp (tokens_ii_cstr, "JITTER") == 0) {
            status = ParseJITTER (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "JITTER") == 0)
        else if (strcasecmp (tokens_ii_cstr, "SYNC") == 0) {
            status = ParseSYNC (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "SYNC") == 0)
        else if (strncasecmp (tokens_ii_cstr, "MATCH", 5) == 0) {
                int numLength = strlen(tokens_ii_cstr) - 5;
            if (numLength > 0)
                status = ParseMATCH (atoi(&tokens_ii_cstr[5]), tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
            else {
                if (ReportError) {
                    EV_String errorStr;
                    errorStr.sprintf ("Incomplete instruction operand '%s' found for MATCH#n. Need to identify the match key by number. Example of valid instruction is <MATCH1 ON, MATCH3 OFF>. Error detected while parsing instruction '%s'.", tokens_ii_cstr, (const char *)Instructions);
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
                return false;
            } // else part of if (numLength > 0)
        } // if (strncasecmp (tokens_ii_cstr, "MATCH", 5) == 0)
        else if (strcasecmp (tokens_ii_cstr, "EYEMASK") == 0) {
            status = ParseEYEMASK (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "EYEMASK") == 0)
        else if (strcasecmp (tokens_ii_cstr, "CMODE") == 0) {
            status = ParseCMODE (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "CMODE") == 0)
        else if (strcasecmp (tokens_ii_cstr, "COUNT") == 0) {
            status = ParseCOUNT (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "COUNT") == 0)
        else if (strcasecmp (tokens_ii_cstr, "INIT") == 0) {
            status = ParseINIT (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "INIT") == 0)
        else if (strcasecmp (tokens_ii_cstr, "LOOP") == 0) {
            status = ParseLOOP (tokens_ii_plus_1_cstr, Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "INIT") == 0)
        else if (strcasecmp (tokens_ii_cstr, "ENDLOOP") == 0) {
            ii--; // no operand to process
            status = ParseENDLOOP (Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "INIT") == 0)
        else if (strcasecmp (tokens_ii_cstr, "KA") == 0) {
            ii--; // no operand to process
            status = ParseKA (Settings, (const char *)Instructions, InstructionType, ReportError);
        } // else if (strcasecmp (tokens_ii_cstr, "KA") == 0)
        else {
            ii--; // no operand to process
            if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION) {
                if (ReportError) {
                    EV_String errorStr;
                    errorStr.sprintf ("Unsupported token '%s' detected. Supported instructions are <RPT, SUB, OOB, TRACK, JITTER, SYNC, MATCH, EYEMASK, COUNT, INIT, KA>. Error detected while parsing instruction '%s'.", tokens_ii_cstr, (const char *)Instructions);
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
                status = false;
            } // if (InstructionType == UTL_SERDES_SEGMENT_INSTRUCTION)
            else {
                if (ReportError) {
                    EV_String errorStr;
                    errorStr.sprintf ("Unsupported token '%s' detected. Supported instructions are <RPT, SUB, OOB, TRACK, JITTER, CMODE, SYNC, MATCH, EYEMASK>. Error detected while parsing instruction '%s'.", tokens_ii_cstr, (const char *)Instructions);
                    UTL_ReportError (UTL_ERR_INVALID_SETUP, errorStr.getString (), UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                }
                status = false;
            } // else
        } // else
    } // for (int ii = 0; ...)

    if (status) {
        return numTokens;       // no errors
    }
    else
        return 0;      // got errors
} // ParseSerdesSegmentControlInstruction ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGITAL_WAVEFORM
//----------------------------------------------------------------------------------------------------------------------------------------------------
UTL_DIGITAL_WAVEFORM::UTL_DIGITAL_WAVEFORM(int domainIdx,
					   int sliceIdx,
					   int dataRatio,
					   const char* name,
					   const PinML& pins,
					   UTL_WAVEFORM_TYPE type,
					   const StringS &digitalPatRef,
					   const UnsignedS &wordCount,
					   const UnsignedS &wordSize,
					   const WordOrientationS &orientation)
    :UTL_WAVEFORM(name, pins, type),
     DomainIdx(domainIdx),
     SliceIdx(sliceIdx),
     DataRatio(dataRatio),
     DigitalPatRef(digitalPatRef),
     WordCount(wordCount),
     WordSize(wordSize),
     Orientation(orientation)
{
}

bool UTL_DIGITAL_WAVEFORM::IsPatRefInList(const std::vector<StringS> &refNameList)
{
    unsigned long listSize = refNameList.size();

    StringS thisRefName = (DigitalPatRef == UTL_VOID)?(StringS)GetName():DigitalPatRef;
    
    // compose error meaasge in case it is needed later
    std::stringstream msg_1;
    msg_1 << "Can not find DSP reference \"" << thisRefName << "\" for waveform \"" << GetName() 
	<< "\" in the pattern burst. List of DSP reference(s) in the pattern burst:";

    // for each Ref name
    for (int i = 0; i < listSize; i++) 
    {
	if(thisRefName == refNameList[i]) {

		return true;
	}
	msg_1 << " \"" << refNameList[i] << "\"";
    }
    // error, can not find started DSP waveform in the pattern
    UTL_ReportError(UTL_ERR_INVALID_SETUP, 
		    msg_1.str().c_str(),
		    NO_SITES, 
		    UTL_VOID,
		    __FILE__, 
		    __LINE__);
    return false;
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGITAL_SEND_WAVEFORM
//----------------------------------------------------------------------------------------------------------------------------------------------------
    UTL_DIGITAL_SEND_WAVEFORM::UTL_DIGITAL_SEND_WAVEFORM(int domainIdx,
						     int sliceIdx,
						     int dataRatio,
						     const char* name,
						     const PinML& pins,
						     UTL_WAVEFORM_TYPE type,
						     const DigitalSendTypeS &digitalSendType,
						     bool regSendType,
						     const StringS &digitalPatRef,
						     const StringS &groupName,
						     const UnsignedS &wordCount,
						     const UnsignedS &wordSize,
						     const WordOrientationS &orientation)
	:UTL_DIGITAL_WAVEFORM(domainIdx, sliceIdx, dataRatio, name, pins, type, digitalPatRef, wordCount, wordSize, orientation),
     DigitalSendType(digitalSendType),
     RegSendType(regSendType),
     DigitalSendGroupName(groupName),
     DigitalSendGroup(NULL),
     IsLoaded(false)
{
}

void UTL_DIGITAL_SEND_WAVEFORM::Print(std::ostream &strm)
{
    strm << "UTL_DIGITAL_SEND_WAVEFORM {"
         << "\nName: "               << GetName ()
         << "\nPins: "             << GetPins ().GetText ()
         << "\nType: "             << (int)GetType ()
         << "\nDigitalSendType: "  << GetDigitalSendType ()
         << "\nDigitalPatRef: "    << GetDigitalPatRef ()
	 << "\nGroupName: "        << GetDigitalSendGroupName ()
         << "\nWordCount: "        << GetWordCount ()
	 << "\nWordSize: "         << GetWordSize ()
         << "\nOrientation: "      << GetOrientation ()
         << " \n} UTL_DIGITAL_SEND_WAVEFORM\n";
}
//----------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGITAL_SEND_GROUPP
//----------------------------------------------------------------------------------------------------------------------------------------------------

UTL_DIGITAL_SEND_GROUP::UTL_DIGITAL_SEND_GROUP(const StringS &name)
    : Name(name)
{
}

UTL_DIGITAL_SEND_GROUP::~UTL_DIGITAL_SEND_GROUP()
{
    DigitalSends.clear();
}

// get all the pins from sends in the group
const PinML UTL_DIGITAL_SEND_GROUP::GetPins()
{
    PinML pins;
    for (UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin(); sItr !=DigitalSends.end(); ++sItr) {
	pins += (*sItr)->GetPins();
    }
    return pins;
}

void UTL_DIGITAL_SEND_GROUP::AddDigitalSend(UTL_DIGITAL_SEND_WAVEFORM *send)
{
    DigitalSends.push_back(send);
}

void UTL_DIGITAL_SEND_GROUP::RemoveDigitalSend(const UTL_DIGITAL_SEND_WAVEFORM *send)
{
    for (UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin(); sItr !=DigitalSends.end(); ++sItr) {
	if((*sItr) == send) {
	    DigitalSends.erase(sItr);
	    return;
	}
    }
    // so, it's possible and OK to have an empty group
}

bool UTL_DIGITAL_SEND_GROUP::OverlapWithExistingPins(const StringS &name, const PinML& pins)
{
    for(UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin(); sItr !=DigitalSends.end(); ++sItr) {
	UTL_DIGITAL_SEND_WAVEFORM *send = (*sItr);

	// OR together all the pins
	if(pins.HasIntersection(send->GetPins())) {
	    // error
	    std::stringstream msg;
	    msg << "DSP Send " << name << " has overlaping pin(s) with other send(s) in the same group, " 
		<< send->GetName() << ".";
	    UTL_ReportError(UTL_ERR_INVALID_SETUP, 
			    msg.str().c_str(),
			    NO_SITES, 
			    UTL_VOID,
			    __FILE__, 
			    __LINE__);
	    return true;
	}
    }
    return false;
}

bool UTL_DIGITAL_SEND_GROUP::GetIsLoaded()
{
    UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin();
    for(; sItr !=DigitalSends.end(); ++sItr)
    {
	if(!(*sItr)->GetIsLoaded())
	{
	    return false;
	}
    }
    return true;
}

void UTL_DIGITAL_SEND_GROUP::ClearIsLoaded()
{
    UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin();
    for(; sItr !=DigitalSends.end(); ++sItr)
    {
	(*sItr)->SetIsLoaded(false);
    }
}

bool UTL_DIGITAL_SEND_GROUP::GetRegSendType()
{
    UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin();
    for(; sItr !=DigitalSends.end(); ++sItr)
    {
	return (*sItr)->GetRegSendType();
    }
    return false;
}

int UTL_DIGITAL_SEND_GROUP::GetDomainIdx()
{
    UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin();
    for(; sItr !=DigitalSends.end(); ++sItr)
    {
	return (*sItr)->GetDomainIdx();
    }
    return 0;
}

const UTL_DIGITAL_SEND_WAVEFORM * UTL_DIGITAL_SEND_GROUP::GetFirstLoadedSend()
{
    UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin();
    for(; sItr !=DigitalSends.end(); ++sItr)
    {
	UTL_DIGITAL_SEND_WAVEFORM *send = (*sItr);

	if((*sItr)->GetIsLoaded())
	{
	    return (*sItr);
	}
    }
    return NULL;
}

bool UTL_DIGITAL_SEND_GROUP::IsPatRefInList(const std::vector<StringS> &refNameList)
{
    for(UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin(); sItr !=DigitalSends.end(); ++sItr) {
	UTL_DIGITAL_SEND_WAVEFORM *send = (*sItr);
	if(!send->IsPatRefInList(refNameList)) {
	    return false;
	}
    }
    return true;
}

const UTL_DIGITAL_SEND_WAVEFORM * UTL_DIGITAL_SEND_GROUP::GetFirstSend(UTL_DIGITAL_SEND_LIST::iterator &sItr)
{
    sItr = DigitalSends.begin();
    return(GetNextSend(sItr));
}

const UTL_DIGITAL_SEND_WAVEFORM * UTL_DIGITAL_SEND_GROUP::GetNextSend(UTL_DIGITAL_SEND_LIST::iterator &sItr)
{
    if (sItr !=DigitalSends.end())
    {
	UTL_DIGITAL_SEND_WAVEFORM *send = (*sItr);
	sItr++;
	return send;
    }
    return NULL;
}

const UTL_DIGITAL_SEND_WAVEFORM * UTL_DIGITAL_SEND_GROUP::GetDigitalSend(unsigned int index)
{
    if(index < DigitalSends.size())
    {
	return DigitalSends[index];
    }
    return NULL;
}

void UTL_DIGITAL_SEND_GROUP::Print(std::ostream &strm)
{
    strm << "\nUTL_DIGITAL_SEND_GROUP { \n";
    for (UTL_DIGITAL_SEND_LIST::iterator sItr = DigitalSends.begin(); sItr !=DigitalSends.end(); ++sItr) {
	(*sItr)->Print();
    }
    strm << "} UTL_DIGITAL_SEND_GROUP\n\n";
}
//----------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGITAL_CAPTURE_WAVEFORM
//----------------------------------------------------------------------------------------------------------------------------------------------------
    UTL_DIGITAL_CAPTURE_WAVEFORM::UTL_DIGITAL_CAPTURE_WAVEFORM(int domainIdx,
							   int sliceIdx,
							   int dataRatio,
							   const char* name,
							   const PinML& pins,
							   UTL_WAVEFORM_TYPE type,
							   const DigitalCaptureTypeS &digital_capture_type,
							   const StringS &digitalPatRef,
							   const UnsignedS &wordCount,
							   const UnsignedS &wordSize,
							   const WordOrientationS &orientation)
	:UTL_DIGITAL_WAVEFORM(domainIdx, sliceIdx, dataRatio, name, pins, type, digitalPatRef, wordCount, wordSize, orientation),
     DigitalCaptureType(digital_capture_type)
{
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGITAL_SEND_WAVEFORM_MANAGER
//----------------------------------------------------------------------------------------------------------------------------------------------------

UTL_DIGITAL_SEND_WAVEFORM_MANAGER::UTL_DIGITAL_SEND_WAVEFORM_MANAGER():
    StartedDSPSends(),
    ActiveDSPSends(),
    StartedRegSend(),
    ActiveRegSend()
{
}

UTL_DIGITAL_SEND_WAVEFORM_MANAGER::~UTL_DIGITAL_SEND_WAVEFORM_MANAGER()
{
    RemoveAllDigitalSends();
}


map<int, UTL_DIGITAL_SEND_WAVEFORM_MANAGER *> &UTL_DIGITAL_SEND_WAVEFORM_MANAGER::Instances()
{
	// Pointers to DIGITAL SEND instances of waveform manager

	static map<int, UTL_DIGITAL_SEND_WAVEFORM_MANAGER *> *instance = new map<int, UTL_DIGITAL_SEND_WAVEFORM_MANAGER *>;

	return *instance;
}


UTL_DIGITAL_SEND_WAVEFORM_MANAGER* UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()
{
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();

    if(namespaceID == UTLBaseWrapper::InvalidID) {
	UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace or PatternSetup was found while attempting to call a DSP Send API.");
    }

    UTL_DIGITAL_SEND_WAVEFORM_MANAGER* digitalSendManager = Instances()[namespaceID];

    if (digitalSendManager == NULL)
    {
	digitalSendManager = new UTL_DIGITAL_SEND_WAVEFORM_MANAGER();
	Instances()[namespaceID] = digitalSendManager;
    }

    //digitalSendManager->Print();

    return digitalSendManager;
}

UTL_DIGITAL_SEND_WAVEFORM* UTL_DIGITAL_SEND_WAVEFORM_MANAGER::FindDigitalSendWaveform (const StringS& Waveform, bool ReportError)
{
    UTL_WAVEFORM* waveform = FindWaveform (Waveform);
    if (waveform != NULL) {
	UTL_DIGITAL_SEND_WAVEFORM* digitalSendWaveform = dynamic_cast<UTL_DIGITAL_SEND_WAVEFORM*>(waveform);
	if (digitalSendWaveform != NULL) {
	    return (digitalSendWaveform);
	} // if (digitalSendWaveform != NULL)
    } // if (waveform != NULL)
    if (ReportError == true) {
	unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
	if(namespaceID == UTLBaseWrapper::InvalidID) {
	    // this should not happen, because UTL_DIGITAL_SEND_WAVEFORM_MANAGER object is in a namespace
	    UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to find a send waveform");
	}
	else {
	    UTLPatternNamespaceSupport ns(namespaceID);
	    std::stringstream msg;
	    msg << "Can't find digital send \""<< Waveform << "\" in current pattern Namespace. Current PatternSetup is \""
		<< UTLDigitalSetupSupport(UTLTestProgSupport::GetActiveDigitalID()).GetName()
		<< "\", Namespace is \"" << ns.GetName() << "\".";
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			    msg.str().c_str(),
			    NO_SITES, 
			    Waveform, 
			    __FILE__, 
			    __LINE__);
	}
    } // if (ReportError)
    return (NULL);
} // FindDigitalSendWaveform ()


void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::AddDigitalSendGroup(UTL_DIGITAL_SEND_GROUP *group)
{
    // Check for null group parameter
    if (group == NULL)
    {
	UTL_ReportError(UTL_ERR_INTERNAL, "Null group pointer.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	return;
    }

    // add new group
    DigitalSendGroups.insert(std::make_pair((const char *)(group->GetName()), group));
}

UTL_DIGITAL_SEND_GROUP* UTL_DIGITAL_SEND_WAVEFORM_MANAGER::FindDigitalSendGroup (const StringS &groupName, bool ReportError)
{
    UTL_CONST_DIGITAL_SEND_GROUP_ITERATOR iter = DigitalSendGroups.find((const char *)groupName);
    UTL_DIGITAL_SEND_GROUP* group = (iter != DigitalSendGroups.end()) ? iter->second : NULL;
    if (group != NULL) {
	return group;
    }
    if (ReportError == true) {
	UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "DigitalSend Group not found.", UTL_VOID, NO_SITES, StringS(groupName), __FILE__, __LINE__);
    }
    return (NULL);
}

void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::AddDigitalSend(UTL_DIGITAL_SEND_WAVEFORM *send)
{
    Add(send);

    const StringS& groupName = send->GetDigitalSendGroupName();
    if (groupName != UTL_VOID) {
	UTL_DIGITAL_SEND_GROUP * group = FindDigitalSendGroup(groupName,false);
	if(!group) {
	    group = new UTL_DIGITAL_SEND_GROUP(groupName);
	    AddDigitalSendGroup(group);
	}
	group->AddDigitalSend(send);
	send->SetDigitalSendGroup(group);
    }
}

void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::RemoveDigitalSend(UTL_DIGITAL_SEND_WAVEFORM *send)
{
    UTL_DIGITAL_SEND_GROUP *group = send->GetDigitalSendGroup();

    if (group) {
        group->RemoveDigitalSend(send);
    }

    int DomainIdx = send->GetDomainIdx();
    if (send->GetRegSendType()) {
        if (send == StartedRegSend[DomainIdx]) {
            StartedRegSend[DomainIdx] = NULL;
        }
        if (send == ActiveRegSend[DomainIdx]) {
            ActiveRegSend[DomainIdx] = NULL;
        }
    }
    else {
        std::vector<UTL_DIGITAL_SEND_WAVEFORM *>& startedDSPSends = StartedDSPSends[DomainIdx];
        for (std::vector<UTL_DIGITAL_SEND_WAVEFORM *>::iterator itr = startedDSPSends.begin(); itr != startedDSPSends.end(); ++itr)
        {
            if ((*itr == send) || ((group!= NULL) && ((*itr)->GetDigitalSendGroup() == group)))
            {
                startedDSPSends.clear(); // clear the whole list, because the place of sends on the list maps to SELECT number
                break;
            }
        }

        std::vector<UTL_DIGITAL_SEND_WAVEFORM *>& activeDSPSends = ActiveDSPSends[DomainIdx];
        for (std::vector<UTL_DIGITAL_SEND_WAVEFORM *>::iterator itr = activeDSPSends.begin(); itr != activeDSPSends.end(); ++itr)
        {
            if ((*itr == send) || ((group!= NULL) && ((*itr)->GetDigitalSendGroup() == group)))
            {
                activeDSPSends.clear(); // clear the whole list, because the place of sends on the list maps to SELECT number
                break;
            }
        }
    }

    Delete(send);
}

void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::RemoveAllDigitalSends()
{
    UTL_DIGITAL_SEND_GROUP_ITERATOR groupIter;

    while ((groupIter = DigitalSendGroups.begin()) != DigitalSendGroups.end())
    {
	UTL_DIGITAL_SEND_GROUP* group = groupIter->second;
	DigitalSendGroups.erase(groupIter);
        delete (group);
    }
    DigitalSendGroups.clear();

    DeleteAllWaveforms();

    // clear started sends and active sends
    InitializeCache();
}

// set started DSP send, will always be successful
void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::SetStartedDSPSends(const StringS1D &names)
{
    // assume all the sends are from the same domain. Check should have been done in digital.cpp
    if(names.GetSize() < 1) {
	return;
    }

    UTL_DIGITAL_SEND_WAVEFORM* waveform = FindDigitalSendWaveform(names[0], true);
    if (!waveform) {
	return;
    }

    int DomainIdx = waveform->GetDomainIdx();
    StartedDSPSends[DomainIdx].clear();

    UTL_DIGITAL_SEND_LIST& sends = StartedDSPSends[DomainIdx];
    for (int i = 0; i < names.GetSize(); i++) {
	UTL_DIGITAL_SEND_WAVEFORM* waveform = FindDigitalSendWaveform(names[i], true);
	if (waveform) {
	    sends.push_back(waveform);
	}
    }
}

// set started register send, will always be successful
void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::SetStartedRegSend(const StringS &name)
{
	UTL_DIGITAL_SEND_WAVEFORM* waveform = FindDigitalSendWaveform(name, true);
    StartedRegSend[waveform->GetDomainIdx()] = waveform;
}

// cross check between the sendrefs in the PatternBurst and the started DSP sends
bool UTL_DIGITAL_SEND_WAVEFORM_MANAGER::ValidateAndActivateStartedDSPSends(const std::vector<StringS> &refNameList)
{
	for (std::map<int, UTL_DIGITAL_SEND_LIST>::iterator itr = StartedDSPSends.begin(); itr != StartedDSPSends.end(); ++itr) {
		UTL_DIGITAL_SEND_LIST& sends = itr->second;

		for (UTL_DIGITAL_SEND_LIST::iterator itr = sends.begin(); itr != sends.end(); ++itr) {
			UTL_DIGITAL_SEND_WAVEFORM *send = (*itr);
			if (send)
			{
				UTL_DIGITAL_SEND_GROUP *group = send->GetDigitalSendGroup();
				if (group) {
					if (!group->IsPatRefInList(refNameList)) {
						sends.clear();
						return false;
					}
				}
				else {
					if (!send->IsPatRefInList(refNameList)) {
						sends.clear();
						return false;
					}
				}
			}
		}
	}
	// clear _startedSend so that it will not affected next execution.
	ActiveDSPSends = StartedDSPSends;
	ClearStartedDSPSends();

	return true;
}

// cross check between the sendrefs in the PatternBurst and the started register send
bool UTL_DIGITAL_SEND_WAVEFORM_MANAGER::ValidateAndActivateStartedRegSend(const std::vector<StringS> &refNameList)
{
    if (!UTL_DRIVER_MANAGER::isSimulator()) {
        for (std::map<int, UTL_DIGITAL_SEND_WAVEFORM*>::iterator itr = StartedRegSend.begin(); itr != StartedRegSend.end(); ++itr) {
            UTL_DIGITAL_SEND_WAVEFORM* send = itr->second;
            if (send) {
                UTL_DIGITAL_SEND_GROUP *group = send->GetDigitalSendGroup();
                if (group) {
                    if (!group->IsPatRefInList(refNameList)) {
                        itr->second = NULL;
                        return false;
                    }
                }
                else {
                    if (!itr->second->IsPatRefInList(refNameList)) {
                        itr->second = NULL;
                        return false;
                    }
                }
            }
        }
    }
    // clear _startedSend so that it will not affected next execution.
    ActiveRegSend = StartedRegSend;
    ClearStartedRegSend();
    return true;
}

void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::InitializeCache()
{
    ClearStartedDSPSends();
    ClearActiveDSPSends();
    ClearStartedRegSend();
    ClearActiveRegSend();
}

void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::InitializeCacheForAllInstances()
{
    for(std::map<int, UTL_DIGITAL_SEND_WAVEFORM_MANAGER *>::iterator iter = Instances().begin(); iter != Instances().end(); ++iter)
    {
	UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = iter->second;
	if(digitalSendManager) {
	    digitalSendManager->InitializeCache();
	}
    }
}

void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::DeleteAllInstances()
{
    for(std::map<int, UTL_DIGITAL_SEND_WAVEFORM_MANAGER *>::iterator iter = Instances().begin(); iter != Instances().end(); ++iter)
    {
	UTL_DIGITAL_SEND_WAVEFORM_MANAGER *digitalSendManager = iter->second;
	delete digitalSendManager;
    }
    Instances().clear();
}


void UTL_DIGITAL_SEND_WAVEFORM_MANAGER::Print (std::ostream &strm)
{
    strm << "\n\nUTL_DIGITAL_SEND_WAVEFORM_MANAGER { \n";
    UTL_CONST_WAVEFORM_MAP_ITERATOR iwave;
    UTL_WAVEFORM* waveform = GetFirstWaveform(iwave);
    while (waveform)
    {
	UTL_DIGITAL_SEND_WAVEFORM* digitalSendWaveform = dynamic_cast<UTL_DIGITAL_SEND_WAVEFORM*>(waveform);
	digitalSendWaveform->Print();
	waveform = GetNextWaveform(iwave);
    }

    UTL_CONST_DIGITAL_SEND_GROUP_ITERATOR groupIter;
    for(groupIter = DigitalSendGroups.begin(); groupIter != DigitalSendGroups.end(); groupIter++)
    {
	UTL_DIGITAL_SEND_GROUP* group = groupIter->second;
	group->Print();
    }
    strm << "} UTL_DIGITAL_SEND_WAVEFORM_MANAGER \n\n\n";
    // needs to print out StartedDSPSends and ActiveDSPSends too
} // UTL_DIGITAL_SEND_WAVEFORM_MANAGER::::Print ()

//----------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER
//----------------------------------------------------------------------------------------------------------------------------------------------------

UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER():
    StartedDigitalCaptures(),
    ActiveDigitalCaptures()
{
}

UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::~UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER()
{
    RemoveAllDigitalCaptures();
}


map<int, UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *> &UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::Instances()
{
	// Pointers to DIGITAL CAPTURE instances of waveform manager
	//
	static map<int, UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *> *instance = new map<int, UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *>;

	return *instance;
}


/// Returns the instance of the digital capture waveform manager.
UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER* UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()
{
    int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
    if(namespaceID == UTLBaseWrapper::InvalidID) {
	UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace or PatternSetup was found while attempting to call a DSP Capture API.");
    }

    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER* digitalCaptureManager = Instances()[namespaceID];

    if (digitalCaptureManager == NULL)
    {
	digitalCaptureManager = new UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER();
	Instances()[namespaceID] = digitalCaptureManager;
    }

    //digitalCaptureManager->Print();

    return digitalCaptureManager;
}


UTL_DIGITAL_CAPTURE_WAVEFORM* UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::FindDigitalCaptureWaveform (const StringS& Waveform, bool ReportError)
{
    UTL_WAVEFORM* waveform = FindWaveform (Waveform);
    if (waveform != NULL) {
	UTL_DIGITAL_CAPTURE_WAVEFORM* digitalCaptureWaveform = dynamic_cast<UTL_DIGITAL_CAPTURE_WAVEFORM*>(waveform);
	if (digitalCaptureWaveform != NULL) {
	    return (digitalCaptureWaveform);
	} // if (digitalCaptureWaveform != NULL)
    } // if (waveform != NULL)
    if (ReportError == true) {
	unsigned int namespaceID = UTLTestProgSupport::GetActiveNamespaceID();
	if(namespaceID == UTLBaseWrapper::InvalidID) {
	    // this should not happen, because UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER object is in a namespace
	    UTL_ReportError (UTL_ERR_INVALID_CONTEXT, "No active pattern Namespace was found while attempting to find a capture waveform");
	}
	else {
	    UTLPatternNamespaceSupport ns(namespaceID);
	    std::stringstream msg;
	    msg << "Can't find digital capture \""<< Waveform << "\" in current pattern Namespace. Current PatternSetup is \""
		<< UTLDigitalSetupSupport(UTLTestProgSupport::GetActiveDigitalID()).GetName()
		<< "\", Namespace is \"" << ns.GetName() << "\".";
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			    msg.str().c_str(),
			    NO_SITES, 
			    Waveform, 
			    __FILE__, 
			    __LINE__);
	}
    } // if (ReportError)
    return (NULL);
}

void UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::RemoveDigitalCapture(UTL_DIGITAL_CAPTURE_WAVEFORM *capture)
{
    std::vector<UTL_DIGITAL_CAPTURE_WAVEFORM *>& startedDigitalCaptures = StartedDigitalCaptures[capture->GetDomainIdx()];

	for (std::vector<UTL_DIGITAL_CAPTURE_WAVEFORM *>::iterator itr = startedDigitalCaptures.begin(); itr != startedDigitalCaptures.end(); ++itr)
	{

		if (*itr == capture)
		{
			startedDigitalCaptures.erase(itr);
			break;
		}
	}

    std::vector<UTL_DIGITAL_CAPTURE_WAVEFORM *>& activeDigitalCaptures = ActiveDigitalCaptures[capture->GetDomainIdx()];
	for (std::vector<UTL_DIGITAL_CAPTURE_WAVEFORM *>::iterator itr = activeDigitalCaptures.begin(); itr != activeDigitalCaptures.end(); ++itr)
	{
		if (*itr == capture)
		{
			activeDigitalCaptures.erase(itr);
			break;
		}
	}

	Delete(capture);
}

void UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::RemoveAllDigitalCaptures()
{
    DeleteAllWaveforms();

    // clear started captures and active captures
    InitializeCache();
}

// set started captures
void UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::SetStartedDigitalCaptures(const StringS1D &names)
{
    // assume all the captures are from the same domain. Check should have been done in digital.cpp
    if(names.GetSize() < 1) {
	return;
    }

    UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = FindDigitalCaptureWaveform(names[0], true);
    if (!waveform) {
	return;
    }

    int DomainIdx = waveform->GetDomainIdx();
    StartedDigitalCaptures[DomainIdx].clear();
    UTL_DIGITAL_CAPTURE_LIST& captures = StartedDigitalCaptures[DomainIdx];

    for (int i = 0; i < names.GetSize(); i++) {
	UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = FindDigitalCaptureWaveform(names[i], true);
	if (waveform) {
	    captures.push_back(waveform);
	}
    }
}

// Is this capture active?
bool UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::DigitalCaptureActive(const UTL_DIGITAL_CAPTURE_WAVEFORM *capture)
{
	UTL_DIGITAL_CAPTURE_LIST& captures = ActiveDigitalCaptures[capture->GetDomainIdx()];
	for (UTL_DIGITAL_CAPTURE_LIST::iterator itr = captures.begin(); itr != captures.end(); ++itr) {
		if (*itr == capture) {
			return true;
		}
	}

	return false;
}

// cross check between the capturerefs in the PatternBurst and the started DIGITAL captures
bool UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::ValidateAndActivateStartedCaptures(const std::vector<StringS> &refNameList)
{
    if (!UTL_DRIVER_MANAGER::isSimulator())  {
        for (std::map<int, UTL_DIGITAL_CAPTURE_LIST>::iterator iter = StartedDigitalCaptures.begin(); iter != StartedDigitalCaptures.end(); ++iter) {

            UTL_DIGITAL_CAPTURE_LIST& captures = iter->second;

            for (UTL_DIGITAL_CAPTURE_LIST::iterator itr = captures.begin(); itr != captures.end(); ++itr)
            {
                UTL_DIGITAL_CAPTURE_WAVEFORM *capture = (*itr);

                if (!capture->IsPatRefInList(refNameList))
                {
                    ClearStartedDigitalCaptures();
                    return false;
                }
            }
        }
    }
    // clear _startedCapture so that it will not affected next execution.
    ActiveDigitalCaptures = StartedDigitalCaptures;
    ClearStartedDigitalCaptures();

    return true;
}

// set _startedCapture and _activeCapture to NULL, currently called at Start of Test
void UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::InitializeCache()
{
    ClearStartedDigitalCaptures();
    ClearActiveDigitalCaptures();
}


void UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::InitializeCacheForAllInstances()
{
    for(std::map<int, UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *>::iterator iter = Instances().begin(); iter != Instances().end(); ++iter)
    {
	UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = iter->second;
	if(digitalCaptureManager) {
	    digitalCaptureManager->InitializeCache();
	}
    }
}
void UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::DeleteAllInstances()
{
    for(std::map<int, UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *>::iterator iter = Instances().begin(); iter != Instances().end(); ++iter)
    {
	UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *digitalCaptureManager = iter->second;
	delete digitalCaptureManager;
    }
    Instances().clear();
}

//----------------------------------------------------------------------------------------------------------------------------------------------------
// RF specific classes

// Stores Papr for a rf source waveform and pinML
UTL_RF_WAVEFORM::UTL_RF_WAVEFORM(char const *name, PinML const &pins, FloatM const &papr) :
    UTL_WAVEFORM(name, pins, UTL_WAVEFORM_TYPE_ARBITRARY), // UTL_WAVEFORM_TYPE is not used for RF waveform
    Papr(papr),
    SelectedModulationMode(UTL_VOID), SelectedTone(UTL_VOID)
{
}

void UTL_RF_WAVEFORM::SetSelection(RFModulationModeS const &ModulationMode, RFToneS const &Tone)
{
    SelectedModulationMode = ModulationMode;
    SelectedTone = Tone;
}

void UTL_RF_WAVEFORM::ClearSelection()
{
    SelectedModulationMode = UTL_VOID;
    SelectedTone = UTL_VOID;
}

UTL_RF_WAVEFORM_MANAGER *UTL_RF_WAVEFORM_MANAGER::GetInstance()
{
    if (!RFInstance)
        RFInstance = new UTL_RF_WAVEFORM_MANAGER();
    return RFInstance;
}

UTL_RF_WAVEFORM_MANAGER::UTL_RF_WAVEFORM_MANAGER() :
    UTL_WAVEFORM_MANAGER(),
    capabilities(CAPABILITY_NONE)
{
}

UTL_RF_WAVEFORM_MANAGER::~UTL_RF_WAVEFORM_MANAGER()
{
}

void UTL_RF_WAVEFORM_MANAGER::Delete(UTL_WAVEFORM *waveform)
{
    if (!IsActive())
        return;

    if (waveform) {
        // iterate only on 1 site (same pgid for all sites)
        for (PinMLIter pinItr(waveform->GetPins().Begin()); !pinItr.End(); ++pinItr) {
            int const pgid(UTL_GetPgidFromPinM(*pinItr));
            if (-1 != pgid) {
                waveformByPgidsTone1.erase(pgid);
                waveformByPgidsTone2.erase(pgid);
            }
        }
    }

    UTL_WAVEFORM_MANAGER::Delete(waveform);
}

// only support RF_TONE_1 and RF_TONE_2
UTL_RF_WAVEFORM *UTL_RF_WAVEFORM_MANAGER::FindRFWaveform(int Pgid, RFToneS const &Tone)
{
    if (!IsActive())
        return 0;

    if (RF_TONE_1 != Tone && RF_TONE_2 != Tone) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Tone is invalid - only RF_TONE_1 or RF_TONE_2 is supported", UTL_VOID, NO_SITES, "Invalid Tone", Tone, __FILE__, __LINE__);
        return 0;
    }

    WaveformByPgidMap const &waveformByPgids((RF_TONE_1 == Tone) ? waveformByPgidsTone1 : waveformByPgidsTone2);
    WaveformByPgidMap::const_iterator wtr(waveformByPgids.find(Pgid));
    return (wtr == waveformByPgids.end()) ? 0 : wtr->second;
}

// Stores the rf source waveforms by pgid (equivalent to pin) for tone 1 and tone 2
void UTL_RF_WAVEFORM_MANAGER::Prepare()
{
    if (!IsActive())
        return;

    waveformByPgidsTone1.clear();
    waveformByPgidsTone2.clear();

    PinMLIter pinItr;
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    UTL_RF_WAVEFORM *waveform(dynamic_cast<UTL_RF_WAVEFORM *>(GetFirstSelectedWaveform(wItr))); // rfwfmgr handles sequence as waveform
    while (waveform) {
        RFToneS const &tone(waveform->SelectedTone);
        if (UTL_VOID != tone) {
            // iterate only on 1 site (same pgid for all sites)
            for (pinItr = waveform->GetSelectedPins().Begin(); !pinItr.End(); ++pinItr) {
                int const pgid(UTL_GetPgidFromPinM(*pinItr));
                if (-1 != pgid) {
                    if (RF_TONE_1 == tone || RF_TONE_BOTH == tone)
                        waveformByPgidsTone1[pgid] = waveform;
                    if (RF_TONE_2 == tone || RF_TONE_BOTH == tone)
                        waveformByPgidsTone2[pgid] = waveform;
                }
            }
        }
        waveform = dynamic_cast<UTL_RF_WAVEFORM *>(GetNextSelectedWaveform(wItr));
    }
}

void UTL_RF_WAVEFORM_MANAGER::SetPrepared(bool status) 
{
    if (!IsActive())
        return;

    if (status) {
        ClearWaveformSelections();
    }
    else
    {
        // when waveform manager prepare flag is set to false via SetPrepared(false), 
        // a new waveform has been selected- we can no longer rely on 
        // previously prepared pgid to waveform maps until prepared again
        waveformByPgidsTone1.clear();
        waveformByPgidsTone2.clear();
    }
    
    UTL_WAVEFORM_MANAGER::SetPrepared(status);
}

void UTL_RF_WAVEFORM_MANAGER::UnselectAll()
{
    if (!IsActive())
        return;

    waveformByPgidsTone1.clear(); // clear to avoid dangling pointer to UTL_RF_WAVEFORM
    waveformByPgidsTone2.clear();

    ClearWaveformSelections();

    UTL_WAVEFORM_MANAGER::UnselectAll();
}

void UTL_RF_WAVEFORM_MANAGER::ClearWaveformSelections()
{
    if (!IsActive())
        return;

    UTL_CONST_WAVEFORM_ITERATOR wItr;
    UTL_RF_WAVEFORM *waveform(dynamic_cast<UTL_RF_WAVEFORM *>(GetFirstSelectedWaveform(wItr))); // rfwfmgr handles sequence as waveform
    while (waveform) {
        waveform->ClearSelection();
        waveform = dynamic_cast<UTL_RF_WAVEFORM *>(GetNextSelectedWaveform(wItr));
    }
}

UTL_WAVEFORM *UTL_RF_WAVEFORM_MANAGER::FindWaveform(char const *waveformName) const
{
    if (!IsActive())
        return 0;

    return UTL_WAVEFORM_MANAGER::FindWaveform(waveformName);
}
}  // End namespace UTL
