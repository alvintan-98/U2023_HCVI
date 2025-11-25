//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_Mask.hxx
// Created: Apr 17, 1995
// Description:
//     The "Mask" is a way of setting active values in parameters. I.e. the
//     ability to mask off certain values, and only have one value active. 
//
// Notes:
//     1. The mask is designed so that many of them can be used at once
//        (i.e. one mask can deal with certain parameters, and another with
//        others). Question: should this be the case?
//     2. In the case of many masks affecting one parameter, the last one wins.

#ifndef EVO_MASK_HXX
#define EVO_MASK_HXX

#include <EVO_SpecCompat.hxx>
#include "ZipperTable.hxx"
#include <EVO_Parameter.hxx>

#include <array_typedefs.hxx>
class EVO_Spec; // forward declaration from EVO_Spec.hxx
class EVO_Parameter; // forward declaration from EVO_Parameter.hxx
class EVO_Mask; // forward reference


// The Parameter mask object stores the information necessary to set up a
// parameter with a selected value.
class EVO_ParameterMask
   : public BaseSharedObject
{
   public:
      EVO_ParameterMask(BaseSymbol *parent, BaseSymbol *Parameter);
      EVO_ParameterMask(const EVO_ParameterMask &mask, BaseSymbolPtr parent);
      ~EVO_ParameterMask();

      void ChangeMask(int mask);
      // return TRUE if highlight should happen in the tool, return FALSE
      // otherwise (i.e. ChangeMask() acts like a toggle switch. If the same
      // subcat,cat pair is passed in as the previous time, the masking gets
      // turned off, and FALSE is returned)

      int GetMask() { return Mask; }

      EVO_Parameter* GetParam();
      // returns NULL if ParameterPtr is pointing to anything other than a Parameter
      // note: during overlay it may be pointed to a EVO_NullSymbol

      EVO_NullSymbol* GetNullSymbol();
      // returns NULL if ParameterPtr is not pointing to a EVO_NullSymbol
  
      void ReplaceParamWithNullSymbol(EVO_NullSymbol*);
      void ReplaceNullSymbolWithParam(EVO_Parameter*);

      void Execute();
      // takes the Parameter, and sets the priority, active subcat, and active cat (if
      // applicable).

      static int Compare(void* mp1, void* mp2);
   private:
      EVO_MaskPtr Parent;
      // points to the EVO_Mask that this ParameterMask lives in 
      BaseSymbolPtr ParameterPtr;
      // this needs a backarc the the parent mask, so if the Parameter is deleted it
      // can tell the mask to remove it from its list
      // diana, 7/30/07, spr113977 - change this to a BaseSymbolPtr so it can hold
      // the EVO_NullSymbol during parameter overlay
      int Mask;
      // This is an index into the above Parameter object. Note that it must be either
      // between EVO_Parameter::MIN and EVO_Parameter::MAX, or equal to
      // EVO_Parameter::MEASURED, or greater than or equal to
      // EVO_Parameter::END_Parameter_EXPRS 
};


class EVO_SpecReference : public BaseSharedObject
{
public:
  EVO_SpecReference(EVO_Spec *s);
  EVO_SpecReference(const EVO_SpecReference &);
  ~EVO_SpecReference() {};

  EVO_Spec* GetSpec();
  int GetCount() const { return count; };
  
  boolean IsActiveMaskOnly() const { return activeMaskOnly; };
  void SetActiveMaskOnly() { activeMaskOnly = TRUE; };
  void ClearActiveMaskOnly() { activeMaskOnly = FALSE; };
  
  int increment() { return ++count; };
  int decrement() { return --count; };
  
private:
  EVO_SpecPtr spec;
  int count;       // number of params in mask that belong to this spec
  boolean activeMaskOnly;
};

class EVO_Mask
   : public BaseSymbol
{
   public:
      EVO_Mask(const char *name);
      EVO_Mask();
      EVO_Mask(const EVO_Mask &mask);
      ~EVO_Mask();

      int GetDefaultMask() const { return DefaultMask;};
      void SetDefaultMask(int def, EVO_Spec *spec = NULL);
      void ClearDefaultMask();
      boolean HasDefaultMask() const;
      // Set/Get the default mask value used to set initial mask of new params.
  
      void ChangeMask(EVO_Parameter* const Parameter, int const mask, 
		      boolean execute = TRUE);
      // Change what will be the active value of 'Parameter' when this object is
      // executed to 'mask'. Note that mask must be either:
      // 1. EVO_Parameter::MIN <= mask <= EVO_Parameter::MAX
      // 2. mask = EVO_Paramter::MEAS
      // 3. mask >= EVO_Parameter::END_PARAM_EXPRS
      //
      // since these are the only expressions that are allowed to be masked.

      void AddDefaultMask(EVO_Parameter* Parameter, boolean execute);
      // If this mask has a default and this Parameter is not already masked
      // creates a mask for it using the default mask;
  
      void DeleteMask(EVO_Parameter* const);
      // if there is no default, removes the mask for 'Parameter'
      // if there is a default, reverts the param mask to the default

      EVO_ParameterMask* GetParameterMask(int which);
      EVO_ParameterMask* GetParameterMask(int which) const;
      int GetNumParameterMasks() const
      {
         return NumParamMasks;
      }
      int FindPMaskIndex(const EVO_Parameter* const);
    
      void Setup(EVO_Spec *currentSpec = NULL);
      // sets up each of the parameters with their mask.
      // if called from the tool, the spec currently displayed is also passed in
      // we use this to tell the spec this mask is the active one

      boolean MasksParamsInSpec(const EVO_Spec *spec) const;
      // returns true if this mask masks any of the parameters in the given spec

      int NumberOfSpecs() const;
      const EVO_Spec* GetSpec(int index) const;
      // Access to the entries in this mask's spec list. These are all the specs whose
      // parameters are masked by this mask.
  
      void RemoveSpec(EVO_Spec *, boolean activeOnly = FALSE);
      // For EVO_Spec to call when it is being destructed -- when the spec removes
      // its params the spec count will go to 0, but if the mask has a default we
      // will not remove the spec from the list at that point.

      void RemoveActiveSpec(EVO_Spec *);
      // For EVO_Spec to call when it it's active mask is being reassigned.
      // If the given spec is in the the spec list as ActiveMaskOnly then it will
      // be removed from the list.

      int GetMaskID() const;
  
   private:
      int MaskID;
      // Unique number identifying this Spec object
      int DefaultMask;
      // Default value to be used when new parameters are created.
  
      EVO_ParameterMaskArray ParameterMask;
      // masking information for params, sorted list (by parameter shmaddr)
      int NumParamMasks;
      // 'ParameterMask' is always kept "squeezed" so that no blank positions in
      // the array exist. This field is kept so that at runtime it will be very
      // fast find out how many of the masks need to be looped through

      EVO_SpecReferenceArray Spec;
      int NumSpecs;
      // List of EVO_SpecReferences which contains a pointer to a specs whose
      // parameters this mask is masking and a count of how many parameters  
      // from the spec are masked. NumSpecs is number of specs in list.
  
      EVO_ParameterMask* FindPMask(const EVO_Parameter* const);
      // finds the position the 'Parameter' if it exits in the list, returning NULL if
      // the Parameter is not in the list.
      EVO_ParameterMask* InsertPMask(EVO_Parameter* const);
      // returns a valid pointer on success, NULL otherwise

      void DeletePMask(int const which);
      void DeletePMask(EVO_Parameter* const);
      // takes the masking information for the given parameter out of the list. A
      // NULL 'parm' is ignored
      void SetNumPMasks()
      {
         // Set the value of NumParamMasks. This should only be called at ui time
         // (i.e. NumParamMasks should always be up to date at exec time).
         ParameterMask.Compress();
         NumParamMasks = ParameterMask.LargestDefined() + 1;
      }

      void AddSpecReference(EVO_Spec*, boolean incrementReference = TRUE,
			    boolean activeMaskOnly = FALSE);
      void DecrementSpecReference(EVO_Spec*);
      void RemoveNonReferencedSpecs();
      void RemoveSpecReference(int);
  
      virtual boolean Execute__vtl(void);
      // Set up all the params in 'ParameterMask' to their given masked
      // values. Return TRUE on successful execution, FALSE otherwise.
    
      virtual void DebugDump__vtl(         FILE* file     = stderr,
                                           unsigned int   indent   = 0,
                                           const    char* selector = NULL) const;
    

      virtual void SetAncChange__vtl(BaseStatusObj*,
                                     const EVO_Status& status,
                                     EVO_StatusData*);
      // The following are unimplemented. They are here so that there is a compile
      // time error whenever they are referenced
      const EVO_Mask& operator=(const EVO_Mask&);
};


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif
