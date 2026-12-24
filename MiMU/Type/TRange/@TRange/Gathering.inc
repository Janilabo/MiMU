{$IFDEF HELPERS}
function Excerpt(const source: TArr): TArr; overload;
function Extrait(const source: TArr): TArr; overload;
function Tranche(const source: TArr): TArr; overload;
function Transcript(const source: TArr): TArr; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Excerpt>
  @action: Extracts a slice of elements from source matching the range's bounds (forward or reversed).
  @note: Preallocates Result to Self.Size and does not validate bounds against source;
         out-of-range start/stop indices will fail or read invalid memory.
[==============================================================================}
function TRangeHelper.Excerpt(const source: TArr): TArr; overload;
var
  s: Integer;
begin
  SetLength(Result, Self.Size);
  case (Self.start > Self.stop) of
    False:
    for s := Self.start to Self.stop do
      Result[s - Self.start] := source[s];
    True:
    for s := Self.start downto Self.stop do
      Result[Self.start - s] := source[s];
  end;
end;

{==============================================================================]
  <Extrait>
  @action: Extracts a slice of elements from source matching the range's bounds (forward or reversed) using a two-pointer inward fill.
  @note: Assumes Self.Size is at least 1 and within source bounds; 
[==============================================================================}
function TRangeHelper.Extrait(const source: TArr): TArr; overload;
var
  l, r, s: Integer;
begin
  s := IfThen((Self.start > Self.stop), -1, 1);
  SetLength(Result, Self.Size);
  l := -1;
  r := Result.Length;
  while (l.Increment <= r.Decrement) do
  begin
    Result[l] := source[Self.start + (l * s)];
    Result[r] := source[Self.start + (r * s)];
  end;
end;

{==============================================================================]
  <Tranche>
  @action: Returns a copy of the contiguous portion of source between Self.start and Self.stop, in range order (reversed for descending ranges).
  @note: Does not validate bounds.
[==============================================================================}
function TRangeHelper.Tranche(const source: TArr): TArr; overload;
var
  i, r: Integer;
  s: TArr;
begin
  if Self.Asceal then
    Exit(System.Copy(source, Self.start, Self.Size));
  s := System.Copy(source, Self.stop, Self.Size);
  r := s.Length;
  SetLength(Result, r);
  for i := 0 to (r - 1) do
    Result[r - (i + 1)] := s[i];
end;

{==============================================================================]
  <Transcript>
  @action: Returns a copy of the elements of source from Self.start through Self.stop,
           in range order, stepping by a signed stride resolved once before the loop.
  @note: Allocates Self.Size elements and does not validate bounds against source;
         both Self.start and Self.stop must be valid indices of source.
[==============================================================================}
function TRangeHelper.Transcript(const source: TArr): TArr; overload;
var
  i, s: Integer;
begin
  s := IfThen((Self.start > Self.stop), -1, 1);
  SetLength(Result, Self.Size);
  for i := 0 to High(Result) do
    Result[i] := source[Self.start + (i * s)];
end;
{$ENDIF}
