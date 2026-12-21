{$IFDEF HELPERS}
function SizedOver(const target: Integer): TIntegerArray; overload;
function SizedUnder(const target: Integer): TIntegerArray; overload;
function SizedAtLeast(const target: Integer): TIntegerArray; overload;
function SizedAtMost(const target: Integer): TIntegerArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <SizedOver>
  @action: Returns the indices of elements whose Length is strictly greater than target.
  @note: Returns Self.IDs when target < 0; otherwise collects matching indices and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.SizedOver(const target: Integer): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit(Self.IDs);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length > target) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <SizedUnder>
  @action: Returns the indices of elements whose Length is strictly less than target.
  @note: Returns [] when target < 0; otherwise collects matching indices and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.SizedUnder(const target: Integer): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit([]);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length < target) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <SizedAtLeast>
  @action: Returns the indices of elements whose Length is greater than or equal to target.
  @note: Returns Self.IDs when target < 0; otherwise collects matching indices and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.SizedAtLeast(const target: Integer): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit(Self.IDs);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length >= target) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <SizedAtMost>
  @action: Returns the indices of elements whose Length is less than or equal to target.
  @note: Returns [] when target < 0; otherwise collects matching indices and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.SizedAtMost(const target: Integer): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit([]);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length <= target) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;
{$ENDIF}