{$IFDEF HELPERS}
function Edge(const scan8W: Boolean = False): TPointArray; overload;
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
