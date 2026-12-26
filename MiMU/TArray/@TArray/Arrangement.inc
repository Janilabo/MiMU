{$IFDEF HELPERS}
function Collocate: Integer; overload;
function Congregate: Integer; overload;

function Collocated: MArray; overload;
function Congregated: MArray; overload;
function Flocked: MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Collocate>
  @action: Groups identical elements of Self together in place (first-seen
           order) and returns the number of distinct elements.
  @note: Copies `Self` into temporary `s` and uses a boolean visited mask `m`
         to pack grouped values back into `Self`. O(n^2) in the worst case;
         trades an extra `MArray` copy for simpler in-place compaction than
         `Congregate`.
[==============================================================================}
function MArrayHelper.Collocate: Integer; overload;
var
  s: MArray;
  m: TBooleanArray;
  h, i, j, r: Integer;
begin
  if (Self.Length < 2) then
    Exit(Self.Length);
  s := Self.Copy;
  h := m.Alloc(s.Length);
  Result := 0;
  r := 0;
  for i := 0 to h do
    if not m[i] then
    begin
      Inc(Result);
      for j := i to h do
        if (s[j] = s[i]) then
        begin
          Self[r] := s[j];
          m[j] := True;
          Inc(r);
        end;
    end;
end;

{==============================================================================]
  <Congregate>
  @action: Groups identical elements of Self together in place (first-seen
           bucket order) and returns the number of distinct elements.
  @note: Uses a linear scan over distinct buckets `b` with parallel counts `c`,
         then writes elements back from the tail using `s.Decrement`.
         O(n^2) in the number of unique values; allocates `b` and `c` up to
         `Self.Length`.
[==============================================================================}
function MArrayHelper.Congregate: Integer; overload;
var
  b: MArray;
  c: TIntegerArray;
  i, j, s, p: Integer;
begin
  s := Self.Length;
  if (s < 2) then
    Exit(s);
  SetLength(b, s);
  b[0] := Self[0];
  SetLength(c, s);
  c[0] := 1;
  Result := 1;
  for i := 1 to (s - 1) do
  begin
    p := -1;
    for j := 0 to (Result - 1) do
      if (Self[i] = b[j]) then
      begin
        p := j;
        Inc(c[j]);
        Break;
      end;
    if (p = -1) then
    begin
      b[Result] := Self[i];
      c[Result] := 1;
      Inc(Result);
    end;
  end;
  for i := (Result - 1) downto 0 do
    for j := 0 to (c[i] - 1) do
      Self[s.Decrement] := b[i];
end;

{==============================================================================]
  <Collocated>
  @action: Returns a new array with identical elements of Self gathered
           together in first-seen order.
  @note: Uses a boolean visited mask `m` (allocated via `m.Alloc(s)`) and a
         two-pointer scan to pack matching elements into `Result`. O(n^2) in
         the worst case; avoids allocating bucket/count arrays compared to
         `Congregated`.
[==============================================================================}
function MArrayHelper.Collocated: MArray; overload;
var
  m: TBooleanArray;
  i, j, c, s: Integer;
begin
  s := Self.Length;
  if (s < 2) then
    Exit(Self.Copy);
  SetLength(Result, s);
  c := 0;
  for i := 0 to m.Alloc(s) do
    if not m[i] then
      for j := i to (s - 1) do
        if (Self[j] = Self[i]) then
        begin
          Result[c] := Self[j];
          m[j] := True;
          Inc(c);
        end;
end;

{==============================================================================]
  <Congregated>
  @action: Returns a new array with identical elements of Self grouped
           together (first-seen bucket order).
  @note: Same bucket-and-count pass as `Congregate`, writing into a fresh
         `Result` array via `s.Decrement` instead of mutating `Self`.
[==============================================================================}
function MArrayHelper.Congregated: MArray; overload;
var
  b: MArray;
  c: TIntegerArray;
  i, j, s, r, p: Integer;
begin
  s := Self.Length;
  if (s < 2) then
    Exit(Self.Copy);
  SetLength(b, s);
  b[0] := Self[0];
  SetLength(c, s);
  c[0] := 1;
  r := 1;
  for i := 1 to (s - 1) do
  begin
    p := -1;
    for j := 0 to (r - 1) do
      if (Self[i] = b[j]) then
      begin
        p := j;
        Inc(c[j]);
        Break;
      end;
    if (p = -1) then
    begin
      b[r] := Self[i];
      c[r] := 1;
      Inc(r);
    end;
  end;
  SetLength(Result, s);
  for i := (r - 1) downto 0 do
    for j := 0 to (c[i] - 1) do
      Result[s.Decrement] := b[i];
end;

{==============================================================================]
  <Flocked>
  @action: Returns a new array with identical elements of Self gathered into
           contiguous runs in first-seen order.
  @note: Copies `Self` into `Result` and shifts matching elements forward into
         the active group via `w.Increase`. O(n^2) worst-case shifts, but
         avoids extra boolean-mask or bucket/count allocations.
[==============================================================================}
function MArrayHelper.Flocked: MArray; overload;
var
  i, j, k, w, h: Integer;
  r: MType;
begin
  Result := Self.Copy;
  i := 0;
  h := High(Result);
  while (i <= h) do
  begin
    w := (i + 1);
    for j := w to h do
      if (Result[j] = Result[i]) then
      begin
        r := Result[j];
        for k := j downto (w + 1) do
          Result[k] := Result[k - 1];
        Result[w.Increase] := r;
      end;
    i := w;
  end;
end;
{$ENDIF}
