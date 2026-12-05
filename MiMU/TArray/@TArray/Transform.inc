{$IFDEF HELPERS}
function As2D: M2DArray; overload;
function As2D(const rows, columns: Integer): M2DArray; overload;
function As2D(const width: Integer): M2DArray; overload;
function To2D: M2DArray; overload;
function To2D(const rows, columns: Integer): M2DArray; overload;
function To2D(const height: Integer): M2DArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <As2D>
  @action: Converts a 1D array into a 2D array with one element per row.
  @note: Allocates Result to match Self length; safe for managed types.
[==============================================================================}
function MArrayHelper.As2D: M2DArray; overload;
var
  i: Integer;
begin
  for i := 0 to Result.Alloc(Self.Length) do
    Result[i] := [Self[i]];
end;

{==============================================================================]
  <As2D>
  @action: Converts 1D array to 2D by rows and columns.
  @note: TIA := [1,2,3,4,5,6];
         TIA.To2D(2, 3) = [[1, 2, 3], [4, 5, 6]]
         TIA.To2D(3, 2) = [[1, 2], [3, 4], [5, 6]]
[==============================================================================}
function MArrayHelper.As2D(const rows, columns: Integer): M2DArray; overload;
var
  l, i: Integer;
begin
  l := Self.Length;
  SetLength(Result, rows, columns);
  for i := 0 to ((rows * columns) - 1) do
    if (i < l) then
      Result[i div columns][i mod columns] := Self[i];
end;

{==============================================================================]
  <As2D>
  @action: Converts 1D array to 2D by width.
  @note: None.
[==============================================================================}
function MArrayHelper.As2D(const width: Integer): M2DArray; overload;
var
  l, h, i, r, c: Integer;
begin
  l := Self.Length;
  h := Ceil(l / width);
  SetLength(Result, h, width);
  i := 0;
  for r := 0 to (h - 1) do
    for c := 0 to (width - 1) do
      if (i < l) then
        Result[r][c] := Self[i.Increase];
end;

{==============================================================================]
  <To2D>
  @action: Converts a 1D array into a 2D array with one element per row.
  @note: Overloaded. Pre-allocates a N-by-1 dynamic array and populates index 0 of each row.
[==============================================================================}
function MArrayHelper.To2D: M2DArray; overload;
var
  i: Integer;
begin
  SetLength(Result, Self.Length, 1);
  for i := 0 to High(Result) do
    Result[i, 0] := Self[i];
end;

{==============================================================================]
  <To2D>
  @action: Converts 1D array to 2D by rows and columns.
  @note: Make sure Length(array) equals rows*columns (otherwise returns [])! Working examples below.
         TIA := [1,2,3,4,5,6];
         TIA.To2D(2, 3) = [[1, 2, 3], [4, 5, 6]]
         TIA.To2D(3, 2) = [[1, 2], [3, 4], [5, 6]]
[==============================================================================}
function MArrayHelper.To2D(const rows, columns: Integer): M2DArray; overload;
var
  i, r, c, l: Integer;
begin
  l := Self.Length;
  SetLength(Result, rows, columns);
  i := 0;
  for r := 0 to (rows - 1) do
    for c := 0 to (columns - 1) do
      if (i < l) then
        Result[r][c] := Self[i.Increase];
end;

{==============================================================================]
  <To2D>
  @action: Converts 1D array to 2D by height.
  @note:
[==============================================================================}
function MArrayHelper.To2D(const height: Integer): M2DArray; overload;
var
  l, w, i, r, c: Integer;
begin
  l := Self.Length;
  w := Ceil(l / height);
  SetLength(Result, height, w);
  i := 0;
  for r := 0 to (height - 1) do
    for c := 0 to (w - 1) do
      if (i < l) then
        Result[r][c] := Self[i.Increase];
end;
{$ENDIF}