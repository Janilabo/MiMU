{$IFDEF HELPERS}
function Extract(const aBox: TBox): TPointArray; overload;
function ExtractBox(const aBox: TBox): TPointArray; overload;
function ExtractBy(const aBox: TBox): TPointArray; overload;

function Filter(const aBox: TBox): TPointArray; overload;
function FilterBox(const aBox: TBox): TPointArray; overload;
function FilterBy(const aBox: TBox): TPointArray; overload;

function ExtractByX(const aValue: Integer): TPointArray; overload;
function ExtractByX(const aRange: TRange): TPointArray; overload;
function ExtractByX(const aValues: TIntegerArray): TPointArray; overload;

function ExtractByY(const aValue: Integer): TPointArray; overload;
function ExtractByY(const aRange: TRange): TPointArray; overload;
function ExtractByY(const aValues: TIntegerArray): TPointArray; overload;

function FilterByX(const aValue: Integer): TPointArray; overload;
function FilterByX(const aRange: TRange): TPointArray; overload;
function FilterByX(const aValues: TIntegerArray): TPointArray; overload;

function ExtractByEmployment(const aValue: Integer): TPointArray; overload;
function ExtractByEmployment(const aRange: TRange): TPointArray; overload;
function ExtractByEmployment(const aValues: TIntegerArray): TPointArray; overload;
function ExtractByEmploying(const aValue: Integer): TPointArray; overload;
function ExtractByEmploying(const aRange: TRange): TPointArray; overload;
function ExtractByEmploying(const aValues: TIntegerArray): TPointArray; overload;
function ExtractByEmployed(const aValues: TIntegerArray; const oAscending: Boolean = True): TPointArray; overload;

function FilterByEmployment(const aValue: Integer): TPointArray; overload;
function FilterByEmployment(const aRange: TRange): TPointArray; overload;
function FilterByEmployment(const aValues: TIntegerArray): TPointArray; overload;
function FilterByEmploying(const aValue: Integer): TPointArray; overload;
function FilterByEmploying(const aRange: TRange): TPointArray; overload;
function FilterByEmploying(const aValues: TIntegerArray): TPointArray; overload;
function FilterByEmployed(const aValues: TIntegerArray; const oAscending: Boolean = True): TPointArray; overload;

function FilterByY(const aValue: Integer): TPointArray; overload;
function FilterByY(const aRange: TRange): TPointArray; overload;
function FilterByY(const aValues: TIntegerArray): TPointArray; overload;

function XLesser(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;
function XGreater(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;
function YLesser(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;
function YGreater(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;

function Interior(const scan8W: Boolean = False): TPointArray; overload;
function Internal(const scan8W: Boolean = False): TPointArray; overload;

function Noise(const scan8W: Boolean = True): TPointArray; overload;
function Noize(const scan8W: Boolean = True): TPointArray; overload;

function Isomerous: TPointArray; overload;
function Anisomerous: TPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Extract>
  @action: Extracts all points from the TPointArray that lie inside aBox.
  @note: Bounds are inclusive. Preserves original order.
[==============================================================================}
function TPointArrayHelper.Extract(const aBox: TBox): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if ((Self[i].X >= aBox.X1) and (Self[i].X <= aBox.X2) and (Self[i].Y >= aBox.Y1) and (Self[i].Y <= aBox.Y2)) then
      Result[r.Increase] := Self[i];
  if (Self.Length > 0) then
    SetLength(Result, r);
end;

{==============================================================================]
  <ExtractBox>
  @action: Extracts all points from the TPointArray that lie inside aBox.
  @note: Bounds are inclusive. Collects matching indices first and gathers points forward, preserving original order.
[==============================================================================}
function TPointArrayHelper.ExtractBox(const aBox: TBox): TPointArray; overload;
var
  i, l: Integer;
  r: TIntegerArray;
begin
  l := 0;
  for i := 0 to r.Alloc(Self.Length) do
    if (Self[i] in aBox) then
	  r[l.Increase] := i;
  for i := 0 to Result.Alloc(r.Length) do
    Result[i] := Self[r[i]];
end;

{==============================================================================]
  <ExtractBy>
  @action: Extracts all points from the TPointArray that lie inside aBox.
  @note: Bounds are inclusive. Iterates backward to populate Result from the end, preserving original order.
[==============================================================================}
function TPointArrayHelper.ExtractBy(const aBox: TBox): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to High(Self) do
    if (Self[i] in aBox) then
	  Inc(r);
  if (Result.SetSize(r) > 0) then
  for i := High(Self) downto 0 do
    if (Self[i] in aBox) then
	  Result[r.Decrement] := Self[i];
end;

{==============================================================================]
  <Filter>
  @action: Removes all points from the TPointArray that lie inside aBox (keeps points outside).
  @note: Bounds are inclusive. Preserves original order.
[==============================================================================}
function TPointArrayHelper.Filter(const aBox: TBox): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not ((Self[i].X >= aBox.X1) and (Self[i].X <= aBox.X2) and (Self[i].Y >= aBox.Y1) and (Self[i].Y <= aBox.Y2)) then
      Result[r.Increase] := Self[i];
  if (Self.Length > 0) then
    SetLength(Result, r);
end;

{==============================================================================]
  <FilterBox>
  @action: Removes all points from the TPointArray that lie inside aBox (keeps points outside).
  @note: Bounds are inclusive. Collects matching indices first and gathers points forward, preserving original order.
[==============================================================================}
function TPointArrayHelper.FilterBox(const aBox: TBox): TPointArray; overload;
var
  i, l: Integer;
  r: TIntegerArray;
begin
  l := 0;
  for i := 0 to r.Alloc(Self.Length) do
    if not (Self[i] in aBox) then
	  r[l.Increase] := i;
  for i := 0 to Result.Alloc(r.Length) do
    Result[i] := Self[r[i]];
end;

{==============================================================================]
  <FilterBy>
  @action: Removes all points from the TPointArray that lie inside aBox (keeps points outside).
  @note: Bounds are inclusive. Iterates backward to populate Result from the end, preserving original order.
[==============================================================================}
function TPointArrayHelper.FilterBy(const aBox: TBox): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to High(Self) do
    if not (Self[i] in aBox) then
	  Inc(r);
  if (Result.SetSize(r) > 0) then
  for i := High(Self) downto 0 do
    if not (Self[i] in aBox) then
	  Result[r.Decrement] := Self[i];
end;

{==============================================================================]
  <ExtractByX>
  @action: Returns a new point array containing points whose X coordinate
           falls within aRange or equals aValue.
  @note: Non-mutating; preserves original order and duplicates. Pre-allocates
         up to Self.Length and trims Result to the matched count (r).
[==============================================================================}
function TPointArrayHelper.ExtractByX(const aValue: Integer): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].X = aValue) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.ExtractByX(const aRange: TRange): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if aRange.Contains(Self[i].X) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.ExtractByX(const aValues: TIntegerArray): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (aValues.Length > 0) then
  for i := 0 to Result.Alloc(Self.Length) do
    if aValues.Contains(Self[i].X) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <ExtractByY>
  @action: Returns a new point array containing points whose Y coordinate
           falls within aRange or equals aValue.
  @note: Non-mutating; preserves original order and duplicates. Pre-allocates
         up to Self.Length and trims Result to the matched count (r).
[==============================================================================}
function TPointArrayHelper.ExtractByY(const aValue: Integer): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Y = aValue) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.ExtractByY(const aRange: TRange): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if aRange.Contains(Self[i].Y) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.ExtractByY(const aValues: TIntegerArray): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (aValues.Length > 0) then
  for i := 0 to Result.Alloc(Self.Length) do
    if aValues.Contains(Self[i].Y) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterByX>
  @action: Returns a new point array excluding points whose X coordinate
           falls within aRange or equals aValue.
  @note: Non-mutating; complements ExtractByX with the same argument.
         Preserves original order and duplicates, pre-allocates up to
         Self.Length, and trims Result to r.
[==============================================================================}
function TPointArrayHelper.FilterByX(const aValue: Integer): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (Self[i].X = aValue) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.FilterByX(const aRange: TRange): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not aRange.Contains(Self[i].X) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.FilterByX(const aValues: TIntegerArray): TPointArray; overload;
var
  i, r: Integer;
begin
  if (aValues.Length = 0) then
    Exit(Self.Copy);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not aValues.Contains(Self[i].X) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterByY>
  @action: Returns a new point array excluding points whose Y coordinate
           falls within aRange or equals aValue.
  @note: Non-mutating; complements ExtractByY with the same argument.
         Preserves original order and duplicates, pre-allocates up to
         Self.Length, and trims Result to r.
[==============================================================================}
function TPointArrayHelper.FilterByY(const aValue: Integer): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (Self[i].Y = aValue) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.FilterByY(const aRange: TRange): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not aRange.Contains(Self[i].Y) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.FilterByY(const aValues: TIntegerArray): TPointArray; overload;
var
  i, r: Integer;
begin
  if (aValues.Length = 0) then
    Exit(Self.Copy);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not aValues.Contains(Self[i].Y) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <ExtractByEmployment>
  @action: Returns a new point array containing every point whose X or Y coordinate matches the given range, value, or value list.
  @note: Uses logical OR between X and Y checks (matches if X or Y satisfies the predicate), preserves input order, and trims the result array to the exact match count.
[==============================================================================}
function TPointArrayHelper.ExtractByEmployment(const aValue: Integer): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if ((Self[i].X = aValue) or (Self[i].Y = aValue)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.ExtractByEmployment(const aRange: TRange): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (aRange.Contains(Self[i].X) or aRange.Contains(Self[i].Y)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.ExtractByEmployment(const aValues: TIntegerArray): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (aValues.Length > 0) then
  for i := 0 to Result.Alloc(Self.Length) do
    if (aValues.Contains(Self[i].X) or aValues.Contains(Self[i].Y)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <ExtractByEmploying>
  @action: Returns a new array of points where X or Y matches aValue, falls within aRange, or appears in aValues, preserving original order.
  @note: Uses a two-pass count-and-reverse-fill loop with exact allocation and exits early once all matches are placed.
[==============================================================================}
function TPointArrayHelper.ExtractByEmploying(const aValue: Integer): TPointArray; overload;
var
  i, s, r: Integer;
begin
  s := Self.Length;
  r := 0;
  for i := 0 to (s - 1) do
    if ((aValue = Self[i].X) or (aValue = Self[i].Y)) then
      Inc(r);
  SetLength(Result, r);
  while ((r > 0) and (s.Decrement > -1)) do
    if ((aValue = Self[s].X) or (aValue = Self[s].Y)) then
      Result[r.Decrement] := Self[s];
end;

function TPointArrayHelper.ExtractByEmploying(const aRange: TRange): TPointArray; overload;
var
  i, s, r: Integer;
begin
  s := Self.Length;
  r := 0;
  for i := 0 to (s - 1) do
    if (aRange.Contains(Self[i].X) or aRange.Contains(Self[i].Y)) then
      Inc(r);
  SetLength(Result, r);
  while ((r > 0) and (s.Decrement > -1)) do
    if (aRange.Contains(Self[s].X) or aRange.Contains(Self[s].Y)) then
      Result[r.Decrement] := Self[s];
end;

function TPointArrayHelper.ExtractByEmploying(const aValues: TIntegerArray): TPointArray; overload;
var
  i, s, r: Integer;
begin
  if (aValues.Length = 0) then
    Exit([]);
  s := Self.Length;
  r := 0;
  for i := 0 to (s - 1) do
    if (aValues.Contains(Self[i].X) or aValues.Contains(Self[i].Y)) then
      Inc(r);
  SetLength(Result, r);
  while ((r > 0) and (s.Decrement > -1)) do
    if (aValues.Contains(Self[s].X) or aValues.Contains(Self[s].Y)) then
      Result[r.Decrement] := Self[s];
end;

{==============================================================================]
  <ExtractByEmployed>
  @action: Returns a new point array containing every point whose X or Y coordinate is found in a sorted integer array via binary search.
  @note: Requires aValues to be sorted according to oAscending (True = ascending, False = descending);
         matches if X or Y is present, preserves input order, and trims Result to the match count.
[==============================================================================}
function TPointArrayHelper.ExtractByEmployed(const aValues: TIntegerArray; const oAscending: Boolean = True): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  if (aValues.Length > 0) then
  for i := 0 to Result.Alloc(Self.Length) do
    if (aValues.BinaryContain(Self[i].X, oAscending) or aValues.BinaryContain(Self[i].Y, oAscending)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterByEmployment>
  @action: Returns a new point array excluding every point whose X or Y coordinate matches the given range, value, or value list.
  @note: Keeps points where neither X nor Y matches (`not (X_match or Y_match)`), preserves input order, and trims the result array to the exact kept count.
[==============================================================================}
function TPointArrayHelper.FilterByEmployment(const aValue: Integer): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not ((Self[i].X = aValue) or (Self[i].Y = aValue)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.FilterByEmployment(const aRange: TRange): TPointArray; overload;
var
  i, r: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (aRange.Contains(Self[i].X) or aRange.Contains(Self[i].Y)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

function TPointArrayHelper.FilterByEmployment(const aValues: TIntegerArray): TPointArray; overload;
var
  i, r: Integer;
begin
  if (aValues.Length = 0) then
    Exit(Self.Copy);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (aValues.Contains(Self[i].X) or aValues.Contains(Self[i].Y)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterByEmploying>
  @action: Returns a new array of points where neither X nor Y matches aValue, falls within aRange, or appears in aValues, preserving original order.
  @note: Uses a two-pass count-and-reverse-fill loop with exact allocation and exits early once all remaining points are placed.
[==============================================================================}
function TPointArrayHelper.FilterByEmploying(const aValue: Integer): TPointArray; overload;
var
  i, s, r: Integer;
begin
  s := Self.Length;
  r := 0;
  for i := 0 to (s - 1) do
    if not ((aValue = Self[i].X) or (aValue = Self[i].Y)) then
      Inc(r);
  SetLength(Result, r);
  while ((r > 0) and (s.Decrement > -1)) do
    if not ((aValue = Self[s].X) or (aValue = Self[s].Y)) then
      Result[r.Decrement] := Self[s];
end;

function TPointArrayHelper.FilterByEmploying(const aRange: TRange): TPointArray; overload;
var
  i, s, r: Integer;
begin
  s := Self.Length;
  r := 0;
  for i := 0 to (s - 1) do
    if not (aRange.Contains(Self[i].X) or aRange.Contains(Self[i].Y)) then
      Inc(r);
  SetLength(Result, r);
  while ((r > 0) and (s.Decrement > -1)) do
    if not (aRange.Contains(Self[s].X) or aRange.Contains(Self[s].Y)) then
      Result[r.Decrement] := Self[s];
end;

function TPointArrayHelper.FilterByEmploying(const aValues: TIntegerArray): TPointArray; overload;
var
  i, s, r: Integer;
begin
  if (aValues.Length = 0) then
    Exit(Self.Copy);
  s := Self.Length;
  r := 0;
  for i := 0 to (s - 1) do
    if not (aValues.Contains(Self[i].X) or aValues.Contains(Self[i].Y)) then
      Inc(r);
  SetLength(Result, r);
  while ((r > 0) and (s.Decrement > -1)) do
    if not (aValues.Contains(Self[s].X) or aValues.Contains(Self[s].Y)) then
      Result[r.Decrement] := Self[s];
end;

{==============================================================================]
  <FilterByEmployed>
  @action: Returns a new point array excluding every point whose X or Y coordinate is found in a sorted integer array via binary search.
  @note: Requires aValues to be sorted according to oAscending (True = ascending, False = descending);
         keeps points where neither X nor Y is present (`not (X_match or Y_match)`), preserves input order, and trims Result to the kept count.
[==============================================================================}
function TPointArrayHelper.FilterByEmployed(const aValues: TIntegerArray; const oAscending: Boolean = True): TPointArray; overload;
var
  i, r: Integer;
begin
  if (aValues.Length = 0) then
    Exit(Self.Copy);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (aValues.BinaryContain(Self[i].X, oAscending) or aValues.BinaryContain(Self[i].Y, oAscending)) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <XLesser>
  @action: Partitions points into those with X less than (or equal to, if inclusive) `target` as Result and all other points into `remainder`.
  @note: Preallocates both arrays to `Self.Length` and trims them to counts `a` and `b` via `Fize`; runs in O(n) time and O(n) memory.
[==============================================================================}
function TPointArrayHelper.XLesser(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;
var
  i, a, b: Integer;
begin
  a := 0;
  b := 0;
  case inclusive of
    False:
    for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].X < target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
    True:
	for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].X <= target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
  end;
  Result.Fize(a);
  remainder.Fize(b);
end;

{==============================================================================]
  <XGreater>
  @action: Partitions points into those with X greater than (or equal to, if inclusive) `target` as Result and all other points into `remainder`.
  @note: Preallocates both arrays to `Self.Length` and trims them to counts `a` and `b` via `Fize`; runs in O(n) time and O(n) memory.
[==============================================================================}
function TPointArrayHelper.XGreater(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;
var
  i, a, b: Integer;
begin
  a := 0;
  b := 0;
  case inclusive of
    False:
    for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].X > target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
	True:
	for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].X >= target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
  end;
  Result.Fize(a);
  remainder.Fize(b);
end;

{==============================================================================]
  <YLesser>
  @action: Partitions points into those with Y less than (or equal to, if inclusive) `target` as Result and all other points into `remainder`.
  @note: Preallocates both arrays to `Self.Length` and trims them to counts `a` and `b` via `Fize`; runs in O(n) time and O(n) memory.
[==============================================================================}
function TPointArrayHelper.YLesser(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;
var
  i, a, b: Integer;
begin
  a := 0;
  b := 0;
  case inclusive of
    False:
    for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].Y < target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
	True:
	for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].Y <= target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
  end;
  Result.Fize(a);
  remainder.Fize(b);
end;

{==============================================================================]
  <YGreater>
  @action: Partitions points into those with Y greater than (or equal to, if inclusive) `target` as Result and all other points into `remainder`.
  @note: Preallocates both arrays to `Self.Length` and trims them to counts `a` and `b` via `Fize`; runs in O(n) time and O(n) memory.
[==============================================================================}
function TPointArrayHelper.YGreater(const target: Integer; var remainder: TPointArray; const inclusive: Boolean = False): TPointArray; overload;
var
  i, a, b: Integer;
begin
  a := 0;
  b := 0;
  case inclusive of
    False:
    for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].Y > target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
	True:
	for i := 0 to Result.Alloc(remainder.SetSize(Self.Length)) do
      if (Self[i].Y >= target) then
        Result[a.Increase] := Self[i]
      else
        remainder[b.Increase] := Self[i];
  end;
  Result.Fize(a);
  remainder.Fize(b);
end;

{==============================================================================]
  <Interior>
  @action: Returns non-edge (interior) points from a point array whose required 4-way or 8-way neighbors are all present.
  @note: Maps points onto a bounding-box boolean grid (T2DBooleanArray) via Self.Bounds(w, h),
         skips points touching the grid border and any array with fewer than 5 points or bounding box width/height less than 3,
		 and keeps points with all 4 orthogonal neighbors present (plus all 4 diagonal neighbors when scan8W is True). scan8W defaults to False.
[==============================================================================}
function TPointArrayHelper.Interior(const scan8W: Boolean = False): TPointArray; overload;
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
      Result[l.Increase] := Self[i];
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Internal>
  @action: Returns interior (non-edge) points from a point array whose required 4-way or 8-way neighbors are all present.
  @note: Groups points via XTo2D, skips arrays with fewer than 5 points or fewer than 3 X-columns,
         checks same-column vertical neighbors (Y - 1 and Y + 1) directly,
		 and uses BinaryCountOf over [y - d .. y + d] (where d = Ord(scan8W) and n = 2*d + 1) on adjacent X - 1 and X + 1 columns
		 when both exist at exact step 1. scan8W defaults to False.
[==============================================================================}
function TPointArrayHelper.Internal(const scan8W: Boolean = False): TPointArray; overload;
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
        Result[l.Increase] := Self[z[r][j]];
    end;
  SetLength(Result, l);
end;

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
  if (Self.Length = 0) then
    Exit;
  if (Self.Length = 1) then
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
  <Isomerous>
  @action: Returns a filtered copy containing only points where X = Y.
  @note: Greek-inspired naming for equal X and Y coordinates (diagonal y = x);
         complement of Anisomerous.
[==============================================================================}
function TPointArrayHelper.Isomerous: TPointArray; overload;
var
  r, i: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].X = Self[i].Y) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <Anisomerous>
  @action: Returns a filtered copy containing only points where X <> Y.
  @note: Greek-inspired naming for unequal X and Y coordinates (off y = x);
         complement of Isomerous.
[==============================================================================}
function TPointArrayHelper.Anisomerous: TPointArray; overload;
var
  r, i: Integer;
begin
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].X <> Self[i].Y) then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;
{$ENDIF}
