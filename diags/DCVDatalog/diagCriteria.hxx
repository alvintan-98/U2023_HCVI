// Diagnostic Criteria and other classes that support reporting from diagnostics.
// rrvt 5/9/01
#ifndef diagCriteria_hxx
#define diagCriteria_hxx

#include <stdint.h>
#include <climits>

#include "genericDlog.h"            // for DCV::GenericDlog::
#include "diagNotation.h"           // for DCV::GenericMeasurement::


// DIAGCRITERIA_DIGITALPIN_SUPPORT enables digital-pin API's (pin instead of slot,chan)
#define DIAGCRITERIA_DIGITALPIN_SUPPORT 0

// 20090224 Lew Mullen
//   Functions marked DEPRECATED_NOCHAN should not be used,
//   because they do not have (slot and channel) or (digital pin) parameters,
//   at least one of which is needed by the DCV summary.
//   If you use them, please add a slot,channel, or pin number parameter
//

enum DiagValueFormat    {NilValueFormat,    // Format not set
                         DecimalFormat,     // Display actual, target, etc as decimal ints
                         HexFormat16,       // Display actual, target, etc as hexadecimal 16 bit
                         HexFormat,         // Display actual, target, etc as hexadecimal 32 bit
                         FloatFormat,       // Display actual, target, etc as floating pt.
                         EngNotFormat       // Display actual, target, etc in engineering
};

namespace DCV {

struct SlotChannel
{
   int slot, channel;
};

class DiagCriteria : public DCV::GenericDlog
{
protected:

   //========================================================================

   static bool   debugMode;
   DCV::GenericMeasurement meas;     // For DiagCriteria (one per instance)

private:
   void initialize();

public:
   DiagCriteria();

   virtual ~DiagCriteria() = 0;

   // displayTestTitle() and DLogTestTitle() both print a title,
   // and both save it for use in the summary.  However,
   //   displayTestTitle() initializes the post-datalog increment to 1,
   //   DLogTestTitle() initializes the post-datalog increment to 0,
   // Note: DlogTestTitle is inherited from GenericDlog.
   void displayTestTitle(const char* title);

#if 0
   // The attribute column title and width.  Note:  width can never be less than the title
   // widths.  These functions are just calls on the Singleton ViewPort.  There can never be
   // two different attribute column titles in a single test.
   void setAttributeColumnWidth(int width) {vp ->setAttributeColumnWidth(width);}
   void setAttributeColumnTitle(const char* topLine, const char* bottomLine = 0)
      {vp->setAttributeColumnTitle(topLine, bottomLine);}
#endif /* 0 */

   // Set number of channels per slot, the value is used in calculation of unique testids
   // (obsolete ... not needed since R15.5 and Examinator fixes for pin mode)
   void setChansPerSlot(int chansperslot);

   //=====================================

   // Set value's units -- a single character, or multiple (up to 3)
   void setUnit(char Unit);
   void setUnit(const char *Unit);

   // Set value output format (see list above)
   void     set(DiagValueFormat fmt);

}; // end class DiagCriteria

// The purpose of this class is to capture a single integer measurement criteria for
// success/failure, apply the criteria against actual measurements and report failures based
// on the criteria.  The reporting is done through the ViewerPort class, a singleton, which
// allows multiple DiagCriteria classes to report results with different attributes, yet be
// output in a consistent manner.

// Longs are used in this class as these are the traditional largest integer (Note: our
// compiler does support long long, but that seems to be overkill for this class).

class DiagCriteriaInt : public DiagCriteria
{
public:
   // The constructors provide for each criteria case
   //  1.  A target which the datum must equal
   //  2.  A set of integer bounds which the datum must be inclusively between
   //      (lower <= actual <= upper), and a target to allow percent differences from target
   //      computation.
   DiagCriteriaInt(signed int   Target);
   DiagCriteriaInt(signed int   Target, signed int   LowerBound, signed int   UpperBound);

   // Default constructor -- all attributes must be added to the object by using the set
   // functions below
   DiagCriteriaInt();
   ~DiagCriteriaInt() {}                                      // Clean everything up.

   // Add or change object attributes with the following.  Any attribute that is set will be
   // output.  Attributes that are not set will not be output
   void setTarget(signed int Target);
   void setLower( signed int LowerBound);
   void setUpper(                  signed int UpperBound);
   void setBounds(signed int LowerBound, signed int UpperBound);
   void UpdateSummary();  //Call base class functions to update summary.
// bool pass(                       const char* msg = 0);
   bool pass(int pin,               const char* msg = 0);  //Mark pin as passing.
   bool pass(SlotChannel slotChannel, const char* msg = 0);  //Mark pin as passing.

   // Merely reports failure along with any attributes of the criteria currently set in the
   // object.
// bool fail(const char* msg = 0);
   bool fail(int pin,               const char* msg = 0);
   bool fail(SlotChannel slotChannel, const char* msg = 0);
// bool fail(                          long actual, const char* msg = 0);
   bool fail(SlotChannel slotChannel,    signed int actual, const char* msg = 0);
   bool fail(SlotChannel slotChannel, const char* attribute, signed int actual, const char* msg = 0);

   // Determine if actual value is equal to target.
   // Returns true on pass, false on fail

   bool  equal(int pin,                                                              signed int actual,              const char* msg = 0);
   bool  equal(SlotChannel slotChannel,                                                signed int actual,              const char* msg = 0);
   bool  equal(int pin,                                                              signed int actual, signed int Target, const char* msg = 0);
   bool  equal(int pin,                                       const char* attribute, signed int actual,              const char* msg = 0);
   bool  equal(SlotChannel slotChannel,                         const char* attribute, signed int actual,              const char* msg = 0);
   bool  equal(int pin,                                       const char* attribute, signed int actual, signed int Target, const char* msg = 0);
   bool  equal(SlotChannel slotChannel,                         const char* attribute, signed int actual, signed int Target, const char* msg = 0);
   bool  equal(int pin,               unsigned int& address,                        signed int actual, signed int Target, const char* msg = 0);
   bool  equal(int pin,               unsigned int& address, const char* attribute, signed int actual, signed int Target, const char* msg = 0);

   // Determine if actual value is less than or equal to the upper bound.
   // Returns true on pass, false on fail

   bool   below(SlotChannel slotChannel,                         const char* attribute, signed int actual,             const char* msg = 0);

   // Determine if actual value is greater than or equal to the lower bound.
   // Returns true on pass, false on fail

   bool   above(int pin,                                                              signed int actual,             const char* msg = 0);
   bool   above(SlotChannel slotChannel,                         const char* attribute, signed int actual,             const char* msg = 0);

   // between() : Determine if actual value is between the two bounds, inclusive.
   // Returns true on pass, false on fail

   bool between(int pin,                                                              signed int actual,              const char* msg = 0);
   bool between(SlotChannel slotChannel,                                                signed int actual,              const char* msg = 0);
   bool between(SlotChannel slotChannel,                         const char* attribute, signed int actual,              const char* msg = 0);

private:
   void    initBounds(signed int Target, signed int LowerBound, signed int UpperBound);

   bool   equalFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, signed int actual, double limit,  const char* msg = 0);
   bool   belowFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, signed int actual, double limit,  const char* msg = 0);
   bool   aboveFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, signed int actual, double limit,  const char* msg = 0);

   bool betweenFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, signed int actual, double Target, const char* msg = 0);
}; // end class DiagCriteriaInt


// The purpose of this class is to capture a single floating point measurement criteria for
// success/failure, apply the criteria against actual measurements and report failures based
// on the criteria.  The reporting is done through the ViewerPort class, a singleton, which
// allows multiple DiagCriteria classes to report results with different attributes, yet be
// output in a consistent manner.

// Doubles are used in this class as these are the traditional largest floating point values
// (Note: our compiler does support long double, but that seems to be overkill for this
// class).

class DiagCriteriaFlt : public DiagCriteria {
   double target;
   double lowerBound;
   double upperBound;

public:
   // The constructors provide for each criteria case
   //  1.  A target which the datum must equal
   //  2.  A set of floating point bounds which the datum must be inclusively between
   //      (lower <= actual <= upper), and a target to allow percent differences from target
   //      computation.
   //  Note:  No equality criteria for floating point is supported.  All attributes that are
   //         set will be output.
   DiagCriteriaFlt(double Target, double LowerBound, double UpperBound);

   // Default constructor -- all attributes must be add to the object by using the set
   // functions below
   DiagCriteriaFlt();
   ~DiagCriteriaFlt() {}                                      // Clean everything up.

   // Add or change object attributes with the following.  Any attribute that is set will be
   // output.  Attributes that are not set will not be output
   void setTarget(double Target);
   void setLower( double LowerBound);
   void setUpper(                    double UpperBound);
   void setBounds(double LowerBound, double UpperBound);
   void UpdateSummary();  //Call base class functions to update summary.

   void setDisableScaling(bool DisableScaling);
   void setScale(DLOG_SCALE_ENUM Scale);

   bool pass(const char* msg = 0) { return pass(SlotChannel{TR_NO_INT, TR_NO_INT}, msg); }; // DEPRECATED_NOCHAN;
   bool pass(int pin,  const char* msg = 0);  //Mark pin as passing.
   bool pass(SlotChannel slotChannel, const char* msg = 0);  //Mark pin as passing.

   // Merely reports failure along with any attributes of the criteria currently set in the
   // object.
   bool fail(const char* msg = 0) { return fail(SlotChannel{TR_NO_INT, TR_NO_INT}, msg); }; // DEPRECATED_NOCHAN;
   bool fail(int pin,               const char* msg = 0);
   bool fail(SlotChannel slotChannel, const char* msg = 0);
   bool fail(double actual, const char* msg = 0) { return fail(SlotChannel{TR_NO_INT, TR_NO_INT}, actual, msg); }; // DEPRECATED_NOCHAN;
   bool fail(SlotChannel slotChannel, double   actual, const char* msg = 0);

   // Determine if actual value is less than or equal to the upper bound.  Uses "nearest"
   // bounds.  Returns TRUE on success, FALSE upon failure.
// bool    below(                       const char* attribute, double actual, const char* msg = 0);
//   bool    below(double actual, const char* msg = 0) { return below(SlotChannel{TR_NO_INT, TR_NO_INT}, actual, msg); }; // DEPRECATED_NOCHAN;
   bool    below(int pin,                                       double actual, double hiLim, const char* msg = 0);
   bool    below(int pin,               const char* attribute,  double actual,               const char* msg = 0);
   bool    below(SlotChannel slotChannel, const char* attribute,  double actual,               const char* msg = 0);
   bool    below(SlotChannel slotChannel, unsigned int& address, double actual, double hiLim, const char* msg = 0);


   // Determine if actual value is greater than or equal to the upper bound.  Uses "nearest"
   // bounds.  Returns TRUE on success, FALSE upon failure.
   //bool    above(double actual, const char* msg = 0) { return below(SlotChannel{TR_NO_INT, TR_NO_INT}, actual, msg); }; // DEPRECATED_NOCHAN;
   bool    above(SlotChannel slotChannel, const char* attribute,  double actual,               const char* msg = 0);


   // Determine if actual value is inclusive between the two bounds.  Uses "nearest"
   // bounds.  Returns TRUE on success, FALSE upon failure.
   bool between(double actual, const char* msg = 0) { return between(SlotChannel{TR_NO_INT, TR_NO_INT}, actual, msg); }; // DEPRECATED_NOCHAN;
   bool between(int pin,                                       double actual,                const char* msg = 0);
   bool between(SlotChannel slotChannel,                         double actual,                const char* msg = 0);
   bool between(int pin,                                       double actual, double Target, const char* msg = 0);
   bool between(int pin,               const char* attribute,  double actual,                const char* msg = 0);

   //MB Add this for compatibility with generic DLog behavior
   bool between(int pin, const char* attribute, double actual, DCV::DLOG_SCALE_ENUM  displayScaling, const char* msg = 0);

   bool between(SlotChannel slotChannel, const char* attribute,  double actual,                const char* msg = 0);

private:
   void    initBounds(double Target, double LowerBound, double UpperBound);

   bool   equalFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, double actual, double limit,  const char* msg = 0);
   bool   belowFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, double actual, double limit,  const char* msg = 0);
   bool   aboveFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, double actual, double limit,  const char* msg = 0);

   bool betweenFailed(SlotChannel slotChannel, unsigned int address, const char* attribute, double actual, double Target, const char* msg = 0);

}; // end class DiagCriteriaFlt

}; // end namespace DCV

#endif
