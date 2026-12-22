{$IFDEF HELPERS}
function Noise(const scan8W: Boolean = True): TPointArray; overload;
function Noize(const scan8W: Boolean = True): TPointArray; overload;
function Noizage(const scan8W: Boolean = True): TPointArray; overload;
function Hermits(const scan8W: Boolean = True): TPointArray; overload;
function Orphans(const scan8W: Boolean = True): TPointArray; overload;
function Solitaire(const scan8W: Boolean = True): TPointArray; overload;
function Solitude(const scan8W: Boolean = True): TPointArray; overload;

function Isolated(const scan8W: Boolean = True): TPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Noise>
  @action: Returns isolated (noise) points from a point array that have no neighboring points in an 8-way or 4-way neighborhood.
  @note: Maps points onto a bounding-box boolean grid (T2DBooleanArray) via Self.Bounds(w, h) and keeps points with zero adjacent neighbors present.
         scan8W defaults to True (checks all 8 surrounding positions including diagonals; False checks only the 4 orthogonal neighbors).
		 Returns empty if Self is empty, or a copy if Self has length 1.
[==============================================================================}
function TPointArrayHelper.Noise(const scan8W: Boolean = True): TPointArray; overload;
var
  b: TBox;
  w, h, i, x, y, l: Integer;
  g: T2DBooleanArray;
  n: Boolean;
begin
  if (Self.Length < 2) then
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
      Result[l.Increase] := Self[i];
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Noize>
  @action: Returns isolated (noise) points from a point array that have no neighboring points in an 8-way or 4-way neighborhood.
  @note: Groups points via XTo2D and checks vertical neighbors in the same column directly, then uses BinaryCountOf over [y - d .. y + d] (where d = Ord(scan8W),
         i.e., 1 for 8-way or 0 for 4-way) on adjacent X-1 and X+1 columns when present. scan8W defaults to True;
		 Returns a copy when Self.Length is less than 2 (empty or single point).
		 Requires unique points. With exact duplicates, a point that has only a same-row neighbor
         may be wrongly returned as isolated. Use Noise if the array may contain duplicates.
[==============================================================================}
function TPointArrayHelper.Noize(const scan8W: Boolean = True): TPointArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  j, r, k, d: Integer;
  n: Boolean;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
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
        Result[k.Increase] := Self[z[r][j]];
    end;
  SetLength(Result, k);
end;

{==============================================================================]
  <Noizage>
  @action:  Returns all points in the array that have no adjacent neighbors in the set.
  @note: Groups points into sorted per-X columns via XTo2D, collapses duplicate Y
         runs, and checks 4-way or 8-way (when scan8W is True) adjacency within the
         column and on adjacent X columns via binary range search. Arrays with fewer
         than 2 points are returned as a copy; exact duplicate points are preserved
         if the run itself has no neighbors.
[==============================================================================}
function TPointArrayHelper.Noizage(const scan8W: Boolean = True): TPointArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  j, e, m, r, k, d, g, l: Integer;
  n: Boolean;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  h := Self.XTo2D(v, z);
  d := Ord(scan8W);
  SetLength(Result, Self.Length);
  k := 0;
  l := High(h);
  for r := 0 to l do
  begin
    j := 0;
    g := High(h[r]);
    while (j <= g) do
    begin
      e := j;
      while ((e < g) and (h[r][e + 1] = h[r][j])) do
        e := (e + 1);
      n := (((j > 0) and (h[r][j - 1] = (h[r][j] - 1))) or ((e < g) and (h[r][e + 1] = (h[r][j] + 1))));
      if ((not n) and (r > 0) and (v[r - 1] = (v[r] - 1))) then
        n := (h[r - 1].BinaryCountOf(TRange.Construct((h[r][j] - d), (h[r][j] + d))) > 0);
      if ((not n) and (r < l) and (v[r + 1] = (v[r] + 1))) then
        n := (h[r + 1].BinaryCountOf(TRange.Construct((h[r][j] - d), (h[r][j] + d))) > 0);
      if not n then
      for m := j to e do
        Result[k.Increase] := Self[z[r][m]];
      j := (e + 1);
    end;
  end;
  SetLength(Result, k);
end;

{==============================================================================]
  <Hermits>
  @action: Returns all points in the array that have no adjacent neighbors in the set.
  @note: Compares every unordered pair of points in O(n^2) time and flags both as
         having neighbors if they are within 4-way (Manhattan distance 1) or
         8-way (Chebyshev distance 1, when scan8W is True) adjacency, then keeps
         unflagged points. Arrays with fewer than 2 points are returned as a copy;
         unlike Solitaire, exact duplicate points are also flagged as neighbors.
[==============================================================================}
function TPointArrayHelper.Hermits(const scan8W: Boolean = True): TPointArray; overload;
var
  i, j, x, y, l: Integer;
  f: TBooleanArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  for i := 0 to (f.Alloc(Self.Length) - 1) do
    for j := (i + 1) to High(Self) do
    begin
      x := Abs(Self[i].X - Self[j].X);
      y := Abs(Self[i].Y - Self[j].Y);
      if ((scan8W and ((x <= 1) and (y <= 1) and ((x + y) > 0))) or ((not scan8W) and ((x + y) = 1))) then
      begin
        f[i] := True;
        f[j] := True;
      end;
    end;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not f[i] then
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Orphans>
  @action: Returns all points in the array that have no adjacent neighbors in the set.
  @note: Encodes points into 1D column-major indices with stride (h + 2) to prevent
         vertical wrap-around, sorts a copy, and checks 4-way or 8-way (when
         scan8W is True) neighbor ranges via binary search. Arrays with fewer
         than 2 points are returned as a copy; like Hermits, duplicate points
         do not flag each other as neighbors.
[==============================================================================}
function TPointArrayHelper.Orphans(const scan8W: Boolean = True): TPointArray; overload;
var
  b: TBox;
  w, h, s, d, i, l: Integer;
  p, o: TIntegerArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  b := Self.Bounds(w, h);
  s := (h + 2);
  d := Ord(scan8W);
  for i := 0 to p.Alloc(Self.Length) do
    p[i] := (((Self[i].X - b.X1) * s) + (Self[i].Y - b.Y1));
  o := p.Copy;
  o.QuickSort;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (((o.BinaryCountOf(TRange.Construct((p[i] - 1), (p[i] - 1))) > 0) or (o.BinaryCountOf(TRange.Construct((p[i] + 1), (p[i] + 1))) > 0) or (o.BinaryCountOf(TRange.Construct((p[i] - s - d), (p[i] - s + d))) > 0) or (o.BinaryCountOf(TRange.Construct((p[i] + s - d), (p[i] + s + d))) > 0))) then
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Solitaire>
  @action: Returns all points in the array that have no adjacent neighbors in the set.
  @note: Builds a 1-pixel-padded bounding-box grid and marks 4-way (or 8-way when
         scan8W is True) neighbors of every point without marking the point itself,
         then keeps only points whose cell remains False. Arrays with fewer than 2
         points are returned as a copy; duplicate points eliminate each other.
[==============================================================================}
function TPointArrayHelper.Solitaire(const scan8W: Boolean = True): TPointArray; overload;
var
  b: TBox;
  w, h, i, x, y, l: Integer;
  g: T2DBooleanArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  b := Self.Bounds(w, h);
  SetLength(g, (w + 2), (h + 2));
  for i := 0 to High(Self) do
  begin
    x := (Self[i].X - b.X1 + 1);
    y := (Self[i].Y - b.Y1 + 1);
    g[x - 1][y] := True;
    g[x + 1][y] := True;
    g[x][y - 1] := True;
    g[x][y + 1] := True;
    if scan8W then
    begin
      g[x - 1][y - 1] := True;
      g[x - 1][y + 1] := True;
      g[x + 1][y - 1] := True;
      g[x + 1][y + 1] := True;
    end;
  end;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not g[Self[i].X - b.X1 + 1][Self[i].Y - b.Y1 + 1] then
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Solitude>
  @action: Returns all points in the array that have no adjacent neighbors in the set.
  @note: Linearized 1D bitmap equivalent of Solitaire: allocates a 1-cell-padded
         TBooleanArray of size (w + 2) * (h + 2) with width-major stride s = w + 2,
         marks 4-way (or 8-way when scan8W is True) neighbor offsets around each
         point without marking the point itself, and keeps only points whose cell
         remains False. Arrays with fewer than 2 points are returned as a copy;
         duplicate points cancel each other out.
[==============================================================================}
function TPointArrayHelper.Solitude(const scan8W: Boolean = True): TPointArray; overload;
var
  b: TBox;
  w, h, s, i, x, y, p, l: Integer;
  g: TBooleanArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  b := Self.Bounds(w, h);
  s := (w + 2);
  SetLength(g, (s * (h + 2)));
  for i := 0 to High(Self) do
  begin
    x := (Self[i].X - b.X1 + 1);
    y := (Self[i].Y - b.Y1 + 1);
    p := ((y * s) + x);
    g[p - 1] := True;
    g[p + 1] := True;
    g[p - s] := True;
    g[p + s] := True;
    if scan8W then
    begin
      g[p - s - 1] := True;
      g[p - s + 1] := True;
      g[p + s - 1] := True;
      g[p + s + 1] := True;
    end;
  end;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not g[(((Self[i].Y - b.Y1 + 1) * s) + (Self[i].X - b.X1 + 1))] then
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Isolated>
  @action: Returns points that are unique and have no adjacent neighbors.
  @note: scan8W defaults to True. Every copy of a repeated point is removed.
         Preserves original order. O(n^2) time, O(n) space.
[==============================================================================}
function TPointArrayHelper.Isolated(const scan8W: Boolean = True): TPointArray; overload;
var
  f: TBooleanArray;
  i, j, x, y, r, l: Integer;
begin
  l := Self.Length;
  if (l < 2) then
    Exit(Self.Copy);
  for i := 0 to (f.SetSize(l) - 2) do
    for j := (i + 1) to (l - 1) do
    begin
      x := Abs(Self[i].X - Self[j].X);
      y := Abs(Self[i].Y - Self[j].Y);
      if ((x <= 1) and (y <= 1) and (scan8W or ((x + y) <= 1))) then
      begin
        f[i] := True;
        f[j] := True;
      end;
    end;
  r := 0;
  for i := 0 to Result.Alloc(l) do
    if not f[i] then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;
{$ENDIF}
