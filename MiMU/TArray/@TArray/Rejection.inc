{$IFDEF HELPERS}
function Elide(const eMask: TBooleanArray): Integer; overload;
function Elide(const eIndices: TIntegerArray): Integer; overload;
function Elide(const eIndices: TRange): Integer; overload;
function Elide(const eID: Integer): Integer; overload;

function Elided(const eMask: TBooleanArray): MArray; overload;
function Elided(const eIndices: TIntegerArray): MArray; overload;
function Elided(const eIndices: TRange): MArray; overload;
function Elided(const eID: Integer): MArray; overload;

function Exile(const eMask: TBooleanArray): MArray; overload;
function Exile(const eIndices: TIntegerArray): MArray; overload;
function Exile(const eIndices: TRange): MArray; overload;
function Exile(const eID: Integer): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Elide>
  @action: Removes the elements marked True in eMask from Self in place,
           preserving order, and returns the new length.
  @note: Indices past the end of a shorter mask are kept; extra mask entries
         are ignored. An empty mask leaves Self unchanged. O(n).
[==============================================================================}
function MArrayHelper.Elide(const eMask: TBooleanArray): Integer; overload;
var
  i, h, m: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit(0);
  m := High(eMask);
  if (m = -1) then
    Exit(h + 1);
  Result := 0;
  for i := 0 to h do
    if ((i > m) or not eMask[i]) then
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <Elide>
  @action: Removes the elements at the given indices from Self in place,
           preserving the order of the rest, and returns the new length.
  @note: Indices may be unsorted; duplicates and out-of-range values are
         ignored. indices is not modified. With no valid indices, Self is
         left unchanged.
		 Average time is O(n + k log k) for k indices.
[==============================================================================}
function MArrayHelper.Elide(const eIndices: TIntegerArray): Integer; overload;
var
  r: TIntegerArray;
  i, c, m, s: Integer;
begin
  s := Self.Length;
  if (s = 0) then
    Exit(0);
  r := eIndices.Refined(0, (s - 1));
  m := r.Length;
  if (m = 0) then
    Exit(s);
  Result := r[0];
  c := 0;
  for i := r[0] to (s - 1) do
    if ((c < m) and (i = r[c])) then
      Inc(c)
    else
      Self[Result.Increase] := Self[i];
  SetLength(Self, Result);
end;

{==============================================================================]
  <Elide>
  @action: Removes the elements in the inclusive index range from Self in
           place, preserving order, and returns the new length.
  @note: Range direction is ignored and out-of-range parts are clipped. A range
         entirely outside the array leaves Self unchanged. O(n).
[==============================================================================}
function MArrayHelper.Elide(const eIndices: TRange): Integer; overload;
var
  a, b, i, m, s: Integer;
begin
  s := Self.Length;
  if (s = 0) then
    Exit(0);
  a := Max(eIndices.Minimum, 0);
  b := Min(eIndices.Maximum, (s - 1));
  if (a > b) then
    Exit(s);
  m := ((b - a) + 1);
  for i := (b + 1) to (s - 1) do
    Self[i - m] := Self[i];
  Result := (s - m);
  SetLength(Self, Result);
end;

{==============================================================================]
  <Elide>
  @action: Removes the element at the given index from Self in place,
           preserving order, and returns the new length.
  @note: An out-of-range index leaves Self unchanged. O(n - eID).
[==============================================================================}
function MArrayHelper.Elide(const eID: Integer): Integer; overload;
var
  i: Integer;
begin
  Result := Self.Length;
  if ((eID < 0) or (eID >= Result)) then
    Exit;
  for i := eID to (Result.Decrement - 1) do
    Self[i] := Self[i + 1];
  SetLength(Self, Result);
end;

{==============================================================================]
  <Elided>
  @action: Returns a copy of the array with elements marked True in eMask omitted.
  @note: Non-mutating. Shorter masks treat missing indices as False (kept);
         longer masks are truncated to Self's length.
         Empty masks return a copy of Self ([] if Self is empty).
[==============================================================================}
function MArrayHelper.Elided(const eMask: TBooleanArray): MArray; overload;
var
  i, h, r, m: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  m := High(eMask);
  if (m = -1) then
    Exit(Self.Copy);
  r := 0;
  for i := 0 to h do
    if ((i > m) or not eMask[i]) then
      Inc(r);
  if (r = 0) then
    Exit([]);
  if (r = (h + 1)) then
    Exit(Self.Copy);
  SetLength(Result, r);
  r := 0;
  for i := 0 to h do
    if ((i > m) or not eMask[i]) then
      Result[r.Increase] := Self[i];
end; 

{==============================================================================]
  <Elided>
  @action: Returns a copy of Self with the elements at the given indices left
           out, preserving the original order of the rest.
  @note: Self and indices are not modified. Indices may be unsorted; duplicates
         and out-of-range values are ignored. No valid indices gives a full
         copy; an empty Self, or every index listed, gives an empty array.
         Average time is O(n + k log k) for k indices.
[==============================================================================}
function MArrayHelper.Elided(const eIndices: TIntegerArray): MArray; overload;
var
  r: TIntegerArray;
  m, i, c, l, s: Integer;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  r := eIndices.Refined(0, (s - 1));
  m := r.Length;
  if (m = 0) then
    Exit(Self.Copy);
  if (m = s) then
    Exit([]);
  c := 0;
  l := 0;
  for i := 0 to Result.Alloc(s) do
    if ((c < m) and (i = r[c])) then
      Inc(c)
    else
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Elided>
  @action: Returns a copy of Self without the elements in the inclusive index
           range, preserving order.
  @note: Self is not modified. Range direction is ignored and out-of-range
         parts are clipped. A range entirely outside the array gives a full
         copy. O(n).
[==============================================================================}
function MArrayHelper.Elided(const eIndices: TRange): MArray; overload;
var
  a, b, i, m, s: Integer;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  a := Max(eIndices.Minimum, 0);
  b := Min(eIndices.Maximum, (s - 1));
  if (a > b) then
    Exit(Self.Copy);
  m := ((b - a) + 1);
  SetLength(Result, (s - m));
  for i := 0 to (a - 1) do
    Result[i] := Self[i];
  for i := (b + 1) to (s - 1) do
    Result[i - m] := Self[i];
end;

{==============================================================================]
  <Elided>
  @action: Returns a copy of Self without the element at the given index,
           preserving order.
  @note: Self is not modified. An out-of-range index gives a full copy. O(n).
[==============================================================================}
function MArrayHelper.Elided(const eID: Integer): MArray; overload;
var
  i, s: Integer;
begin
  s := Self.Length;
  if ((eID < 0) or (eID >= s)) then
    Exit(Self.Copy);
  SetLength(Result, (s - 1));
  for i := 0 to (eID - 1) do
    Result[i] := Self[i];
  for i := (eID + 1) to (s - 1) do
    Result[i - 1] := Self[i];
end;

{==============================================================================]
  <Exile>
  @action: Returns a copy of the array with elements marked True in eMask removed.
  @note: Non-mutating. Shorter masks treat missing indices as False (kept);
         longer masks are truncated to Self's length. Empty masks return a copy of Self ([] if Self is empty).
[==============================================================================}
function MArrayHelper.Exile(const eMask: TBooleanArray): MArray; overload;
var
  i, h, m, l: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  m := Min(High(eMask), h);
  if (m = -1) then
    Exit(Self.Copy);
  l := 0;
  for i := 0 to m do
    if not eMask[i] then
      Inc(l);
  if (m < h) then
    Inc(l, (h - m));
  if (l = 0) then
    Exit([]);
  if (l = (h + 1)) then
    Exit(Self.Copy);
  SetLength(Result, l);
  l := 0;
  for i := 0 to m do
    if not eMask[i] then
      Result[l.Increase] := Self[i];
  for i := (m + 1) to h do
    Result[l.Increase] := Self[i];
end;


{==============================================================================]
  <Exile>
  @action: Returns a copy of the array with the elements at the specified indices removed.
  @note: Non-mutating. Indices are refined (clamped to [0..High], deduplicated, and sorted) via Refined;
         out-of-range or empty results return a copy or [] as appropriate.
[==============================================================================}
function MArrayHelper.Exile(const eIndices: TIntegerArray): MArray; overload;
var
  r: TIntegerArray;
  a, b, c, i, h, l, m: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  r := eIndices.Refined(0, h);
  m := r.Length;
  if (m = 0) then
    Exit(Self.Copy);
  if (m = (h + 1)) then
    Exit([]);
  a := r[0];
  b := r[m - 1];
  if ((b - a) = (m - 1)) then
  begin
    if (a = 0) then
      Exit(Self.Copy((b + 1), (h - b)));
    if (b = h) then
      Exit(Self.Copy(0, a));
  end;
  SetLength(Result, ((h + 1) - m));
  for i := 0 to (a - 1) do
    Result[i] := Self[i];
  c := 0;
  l := a;
  for i := a to h do
    if ((c < m) and (i = r[c])) then
      Inc(c)
    else
      Result[l.Increase] := Self[i];
end;

{==============================================================================]
  <Exile>
  @action: Returns a copy of the array with the inclusive range of indices removed.
  @note: Non-mutating. Bounds are clamped to [0..High]; if Minimum > Maximum after clamping,
         returns a copy of the original array.
[==============================================================================}
function MArrayHelper.Exile(const eIndices: TRange): MArray; overload;
var
  a, b, i, h, m: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  a := Max(eIndices.Minimum, 0);
  b := Min(eIndices.Maximum, h);
  if (a > b) then
    Exit(Self.Copy);
  if ((a = 0) and (b = h)) then
    Exit([]);
  if (a = 0) then
    Exit(Self.Copy((b + 1), (h - b)));
  if (b = h) then
    Exit(Self.Copy(0, a));
  m := ((b - a) + 1);
  SetLength(Result, ((h + 1) - m));
  for i := 0 to (a - 1) do
    Result[i] := Self[i];
  for i := (b + 1) to h do
    Result[i - m] := Self[i];
end;

{==============================================================================]
  <Exile>
  @action: Returns a copy of the array with the element at eID removed.
  @note: Non-mutating. If eID is outside [0..High] (or the array is empty),
         returns a copy or [] without raising an error.
[==============================================================================}
function MArrayHelper.Exile(const eID: Integer): MArray; overload;
var
  i, h: Integer;
begin
  h := High(Self);
  if (h = -1) then
    Exit([]);
  if ((eID < 0) or (eID > h)) then
    Exit(Self.Copy);
  if (eID = 0) then
    Exit(Self.Copy(1, h));
  if (eID = h) then
    Exit(Self.Copy(0, h));
  SetLength(Result, h);
  for i := 0 to (eID - 1) do
    Result[i] := Self[i];
  for i := (eID + 1) to h do
    Result[i - 1] := Self[i];
end;
{$ENDIF}
