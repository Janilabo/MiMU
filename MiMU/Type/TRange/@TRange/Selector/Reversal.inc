{$IFDEF HELPERS}
function Tack(var source: TArr): Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Reversal>
  @action: Reverses the elements of source in place across the index span
           defined by Self, returning the span size.
  @note: Uses two-pointer inward swaps via pre-expanded bounds.
[==============================================================================}
function TRangeHelper.Tack(var source: TArr): Integer; overload;
var
  l: Integer;
  r: TRange;
begin
  Result := Self.Size;
  if (Result < 2) then
    Exit;
  l := source.Alloc(source.Length + 1);
  r.start := (Self.Minimum - 1);
  r.stop := (Self.Maximum + 1);
  while (r.start.Increment < r.stop.Decrement) do
  begin
    source[l] := source[r.start];
    source[r.start] := source[r.stop];
    source[r.stop] := source[l];
  end;
  SetLength(source, l);
end;
{$ENDIF}
