{$IFDEF HELPERS}
function Reverse: Boolean; overload;
function Reversed: M2DArray; overload;
function Reversify: Boolean; overload;

function Reversalify: Integer; overload;
function Reversalize: Integer; overload;
function Reversalized: M2DArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Reverse>
  @action: Reverses the 2D array in place.
  @note: Returns True only if the array contained 2 or more elements.
         Returns False if Length < 2 (no operation performed).
[==============================================================================}
function M2DArrayHelper.Reverse: Boolean; overload;
var
  r: TRange;
begin
  Result := (Self.Length > 1);
  if not Result then
    Exit;
  r.create(0, High(Self));
  while (r.start < r.stop) do
    Self[r.start.Increase].Swapped(Self[r.stop.Decrease]);
end;

{==============================================================================]
  <Reversify>
  @action: Reverses the order of elements in a 2D array.
           Works by creating a temporary array and copying elements in reverse order.
  @note: - The operation modifies Self in place.
         - Returns True if the array had 2 or more elements (reversal performed).
         - Returns False if the array had 0 or 1 element (nothing changed).
[==============================================================================}
function M2DArrayHelper.Reversed: M2DArray; overload;
var
  i, l: Integer;
begin
  l := Result.SetSize(Self.Length);
  for i := 0 to (l - 1) do
    Result[i] := Self[(l - 1) - i];
end;

{==============================================================================]
  <Reversify>
  @action: Reverses the order of elements in a 2D array.
           Works by creating a temporary array and copying elements in reverse order.
  @note: - The operation modifies Self in place.
         - Returns True if the array had 2 or more elements (reversal performed).
         - Returns False if the array had 0 or 1 element (nothing changed).
[==============================================================================}
function M2DArrayHelper.Reversify: Boolean; overload;
var
  s: M2DArray;
  i, l: Integer;
begin
  l := Self.Length;
  Result := (l > 1);
  if not Result then
    Exit;
  SetLength(s, l);
  for i := 0 to (l - 1) do
    s[i] := Self[(l - 1) - i];
  Self := s;
end;

{==============================================================================]
  <Reversalify>
  @action: Reverses each inner row of Self in place and returns the total number of element swaps performed.
  @note: Uses Result.Accrete(Self[i].Length div 2) in the loop bound to accumulate swap counts;
         rows with fewer than 2 elements add 0 swaps and perform no iterations.
[==============================================================================}
function M2DArrayHelper.Reversalify: Integer; overload;
var
  i, j, l: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    for j := 0 to (Result.Accrete(Self[i].Length div 2) - 1) do
      Swap(Self[i][(Self[i].Length - 1) - j], Self[i][j]);
end; 

{==============================================================================]
  <Reversalize>
  @action: Reverses each inner row of Self in place and returns the total number of element swaps performed.
  @note: Skips rows with fewer than 2 elements and adds (Length div 2) swaps per qualifying row.
[==============================================================================}
function M2DArrayHelper.Reversalize: Integer; overload;
var
  i, j, l: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
  begin
    l := Self[i].Length;
    if (l < 2) then
      Continue;
    for j := 0 to ((l div 2) - 1) do
      Swap(Self[i][(l - 1) - j], Self[i][j]);
    Inc(Result, (l div 2));
  end;
end;

{==============================================================================]
  <Reversalized>
  @action: Returns a new 2D array with each inner row of Self reversed in element order.
  @note: Allocates outer and inner dimensions to match Self without modifying Self in place.
[==============================================================================}
function M2DArrayHelper.Reversalized: M2DArray; overload;
var
  i, j, l: Integer;
begin
  for i := 0 to Result.Alloc(Self.Length) do
    for j := 0 to Result[i].Alloc(Self[i].Length) do
      Result[i][(Self[i].Length - 1) - j] := Self[i][j];
end;
{$ENDIF}