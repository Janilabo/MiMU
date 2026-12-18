{$IFDEF HELPERS}
function Edge(const scan8W: Boolean = False): TPointArray; overload;
function Edges(const scan8W: Boolean = False): TPointArray; overload;
function Edgez(const scan8W: Boolean = False): TPointArray; overload;
function Edgify(const scan8W: Boolean = False): TPointArray; overload;
function Edging(const scan8W: Boolean = False): TPointArray; overload;
function Edqe(const scan8W: Boolean = False): TPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Edge>
  @action: Returns with all the edge-points from arr.
           Supports both, 4-way and 8-way direction scanning styles.
  @note: Edge-points are points that are on the edge of the TPointArray, not completely surrounded by other points.
[==============================================================================}
function TPointArrayHelper.Edge(const scan8W: Boolean = False): TPointArray; overload;
var
  i, x, y, w, h, r: Integer;
  m: T2DBooleanArray;
  b: TBox;
begin
  if (Self.Length > 4) then
  begin
    b := Self.Bounds;
    b := b.Expand;
    b.Size(w, h);
    m := T2D.Create(False, w, h);
    for i := 0 to High(Self) do
      m[Self[i].X - b.X1][Self[i].Y - b.Y1] := True;
    SetLength(Result, (w * h));
    w := (w - 2);
    h := (h - 2);
    r := 0;
    case scan8W of
      False:
      for y := 1 to h do
        for x := 1 to w do
          if (m[x][y] and not (m[x - 1][y] and m[x][y - 1] and m[x + 1][y] and m[x][y + 1])) then
            Result[r.Increase].Create((x + b.X1), (y + b.Y1));
      True:
      for y := 1 to h do
        for x := 1 to w do
          if (m[x][y] and not (m[x - 1][y] and m[x][y - 1] and m[x + 1][y] and m[x][y + 1] and m[x - 1][y - 1] and m[x - 1][y + 1] and m[x + 1][y - 1] and m[x + 1][y + 1])) then
            Result[r.Increase].Create((x + b.X1), (y + b.Y1));
    end;
    SetLength(Result, r);
    SetLength(m, 0);
  end else
    Result := Self.Copy;
end;

{==============================================================================]
  <Edges>
  @action: Returns the edge (boundary) points of a point array by filtering out interior points whose 4-way or 8-way neighbors are all present.
  @note: When scan8W is False (default), a point is kept as an edge if any of its 4 orthogonal neighbors is missing (or if it lies in a column without adjacent x-1 and x+1 columns).
         When scan8W is True, a point is kept if any of its 8 surrounding neighbors is missing.
		 Arrays of length 4 or fewer are returned as a copy without filtering.
		 Uses two-pointer scanning over XTo2D-grouped coordinates for linear-time neighbor checks.
[==============================================================================}
function TPointArrayHelper.Edges(const scan8W: Boolean = False): TPointArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  j, r, l, x, u, d, t, b: Integer;
  e: Boolean;
begin
  if (Self.Length <= 4) then
    Exit(Self.Copy);
  h := Self.XTo2D(v, z);
  SetLength(Result, Self.Length);
  l := 0;
  for r := 0 to High(h) do
  begin
    if not ((r > 0) and (r < High(h)) and (v[r - 1] = (v[r] - 1)) and (v[r + 1] = (v[r] + 1))) then
    begin
      for j := 0 to High(h[r]) do
        Result[l.Increase] := Self[z[r][j]];
      Continue;
    end;
    t := h[r - 1].Length;
    b := h[r + 1].Length;
    u := 0;
    d := 0;
    for j := 0 to High(h[r]) do
    begin
      x := h[r][j];
      e := ((j = 0) or (j = High(h[r])) or (h[r][j - 1] <> (x - 1)) or (h[r][j + 1] <> (x + 1)));
      if not e then
      case scan8W of
        True:
        begin
          while ((u < t) and (h[r - 1][u] < (x - 1))) do
            Inc(u);
          while ((d < b) and (h[r + 1][d] < (x - 1))) do
            Inc(d);
          e := (((u + 2) >= t) or (h[r - 1][u] <> (x - 1)) or (h[r - 1][u + 1] <> x) or (h[r - 1][u + 2] <> (x + 1)) or ((d + 2) >= b) or (h[r + 1][d] <> (x - 1)) or (h[r + 1][d + 1] <> x) or (h[r + 1][d + 2] <> (x + 1)));
        end;
        False:
        begin
          while ((u < t) and (h[r - 1][u] < x)) do
            Inc(u);
          while ((d < b) and (h[r + 1][d] < x)) do
            Inc(d);
          e := ((u >= t) or (h[r - 1][u] <> x) or (d >= b) or (h[r + 1][d] <> x));
        end;
      end;
      if e then
        Result[l.Increase] := Self[z[r][j]];
    end;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Edgez>
  @action: Returns the edge (boundary) points of a point array by filtering out interior points whose 4-way or 8-way neighbors are all present.
  @note: Similar to Edges, but checks vertical/diagonal neighbors via BinaryCountage on adjacent XTo2D rows instead of two-pointer scanning,
         and checks boundary conditions inline per point. Returns a copy for arrays of length 4 or fewer.
[==============================================================================}
function TPointArrayHelper.Edgez(const scan8W: Boolean = False): TPointArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  j, r, l: Integer;
  e: Boolean;
begin
  if (Self.Length <= 4) then
    Exit(Self.Copy);
  h := Self.XTo2D(v, z);
  SetLength(Result, Self.Length);
  l := 0;
  for r := 0 to High(h) do
    for j := 0 to High(h[r]) do
    begin
      e := ((r = 0) or (r = High(h)) or (v[r - 1] <> (v[r] - 1)) or (v[r + 1] <> (v[r] + 1)) or (j = 0) or (j = High(h[r])) or (h[r][j - 1] <> (h[r][j] - 1)) or (h[r][j + 1] <> (h[r][j] + 1)));
      if not e then
        if scan8W then
          e := (h[r - 1].BinaryCount(TRange.Construct((h[r][j] - 1), (h[r][j] + 1))) <> 3) or (h[r + 1].BinaryCount(TRange.Construct((h[r][j] - 1), (h[r][j] + 1))) <> 3)
        else
          e := (h[r - 1].BinaryCount(TRange.Construct(h[r][j], h[r][j])) <> 1) or (h[r + 1].BinaryCount(TRange.Construct(h[r][j], h[r][j])) <> 1);
      if e then
        Result[l.Increase] := Self[z[r][j]];
    end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Edgify>
  @action: Returns the edge (boundary) points of a point array by filtering out interior points whose 4-way or 8-way neighbors are all present using a bounding-box boolean grid.
  @note: Maps points onto a w x h boolean grid (T2DBooleanArray) derived from Self.Bounds(w, h), marks any point touching the bounding-box border as an edge,
         and otherwise checks 4-way neighbors (plus 4 diagonal neighbors when scan8W is True). Arrays of length 4 or fewer are returned as a copy without filtering.
[==============================================================================}
function TPointArrayHelper.Edgify(const scan8W: Boolean = False): TPointArray; overload;
var
  b: TBox;
  w, h, i, x, y, l: Integer;
  g: T2DBooleanArray;
  e: Boolean;
begin
  if (Self.Length <= 4) then
    Exit(Self.Copy);
  b := Self.Bounds(w, h);
  SetLength(g, w, h);
  for i := 0 to High(Self) do
    g[Self[i].X - b.X1][Self[i].Y - b.Y1] := True;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
  begin
    x := (Self[i].X - b.X1);
    y := (Self[i].Y - b.Y1);
    if ((x <= 0) or (x >= (w - 1)) or (y <= 0) or (y >= (h - 1))) then
    begin
      Result[l.Increase] := Self[i];
      Continue;
    end;
    e := ((not g[x - 1][y]) or (not g[x + 1][y]) or (not g[x][y - 1]) or (not g[x][y + 1]));
    if ((not e) and scan8W) then
      e := ((not g[x - 1][y - 1]) or (not g[x + 1][y - 1]) or (not g[x - 1][y + 1]) or (not g[x + 1][y + 1]));
    if e then
      Result[l.Increase] := Self[i];
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Edging>
  @action: Returns the edge (boundary) points of a point array by filtering out interior points whose 4-way or 8-way neighbors are all present.
  @note: Groups points via XTo2D and uses BinaryCount over ranges to check neighboring x-values in the current and adjacent rows (when adjacent x-1 and x+1 columns exist).
         Returns a copy for arrays of length 4 or fewer.
[==============================================================================}
function TPointArrayHelper.Edging(const scan8W: Boolean = False): TPointArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  j, r, l: Integer;
  i, e: Boolean;
begin
  if (Self.Length <= 4) then
    Exit(Self.Copy);
  h := Self.XTo2D(v, z);
  SetLength(Result, Self.Length);
  l := 0;
  for r := 0 to High(h) do
  begin
    i := ((r > 0) and (r < High(h)) and (v[r - 1] = (v[r] - 1)) and (v[r + 1] = (v[r] + 1)));
    for j := 0 to High(h[r]) do
    begin
      e := not i;
      if not e then
        if scan8W then
          e := ((h[r - 1].BinaryCount(TRange.Construct((h[r][j] - 1), (h[r][j] + 1))) <> 3) or (h[r].BinaryCount(TRange.Construct((h[r][j] - 1), (h[r][j] + 1))) <> 3) or (h[r + 1].BinaryCount(TRange.Construct((h[r][j] - 1), (h[r][j] + 1))) <> 3))
        else
          e := ((h[r].BinaryCount(TRange.Construct((h[r][j] - 1), (h[r][j] + 1))) <> 3) or (h[r - 1].BinaryCount(TRange.Construct(h[r][j], h[r][j])) <> 1) or (h[r + 1].BinaryCount(TRange.Construct(h[r][j], h[r][j])) <> 1));
      if e then
        Result[l.Increase] := Self[z[r][j]];
    end;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Edqe>
  @action: Extracts boundary/edge points from a point array by keeping points
           that have at least one missing neighbor under 4-way or 8-way
           adjacency using binary search membership checks.
  @note: Assumes `Self` is already sorted in scanline order (Y then X) for
         `BinaryContains`; returns a copy of `Self` when `Self.Length <= 4`,
         and runs in O(n * k * log n) time (k = 4 or 8) with O(n) output
         allocation before trimming.
[==============================================================================}
function TPointArrayHelper.Edqe(const scan8W: Boolean = False): TPointArray; overload;
var
  i, d, s, r: Integer;
  e: Boolean;
const
  DX: array[0..7] of Integer = (-1, 1, 0, 0, -1, 1, -1, 1);
  DY: array[0..7] of Integer = (0, 0, -1, 1, -1, -1, 1, 1);
begin
  if (Self.Length <= 4) then
    Exit(Self.Copy);
  s := (4 + (4 * Ord(scan8W)));
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
  begin
    e := False;
    for d := 0 to (s - 1) do
      if not Self.BinaryContains((Self[i].X + DX[d]), (Self[i].Y + DY[d])) then
      begin
        e := True;
        Break;
      end;
    if e then
      Result[r.Increase] := Self[i];
  end;
  SetLength(Result, r);
end;
{$ENDIF}
