{$IFDEF HELPERS}
function Clone: M2DArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Clone>
  @action: Returns a deep copy of the 2D array with independent rows.
  @note: Copies outer and inner lengths before element-wise assignment so
         mutations do not alias the original array.
[==============================================================================}
function M2DArrayHelper.Clone: M2DArray; overload;
var
  i, j: Integer;
begin
  for i := 0 to Result.Alloc(Self.Length) do
    for j := 0 to Result[i].Alloc(Self[i].Length) do
	  Result[i][j] := Self[i][j];
end;
{$ENDIF}
