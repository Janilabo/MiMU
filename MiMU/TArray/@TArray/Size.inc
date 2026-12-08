{$IFDEF HELPERS}
function Alloc(const sSize: Integer = 1): Integer; overload;
function Cize(const target: MArray): Integer; overload;
function Cized(const target: MArray): MArray; overload;
function Desize(out excess: MArray; const aSize: Integer = 0): Integer; overload;
function Desize(const aSize: Integer = 0): Integer; overload;
function Downlength(const N: UInt32 = 1): Integer; overload;
function Fit: Integer; overload;
function Fit(const aSize: Integer): Integer; overload;
function Fit(const aBounds: TRange): Integer; overload;
function Fize(const sSize: UInt32 = 1): Integer; overload;
function Footprint(const asBytes: Boolean = False): Int64; overload;
function GetLength: Integer; overload;
function GetSize: Integer; overload;
function Len: Integer; overload;
function Length: Integer; overload;
function Lengthex(const aSize: Integer = 0): Integer; overload;
function Lengthen(const newSize: UInt32): Integer; overload;
function Lengthen: Integer; overload;
function Lengthize(const toSize: UInt32): Integer; overload;
function LengthTo(const N: Integer): Integer; overload;
function Relength(const aSize: Integer = 0): Integer; overload;
function Relength(out backup: MArray; const aSize: Integer = 0): Integer; overload;
function Reshape(const aSize: Integer): MArray; overload;
function Reshape(const aSize: Integer; const null: MType): MArray; overload;
function Resize(const aChange: Integer): Integer; overload;
function Resize(const aChange: Integer; const null: MType): Integer; overload;
function Resizement(const aChange: Integer = 0): Integer; overload;
function Resizement(const aChange: Integer; const null: MType): Integer; overload;
function SetLen(const aSize: Integer = 1): Integer; overload;
function SetSize(const sSize: Integer = 1): Integer; overload;
function SetSize(const sSize: Integer; const iCreated: MType): Integer; overload;
function Size: Integer; overload;
function Size(const sSize: Integer): Integer; overload;
function Size(const sSize: Integer; const iCreated: MType): Integer; overload;
function SizeTo(const N: Integer): Integer; overload;
function Sizex(out data: MArray): Integer; overload;
function ToLength(const sSize: Integer; out old: Integer): Integer; overload;
function ToLength(const sSize: Integer = 1): Integer; overload;
function Uplength(const N: UInt32 = 1): Integer; overload;
{$ENDIF}

{$IFDEF FUNCTIONS}
function Sizen(const sSize: Integer; var A: MArray): Integer; overload;
function Sizen(const sSize: Integer; var A, B: MArray): Integer; overload;
function Sizen(const sSize: Integer; var A, B, C: MArray): Integer; overload;
function Sizen(const sSize: Integer; var A, B, C, D: MArray): Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Sizen>
  @action: Sets all given arrays to the same length (clamped to a minimum of 0).
  @note: Overloaded for 1, 2, 3, and 4 arrays. Result is the applied length.
[==============================================================================}
function Sizen(const sSize: Integer; var A: MArray): Integer; overload;
begin
  Result := Max(0, sSize);
  SetLength(A, Result);
end;

function Sizen(const sSize: Integer; var A, B: MArray): Integer; overload;
begin
  Result := Sizen(sSize, A);
  SetLength(B, Result);
end;

function Sizen(const sSize: Integer; var A, B, C: MArray): Integer; overload;
begin
  Result := Sizen(sSize, A);
  SetLength(B, Result);
  SetLength(C, Result);
end;

function Sizen(const sSize: Integer; var A, B, C, D: MArray): Integer; overload;
begin
  Result := Sizen(sSize, A);
  SetLength(B, Result);
  SetLength(C, Result);
  SetLength(D, Result);
end;

{==============================================================================]
  <Alloc>
  @action: Allocates memory for the dynamic array up to the specified size.
  @note: Clears the array if sSize <= 0. Returns the highest valid index (High),
         which is (sSize - 1), rather than the total count.
[==============================================================================}
function MArrayHelper.Alloc(const sSize: Integer = 1): Integer; overload;
begin
  Result := (Self.SetSize(sSize) - 1);
end;

{==============================================================================]
  <Cize>
  @action: Captures target's length into Self, resizing Self in place.
  @note: Mutates Self. Does not copy target's contents, only its length.
[==============================================================================}
function MArrayHelper.Cize(const target: MArray): Integer; overload;
begin
  SetLength(Self, target.Length);
  Result := Self.Length;
end;

{==============================================================================]
  <Cized>
  @action: Returns a copy of Self resized to target's length.
  @note: Non-mutating counterpart to Cize. Self is left untouched.
[==============================================================================}
function MArrayHelper.Cized(const target: MArray): MArray; overload;
begin
  Result := Self;
  SetLength(Result, target.Length);
end;

{==============================================================================]
  <Desize>
  @action: Resizes the dynamic array to the specified target size. If the array 
           shrinks, the truncated elements are captured in the 'excess' array.
           Returns the net change in length (negative for shrinkage, positive for growth).
  @note: By default, if aSize is omitted, it defaults to 0 (clearing the array). 
         If the array grows or stays the same size, the 'excess' array is not 
         populated.
[==============================================================================}
function MArrayHelper.Desize(out excess: MArray; const aSize: Integer = 0): Integer; overload;
var
  s, l: Integer;
begin
  s := Max(0, aSize);
  l := Self.Length;
  Result := (s - l);
  if (l > s) then
    excess := Self.Copy(s, -Result);
  SetLength(Self, s);
end;

{==============================================================================]
  <Desize>
  @action: Resizes the dynamic array to the specified target size and returns 
           the net change in length (negative for shrinkage, positive for growth).
  @note: By default, if aSize is omitted, it defaults to 0 (clearing the array).
         This overload quickly resizes the array without preserving discarded data.
[==============================================================================}
function MArrayHelper.Desize(const aSize: Integer = 0): Integer; overload;
var
  s: Integer;
begin
  s := Max(0, aSize);
  Result := (s - Self.Length);
  SetLength(Self, s);
end;

{==============================================================================]
  <Downlength>
  @action: Reduces the array by N elements and returns the resulting length.
  @note: Mutates Self in-place using SetLength. Uses Min() to clamp the delta, 
         ensuring the length never drops below 0 when N exceeds array size.
[==============================================================================}
function MArrayHelper.Downlength(const N: UInt32 = 1): Integer; overload;
begin
  if (N > 0) then
    SetLength(Self, (Self.Length - Min(Integer(N), Self.Length)));
  Result := Self.Length;
end;

{==============================================================================]
  <Fit>
  @action: Returns array length.
  @note: Alternative.
[==============================================================================}
function MArrayHelper.Fit: Integer; overload;
begin
  Result := ((High(Self) - Low(Self)) + 1);
end;

{==============================================================================]
  <Fit>
  @action: Resizes the array to aSize (sets length safely).
  @note: Returns the length that was set to Self. Negative sizes are clamped to 0.
[==============================================================================}
function MArrayHelper.Fit(const aSize: Integer): Integer; overload;
begin
  Result := Self.SetSize(Max(0, aSize));
end;

{==============================================================================]
  <Fit>
  @action: Resizes the array to fit within the specified range.
  @note:
    - Returns the final array length.
    - If current length is below b.start → array grows to b.start.
    - If current length is above b.stop → array shrinks to b.stop.
    - If current length is within the range → no change.
    - Negative lengths are clamped to 0.
[==============================================================================}
function MArrayHelper.Fit(const aBounds: TRange): Integer; overload;
var
  l: Integer;
  b: TRange;
begin
  l := Self.Length;
  b := aBounds.Normalize.ClampMin(0);
  if (l < b.start) then
    Result := b.start
  else
    if (l > b.stop) then
      Result := b.stop
    else
      Result := l;	
  if (Result <> l) then
    SetLength(Self, Result);
end;

{==============================================================================]
  <Fize>
  @action: Resizes Self to sSize elements and returns the signed change in
           length (sSize - old length): positive when Self grew, negative when
           it shrank, 0 when the size was already sSize.
  @note: Mutating. Growing leaves the new tail uninitialized for unmanaged
         types (zeroed for managed ones); shrinking discards the trailing
         elements. The delta is computed before the resize. sSize defaults to
         1, so a bare Fize reduces or extends Self to exactly one element.
         Compare SetSize (returns the new length) and Alloc (returns
         High(Self)).
[==============================================================================}
function MArrayHelper.Fize(const sSize: UInt32 = 1): Integer; overload;
begin
  Result := (sSize - Self.Length);
  SetLength(Self, sSize);
end;

{==============================================================================]
  <Footprint>
  @action: Returns the memory footprint or element count of the dynamic array.
  @note: Uses a 64-bit integer to guarantee overflow prevention across platforms.
         If AsBytes is True, returns the exact size of the data block in bytes 
         (Count * SizeOf(MType)). Defaults to False, returning the raw element count.
[==============================================================================}
function MArrayHelper.Footprint(const asBytes: Boolean = False): Int64; overload;
begin
  if asBytes then
    Result := (Int64(System.Length(Self)) * SizeOf(MType))
  else
    Result := System.Length(Self);
end;

{==============================================================================]
  <GetLength>
  @action: Calculates and returns the total number of elements (the length) of the array instance.
  @note: Safely handles nil (unassigned) instances by returning 0, and uses High(Self) + 1 to determine the count.
[==============================================================================}
function MArrayHelper.GetLength: Integer; overload;
begin
  if (Self = nil) then
    Exit(0); 
  Result := (High(Self) + 1);
end;

{==============================================================================]
  <GetSize>
  @action: Calculates and returns the total number of elements in the array.
  @note: Uses Assigned(Self) rather than a direct nil-equality comparison
         to guard against an unassigned array, framing the check as an
         RTL-idiomatic assignment test.
[==============================================================================}
function MArrayHelper.GetSize: Integer; overload;
begin
  if not Assigned(Self) then
    Exit(0);
  Result := System.Length(Self);
end;

{==============================================================================]
  <Len>
  @action: Calculates and returns the total number of elements in the array.
  @note: Uses IfThen to branchlessly select between 0 (nil case) and
         System.Length(Self), rather than an explicit if/Exit guard.
[==============================================================================}
function MArrayHelper.Len: Integer; overload;
begin
  Result := IfThen((Self = nil), 0, System.Length(Self));
end;

{==============================================================================]
  <Length>
  @action: Simply Result := System.Length(arr);
  @note: None.
[==============================================================================}
function MArrayHelper.Length: Integer; overload;
begin
  Result := System.Length(Self);
end;

{==============================================================================]
  <Lengthen>
  @action: Sets the array length to newSize and returns the signed change in length.
  @note: Computes newSize - Self.Length as the return value and calls SetLength(Self, newSize) only when the delta is non-zero.
[==============================================================================}
function MArrayHelper.Lengthen(const newSize: UInt32): Integer; overload;
begin
  Result := (newSize - Self.Length);
  if (Result <> 0) then
    SetLength(Self, newSize);
end;

{==============================================================================]
  <Lengthen>
  @action: Grows the array to at least 1 or double its current length and returns the length delta.
  @note: Delegates to Self.Lengthen(Max(1, Self.Length * 2)), setting an empty array to 1 and doubling non-empty arrays.
[==============================================================================}
function MArrayHelper.Lengthen: Integer; overload;
begin
  Result := Self.Lengthen(Max(1, (Self.Length * 2)));
end;

{==============================================================================]
  <Lengthex>
  @action: Sets the array to a new length and returns the previous length.
           The name combines "Length" with "ex" (meaning former/previous).
  @param aSize: Desired new length. If negative, the array is set to length 0.
                Default is 0, making the array empty and returning its former size.
  @return: The length of the array before the resize (the "ex‑length").
  @note: The operation is performed in‑place. Use IfThen to clamp negative values.
         Time complexity O(1) (only resizes, no element copying unless shrinking).
[==============================================================================}
function MArrayHelper.Lengthex(const aSize: Integer = 0): Integer; overload;
begin
  Result := Self.Length;
  SetLength(Self, IfThen((aSize > -1), aSize, 0));
end;

{==============================================================================]
  <Lengthize>
  @action: Ensures the dynamic array has the requested size by resizing it
    only when its current length differs, then returns the resulting length.
  @note: Converts UInt32 toSize to Integer Result; guard against values above
    High(Integer) if range checking is enabled or large unsigned sizes occur.
[==============================================================================}
function MArrayHelper.Lengthize(const toSize: UInt32): Integer; overload;
begin
  Result := toSize;
  if not (Self.Length = Result) then
    SetLength(Self, Result);
end;

{==============================================================================]
  <LengthTo>
  @action: Resizes the array to exactly N elements. Automatically handles 
           truncation if N is smaller than the current length, or explicitly 
           initializes new elements to their default value if N is larger.
  @note: Guarantees N is at least 0. Returns the newly established length of 
         the array.
[==============================================================================}
function MArrayHelper.LengthTo(const N: Integer): Integer; overload;
var
  i: Integer;
begin
  Result := Max(N, 0);
  for i := Self.Length to Self.Alloc(Result) do
    Self[i] := Default(MType);
end;

{==============================================================================]
  <Relength>
  @action: Resizes the dynamic array to the specified size and returns the 
           difference (delta) between the new length and the original length.
  @note: A positive return value indicates the array grew, while a negative 
         value indicates it shrank. Negative input for aSize is safely 
         clamped to 0. Defaults to 0 if no size is provided.
[==============================================================================}
function MArrayHelper.Relength(const aSize: Integer = 0): Integer; overload;
begin
  Result := Self.Length;
  SetLength(Self, Max(0, aSize));
  Result := (Self.Length - Result);
end;

{==============================================================================]
  <Relength>
  @action: Creates a complete copy of the current array into the 'backup' 
           parameter, then resizes the array to the specified size. Returns 
           the difference (delta) between the new and original lengths.
  @note: By default, if aSize is omitted, it defaults to 0 (clearing the array).
         The 'backup' parameter will hold the exact state of the entire array 
         prior to the resize operation.
[==============================================================================}
function MArrayHelper.Relength(out backup: MArray; const aSize: Integer = 0): Integer; overload;
begin
  backup := Self.Clone;
  Result := Self.Relength(aSize);
end;

{==============================================================================]
  <Reshape>
  @action: Creates and returns a copy of the array resized to a new length.
  @note: Non-mutating operation. Copies existing elements up to the smaller of 
         the current length or aSize. If expanded, new trailing slots remain 
         uninitialized (default-initialized by runtime).
[==============================================================================}
function MArrayHelper.Reshape(const aSize: Integer): MArray; overload;
var
  i: Integer;
begin
  SetLength(Result, aSize);
  for i := 0 to (Min(Self.Length, aSize) - 1) do
    Result[i] := Self[i];
end;

{==============================================================================]
  <Reshape>
  @action: Creates and returns a copy of the array resized to a new length, 
           filling any new slots with a specified default value.
  @note: Non-mutating operation. Copies existing elements up to the smaller of 
         the current length or aSize. If expanded, any new trailing slots are 
         explicitly populated with the null/default value.
[==============================================================================}
function MArrayHelper.Reshape(const aSize: Integer; const null: MType): MArray; overload;
var
  i, l: Integer;
begin
  l := Self.Length;
  SetLength(Result, aSize);
  for i := 0 to (Min(l, aSize) - 1) do
    Result[i] := Self[i];
  for i := l to (aSize - 1) do
    Result[i] := null;
end;

{==============================================================================]
  <Resize>
  @action: Updates's arr length with aChange.
  @note: aChange > 0 => Result will give how many elements were added
         aChange < 0 => Result will give how many elements got deleted (it will be negative value!)
         aChange = 0 => Returns 0.
[==============================================================================}
function MArrayHelper.Resize(const aChange: Integer): Integer; overload;
var
  l: Integer;
begin
  l := Self.Length;
  SetLength(Self, (l + aChange));
  Result := (Self.Size - l);
end;

{==============================================================================]
  <Resize>
  @action: Updates's arr length with aChange.
  @note: aChange > 0 => Result will give how many elements were added
         aChange < 0 => Result will give how many elements got deleted (it will be negative value!)
         aChange = 0 => Returns 0.
         Supports null for filling created indexes.
[==============================================================================}
function MArrayHelper.Resize(const aChange: Integer; const null: MType): Integer; overload;
var
  i, l: Integer;
begin
  l := Self.Length;
  SetLength(Self, (l + aChange));
  Result := (Self.Size - l);
  for i := 0 to (Result - 1) do
    Self[l + i] := null;
end;

{==============================================================================]
  <Resizement>
  @action: Resizes the array by a signed amount (positive = grow, negative = shrink,
           zero = no change). Returns the new length with overflow protection.
  @note: Uses a case statement based on the sign of aChange.
         - If aChange = 0: returns current length without modification.
         - If aChange > 0: sets new length = old + aChange, clamped to MaxInt
           (2,147,483,647) to prevent overflow during addition.
         - If aChange < 0: sets new length = Max(0, old + aChange) (never below 0).
         The operation is in‑place. This overload does not initialize new elements.
[==============================================================================}
function MArrayHelper.Resizement(const aChange: Integer = 0): Integer; overload;
begin
  case aChange.Compare(0) of
    0: Result := Self.Length;
    1: Result := Self.SetSize(Min(MaxInt, (Int64(Self.Length) + aChange)));
    -1: Result := Self.SetSize(Max(0, (Self.Length + aChange)));
  end;
end;

{==============================================================================]
  <Resizement>
  @action: Resizes the array by a signed amount. If growing, fills the new
           elements with a specified value. If shrinking, simply truncates.
  @param aChange: Positive = grow by that many, negative = shrink by that many,
                  zero = no change.
  @param null: Value to assign to any newly created elements (when growing).
  @return: New length of the array after resizing.
  @note: In‑place operation. Uses the integer‑only Resizement overload for the
         actual resize, then fills new positions. The parameter name 'null' is
         appropriate for pointer/reference types; for value types consider
         'defaultValue' or 'fillValue'.
[==============================================================================}
function MArrayHelper.Resizement(const aChange: Integer; const null: MType): Integer; overload;
var
  l, i: Integer;
begin
  if (aChange = 0) then
    Exit(Self.Length);
  if (aChange > 0) then
  begin
    l := Self.Length;
    Result := Self.Resizement(aChange);
	if (Result > l) then
	for i := l to (Result - 1) do
      Self[i] := null;
  end else
    Result := Self.Resizement(aChange);
end;

{==============================================================================]
  <SetLen>
  @action: Changes the length of the dynamic array. Returns the original length
           of the array before the resizing operation.
  @note: If aSize is a negative number, the array will be cleared (set to 0).
         The parameter defaults to 1 if omitted.
[==============================================================================}
function MArrayHelper.SetLen(const aSize: Integer = 1): Integer; overload;
begin
  Result := Self.Length;
  if (aSize > -1) then
    SetLength(Self, aSize)
  else
    SetLength(Self, 0);
end;

{==============================================================================]
  <SetSize>
  @action: Resizes the dynamic array to the specified number of elements.
  @note: If sSize is 0 or negative, the array is cleared. Existing data is 
         preserved if the array is expanded. Uses Math unit for Max().
		 By default sets size as 1!
[==============================================================================}
function MArrayHelper.SetSize(const sSize: Integer = 1): Integer; overload;
begin
  SetLength(Self, Max(0, sSize));
  Result := Self.Length;
end;

{==============================================================================]
  <SetSize>
  @action: Resizes the array and initializes any newly created elements.
  @note: If the array grows, indices from the old length to the new length 
         are populated with iCreated. If it shrinks, no initialization occurs.
[==============================================================================}
function MArrayHelper.SetSize(const sSize: Integer; const iCreated: MType): Integer; overload;
var
  i, l: Integer;
begin
  l := Self.Length;
  SetLength(Self, Max(0, sSize));
  Result := Self.Length;
  for i := l to (Result - 1) do
    Self[i] := iCreated;
end;

{==============================================================================]
  <Size>
  @action: Returns array length.
  @note: Simply Result := Length(arr);
[==============================================================================}
function MArrayHelper.Size: Integer; overload;
begin
  Result := ((High(Self) - Low(Self)) + 1);
end;

{==============================================================================]
  <Size>
  @action: Resizes the dynamic array to the specified length.
  @note: If the new size is smaller than the current size, elements at the end 
         are truncated. If sSize is negative, the array is cleared (size 0).
  @return: Returns the new size of the array (guaranteed to be >= 0).
[==============================================================================}
function MArrayHelper.Size(const sSize: Integer): Integer; overload;
begin
  Result := Self.SetSize(sSize);
end;

{==============================================================================]
  <Size>
  @action: Resizes the dynamic array and initializes any newly added elements.
  @note: If the array expands, all new elements between the old length and the 
         new length are populated with the provided `iCreated` value. 
         Truncates elements if the new size is smaller.
  @return: Returns the new size of the array (guaranteed to be >= 0).
[==============================================================================}
function MArrayHelper.Size(const sSize: Integer; const iCreated: MType): Integer; overload;
var
  i, l: Integer;
begin
  l := Self.Length;
  Result := Self.SetSize(sSize);
  for i := l to (Result - 1) do
    Self[i] := iCreated;
end;

{==============================================================================]
  <SizeTo>
  @action: Resizes the array to contain exactly N elements. Truncates trailing 
           elements if N is smaller than the current length, or pads the array 
           with default values if N is larger.
  @note: Guarantees N is at least 0. Returns the newly established length of 
         the array.
[==============================================================================}
function MArrayHelper.SizeTo(const N: Integer): Integer; overload;
begin
  Result := Max(N, 0);
  if (Result < Self.Length) then
    System.Delete(Self, Result, (Self.Length - Result))
  else
  while (Self.Length < Result) do
    System.Insert(Default(MType), Self, Self.Length);
end;

{==============================================================================]
  <Sizex>
  @action: Duplicates the current array into the 'data' parameter and returns the element count.
  @note: Safely handles nil (unassigned) instances by clearing 'data' and returning 0. 
         Otherwise, allocates matching memory for 'data' and copies elements via a loop.
[==============================================================================}
function MArrayHelper.Sizex(out data: MArray): Integer; overload;
var
  i: Integer;
begin
  if (Self = nil) then
    Exit(data.Empten);
  Result := data.SetSize(Self.Length);
  for i := 0 to (Result - 1) do
    data[i] := Self[i];
end;

{==============================================================================]
  <ToLength>
  @action: Resizes the dynamic array to the specified length and outputs the 
           previous array length to old variable.
  @return: Returns the new size of the array (guaranteed to be >= 0).
[==============================================================================}
function MArrayHelper.ToLength(const sSize: Integer; out old: Integer): Integer; overload;
begin
  old := Self.Length;
  Result := Max(0, sSize);
  SetLength(Self, Result);
end;

{==============================================================================]
  <ToLength>
  @action: Resizes the dynamic array to the specified length (defaults to 1).
  @return: Returns the new size of the array (guaranteed to be >= 0).
[==============================================================================}
function MArrayHelper.ToLength(const sSize: Integer = 1): Integer; overload;
var
  o: Integer;
begin
  Result := Self.ToLength(sSize, o);
end;

{==============================================================================]
  <Uplength>
  @action: Expands the array by N elements and returns the resulting length.
  @note: Mutates Self in-place using SetLength. If N is 0, the array size 
         remains unchanged. Existing elements are preserved.
[==============================================================================}
function MArrayHelper.Uplength(const N: UInt32 = 1): Integer; overload;
begin
  if (N > 0) then
    SetLength(Self, (Self.Length + N));
  Result := Self.Length;
end;
{$ENDIF}
