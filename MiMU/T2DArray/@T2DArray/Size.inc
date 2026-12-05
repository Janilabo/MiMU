{$IFDEF HELPERS}
function Lengths: TIntegerArray; overload;
function Lengths(var dest: TIntegerArray): Int64; overload;

function Alloc(const sSize: Integer = 1): Integer; overload;
function Fit: Integer; overload;
function Fit(const aSize: Integer): Integer; overload;
function Fit(const aBounds: TRange): Integer; overload;
function Length: Integer; overload;
function Length(var sLengths: TIntegerArray): Integer; overload;
function SetSize(const sSize: Integer = 1): Integer; overload;
function SetSize(const sSize: Integer; const iCreated: MArray): Integer; overload;
function SetSize(const sSize: Integer; const iCreated: MType): Integer; overload;
function Size: Integer; overload;
function Size(var sizes: TIntegerArray): Integer; overload;

function Census: Int64; overload;
function GetTotalSize: Int64; overload;
function Inventory(var items: MArray): Int64; overload;
function Inventory: Int64; overload;
function Population: Int64; overload;
function Sized(var lengths: TIntegerArray): Int64; overload;
function Sized: Int64; overload;
function Total: Int64; overload;
function Totalen: Int64; overload;
function Totaling: Int64; overload;
function Totally: Int64; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Lengths>
  @action: Returns an array containing the element count of each row in the 2D array.
  @note: Allocates Result to Self.Length and stores each row's Length at its corresponding index.
[==============================================================================}
function M2DArrayHelper.Lengths: TIntegerArray; overload;
var
  r: Integer;
begin
  for r := 0 to Result.Alloc(Self.Length) do
    Result[r] := Self[r].Length;
end;

{==============================================================================]
  <Lengths>
  @action: Stores the length of each row in dest and returns the total element count across the 2D array.
  @note: Resizes dest to match Self.Length if needed; uses Int64 for total count and case-insensitive identifier dest.
[==============================================================================}
function M2DArrayHelper.Lengths(var dest: TIntegerArray): Int64; overload;
var
  i: Integer;
begin
  Result := 0;
  if (dest.Length <> Self.Length) then
    SetLength(dest, Self.Length);
  for i := 0 to High(Self) do
  begin
    dest[i] := Self[i].Length;
    Inc(Result, dest[i]);
  end;
end;

{==============================================================================]
  <Alloc>
  @action: Allocates memory for the outer dimension (rows) of the 2D dynamic array up to the specified row size.
  @note: Clears the array if sSize <= 0. Returns the highest valid row index,
         which is (sSize - 1), rather than the total row count.
[==============================================================================}
function M2DArrayHelper.Alloc(const sSize: Integer = 1): Integer; overload;
begin
  Result := (Self.SetSize(sSize) - 1);
end;

{==============================================================================]
  <Fit>
  @action: Calculates and returns the current row capacity (total span of elements) of the 2D dynamic array.
  @note: Accounts for lower and upper index bounds, returning 0 if the array is empty.
[==============================================================================}
function M2DArrayHelper.Fit: Integer; overload;
begin
  Result := ((High(Self) - Low(Self)) + 1);
end;

{==============================================================================]
  <Fit>
  @action: Resizes the 2D dynamic array's outer dimension to a specified size and returns the new size.
  @note: Guarantees the size is non-negative using Max(). Safely handles 0 or 
         negative inputs by clearing the array.
[==============================================================================}
function M2DArrayHelper.Fit(const aSize: Integer): Integer; overload;
begin
  Result := Max(0, aSize);
  SetLength(Self, Result);
end;

{==============================================================================]
  <Fit>
  @action: Resizes the array to fit within the specified range.
  @note:
    - Returns the final array length.
    - If current length is below b.start → array grows to b.start.
    - If current length is above b.stop → array shrinks to b.stop.
    - If current length is within the range → no change.
    - Negative lengths are clamped to 0.
[==============================================================================}
function M2DArrayHelper.Fit(const aBounds: TRange): Integer; overload;
var
  l: Integer;
  b: TRange;
begin
  l := Self.Length;
  b := aBounds.Normalize.ClampMin(0);
  if (l < b.start) then
    Result := b.start
  else if (l > b.stop) then
    Result := b.stop
  else
    Result := l;	
  if (Result <> l) then
    SetLength(Self, Result);
end;

{==============================================================================]
  <Length>
  @action: System.Length()
  @note: None.
[==============================================================================}
function M2DArrayHelper.Length: Integer; overload;
begin
  Result := System.Length(Self);
end;

{==============================================================================]
  <Length>
  @action: System.Length()
  @note: Stores Lengths of 2D part.
[==============================================================================}
function M2DArrayHelper.Length(var sLengths: TIntegerArray): Integer; overload;
var
  i: Integer;
begin
  Result := sLengths.SetSize(Self.Length);
  for i := 0 to (Result - 1) do
    sLengths[i] := Self[i].Length;
end;

{==============================================================================]
  <SetSize>
  @action: Resizes the 2D dynamic array to the specified number of elements.
  @note: If sSize is 0 or negative, the array is cleared. Existing data is 
         preserved if the array is expanded. Uses Math unit for Max().
		 By default sets size as 1!
[==============================================================================}
function M2DArrayHelper.SetSize(const sSize: Integer = 1): Integer; overload;
begin
  SetLength(Self, Max(0, sSize));
  Result := Self.Length;
end;

{==============================================================================]
  <SetSize>
  @action: Resizes the 2D array to a specified number of rows and initializes all newly allocated elements using a provided 1D prototype array.
  @note: Automatically matches the inner column dimension to the length of the prototype array.
[==============================================================================}
function M2DArrayHelper.SetSize(const sSize: Integer; const iCreated: MArray): Integer; overload;
var
  h, i, c, s: Integer;
begin
  s := Self.Length;
  h := High(iCreated);
  for i := s to (Self.SetSize(Max(0, sSize)) - 1) do
    for c := 0 to (Self[i].SetSize(h + 1) - 1) do
      Self[i][c] := iCreated[c];
  Result := Self.Length;
end;

{==============================================================================]
  <SetSize>
  @action: Resizes the 2D array to a specified number of rows and initializes each newly added row as a single-element array containing the provided value.
  @note: Leverages the base single-parameter SetSize method within the loop boundary evaluation.
[==============================================================================}
function M2DArrayHelper.SetSize(const sSize: Integer; const iCreated: MType): Integer; overload;
var
  i, s: Integer;
begin
  s := Self.Length;
  for i := s to (Self.SetSize(Max(0, sSize)) - 1) do
    Self[i] := [iCreated];
  Result := Self.Length;
end;

{==============================================================================]
  <Size>
  @action: System.Length()
  @note: None.
[==============================================================================}
function M2DArrayHelper.Size: Integer; overload;
begin
  Result := ((High(Self) - Low(Self)) + 1);
end;

{==============================================================================]
  <Size>
  @action: System.Length()
  @note: Stores Lengths of 2D part.
[==============================================================================}
function M2DArrayHelper.Size(var sizes: TIntegerArray): Integer; overload;
var
  i: Integer;
begin
  Result := sizes.SetSize(Self.Size);
  for i := 0 to (Result - 1) do
    sizes[i] := Self[i].Size;
end;

{==============================================================================]
  <Census>
  @action: Returns actual Length for 2D array.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => 9.
[==============================================================================}
function M2DArrayHelper.Census: Int64; overload;
var
  i: Integer;
  s, e: PInteger;
begin
  Result := 0;
  for i := 0 to High(Self) do
  begin
    s := PInteger(Self[i]);
    if (s <> nil) then
    begin
      e := s;
      Inc(e, Self[i].Size);
      Result := Result + (e - s);
    end;
  end;
end;

{==============================================================================]
  <GetTotalSize>
  @action: Returns the total number of elements across all rows in the 2D array.
  @note: Iterates backward from Self.Length - 1 down to 0 via Decrement and sums each row's Length into an Int64.
[==============================================================================}
function M2DArrayHelper.GetTotalSize: Int64; overload;
var
  s: Integer;
begin
  Result := 0;
  s := Self.Length;
  while (s.Decrement > -1) do
    Result := (Result + Self[s].Length);
end;

{==============================================================================]
  <Inventory>
  @action: Returns actual Length for 2D array.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => 9.
         Stores 2D array items as 1D to items.
[==============================================================================}
function M2DArrayHelper.Inventory(var items: MArray): Int64; overload;
var
  i, j: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    Inc(Result, Self[i].Size);
  SetLength(items, Result);
  if (Result > 0) then
  for i := High(Self) downto 0 do
    for j := High(Self[i]) downto 0 do
      items[Result.Decrement] := Self[i][j];
  Result := items.Size;
end;

{==============================================================================]
  <Inventory>
  @action: Returns actual Length for 2D array.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => 9.
[==============================================================================}
function M2DArrayHelper.Inventory: Int64; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    Inc(Result, Self[i].Size);
end;

{==============================================================================]
  <Population>
  @action: Returns actual Length for 2D array.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => 9.
[==============================================================================}
function M2DArrayHelper.Population: Int64; overload;
var
  i: Integer;
  s, e: PInteger;
begin
  Result := 0;
  for i := 0 to High(Self) do
  begin
    if Self[i].Empty then
      Continue;
    s := PInteger(Self[i]);
    e := (s + Self[i].Size);
    Result := (Result + (e - s));
  end;
end;

{==============================================================================]
  <Sized>
  @action: Returns actual Length for 2D array. Stores Length's of 2D part, of the arr, to lengths variable.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => 9.
[==============================================================================}
function M2DArrayHelper.Sized(var lengths: TIntegerArray): Int64; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to lengths.Alloc(Self.Length) do
  begin
    lengths[i] := Self[i].Length;
    Result := (Result + lengths[i]);
  end;
end;

{==============================================================================]
  <Sized>
  @action: Returns actual Length for 2D array.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => 9.
[==============================================================================}
function M2DArrayHelper.Sized: Int64; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    Result.Increase(Self[i].Size);
end;

{==============================================================================]
  <Total>
  @action: Returns actual Length for 2D array.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => 9.
[==============================================================================}
function M2DArrayHelper.Total: Int64; overload;
var
  a: MArray;
begin
  Result := 0;
  for a in Self do
    Result.Increase(a.Length);
end;

{==============================================================================]
  <Totalen>
  @action: Returns the total count of elements across all inner rows of Self.
  @note: Sums Self[i].Length for every row in Self into an Int64 accumulator;
         returns 0 when Self is empty.
[==============================================================================}
function M2DArrayHelper.Totalen: Int64; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    Result := (Result + Self[i].Length);
end;

{==============================================================================]
  <Totaling>
  @action: Returns the total number of elements across all rows in the 2D array.
  @note: Iterates through each row in Self and accumulates its element count as an Int64.
[==============================================================================}
function M2DArrayHelper.Totaling: Int64; overload;
var
  r: MArray;
begin
  Result := 0;
  for r in Self do
    Inc(Result, r.Length);
end;

{==============================================================================]
  <Totally>
  @action: Returns the total number of elements across all rows in the 2D array.
  @note: Computes each row's length via Self.Lengths and sums the resulting counts into an Int64.
[==============================================================================}
function M2DArrayHelper.Totally: Int64; overload;
begin
  Result := Self.Lengths.Summed;
end;
{$ENDIF}
