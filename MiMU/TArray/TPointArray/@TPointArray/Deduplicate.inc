{$IFDEF HELPERS}
function Dedupify: TPointArray; overload;
function Undupe: TPointArray; overload;
function Unduped: TPointArray; overload;
function Unigue: TPointArray; overload;
function Unigued: TPointArray; overload;
function Unipointed: TPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Dedupify>
  @action: Removes duplicate points from a point array while preserving first-seen order without allocating a 2D bounding-box grid.
  @note: Returns a copy for arrays with fewer than 2 points; otherwise initializes an index array s (0..High(Self)) via s.Alloc(Self.Length),
         sorts s by (Self[idx].X, Self[idx].Y, idx) using s.Switch(i, j), marks later duplicate original indices in boolean array d,
		 and collects non-marked points in their original order.
[==============================================================================}
function TPointArrayHelper.Dedupify: TPointArray; overload;
var
  s: TIntegerArray;
  d: TBooleanArray;
  i, j, a, b, l: Integer;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  for i := 0 to s.Alloc(Self.Length) do
    s[i] := i;
  for i := 0 to (High(s) - 1) do
    for j := (i + 1) to High(s) do
    begin
      a := s[i];
      b := s[j];
      if ((Self[b].X < Self[a].X) or ((Self[b].X = Self[a].X) and (Self[b].Y < Self[a].Y)) or ((Self[b].X = Self[a].X) and (Self[b].Y = Self[a].Y) and (b < a))) then
        s.Switch(i, j);
    end;
  for i := 1 to d.Alloc(Self.Length) do
  begin
    a := s[i - 1];
    b := s[i];
    if ((Self[a].X = Self[b].X) and (Self[a].Y = Self[b].Y)) then
      d[b] := True;
  end;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not d[i] then
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Undupe>
  @action: Removes duplicates from arr.
  @note: Returns number of duplicate items that were removed from arr.
[==============================================================================}
function TPointArrayHelper.Undupe: TPointArray; overload;
begin
  Result := Self.Copy;
  CPointArray.Unique(Result);
end;

{==============================================================================]
  <Unduped>
  @action: Returns arr without duplicates.
  @note: None.
[==============================================================================}
function TPointArrayHelper.Unduped: TPointArray; overload;
var
  i, r, w, h: Integer;
  m: T2DBooleanArray;
  b: TBox;
begin
  r := 0;
  if Self.Exists then
  begin
    b := Self.Bounds(w, h);
    m := T2D.Create(False, w, h);
    for i := 0 to Result.Alloc(Self.Size) do
      if m[Self[i].X - b.X1][Self[i].Y - b.Y1].Enable then
        Result[r.Increase] := Self[i];
    SetLength(m, 0);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Unigue>
  @action: Removes duplicate points from a point array while preserving first-seen order.
  @note: Returns a copy for arrays with fewer than 2 points; otherwise maps points onto a bounding-box boolean grid (T2DBooleanArray) via Self.Bounds(w, h),
         marks visited coordinates, and collects unique points in original order.
[==============================================================================}
function TPointArrayHelper.Unigue: TPointArray; overload;
var
  b: TBox;
  w, h, i, x, y, l: Integer;
  s: T2DBooleanArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  b := Self.Bounds(w, h);
  SetLength(s, w, h);
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
  begin
    x := Self[i].X - b.X1;
    y := Self[i].Y - b.Y1;
    if not s[x][y] then
    begin
      s[x][y] := True;
      Result[l.Increase] := Self[i];
    end;
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Unigued>
  @action: Removes duplicate points from a point array using column grouping without requiring a full bounding-box grid.
  @note: Returns a copy for arrays with fewer than 2 points; otherwise groups points via XTo2D
         and keeps the first occurrence of each distinct Y coordinate within each column (via z[r][0] and adjacent comparisons on sorted h[r]),
		 collecting points in column/Y order.
[==============================================================================}
function TPointArrayHelper.Unigued: TPointArray; overload;
var
  h, z: T2DIntegerArray;
  v: TIntegerArray;
  r, j, l, o: Integer;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  h := Self.XTo2D(v, z);
  SetLength(Result, Self.Length);
  l := 0;
  for r := 0 to High(h) do
    if (h[r].Length > 0) then
    begin
      Result[l.Increase] := Self[z[r][0]];
      o := h[r][0];
      for j := 1 to High(h[r]) do
        if (h[r][j] <> o) then
        begin
          o := h[r][j];
          Result[l.Increase] := Self[z[r][j]];
        end;
    end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Unipointed>
  @action: Removes duplicate points from a point array without allocating a 2D bounding-box grid or column grouping.
  @note: Returns a copy for arrays with fewer than 2 points; otherwise copies Self,
         sorts points by X ascending then Y ascending via p.Switch(i, j),
		 and keeps only points differing from the previous kept point (in sorted X, Y order).
[==============================================================================}
function TPointArrayHelper.Unipointed: TPointArray; overload;
var
  p: TPointArray;
  i, j, l: Integer;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  p := Self.Copy;
  for i := 0 to (High(p) - 1) do
    for j := (i + 1) to High(p) do
      if (p[j].X < p[i].X) or ((p[j].X = p[i].X) and (p[j].Y < p[i].Y)) then
        p.Switch(i, j);
  l := 0;
  for i := 0 to Result.Alloc(p.Length) do
    if ((l = 0) or (p[i].X <> Result[l - 1].X) or (p[i].Y <> Result[l - 1].Y)) then
      Result[l.Increase] := p[i];
  SetLength(Result, l);
end;
{$ENDIF}
