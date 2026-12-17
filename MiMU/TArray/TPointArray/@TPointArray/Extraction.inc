{$IFDEF HELPERS}
function AllX: TIntegerArray; overload;
function AsXs: TIntegerArray; overload;
function GetX: TIntegerArray; overload;
function JustX: TIntegerArray; overload;
function ToX: TIntegerArray; overload;
function ToXs: TIntegerArray; overload;
function XList: TIntegerArray; overload;
function Xrray: TIntegerArray; overload;
function XValues: TIntegerArray; overload;
function Xs: TIntegerArray; overload;

function Xs(const aBox: TBox): TIntegerArray; overload;

function Yd(const aIndices: TIntegerArray): TIntegerArray; overload;

function AllY: TIntegerArray; overload;
function AsYs: TIntegerArray; overload;
function GetY: TIntegerArray; overload;
function JustY: TIntegerArray; overload;
function ToY: TIntegerArray; overload;
function ToYs: TIntegerArray; overload;
function YList: TIntegerArray; overload;
function Yrray: TIntegerArray; overload;
function YValues: TIntegerArray; overload;
function Ys: TIntegerArray; overload;

function Ys(const aBox: TBox): TIntegerArray; overload;

function Xd(const aIndices: TIntegerArray): TIntegerArray; overload;

function AsX(const rAscending: Boolean = True): TIntegerArray; overload;
function GetXs(const rAscending: Boolean = True): TIntegerArray; overload;
function XArr(const aAscending: Boolean = True): TIntegerArray; overload;
function XArray(const rAscending: Boolean = True): TIntegerArray; overload;
function Xment(const sAscending: Boolean = True): TIntegerArray; overload;
function XVals(const aAscending: Boolean = True): TIntegerArray; overload;

function AsY(const rAscending: Boolean = True): TIntegerArray; overload;
function GetYs(const rAscending: Boolean = True): TIntegerArray; overload;
function YArr(const aAscending: Boolean = True): TIntegerArray; overload;
function YArray(const rAscending: Boolean = True): TIntegerArray; overload;
function Yment(const sAscending: Boolean = True): TIntegerArray; overload;
function YVals(const aAscending: Boolean = True): TIntegerArray; overload;

function XAxis(const rUnique: Boolean = True): TIntegerArray; overload;
function YAxis(const rUnique: Boolean = True): TIntegerArray; overload;

function PullX(const aReverse: Boolean = False): TIntegerArray; overload;
function Xz(const rReversed: Boolean = False): TIntegerArray; overload;

function PullY(const aReverse: Boolean = False): TIntegerArray; overload;
function Yz(const rReversed: Boolean = False): TIntegerArray; overload;

function Xrev: TIntegerArray; overload;
function Yrev: TIntegerArray; overload;

function Axed: T2DIntegerArray; overload;

function Axed(var X, Y: TIntegerArray): Integer; overload;
function Axes(var X, Y: TIntegerArray): Integer; overload;
function Axez(var X, Y: TIntegerArray): Integer; overload;
function Axify(var X, Y: TIntegerArray): Integer; overload;
function Axing(var X, Y: TIntegerArray): Integer; overload;
function Axys(out xFields, yFields: TIntegerArray): Integer; overload;
function Project(var sX, sY: TIntegerArray): TBox; overload;
function Unzip(var xArr, yArr: TIntegerArray): Integer; overload;
function XandY(out xFields, yFields: TIntegerArray; const oAscending: Boolean = True): TBox; overload;

function Employal(const rAscending: Boolean = True): TIntegerArray; overload;
function Employees(const rAscending: Boolean = True): TIntegerArray; overload;
function Employerel(const rAscending: Boolean = True): TIntegerArray; overload;
function Employers(const rAscending: Boolean = True): TIntegerArray; overload;
function Employerz(const rAscending: Boolean = True): TIntegerArray; overload;

function Zip(const xArr, yArr: TIntegerArray): Integer; overload;
function Zip(const sAxes: T2DIntegerArray): Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <AllX>
  @action: Extracts all X-coordinates from the point array into an integer array, preserving their original order.
  @note: Returns an empty array if the point array is empty. The resulting array has the exact same length as the source point array.
[==============================================================================}
function TPointArrayHelper.AllX: TIntegerArray; overload;
var
  i: Integer;
  s: PPoint;
  r: PInteger;
begin
  if (Result.SetSize(Self.Length) = 0) then
    Exit;
  s := @Self[0];
  r := @Result[0];
  for i := 1 to Self.Length do
  begin
    r^ := s^.X;
    Inc(s);
    Inc(r);
  end;
end;

{==============================================================================]
  <AsXs>
  @action: Extract all unique X coordinates from a point array, maintaining them in sorted order.
  @note: 
  - Uses binary search to insert each X coordinate into a sorted tracking array in O(log N) time per element.
  - Skips duplicate X coordinates to ensure uniqueness.
  - Returns an ordered integer array of unique X values.
[==============================================================================}
function TPointArrayHelper.AsXs: TIntegerArray; overload;
var
  s: TIntegerArray;
  z, i, r, n, l, h, m: Integer;
begin
  z := Self.Length;
  if (z = 0) then
    Exit([]);
  SetLength(s, (z + 1));
  n := 0;
  r := 0;
  for i := 0 to Result.Alloc(z) do
  begin
    l := 0;
    h := n;
    while (l < h) do
    begin
      m := ((l + h) shr 1);
      if (s[m] < Self[i].X) then
        l := (m + 1)
      else
        h := m;
    end;
    if ((l < n) and (s[l] = Self[i].X)) then
      Continue;
    Move(s[l], s[l + 1], ((n - l) * SizeOf(Integer)));
    s[l] := Self[i].X;
    Inc(n);
    Result[r.Increase] := Self[i].X;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <GetX>
  @action: Returns the unique X values in order of first appearance.
  @note: Counting-array flags over the X range: O(n + rangeX) time and memory.
         PascalScript-compatible. Prefer XAxis when sorted output is fine.
[==============================================================================}
function TPointArrayHelper.GetX: TIntegerArray; overload;
var
  i, r: Integer;
  x, y: TRange;
  s: TBooleanArray;
begin
  if (Self.Length = 0) then
    Exit([]);
  Self.Survey(x, y);
  SetLength(s, (x.stop - x.start + 1));
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not s[Self[i].X - x.start] then
    begin
      s[Self[i].X - x.start] := True;
      Result[r.Increase] := Self[i].X;
    end;
  SetLength(Result, r);
end;

{==============================================================================]
  <JustX>
  @action: Returns the X-coordinates of the TPointArray as a TIntegerArray.
  @note: Returns an empty array if the point array is empty.
[==============================================================================}
function TPointArrayHelper.JustX: TIntegerArray; overload;
var
  i, s: Integer;
begin
  s := Result.SetSize(Self.Length);
  i := -4;
  while (i.Increment(4) <= (s - 4)) do
  begin
    Result[i] := Self[i].X;
    Result[i + 1] := Self[i + 1].X;
    Result[i + 2] := Self[i + 2].X;
    Result[i + 3] := Self[i + 3].X;
  end;
  while (s.Decrement >= i) do
    Result[s] := Self[s].X;
end;

{==============================================================================]
  <ToX>
  @action: Returns the unique X values in order of first appearance.
  @note: Byte flags over the X range: O(n + rangeX) time and memory.
         The inner loop has no data-dependent branch: every iteration writes
         the candidate value, and the write index advances only when the value
         was unseen. Same result as GetX, faster on unpredictable (random) data.
[==============================================================================}
function TPointArrayHelper.ToX: TIntegerArray; overload;
var
  i, k, r: Integer;
  x, y: TRange;
  s: array of Byte;
begin
  if (Result.SetSize(Self.Survey(x, y)) = 0) then
    Exit;
  SetLength(s, x.Size);
  r := 0;
  for i := 0 to High(Result) do
  begin
    k := (Self[i].X - x.start);
    Result[r] := Self[i].X;
    r := (r + (1 - Integer(s[k])));
    s[k] := 1;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <ToXs>
  @action: Returns the unique X values in order of first appearance.
  @note: Dictionary-based, O(n) expected time, memory proportional to the number
         of distinct values. Use for huge sparse ranges.
[==============================================================================}
function TPointArrayHelper.ToXs: TIntegerArray; overload;
var
  i, r: Integer;
  d: specialize TDictionary<Integer, Boolean>;
begin
  r := 0;
  d := specialize TDictionary<Integer, Boolean>.Create;
  try
    for i := 0 to Result.Alloc(Self.Length) do
      if not d.ContainsKey(Self[i].X) then
      begin
        d.Add(Self[i].X, True);
        Result[r.Increase] := Self[i].X;
      end;
  finally
    d.Free;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <XList>
  @action: Extracts the sorted, de-duplicated X coordinates using a generic list.
  @note: Sorts the list with the default comparer, then compacts duplicates in
         place with a write index before converting to an array.
[==============================================================================}
function TPointArrayHelper.XList: TIntegerArray; overload;
var
  l: specialize TList<Integer>;
  i, r: Integer;
begin
  if (Self.Length = 0) then
    Exit([]);
  l := specialize TList<Integer>.Create;
  try
    l.Capacity := Self.Length;
    for i := 0 to High(Self) do
      l.Add(Self[i].X);
    l.Sort;
    r := 0;
    for i := 1 to (l.Count - 1) do
      if (l[i] <> l[r]) then
        l[r.Increment] := l[i];
    l.Count := (r + 1);
    Result := l.ToArray;
  finally
    l.Free;
  end;
end;

{==============================================================================]
  <Xrray>
  @action: Extracts all X-coordinates, preserving order.
  @note: Pointer walk unrolled 4x, with a remainder loop for the last 0..3
         elements. Same result as AllX, with less loop overhead on large arrays.
[==============================================================================}
function TPointArrayHelper.Xrray: TIntegerArray; overload;
var
  i, l: Integer;
  s: PPoint;
  r: PInteger;
begin
  l := Result.SetSize(Self.Length);
  if (l = 0) then
    Exit;
  s := @Self[0];
  r := @Result[0];
  for i := 1 to (l shr 2) do
  begin
    r^ := s^.X;
    Inc(s);
    Inc(r);
    r^ := s^.X;
    Inc(s);
    Inc(r);
    r^ := s^.X;
    Inc(s);
    Inc(r);
    r^ := s^.X;
    Inc(s);
    Inc(r);
  end;
  for i := 1 to (l and 3) do
  begin
    r^ := s^.X;
    Inc(s);
    Inc(r);
  end;
end;

{==============================================================================]
  <XValues>
  @action: Returns X-values from arr as TIntegerArray.
  @note: None.
[==============================================================================}
function TPointArrayHelper.XValues: TIntegerArray; overload;
var
  l: Integer;
begin
  l := Result.SetSize(Self.Length);
  while (l.Decrement > -1) do
    Result[l] := Self[l].X;
end;

{==============================================================================]
  <Xs>
  @action: Extracts the X-coordinates of all points in the array and returns
           them as a TIntegerArray. The order of values in the result matches
           the order of the points in the source array.
  @note: This is a direct projection operation; no filtering, sorting, or
         transformation is applied. The returned array always has the same
         length as the source.
[==============================================================================}
function TPointArrayHelper.Xs: TIntegerArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(Self.Size) do
    Result[i] := Self[i].X;
end;

{==============================================================================]
  <Xs>
  @action: Extracts the X-coordinates of all points that lie inside aBox.
  @note: Bounds are inclusive. Result follows the order of appearance.
[==============================================================================}
function TPointArrayHelper.Xs(const aBox: TBox): TIntegerArray; overload;
var
  i, c: Integer;
begin
  c := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if ((Self[i].X >= aBox.X1) and (Self[i].X <= aBox.X2) and (Self[i].Y >= aBox.Y1) and (Self[i].Y <= aBox.Y2)) then
      Result[c.Increase] := Self[i].X;
  SetLength(Result, c);
end;

{==============================================================================]
  <Xd>
  @action: Extracts the X-coordinates of the points at the given indices.
  @note: Result follows the order of aIndices. Out-of-range indices are skipped.
[==============================================================================}
function TPointArrayHelper.Xd(const aIndices: TIntegerArray): TIntegerArray; overload;
var
  i, r, h: Integer;
begin
  h := High(Self);
  r := 0;
  for i := 0 to Result.Alloc(aIndices.Length) do
    if ((aIndices[i] >= 0) and (aIndices[i] <= h)) then
      Result[r.Increase] := Self[aIndices[i]].X;
  SetLength(Result, r);
end;

{==============================================================================]
  <AllY>
  @action: Extracts all Y-coordinates from the point array into an integer array, preserving their original order.
  @note: Returns an empty array if the point array is empty. The resulting array has the exact same length as the source point array.
[==============================================================================}
function TPointArrayHelper.AllY: TIntegerArray; overload;
var
  i: Integer;
  s: PPoint;
  r: PInteger;
begin
  if (Result.SetSize(Self.Length) = 0) then
    Exit;
  s := @Self[0];
  r := @Result[0];
  for i := 1 to Self.Length do
  begin
    r^ := s^.Y;
    Inc(s);
    Inc(r);
  end;
end;

{==============================================================================]
  <AsYs>
  @action: Extract all unique Y coordinates from a point array, maintaining them in sorted order.
  @note: 
  - Uses binary search to insert each Y coordinate into a sorted tracking array in O(log N) time per element.
  - Skips duplicate Y coordinates to ensure uniqueness.
  - Returns an ordered integer array of unique Y values.
[==============================================================================}
function TPointArrayHelper.AsYs: TIntegerArray; overload;
var
  s: TIntegerArray;
  z, i, r, n, l, h, m: Integer;
begin
  z := Self.Length;
  if (z = 0) then
    Exit([]);
  SetLength(s, (z + 1));
  n := 0;
  r := 0;
  for i := 0 to Result.Alloc(z) do
  begin
    l := 0;
    h := n;
    while (l < h) do
    begin
      m := ((l + h) shr 1);
      if (s[m] < Self[i].Y) then
        l := (m + 1)
      else
        h := m;
    end;
    if ((l < n) and (s[l] = Self[i].Y)) then
      Continue;
    Move(s[l], s[l + 1], ((n - l) * SizeOf(Integer)));
    s[l] := Self[i].Y;
    Inc(n);
    Result[r.Increase] := Self[i].Y;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <GetY>
  @action: Returns the unique Y values in order of first appearance.
  @note: Counting-array flags over the Y range: O(n + rangeY) time and memory.
         PascalScript-compatible. Prefer YAxis when sorted output is fine.
[==============================================================================}
function TPointArrayHelper.GetY: TIntegerArray; overload;
var
  i, r: Integer;
  x, y: TRange;
  s: TBooleanArray;
begin
  if (Self.Length = 0) then
    Exit([]);
  Self.Survey(x, y);
  SetLength(s, (y.stop - y.start + 1));
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not s[Self[i].Y - y.start] then
    begin
      s[Self[i].Y - y.start] := True;
      Result[r.Increase] := Self[i].Y;
    end;
  SetLength(Result, r);
end;

{==============================================================================]
  <JustY>
  @action: Returns the Y-coordinates of the TPointArray as a TIntegerArray.
  @note: Returns an empty array if the point array is empty.
[==============================================================================}
function TPointArrayHelper.JustY: TIntegerArray; overload;
var
  i, s: Integer;
begin
  s := Result.SetSize(Self.Length);
  i := -4;
  while (i.Increment(4) <= (s - 4)) do
  begin
    Result[i] := Self[i].Y;
    Result[i + 1] := Self[i + 1].Y;
    Result[i + 2] := Self[i + 2].Y;
    Result[i + 3] := Self[i + 3].Y;
  end;
  while (s.Decrement >= i) do
    Result[s] := Self[s].Y;
end;

{==============================================================================]
  <ToY>
  @action: Returns the unique Y values in order of first appearance.
  @note: Byte flags over the Y range: O(n + rangeY) time and memory.
         The inner loop has no data-dependent branch: every iteration writes
         the candidate value, and the write index advances only when the value
         was unseen. Same result as GetY, faster on unpredictable (random) data.
[==============================================================================}
function TPointArrayHelper.ToY: TIntegerArray; overload;
var
  i, k, r: Integer;
  x, y: TRange;
  s: array of Byte;
begin
  if (Result.SetSize(Self.Survey(x, y)) = 0) then
    Exit;
  SetLength(s, y.Size);
  r := 0;
  for i := 0 to High(Result) do
  begin
    k := (Self[i].Y - y.start);
    Result[r] := Self[i].Y;
    r := (r + (1 - Integer(s[k])));
    s[k] := 1;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <ToXs>
  @action: Returns the unique Y values in order of first appearance.
  @note: Dictionary-based, O(n) expected time, memory proportional to the number
         of distinct values. Use for huge sparse ranges.
[==============================================================================}
function TPointArrayHelper.ToYs: TIntegerArray; overload;
var
  i, r: Integer;
  d: specialize TDictionary<Integer, Boolean>;
begin
  r := 0;
  d := specialize TDictionary<Integer, Boolean>.Create;
  try
    for i := 0 to Result.Alloc(Self.Length) do
      if not d.ContainsKey(Self[i].Y) then
      begin
        d.Add(Self[i].Y, True);
        Result[r.Increase] := Self[i].Y;
      end;
  finally
    d.Free;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <YList>
  @action: Extracts the sorted, de-duplicated Y coordinates using a generic list.
  @note: Sorts the list with the default comparer, then compacts duplicates in
         place with a write index before converting to an array.
[==============================================================================}
function TPointArrayHelper.YList: TIntegerArray; overload;
var
  l: specialize TList<Integer>;
  i, r: Integer;
begin
  if (Self.Length = 0) then
    Exit([]);
  l := specialize TList<Integer>.Create;
  try
    l.Capacity := Self.Length;
    for i := 0 to High(Self) do
      l.Add(Self[i].Y);
    l.Sort;
    r := 0;
    for i := 1 to (l.Count - 1) do
      if (l[i] <> l[r]) then
        l[r.Increment] := l[i];
    l.Count := (r + 1);
    Result := l.ToArray;
  finally
    l.Free;
  end;
end;

{==============================================================================]
  <Yrray>
  @action: Extracts all Y-coordinates, preserving order.
  @note: Pointer walk unrolled 4x, with a remainder loop for the last 0..3
         elements. Same result as AllY, with less loop overhead on large arrays.
[==============================================================================}
function TPointArrayHelper.Yrray: TIntegerArray; overload;
var
  i, l: Integer;
  s: PPoint;
  r: PInteger;
begin
  l := Result.SetSize(Self.Length);
  if (l = 0) then
    Exit;
  s := @Self[0];
  r := @Result[0];
  for i := 1 to (l shr 2) do
  begin
    r^ := s^.Y;
    Inc(s);
    Inc(r);
    r^ := s^.Y;
    Inc(s);
    Inc(r);
    r^ := s^.Y;
    Inc(s);
    Inc(r);
    r^ := s^.Y;
    Inc(s);
    Inc(r);
  end;
  for i := 1 to (l and 3) do
  begin
    r^ := s^.Y;
    Inc(s);
    Inc(r);
  end;
end;

{==============================================================================]
  <YValues>
  @action: Returns Y-values from arr as TIntegerArray.
  @note: None.
[==============================================================================}
function TPointArrayHelper.YValues: TIntegerArray; overload;
var
  l: Integer;
begin
  l := Result.SetSize(Self.Length);
  while (l.Decrement > -1) do
    Result[l] := Self[l].Y;
end;

{==============================================================================]
  <Ys>
  @action: Extracts the Y-coordinates of all points in the array and returns
           them as a TIntegerArray, preserving the original element order.
  @note: Performs a simple coordinate projection without any modification or
         reordering. The returned array has the same length as the input.
[==============================================================================}
function TPointArrayHelper.Ys: TIntegerArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(Self.Size) do
    Result[i] := Self[i].Y;
end;

{==============================================================================]
  <Ys>
  @action: Extracts the Y-coordinates of all points that lie inside aBox.
  @note: Bounds are inclusive. Result follows the order of appearance.
[==============================================================================}
function TPointArrayHelper.Ys(const aBox: TBox): TIntegerArray; overload;
var
  i, c: Integer;
begin
  c := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if ((Self[i].X >= aBox.X1) and (Self[i].X <= aBox.X2) and (Self[i].Y >= aBox.Y1) and (Self[i].Y <= aBox.Y2)) then
      Result[c.Increase] := Self[i].Y;
  SetLength(Result, c);
end;

{==============================================================================]
  <Yd>
  @action: Extracts the Y-coordinates of the points at the given indices.
  @note: Result follows the order of aIndices. Out-of-range indices are skipped.
[==============================================================================}
function TPointArrayHelper.Yd(const aIndices: TIntegerArray): TIntegerArray; overload;
var
  i, r, h: Integer;
begin
  h := High(Self);
  r := 0;
  for i := 0 to Result.Alloc(aIndices.Length) do
    if ((aIndices[i] >= 0) and (aIndices[i] <= h)) then
      Result[r.Increase] := Self[aIndices[i]].Y;
  SetLength(Result, r);
end;

{==============================================================================]
  <AsX>
  @action: Extract all unique X coordinates from the point array, sort them according to the specified direction, and return them as an integer array.
  @note: 
  - Uses direct pointer arithmetic for high-performance coordinate extraction and in-place compaction.
  - Supports sorting in ascending (default) or descending order via rAscending.
  - Automatically removes duplicate values.
[==============================================================================}
function TPointArrayHelper.AsX(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i, n, l: Integer;
  s: PPoint;
  r, c: PInteger;
begin
  n := Self.Length;
  if (n = 0) then
    Exit([]);
  SetLength(Result, n);
  s := @Self[0];
  r := @Result[0];
  for i := 0 to (n - 1) do
  begin
    r^ := s^.X;
    Inc(s);
    Inc(r);
  end;
  if (n = 1) then
    Exit;
  Result.QuickSort(rAscending);
  r := @Result[0];
  c := r;
  l := 1;
  for i := 1 to (n - 1) do
  begin
    Inc(c);
    if (c^ <> r^) then
    begin
      Inc(r);
      r^ := c^;
      Inc(l);
    end;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <GetXs>
  @action: Extracts X-coordinates from the point array into a sorted integer array.
  @note: Returns an empty array if the point array is empty.
         Inserts each X value via BinaryInsert in ascending (default) or
         descending order according to rAscending.
[==============================================================================}
function TPointArrayHelper.GetXs(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i: Integer;
begin
  Result := [];
  for i := 0 to High(Self) do
    Result.BinaryInsert(Self[i].X, rAscending);
end;

{==============================================================================]
  <XArr>
  @action: Returns an array of all X coordinates from the point array,
           optionally sorted in ascending or descending order.
  @note: Uses Quicksorting to maintain the order efficiently.
[==============================================================================}
function TPointArrayHelper.XArr(const aAscending: Boolean = True): TIntegerArray; overload;
begin
  Result := Self.Xs.QuickSorted(aAscending);
end;

{==============================================================================]
  <XArray>
  @action: Extracts a sorted array of all unique X-coordinates from the point array.
  @note: Returns an empty array if the point array is empty. The rAscending 
         parameter determines whether the resulting coordinates are ordered in 
         ascending (True, default) or descending (False) order.
[==============================================================================}
function TPointArrayHelper.XArray(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i, l: Integer;
  m: TBooleanArray;
  r: TRange;
begin
  if (Self.Length = 0) then
    Exit([]);
  r := Self.XRange;
  SetLength(m, r.Size);
  l := 0;
  for i := 0 to High(Self) do
    if m[Self[i].X - r.start].TurnTrue then
      Inc(l);
  SetLength(Result, l);
  l := 0;
  case rAscending of
    True:
    for i := 0 to High(m) do
      if m[i] then
        Result[l.Increase] := (i + r.start);
    False:
    for i := High(m) downto 0 do
      if m[i] then
        Result[l.Increase] := (i + r.start);
  end;
end;

{==============================================================================]
  <Xment>
  @action: Returns an array of unique X-coordinates from the point array.
  @note: Traverses the array forward (if True) or backward (if False),
         preserving the order in which unique X-coordinates first appear.
[==============================================================================}
function TPointArrayHelper.Xment(const sAscending: Boolean = True): TIntegerArray; overload;
var
  i, j, r: Integer;
  f: Boolean;
begin
  if (Result.SetSize(Self.Length) > 0) then
  begin
    r := 0;
    case sAscending of
      True:
      for i := 0 to High(Self) do
      begin
        f := False;
        for j := 0 to (r - 1) do
          if (Result[j] = Self[i].X) then
          begin
            f := True;
            Break;
          end;
        if not f then
          Result[r.Increase] := Self[i].X;
      end;
      False:
      for i := High(Self) downto 0 do
      begin
        f := False;
        for j := 0 to (r - 1) do
          if (Result[j] = Self[i].X) then
          begin
            f := True;
            Break;
          end;
        if not f then
          Result[r.Increase] := Self[i].X;
      end;
    end;
    SetLength(Result, r);
  end;
end;

{==============================================================================]
  <XVals>
  @action: Returns an array of all X coordinates from the point array,
           optionally sorted in ascending or descending order.
  @note: Uses TIntegerArray_BinaryAppend to maintain the order efficiently.
[==============================================================================}
function TPointArrayHelper.XVals(const aAscending: Boolean = True): TIntegerArray; overload;
var
  i: Integer;
begin
  Result.Clear;
  for i := 0 to High(Self) do
    Result.BinaryAppend(Self[i].X, aAscending);
end;

{==============================================================================]
  <AsY>
  @action: Extract all unique Y coordinates from the point array, sort them according to the specified direction, and return them as an integer array.
  @note: 
  - Uses direct pointer arithmetic for high-performance coordinate extraction and in-place compaction.
  - Supports sorting in ascending (default) or descending order via rAscending.
  - Automatically removes duplicate values.
[==============================================================================}
function TPointArrayHelper.AsY(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i, n, l: Integer;
  s: PPoint;
  r, c: PInteger;
begin
  n := Self.Length;
  if (n = 0) then
    Exit([]);
  SetLength(Result, n);
  s := @Self[0];
  r := @Result[0];
  for i := 0 to (n - 1) do
  begin
    r^ := s^.Y;
    Inc(s);
    Inc(r);
  end;
  if (n = 1) then
    Exit;
  Result.QuickSort(rAscending);
  r := @Result[0];
  c := r;
  l := 1;
  for i := 1 to (n - 1) do
  begin
    Inc(c);
    if (c^ <> r^) then
    begin
      Inc(r);
      r^ := c^;
      Inc(l);
    end;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <GetYs>
  @action: Extracts Y-coordinates from the point array into a sorted integer array.
  @note: Returns an empty array if the point array is empty.
         Inserts each Y value via BinaryInsert in ascending (default) or
         descending order according to rAscending.
[==============================================================================}
function TPointArrayHelper.GetYs(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i: Integer;
begin
  Result := [];
  for i := 0 to High(Self) do
    Result.BinaryInsert(Self[i].Y, rAscending);
end;

{==============================================================================]
  <YArr>
  @action: Returns an array of all Y coordinates from the point array,
           optionally sorted in ascending or descending order.
  @note: Uses Quicksorting to maintain the order efficiently.
[==============================================================================}
function TPointArrayHelper.YArr(const aAscending: Boolean = True): TIntegerArray; overload;
begin
  Result := Self.Ys.QuickSorted(aAscending);
end;

{==============================================================================]
  <YArray>
  @action: Extracts a sorted array of all unique Y-coordinates from the point array.
  @note: Returns an empty array if the point array is empty. The rAscending 
         parameter determines whether the resulting coordinates are ordered in 
         ascending (True, default) or descending (False) order.
[==============================================================================}
function TPointArrayHelper.YArray(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i, l: Integer;
  m: TBooleanArray;
  r: TRange;
begin
  if (Self.Length = 0) then
    Exit([]);
  r := Self.YRange;
  SetLength(m, r.Size);
  l := 0;
  for i := 0 to High(Self) do
    if m[Self[i].Y - r.start].TurnTrue then
      Inc(l);
  SetLength(Result, l);
  l := 0;
  case rAscending of
    True:
    for i := 0 to High(m) do
      if m[i] then
        Result[l.Increase] := (i + r.start);
    False:
    for i := High(m) downto 0 do
      if m[i] then
        Result[l.Increase] := (i + r.start);
  end;
end;

{==============================================================================]
  <Yment>
  @action: Returns an array of unique Y-coordinates from the point array.
  @note: Traverses the array forward (if True) or backward (if False),
         preserving the order in which unique Y-coordinates first appear.
[==============================================================================}
function TPointArrayHelper.Yment(const sAscending: Boolean = True): TIntegerArray; overload;
var
  i, j, r: Integer;
  f: Boolean;
begin
  if (Result.SetSize(Self.Length) > 0) then
  begin
    r := 0;
    case sAscending of
      True:
      for i := 0 to High(Self) do
      begin
        f := False;
        for j := 0 to (r - 1) do
          if (Result[j] = Self[i].Y) then
          begin
            f := True;
            Break;
          end;
        if not f then
          Result[r.Increase] := Self[i].Y;
      end;
      False:
      for i := High(Self) downto 0 do
      begin
        f := False;
        for j := 0 to (r - 1) do
          if (Result[j] = Self[i].Y) then
          begin
            f := True;
            Break;
          end;
        if not f then
          Result[r.Increase] := Self[i].Y;
      end;
    end;
    SetLength(Result, r);
  end;
end;

{==============================================================================]
  <YVals>
  @action: Returns an array of all Y coordinates from the point array,
           optionally sorted in ascending or descending order.
  @note: Uses TIntegerArray_BinaryAppend to maintain the order efficiently.
[==============================================================================}
function TPointArrayHelper.YVals(const aAscending: Boolean = True): TIntegerArray; overload;
var
  i: Integer;
begin
  Result.Clear;
  for i := 0 to High(Self) do
    Result.BinaryAppend(Self[i].Y, aAscending);
end;

{==============================================================================]
  <XAxis>
  @action: Extracts all X-coordinate values from the point array.
  @note: When rUnique = True, the resulting array is sorted and contains
         only unique X values (duplicates removed).
         When rUnique = False, all X values are included in order of appearance.
[==============================================================================}
function TPointArrayHelper.XAxis(const rUnique: Boolean = True): TIntegerArray; overload;
var
  i: Integer;
begin
  Result.Clear;
  case rUnique of
    True:
    for i := 0 to High(Self) do
      Result.BinaryGrow(Self[i].X);
    False:
    for i := 0 to High(Self) do
      Result.BinaryAppend(Self[i].X);
  end;
end;

{==============================================================================]
  <YAxis>
  @action: Extracts all Y-coordinate values from the point array.
  @note: When rUnique = True, the resulting array is sorted and contains
         only unique Y values (duplicates removed).
         When rUnique = False, all Y values are included in order of appearance.
[==============================================================================}
function TPointArrayHelper.YAxis(const rUnique: Boolean = True): TIntegerArray; overload;
var
  i: Integer;
begin
  Result.Clear;
  case rUnique of
    True:
    for i := 0 to High(Self) do
      Result.BinaryGrow(Self[i].Y);
    False:
    for i := 0 to High(Self) do
      Result.BinaryAppend(Self[i].Y);
  end;
end;

{==============================================================================]
  <PullX>
  @action: Returns the unique X-coordinates from the point array in order of
           first appearance, optionally scanning from the end of the array.
  @note: Returns an empty array if the point array is empty.
         Uses a dictionary with preallocated capacity for O(n) average-case
         deduplication, then trims the result to the unique element count.
         When aReverse is True, scans from High down to 0 before deduplicating.
[==============================================================================}
function TPointArrayHelper.PullX(const aReverse: Boolean = False): TIntegerArray; overload;
var
  i, s, r: Integer;
  d: specialize TDictionary<Integer, Byte>;
begin
  s := Self.Length;
  if (Result.SetSize(s) = 0) then
    Exit;
  r := 0;
  d := specialize TDictionary<Integer, Byte>.Create;
  try
    d.Capacity := s;
    case aReverse of
      False:
      for i := 0 to (s - 1) do
        if not d.ContainsKey(Self[i].X) then
        begin
          d.Add(Self[i].X, 1);
          Result[r.Increase] := Self[i].X;
        end;
      True:
      for i := (s - 1) downto 0 do
        if not d.ContainsKey(Self[i].X) then
        begin
          d.Add(Self[i].X, 1);
          Result[r.Increase] := Self[i].X;
        end;
    end;
  finally
    d.Free;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Xz>
  @action: Extracts and compresses unique X coordinates from a point array into an integer array.
  @note: Traverses the point array (forward or in reverse based on rReversed),
         filtering out consecutive duplicate X values. Uses memory allocation and helper methods like Alloc and Increment,
		 then trims the final array length.
[==============================================================================}
function TPointArrayHelper.Xz(const rReversed: Boolean = False): TIntegerArray; overload;
var
  i, h, r: Integer;
begin
  h := Result.Alloc(Self.Length);
  if (h = -1) then
    Exit;
  Result[0] := Self[IfThen(rReversed, h, 0)].X;
  if (h = 0) then
    Exit;
  r := 0;
  case rReversed of
    False:
    for i := 1 to h do
      if (Self[i].X <> Result[r]) then
        Result[r.Increment] := Self[i].X;
    True:
    for i := (h - 1) downto 0 do
      if (Self[i].X <> Result[r]) then
        Result[r.Increment] := Self[i].X;
  end;
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <PullY>
  @action: Returns the unique Y-coordinates from the point array in order of
           first appearance, optionally scanning from the end of the array.
  @note: Returns an empty array if the point array is empty.
         Uses a dictionary with preallocated capacity for O(n) average-case
         deduplication, then trims the result to the unique element count.
         When aReverse is True, scans from High down to 0 before deduplicating.
[==============================================================================}
function TPointArrayHelper.PullY(const aReverse: Boolean = False): TIntegerArray; overload;
var
  i, s, r: Integer;
  d: specialize TDictionary<Integer, Byte>;
begin
  s := Self.Length;
  if (Result.SetSize(s) = 0) then
    Exit;
  r := 0;
  d := specialize TDictionary<Integer, Byte>.Create;
  try
    d.Capacity := s;
    case aReverse of
      False:
      for i := 0 to (s - 1) do
        if not d.ContainsKey(Self[i].Y) then
        begin
          d.Add(Self[i].Y, 1);
          Result[r.Increase] := Self[i].Y;
        end;
      True:
      for i := (s - 1) downto 0 do
        if not d.ContainsKey(Self[i].Y) then
        begin
          d.Add(Self[i].Y, 1);
          Result[r.Increase] := Self[i].Y;
        end;
    end;
  finally
    d.Free;
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Yz>
  @action: Extracts and compresses unique Y coordinates from a point array into an integer array.
  @note: Traverses the point array (forward or in reverse based on rReversed), filtering out consecutive duplicate Y values.
         Uses memory allocation and helper methods like Alloc and Increment, then trims the final array length.
[==============================================================================}
function TPointArrayHelper.Yz(const rReversed: Boolean = False): TIntegerArray; overload;
var
  i, h, r: Integer;
begin
  h := Result.Alloc(Self.Length);
  if (h = -1) then
    Exit;
  Result[0] := Self[IfThen(rReversed, h, 0)].Y;
  if (h = 0) then
    Exit;
  r := 0;
  case rReversed of
    False:
    for i := 1 to h do
      if (Self[i].Y <> Result[r]) then
        Result[r.Increment] := Self[i].Y;
    True:
    for i := (h - 1) downto 0 do
      if (Self[i].Y <> Result[r]) then
        Result[r.Increment] := Self[i].Y;
  end;
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <Xrev>
  @action: Extracts the X-coordinates of the point array in reverse order.
  @note: Result[0] is the X of the last point.
[==============================================================================}
function TPointArrayHelper.Xrev: TIntegerArray; overload;
var
  i, h: Integer;
begin
  h := High(Self);
  SetLength(Result, (h + 1));
  for i := 0 to h do
    Result[i] := Self[h - i].X;
end;

{==============================================================================]
  <Yrev>
  @action: Extracts the Y-coordinates of the point array in reverse order.
  @note: Result[0] is the Y of the last point.
[==============================================================================}
function TPointArrayHelper.Yrev: TIntegerArray; overload;
var
  i, h: Integer;
begin
  h := High(Self);
  SetLength(Result, (h + 1));
  for i := 0 to h do
    Result[i] := Self[h - i].Y;
end;

{==============================================================================]
  <Axed>
  @action: Stores X-values and Y-values from TPointArray to X and Y TIntegerArrays.
  @note: None.
[==============================================================================}
function TPointArrayHelper.Axed: T2DIntegerArray; overload;
var
  i: Integer;
begin
  SetLength(Result, 2, Self.Size);
  for i := 0 to High(Self) do
  begin
    Result[0][i] := Self[i].X;
    Result[1][i] := Self[i].Y;
  end;
end;

{==============================================================================]
  <Axed>
  @action: Stores X-values and Y-values from TPointArray to X and Y TIntegerArrays.
  @note: None.
[==============================================================================}
function TPointArrayHelper.Axed(var X, Y: TIntegerArray): Integer; overload;
var
  i: Integer;
begin
  Result := Self.Size;
  specialize SetSize<Integer>(X, Y, Result);
  for i := 0 to High(Self) do
  begin
    X[i] := Self[i].X;
    Y[i] := Self[i].Y;
  end;
end;

{==============================================================================]
  <Axes>
  @action: Stores X-values and Y-values from TPointArray to X and Y TIntegerArrays.
  @note: None.
[==============================================================================}
function TPointArrayHelper.Axes(var X, Y: TIntegerArray): Integer; overload;
var
  sX, sY, dX, dY: Pointer;
  p, c: SizeInt;
  i: Integer;
begin
  Result := Self.Size;
  specialize SetSize<Integer>(X, Y, Result);
  if (Result = 0) then
    Exit;
  c := SizeOf(Integer);
  p := SizeOf(TPoint);
  sX := @Self[0].X;
  sY := Pointer(PByte(sX) + c);
  dX := @X[0];
  dY := @Y[0];
  for i := 0 to High(Self) do
  begin
    Move(sX^, dX^, c);
    Move(sY^, dY^, c);
    Inc(PByte(sX), p);
    Inc(PByte(sY), p);
    Inc(PByte(dX), c);
    Inc(PByte(dY), c);
  end;
end;

{==============================================================================]
  <Axez>
  @action: Splits a point array into separate X and Y coordinate arrays and
           returns the number of elements copied.
  @note: Uses raw pointers (PPoint, PInteger) to iterate and write into
         pre-sized X and Y arrays without per-element index range checks,
         returning 0 when Self is empty.
[==============================================================================}
function TPointArrayHelper.Axez(var X, Y: TIntegerArray): Integer; overload;
var
  s: PPoint;
  h, v: PInteger;
  i: Integer;
begin
  Result := X.SetSize(Y.SetSize(Self.Length));
  if (Result = 0) then
    Exit;
  s := @Self[0];
  h := @X[0];
  v := @Y[0];
  for i := 1 to Result do
  begin
    h^ := s^.X;
    v^ := s^.Y;
    Inc(s);
    Inc(h);
    Inc(v);
  end;
end;

{==============================================================================]
  <Axify>
  @action: Splits a point array into separate X and Y coordinate arrays and
           returns the number of elements copied.
  @note: Uses 2x loop unrolling with standard array indexing and handles any
         trailing odd element after the loop, returning 0 when Self is empty.
[==============================================================================}
function TPointArrayHelper.Axify(var X, Y: TIntegerArray): Integer; overload;
var
  i, r: Integer;
begin
  Result := X.SetSize(Y.SetSize(Self.Length));
  r := (Result - (Result mod 2));
  i := -2;
  while (i.Increment(2) < r) do
  begin
    X[i] := Self[i].X;
    Y[i] := Self[i].Y;
    X[i + 1] := Self[i + 1].X;
    Y[i + 1] := Self[i + 1].Y;
  end;
  if (i < Result) then
  begin
    X[i] := Self[i].X;
    Y[i] := Self[i].Y;
  end;
end;

{==============================================================================]
  <Axing>
  @action: Splits a point array into separate X and Y coordinate arrays and
           returns the number of elements copied.
  @note: Uses Alloc to size each output array and return its upper
         bound for a standard `0 .. High` loop, running two separate loops
         (one for X, one for Y) and returning 0 when `Self` is empty.
[==============================================================================}
function TPointArrayHelper.Axing(var X, Y: TIntegerArray): Integer; overload;
var
  i: Integer;
begin
  Result := Self.Length;
  for i := 0 to X.Alloc(Result) do
    X[i] := Self[i].X;
  for i := 0 to Y.Alloc(Result) do
    Y[i] := Self[i].Y;
end;

{==============================================================================]
  <Axys>
  @action: Extracts X and Y coordinates from the point array into separate
           integer arrays in a single pass and returns the element count.
  @note: Resizes xFields and yFields to match the point array length
         (returning 0 and empty arrays if the source array is empty).
         Uses pointer arithmetic for single-pass extraction without
         repeated bounds checks.
[==============================================================================}
function TPointArrayHelper.Axys(out xFields, yFields: TIntegerArray): Integer; overload;
var
  n, i: Integer;
  p: PPoint;
  x, y: PInteger;
begin
  Result := Self.Length;
  SetLength(xFields, Result);
  SetLength(yFields, Result);
  if (Result = 0) then
    Exit;
  p := @Self[0];
  x := @xFields[0];
  y := @yFields[0];
  for i := 0 to (Result - 1) do
  begin
    x^ := p^.X;
    y^ := p^.Y;
    Inc(p);
    Inc(x);
    Inc(y);
  end;
end;

{==============================================================================]
  <Project>
  @action: Projects the point array into separate X and Y coordinate arrays
           while computing and returning the axis-aligned bounding box.
  @note: The output arrays are resized to match Self.Length.
         Returns an empty/uninitialized TBox if the array is empty.
[==============================================================================}
function TPointArrayHelper.Project(var sX, sY: TIntegerArray): TBox; overload;
var
  i: Integer;
begin
  if (sY.SetSize(sX.SetSize(Self.Length)) = 0) then
    Exit;
  Result.Create(Self[0].X, Self[0].Y, Self[0].X, Self[0].Y);
  for i := 0 to High(Self) do
  begin
    sX[i] := Self[i].X;
    if (sX[i] < Result.X1) then
      Result.X1 := sX[i]
    else if (sX[i] > Result.X2) then
      Result.X2 := sX[i];
    sY[i] := Self[i].Y;
    if (sY[i] < Result.Y1) then
      Result.Y1 := sY[i]
    else if (sY[i] > Result.Y2) then
      Result.Y2 := sY[i];
  end;
end;

{==============================================================================]
  <Unzip>
  @action: Stores arr X and Y values to xArr and yArr.
  @note: Returns Length(arr).
[==============================================================================}
function TPointArrayHelper.Unzip(var xArr, yArr: TIntegerArray): Integer; overload;
var
  i: Integer;
begin
  Result := yArr.SetSize(xArr.SetSize(Self.Size));
  for i := 0 to (Result - 1) do
  begin
    xArr[i] := Self[i].X;
    yArr[i] := Self[i].Y;
  end;
end;

{==============================================================================]
  <XandY>
  @action: Extracts unique sorted X and Y coordinate arrays from the point
           array and returns their bounding box.
  @note: Initializes Result to an inverted sentinel TBox and exits with empty
         xFields and yFields when the point array is empty. Collects X and Y
         values and tracks min/max bounds in one pass, sorts each axis via
         CSort in ascending (default) or descending order per oAscending, and
         deduplicates in place via Compress.
[==============================================================================}
function TPointArrayHelper.XandY(out xFields, yFields: TIntegerArray; const oAscending: Boolean = True): TBox; overload;
var
  i: Integer;
begin
  Result := TBox.Construct(High(Integer), High(Integer), Low(Integer), Low(Integer));
  if (xFields.SetSize(yFields.SetSize(Self.Length)) = 0) then
    Exit;
  for i := 0 to High(Self) do
  begin
    if (Self[i].X < Result.X1) then
      Result.X1 := Self[i].X
    else if (Self[i].X > Result.X2) then
      Result.X2 := Self[i].X;
    if (Self[i].Y < Result.Y1) then
      Result.Y1 := Self[i].Y
    else if (Self[i].Y > Result.Y2) then
      Result.Y2 := Self[i].Y;
    xFields[i] := Self[i].X;
    yFields[i] := Self[i].Y;
  end;
  xFields.CSort(Result.X1, Result.X2, oAscending);
  yFields.CSort(Result.Y1, Result.Y2, oAscending);
  xFields.Compress;
  yFields.Compress;
end;

{==============================================================================]
  <Employal>
  @action: Extracts all unique X and Y coordinate values from a point array and
           returns them sorted in ascending or descending order.
  @note: Splits points into separate X and Y arrays, sorts each with QuickSort,
         and two-pointer merges them while deduplicating on the fly—O(n log n)
         time and O(n) memory, making it safer than Employerz when coordinate
         ranges are huge.
[==============================================================================}
function TPointArrayHelper.Employal(const rAscending: Boolean = True): TIntegerArray; overload;
var
  x, y: TIntegerArray;
  i, j, c, s, r: Integer;
begin
  Result := [];
  s := Self.Length;
  if (s = 0) then
    Exit;
  Self.Axes(x, y);
  for i := 0 to (s - 1) do
  begin
    x[i] := Self[i].X;
    y[i] := Self[i].Y;
  end;
  x.QuickSort(rAscending);
  y.QuickSort(rAscending);
  SetLength(Result, (s * 2));
  c := 0;
  i := 0;
  j := 0;
  case rAscending of
    True:
    while ((i < s) or (j < s)) do
    begin
      if (j >= s) or ((i < s) and (x[i] <= y[j])) then
        r := x[i.Increase]
      else
        r := y[j.Increase];
      if ((c = 0) or (Result[c - 1] <> r)) then
        Result[c.Increase] := r;
    end;
    False:
    while ((i < s) or (j < s)) do
    begin
      if (j >= s) or ((i < s) and (x[i] >= y[j])) then
        r := x[i.Increase]
      else
        r := y[j.Increase];
      if ((c = 0) or (Result[c - 1] <> r)) then
        Result[c.Increase] := r;
    end;
  end;
  SetLength(Result, c);
end;

{==============================================================================]
  <Employees>
  @action: Flattens all X and Y coordinates from the point array into a sorted, deduplicated integer array.
  @note: Calls Integerify first; returns immediately if length is less than 2, otherwise sorts via QuickSort(rAscending) and deduplicates via Compress.
[==============================================================================}
function TPointArrayHelper.Employees(const rAscending: Boolean = True): TIntegerArray; overload;
begin
  Result := Self.Integerify;
  if (Result.Length < 2) then
    Exit;
  Result.QuickSort(rAscending);
  Result.Compress;
end;

{==============================================================================]
  <Employerel>
  @action: Extracts all unique X and Y coordinate values from a point array and
           returns them sorted in ascending or descending order.
  @note: Uses Free Pascal's `specialize TDictionary<Integer, Boolean>` to
         deduplicate X and Y values in O(n) average time without allocating a
         range-sized array, then sorts the unique keys with QuickSort in
         O(k log k) time—safely freed in a `try ... finally` block.
[==============================================================================}
function TPointArrayHelper.Employerel(const rAscending: Boolean = True): TIntegerArray; overload;
var
  d: specialize TDictionary<Integer, Boolean>;
  k: Integer;
  i, r: Integer;
begin
  Result := [];
  if (Self.Length = 0) then
    Exit;
  d := specialize TDictionary<Integer, Boolean>.Create();
  try
    for i := 0 to High(Self) do
    begin
      d.AddOrSetValue(Self[i].X, True);
      d.AddOrSetValue(Self[i].Y, True);
    end;
    r := Result.SetSize(d.Count);
    i := 0;
    for k in d.Keys do
      Result[i.Increase] := k;
  finally
    d.Free();
  end;
  if (r > 1) then
    Result.QuickSort(rAscending);
end;

{==============================================================================]
  <Employers>
  @action: Collects all X and Y coordinates from the point array into a sorted integer array via binary insertion.
  @note: Iterates from 0 to High(Self), calling BinarySupply on Self[i].X and Self[i].Y with rAscending; standard 'and' evaluates both calls per point.
[==============================================================================}
function TPointArrayHelper.Employers(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i: Integer;
begin
  Result := [];
  for i := 0 to High(Self) do
  begin
    Result.BinarySupply(Self[i].X, rAscending);
    Result.BinarySupply(Self[i].Y, rAscending);
  end;
end;

{==============================================================================]
  <Employerz>
  @action: Extracts all unique X and Y coordinate values from a point array and
           returns them sorted in ascending or descending order.
  @note: Uses a boolean lookup array (counting-sort style) spanning [min(X,Y)..max(X,Y)],
         which deduplicates and sorts in O(n + range) time but uses O(range)
         memory—watch out for large coordinate spreads.
[==============================================================================}
function TPointArrayHelper.Employerz(const rAscending: Boolean = True): TIntegerArray; overload;
var
  i, c, l, h: Integer;
  s: TBooleanArray;
begin
  Result := [];
  if (Self.Length = 0) then
    Exit;
  l := Self[0].X;
  h := l;
  for i := 0 to High(Self) do
  begin
    if (Self[i].X < l) then
      l := Self[i].X
    else if (Self[i].X > h) then
      h := Self[i].X;
    if (Self[i].Y < l) then
      l := Self[i].Y
    else if (Self[i].Y > h) then
      h := Self[i].Y;
  end;
  SetLength(s, ((h - l) + 1));
  for i := 0 to High(Self) do
  begin
    s[Self[i].X - l] := True;
    s[Self[i].Y - l] := True;
  end;
  SetLength(Result, ((h - l) + 1));
  c := 0;
  case rAscending of
    True:
    for i := 0 to (h - l) do
      if s[i] then
        Result[c.Increase] := (i + l);
    False:
    for i := (h - l) downto 0 do
      if s[i] then
        Result[c.Increase] := (i + l);
  end;
  SetLength(Result, c);
end;

{==============================================================================]
  <Zip>
  @action: Zips TPointArray with xArr and yArr.
  @note: Uses minimum length(!), if xArr differs from yArr size.
[==============================================================================}
function TPointArrayHelper.Zip(const xArr, yArr: TIntegerArray): Integer; overload;
var
  i: Integer;
begin
  Result := Self.SetSize(Min(xArr.Size, yArr.Size));
  for i := 0 to (Result - 1) do
    Self[i] := Point(xArr[i], yArr[i]);
end;

{==============================================================================]
  <Zip>
  @action: Zips TPointArray with the X and Y arrays of a 2D integer array.
  @note: Expects axes[0] to hold X-values and axes[1] Y-values (as produced by
         Axed). Returns Self.Length; Self is emptied if axes has fewer than
         two rows.
[==============================================================================}
function TPointArrayHelper.Zip(const sAxes: T2DIntegerArray): Integer; overload;
begin
  if (sAxes.Length < 2) then
  begin
    SetLength(Self, 0);
    Exit(0);
  end;
  Result := Self.Zip(sAxes[0], sAxes[1]);
end;
{$ENDIF}
