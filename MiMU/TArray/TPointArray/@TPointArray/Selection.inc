{$IFDEF HELPERS}
function Extract(const aBox: TBox): TPointArray; overload;
function ExtractBox(const aBox: TBox): TPointArray; overload;
function ExtractBy(const aBox: TBox): TPointArray; overload;

function Filter(const aBox: TBox): TPointArray; overload;
function FilterBox(const aBox: TBox): TPointArray; overload;
function FilterBy(const aBox: TBox): TPointArray; overload;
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
{$ENDIF}
