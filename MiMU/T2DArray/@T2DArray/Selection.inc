{$IFDEF HELPERS}
function ExtractBySizeOver(const target: Integer): M2DArray; overload;
function ExtractBySizeUnder(const target: Integer): M2DArray; overload;
function ExtractBySizeAtLeast(const target: Integer): M2DArray; overload;
function ExtractBySizeAtMost(const target: Integer): M2DArray; overload;

function FilterBySizeOver(const target: Integer): M2DArray; overload;
function FilterBySizeUnder(const target: Integer): M2DArray; overload;
function FilterBySizeAtLeast(const target: Integer): M2DArray; overload;
function FilterBySizeAtMost(const target: Integer): M2DArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <ExtractBySizeOver>
  @action: Returns a deep copy of elements whose Length is strictly greater than target.
  @note: Returns Self.Copy when target < 0; copies each matching row via .Copy and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.ExtractBySizeOver(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit(Self.Clone);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length > target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;

{==============================================================================]
  <ExtractBySizeUnder>
  @action: Returns a deep copy of elements whose Length is strictly less than target.
  @note: Returns [] when target < 0; copies each matching row via .Copy and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.ExtractBySizeUnder(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit([]);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length < target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;

{==============================================================================]
  <ExtractBySizeAtLeast>
  @action: Returns a deep copy of elements whose Length is greater than or equal to target.
  @note: Returns Self.Copy when target < 0; copies each matching row via .Copy and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.ExtractBySizeAtLeast(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit(Self.Clone);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length >= target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;

{==============================================================================]
  <ExtractBySizeAtMost>
  @action: Returns a deep copy of elements whose Length is less than or equal to target.
  @note: Returns [] when target < 0; copies each matching row via .Copy and trims Result to the match count.
[==============================================================================}
function M2DArrayHelper.ExtractBySizeAtMost(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit([]);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (Self[i].Length <= target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterBySizeOver>
  @action: Returns a deep copy of elements whose Length is NOT greater than target (i.e. <= target).
  @note: Non-mutating despite the Filter* name; returns [] when target < 0 and trims Result to the kept count.
[==============================================================================}
function M2DArrayHelper.FilterBySizeOver(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit([]);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (Self[i].Length > target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterBySizeUnder>
  @action: Returns a deep copy of elements whose Length is NOT less than target (i.e. >= target).
  @note: Non-mutating despite the Filter* name; returns Self.Copy when target < 0 and trims Result to the kept count.
[==============================================================================}
function M2DArrayHelper.FilterBySizeUnder(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit(Self.Clone);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (Self[i].Length < target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterBySizeAtLeast>
  @action: Returns a deep copy of elements whose Length is NOT greater than or equal to target (i.e. < target).
  @note: Non-mutating despite the Filter* name; returns [] when target < 0 and trims Result to the kept count.
[==============================================================================}
function M2DArrayHelper.FilterBySizeAtLeast(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit([]);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (Self[i].Length >= target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;

{==============================================================================]
  <FilterBySizeAtMost>
  @action: Returns a deep copy of elements whose Length is NOT less than or equal to target (i.e. > target).
  @note: Non-mutating despite the Filter* name; returns Self.Copy when target < 0 and trims Result to the kept count.
[==============================================================================}
function M2DArrayHelper.FilterBySizeAtMost(const target: Integer): M2DArray; overload;
var
  i, r: Integer;
begin
  if (target < 0) then
    Exit(Self.Clone);
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not (Self[i].Length <= target) then
      Result[r.Increase] := Self[i].Copy;
  SetLength(Result, r);
end;
{$ENDIF}
