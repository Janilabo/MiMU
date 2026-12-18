{$IFDEF HELPERS}
function Xvalued(const value: Integer): TIntegerArray; overload;
function Xvalued(const values: TIntegerArray): TIntegerArray; overload;
function Yvalued(const value: Integer): TIntegerArray; overload;
function Yvalued(const values: TIntegerArray): TIntegerArray; overload;

function Scan(const area: TBox): TIntegerArray; overload;
function Scan(const area: TCircle): TIntegerArray; overload;

function Employment(const aValue: Integer): TIntegerArray; overload;
function Employment(const aRange: TRange): TIntegerArray; overload;
function Employment(const aValues: TIntegerArray): TIntegerArray; overload;

function Interio(const scan8W: Boolean = False): TIntegerArray; overload;
function Interna(const scan8W: Boolean = False): TIntegerArray; overload;

function Noisy(const scan8W: Boolean = True): TIntegerArray; overload;
function Noizy(const scan8W: Boolean = True): TIntegerArray; overload;

function Isomeral: TIntegerArray; overload;
function Anisomeral: TIntegerArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Xvalued>
  @action: Returns the indices of all points whose X coordinate equals the given value.
  @note: Single linear pass that preallocates Self.Length and trims to the match count.
         Indices come out in ascending order (original array order). Returns an empty
         array if Self is empty or no point matches. Does not modify Self.
[==============================================================================}
function TPointArrayHelper.Xvalued(const value: Integer): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (Result.SetSize(Self.Length) = 0) then
    Exit;
  r := 0;
  for i := 0 to High(Self) do
    if (Self[i].X = value) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Xvalued>
  @action: Returns the indices of all points whose X coordinate equals any of the
           given values.
  @note: Sorts a copy of values once (QuickSorted), then tests each point's X with a
         binary search, so the cost is O(k log k + n log k) for k values and n points.
         Indices come out in ascending order (original array order). Duplicate
         entries in values are harmless. Returns an empty array if Self or values is
         empty, or nothing matches. Does not modify Self or values.
[==============================================================================}
function TPointArrayHelper.Xvalued(const values: TIntegerArray): TIntegerArray; overload;
var
  i, r: Integer;
  v: TIntegerArray;
begin
  if (values.Length = 0) then
    Exit([]);
  if (Result.SetSize(Self.Length) = 0) then
    Exit;
  v := values.QuickSorted;
  r := 0;
  for i := 0 to High(Self) do
    if v.BinaryContains(Self[i].X) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Yvalued>
  @action: Returns the indices of all points whose Y coordinate equals the given value.
  @note: Single linear pass that preallocates Self.Length and trims to the match count.
         Indices come out in ascending order (original array order). Returns an empty
         array if Self is empty or no point matches. Does not modify Self.
[==============================================================================}
function TPointArrayHelper.Yvalued(const value: Integer): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (Result.SetSize(Self.Length) = 0) then
    Exit;
  r := 0;
  for i := 0 to High(Self) do
    if (Self[i].Y = value) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Yvalued>
  @action: Returns the indices of all points whose Y coordinate equals any of the
           given values.
  @note: Sorts a copy of values once (QuickSorted), then tests each point's Y with a
         binary search, so the cost is O(k log k + n log k) for k values and n points.
         Indices come out in ascending order (original array order). Duplicate
         entries in values are harmless. Returns an empty array if Self or values is
         empty, or nothing matches. Does not modify Self or values.
[==============================================================================}
function TPointArrayHelper.Yvalued(const values: TIntegerArray): TIntegerArray; overload;
var
  i, r: Integer;
  v: TIntegerArray;
begin
  if (values.Length = 0) then
    Exit([]);
  if (Result.SetSize(Self.Length) = 0) then
    Exit;
  v := values.QuickSorted;
  r := 0;
  for i := 0 to High(Self) do
    if v.BinaryContains(Self[i].Y) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Scan>
  @action: Returns the indices of all points in the TPointArray that lie inside area (TBox).
  @note: Bounds are inclusive. Preserves ascending index order.
[==============================================================================}
function TPointArrayHelper.Scan(const area: TBox): TIntegerArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (Self.Length > 0) then
    for i := 0 to Result.Alloc(Self.Length) do
      if area.Contains(Self[i]) then
        Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Scan>
  @action: Returns the indices of all points in the TPointArray that lie inside area (TCircle).
  @note: Boundary points are included. Preserves ascending index order.
[==============================================================================}
function TPointArrayHelper.Scan(const area: TCircle): TIntegerArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (Self.Length > 0) then
    for i := 0 to Result.Alloc(Self.Length) do
      if area.Contains(Self[i]) then
        Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Employment>
  @action: Returns the indices of all points in Self whose X or Y coordinate matches aValue, falls within aRange, or appears in aValues.
  @note: Non-mutating; evaluates logical OR across X and Y checks, preserves ascending index order, pre-allocates up to Self.Length, and trims Result to r.
[==============================================================================}
function TPointArrayHelper.Employment(const aValue: Integer): TIntegerArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if ((Self[i].X = aValue) or (Self[i].Y = aValue)) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

function TPointArrayHelper.Employment(const aRange: TRange): TIntegerArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (aRange.Contains(Self[i].X) or aRange.Contains(Self[i].Y)) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

function TPointArrayHelper.Employment(const aValues: TIntegerArray): TIntegerArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (aValues.Length > 0) then
  for i := 0 to Result.Alloc(Self.Length) do
    if (aValues.Contains(Self[i].X) or aValues.Contains(Self[i].Y)) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Interio>
  @action: Returns the indices of non-edge (interior) points in a point array whose required 4-way or 8-way neighbors are all present.
  @note: Maps points onto a bounding-box boolean grid (T2DBooleanArray) via Self.Bounds(w, h),
         skips points on the grid border and any array with fewer than 5 points or bounding box width/height less than 3,
		 and records original indices of points with all 4 orthogonal neighbors present (plus all 4 diagonal neighbors when scan8W is True).
		 scan8W defaults to False.
[==============================================================================}
function TPointArrayHelper.Interio(const scan8W: Boolean = False): TIntegerArray; overload;
var
  b: TBox;
  w, h, i, x, y, l: Integer;
  g: T2DBooleanArray;
  c: Boolean;
begin
  if (Self.Length < 5) then
    Exit([]);
  b := Self.Bounds(w, h);
  if ((w < 3) or (h < 3)) then
    Exit([]);
  SetLength(g, w, h);
  for i := 0 to High(Self) do
    g[Self[i].X - b.X1][Self[i].Y - b.Y1] := True;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
  begin
    x := (Self[i].X - b.X1);
    y := (Self[i].Y - b.Y1);
    if ((x <= 0) or (x >= (w - 1)) or (y <= 0) or (y >= (h - 1))) then
      Continue;
    c := (g[x - 1][y] and g[x + 1][y] and g[x][y - 1] and g[x][y + 1]);
    if (c and scan8W) then
      c := (g[x - 1][y - 1] and g[x + 1][y - 1] and g[x - 1][y + 1] and g[x + 1][y + 1]);
    if c then
      Result[l.Increase] := i;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Interna>
  @action: Returns the indices of interior (non-edge) points in a point array whose required 4-way or 8-way neighbors are all present.
  @note: Companion index-returning counterpart to Internal using XTo2D and BinaryCountOf over [y - d .. y + d] (d = Ord(scan8W), n = 2*d + 1) on adjacent X - 1 and X + 1 columns
         when both exist at step 1, alongside direct same-column Y - 1 and Y + 1 checks. Skips arrays with fewer than 5 points or fewer than 3 X-columns; scan8W defaults to False.
[==============================================================================}
function TPointArrayHelper.Interna(const scan8W: Boolean = False): TIntegerArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  r, j, l, d, n: Integer;
  i: Boolean;
begin
  if (Self.Length < 5) then
    Exit([]);
  h := Self.XTo2D(v, z);
  if (h.Length < 3) then
    Exit([]);
  d := Ord(scan8W);
  n := ((2 * d) + 1);
  SetLength(Result, Self.Length);
  l := 0;
  for r := 1 to (High(h) - 1) do
    if not ((v[r - 1] <> (v[r] - 1)) or (v[r + 1] <> (v[r] + 1))) then
    for j := 1 to (High(h[r]) - 1) do
    begin
      i := ((h[r][j - 1] = (h[r][j] - 1)) and (h[r][j + 1] = (h[r][j] + 1)));
      if i then
        i := (h[r - 1].BinaryCountOf(TRange.Construct((h[r][j] - d), (h[r][j] + d))) >= n);
      if i then
        i := (h[r + 1].BinaryCountOf(TRange.Construct((h[r][j] - d), (h[r][j] + d))) >= n);
      if i then
        Result[l.Increase] := z[r][j];
    end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Noisy>
  @action: Returns the indices of isolated (noise) points in a point array that have no neighboring points in an 8-way or 4-way neighborhood.
  @note: Maps points onto a bounding-box boolean grid (T2DBooleanArray) via Self.Bounds(w, h) and records the original indices of points with zero adjacent neighbors present.
         scan8W defaults to True (checks all 8 surrounding positions including diagonals; False checks only the 4 orthogonal neighbors).
		 Returns [] if Self is empty, or [0] if Self has length 1.
[==============================================================================}
function TPointArrayHelper.Noisy(const scan8W: Boolean = True): TIntegerArray; overload;
var
  b: TBox;
  w, h, i, x, y, l: Integer;
  g: T2DBooleanArray;
  n: Boolean;
begin
  if (Self.Length = 0) then
    Exit([]);
  if (Self.Length = 1) then
    Exit([0]);
  b := Self.Bounds(w, h);
  SetLength(g, w, h);
  for i := 0 to High(Self) do
    g[Self[i].X - b.X1][Self[i].Y - b.Y1] := True;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
  begin
    x := (Self[i].X - b.X1);
    y := (Self[i].Y - b.Y1);
    n := False;
    if ((x > 0) and g[x - 1][y]) then
      n := True;
    if ((not n) and (x < (w - 1)) and g[x + 1][y]) then
      n := True;
    if ((not n) and (y > 0) and g[x][y - 1]) then
      n := True;
    if ((not n) and (y < (h - 1)) and g[x][y + 1]) then
      n := True;
    if ((not n) and scan8W) then
    begin
      if ((x > 0) and (y > 0) and g[x - 1][y - 1]) then
        n := True;
      if ((not n) and (x < (w - 1)) and (y > 0) and g[x + 1][y - 1]) then
        n := True;
      if ((not n) and (x > 0) and (y < (h - 1)) and g[x - 1][y + 1]) then
        n := True;
      if ((not n) and (x < (w - 1)) and (y < (h - 1)) and g[x + 1][y + 1]) then
        n := True;
    end;
    if not n then
      Result[l.Increase] := i;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Noizy>
  @action: Returns the indices of isolated (noise) points in a point array that have no neighboring points in an 8-way or 4-way neighborhood.
  @note: Companion index-returning counterpart to Noise, recording original indices from Self for points with zero adjacent neighbors present.
         scan8W defaults to True (checks all 8 surrounding positions including diagonals; False checks only the 4 orthogonal neighbors).
		 Returns empty if Self is empty, or [0] if Self has length 1.
[==============================================================================}
function TPointArrayHelper.Noizy(const scan8W: Boolean = True): TIntegerArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  j, r, k, d: Integer;
  n: Boolean;
begin
  if (Self.Length = 0) then
    Exit([]);
  if (Self.Length = 1) then
    Exit([0]);
  h := Self.XTo2D(v, z);
  d := Ord(scan8W);
  SetLength(Result, Self.Length);
  k := 0;
  for r := 0 to High(h) do
    for j := 0 to High(h[r]) do
    begin
      n := (((j > 0) and (h[r][j - 1] = (h[r][j] - 1))) or ((j < High(h[r])) and (h[r][j + 1] = (h[r][j] + 1))));
      if ((not n) and (r > 0) and (v[r - 1] = (v[r] - 1))) then
        n := (h[r - 1].BinaryCountOf(TRange.Construct((h[r][j] - d), (h[r][j] + d))) > 0);
      if ((not n) and (r < High(h)) and (v[r + 1] = (v[r] + 1))) then
        n := (h[r + 1].BinaryCountOf(TRange.Construct((h[r][j] - d), (h[r][j] + d))) > 0);
      if not n then
        Result[k.Increase] := z[r][j];
    end;
  SetLength(Result, k);
end;

{==============================================================================]
  <Isomeral>
  @action: Returns the indices of all points where X = Y.
  @note: Index-returning overload for the y = x diagonal; complement of Anisomeral.
[==============================================================================}
function TPointArrayHelper.Isomeral: TIntegerArray; overload;
var
  r, i: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].X = Self[i].Y) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Anisomeral>
  @action: Returns the indices of all points where X <> Y.
  @note: Index-returning overload for points off y = x; complement of Isomeral.
[==============================================================================}
function TPointArrayHelper.Anisomeral: TIntegerArray; overload;
var
  r, i: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].X <> Self[i].Y) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;
{$ENDIF}
