/// @class ApproximationSearch<ElementType>
///
/// @brief Base class for the approximation search algorithm used when
/// looking up DSA and VGA codes from calibration file data.
///
/// @pram ElementType The type of the data in the array to search.  Defaults to
///   double.
///
/// @param _searchArray The array to be searched by the run method.  Provided
///   in the constructor as the array parameter.  This variable is available
///   to derived classes (protected).
/// @param _backtrackFirst A Boolean indicating whether we should look
///   backward first (a value of true) or forward first immediately after
///   the binary search converges and during the linear search.  Defaults
///   to false (forward search first, followed by backward search).  This
///   value is provided in the consturctor and is an input to the run
///   method.
/// @param _comparisonValue The last value computed for comparison by the
///   search performed in the run method.  This value is an output from the
///   run method.
/// @param _comparisonIndex The last index used for comparison by the search
///   performed in the run method.  This value is an output from the run
///   method.
///
/// @note It is important that _backtrackFirst be provided in the
/// constructor and its state maintained by the object, not the run method.
///
/// Firstly, conceptually, this value defines the mechanics of the search to
/// be performed and is therefore more appropriate as an object state
/// variable and not something that could change dynamically each time the
/// search is run.  The data and the algorithm should be married together
/// such that repeated runs of the same search on the same data produce the
/// same deterministic results.
///
/// Secondly, there are two possible implementations of the run method.
/// The one in place at the time of this comment (2021-11-04) is that the
/// variable is a runtime switch of the run method.  This results in cleaner
/// code than the alternative (discussed next) because it's easier to
/// understand and results in fewer lines of code, but it potentially slower
/// if the same data is searched repeatedly with different min, max, or
/// target parameters.  In the searches performed today, each combination
/// of data is only used once per code path, so this is not an issue.
///
/// The alternative approach is to have two complete implementations of the
/// run method:  One that searches forward first and one that searches
/// backward first.  In that approach, the run method would actually be a
/// function pointer set during object instantiation.  Which implementation
/// is used would be determined by the backtrackFirst parameter of the
/// constructor.  Once the function pointer is set, the value of the
/// parameter itself is no longer needed and need not be stored directly
/// since it is implied by the value of the function pointer.
///
/// As mentioned, in the current code, a given array, min, max, and target
/// are only ever used once per code path, so the first method is used for
/// clarity.  If our use model ever changes such that we're doing repeated
/// searches of the same array with different min, max, or target parameters
/// then we should change to the second approach.
template <typename ElementType=double>
class ApproximationSearch
{
public:
    /// @fn ApproximationSearch(const ElementType *array, bool backtrackFirst = false)
    ///
    /// @brief ApproximationSearch constructor.
    ///
    /// @param array An array to search.
    /// @param backtrackFirst A Boolean indicating whether or not the run
    ///   method should search backward or forward first after the binary
    ///   search and during the linear searches.

    ApproximationSearch(const ElementType *array, bool backtrackFirst = false):
        _searchArray(array), _backtrackFirst(backtrackFirst)
    {
    }

    /// @fn inline void run(int searchMinIndex, int searchMaxIndex, ElementType targetValue)
    ///
    /// @brief Main worker function for the class that searches for the
    /// specified target and updates the internal state variables.
    ///
    /// @details
    /// 1. Estimate the step between indexes by taking the absolute
    ///    value of the difference between the start index and the end
    ///    index and dividig by the number of indexes - 1.
    /// 2. Estimate the desired index by dividing the desired value by
    ///    the computed step size.
    /// 3. If the estimate is within the bounds of the array, do a linear
    ///    search starting at the estimated index.  Whether we search
    ///    backward first or forward first is determined by the value of
    ///    _backtrackFirst.
    /// 4. Otherwise, run a stop-on-equal binary search across the whole
    ///    array.
    /// 4.a. After the search, check the converged index to see if the
    ///      index should actually be one more or one less than the index
    ///      converged on.  Whether we check backward first or forward first
    ///      is determined by the value of _backtrackFirst.
    ///
    /// @param searchMinIndex An integer indicating the minimum index of
    ///   the array to consider in the search.
    /// @param searchMaxIndex An integer indicating the maximum index of
    ///   the array to consider in the search.
    /// @param targetValue The value searched for.
    ///
    /// @return This function returns no value but updates the internal
    /// state variables _comparisonIndex and _comparisonValue with the last
    /// values computed during the search.
    inline void run(int searchMinIndex, int searchMaxIndex, ElementType targetValue)
    {
        if ((searchMinIndex < 0) || (searchMaxIndex <= searchMinIndex))
        {
            return;
        }

        // Keep all of our work variables in registers if possible.
        int searchIndex = 0;
        int comparisonIndex;
        ElementType comparisonValue;
        const ElementType *searchArray = _searchArray;

        ElementType divisor = abs(searchArray[calculateComparisonIndex(searchMaxIndex)]
                - searchArray[calculateComparisonIndex(searchMinIndex)])
            / (ElementType)(searchMaxIndex - searchMinIndex);
        if (divisor != 0.0)
        {
            searchIndex = searchMinIndex
                + (int)(abs(targetValue - calculateComparisonValue(calculateComparisonIndex(searchMinIndex))) / divisor);
        }

        if ((searchIndex > searchMaxIndex) || (divisor == 0.0))
        {
            // Run a stop-on-equal binary search.
            ElementType zero = 0;
            searchIndex = (searchMinIndex + searchMaxIndex) >> 1; // divide by 2
            comparisonIndex = calculateComparisonIndex(searchIndex);
            comparisonValue = calculateComparisonValue(comparisonIndex);
            for (int i = searchMinIndex, j = searchMaxIndex; (i < j);) {
                ElementType difference = targetValue - comparisonValue;
                if (difference == zero)
                {
                    // stop loop
                    break;
                }
                else if (moveLeft(difference))
                {
                    // move left
                    j = searchIndex - 1;
                    if (j < 0)
                    {
                        // searchIndex is 0 in this case, which is as far
                        // left as we can go.  comparisonIndex is set to its
                        // minimum as is comparisonValue, so there's no
                        // point in doing any more calculations or
                        // continuing the loop.
                        break;
                    }
                }
                else
                {
                    // move right
                    i = searchIndex + 1;
                }
                searchIndex = (i + j) >> 1; // divide by 2
                comparisonIndex = calculateComparisonIndex(searchIndex);
                comparisonValue = calculateComparisonValue(comparisonIndex);
            }
            if (!_backtrackFirst)
            {
                if (moveRight(targetValue - comparisonValue) && (searchIndex < searchMaxIndex))
                {
                    ++searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
                if ((searchIndex > searchMinIndex)
                    && moveLeft(targetValue - comparisonValue))
                {
                    --searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
            }
            else // Check if we need to move backward before checking for moving forward.
            {
                if ((searchIndex > searchMinIndex)
                    && moveLeft(targetValue - comparisonValue))
                {
                    --searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
                if (moveRight(targetValue - comparisonValue) && (searchIndex < searchMaxIndex))
                {
                    ++searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
            }
        }
        else
        {
            // Run a linear search starting from the estimated index.
            comparisonIndex = calculateComparisonIndex(searchIndex);
            comparisonValue = calculateComparisonValue(comparisonIndex);
            if (!_backtrackFirst)
            {
                while (moveRight(targetValue - comparisonValue) && (searchIndex < searchMaxIndex))
                {
                    ++searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
                while ((searchIndex > searchMinIndex)
                    && moveLeft(targetValue - comparisonValue))
                {
                    --searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
            }
            else // Search backward before searching forward.
            {
                while ((searchIndex > searchMinIndex)
                    && moveLeft(targetValue - comparisonValue))
                {
                    --searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
                while (moveRight(targetValue - comparisonValue) && (searchIndex < searchMaxIndex))
                {
                    ++searchIndex;
                    comparisonIndex = calculateComparisonIndex(searchIndex);
                    comparisonValue = calculateComparisonValue(comparisonIndex);
                }
            }
        }

        // Update the output parametrs.
        _comparisonIndex = comparisonIndex;
        _comparisonValue = comparisonValue;
    }

    /// @fn inline int getComparisonIndex()
    ///
    /// @return Returns the value of _comparisonIndex.
    inline int getComparisonIndex() { return _comparisonIndex; }

    /// @fn inline ElementType getComparisonValue()
    ///
    /// @return Returns the value of _comparisonValue;
    inline ElementType getComparisonValue() { return _comparisonValue; }

protected:
    // Variables available to derived classes.
    const ElementType *_searchArray;

    /// @fn virtual inline ElementType calculateComparisonValue(int comparisonIndex)
    ///
    /// @brief Calculate the value to use in comparisons during the search
    /// process (the run method).  The implementation here is the simplest
    /// one and works in some searches.  Searches that need different
    /// computations for the comparison value should override this virtual
    /// method.
    ///
    /// @param comparisonIndex The index into _searchArray that should be
    ///   used in computations.
    ///
    /// @return Returns a value representing the value to be compared in the
    /// search algorithm.
    virtual inline ElementType calculateComparisonValue(int comparisonIndex)
    {
        if (comparisonIndex >= 0)
        {
            return _searchArray[comparisonIndex];
        }
        return 0;
    }

    /// @fn virtual inline int calculateComparisonIndex(int searchIndex)
    ///
    /// @brief Calculate the index to use in comparisons during the search
    /// process (the run method).  The implementation here is the simplest
    /// one and works in some searches.  Searches that need different
    /// computations for the comparison index should override this virtual
    /// method.
    ///
    /// @param searchIndex The zero-based logical index being considered.
    ///
    /// @return Returns an integer value representing the index to be used
    /// in the search algorithm.
    virtual inline int calculateComparisonIndex(int searchIndex)
    {
        return searchIndex;
    }

    /// @fn virtual inline bool moveLeft(ElementType difference)
    ///
    /// @brief Calculate whether or not the next iteration of the search
    /// should be to the "left" of the current value under consideration
    /// by the run method.  The implementation here is the simplest one and
    /// works in some searches.  Searches that need different logic for
    /// determining whether the next iteration of the search should be to
    /// the left of the current value should override this virtual method.
    ///
    /// @param difference The value of targetValue - comparisonValue.
    ///
    /// @return Returns true if the next iteration of the search should be
    /// to the left of the current value, false otherwise.
    virtual inline bool moveLeft(ElementType difference)
    {
        ElementType zero = 0;
        return (difference > zero);
    }

    /// @fn virtual inline bool moveLeft(ElementType difference)
    ///
    /// @brief Calculate whether or not the next iteration of the search
    /// should be to the "right" of the current value under consideration
    /// by the run method.  The implementation here is the simplest one and
    /// works in some searches.  Searches that need different logic for
    /// determining whether the next iteration of the search should be to
    /// the right of the current value should override this virtual method.
    ///
    /// @param difference The value of targetValue - comparisonValue.
    ///
    /// @return Returns true if the next iteration of the search should be
    /// to the right of the current value, false otherwise.
    virtual inline bool moveRight(ElementType difference)
    {
        ElementType zero = 0.0;
        return (difference < zero);
    }

private:
    // Inputs used by the run function.
    bool _backtrackFirst = false;

    // Outputs updated by the run function.
    ElementType _comparisonValue = 0;
    int _comparisonIndex = 0;
};

