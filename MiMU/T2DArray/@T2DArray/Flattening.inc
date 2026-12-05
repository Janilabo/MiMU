{$IFDEF HELPERS}
function Flat: MArray; overload;
function Flatten: MArray; overload;
function Flattened: MArray; overload;
function Linearize: MArray; overload;
function Linearized: MArray; overload;
function Merge: MArray; overload;
function Merged: MArray; overload;
function TArray: MArray; overload;
function To1D: MArray; overload;
function Unwrap: MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Flat>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.Flat: MArray; overload;
var
  i: Integer;
begin
  for i := Result.Empten to High(Self) do
    Result := Concat(Result, Self[i]);
end;

{==============================================================================]
  <Flatten>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.Flatten: MArray; overload;
var
  i, j, l: Integer;
begin
  SetLength(Result, Self.Total);
  l := 0;
  for i := 0 to High(Self) do
    for j := 0 to High(Self[i]) do
      Result[l.Increase] := Self[i][j];
end;

{==============================================================================]
  <Flattened>
  @action: Flattens a 2D array into a single 1D array in row order.
  @note: Safe for managed types such as strings; skips empty inner arrays.
[==============================================================================}
function M2DArrayHelper.Flattened: MArray; overload;
var
  i: Integer;
begin
  Result := [];
  for i := 0 to High(Self) do
    if (Self[i].Length > 0) then
      Insert(Self[i], Result, Result.Length);
end;

{==============================================================================]
  <Linearize>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.Linearize: MArray; overload;
var
  i: Integer;
begin
  for i := Result.Empten to High(Self) do
    Result := (Result + Self[i]);
end;

{==============================================================================]
  <Linearized>
  @action: Flattens a 2D array into a single 1D array in row-major order.
  @note: Pre-allocates using Totalen and preserves managed types such as strings.
[==============================================================================}
function M2DArrayHelper.Linearized: MArray; overload;
var
  i, j, r: Integer;
begin
  SetLength(Result, Self.Totalen);
  r := 0;
  for i := 0 to High(Self) do
    for j := 0 to High(Self[i]) do
      Result[r.Increase] := Self[i][j];
end;

{==============================================================================]
  <Merge>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.Merge: MArray; overload;
var
  i, j, l: Integer;
begin
  l := Result.SetSize(Self.Sized);
  if (l > 0) then
  for i := High(Self) downto 0 do
    for j := High(Self[i]) downto 0 do
      Result[l.Decrement] := Self[i][j];
end;

{==============================================================================]
  <Merged>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.Merged: MArray; overload;
var
  i, j, o, s: Integer;
begin
  o := 0;
  for i := Result.Empten to High(Self) do
  begin
    s := Self[i].Size;
    if (s > 0) then
    begin
      SetLength(Result, (o + s));
      for j := 0 to (s - 1) do
        Result[o + j] := Self[i][j];
      Inc(o, s);
    end;
  end;
end;

{==============================================================================]
  <TArray>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.TArray: MArray; overload;
var
  i, j, l: Integer;
begin
  for i := Result.Empten to High(Self) do
  begin
    l := Result.Length;
    SetLength(Result, (l + Self[i].Size));
    for j := 0 to High(Self[i]) do
      Result[l + j] := Self[i][j];
  end;
end;

{==============================================================================]
  <To1D>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.To1D: MArray; overload;
var
  i, j, r: Integer;
  l: specialize TList<MType>;
begin
  l := specialize TList<MType>.Create;
  try
    for i := 0 to High(Self) do
      for j := 0 to High(Self[i]) do
        l.Add(Self[i][j]);
    SetLength(Result, l.Count);
    for r := 0 to (l.Count - 1) do
      Result[r] := l[r];
  finally
    l.Free;
  end;
end;

{==============================================================================]
  <Unwrap>
  @action: Merges 2D array to 1D.
  @note: For example [[1,2],[],[3,4,5],[],[],[6],[7,8],[],[9]] => [1,2,3,4,5,6,7,8,9].
[==============================================================================}
function M2DArrayHelper.Unwrap: MArray; overload;
var
  i, j: Integer;
begin
  Result := [];
  for i := 0 to High(Self) do
    for j := 0 to High(Self[i]) do
      Result := (Result + [Self[i][j]]);
end;
{$ENDIF}