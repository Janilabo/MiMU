{$IFDEF HELPERS}
function BinaryAssorted(const oAscending: Boolean = True): MArray; overload;
function BinaryInsertingSort(const aAscending: Boolean = True): Integer; overload;
function BinaryInsertingSorted(const aAscending: Boolean = True): MArray; overload;
function BinaryInsertionSort(const aAscending: Boolean = True): Integer; overload;
function BinaryInsertionSorted(const aAscending: Boolean = True): MArray; overload;
function BinaryInsertSort(const oAscending: Boolean = True): Integer; overload;
function BinaryInsertSorted(const oAscending: Boolean = True): MArray; overload;
function BinarySort(const aAscending: Boolean = True): Integer; overload;
function BinarySorted(const aAscending: Boolean = True): MArray; overload;
function BisectionSort(const oAscending: Boolean = True): Integer; overload;
function BisectionSorted(const oAscending: Boolean = True): MArray; overload;
function BisectSorted(const oAscending: Boolean = True): MArray; overload;
function BSort(const aAscending: Boolean = True): Integer; overload;
function BSorted(const aAscending: Boolean = True): MArray; Overload;

function BinarySubsort(const sStart, sStop: Integer; const oAscending: Boolean = True): Integer; overload;
function BinarySubsort(const sIndexes: TRange; const oAscending: Boolean = True): Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <BinaryAssorted>
  @action: Returns a sorted copy of the array using binary search insertion and frequency counting.
  @note: Non-destructive function (returns a new array).
         Uses duplicate suppression via BinarySupply followed by frequency expansion to construct the final sorted result.
[==============================================================================}
function MArrayHelper.BinaryAssorted(const oAscending: Boolean = True): MArray; overload;
var
  s: TIntegerArray;
  i, j, l: Integer;
begin
  l := Self.Length;
  if (l < 2) then
    Exit(Self.Copy);
  SetLength(Result, 0);
  for i := 0 to High(Self) do
    Result.BinarySupply(Self[i], oAscending);
  if (Result.Length = l) then
    Exit;
  for i := 0 to s.Alloc(Result.Length) do
    s[i] := 0;
  for i := 0 to High(Self) do
    Inc(s[Result.BinarySearch(Self[i], oAscending)]);
  SetLength(Result, l);
  for i := High(s) downto 0 do
    for j := 0 to (s[i] - 1) do
      Result[l.Decrement] := Result[i];
end;

{==============================================================================]
  <BinaryInsertingSort>
  @action: Sorts the array in place using a binary-insertion approach.
           Each element is inserted into its correct position in the partially
           sorted portion of the array by performing a binary search to find
           the insertion point.
  @note:
    • Sorting is done in place, overwriting the original array.  
    • The optional parameter aAscending specifies sort order:
        - True  → ascending
        - False → descending  
    • Equality is determined using the Compare method of MType.  
    • Time complexity: O(n log n) for binary search + O(n²) for shifting,
      overall O(n²) in the worst case.  
    • Space complexity: O(n) due to the temporary copy used during sorting.  
    • Returns the length of the array.
[==============================================================================}
function MArrayHelper.BinaryInsertingSort(const aAscending: Boolean = True): Integer; overload;
var
  a, i, m, c: Integer;
  s: MArray;
  r: TRange;
begin
  Result := Self.Length;
  if (Result < 2) then
    Exit;
  s := Self.Copy;
  SetLength(Self, 1);
  a := IfThen(aAscending, 1, -1);
  for i := 1 to (Result - 1) do
  begin
    r.Create(0, High(Self));
    while (r.start <= r.stop) do
    begin
      m := r.Pivot;
	  c := s[i].Compare(Self[m]);
      if (c = 0) then
      begin
        r.start := m;
        Break;
      end;
      if (c = a) then
        r.start := (m + 1)
      else
	    r.stop := (m - 1);
    end;
    Insert(s[i], Self, r.start);
  end;
end;

{==============================================================================]
  <BinaryInsertingSorted>
  @action: Returns a new array containing all elements of the original array,
           sorted using binary-insertion. The original array is not modified.
  @note:
    • The returned array preserves the sorted order: ascending or descending,
      based on aAscending.  
    • Each element is inserted into the result array using binary search
      to find its correct position.  
    • Equality is determined using the Compare method of MType.  
    • Time complexity: O(n log n) for binary search + O(n²) for shifting,
      overall O(n²) worst case.  
    • Space complexity: O(n) due to building the new array.  
    • If the array contains fewer than two elements, a copy is returned unchanged.
[==============================================================================}
function MArrayHelper.BinaryInsertingSorted(const aAscending: Boolean = True): MArray; overload;
var
  l, a, i, m, c: Integer;
  r: TRange;
begin
  l := Self.Length;
  if (l < 2) then
    Exit(Self.Copy);
  Result := [Self[0]];
  a := IfThen(aAscending, 1, -1);
  for i := 1 to (l - 1) do
  begin
    r.Create(0, High(Result));
    while (r.start <= r.stop) do
    begin
      m := r.Pivot;
	  c := Self[i].Compare(Result[m]);
      if (c = 0) then
      begin
        r.start := m;
        Break;
      end;
      if (c = a) then
        r.start := (m + 1)
      else
	    r.stop := (m - 1);
    end;
    Insert(Self[i], Result, r.start);
  end;
end;

{==============================================================================]
  <BinaryInsertionSort>
  @action: Sorts the array in ascending or descending order using binary
           insertion sort, which combines binary search and insertion.
  @note: This algorithm runs in O(n²) time in the worst case but uses binary
         search to minimize comparisons. It performs well on small or
         partially sorted datasets. Returns the number of elements sorted.
[==============================================================================}
function MArrayHelper.BinaryInsertionSort(const aAscending: Boolean = True): Integer; overload;
  function BP(const value: MType; const hIndex: Integer): Integer;
  var
    L, R, M: Integer;
  begin
    L := 0;
    R := hIndex;
    while (L <= R) do
    begin
      M := ((L + R) div 2);
      if ((aAscending and (Self[M] > value)) or ((not aAscending) and (Self[M] < value))) then
        R := (M - 1)
      else
        L := (M + 1);
    end;
    Result := L;
  end;
var
  k: MType;
  i, j, p: Integer;
begin
  Result := Self.Size;
  if (Result < 2) then
    Exit;
  for i := 1 to (Result - 1) do
  begin
    k := Self[i];
    p := BP(k, (i - 1));
    j := (i + 1);
    while (j.Decrement > p) do
      Self[j] := Self[j - 1];
    Self[p] := k;
  end;
end;

{==============================================================================]
  <BinaryInsertionSorted>
  @action: Returns a new array sorted using the Binary Insertion Sort algorithm.
           The insertion position for each element is determined via binary search
           within the already sorted left partition.
  @note:
    - Stable sorting algorithm.
    - In-place with respect to the returned copy (original array is unchanged).
    - Comparison complexity: O(n log n).
    - Data movement complexity: O(n²) due to element shifting.
    - Performs efficiently on small or nearly sorted datasets.
[==============================================================================}
function MArrayHelper.BinaryInsertionSorted(const aAscending: Boolean = True): MArray; overload;
var
  s, i, j, m, p: Integer;
  k: MType;
  r: TRange;
begin
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  Result := Self.Copy;
  for i := 1 to (s - 1) do
  begin
    k := Result[i];
    p := 0;
    r.Create(0, (i - 1));
    while (r.start <= r.stop) do
    begin
      m := r.Pivot;
      if ((aAscending and (k < Result[m])) or ((not aAscending) and (k > Result[m]))) then
        r.stop := (m - 1)
      else
        r.start := (m + 1);
    end;
    p := r.start;
    j := i;
    while (j.Decrement >= p) do
      Result[j + 1] := Result[j];
    Result[p] := k;
  end;
end;

{==============================================================================]
  <BinaryInsertSort>
  @action: Sorts Self in place using binary insertion sort — for each
           element, its correct position among the already-sorted prefix
           is located via binary search (O(log n)), then elements are
           shifted right to make room.
  @note:
    - Sorts according to oAscending.
    - Stable: equal elements retain their original relative order, since
      ties are resolved by inserting the new element after existing
      equal elements (Loses returns False on equality, pushing the
      search right).
    - Time complexity: O(n log n) comparisons via binary search, but
      O(n²) overall due to the linear-time element shift on each
      insertion — same asymptotic class as standard insertion sort,
      just with fewer comparisons.
    - Returns Self.Length.
[==============================================================================}
function MArrayHelper.BinaryInsertSort(const oAscending: Boolean = True): Integer; overload;
var
  s: MType;
  i, j, L, R, M, P: Integer;
begin
  Result := Self.Length;
  for i := 1 to (Result - 1) do
  begin
    s := Self[i];
    L := 0;
    R := (i - 1);
    while (L <= R) do
    begin
      M := (L + ((R - L) div 2));
      if s.Loses(Self[M], oAscending) then
        R := (M - 1)
      else
        L := (M + 1);
    end;
    P := L;
    j := (i - 1);
    while (j >= P) do
	begin
      Self[j + 1] := Self[j];
      Dec(j);
    end;
    Self[P] := s;
  end;
end;

{==============================================================================]
  <BinaryInsertSorted>
  @action: Returns a new array containing the elements of Self sorted via
           binary insertion sort. Self is not modified.
  @note:
    - Sorts according to oAscending.
    - Stable: equal elements retain their original relative order (ties
      resolve by inserting the new element after existing equal elements,
      since Loses returns False on equality).
    - Time complexity: O(n log n) comparisons via binary search, but
      O(n²) overall due to the linear-time element shift on each
      insertion — same asymptotic class as standard insertion sort.
[==============================================================================}
function MArrayHelper.BinaryInsertSorted(const oAscending: Boolean = True): MArray; overload;
var
  s: MType;
  i, j, L, R, M, P: Integer;
begin
  Result := Self.Copy;
  for i := 1 to High(Result) do
  begin
    s := Result[i];
    L := 0;
    R := (i - 1);
    while (L <= R) do
    begin
      M := (L + ((R - L) div 2));
      if s.Loses(Result[M], oAscending) then
        R := (M - 1)
      else
        L := (M + 1);
    end;
    P := L;
    j := (i - 1);
    while (j >= P) do
	begin
      Result[j + 1] := Result[j];
	  Dec(j);
	end;
    Result[P] := s;
  end;
end;

{==============================================================================]
  <BinarySort>
  @action: Sorts Self in place using binary insertion sort, locating each
           element's position via three-way comparison (Compare).
  @note:
    - Sorts according to aAscending.
    - Returns High(Self).
    - Ties are resolved leftward: a newly-placed element is inserted
      before any existing equal elements, not after.
[==============================================================================}
function MArrayHelper.BinarySort(const aAscending: Boolean = True): Integer; overload;
var
  j, m, i, o: Integer;
  s: MType;
  r: TRange;
begin
  Result := High(Self);
  if (Result > 0) then
  begin
    o := aAscending.Select(-1, 1);
    for j := 1 to Result do
    begin
      s := Self[j];
      r.Create(0, j);
      while r.Ascends do
      begin
        m := r.Pivot;
        if (Self[m].Compare(s) = o) then
          r.start := (m + 1)
        else
          r.stop := m;
      end;
      for i := j downto (r.start + 1) do
        Self[i] := Self[i - 1];
      Self[r.start] := s;
    end;
  end;
end;

{==============================================================================]
  <BinarySorted>
  @action: Returns a new array containing the elements of Self sorted via
           binary insertion sort, locating each element's position via
           three-way comparison (Compare). Self is not modified.
  @note:
    - Sorts according to aAscending.
    - Ties are resolved leftward: a newly-placed element is inserted
      before any existing equal elements, not after.
[==============================================================================}
function MArrayHelper.BinarySorted(const aAscending: Boolean = True): MArray; overload;
var
  j, m, i, o: Integer;
  s: MType;
  r: TRange;
begin
  if (Result.SetSize(Self.Length) > 0) then
  begin
    o := aAscending.Select(-1, 1);
    Result[0] := Self[0];
    for j := 1 to High(Result) do
    begin
      s := Self[j];
      r.Create(0, j);
      while r.Ascends do
      begin
        m := r.Pivot;
        if (Result[m].Compare(s) = o) then
          r.start := (m + 1)
        else
          r.stop := m;
      end;
      for i := j downto (r.start + 1) do
        Result[i] := Result[i - 1];
      Result[r.start] := s;
    end;
  end;
end;

{==============================================================================]
  <BisectionSort>
  @action: Sorts the array in place along the given direction using binary
           insertion sort; each element's insertion point is located via
           bisection (O(log i) comparisons) rather than linear scan.
  @note: The search uses Anterior (inclusive) rather than Leads, so equal
         elements are inserted after existing equal elements — the sort is
         stable. Comparison count is O(n log n), but element shifting
         remains O(n) per insertion, so overall complexity is still O(n^2),
         same as plain insertion sort — the bisection only reduces
         comparisons, not shifts. Direction is controlled by oAscending
         (default True).
[==============================================================================}
function MArrayHelper.BisectionSort(const oAscending: Boolean = True): Integer; overload;
var
  L, R, M, i: Integer;
  s: MType;
begin
  Result := Self.Length;
  for i := 1 to (Result - 1) do
  begin
    s := Self[i];
    L := 0;
    R := i;
    while (L < R) do
    begin
      M := (L + (R - L) div 2);
      if Self[m].Anterior(s, oAscending) then
        L := (M + 1)
      else
        R := M;
    end;
    M := (i + 1);
    while (M.Decrement > L) do
      Self[M] := Self[M - 1];
    Self[L] := s;
  end;
end;

{==============================================================================]
  <BisectionSorted>
  @action: Returns a sorted copy of the array using binary-search insertion
           sort in ascending or descending order.
  @note: Copies Self first (non-mutating), finds the insertion point in the
         already-sorted prefix via bisection (upper bound on equal keys to
         preserve relative order), shifts elements right, and inserts r.
[==============================================================================}
function MArrayHelper.BisectionSorted(const oAscending: Boolean = True): MArray; overload;
var
  i, j, l, h, m: Integer;
  r: MType;
begin
  Result := Self.Copy;
  for i := 1 to High(Result) do
  begin
    r := Result[i];
    l := 0;
    h := i;
    while (l < h) do
    begin
      m := (l + ((h - l) shr 1));
      if ((oAscending and (Result[m] <= r)) or ((not oAscending) and (Result[m] >= r))) then
        l := (m + 1)
      else
        h := m;
    end;
    j := (i + 1);
    while (j.Decrement > l) do
      Result[j] := Result[j - 1];
    Result[l] := r;
  end;
end;

{==============================================================================]
  <BisectSorted>
  @action: Returns a sorted copy using bisection insertion search and inline frequency counting.
  @note: Non-destructive function. Reduces shift overhead on duplicate-heavy data sets.
[==============================================================================}
function MArrayHelper.BisectSorted(const oAscending: Boolean = True): MArray; overload;
var
  c: TIntegerArray;
  i, j, k, s, u, l, h, m: Integer;
  v: MType;
  f: Boolean;
begin
  s := Self.Length;
  if (s < 2) then
    Exit(Self.Cloned);
  SetLength(c, s);
  u := 0;
  for i := 0 to Result.Alloc(s) do
  begin
    v := Self[i];
    l := 0;
    h := (u - 1);
    f := False;
    while (l <= h) do
    begin
      m := ((l + h) div 2);
      if (Result[m] = v) then
      begin
        f := True;
        l := m;
        Break;
      end;
      if ((oAscending and (v < Result[m])) or ((not oAscending) and (v > Result[m]))) then
        h := (m - 1)
      else
        l := (m + 1);
    end;
    if not f then
    begin
      for j := u downto (l + 1) do
      begin
        Result[j] := Result[j - 1];
        c[j] := c[j - 1];
      end;
      Result[l] := v;
      c[l] := 1;
      Inc(u);
    end else
      Inc(c[l]);
  end;
  if (u = s) then
    Exit;
  k := s;
  for i := (u - 1) downto 0 do
    for j := 1 to c[i] do
      Result[k.Decrement] := Result[i];
end;

{==============================================================================]
  <BSort>
  @action: Sorts Self in place using binary insertion sort, locating each
           element's position via three-way comparison (Compare) and
           inserting with the RTL's dynamic-array Insert procedure.
  @note:
    - Sorts according to aAscending.
    - Not guaranteed stable.
    - Time complexity: O(n log n) comparisons via binary search; O(n²)
      overall due to per-insertion shift cost (via Insert).
[==============================================================================}
function MArrayHelper.BSort(const aAscending: Boolean = True): Integer; overload;
var
  C, i, M: Integer;
  s: MArray;
  R: TRange;
begin
  Result := Self.Size;
  if (Result < 2) then
    Exit;
  s := Self.Copy;
  SetLength(Self, 1);
  for i := 1 to (Result - 1) do
  begin
    R.Create(0, High(Self));
    while (R.start <= R.stop) do
    begin
      M := R.Pivot;
      if aAscending then
        C := Self[M].Compare(s[i])
      else
        C := s[i].Compare(Self[M]);
      case C of
        -1: R.start := (M + 1);
        1: R.stop := (M - 1);
	    0:
	    begin
          R.start := M;
          Break;
        end;
      end;
    end;
    Insert(s[i], Self, R.start);
  end;
end;

{==============================================================================]
  <BSorted>
  @action: Returns a new array containing the elements of Self sorted via
           binary insertion sort, locating each element's position via
           three-way comparison (Compare) and inserting with the RTL's
           dynamic-array Insert procedure. Self is not modified.
  @note:
    - Sorts according to aAscending.
    - Not guaranteed stable.
    - Time complexity: O(n log n) comparisons via binary search; O(n²)
      overall due to per-insertion shift cost (via Insert).
[==============================================================================}
function MArrayHelper.BSorted(const aAscending: Boolean = True): MArray; Overload;
var
  C, i, M: Integer;
  R: TRange;
begin
  if (Self.Size < 2) then
    Exit(Self.Copy);
  SetLength(Result, 1);
  Result[0] := Self[0];
  for i := 1 to High(Self) do
  begin
    R.Create(0, High(Result));
    while (R.start <= R.stop) do
    begin
      M := R.Pivot;
      if aAscending then
        C := Result[M].Compare(Self[i])
      else
        C := Self[i].Compare(Result[M]);
      case C of
        -1: R.start := (M + 1);
        1: R.stop := (M - 1);
	    0:
        begin
          R.start := M;
          Break;
        end;
      end;
    end;
    Insert(Self[i], Result, R.start);
  end;
end;

{==============================================================================]
  <BinarySubsort>
  @action: Sorts a specified inclusive index slice of the array in place using binary insertion sort.
  @note: Normalizes sStart and sStop into a range and returns 0 without sorting if out of array bounds.
         Returns the slice size (r.Size), exits early when fewer than 2 elements are in range.
		 Supports both ascending and descending order via oAscending.
[==============================================================================}
function MArrayHelper.BinarySubsort(const sStart, sStop: Integer; const oAscending: Boolean = True): Integer; overload;
var
  i, j, a, b, m: Integer;
  r: TRange;
  s: MType;
begin
  Result := 0;
  r := TRange.Construct(Min(sStart, sStop),  Max(sStart, sStop));
  if (r.start < 0) or (r.stop > High(Self)) then
    Exit;
  Result := r.Size;
  if (Result < 2) then
    Exit;
  for i := (r.start + 1) to r.stop do
  begin
    s := Self[i];
    a := r.start;
    b := i;
    while (a < b) do
    begin
      m := (a + (b - a) shr 1);
      if ((s < Self[m]) = oAscending) then
        b := m
      else
        a := (m + 1);
    end;
    for j := i downto (a + 1) do
      Self[j] := Self[j - 1];
    Self[a] := s;
  end;
end;

function MArrayHelper.BinarySubsort(const sIndexes: TRange; const oAscending: Boolean = True): Integer; overload;
begin
  Result := Self.BinarySubsort(sIndexes.start, sIndexes.stop, oAscending);
end;
{$ENDIF}
