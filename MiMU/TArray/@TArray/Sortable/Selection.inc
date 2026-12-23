{$IFDEF HELPERS}
function Allow(const aMin, aMax: MType): Integer; overload;
function AllowMax(const target: MType): Integer; overload;
function AllowMin(const target: MType): Integer; overload;
function Deny(const aMin, aMax: MType): Integer; overload;
function DenyMax(const target: MType): Integer; overload;
function DenyMin(const target: MType): Integer; overload;
function ExtractBeneath(const target: MType): MArray; overload;
function ExtractUpon(const target: MType): MArray; overload;
function ExtractUntil(const target: MType): MArray; overload;
function ExtractFrom(const target: MType): MArray; overload;
function Extractify(const aMin, aMax: MType): MArray; overload;
function ExtractifyMax(const target: MType): MArray; overload;
function ExtractifyMin(const target: MType): MArray; overload;
function Filterify(const aMin, aMax: MType): MArray; overload;
function FilterifyMax(const target: MType): MArray; overload;
function FilterifyMin(const target: MType): MArray; overload;
function Superlatives: MArray; overload;
function Retain(const operand: MType; const op: string = '='): MArray; overload;

function QuickElect(const K: Integer; const oAscending: Boolean = True): MType; overload;
function QuickSelect(const K: Integer; const oAscending: Boolean = True): MType; overload;

function Refined(const rMinimum, rMaximum: MType): MArray; overload;
function Elide(const indices: TIntegerArray): Integer; overload;
function Elided(const indices: TIntegerArray): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Allow>
  @action: Retains only the elements within the inclusive range [`aMin`, `aMax`] in-place,
           truncating the array and returning the count of remaining elements.
  @note: Modifies `Self` directly using an in-place two-pointer filter algorithm to achieve O(N) time and O(1) auxiliary space complexity without allocating temporary arrays.
[==============================================================================}
function MArrayHelper.Allow(const aMin, aMax: MType): Integer; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    if ((Self[i] >= aMin) and (Self[i] <= aMax)) then
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <AllowMax>
  @action: In-place filter: compacts the array to only elements less than or
           equal to target (allows target and everything below it).
  @note:   Mutating. Returns the count of surviving elements. Stable,
           single-pass, order-preserving.
[==============================================================================}
function MArrayHelper.AllowMax(const target: MType): Integer; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    if (Self[i] <= target) then
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <AllowMin>
  @action: In-place filter: compacts the array to only elements greater than
           or equal to target (allows target and everything above it).
  @note:   Mutating. Returns the count of surviving elements. Stable,
           single-pass, order-preserving.
[==============================================================================}
function MArrayHelper.AllowMin(const target: MType): Integer; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    if (Self[i] >= target) then
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <Deny>
  @action: Removes all elements within the inclusive range [`aMin`, `aMax`] in-place, keeping only values strictly outside the range, and returns the count of remaining elements.
  @note: Functions as the in-place inverse of `Allow`. Uses single-pass index overwriting and resizes `Self` via `SetLength` to eliminate memory allocation overhead.
[==============================================================================}
function MArrayHelper.Deny(const aMin, aMax: MType): Integer; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    if ((Self[i] < aMin) or (Self[i] > aMax)) then
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <DenyMax>
  @action: In-place filter: compacts the array to only elements strictly
           greater than target (denies target and everything below it).
  @note:   Mutating. Returns the count of surviving elements. Stable,
           single-pass, order-preserving.
[==============================================================================}
function MArrayHelper.DenyMax(const target: MType): Integer; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    if (Self[i] > target) then
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <DenyMin>
  @action: In-place filter: compacts the array to only elements strictly less
           than target (denies target and everything above it), shifting
           surviving elements to the front and truncating.
  @note:   Mutating. Returns the count of surviving elements (mutate-and-
           return-count contract). Order of surviving elements is preserved
           (stable filter, single forward pass).
[==============================================================================}
function MArrayHelper.DenyMin(const target: MType): Integer; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    if (Self[i] < target) then
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <ExtractBeneath>
  @action: Returns a new array containing all elements strictly less than `target`, preserving their original order.
  @note: Counts matching elements first, allocates `Result`, and fills it backwards using `r.Decrement`.
[==============================================================================}
function MArrayHelper.ExtractBeneath(const target: MType): MArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to High(Self) do
    if (Self[i] < target) then
      Inc(r);
  if (Result.SetSize(r) > 0) then
  for i := High(Self) downto 0 do
    if (Self[i] < target) then
      Result[r.Decrement] := Self[i];
end;

{==============================================================================]
  <ExtractUpon>
  @action: Returns a new array containing all elements greater than or equal to `target`, preserving their original order.
  @note: Uses a two-pass count-and-reverse-fill approach via `r.Decrement`.
[==============================================================================}
function MArrayHelper.ExtractUpon(const target: MType): MArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to High(Self) do
    if (Self[i] >= target) then
      Inc(r);
  if (Result.SetSize(r) > 0) then
  for i := High(Self) downto 0 do
    if (Self[i] >= target) then
      Result[r.Decrement] := Self[i];
end;

{==============================================================================]
  <ExtractUntil>
  @action: Returns a new array containing all elements strictly less than `target`, preserving their original order.
  @note: Records matching indices into temporary array `r` (`s` matches) before copying elements into `Result`.
[==============================================================================}
function MArrayHelper.ExtractUntil(const target: MType): MArray; overload;
var
  i, s: Integer;
  r: TIntegerArray;
begin
  s := 0;
  for i := 0 to r.Alloc(Self.Length) do
    if (Self[i] < target) then
      r[s.Increase] := i;
  for i := 0 to Result.Alloc(s) do
    Result[i] := Self[r[i]];
end;

{==============================================================================]
  <ExtractFrom>
  @action: Returns a new array containing all elements greater than or equal to `target`, preserving their original order.
  @note: Collects matching indices in `r` first, then builds `Result` of length `s`.
[==============================================================================}
function MArrayHelper.ExtractFrom(const target: MType): MArray; overload;
var
  i, s: Integer;
  r: TIntegerArray;
begin
  s := 0;
  for i := 0 to r.Alloc(Self.Length) do
    if (Self[i] >= target) then
      r[s.Increase] := i;
  for i := 0 to Result.Alloc(s) do
    Result[i] := Self[r[i]];
end;

{==============================================================================]
  <Extractify>
  @action: Extracts all elements from the array that fall within the inclusive range [`aMin`, `aMax`] and returns them as a new array.
  @note: Performs a linear $O(N)$ scan across the array. Pre-allocates memory using `Result.Alloc(Self.Length)` to avoid repeated dynamic array reallocations during insertion,
         then truncates the result array to the actual count of extracted items (`l`) before returning.
[==============================================================================}
function MArrayHelper.Extractify(const aMin, aMax: MType): MArray; overload;
var
  i, l: Integer;
begin
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if ((Self[i] >= aMin) and (Self[i] <= aMax)) then
      Result[l.Increase] := Self[i];
  if (l < Result.Length) then
    SetLength(Result, l);
end;

{==============================================================================]
  <ExtractifyMax>
  @action: Extracts all elements less than or equal to target (allows target
           and everything below it) and returns them as a new array.
  @note:   Non-mutating counterpart to AllowMax. Pre-allocates capacity up to
           Self.Length via Result.Alloc, then truncates to the actual count
           of extracted items.
[==============================================================================}
function MArrayHelper.ExtractifyMax(const target: MType): MArray; overload;
var
  i, l: Integer;
begin
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i] <= target) then
      Result[l.Increase] := Self[i];
  if (l < Result.Length) then
    SetLength(Result, l);
end;

{==============================================================================]
  <ExtractifyMin>
  @action: Extracts all elements greater than or equal to target (allows
           target and everything above it) and returns them as a new array.
  @note:   Non-mutating counterpart to AllowMin. Pre-allocates capacity up to
           Self.Length via Result.Alloc, then truncates to the actual count
           of extracted items.
[==============================================================================}
function MArrayHelper.ExtractifyMin(const target: MType): MArray; overload;
var
  i, l: Integer;
begin
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i] >= target) then
      Result[l.Increase] := Self[i];
  if (l < Result.Length) then
    SetLength(Result, l);
end;

{==============================================================================]
  <Filterify>
  @action: Filters out all elements from the array that fall within the inclusive range [`aMin`, `aMax`],
           returning a new array with only the elements outside this range.
  @note: Acts as the logical inverse of `Extractify`. Pre-allocates capacity up to `Self.Length` to minimize memory allocation overhead during iteration,
         followed by a final truncation (`SetLength`) to fit the count of retained elements (`l`).
[==============================================================================}
function MArrayHelper.Filterify(const aMin, aMax: MType): MArray; overload;
var
  i, l: Integer;
begin
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not ((Self[i] >= aMin) and (Self[i] <= aMax)) then
      Result[l.Increase] := Self[i];
  if (l < Result.Length) then
    SetLength(Result, l);
end;

{==============================================================================]
  <FilterifyMax>
  @action: Extracts all elements strictly greater than target (denies target
           and everything below it) and returns them as a new array.
  @note:   Non-mutating counterpart to DenyMax. Pre-allocates capacity up to
           Self.Length via Result.Alloc, then truncates to the actual count
           of extracted items.
[==============================================================================}
function MArrayHelper.FilterifyMax(const target: MType): MArray; overload;
var
  i, l: Integer;
begin
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i] > target) then
      Result[l.Increase] := Self[i];
  if (l < Result.Length) then
    SetLength(Result, l);
end;

{==============================================================================]
  <FilterifyMin>
  @action: Extracts all elements strictly less than target (denies target and
           everything above it) and returns them as a new array.
  @note:   Non-mutating counterpart to DenyMin. Pre-allocates capacity up to
           Self.Length via Result.Alloc, then truncates to the actual count
           of extracted items.
[==============================================================================}
function MArrayHelper.FilterifyMin(const target: MType): MArray; overload;
var
  i, l: Integer;
begin
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i] < target) then
      Result[l.Increase] := Self[i];
  if (l < Result.Length) then
    SetLength(Result, l);
end;

{==============================================================================]
  <Superlatives>
  @action: Returns a new MArray containing only the elements that strictly
           exceed the current running extreme, walked left to right. Direction
           (ascending/descending) is inferred once from Self[0] vs Self[High] and
           fixed for the whole pass — the array itself need not be monotonic.
  @note: Ties at the endpoints (Self[0] = Self[High]) resolve to the
         ascending branch. Comparisons are strict, so plateaus never add a
         second record at the same value. Ordered-only tier (uses </>).
[==============================================================================}
function MArrayHelper.Superlatives: MArray; overload;
var
  h, i, r: Integer;
begin
  h := High(Self);
  if (Result.SetSize(h + 1) = 0) then
    Exit;
  Result[0] := Self[0];
  r := 0;
  case (Self[0] > Self[h]) of
    False:
    for i := 1 to h do
      if (Self[i] > Result[r]) then
        Result[r.Increment] := Self[i];
    True:
    for i := 1 to h do
      if (Self[i] < Result[r]) then
        Result[r.Increment] := Self[i];
  end;
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <Retain>
  @action: Returns a new array holding the elements of Self that satisfy `Self[i] <op> operand`, in their
           original order.
  @note: `op` is one of '=', '<>', '<', '<=', '>', '>='; the default is '=' (`Retain(x)` returns every element equal to x).
         The operator is resolved once before the loop, so each comparison has its own specialized loop.
         An unrecognized `op` returns an empty array without raising an error.
         Non-mutating. O(n). Ordered-only tier (the '<', '<=', '>' and '>=' branches need ordering).
[==============================================================================}
function MArrayHelper.Retain(const operand: MType; const op: string = '='): MArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (Self.Length > 0) then
  case op of
    '=':
    for i := 0 to Result.Alloc(Self.Length) do
      if (Self[i] = operand) then
        Result[r.Increase] := Self[i];
    '<':
    for i := 0 to Result.Alloc(Self.Length) do
      if (Self[i] < operand) then
        Result[r.Increase] := Self[i];
    '>':
    for i := 0 to Result.Alloc(Self.Length) do
      if (Self[i] > operand) then
        Result[r.Increase] := Self[i];
	'<>':
    for i := 0 to Result.Alloc(Self.Length) do
      if (Self[i] <> operand) then
        Result[r.Increase] := Self[i];
    '<=':
    for i := 0 to Result.Alloc(Self.Length) do
      if (Self[i] <= operand) then
        Result[r.Increase] := Self[i];
    '>=':
    for i := 0 to Result.Alloc(Self.Length) do
      if (Self[i] >= operand) then
        Result[r.Increase] := Self[i];
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <QuickElect>
  @action: Returns the element that would occupy position K if Self were
           sorted, without fully sorting Self.
  @note: Bare verb, mutating — Self's element order is partially rearranged
         as a side effect (unspecified beyond "aK-th position holds the
         correct value"), the same contract as C++'s nth_element. Iterative
         Hoare-partition quickselect; average O(N), worst case O(N^2) on
         adversarial input, no allocation. K is 0-based; caller must
         ensure 0 <= K < Self.Length.
[==============================================================================}
function MArrayHelper.QuickElect(const K: Integer; const oAscending: Boolean = True): MType; overload;
var
  s, l, h, i, j, m: Integer;
  v: MType;
begin
  s := Self.Length;
  l := 0;
  h := (s - 1);
  case oAscending of
    True:
    repeat
      if (l = h) then
        Exit(Self[l]);
      m := ((l + h) shr 1);
      v := Self[m];
      i := l;
      j := h;
      while (i <= j) do
      begin
        while (Self[i] < v) do
          Inc(i);
        while (Self[j] > v) do
          Dec(j);
        if (i <= j) then
          Self.Switch(i.Increase, j.Decrease);
      end;
      if (K <= j) then
        h := j
      else if (K >= i) then
        l := i
      else
        Exit(Self[K]);
    until False;
    False:
    repeat
      if (l = h) then
        Exit(Self[l]);
      m := ((l + h) shr 1);
      v := Self[m];
      i := l;
      j := h;
      while (i <= j) do
      begin
        while (Self[i] > v) do
          Inc(i);
        while (Self[j] < v) do
          Dec(j);
        if (i <= j) then
          Self.Switch(i.Increase, j.Decrease);
      end;
      if (K <= j) then
        h := j
      else if (K >= i) then
        l := i
      else
        Exit(Self[K]);
    until False;
  end;
end;

{==============================================================================]
  <QuickSelect>
  @action: Finds the element of 0-based rank K in the chosen order and returns
           it. With oAscending = True, K = 0 is the smallest value and
           K = High(Self) the largest; with oAscending = False the ranking
           is reversed (K = 0 is the largest). Works on unsorted input.
  @note: Mutating: Self is partially reordered in place (Hoare partitioning,
         narrowing toward K). On return Self[K] holds the result, nothing
         before it ranks after it, and nothing after it ranks before it,
         but each side is otherwise unsorted. Pass a copy to keep the
         original order. Not stable. Ordered-only: needs just < and >.
         O(n) average, O(n^2) worst case (middle-element pivot). K must be
         within 0..High(Self); an empty Self or out-of-range K is not
         guarded and fails on the final Self[K] read. Float arrays
         containing NaN give undefined ranks.
[==============================================================================}
function MArrayHelper.QuickSelect(const K: Integer; const oAscending: Boolean = True): MType; overload;
var
  L, H, i, j: Integer;
  P: MType;
begin
  L := 0;
  H := High(Self);
  while (L < H) do
  begin
    P := Self[(L + H) div 2];
    i := L;
    j := H;
    repeat
      while ((oAscending and (Self[i] < P)) or ((not oAscending) and (Self[i] > P))) do
        Inc(i);
      while ((oAscending and (Self[j] > P)) or ((not oAscending) and (Self[j] < P))) do
        Dec(j);
      if (i <= j) then
        Self.Switch(i.Increase, j.Decrease);
    until (i > j);
    if (K <= j) then
      H := j
    else if (K >= i) then
      L := i
    else
      Break;
  end;
  Result := Self[K];
end;

{==============================================================================]
  <Refined>
  @action: Returns a sorted, deduplicated copy of the array containing only
           elements within the inclusive range [rMinimum, rMaximum].
  @note: Returns an empty array if the source is empty or rMinimum > rMaximum.
         Time complexity is O(n log n) due to sorting; early-exits once elements exceed rMaximum.
[==============================================================================}
function MArrayHelper.Refined(const rMinimum, rMaximum: MType): MArray; overload;
var
  i, r: Integer;
begin
  if ((Self.Length = 0) or (rMinimum > rMaximum)) then
    Exit([]);
  Result := Self.QuickSorted;
  r := 0;
  for i := 0 to High(Self) do
    if (Result[i] > rMaximum) then
      Break
    else if ((Result[i] >= rMinimum) and ((r = 0) or (Result[i] <> Result[r - 1]))) then
      Result[r.Increase] := Result[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <Elide>
  @action: Removes the elements at the given indices from Self in place,
           preserving the order of the rest, and returns the new length.
  @note: Indices may be unsorted; duplicates and out-of-range values are
         ignored. indices is not modified. With no valid indices, Self is
         left unchanged.
[==============================================================================}
function MArrayHelper.Elide(const indices: TIntegerArray): Integer; overload;
var
  r: TIntegerArray;
  i, c, m, s: Integer;
begin
  s := Self.Length;
  if (s = 0) then
    Exit(0);
  r := indices.Refined(0, (s - 1));
  m := r.Length;
  if (m = 0) then
    Exit(s);
  Result := r[0];
  c := 0;
  for i := r[0] to (s - 1) do
    if ((c < m) and (i = r[c])) then
      Inc(c)
    else
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <Elided>
  @action: Returns a copy of Self with the elements at the given indices left
           out, preserving the original order of the rest.
  @note: Self and indices are not modified. Indices may be unsorted; duplicates
         and out-of-range values are ignored. No valid indices gives a full
         copy; an empty Self, or every index listed, gives an empty array.
         Average time is O(n + k log k) for k indices.
[==============================================================================}
function MArrayHelper.Elided(const indices: TIntegerArray): MArray; overload;
var
  r: TIntegerArray;
  m, i, c, l, s: Integer;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  r := indices.Refined(0, (s - 1));
  m := r.Length;
  if (m = 0) then
    Exit(Self.Copy);
  if (m = s) then
    Exit([]);
  c := 0;
  l := 0;
  for i := 0 to Result.Alloc(s) do
    if ((c < m) and (i = r[c])) then
      Inc(c)
    else
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;
{$ENDIF}
