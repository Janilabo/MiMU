{$IFDEF HELPERS}
function Extract(const aBox: TBox): TPointArray; overload;
function ExtractBox(const aBox: TBox): TPointArray; overload;
function ExtractBy(const aBox: TBox): TPointArray; overload;

function Filter(const aBox: TBox): TPointArray; overload;
function FilterBox(const aBox: TBox): TPointArray; overload;
function FilterBy(const aBox: TBox): TPointArray; overload;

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
