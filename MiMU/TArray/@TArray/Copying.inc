{$IFDEF HELPERS}
function Copy(const index: Integer = 0; const count: Integer = 2147483647): MArray; overload;
function Copy(const sIndices: TRange): MArray; overload;
function Doublet(const fromIndex: Integer = 0; const toIndex: Integer = 2147483647): MArray; overload;
function Duplicate(const xTimes: Integer = 1): MArray; overload;
function Elements(const returnIDs: TIntegerArray; const returnSort: Boolean = True): MArray; overload;
function EndWith(const aItem: MType): MArray; overload;
function EndWith(const aItem: MArray): MArray; overload;
function FromLeft(const count: Integer; const index: Integer = 2147483647): MArray; overload;
function FromRight(const count: Integer; const index: Integer = 0): MArray; overload;
function Gather(const ID: TIntegerArray): MArray; overload;
function Get: MArray; overload;
function Get(const ID: TIntegerArray): MArray; overload;
function Get(const ID: TRange): MArray; overload;
function Get(const gMask: TBooleanArray): MArray; overload;
function Next(const index: Integer; const count: Integer = 2147483647): MArray; overload;
function Piece(const sIndexes: TRange): MArray; overload;
function Previous(const index: Integer; const count: Integer = 2147483647): MArray; overload;
function Qet(const ID: TRange): MArray; overload;
function Qet: MArray; overload;
function Qet(const ID: TIntegerArray): MArray; overload;
function Qet(const gMask: TBooleanArray): MArray; overload;
function Replica(const oAscending: Boolean = True): MArray; overload;
function Replicate(const index: Integer = 0; const count: Integer = 2147483647): MArray; overload;
function Ret(const sIndices: TRange): MArray; overload;
function Ret(const sIndices: TIntegerArray): MArray; overload;
function Ret(const sStart: Integer = 0; const sSize: Integer = 2147483647): MArray; overload;
function Slice(const r: TRange): MArray; overload;
function Slice(const r: TRangeArray): MArray; overload;
function Slice(const iStart, iStop: Integer): MArray; overload;
function StartWith(const aItem: MType): MArray; overload;
function StartWith(const aItem: MArray): MArray; overload;
function Take(const index: Integer = 0; const count: Integer = 2147483647): MArray; overload;
function Take(const ID: TIntegerArray): MArray; overload;
function Zelf(const sIndices: TIntegerArray): MArray; overload;
function Zelf(const sIndices: TRange): MArray; overload;
function Zelf(const gMask: TBooleanArray): MArray; overload;
function Zelf: MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Copy>
  @action: Returns copy of an array arr.
  @note: Contains support for starting index and count. -1 count uses Length(arr)!
[==============================================================================}
function MArrayHelper.Copy(const index: Integer = 0; const count: Integer = 2147483647): MArray; overload;
var
  i, c, l: Integer;
begin
  l := Self.Length;
  if (index < l) then
  begin
    i := Max(index, 0);
    c := count;
    if ((i + c) > l) then
      c := (l - i);
    for l := 0 to Result.Alloc(c) do
      Result[l] := Self[l + i];
  end else
    SetLength(Result, 0);
end;

{==============================================================================]
  <Copy>
  @action: Returns a slice of the array defined by sIndices, reversed if descending.
  @note: Uses System.Copy starting at sIndices.Minimum for sIndices.Size elements,
         then reverses Result in place via Result.Reverse when start > stop.
[==============================================================================}
function MArrayHelper.Copy(const sIndices: TRange): MArray; overload;
begin
  Result := System.Copy(Self, sIndices.Minimum, sIndices.Size);
  if (sIndices.start > sIndices.stop) then
    Result.Reverse;
end;

{==============================================================================]
  <Doublet>
  @action: Returns a sub-array (slice) defined by the specified index range.
  @note  : Creates and returns a new MArray containing elements from
           fromIndex to toIndex (inclusive).
           If Self is empty (High = -1), returns [].
[==============================================================================}
function MArrayHelper.Doublet(const fromIndex: Integer = 0; const toIndex: Integer = 2147483647): MArray; overload;
var
  h: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  Result := Self.Get(TRange.Construct(fromIndex.Clamp(0, h), toIndex.Clamp(0, h)));
end;

{==============================================================================]
  <Duplicate>
  @action: Returns copy of an array arr.
  @note: None.
[==============================================================================}
function MArrayHelper.Duplicate(const xTimes: Integer = 1): MArray; overload;
var
  m, i, j, l: Integer;
begin
  l := Self.Length;
  m := Max(0, xTimes);
  if (Result.SetSize(m * l) > 0) then
  for i := 0 to (m - 1) do
    for j := 0 to (l - 1) do
      Result[(i * l) + j] := Self[j];
end;

{==============================================================================]
  <Elements>
  @action: Returns copy of an array arr.
  @note: None.
[==============================================================================}
function MArrayHelper.Elements(const returnIDs: TIntegerArray; const returnSort: Boolean = True): MArray; overload;
var
  h, i, j, l, c, s: Integer;
  r: TIntegerArray;
begin
  if (Self.Empty or returnIDs.Empty) then
    Exit([]);
  if returnSort then
    r := returnIDs.QuickSorted
  else
    r := returnIDs.Copy;
  h := High(r);
  s := Result.Alloc(Self.Size);
  l := 0;
  c := 0;
  for i := 0 to s do
  case ((c > h) or (r[c] > s)) of
    False:
    for j := c to h do
      if not (r[j] = i) then
      begin
        c := (j + IfThen((r[j] < 0), 1, 0));
        Break;
      end else
        Result[l.Increase] := Self[i];
    True: Break;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <EndWith>
  @action: Returns a new array containing the elements of the current array
           from index 0 up to and including the last occurrence of aItem.
  @note: If aItem is not found, the resulting array length will be zero
         or reflect the final decremented index state. No explicit
         validation is performed for a missing match. Element order
         remains unchanged.
[==============================================================================}
function MArrayHelper.EndWith(const aItem: MType): MArray; overload;
var
  l, r: Integer;
begin
  l := Self.Length;
  while (l.Decrement > -1) do
    if (Self[l] = aItem) then
      Break;
  for r := 0 to Result.Alloc(l + 1) do
    Result[r] := Self[r];
end;

{==============================================================================]
  <EndWith>
  @action: Returns a new array containing the elements of the current array
           from index 0 up to and including the last occurrence of any
           element contained in aItem.
  @note: If either the source array or aItem is empty, an empty array
         is returned. If no matching element is found, no explicit
         guard is applied and the result depends on the final index
         value after backward traversal. Element order is preserved.
[==============================================================================}
function MArrayHelper.EndWith(const aItem: MArray): MArray; overload;
var
  l, r: Integer;
begin
  l := Self.Length;
  if ((l > 0) and (aItem.Length > 0)) then
  begin
    while (l.Decrement > -1) do
      if aItem.Contains(Self[l]) then
        Break;
    for r := 0 to Result.Alloc(l + 1) do
      Result[r] := Self[r];
  end else
    SetLength(Result, 0);
end;

{==============================================================================]
  <FromLeft>
  @action: Returns count of array items from left-side by index.
  @note: None
[==============================================================================}
function MArrayHelper.FromLeft(const count: Integer; const index: Integer = 2147483647): MArray; overload;
var
  m: Integer;
  a, r, i: TRange;
begin
  m := Min(High(Self), index);
  a.Build(0, High(Self));
  if ((count > 0) and a.Intersect(r.Create((m - count), (m - 1)), i)) then
    Result := Self.Copy(i.start, ((i.stop - i.start) + 1))
  else
    SetLength(Result, 0);
end;

{==============================================================================]
  <FromRight>
  @action: Returns count of array items from right-side by index.
  @note: None
[==============================================================================}
function MArrayHelper.FromRight(const count: Integer; const index: Integer = 0): MArray; overload;
var
  m: Integer;
  a, r, i: TRange;
begin
  m := Max(0, index);
  a.Build(0, High(Self));
  if ((count > 0) and a.Intersect(r.Create((m + 1), (m + count)), i)) then
    Result := Self.Copy(i.start, ((i.stop - i.start) + 1))
  else
    SetLength(Result, 0);
end;

{==============================================================================]
  <Gather>
  @action: Gathers elements from the array at the specified index positions (ID).
  @note: Clamps out-of-bounds indices to valid array bounds and preserves duplicate index references.
[==============================================================================}
function MArrayHelper.Gather(const ID: TIntegerArray): MArray; overload;
var
  l, i: Integer;
  s: TIntegerArray;
begin
  if ((Self.Length = 0) or (ID.Length = 0)) then
    Exit([]);
  s := ID.QuickSorted;
  s.BinaryClamp(0, High(Self));
  if (Result.SetSize(s.Length) = 0) then
    Exit;
  s.Compact;
  l := 0;
  for i := 0 to High(ID) do
    if s.BinaryHave(ID[i]) then
      Result[l.Increase] := Self[ID[i]];
  SetLength(Result, l);
end;

{==============================================================================]
  <Get>
  @action: Copy of an array arr.
  @note: Just an alternative.
[==============================================================================}
function MArrayHelper.Get: MArray; overload;
var
  a: MType;
  i: Integer;
begin
  SetLength(Result, Self.Size);
  i := 0;
  for a in Self do
    Result[i.Increase] := a;
 end;

{==============================================================================]
  <Get>
  @action: Outputs array of items from arr by indexes (IDs).
  @note: Unsafe method! No safety checking.
[==============================================================================}
function MArrayHelper.Get(const ID: TIntegerArray): MArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(ID.Size) do
    Result[i] := Self[ID[i]];
end;

{==============================================================================]
  <Get>
  @action: Outputs array of items from arr by indexes (IDs).
  @note: Unsafe method! No safety checking.
[==============================================================================}
function MArrayHelper.Get(const ID: TRange): MArray; overload;
var
  i, a: Integer;
begin
  SetLength(Result, ID.Size);
  a := 0;
  case ID.Asceal of
    True:
    for i := ID.start to ID.stop do
      Result[a.Increase] := Self[i];
	False:
    for i := ID.start downto ID.stop do
      Result[a.Increase] := Self[i];
  end;
end;

{==============================================================================]
  <Get>
  @action: Returns a new array containing the elements of Self where gMask is True.
  @note: Non-mutating. Scans up to Min(Length(gMask), Length(Self)) indices;
         extra mask or source elements are ignored.
[==============================================================================}
function MArrayHelper.Get(const gMask: TBooleanArray): MArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Min(gMask.Length, Self.Length)) do
    if gMask[i] then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <Next>
  @action: Returns next items from array by index and count.
  @note: None.	
[==============================================================================}
function MArrayHelper.Next(const index: Integer; const count: Integer = 2147483647): MArray; overload;
var
  i: Integer;
begin
  case ((index >= 0) and (index < (Self.Size - 1)) and (count > 0)) of
    True:
    for i := 0 to Result.Alloc(Min((Self.Size - (index + 1)), count)) do
      Result[i] := Self[(index + 1) + i];
    False: SetLength(Result, 0);
  end;
end;

{==============================================================================]
  <Piece>
  @action: Returns a new MArray containing the slice of Self specified by
           sIndexes, reversing the order when sIndexes is descending.
  @note: Uses Copy with sIndexes.Size elements; copies from
         sIndexes.start when Asceal is True, or from sIndexes.stop and applies
         Reversed when False.
[==============================================================================}
function MArrayHelper.Piece(const sIndexes: TRange): MArray; overload;
var
  s: Integer;
begin
  s := Result.SetSize(sIndexes.Size);
  Move(Self[sIndexes.Minimum], Result[0], (s * SizeOf(MType)));
  if sIndexes.Descending then
    Result.Reverse;
end;

{==============================================================================]
  <Previous>
  @action: Returns previous array items from index by count.
  @note: None.
[==============================================================================}
function MArrayHelper.Previous(const index: Integer; const count: Integer = 2147483647): MArray; overload;
var
  m, i: Integer;
begin
  if ((index > 0) and (index < Self.Size) and (count > 0)) then
  begin
    m := Max(0, (index - count));
    for i := 0 to Result.Alloc(((index - 1) - m) + 1) do
      Result[i] := Self[m + i];
  end else
    SetLength(Result, 0);
end;

{==============================================================================]
  <Qet>
  @action: Extracts a sub-array (slice) from the integer array based on a given range (TRange),
           supporting both ascending and descending index traversal.
  @note: Automatically handles the direction of the range (ascending when start <= stop, descending when start > stop).
         Ensure that TRange indices are within the valid bounds of the array to prevent out-of-bounds exceptions.
[==============================================================================}
function MArrayHelper.Qet(const ID: TRange): MArray; overload;
var
  i: Integer;
begin
  SetLength(Result, ID.Size);
  case (ID.start <= ID.stop) of
    True:
    for i := ID.start to ID.stop do
      Result[i - ID.start] := Self[i];
	  False:
    for i := ID.start downto ID.stop do
      Result[ID.start - i] := Self[i];
  end;
end;

{==============================================================================]
  <Qet>
  @action: Copy of an array arr.
  @note: Just an alternative.
[==============================================================================}
function MArrayHelper.Qet: MArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(Self.Length) do
    Result[i] := Self[i];
 end;
 
{==============================================================================]
  <Qet>
  @action: Outputs array of items from arr by indexes (IDs).
  @note: Unsafe method! No safety checking.
[==============================================================================}
function MArrayHelper.Qet(const ID: TIntegerArray): MArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(ID.Length) do
    Result[i] := Self[ID[i]];
end;

{==============================================================================]
  <Qet>
  @action: Returns a new array containing the elements of Self where gMask is True.
  @note: Unsafe method! No safety checking. Assumes Length(gMask) <= Length(Self).
[==============================================================================}
function MArrayHelper.Qet(const gMask: TBooleanArray): MArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(gMask.Length) do
    if gMask[i] then
	  Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <Replica>
  @action: Returns a new array containing the same elements as the current
           array, ordered according to the specified sorting direction.
  @note:   - If `oAscending` is True (default), the returned array is sorted
             in ascending order.
           - If `oAscending` is False, the returned array is sorted in
             descending order.
           - The original array remains unchanged.
           - This function creates a sorted copy (non-destructive).
[==============================================================================}
function MArrayHelper.Replica(const oAscending: Boolean = True): MArray; overload;
begin
  Result := Self.Get(Self.ID(oAscending));
end;

{==============================================================================]
  <Replicate>
  @action: Returns a new array containing a contiguous slice of elements
           copied from the current array, starting at `index` and
           including up to `count` elements.
  @note: - If `index` is greater than or equal to the array length,
           an empty array is returned.
         - Negative `index` values are treated as 0.
         - If `count` exceeds the available number of elements,
           it is clamped to the remaining length.
         - The original array remains unchanged.
         - The default `count` value (MaxInt) effectively means
           “copy until the end”.
[==============================================================================}
function MArrayHelper.Replicate(const index: Integer = 0; const count: Integer = 2147483647): MArray; overload;
var
  i, l: Integer;
begin
  l := Self.Length;
  if (index >= l) then
    Exit([]);
  i := Max(index, 0);
  for l := 0 to Result.Alloc(IfThen(((i + count) > l), (l - i), count)) do
    Result[l] := Self[l + i];
end;

{==============================================================================]
  <Ret>
  @action: Copies a slice of the array defined by a TRange, in forward or reverse order.
  @note: Pre-allocates Result to sIndices.Size. When start > stop, elements are
         copied in descending order; assumes bounds are valid (no range checks).
[==============================================================================}
function MArrayHelper.Ret(const sIndices: TRange): MArray; overload;
var
  i: Integer;
begin
  SetLength(Result, sIndices.Size);
  case (sIndices.start > sIndices.stop) of
    False:
    for i := sIndices.start to sIndices.stop do
      Result[i - sIndices.start] := Self[i];
    True:
    for i := sIndices.start downto sIndices.stop do
      Result[sIndices.start - i] := Self[i];
  end;
end;

{==============================================================================]
  <Ret>
  @action: Returns a new array containing elements gathered from Self at sIndices.
  @note: Allocates Result via Result.Alloc(sIndices.Length) and copies Self[sIndices[i]]
         in order; assumes all indices in sIndices are within Self's bounds.
[==============================================================================}
function MArrayHelper.Ret(const sIndices: TIntegerArray): MArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(sIndices.Length) do
    Result[i] := Self[sIndices[i]];
end;

{==============================================================================]
  <Ret>
  @action: Returns a forward slice of Self starting at sStart with up to sSize elements.
  @note: Defaults to sStart = 0 and sSize = High(Int32); sizes Result via
         Result.Alloc(Min(Self.Length - sStart, sSize)) and copies Self[sStart + i].
         Assumes sStart is within bounds and Alloc returns the inclusive high index.
[==============================================================================}
function MArrayHelper.Ret(const sStart: Integer = 0; const sSize: Integer = 2147483647): MArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(Min((Self.Length - sStart), sSize)) do
    Result[i] := Self[sStart + i];
end;

{==============================================================================]
  <Slice>
  @action: Returns array slice with TRange r.
  @note: Make sure you use correct indexes and there is enough buffer in array!
         No safety checks for this function.
[==============================================================================}
function MArrayHelper.Slice(const r: TRange): MArray; overload;
var
  i: Integer;
begin
  SetLength(Result, r.Size);
  case r.Asceal of
    True:
    for i := r.start to r.stop do
      Result[i - r.start] := Self[i];
    False:
    for i := r.start downto r.stop do
      Result[i - r.start] := Self[i];
  end;
end;

{==============================================================================]
  <Slice>
  @action: Returns array slice with multiple TRanges by r.
  @note: Make sure you use correct indexes and there is enough buffer in array!
         No safety checks for this function.
[==============================================================================}
function MArrayHelper.Slice(const r: TRangeArray): MArray; overload;
var
  i, j, l: Integer;
begin
  if r.Empty then
    Exit([]);
  l := 0;
  for i := 0 to High(r) do
    l := (l + r[i].Size);
  SetLength(Result, l);
  for i := High(r) downto 0 do
  case r[i].Asceal of
    True:
    for j := r[i].stop downto r[i].start do
      Result[l.Decrement] := Self[j];
    False:
    for j := r[i].stop to r[i].start do
      Result[l.Decrement] := Self[j];
  end;
end;

{==============================================================================]
  <Slice>
  @action: Returns a new array containing the elements of Self from iStart to
           iStop inclusive, reversing order when iStart > iStop.
  @note: Non-mutating. Bounds are clamped to [0..High(Self)]; returns [] if
         Self is empty or the clamped segment does not intersect [0..High(Self)].
         Full-length ascending slices return Self.Copy.
[==============================================================================}
function MArrayHelper.Slice(const iStart, iStop: Integer): MArray; overload;
var
  a, b, h, s, i, r: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  case (iStart <= iStop) of
    True:
    begin
      a := Max(iStart, 0);
      b := Min(iStop, h);
      if (a > b) then
        Exit([]);
      s := ((b - a) + 1);
      if (s = (h + 1)) then
        Exit(Self.Copy);
      Result := Self.Copy(a, s);
    end;
    False:
    begin
	  a := Min(iStart, h);
      b := Max(iStop, 0);
      if (a < b) then
        Exit([]);
      SetLength(Result, ((a - b) + 1));
      r := 0;
      for i := a downto b do
        Result[r.Increase] := Self[i];
    end;
  end;
end;

{==============================================================================]
  <StartWith>
  @action: Returns a new array containing the elements of the current array
           starting from the first occurrence of aItem through to the end
           of the array. The matching element is included in the result.
  @note: If aItem is not found, the resulting array length will be
         (Length - (-1)), which may not be the intended behavior.
         No explicit check is performed for a missing match.
         The operation preserves original element order.
[==============================================================================}
function MArrayHelper.StartWith(const aItem: MType): MArray; overload;
var
  i, l, r: Integer;
begin
  l := Self.Length;
  i := -1;
  while (i.Increment < l) do
    if (Self[i] = aItem) then
      Break;
  SetLength(Result, (l - i));
  for r := i to (l - 1) do
    Result[r - i] := Self[r];
end;

{==============================================================================]
  <StartWith>
  @action: Returns a new array containing the elements of the current array
           starting from the first occurrence of any element contained in
           aItem through to the end of the array. The matching element is
           included in the result.
  @note: If either the source array or aItem is empty, an empty array
         is returned. If no matching element is found, no explicit
         guard is applied and the resulting length depends on the
         computed index value. Element order is preserved.
[==============================================================================}
function MArrayHelper.StartWith(const aItem: MArray): MArray; overload;
var
  i, l, r: Integer;
begin
  l := Self.Length;
  if ((l > 0) and (aItem.Length > 0)) then
  begin
    i := -1;
    while (i.Increment < l) do
      if aItem.Contains(Self[i]) then
        Break;
    SetLength(Result, (l - i));
    for r := i to (l - 1) do
      Result[r - i] := Self[r];
  end else
    SetLength(Result, 0);
end;

{==============================================================================]
  <Take>
  @action: Returns copy of an array arr.
  @note: Contains support for starting index and count. -1 count uses Length(arr)!
[==============================================================================}
function MArrayHelper.Take(const index: Integer = 0; const count: Integer = 2147483647): MArray; overload;
var
  i, s, c: Integer;
begin
  if (count > 0) then
  begin
    if (index < 0) then
      c := Result.SetSize(index + count)
    else
      c := Result.SetSize(Min(count, (Self.Size - index)));
    s := Max(0, index);
    for i := s to ((s + c) - 1) do
      Result[i - s] := Self[i];
  end else
    SetLength(Result, 0);
end;

{==============================================================================]
  <Take>
  @action: Outputs array of items from arr by indexes (ID).
  @note: Ignores invalid ID's (doesn't include those to result, they will be left out).
[==============================================================================}
function MArrayHelper.Take(const ID: TIntegerArray): MArray; overload;
var
  i, h, r: Integer;
begin
  r := 0;
  h := High(Self);
  if ((h > -1) and ID.Populated) then
  for i := 0 to Result.Alloc(ID.Size) do
    if ((ID[i] <= h) and (ID[i] > -1)) then
      Result[r.Increase] := Self[ID[i]];
  SetLength(Result, r);
end;

{==============================================================================]
  <Zelf>
  @action: Returns a new array containing the elements of Self at the valid
           indices listed in sIndices, preserving their order.
  @note: Non-mutating. Out-of-range indices are ignored; duplicates and
         permutations are allowed. Empty Self, empty sIndices, or no valid
         indices return [].
[==============================================================================}
function MArrayHelper.Zelf(const sIndices: TIntegerArray): MArray; overload;
var
  i, h, s, l, r: Integer;
begin
  h := High(Self);
  if ((h = -1) or (sIndices.Length = 0)) then
    Exit([]);
  l := 0;
  for s in sIndices do
    if ((s >= 0) and (s <= h)) then
      Inc(l);
  r := 0;
  if (Result.SetSize(l) > 0) then
  for s in sIndices do
    if ((s >= 0) and (s <= h)) then
      Result[r.Increase] := Self[s];
end;

{==============================================================================]
  <Zelf>
  @action: Returns a new array containing the elements of Self within the
           inclusive index range sIndices, reversing order when Descending is
           True.
  @note: Non-mutating. Bounds are clamped to [0..High(Self)]; returns [] if
         Self is empty or the clamped range is empty. Full-range ascending
         slices return Self.Copy.
[==============================================================================}
function MArrayHelper.Zelf(const sIndices: TRange): MArray; overload;
var
  a, b, h, s, i, r: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  a := Max(sIndices.Minimum, 0);
  b := Min(sIndices.Maximum, h);
  if (a > b) then
    Exit([]);
  s := ((b - a) + 1);
  if sIndices.Descending then
  begin
    SetLength(Result, s);
    r := 0;
    for i := b downto a do
      Result[r.Increase] := Self[i];
    Exit;
  end;
  if (s = (h + 1)) then
    Exit(Self.Copy);
  Result := Self.Copy(a, s);
end;

{==============================================================================]
  <Zelf>
  @action: Returns a new array containing the elements of Self where gMask is
           True.
  @note: Non-mutating. Scans up to Min(Length(gMask), Length(Self)) indices;
         extra mask or source elements are ignored. Returns [] if no elements
         match, or a copy of Self if all elements are selected by a mask at
         least as long as Self.
[==============================================================================}
function MArrayHelper.Zelf(const gMask: TBooleanArray): MArray; overload;
var
  i, l, c, r, s, m: Integer;
begin
  s := Self.Length;
  m := gMask.Length;
  l := Min(m, s);
  if (l = 0) then
    Exit([]);
  c := 0;
  for i := 0 to (l - 1) do
    if gMask[i] then
      Inc(c);
  if (c = 0) then
    Exit([]);
  if ((c = s) and (m >= s)) then
    Exit(Self.Copy);
  SetLength(Result, c);
  r := 0;
  for i := 0 to (l - 1) do
    if gMask[i] then
      Result[r.Increase] := Self[i];
end;

function MArrayHelper.Zelf: MArray; overload;
begin
  if (Self.Length = 0) then
    Exit([]);
  Result := Self.Copy;
end;
{$ENDIF}
