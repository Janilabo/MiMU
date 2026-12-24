{$IFDEF HELPERS}
function Excerpt(const source: MArray): MArray; overload;
function Extrait(const source: MArray): MArray; overload;
function Transcript(const source: MArray): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Excerpt>
  @action: Extracts a slice of elements from source matching the range's bounds (forward or reversed).
  @note: Preallocates Result to Self.Size and does not validate bounds against source;
         out-of-range start/stop indices will fail or read invalid memory.
[==============================================================================}
function TRangeHelper.Excerpt(const source: MArray): MArray; overload;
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
function TRangeHelper.Extrait(const source: MArray): MArray; overload;
var
  l, r, s: Integer;
begin
  s := IfThen((Self.start > Self.stop), -1, 1);
  l := -1;
  r := Result.SetSize(Self.Size);
  while (l.Increment <= r.Decrement) do
  begin
    Result[l] := source[Self.start + (l * s)];
    Result[r] := source[Self.start + (r * s)];
  end;
end;

{==============================================================================]
  <Transcript>
  @action: Returns a copy of the elements of source from Self.start through Self.stop,
           in range order, stepping by a signed stride resolved once before the loop.
  @note: Allocates Self.Size elements and does not validate bounds against source;
         both Self.start and Self.stop must be valid indices of source.
[==============================================================================}
function TRangeHelper.Transcript(const source: MArray): MArray; overload;
var
  i, s: Integer;
begin
  s := IfThen((Self.start > Self.stop), -1, 1);
  for i := 0 to Result.Alloc(Self.Size) do
    Result[i] := source[Self.start + (i * s)];
end;
{$ENDIF}
