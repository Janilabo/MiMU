{$IFDEF HELPERS}
function BeadSort(const oAscending: Boolean = True): Integer; overload;
function CountingSort(const aAscending: Boolean = True): Integer; overload;
function CountingSorted(const oAscending: Boolean = True): TIntegerArray; overload;
function CSort(const sMin, sMax: Integer; const oAscending: Boolean = True): Integer; overload;
function CSort(const sBounds: TRange; const oAscending: Boolean = True): Integer; overload;
function CSort(const oAscending: Boolean = True): TRange; overload;
function RadixSort(const aAscending: Boolean = True): Integer; overload;
function SegmentedCountingSort(const aAscending: Boolean = True; const bucketSize: Integer = 1024): Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <BeadSort>
  @action: Sorts the array using the Bead Sort (Gravity Sort) algorithm and
           returns the total length of the array (Self.Length).
  @note: - Maps elements to a 2D boolean grid (`b`) representing beads on rods,
           normalizing values via offset `o = m.start`.
         - Simulates gravity by counting set bits per column and dropping them
           to the bottom rows (`Result - c` to `Result - 1`).
         - Reconstructs sorted values by summing beads per row, then reverses
           the array if `oAscending` is False.
         - Complexity: O(N * S) time and O(N * S) auxiliary space, where N is
           `Self.Length` and S is the value range (`m.stop - m.start + 1`).
         - Limitations: Restricted to integer/discrete types due to grid-based
           bead representation; memory usage scales directly with data range.
[==============================================================================}
function TIntegerArrayHelper.BeadSort(const oAscending: Boolean = True): Integer; overload;
var
  i, j, k, o, c: Integer;
  m: TRange;
  b: T2DBooleanArray;
begin
  Result := Self.Length;
  if (Result < 2) then
    Exit;
  m.Create(Self[0], Self[0]);
  for i := 1 to (Result - 1) do
    if (Self[i] < m.start) then
      m.start := Self[i]
    else if (Self[i] > m.stop) then
      m.stop := Self[i];
  o := m.start;
  SetLength(b, Result, m.Size);
  for i := 0 to (Result - 1) do
    for j := 0 to (Self[i] - o) do
      b[i][j] := True;
  for j := 0 to (m.stop - m.start) do
  begin
    c := 0;
    for i := 0 to (Result - 1) do
      if b[i][j] then
      begin
        Inc(c);
        b[i][j] := False;
      end;
    for i := (Result - c) to (Result - 1) do
      b[i][j] := True;
  end;
  for i := 0 to (Result - 1) do
  begin
    c := 0;
    for j := 0 to (m.stop - m.start) do
      if b[i][j] then
        Inc(c);
    Self[i] := (o + c - 1);
  end;
  if not oAscending then
    Self.Reverse;
end;

{==============================================================================]
  <CountingSort>
  @action: Sorts the integer array using the classical counting sort algorithm.
           Works efficiently when the range of integer values is relatively small.
  @note:
    - This method handles negative and positive integers.
    - The algorithm counts the occurrences of each integer and writes them back
      in sorted order.
    - Always sorts in ascending order; descending order is not supported in this version.
    - Counting array size is based on the range of values in the array, so large
      ranges may use significant memory.
[==============================================================================}
function TIntegerArrayHelper.CountingSort(const aAscending: Boolean = True): Integer; overload;
var
  c: TIntegerArray;
  i, j, s, o: Integer;
  m: TRange;
begin
  Result := Self.Size;
  if (Result < 2) then
    Exit;
  m := Self.Bounds;
  o := -m.start;
  SetLength(c, m.Size);
  for i := 0 to High(Self) do
    Inc(c[Self[i] + o]);
  s := 0;
  for i := 0 to m.Span do
    for j := 1 to c[i] do
      Self[s.Increase] := (i - o);
  if not aAscending then
    Self.Reverse;
end;

{==============================================================================]
  <CountingSorted>
  @action: Returns a new array containing the elements of the integer array sorted via counting sort over its computed bounds.
  @note: Non-mutating; returns an empty array or single-element copy for lengths 0 or 1.
         Infers bounds via Self.Bounds, fills directly if all elements are equal (b.Size = 1),
		 and supports ascending or descending order via oAscending.
[==============================================================================}
function TIntegerArrayHelper.CountingSorted(const oAscending: Boolean = True): TIntegerArray; overload;
var
  i, k, l, h, r: Integer;
  c: TIntegerArray;
  b: TRange;
begin
  l := Self.Length;
  case l of
    0: Exit([]);
    1: Exit([Self[0]]);
  else
    SetLength(Result, l);
  end;
  h := (l - 1);
  b := Self.Bounds;
  if (b.Size = 1) then
  begin
    for i := 0 to h do
      Result[i] := b.start;
    Exit;
  end;
  r := (b.stop - b.start);
  SetLength(c, (r + 1));
  for i := 0 to h do
    Inc(c[Self[i] - b.start]);
  k := 0;
  case oAscending of
    True:
    for i := 0 to r do
      while (c[i].Decrease > 0) do
        Result[k.Increase] := (i + b.start);
    False:
    for i := r downto 0 do
      while (c[i].Decrease > 0) do
        Result[k.Increase] := (i + b.start);
  end;
end;

{==============================================================================]
  <CSort>
  @action: Sorts the integer array in place using counting sort over a specified inclusive value range.
  @note: Returns the array length. Exits early without modifying the array if its length is less than 2,
         or if any element falls outside [min(sMin, sMax), max(sMin, sMax)]. Supports ascending and descending order via oAscending.
[==============================================================================}
function TIntegerArrayHelper.CSort(const sMin, sMax: Integer; const oAscending: Boolean = True): Integer; overload;
var
  i, l, h, r: Integer;
  c: TIntegerArray;
  b: TRange;
begin
  Result := Self.Length;
  if (Result < 2) then
    Exit;
  if (sMin > sMax) then
    b := TRange.Construct(sMax, sMin)
  else
    b := TRange.Construct(sMin, sMax);
  h := (Result - 1);
  r := (b.stop - b.start);
  SetLength(c, (r + 1));
  for i := 0 to h do
    if ((Self[i] < b.start) or (Self[i] > b.stop)) then
      Exit
    else
      Inc(c[Self[i] - b.start]);
  l := 0;
  case oAscending of
    True:
    for i := 0 to r do
      while (c[i].Decrease > 0) do
        Self[l.Increase] := (i + b.start);
    False:
    for i := r downto 0 do
      while (c[i].Decrease > 0) do
        Self[l.Increase] := (i + b.start);
  end;
end;

function TIntegerArrayHelper.CSort(const sBounds: TRange; const oAscending: Boolean = True): Integer; overload;
begin
  Result := Self.CSort(sBounds.start, sBounds.stop, oAscending);
end;

{==============================================================================]
  <CSort>
  @action: Sorts the integer array in place using counting sort over its computed bounds and returns those bounds.
  @note: Returns TRange.Null without modifying the array when its length is less than 2. Computes bounds via Self.Bounds,
         iterates up to High(Self), and sorts in ascending or descending order according to oAscending.
[==============================================================================}
function TIntegerArrayHelper.CSort(const oAscending: Boolean = True): TRange; overload;
var
  i, l, h, r: Integer;
  c: TIntegerArray;
begin
  if (Self.Length < 2) then
    Exit(TRange.Null);
  Result := Self.Bounds;
  h := High(Self);
  r := (Result.stop - Result.start);
  SetLength(c, (r + 1));
  for i := 0 to h do
    if ((Self[i] < Result.start) or (Self[i] > Result.stop)) then
      Exit
    else
      Inc(c[Self[i] - Result.start]);
  l := 0;
  case oAscending of
    True:
    for i := 0 to r do
      while (c[i].Decrease > 0) do
        Self[l.Increase] := (i + Result.start);
    False:
    for i := r downto 0 do
      while (c[i].Decrease > 0) do
        Self[l.Increase] := (i + Result.start);
  end;
end;

{==============================================================================]
  <RadixSort>
  @action: RadixSort for TIntegerArrays.
  @note: Returns High(arr).
[==============================================================================}
function TIntegerArrayHelper.RadixSort(const aAscending: Boolean = True): Integer; overload;
var
  a, n: TIntegerArray;
  c: array[0..9] of Integer;
  x, y, i, j, m, e: Integer;
begin
  Result := High(Self);
  if (Result < 1) then
    Exit;
  x := 0;
  y := 0;
  for i := 0 to a.Alloc(n.SetSize(Result + 1)) do
    if (Self[i] < 0) then
      n[x.Increase] := -Self[i]
    else
      a[y.Increase] := Self[i];
  if (n.SetSize(x) > 0) then
  begin
    m := n[0];
    for i := 1 to (x - 1) do
      if (n[i] > m) then
        m := n[i];
    e := 1;
    while ((m div e) > 0) do
    begin
      for j := 0 to 9 do
        c[j] := 0;
      for i := 0 to (x - 1) do
        Inc(c[(n[i] div e) mod 10]);
      for j := 8 downto 0 do
        c[j] := (c[j] + c[j + 1]);
      for i := Self.Alloc(x) downto 0 do
        Self[c[((n[i] div e) mod 10)].Decrement] := n[i];
      for i := 0 to (x - 1) do
        n[i] := Self[i];
      e := (e * 10);
    end;
    for i := 0 to (x - 1) do
      n[i] := -n[i];
  end;
  if (a.SetSize(y) > 0) then
  begin
    m := a[0];
    for i := 1 to (y - 1) do
      if (a[i] > m) then
        m := a[i];
    e := 1;
    while ((m div e) > 0) do
    begin
      for j := 0 to 9 do
        c[j] := 0;
      for i := 0 to (y - 1) do
        Inc(c[(a[i] div e) mod 10]);
      for j := 1 to 9 do
        c[j] := (c[j] + c[j - 1]);
      for i := Self.Alloc(y) downto 0 do
        Self[c[(a[i] div e) mod 10].Decrement] := a[i];
      for i := 0 to (y - 1) do
        a[i] := Self[i];
      e := (e * 10);
    end;
  end;
  if aAscending then
    Self := (n + a)
  else
    Self := (a.Reversed + n.Reversed);
end;

{==============================================================================]
 <SegmentedCountingSort>
 @action: Performs a counting sort over the integer array using a small
          bucket-based approach. Supports ascending or descending order.
 @note:   Returns the number of elements in the array (Length(Self)).
          Sorting is done in-place using an auxiliary array.
          Efficient for moderate-sized integer ranges with many repeated values.
[==============================================================================}
function TIntegerArrayHelper.SegmentedCountingSort(const aAscending: Boolean = True; const bucketSize: Integer = 1024): Integer; overload;
var
  i, l: Integer;
  c, s: TIntegerArray;
  m, r: TRange;
begin
  Result := Self.Size;
  if (Result < 2) then
    Exit;
  m := Self.Bounds;
  SetLength(s, Self.Size);
  l := 0;
  if aAscending then
  begin
    r.start := m.start;
    while (r.start <= m.stop) do
    begin
      r.stop := Integer((r.start + bucketSize) - 1).ClampMax(m.stop);
      SetLength(c, ((r.stop - r.start) + 1));
      for i := 0 to High(Self) do
        if (Self[i] >= r.start) and (Self[i] <= r.stop) then
          Inc(c[Self[i] - r.start]);
      for i := 0 to High(c) do
        while c[i].AdjustMin(-1, 0) do
          s[l.Increase] := (r.start + i);
      Inc(r.start, bucketSize);
    end;
  end else
  begin
    r.start := m.stop;
    while (r.start >= m.start) do
    begin
      r.stop := Integer((r.start - bucketSize) + 1).ClampMin(m.start);
      SetLength(c, ((r.start - r.stop) + 1));
      for i := 0 to High(Self) do
        if (Self[i] >= r.stop) and (Self[i] <= r.start) then
          Inc(c[Self[i] - r.stop]);
      for i := High(c) downto 0 do
        while c[i].AdjustMin(-1, 0) do
          s[l.Increase] := (r.stop + i);
      Dec(r.start, bucketSize);
    end;
  end;
  for i := 0 to High(Self) do
    Self[i] := s[i];
end;
{$ENDIF}
