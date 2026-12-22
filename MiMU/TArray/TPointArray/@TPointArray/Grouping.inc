{$IFDEF HELPERS}
function XGroup(const rAscending: Boolean = True): T2DPointArray; overload;
function XGrouped: T2DPointArray; overload;
function XGroupify(const oAscending: Boolean = True): T2DPointArray; overload;
function XGrouping: T2DPointArray; overload;
function XGroups(const oAscending: Boolean = True): T2DPointArray; overload;
function XGroupz(const rAscending: Boolean = True): T2DPointArray; overload;
function XGroupage(const rAscending: Boolean = True): T2DPointArray; overload;
function XGroupment: T2DPointArray; overload;
function XGroupset: T2DPointArray; overload;

function YGroup(const rAscending: Boolean = True): T2DPointArray; overload;
function YGrouped: T2DPointArray; overload;
function YGroupify(const oAscending: Boolean = True): T2DPointArray; overload;
function YGrouping: T2DPointArray; overload;
function YGroups(const oAscending: Boolean = True): T2DPointArray; overload;
function YGroupz(const rAscending: Boolean = True): T2DPointArray; overload;
function YGroupage(const rAscending: Boolean = True): T2DPointArray; overload;
function YGroupment: T2DPointArray; overload;
function YGroupset: T2DPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <XGroup>
  @action: Groups points into sub-arrays by matching X coordinate.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Sorts via
    QuickSortedByXY(rAscending), grows Result one group at a time, slices each
    [h..i-1] run with System.Copy, and uses `r.Increase` for post-increment
    indexing.
[==============================================================================}
function TPointArrayHelper.XGroup(const rAscending: Boolean = True): T2DPointArray; overload;
var
  i, h, l, r: Integer;
  s: TPointArray;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  s := Self.QuickSortedByXY(rAscending);
  r := 0;
  h := 0;
  for i := 1 to l do
    if ((i = l) or (s[i].X <> s[h].X)) then
    begin
      SetLength(Result, (r + 1));
      Result[r.Increase] := System.Copy(s, h, (i - h));
      h := i;
    end;
end;

{==============================================================================]
  <XGrouped>
  @action: Groups points sharing the same X (columns). Returns new T2DPointArray.
  @note: Non-mutating; Self is left untouched.
   - Groups are ordered by X ascending, points inside a group by Y ascending.
   - Result[i] is one column; empty Self returns [].
   - Two stable counting passes, O(n + rangeX + rangeY) time and memory.
[==============================================================================}
function TPointArrayHelper.XGrouped: T2DPointArray; overload;
var
  s, i, j, g: Integer;
  c, r, z: TIntegerArray;
  t: TPointArray;
  x, y: TRange;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  Self.Survey(x, y);
  SetLength(r, (y.stop - y.start + 2));
  SetLength(c, (x.stop - x.start + 1));
  SetLength(z, (x.stop - x.start + 1));
  for i := 0 to (s - 1) do
  begin
    Inc(r[Self[i].Y - y.start + 1]);
    Inc(c[Self[i].X - x.start]);
  end;
  for i := 1 to High(r) do
    Inc(r[i], r[i - 1]);
  for i := 0 to t.Alloc(s) do
    t[r[Self[i].Y - y.start].Increase] := Self[i];
  g := 0;
  for i := 0 to High(c) do
    if (c[i] > 0) then
      z[i] := g.Increase;
  SetLength(Result, g);
  for i := 0 to High(c) do
    if (c[i] > 0) then
    begin
      SetLength(Result[z[i]], c[i]);
      c[i] := 0;
    end;
  for i := 0 to (s - 1) do
  begin
    j := (t[i].X - x.start);
    Result[z[j]][c[j]] := t[i];
    Inc(c[j]);
  end;
end;

{==============================================================================]
  <XGroupify>
  @action: Groups the points in the TPointArray by their X-coordinate into a T2DPointArray.
  @note: Sorts the array using QuickSortByYX (based on oAscending) and then groups consecutive points that share the same X-coordinate.
[==============================================================================}
function TPointArrayHelper.XGroupify(const oAscending: Boolean = True): T2DPointArray; overload;
var
  i, g, b, s: Integer;
  r: TPointArray;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  r := Self.Copy;
  r.QuickSortByYX(oAscending);
  g := 1;
  for i := 1 to (s - 1) do
    if (r[i].X <> r[i - 1].X) then
      Inc(g);
  SetLength(Result, g);
  g := 0;
  b := 0;
  for i := 1 to s do
    if ((i = s) or (r[i].X <> r[i - 1].X)) then
    begin
      SetLength(Result[g], (i - b));
      Move(r[b], Result[g][0], ((i - b) * SizeOf(TPoint)));
      Inc(g);
      b := i;
    end;
end;

{==============================================================================]
  <XGrouping>
  @action: Groups the points in the TPointArrayHelper by their X-coordinate into a T2DPointArray without sorting.
  @note: Uses a counting/survey approach based on the X range of the points to group them in linear time complexity.
[==============================================================================}
function TPointArrayHelper.XGrouping: T2DPointArray; overload;
var
  s, i, j, g: Integer;
  c, z: TIntegerArray;
  x, y: TRange;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  Self.Survey(x, y);
  SetLength(c, (x.stop - x.start + 1));
  SetLength(z, (x.stop - x.start + 1));
  for i := 0 to (s - 1) do
    Inc(c[Self[i].X - x.start]);
  g := 0;
  for i := 0 to High(c) do
    if (c[i] > 0) then
      z[i] := g.Increase;
  SetLength(Result, g);
  for i := 0 to High(c) do
    if (c[i] > 0) then
    begin
      SetLength(Result[z[i]], c[i]);
      c[i] := 0;
    end;
  for i := 0 to (s - 1) do
  begin
    j := (Self[i].X - x.start);
    Result[z[j]][c[j]] := Self[i];
    Inc(c[j]);
  end;
end;

{==============================================================================]
  <XGroups>
  @action: Groups points into a 2D point array by their X coordinates using a sorted linear scan.
  @note: Copies and sorts the points using QuickSortByYX, then partitions them into sub-arrays based on matching X values.
         Pre-allocates memory and trims dynamic array sizes for optimization.
[==============================================================================}
function TPointArrayHelper.XGroups(const oAscending: Boolean = True): T2DPointArray; overload;
var
  i, g, s, l, p: Integer;
  r: TPointArray;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  r := Self.Copy;
  r.QuickSortByYX(oAscending);
  SetLength(Result, s);
  SetLength(Result[0], s);
  Result[0][0] := r[0];
  g := 0;
  p := 1;
  for i := 1 to High(r) do
    if (r[i].X <> r[i - 1].X) then
    begin
      SetLength(Result[g], p);
      p := 1;
      SetLength(Result, (g.Increment + 1));
      SetLength(Result[g], ((s - i) + 1));
      Result[g][0] := r[i];
    end else
      Result[g][p.Increase] := r[i];
  SetLength(Result[g], p);
end;

{==============================================================================]
  <XGroupz>
  @action: Groups points in the array into sub-arrays by matching X coordinate.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Sorts via
    QuickSortedByXY(rAscending), pre-allocates buffers to avoid repeated
    reallocations, trims unused capacity.
[==============================================================================}
function TPointArrayHelper.XGroupz(const rAscending: Boolean = True): T2DPointArray; overload;
var
  i, l, r, h: Integer;
  s: TPointArray;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  s := Self.QuickSortedByXY(rAscending);
  SetLength(Result, s.Length);
  SetLength(Result[0], l);
  Result[0][0] := s[0];
  r := 0;
  h := 0;
  for i := 1 to High(s) do
    if (s[i].X <> Result[r][0].X) then
    begin
      SetLength(Result[r], (h + 1));
      h := 0;
      SetLength(Result[r.Increment], (l - i));
      Result[r][0] := s[i];
    end else
	  Result[r][h.Increment] := s[i];
  SetLength(Result[r], (h + 1));
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <XGroupage>
  @action: Groups points into sub-arrays by matching X coordinate.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Sorts via
    QuickSortedByXY(rAscending), counts exact group transitions up front so
    Result is allocated once, and slices each [h..i-1] run into Result[r].
[==============================================================================}
function TPointArrayHelper.XGroupage(const rAscending: Boolean = True): T2DPointArray; overload;
var
  i, k, l, r, h: Integer;
  s: TPointArray;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  s := Self.QuickSortedByXY(rAscending);
  r := 1;
  for i := 1 to (l - 1) do
    if (s[i].X <> s[i - 1].X) then
      Inc(r);
  SetLength(Result, r);
  r := 0;
  h := 0;
  for i := 1 to l do
    if ((i = l) or (s[i].X <> s[h].X)) then
    begin
      SetLength(Result[r], (i - h));
      for k := h to (i - 1) do
        Result[r][k - h] := s[k];
      Inc(r);
      h := i;
    end;
end;

{==============================================================================]
  <XGroupment>
  @action: Groups contiguous points with equal X coordinates into a 2D array.
  @note: Assumes Self is already ordered/clustered by X (single-pass run grouping).
         Returns [Self.Copy] when Length < 2; pre-allocates Result to Self.Length,
         slices runs via Self.Ret(s), and trims Result to r + 1. Uses Inc(r).
[==============================================================================}
function TPointArrayHelper.XGroupment: T2DPointArray; overload;
var
  i, l, r, h: Integer;
  s: TRange;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  SetLength(Result, l);
  s.Create(0, 0);
  r := 0;
  for i := 1 to (l - 1) do
    if (Self[i].X <> Self[s.start].X) then
    begin
      Result[r] := Self.Ret(s);
      Inc(r);
      s := TRange.Construct(i, i);
    end else
      Inc(s.stop);
  Result[r] := Self.Ret(s);
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <XGroupset>
  @action: Groups points into sub-arrays by X coordinate using a hash map.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Uses
         specialize TDictionary<Integer, Integer> to count group sizes in first-seen
         order, allocates Result via Alloc, and scatters points into buckets.
[==============================================================================}
function TPointArrayHelper.XGroupset: T2DPointArray; overload;
var
  d: specialize TDictionary<Integer, Integer>;
  l: TIntegerArray;
  i, s, p, r: Integer;
begin
  if (Self.Length < 2) then
    Exit([Self.Copy]);
  d := specialize TDictionary<Integer, Integer>.Create;
  try
    r := 0;
    for i := 0 to High(Self) do
    begin
      s := Self[i].X;
      if not d.TryGetValue(s, p) then
      begin
        p := r.Increase;
        d.Add(s, p);
        SetLength(l, r);
        l[p] := 1;
      end else
        Inc(l[p]);
    end;
    for i := 0 to Result.Alloc(r) do
    begin
      SetLength(Result[i], l[i]);
      l[i] := 0;
    end;
    for i := 0 to High(Self) do
	begin
	  p := d[Self[i].X];
      Result[p][l[p]] := Self[i];
	  Inc(l[p]);
	end;
  finally
    d.Free;
  end;
end;

{==============================================================================]
  <YGroup>
  @action: Groups points into sub-arrays by matching Y coordinate.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Sorts via
    QuickSortedByYX(rAscending), grows Result one group at a time, slices each
    [h..i-1] run with System.Copy, and uses `r.Increase` for post-increment
    indexing.
[==============================================================================}
function TPointArrayHelper.YGroup(const rAscending: Boolean = True): T2DPointArray; overload;
var
  i, h, l, r: Integer;
  s: TPointArray;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  s := Self.QuickSortedByYX(rAscending);
  r := 0;
  h := 0;
  for i := 1 to l do
    if ((i = l) or (s[i].Y <> s[h].Y)) then
    begin
      SetLength(Result, (r + 1));
      Result[r.Increase] := System.Copy(s, h, (i - h));
      h := i;
    end;
end;

{==============================================================================]
  <YGrouped>
  @action: Groups points sharing the same Y (rows). Returns new T2DPointArray.
  @note: Non-mutating; Self is left untouched.
   - Groups are ordered by Y ascending, points inside a group by X ascending.
   - Result[i] is one row; empty Self returns [].
   - Two stable counting passes, O(n + rangeX + rangeY) time and memory.
[==============================================================================}
function TPointArrayHelper.YGrouped: T2DPointArray; overload;
var
  s, i, j, g: Integer;
  c, r, z: TIntegerArray;
  t: TPointArray;
  x, y: TRange;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  Self.Survey(x, y);
  SetLength(c, (x.stop - x.start + 2));
  SetLength(r, (y.stop - y.start + 1));
  SetLength(z, (y.stop - y.start + 1));
  for i := 0 to (s - 1) do
  begin
    Inc(c[Self[i].X - x.start + 1]);
    Inc(r[Self[i].Y - y.start]);
  end;
  for i := 1 to High(c) do
    Inc(c[i], c[i - 1]);
  for i := 0 to t.Alloc(s) do
    t[c[Self[i].X - x.start].Increase] := Self[i];
  g := 0;
  for i := 0 to High(r) do
    if (r[i] > 0) then
      z[i] := g.Increase;
  SetLength(Result, g);
  for i := 0 to High(r) do
    if (r[i] > 0) then
    begin
      SetLength(Result[z[i]], r[i]);
      r[i] := 0;
    end;
  for i := 0 to (s - 1) do
  begin
    j := (t[i].Y - y.start);
    Result[z[j]][r[j]] := t[i];
    Inc(r[j]);
  end;
end;

{==============================================================================]
  <YGroupify>
  @action: Groups the points in the TPointArray by their Y-coordinate into a T2DPointArray.
  @note: Sorts the array using QuickSortByXY (based on oAscending) and then groups consecutive points that share the same Y-coordinate.
[==============================================================================}
function TPointArrayHelper.YGroupify(const oAscending: Boolean = True): T2DPointArray; overload;
var
  i, g, b, s: Integer;
  r: TPointArray;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  r := Self.Copy;
  r.QuickSortByXY(oAscending);
  g := 1;
  for i := 1 to (s - 1) do
    if (r[i].Y <> r[i - 1].Y) then
      Inc(g);
  SetLength(Result, g);
  g := 0;
  b := 0;
  for i := 1 to s do
    if ((i = s) or (r[i].Y <> r[i - 1].Y)) then
    begin
      SetLength(Result[g], (i - b));
      Move(r[b], Result[g][0], ((i - b) * SizeOf(TPoint)));
      Inc(g);
      b := i;
    end;
end;

{==============================================================================]
  <YGrouping>
  @action: Groups the points in the TPointArrayHelper by their Y-coordinate into a T2DPointArray without sorting.
  @note: Uses a counting/survey approach based on the Y range of the points to group them in linear time complexity.
[==============================================================================}
function TPointArrayHelper.YGrouping: T2DPointArray; overload;
var
  s, i, j, g: Integer;
  r, z: TIntegerArray;
  x, y: TRange;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  Self.Survey(x, y);
  SetLength(r, (y.stop - y.start + 1));
  SetLength(z, (y.stop - y.start + 1));
  for i := 0 to (s - 1) do
    Inc(r[Self[i].Y - y.start]);
  g := 0;
  for i := 0 to High(r) do
    if (r[i] > 0) then
      z[i] := g.Increase;
  SetLength(Result, g);
  for i := 0 to High(r) do
    if (r[i] > 0) then
    begin
      SetLength(Result[z[i]], r[i]);
      r[i] := 0;
    end;
  for i := 0 to (s - 1) do
  begin
    j := (Self[i].Y - y.start);
    Result[z[j]][r[j]] := Self[i];
    Inc(r[j]);
  end;
end;

{==============================================================================]
  <YGroups>
  @action: Groups points into a 2D point array by their Y coordinates using a sorted linear scan.
  @note: Copies and sorts the points using QuickSortByXY, then partitions them into sub-arrays based on matching Y values.
         Pre-allocates memory and trims dynamic array sizes for optimization.
[==============================================================================}
function TPointArrayHelper.YGroups(const oAscending: Boolean = True): T2DPointArray; overload;
var
  i, g, s, l, p: Integer;
  r: TPointArray;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  r := Self.Copy;
  r.QuickSortByXY(oAscending);
  SetLength(Result, s);
  SetLength(Result[0], s);
  Result[0][0] := r[0];
  g := 0;
  p := 1;
  for i := 1 to High(r) do
    if (r[i].Y <> r[i - 1].Y) then
    begin
      SetLength(Result[g], p);
      p := 1;
      SetLength(Result, (g.Increment + 1));
      SetLength(Result[g], ((s - i) + 1));
      Result[g][0] := r[i];
    end else
      Result[g][p.Increase] := r[i];
  SetLength(Result[g], p);
end;

{==============================================================================]
  <YGroupz>
  @action: Groups points in the array into sub-arrays by matching Y coordinate.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Sorts via
    QuickSortedByYX(rAscending), pre-allocates buffers to avoid repeated
    reallocations, trims unused capacity.
[==============================================================================}
function TPointArrayHelper.YGroupz(const rAscending: Boolean = True): T2DPointArray; overload;
var
  i, l, r, h: Integer;
  s: TPointArray;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  s := Self.QuickSortedByYX(rAscending);
  SetLength(Result, s.Length);
  SetLength(Result[0], l);
  Result[0][0] := s[0];
  r := 0;
  h := 0;
  for i := 1 to High(s) do
    if (s[i].Y <> Result[r][0].Y) then
    begin
      SetLength(Result[r], (h + 1));
      h := 0;
      SetLength(Result[r.Increment], (l - i));
      Result[r][0] := s[i];
    end else
	  Result[r][h.Increment] := s[i];
  SetLength(Result[r], (h + 1));
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <YGroupage>
  @action: Groups points into sub-arrays by matching Y coordinate.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Sorts via
    QuickSortedByYX(rAscending), counts exact group transitions up front so
    Result is allocated once, and slices each [h..i-1] run into Result[r].
[==============================================================================}
function TPointArrayHelper.YGroupage(const rAscending: Boolean = True): T2DPointArray; overload;
var
  i, k, l, r, h: Integer;
  s: TPointArray;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  s := Self.QuickSortedByYX(rAscending);
  r := 1;
  for i := 1 to (l - 1) do
    if (s[i].Y <> s[i - 1].Y) then
      Inc(r);
  SetLength(Result, r);
  r := 0;
  h := 0;
  for i := 1 to l do
    if ((i = l) or (s[i].Y <> s[h].Y)) then
    begin
      SetLength(Result[r], (i - h));
      for k := h to (i - 1) do
        Result[r][k - h] := s[k];
      Inc(r);
      h := i;
    end;
end;

{==============================================================================]
  <YGroupment>
  @action: Groups contiguous points with equal Y coordinates into a 2D array.
  @note: Assumes Self is already ordered/clustered by Y (single-pass run grouping).
         Returns [Self.Copy] when Length < 2; pre-allocates Result to Self.Length,
         slices runs via Self.Ret(s), and trims Result to r + 1. Uses r.Increase.
[==============================================================================}
function TPointArrayHelper.YGroupment: T2DPointArray; overload;
var
  i, l, r, h: Integer;
  s: TRange;
begin
  l := Self.Length;
  if (l < 2) then
    Exit([Self.Copy]);
  SetLength(Result, l);
  s.Create(0, 0);
  r := 0;
  for i := 1 to (l - 1) do
    if (Self[i].Y <> Self[s.start].Y) then
    begin
      Result[r.Increase] := Self.Ret(s);
      s := TRange.Construct(i, i);
    end else
      Inc(s.stop);
  Result[r] := Self.Ret(s);
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <YGroupset>
  @action: Groups points into sub-arrays by Y coordinate using a hash map.
  @note: Returns [Self.Copy] when fewer than 2 points exist. Uses
         specialize TDictionary<Integer, Integer> to count group sizes in first-seen
         order, allocates Result via Alloc, and scatters points into buckets.
[==============================================================================}
function TPointArrayHelper.YGroupset: T2DPointArray; overload;
var
  d: specialize TDictionary<Integer, Integer>;
  l: TIntegerArray;
  i, s, p, r: Integer;
begin
  if (Self.Length < 2) then
    Exit([Self.Copy]);
  d := specialize TDictionary<Integer, Integer>.Create;
  try
    r := 0;
    for i := 0 to High(Self) do
    begin
      s := Self[i].Y;
      if not d.TryGetValue(s, p) then
      begin
        p := r.Increase;
        d.Add(s, p);
        SetLength(l, r);
        l[p] := 1;
      end else
        Inc(l[p]);
    end;
    for i := 0 to Result.Alloc(r) do
    begin
      SetLength(Result[i], l[i]);
      l[i] := 0;
    end;
    for i := 0 to High(Self) do
	begin
      p := d[Self[i].Y];
      Result[p][l[p]] := Self[i];
	  Inc(l[p]);
	end;
  finally
    d.Free;
  end;
end;
{$ENDIF}
