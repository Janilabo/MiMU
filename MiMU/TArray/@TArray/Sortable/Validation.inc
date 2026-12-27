{$IFDEF HELPERS}
function AllDifferent: Boolean; overload;
function Echo: Boolean; overload;
function Injective(const isSorted: Boolean = False): Boolean; overload;
function IsInjective(const isSorted: Boolean = False): Boolean; overload;
function IsUnique: Boolean; overload;
function Pure(const allowed: MArray): Boolean; overload;
function Unial: Boolean; overload;
function Unicity: Boolean; overload;
function Unrepeated: Boolean; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <AllDifferent>
  @action: Returns True if all elements in the array are pairwise distinct.
           Uses a temporary sorted array and BinarySupply to efficiently detect
           duplicates while preserving order.
  @note:
    • Arrays with zero or one element are considered "all different".  
    • Each element is inserted into a temporary sorted array using BinarySupply.  
      - BinarySupply returns False if the element is already present, immediately
        causing AllDifferent to return False.  
    • Time complexity: O(n log n) due to binary insertion.  
[==============================================================================}
function MArrayHelper.AllDifferent: Boolean; overload;
var
  h, i: Integer;
  s: MArray;
begin
  h := High(Self);
  if (h < 1) then
    Exit(h = 0);
  s := [Self[0]];
  for i := 1 to h do
    if not s.BinarySupply(Self[i]) then
      Exit(False);
  Result := True;
end;

{==============================================================================]
  <Echo>
  @action: Determines if the array is symmetrical (a palindrome) by comparing 
           elements from both ends simultaneously.
  @note: 
    - Strategy: Employs a dual-pointer "converging" approach. The 'S' (Start) 
      pointer moves forward while the 'E' (End) pointer moves backward.
    - Efficiency: O(N) time complexity with a 0.5x iteration factor. 
      Exits immediately (False) at the first point of divergence.
    - Performance: Highly optimized; avoids the overhead of array index 
      calculations and bounds checking by using raw pointer dereferencing.
    - Safety: Returns True for empty arrays or single-element arrays, as 
      they are inherently symmetrical.
[==============================================================================}
function MArrayHelper.Echo: Boolean; overload;
var
  S, E: MPointer;
begin
  if (Self.Length < 2) then
    Exit(True);
  S := @Self[0];
  E := @Self[High(Self)];
  while (S < E) do
  begin
    if (S^ <> E^) then
	  Exit(False);
    Inc(S);
    Dec(E);
  end;
  Result := True;
end;

{==============================================================================]
  <Injective>
  @action: Returns True if the array contains no duplicate elements
           (i.e. the mapping index → value is injective).
  @note:
    • Arrays with zero or one element are injective by definition.
    • If isSorted = True, the array is assumed to already be sorted and
      only adjacent elements are compared (O(n)).
    • If isSorted = False, a sorted copy of the array is created using
      QuickSorted and duplicates are detected via adjacent comparison.
    • Sorting branch complexity: O(n log n) time, O(n) additional space.
    • Equality is evaluated using the = operator of MType.
    • When isSorted = True, correctness depends on the array being
      sorted according to the same ordering used by QuickSorted.
[==============================================================================}
function MArrayHelper.Injective(const isSorted: Boolean = False): Boolean; overload;
var
  i: Integer;
  s: MArray;
begin
  if (Self.Length > 1) then
  case isSorted of
    True:
    for i := 1 to High(Self) do
      if (Self[i] = Self[i - 1]) then
        Exit(False);
    False:
    begin
      s := Self.QuickSorted;
      for i := 1 to High(s) do
        if (s[i] = s[i - 1]) then
          Exit(False);
    end;
  end;
  Result := True;
end;

{==============================================================================]
  <IsInjective>
  @action: Returns True if the array contains no duplicate elements
           (i.e. the index → value mapping is injective).
  @note:
    • Arrays with zero or one element are injective by definition.
    • If isSorted = False (default), the array is first sorted using
      QuickSorted, and injectivity is then verified on the sorted copy.
    • If isSorted = True, the array is assumed to already be sorted and
      only adjacent elements are compared.
    • Sorted branch complexity: O(n).
    • Unsorted branch complexity: O(n log n) due to sorting.
    • Equality is determined using the = operator of MType.
    • Correctness of the isSorted = True branch depends on the array
      being sorted according to the same ordering used by QuickSorted.
[==============================================================================}
function MArrayHelper.IsInjective(const isSorted: Boolean = False): Boolean; overload;
var
  i: Integer;
begin
  if not isSorted then
    Exit(Self.QuickSorted.IsInjective(True));
  for i := 1 to High(Self) do
    if (Self[i] = Self[i - 1]) then
      Exit(False);
  Result := True;
end;

{==============================================================================]
  <IsUnique>
  @action: Checks whether every element of Self occurs exactly once, by building
           a sorted set of the elements seen so far and stopping at the first repeat.
  @note: Non-mutating; Self does not need to be sorted. Ordered-only tier (relies on
         BinarySupply, so only <, > and = are needed). Empty and single-element
         arrays are unique. Early exit: best case is O(1) when the repeat is among
         the first elements visited (the scan runs from High down to 0). Comparisons
         are O(n log n), but insertion shifting makes the worst case O(n^2) moves.
[==============================================================================}
function MArrayHelper.IsUnique: Boolean; overload;
var
  s: MArray;
  i: Integer;
begin
  s := [];
  for i := High(Self) downto 0 do
    if not s.BinarySupply(Self[i]) then
      Break;
  Result := (s.Length = Self.Length);
end;

{==============================================================================]
  <Pure>
  @action: Returns True if every element of Self is present in allowed
           (i.e. Self contains no elements outside the allowed set).
  @note: Returns False if allowed is empty, even if Self is also empty.
         Sorts a copy of allowed and uses binary search per element for
         efficiency.
[==============================================================================}
function MArrayHelper.Pure(const allowed: MArray): Boolean; overload;
var
  a: MArray;
  i: Integer;
begin
  if allowed.Empty then
    Exit(False);
  a := allowed.QuickSorted;
  for i := 0 to High(Self) do
    if not a.BinaryContains(Self[i]) then
      Exit(False);
  Result := True;
end;

{==============================================================================]
  <Unial>
  @action: Returns True if no two elements in the array are equal to one
         another; False if any duplicate value exists.
  @note: Non-mutating — operates on a sorted copy, `Self` is left untouched.
         Ordered-only tier (relies on `<` for the sort and `=` for the
         adjacency check).
[==============================================================================}
function MArrayHelper.Unial: Boolean; overload;
var
  s: MArray;
  i: Integer;
begin
  if (Self.Length > 1) then
    s := Self.QuickSorted;
  for i := 1 to High(Self) do
    if (s[i - 1] = s[i]) then
      Exit(False);
  Result := True; 
end;

{==============================================================================]
  <Unicity>
  @action: Returns True if no two elements in the array are equal to one
           another; False if any duplicate value exists.
  @note: Ordered-only tier. In-place insertion sort on a cloned copy,
         checking for an equal predecessor at each insertion point and
         exiting the instant one is found — no separate sort pass or
         post-hoc adjacency scan. O(n²) worst case, but no heap/set
         allocation and cheap for small or near-sorted arrays.
[==============================================================================}
function MArrayHelper.Unicity: Boolean; overload;
var
  s: MArray;
  k: MType;
  i, j: Integer;
begin
  if (Self.Length > 1) then
    s := Self.Cloned;
  for i := 1 to High(Self) do
  begin
    k := s[i];
    j := (i - 1);
    while ((j >= 0) and (s[j] > k)) do
    begin
      s[j + 1] := s[j];
      Dec(j);
    end;
    if ((j >= 0) and (s[j] = k)) then
      Exit(False);
    s[j + 1] := k;
  end;
  Result := True;
end;

{==============================================================================]
  <Unrepeated>
  @action: Returns True if no two elements in the array are equal to one
           another; False if any duplicate value exists.
  @note: Ordered-only tier. Builds a sorted array incrementally via
         `BinarySupply`, which binary-searches for the correct insertion
         point and returns False if the value is already present rather
         than inserting a duplicate. O(n log n), no separate sort pass
         or post-hoc adjacency scan — the uniqueness check and the sort
         happen in the same operation.
[==============================================================================}
function MArrayHelper.Unrepeated: Boolean; overload;
var
  s: MArray;
  i: Integer;
begin
  if (Self.Length > 1) then
    s := [Self[0]];
  for i := 1 to High(Self) do
    if not s.BinarySupply(Self[i]) then
      Exit(False);
  Result := True;
end;
{$ENDIF}
