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
{$ENDIF}
