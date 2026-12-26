{$IFDEF HELPERS}
function Convened: MArray; overload;

function Funnelled(const origins: TIntegerArray): MArray; overload;
function MergeRuns(const origins: TIntegerArray): MArray; overload;

function GetRuns(const oAscending: Boolean = True): TIntegerArray; overload;
function Tacks(const oAscending: Boolean = True): TIntegerArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Convened>
  @action: Returns a new array with identical elements of Self grouped
           together in first-seen bucket order.
  @note: Uses binary search over a sorted key array `k` (with parallel
         bucket-index map `p`) to count unique elements into `s`/`c`, then
         emits the grouped runs into `Result`. O(n log n) lookups, but
         O(n^2) shifts on `k`/`p` inserts and allocates four auxiliary arrays
         up to `Self.Length`.
[==============================================================================}
function MArrayHelper.Convened: MArray; overload;
var
  k, s: MArray;
  p, c: TIntegerArray;
  a, i, j, l, h, m, r: Integer;
begin
  a := Self.Length;
  SetLength(k, a);
  SetLength(p, a);
  SetLength(s, a);
  SetLength(c, a);
  r := 0;
  for i := 0 to (a - 1) do
  begin
    l := 0;
    h := r;
    while (l < h) do
    begin
      m := ((l + h) div 2);
      if (k[m] < Self[i]) then
        l := (m + 1)
      else
        h := m;
    end;
    if ((l = r) or (k[l] <> Self[i])) then
    begin
      for j := r downto (l + 1) do
      begin
        k[j] := k[j - 1];
        p[j] := p[j - 1];
      end;
      k[l] := Self[i];
      s[r] := Self[i];
      p[l] := r.Increase;
    end;
    Inc(c[p[l]]);
  end;
  SetLength(Result, a);
  l := 0;
  for i := 0 to (r - 1) do
    for j := 1 to c[i] do
      Result[l.Increase] := s[i];
end;

{==============================================================================]
  <Funnelled>
  @action: Returns Self with its pre-sorted runs merged into one ascending array.
  @note: origins holds the first index of each run, ascending, with origins[0] = 0.
         Every run must already be sorted ascending. Merges are stable (ties
         come from the earlier run). Self is left unchanged.
[==============================================================================}
function MArrayHelper.Funnelled(const origins: TIntegerArray): MArray; overload;
var
  i, n, z, w, k, l, c, h, m, a, b, o: Integer;
  s: TIntegerArray;
  p, q, r: MArray;
  f: Boolean;
begin
  Result := Self.Copy;
  z := origins.Length;
  if (z < 2) then
    Exit;
  n := Self.Length;
  SetLength(s, (z + 1));
  for i := 0 to (z - 1) do
    s[i] := origins[i];
  s[z] := n;
  SetLength(p, n);
  if (z > 2) then
    SetLength(q, n);
  f := False;
  w := 1;
  while (w < z) do
  begin
    if f then
      r := q
    else
      r := p;
    k := 0;
    while (k < z) do
    begin
      l := s[k];
      m := (k + w);
      if (m > z) then
        m := z;
      c := s[m];
      m := (k + 2 * w);
      if (m > z) then
        m := z;
      h := s[m];
      a := l;
      b := c;
      o := l;
      while ((a < c) and (b < h)) do
        if (Result[b] < Result[a]) then
          r[o.Increase] := Result[b.Increase]
        else
          r[o.Increase] := Result[a.Increase];
      while (a < c) do
        r[o.Increase] := Result[a.Increase];
      while (b < h) do
        r[o.Increase] := Result[b.Increase];
      Inc(k, (2 * w));
    end;
    Result := r;
    f := not f;
    w := (w * 2);
  end;
end;

{==============================================================================]
  <MergeRuns>
  @action: Returns Self with its pre-sorted runs merged into one ascending array.
  @note: origins holds the first index of each run, ascending, with origins[0] = 0.
         Every run must already be sorted ascending. Merges are stable (ties
         come from the earlier run). Self is left unchanged.
[==============================================================================}
function MArrayHelper.MergeRuns(const origins: TIntegerArray): MArray; overload;
var
  n, z, w, k, l, m, h, a, b, o, c: Integer;
  s: TIntegerArray;
  p, q, r: MArray;
  f: Boolean;
begin
  Result := Self.Copy;
  z := origins.Length;
  if (z < 2) then
    Exit;
  n := Self.Length;
  SetLength(s, (z + 1));
  System.Move(origins[0], s[0], (z * SizeOf(Integer)));
  s[z] := n;
  SetLength(p, n);
  SetLength(q, n);
  System.Move(Result[0], p[0], (n * SizeOf(Integer)));
  f := False;
  w := 1;
  while (w < z) do
  begin
    if f then
      r := q
    else
      r := p;
    k := 0;
    while (k < z) do
    begin
      l := s[k];
      m := (k + w);
      if (m > z) then
        m := z;
      c := s[m];
      m := (k + 2 * w);
      if (m > z) then
        m := z;
      h := s[m];
      a := l;
      b := c;
      o := l;
      while ((a < c) and (b < h)) do
        if (Result[b] < Result[a]) then
          r[o.Increase] := Result[b.Increase]
        else
          r[o.Increase] := Result[a.Increase];
      while (a < c) do
        r[o.Increase] := Result[a.Increase];
      while (b < h) do
        r[o.Increase] := Result[b.Increase];
      Inc(k, 2 * w);
    end;
    Result := r;
    f := not f;
    w := (w * 2);
  end;
end;

{==============================================================================]
  <GetRuns>
  @action: Returns the starting index of every sorted run in the array.
  @note: oAscending = True:  a new run starts wherever Self[i] < Self[i - 1].
         oAscending = False: a new run starts wherever Self[i] > Self[i - 1].
         Equal neighbors stay in the same run. Returns an empty array if Self
         is empty. The result is a valid origins parameter for merging functions
         with the same oAscending configuration.
[==============================================================================}
function MArrayHelper.GetRuns(const oAscending: Boolean = True): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (Result.SetSize(Self.Length) = 0) then
    Exit;
  Result[0] := 0;
  r := 1;
  for i := 1 to High(Self) do
    if ((oAscending and (Self[i] < Self[i - 1])) or ((not oAscending) and (Self[i] > Self[i - 1]))) then
      Result[r.Increase] := i;
  SetLength(Result, r);
end;

{==============================================================================]
  <Tacks>
  @action: Returns the first index of every sorted run in the array.
  @note: oAscending = True:  a new run starts wherever Self[i] < Self[i - 1].
         oAscending = False: a new run starts wherever Self[i] > Self[i - 1].
         Equal neighbours stay in the same run. Returns an empty array if Self
         is empty. The result is a valid origins parameter for Marshalled
         with the same oAscending.
[==============================================================================}
function MArrayHelper.Tacks(const oAscending: Boolean = True): TIntegerArray; overload;
var
  i, s, r: Integer;
begin
  s := Self.Length;
  if (Result.SetSize(s) = 0) then
    Exit;
  Result[0] := 0;
  r := 1;
  case oAscending of
    True:
    for i := 1 to (s - 1) do
      if (Self[i] < Self[i - 1]) then
        Result[r.Increase] := i;
    False:
    for i := 1 to (s - 1) do
      if (Self[i] > Self[i - 1]) then
        Result[r.Increase] := i;
  end;
  SetLength(Result, r);
end;
{$ENDIF}
