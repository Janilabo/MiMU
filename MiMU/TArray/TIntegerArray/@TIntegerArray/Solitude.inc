{$IFDEF HELPERS}
function Solitude: TIntegerArray; overload;
function Solitaire: TIntegerArray; overload;
function Orphans: TIntegerArray; overload;
function Hermits: TIntegerArray; overload;
function Noizage: TIntegerArray; overload;
function Noize: TIntegerArray; overload;
function Noise: TIntegerArray; overload;

function Isolated: TIntegerArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Solitude>
  @action: Returns elements of Self that have no x-1 or x+1 neighbors in Self.
  @note: Keeps duplicates and preserves original order; O(n + r) time and
         O(r) space (r = Max - Min). Identical to Solitaire.
[==============================================================================}
function TIntegerArrayHelper.Solitude: TIntegerArray; overload;
var
  l, h, i, p, r: Integer;
  g: TBooleanArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  l := Self.Minimum;
  h := Self.Maximum;
  SetLength(g, (h - l + 3));
  for i := 0 to High(Self) do
  begin
    p := (Self[i] - l + 1);
    g[p - 1] := True;
    g[p + 1] := True;
  end;
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not g[Self[i] - l + 1] then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <Solitaire>
  @action: Returns elements of Self that have no x-1 or x+1 neighbors in Self.
  @note: Exact duplicate of Solitude; keeps duplicates in original order,
         O(n + r) time and O(r) space.
[==============================================================================}
function TIntegerArrayHelper.Solitaire: TIntegerArray; overload;
var
  l, h, i, s, r: Integer;
  g: TBooleanArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  l := Self.Minimum;
  h := Self.Maximum;
  SetLength(g, (h - l + 3));
  for i := 0 to High(Self) do
  begin
    s := (Self[i] - l + 1);
    g[s - 1] := True;
    g[s + 1] := True;
  end;
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not g[Self[i] - l + 1] then
      Result[r.Increase] := Self[i];
  SetLength(Result, r);
end;

{==============================================================================]
  <Orphans>
  @action: Returns elements of Self that have no x-1 or x+1 neighbors in Self.
  @note: Keeps duplicates in original order; sorts a copy and checks
         neighbors via BinaryCountOf. O(n log n) time, O(n) space.
[==============================================================================}
function TIntegerArrayHelper.Orphans: TIntegerArray; overload;
var
  o: TIntegerArray;
  i, l: Integer;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  o := Self.QuickSorted;
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not ((o.BinaryCountOf(TRange.Construct((Self[i] - 1), (Self[i] - 1))) > 0) or (o.BinaryCountOf(TRange.Construct((Self[i] + 1), (Self[i] + 1))) > 0)) then
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Hermits>
  @action: Returns elements of Self that have no x-1 or x+1 neighbors in Self.
  @note: Keeps duplicates in original order; pairwise scan for |a - b| = 1.
         O(n^2) time, O(n) space.
[==============================================================================}
function TIntegerArrayHelper.Hermits: TIntegerArray; overload;
var
  s, i, j, l: Integer;
  f: TBooleanArray;
begin
  s := Self.Length;
  if (s < 2) then
    Exit(Self.Copy);
  for i := 0 to (f.Alloc(s) - 1) do
    for j := (i + 1) to (s - 1) do
      if (Abs(Self[i] - Self[j]) = 1) then
      begin
        f[i] := True;
        f[j] := True;
      end;
  l := 0;
  for i := 0 to Result.Alloc(s) do
    if not f[i] then
      Result[l.Increase] := Self[i];
  SetLength(Result, l);
end;

{==============================================================================]
  <Noizage>
  @action: Returns sorted non-adjacent elements of Self (with duplicates) in runs.
  @note: Sorts via QuickSorted and emits runs without x-1 or x+1 neighbors;
         output is sorted rather than preserving original Self order.
[==============================================================================}
function TIntegerArrayHelper.Noizage: TIntegerArray; overload;
var
  s: TIntegerArray;
  i, j, m, k, l: Integer;
  a: Boolean;
begin
  l := Self.Length;
  if (l < 2) then
    Exit(Self.Copy);
  s := Self.QuickSorted;
  SetLength(Result, l);
  k := 0;
  i := 0;
  while (i < l) do
  begin
    j := i;
    while (((j + 1) < l) and (s[j + 1] = s[i])) do
      Inc(j);
    a := (((i > 0) and (s[i - 1] = (s[i] - 1))) or ((j < (l - 1)) and (s[j + 1] = (s[i] + 1))));
    if not a then
    for m := i to j do
      Result[k.Increase] := s[m];
    i := (j + 1);
  end;
  SetLength(Result, k);
end;

{==============================================================================]
  <Noize>
  @action: Returns elements of Self that have no x-1 or x+1 neighbors in Self.
  @note: Exact duplicate of Orphans; keeps duplicates in original order,
         O(n log n) time and O(n) space.
[==============================================================================}
function TIntegerArrayHelper.Noize: TIntegerArray; overload;
var
  s: TIntegerArray;
  i, k: Integer;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  s := Self.QuickSorted;
  k := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not ((s.BinaryCountOf(TRange.Construct((Self[i] - 1), (Self[i] - 1))) > 0) or (s.BinaryCountOf(TRange.Construct((Self[i] + 1), (Self[i] + 1))) > 0)) then
      Result[k.Increase] := Self[i];
  SetLength(Result, k);
end;

{==============================================================================]
  <Noise>
  @action: Returns elements of Self that have no x-1 or x+1 neighbors in Self.
  @note: Keeps duplicates in original order; uses a tight [Min..Max] boolean
         table. O(n + r) time, O(r) space.
[==============================================================================}
function TIntegerArrayHelper.Noise: TIntegerArray; overload;
var
  l, h, i, s, r, k: Integer;
  g: TBooleanArray;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  l := Self.Minimum;
  h := Self.Maximum;
  SetLength(g, (h - l + 1));
  for i := 0 to High(Self) do
    g[Self[i] - l] := True;
  r := 0;
  for i := 0 to Result.Alloc(Self.Length) do
  begin
    s := (Self[i] - l);
    if not (((s > 0) and g[s - 1]) or ((s < High(g)) and g[s + 1])) then
      Result[r.Increase] := Self[i];
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Isolated>
  @action: Returns values that are unique and have no adjacent neighbors.
  @note: Every copy of a repeated value is removed. Preserves original order.
         Uses a sorted copy and binary search; O(n log n) time, O(n) space.
[==============================================================================}
function TIntegerArrayHelper.Isolated: TIntegerArray; overload;
var
  o: TIntegerArray;
  i, k: Integer;
begin
  if (Self.Length < 2) then
    Exit(Self.Copy);
  o := Self.QuickSorted;
  k := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if (o.BinaryCountOf(TRange.Construct((Self[i] - 1), (Self[i] + 1))) = 1) then
      Result[k.Increase] := Self[i];
  SetLength(Result, k);
end;
{$ENDIF}
