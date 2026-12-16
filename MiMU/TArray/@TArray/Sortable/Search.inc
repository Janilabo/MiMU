{$IFDEF HELPERS}
function Fathom(const item: MType; const oAscending: Boolean = True): Integer; overload;
function Sift(const item: MType; const oAscending: Boolean = True): Integer; overload;
function FibonacciSearch(const item: MType; const oAscending: Boolean = True): Integer; overload;
function Spot(const item: MType; const oAscending: Boolean = True): Integer; overload;

function Disparify(const items: MArray): Integer; overload;
function Disparity(const items: MArray; const oAscending: Boolean = True): Integer; overload;

function SectionSearch(const item: MType; const sSections: Integer = 2; const oAscending: Boolean = True): Integer; overload;
function SectionSearchLast(const item: MType; const sSections: Integer = 2; const oAscending: Boolean = True): Integer; overload;
function SectionSearchBounds(const item: MType; const sSections: Integer = 2; const oAscending: Boolean = True): TRange; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Fathom>
  @action: Searches a sorted array (ascending or descending, per `oAscending`) for `item`,
           returning its index, or -1 if absent.
  @note: Not a true binary search — no midpoint bisection, no discarding of half the search
         space. Uses a linear scan of `i` combined with a lookahead window that doubles in
         size each iteration; once the window reaches the array's end (within O(log n)
         iterations), the remainder is scanned in one pass. Degrades to O(n) overall.
         Relies on `Increment` mutating and returning the post-mutation value (prefix-style);
         `i.Increment < s` and the loop body stay in lockstep only under that contract.
[==============================================================================}
function MArrayHelper.Fathom(const item: MType; const oAscending: Boolean = True): Integer; overload;
var
  i, d, s, m, r: Integer;
begin
  s := Self.Length;
  i := -1;
  d := 1;
  case oAscending of
    True:
    while (i.Increment < s) do
    begin
      if (Self[i] = item) then
        Exit(i);
      m := Min((i + d), (s - 1));
      if ((item > Self[i]) and (item <= Self[m])) then
      for r := (i + 1) to m do
        if (Self[r] = item) then
          Exit(r)
        else if (Self[r] > item) then
          Exit(-1);
      d := (d * 2);
    end;
    False:
    while (i.Increment < s) do
    begin
      if (Self[i] = item) then
        Exit(i);
      m := Min((i + d), (s - 1));
      if ((item < Self[i]) and (item >= Self[m])) then
      for r := (i + 1) to m do
        if (Self[r] = item) then
          Exit(r)
        else if (Self[r] < item) then
          Exit(-1);
      d := (d * 2);
    end;
  end;
  Result := -1;
end;

{==============================================================================]
  <Sift>
  @action: Searches a sorted array (ascending or descending, per `oAscending`) for `item`,
           returning its index, or -1 if absent.
  @note: Exponential/galloping search — unlike `Fathom`, the probe position itself advances
         exponentially (`Result := m + 1`, where `m` was already `Result + r`), reaching
         the array's tail in O(log n) outer iterations rather than relying on the lookahead
         window alone. `Break`s out to the sorted-order overshoot fallback the instant
         `Self[Result]` passes `item`. Uses a plain local (`i`) as the inner scan counter
         rather than reusing `Result`, so the return value only ever comes from an explicit
         `Exit`.
[==============================================================================}
function MArrayHelper.Sift(const item: MType; const oAscending: Boolean = True): Integer; overload;
var
  i, l, r, m: Integer;
begin
  Result := 0;
  l := Self.Length;
  r := 1;
  case oAscending of
    True:
    while (Result < l) do
      if (Self[Result] = item) then
        Exit
      else if (Self[Result] > item) then
        Break
      else
      begin
        m := Min((Result + r), (l - 1));
        if ((Self[Result] < item) and (item <= Self[m])) then
        begin
          for i := Result to m do
            if (Self[i] = item) then
              Exit(i);
          Exit(-1);
        end else
        begin
          Result := (m + 1);
          r := (r * 2);
        end;
      end;
    False:
    while (Result < l) do
      if (Self[Result] = item) then
        Exit
      else if (Self[Result] < item) then
        Break
      else
      begin
        m := Min((Result + r), (l - 1));
        if ((Self[Result] > item) and (item >= Self[m])) then
        begin
          for i := Result to m do
            if (Self[i] = item) then
              Exit(i);
          Exit(-1);
        end else
        begin
          Result := (m + 1);
          r := (r * 2);
        end;
      end;
  end;
  Result := -1;
end;

{==============================================================================]
  <FibonacciSearch>
  @action: Executes a Fibonacci Search over the array.
           The routine locates the index of a target value using progressively
           shrinking search intervals determined by the Fibonacci sequence.
           The array may be sorted in ascending or descending order as
           specified by the oAscending parameter. Returns the index of the
           matching element if found; otherwise returns -1.
  @note: Fibonacci Search is an alternative to binary search that partitions
         the search interval using Fibonacci ratios rather than powers of two.
         It preserves ordered-search correctness while enabling searches that
         favor sequential access patterns. Performance is comparable to
         binary search for random-access arrays and may offer advantages for
         memory-hierarchy–sensitive workloads. The input array must be
         pre-sorted in the order defined by oAscending.
[==============================================================================}
function MArrayHelper.FibonacciSearch(const item: MType; const oAscending: Boolean = True): Integer; overload;
var
  M: Integer;
  H, o, i: Integer;
  F: TRange;
begin
  H := High(Self);
  F.Create(0, 1);
  M := (F.stop + F.start);
  while (M < (H + 1)) do
  begin
    F.start := F.stop;
    F.stop := M;
    M := (F.stop + F.start);
  end;
  o := -1;
  while (M > 1) do
  begin
    i := Integer(o + F.start).ClampMax(H);
    case ((oAscending and (Self[i] < item)) or ((not oAscending) and (Self[i] > item))) of
      True:
      begin
        M := F.stop;
        F.stop := F.start;
        F.start := (M - F.stop);
        o := i;
      end;
      False:
      case ((oAscending and (Self[i] > item)) or ((not oAscending) and (Self[i] < item))) of
        True:
        begin
          M := F.start;
          F.stop := (F.stop - F.start);
          F.start := (M - F.stop);
        end;
        False: Exit(i);
      end;
    end;
  end;
  if ((F.stop = 1) and ((o + 1) <= H) and (Self[o + 1] = item)) then
    Exit(o + 1);
  Result := -1;
end;

{==============================================================================]
  <Spot>
  @action: Returns the index of the first element equal to item in a sorted array, or -1 if not found.
  @note: Assumes Self is sorted per oAscending (True = ascending, False = descending), checks outer bounds before scanning, and stops early once past item's position.
[==============================================================================}
function MArrayHelper.Spot(const item: MType; const oAscending: Boolean = True): Integer; overload;
var
  h: Integer;
begin
  h := High(Self);
  if (h > -1) then
  case oAscending of
    True:
    if ((item >= Self[0]) and (item <= Self[h])) then
    for Result := 0 to h do
      if (Self[Result] = item) then
        Exit
      else if (item < Self[Result]) then
        Break;
    False:
    if ((item >= Self[h]) and (item <= Self[0])) then
    for Result := 0 to h do
      if (Self[Result] = item) then
        Exit
      else if (item > Self[Result]) then
        Break;
  end;
  Result := -1;
end;

{==============================================================================]
  <Disparify>
  @action: Finds and returns the index of the first element in Self that does not exist in the items array using a hash lookup.
  @note: Returns -1 if all elements in Self are present in items. Allocates a temporary dictionary for fast O(1) lookups.
[==============================================================================}
function MArrayHelper.Disparify(const items: MArray): Integer; overload;
var
  d: specialize TDictionary<MType, Boolean>;
  i: Integer;
begin
  d := specialize TDictionary<MType, Boolean>.Create(items.Length);
  try
    for i := 0 to High(items) do
	  d.AddOrSetValue(items[i], True);
	for i := 0 to High(Self) do
      if not d.ContainsKey(Self[i]) then
        Exit(i);
  finally
    d.Free;
  end;
  Result := -1;
end;

{==============================================================================]
  <Disparity>
  @action: Finds and returns the index of the first element in Self that does not exist in the items array using a linear two-pointer scan.
  @note: Both Self and items must be sorted according to oAscending. Returns -1 if all elements in Self are matched.
[==============================================================================}
function MArrayHelper.Disparity(const items: MArray; const oAscending: Boolean = True): Integer; overload;
var
  i, j, s, l: Integer;
  a, b: MType;
begin
  s := Self.Length;
  l := items.Length;
  i := 0;
  j := 0;
  while ((i < s) and (j < l)) do
  begin
    a := Self[i];
    b := items[j];
    if (a = b) then
    begin
      Inc(i);
      Inc(j);
    end else if ((oAscending and (a > b)) or ((not oAscending) and (a < b))) then
      Inc(j)
    else
      Exit(i);
  end;
  if (i < s) then
    Exit(i);
  Result := -1;
end;

{==============================================================================]
  <SectionSearch>
  @action: Searches a sorted array for item by iteratively narrowing across
           sSections subdivisions and returns its first index, or -1 if not found.
  @note: Assumes Self is sorted in ascending order when oAscending is True, or
         descending order when False; returns -1 if empty. Clamps sSections to
         [2, max(2, High(Self))], narrows [l..h] across sub-ranges of size s,
         and walks l backward past duplicate matches to return the earliest index.
[==============================================================================}
function MArrayHelper.SectionSearch(const item: MType; const sSections: Integer = 2; const oAscending: Boolean = True): Integer; overload;
var
  l, h, c, s, i, e: Integer;
  b: Boolean;
begin
  if (Self.Length = 0) then
    Exit(-1);
  l := 0;
  h := High(Self);
  c := Constrain(sSections, 2, Max(2, (h - l)));
  while (l < h) do
  begin
    s := ((h - l + c) div c);
    i := l;
    e := l;
    while (i <= h) do
    begin
      e := (i + s - 1);
      if (e > h) then
        e := h;
      if oAscending then
        b := (item <= Self[e])
      else
        b := (item >= Self[e]);
      if b then
        Break;
      i := (e + 1);
    end;
    if (i > h) then
      Exit(-1);
    l := i;
    h := e;
  end;
  if (Self[l] <> item) then
    Exit(-1);
  while ((l > 0) and (Self[l - 1] = item)) do
    Dec(l);
  Result := l;
end;

{==============================================================================]
  <SectionSearchLast>
  @action: Searches a sorted array from the back by narrowing across sSections
           subdivisions to locate item and returns its index, or -1 if not found.
  @note: Assumes Self is sorted per oAscending; checks range bounds and trailing
         match first, clamps sSections to [2, max(2, High(Self))], and steps
         backward by stride s to narrow [l..h]. Duplicate matches are not
         strictly guaranteed to return the last index.
[==============================================================================}
function MArrayHelper.SectionSearchLast(const item: MType; const sSections: Integer = 2; const oAscending: Boolean = True): Integer; overload;
var
  l, h, c, s, i, e: Integer;
  r: Boolean;
begin
  if (Self.Length = 0) then
    Exit(-1);
  l := 0;
  h := High(Self);
  c := Constrain(sSections, 2, Max(2, (h - l)));
  if ((oAscending and ((item < Self[l]) or (item > Self[h]))) or ((not oAscending) and ((item > Self[l]) or (item < Self[h])))) then
    Exit(-1);
  if (Self[h] = item) then
    Exit(h);
  while (l < h) do
  begin
    s := ((h - l + c) div c);
    i := (l + ((h - l) div s) * s);
    repeat
      if oAscending then
        r := (Self[i] <= item)
      else
        r := (Self[i] >= item);
      if r then
        Break;
      i := (i - s);
    until (i < l);
    e := (i + s - 1);
    if (e > h) then
      e := h;
    if ((oAscending and (item > Self[e])) or ((not oAscending) and (item < Self[e]))) then
      Exit(-1);
    l := i;
    h := e;
  end;
  if (Self[l] = item) then
    Result := l
  else
    Result := -1;
end;

{==============================================================================]
  <SectionSearchBounds>
  @action: Finds the inclusive index bounds (TRange) of all occurrences of
           `item` in a sorted array by iteratively subdividing candidate
           ranges into `sSections` chunks.
  @note: Assumes the array is sorted according to `oAscending`. Returns
         `start = -1, stop = -1` if `item` is not found or the array is
         empty; uses a double-buffered queue (`q`/`z`) to narrow overlapping
         sections breadth-first while locking in fully matched sub-ranges.
[==============================================================================}
function MArrayHelper.SectionSearchBounds(const item: MType; const sSections: Integer = 2; const oAscending: Boolean = True): TRange; overload;
var
  q, z, t: TRangeArray;
  g, r: TRange;
  h, j, n, k, c, s, i, e: Integer;
  function IR(a, b: Integer): Boolean;
  begin
    if oAscending then
      Result := ((Self[a] <= item) and (item <= Self[b]))
    else
      Result := ((Self[a] >= item) and (item >= Self[b]));
  end;
  function IA(a, b: Integer): Boolean;
  begin
    Result := ((Self[a] = item) and (Self[b] = item));
  end;
  procedure RR(a, b: Integer);
  begin
    if (a < r.start) then
      r.start := a;
    if (b > r.stop) then
      r.stop := b;
  end;
  procedure PR(a, b: Integer);
  begin
    if (n >= z.Length) then
      SetLength(z, ((n + 1) * 2));
    z[n.Increase] := TRange.Construct(a, b);
  end;
begin
  h := High(Self);
  Result.start := -1;
  Result.stop := -1;
  if (h = -1) then
    Exit;
  c := Constrain(sSections, 2, h);
  if not IR(0, h) then
    Exit;
  r.start := High(Integer);
  r.stop := -1;
  SetLength(q, 1);
  q[0].start := 0;
  q[0].stop := h;
  j := 1;
  SetLength(z, 4);
  while (j > 0) do
  begin
    n := 0;
    for k := 0 to (j - 1) do
    begin
      g := q[k];
      if (g.start = g.stop) then
      begin
        if (Self[g.start] = item) then
          RR(g.start, g.start);
        Continue;
      end;
      s := ((g.stop - g.start + c) div c);
      if (s < 1) then
        s := 1;
      i := g.start;
      while (i <= g.stop) do
      begin
        e := (i + s - 1);
        if (e > g.stop) then
          e := g.stop;
        if IR(i, e) then
          if IA(i, e) then
            RR(i, e)
          else
            PR(i, e);
        i := (e + 1);
      end;
    end;
    t := q;
    q := z;
    z := t;
    j := n;
  end;
  if (r.stop >= 0) then
    Result := r;
end;
{$ENDIF}
