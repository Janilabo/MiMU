{$IFDEF HELPERS}
function Trifurcate(const target: MType; var iLower, iEqual, iHigher: MArray): Integer; overload;
function Trifurcate(const targetMin, targetMax: MType; var iLower, iWithin, iHigher: MArray): Integer; overload;

function Medial(const target: MType; var iLower, iHigher: MArray): MArray; overload;
function Medial(const targetMin, targetMax: MType; var iLower, iHigher: MArray): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Trifurcate>
  @action: Splits Self into three arrays by comparing each element against
           target: iLower (< target), iEqual (= target) and iHigher (> target).
           Returns Self.Length (the total number of elements distributed).
  @note: Non-mutating. Self is left untouched; iLower/iEqual/iHigher are
         resized to their exact counts, and any previous contents are
         discarded. Relative order is preserved within each output (stable).
         Every element lands in exactly one output, so
         Length(iLower) + Length(iEqual) + Length(iHigher) = Result.
         Ordered-only tier (uses =, <). Each output is first allocated at
         Self.Length, so peak memory is 3x Self before the trim.
[==============================================================================}
function MArrayHelper.Trifurcate(const target: MType; var iLower, iEqual, iHigher: MArray): Integer; overload;
var
  I, l, e, h: Integer;
begin
  Result := Self.Length;
  SetLength(iLower, Result);
  SetLength(iEqual, Result);
  SetLength(iHigher, Result);
  l := 0;
  e := 0;
  h := 0;
  for i := 0 to (Result - 1) do
    if (Self[i] = target) then
      iEqual[e.Increase] := Self[i]
    else if (Self[i] < target) then
      iLower[l.Increase] := Self[i]
    else
      iHigher[h.Increase] := Self[i];
  SetLength(iLower, l);
  SetLength(iEqual, e);
  SetLength(iHigher, h);
end;

{==============================================================================]
  <Trifurcate>
  @action: Splits Self into three arrays by comparing each element against the
           band [targetMin, targetMax]: iLower (< targetMin), iWithin
           (targetMin <= x <= targetMax) and iHigher (> targetMax).
           Returns Self.Length (the total number of elements distributed).
  @note: Non-mutating; the band is inclusive at both ends. Relative order is
         preserved within each output (stable), and any previous contents of
         the outputs are discarded. If targetMin > targetMax the band is
         empty: iWithin comes back empty, and everything is still sorted into
         iLower or iHigher (elements between the two bounds go to iLower).
         Ordered-only tier (uses <, >). Peak memory is 3x Self before the
         trim.
[==============================================================================}
function MArrayHelper.Trifurcate(const targetMin, targetMax: MType; var iLower, iWithin, iHigher: MArray): Integer; overload;
var
  I, l, w, h: Integer;
begin
  Result := Self.Length;
  SetLength(iLower, Result);
  SetLength(iWithin, Result);
  SetLength(iHigher, Result);
  l := 0;
  w := 0;
  h := 0;
  for i := 0 to (Result - 1) do
    if (Self[i] < targetMin) then
	  iLower[l.Increase] := Self[i]
	else if (Self[i] > targetMax) then
	  iHigher[h.Increase] := Self[i]
	else
      iWithin[w.Increase] := Self[i];
  SetLength(iLower, l);
  SetLength(iWithin, w);
  SetLength(iHigher, h);
end;

{==============================================================================]
  <Medial>
  @action: Returns the elements of Self equal to target. Elements below target
           are placed in iLower and elements above target in iHigher.
  @note: Non-mutating. Result, iLower and iHigher are sized to their exact
         counts, and any previous contents of iLower/iHigher are discarded.
         Relative order is preserved within each output (stable). Every
         element lands in exactly one of the three outputs. Ordered-only tier
         (uses =, <). Peak memory is 3x Self before the trim.
[==============================================================================}
function MArrayHelper.Medial(const target: MType; var iLower, iHigher: MArray): MArray; overload;
var
  I, l, r, h: Integer;
begin
  r := 0;
  l := 0;
  h := 0;
  for i := 0 to Result.Alloc(iLower.SetSize(iHigher.SetSize(Self.Length))) do
    if (Self[i] = target) then
      Result[r.Increase] := Self[i]
    else if (Self[i] < target) then
      iLower[l.Increase] := Self[i]
    else
      iHigher[h.Increase] := Self[i];
  Result.Fize(r);
  iLower.Fize(l);
  iHigher.Fize(h);
end;

{==============================================================================]
  <Medial>
  @action: Returns the elements of Self within [targetMin, targetMax]
           (inclusive at both ends). Elements below targetMin are placed in
           iLower and elements above targetMax in iHigher.
  @note: Non-mutating. Result, iLower and iHigher are sized to their exact
         counts, and any previous contents of iLower/iHigher are discarded.
         Relative order is preserved within each output (stable). If
         targetMin > targetMax the band is empty: Result comes back empty and
         elements between the two bounds go to iLower. Ordered-only tier
         (uses <, >). Peak memory is 3x Self before the trim.
[==============================================================================}
function MArrayHelper.Medial(const targetMin, targetMax: MType; var iLower, iHigher: MArray): MArray; overload;
var
  I, l, r, h: Integer;
begin
  r := 0;
  l := 0;
  h := 0;
  for i := 0 to Result.Alloc(iLower.SetSize(iHigher.SetSize(Self.Length))) do
    if (Self[i] < targetMin) then
	  iLower[l.Increase] := Self[i]
	else if (Self[i] > targetMax) then
	  iHigher[h.Increase] := Self[i]
	else
      Result[r.Increase] := Self[i];
  Result.Fize(r);
  iLower.Fize(l);
  iHigher.Fize(h);
end;
{$ENDIF}