{$IFDEF HELPERS}
function Barter(var target: MArray): MArray; overload;
function Exch(const aIndex, bIndex: Integer): Boolean; overload;
function Exchange(const aIndex, bIndex: Integer): Boolean; overload;
function Exchange(var b: MArray): Integer; overload;
function Exchange(const swaps: TConnectionArray): MArray; overload;
function Exchanges(const target: MArray): TConnectionArray; overload;
function Movement(const moves: TConnectionArray): MArray; overload;
function Movements(const target: MArray): TConnectionArray; overload;
function Reloc(const oldIndex, newIndex: Integer): MType; overload;
function Relocate(const oldIndex, newIndex: Integer): Boolean; overload;
function Repos(const oldIndex, newIndex: Integer): MType; overload;
function Reposition(const oldIndex, newIndex: Integer): Boolean; overload;
function Svvap(var target: MArray): MArray; overload;
function Swapped(var target: MArray): Integer; overload;
procedure Switch(const a, b: Integer); overload;
function Trade(var b: MArray): Integer; overload;
function Interchange(const A, B: Integer): Boolean; overload;
function Troak(var target: MArray): MArray; overload;

function Leftate(const k: Integer = 1): Boolean; overload;
function Rightate(const k: Integer = 1): Boolean; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Barter>
  @action: Swaps references between Self and target directly while returning a cloned snapshot of the original Self state.
  @note: Efficiently exchanges internal references between Self and target without copying buffers, isolating only the returned Result.
[==============================================================================}
function MArrayHelper.Barter(var target: MArray): MArray; overload;
var
  s: MArray;
begin
  Result := Self.Cloned;
  s := Self;
  Self := target;
  target := s;
end;

{==============================================================================]
  <Exch>
  @action: Fast version of Exchange().
  @note: Unsafe, no checking.
[==============================================================================}
function MArrayHelper.Exch(const aIndex, bIndex: Integer): Boolean; overload;
var
  c: MType;
begin
  Result := (Self[aIndex] <> Self[bIndex]);
  c := Self[aIndex];
  Self[aIndex] := Self[bIndex];
  Self[bIndex] := c;
end;

{==============================================================================]
  <Exchange>
  @action: Swap items aIndex and bIndex in array arr.
  @note: Returns true with success.
[==============================================================================}
function MArrayHelper.Exchange(const aIndex, bIndex: Integer): Boolean; overload;
var
  c: MType;
  h: Integer;
begin
  h := High(Self);
  Result := ((h > 0) and (aIndex <> bIndex) and InRange(aIndex, 0, h) and InRange(bIndex, 0, h) and (Self[aIndex] <> Self[bIndex]));
  if Result then
  begin
    c := Self[aIndex];
    Self[aIndex] := Self[bIndex];
    Self[bIndex] := c;
  end;
end;

{==============================================================================]
  <Exchange>
  @action: Swaps array arr and array b.
  @note: arr will be b and b will be arr.
[==============================================================================}
function MArrayHelper.Exchange(var b: MArray): Integer; overload;
var
  a: MArray;
begin
  Result := (Self.Size + b.Size);
  if (Result = 0) then
    Exit;
  a := Self.Dupe;
  Self := b.Dupe;
  b := a.Dupe;
  SetLength(a, 0);
end;

{==============================================================================]
  <Exchange>
  @action: Applies a sequence of swaps (from <arr.Exchanges>) to the current
           array (Self), producing a new array reflecting all swaps performed.
  @note: - Each swap exchanges two indices (id1,id2).
         - The input swap list must be compatible with the array length.
         - Commonly used to replay sorting animations or verify transformations.
[==============================================================================}
function MArrayHelper.Exchange(const swaps: TConnectionArray): MArray; overload;
var
  i: Integer;
begin
  Result := Self.Copy;
  for i := 0 to High(swaps) do
    Swap(Result[swaps[i].id1], Result[swaps[i].id2]);
end;

{==============================================================================]
  <Exchanges>
  @action: Generates a sequence of adjacent swaps (id1,id2) required to
           transform the current array (Self) into the target array.
           Each swap exchanges two neighboring elements.
  @note: - Returns an array of TConnection records (id1,id2 swapped).
         - The swaps are replayable with <arr.Exchange>.
         - Ideal for sorting visualizations or swap-based replay systems.
         - All swaps are adjacent, producing stable step-by-step transitions.
[==============================================================================}
function MArrayHelper.Exchanges(const target: MArray): TConnectionArray; overload;
var
  i, j: Integer;
  s: MArray;
begin
  s := Self.Copy;
  SetLength(Result, 0);
  for i := 0 to High(target) do
  begin
    for j := i to High(s) do
      if (s[j] = target[i]) then
        Break;
    while (j > i) do
    begin
      SetLength(Result, (System.Length(Result) + 1));
      Result[High(Result)].Create((j - 1), j);
      s[j] := s[j - 1];
      s[j.Decrement] := target[i];
    end;
  end;
end;

{==============================================================================]
  <Movement>
  @action: Applies a sequence of movements (from <arr.Movements>) to the
           current array (Self), returning the resulting array.
  @note: - Each movement shifts elements between indices, not just swapping.
         - Movements preserve the array’s relative ordering behavior.
         - The input move set is assumed valid for the given array.
[==============================================================================}
function MArrayHelper.Movement(const moves: TConnectionArray): MArray; overload;
var
  t: MType;
  i, j, c: Integer;
begin
  Result := Self.Copy;
  for i := 0 to High(moves) do
  begin
    c := moves[i].id1.Compare(moves[i].id2);
    if (c = 0) then
      Continue;
    t := Result[moves[i].id1];
    case c of
      -1:
      for j := moves[i].id1 to (moves[i].id2 - 1) do
        Result[j] := Result[j + 1];
      1:
      for j := moves[i].id1 downto (moves[i].id2 + 1) do
        Result[j] := Result[j - 1];
    end;
    Result[moves[i].id2] := t;
  end;
end;

{==============================================================================]
  <Movements>
  @action: Generates a list of element movements required to transform the
           current array (Self) into the target array. Each movement represents
           relocating an element from one index to another, shifting intervening
           elements accordingly (like insertion).
  @note: - Returns an array of TConnection records (id1 = from, id2 = to).
         - The operations are positional (preserve relative order of others).
         - Can be reversed/applied using <arr.Movement>.
         - Useful for visualizing "element movement" sorting.
[==============================================================================}
function MArrayHelper.Movements(const target: MArray): TConnectionArray; overload;
var
  t: MType;
  i, j, k: Integer;
  s: MArray;
begin
  s := Self.Copy;
  SetLength(Result, 0);
  for i := 0 to High(target) do
  begin
    for j := i to High(s) do
      if (s[j] = target[i]) then
        Break;
    if (j <> i) then
    begin
      SetLength(Result, (System.Length(Result) + 1));
      Result[High(Result)].Create(j, i);
      t := s[j];
      case (j > i) of
        True:
        for k := j downto (i + 1) do
          s[k] := s[k - 1];
        False:
        for k := j to (i - 1) do
          s[k] := s[k + 1];
      end;
      s[i] := t;
    end;
  end;
end;

{==============================================================================]
  <Reloc>
  @action: Moves the element at oldIndex to newIndex and returns that element.
  @note: Assumes valid indices within Self; shifts elements via adjacent Swap
         calls and leaves Result holding the moved value.
[==============================================================================}
function MArrayHelper.Reloc(const oldIndex, newIndex: Integer): MType; overload;
var
  i: Integer;
begin
  Result := Self[oldIndex];
  if (oldIndex < newIndex) then
    for i := oldIndex to (newIndex - 1) do
      Swap(Self[i], Self[i + 1])
  else if (oldIndex > newIndex) then
    for i := oldIndex downto (newIndex + 1) do
      Swap(Self[i], Self[i - 1]);
end;

{==============================================================================]
  <Relocate>
  @action: Moves item from oldIndex to newIndex in the array.
  @note: Returns true on success after bounds and index checks; shifts items
         in-place via adjacent Swap calls.
[==============================================================================}
function MArrayHelper.Relocate(const oldIndex, newIndex: Integer): Boolean; overload;
var
  h, i: Integer;
begin
  h := High(Self);
  Result := ((h > 0) and (oldIndex <> newIndex) and InRange(oldIndex, 0, h) and InRange(newIndex, 0, h));
  if Result then
  case (oldIndex < newIndex) of
    True:
    for i := oldIndex to (newIndex - 1) do
      Swap(Self[i], Self[i + 1]);
	False:
    for i := oldIndex downto (newIndex + 1) do
      Swap(Self[i], Self[i - 1]);
  end;
end;

{==============================================================================]
  <Repos>
  @action: Moves the element at oldIndex to newIndex and returns that element.
  @note: Assumes oldIndex and newIndex are valid indices within Self; shifts
         intervening elements to close the gap and places the moved item at
         newIndex.
[==============================================================================}
function MArrayHelper.Repos(const oldIndex, newIndex: Integer): MType; overload;
var
  i: Integer;
begin
  Result := Self[oldIndex];
  case (oldIndex > newIndex) of
    False:
    for i := oldIndex to (newIndex - 1) do
      Self[i] := Self[i + 1];
	True:
    for i := oldIndex downto (newIndex + 1) do
      Self[i] := Self[i - 1];
  end;
  Self[newIndex] := Result;
end;

{==============================================================================]
  <Reposition>
  @action: Moves item from oldIndex to newIndex in array arr.
  @note: Returns true with success.
[==============================================================================}
function MArrayHelper.Reposition(const oldIndex, newIndex: Integer): Boolean; overload;
var
  s: MType;
  h, i: Integer;
begin
  h := High(Self);
  Result := ((h > 0) and (oldIndex <> newIndex) and InRange(oldIndex, 0, h) and InRange(newIndex, 0, h));
  if Result then
  begin
    s := Self[oldIndex];
    case (oldIndex > newIndex) of
      True:
      for i := oldIndex downto (newIndex + 1) do
        Self[i] := Self[i - 1];
      False:
      for i := oldIndex to (newIndex - 1) do
        Self[i] := Self[i + 1];
    end;
    Self[newIndex] := s;
  end;
end;

{==============================================================================]
  <Svvap>
  @action: Mutually exchanges the underlying data pointers of Self and Target, 
           then returns a shallow copy reference to the original Self array.
  @note: High-performance O(1) pointer-swap operation. Safely bypasses 
         execution if an array attempts to swap with itself, ensuring complete 
         protection against identity aliasing across both Delphi and FPC.
[==============================================================================}
function MArrayHelper.Svvap(var target: MArray): MArray; overload;
begin
  if (@Self = @target) then
    Exit(Self);
  Result := Self;
  Self := target;
  target := Result;
end;

{==============================================================================]
  <Swapped>
  @action: Swaps the contents of this array with the given target array.
  @note: The swap is O(1) because dynamic arrays are reference-counted.
         Returns Length(Self) + Length(target) after the swap.
[==============================================================================}
function MArrayHelper.Swapped(var target: MArray): Integer; overload;
var
  t: MArray;
begin
  t := Self;
  Self := target;
  target := t;
  Result := (Self.Size + target.Size);
end;

{==============================================================================]
  <Switch>
  @action: Swaps the elements of Self at indexes a and b.
  @note: Mutates Self in place. Unsafe for efficiency: a and b are not bounds-checked;
         callers must ensure both indexes are valid (0..High(Self)),
		 as out-of-range values will raise a range-check error or, with range checking disabled, silently corrupt memory
[==============================================================================}
procedure MArrayHelper.Switch(const a, b: Integer); overload;
var
  s: MType;
begin
  s := Self[a];
  Self[a] := Self[b];
  Self[b] := s;
end;

{==============================================================================]
  <Trade>
  @action: Swaps array arr and array b.
  @note: arr will be b and b will be arr.
[==============================================================================}
function MArrayHelper.Trade(var b: MArray): Integer; overload;
var
  a: MArray;
begin
  Result := (Self.Size + b.Size);
  if (Result > 0) then
  begin
    a := Self.Copy;
    Self := b.Copy;
    b := a.Copy;
    SetLength(a, 0);
  end;
end;

{==============================================================================]
  <Interchange>
  @action: Swaps the elements at indices A and B in place and returns True
           if the exchange succeeded.
  @note: Returns False without modifying the array if A = B, the array is
         empty, or either index is out of [0, Length - 1] bounds. Uses a
         temporary trailing slot (SetLength to Length + 1, then back to
         Length) to perform the swap, which may trigger reallocation.
[==============================================================================}
function MArrayHelper.Interchange(const A, B: Integer): Boolean; overload;
var
  l: Integer;
begin
  if (A = B) then
    Exit(False);
  l := Self.Length;
  Result := ((l > 0) and (A > - 1) and (A < l) and (B > -1) and (B < l));
  if not Result then
    Exit;
  SetLength(Self, (l + 1));
  Self[l] := Self[A];
  Self[A] := Self[B];
  Self[B] := Self[l];
  SetLength(Self, l);
end;

{==============================================================================]
  <Troak>
  @action: Swaps data between Self and target using deep clones, returning a cloned copy of the original Self state.
  @note: Ensures complete memory isolation across all three references (Self, target, and Result) via explicit cloning.
[==============================================================================}
function MArrayHelper.Troak(var target: MArray): MArray; overload;
begin
  Result := Self.Cloned;
  Self := target.Cloned;
  target := Result.Cloned;
end;

{==============================================================================]
  <Leftate>
  @action: Rotates the array left in-place by k positions, so the element at
           index k becomes the first element and the first k elements wrap to the end.
  @note: Uses the three-reversal method (no extra memory). Negative k is normalized
         into range. Returns True only if the array was actually rotated; False if it
         has fewer than 2 elements or k is a multiple of the length.
[==============================================================================}
function MArrayHelper.Leftate(const k: Integer = 1): Boolean; overload;
var
  s, r: Integer;
begin
  s := Self.Length;
  if (s < 2) then
    Exit(False);
  r := (k mod s);
  if (r < 0) then
    r := (r + s);
  if (r = 0) then
    Exit(False);
  Self.Reversex(0, (r - 1));
  Self.Reversex(r, (s - 1));
  Self.Reversex(0, (s - 1));
  Result := True;
end;

{==============================================================================]
  <Rightate>
  @action: Rotates the array right in-place by k positions, so the last k elements
           wrap to the front.
  @note: Uses the three-reversal method (no extra memory). Negative k is normalized
         into range. Returns True only if the array was actually rotated; False if it
         has fewer than 2 elements or k is a multiple of the length.
[==============================================================================}
function MArrayHelper.Rightate(const k: Integer = 1): Boolean; overload;
var
  s, r: Integer;
begin
  s := Self.Length;
  if (s < 2) then
    Exit(False);
  r := (k mod s);
  if (r < 0) then
    r := (r + s);
  if (r = 0) then
    Exit(False);
  Self.Reversex(0, (s - 1));
  Self.Reversex(0, (r - 1));
  Self.Reversex(r, (s - 1));
  Result := True;
end;
{$ENDIF}
