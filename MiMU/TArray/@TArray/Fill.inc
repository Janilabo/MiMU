{$IFDEF HELPERS}
function Implant(const source: MArray; const sAdjustment: Integer): Integer; overload;
function Implant(const source: MArray): Integer; overload;
function Impose(const item: MType; const ID: TRange): Integer; overload;
function Impose(const item: MType; const ID: TIntegerArray): Integer; overload;
function Lade(const item: MType; const sSize: Integer = 0): Integer; overload;
function Lade(const items: MArray; const sSize: Integer = 0): Integer; overload;
function Plant(const source: MArray; const sAdjustment: Integer): Integer; overload;
function Plant(const source: MArray): Integer; overload;

function Prefit(const source: MArray): Integer; overload;
function Suffit(const source: MArray): Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Implant>
  @action: Resizes Self to `source.Length + sAdjustment` (minimum 0), then copies
           `source` into Self position-for-position, without wrapping.
  @note: If Self is larger than `source`, the remaining elements retain their
         default value. Returns High(Self) after resizing.
[==============================================================================}
function MArrayHelper.Implant(const source: MArray; const sAdjustment: Integer): Integer; overload;
var
  i: Integer;
begin
  Result := Self.Alloc(Max(0, (source.Length + sAdjustment)));
  for i := 0 to Min(High(source), Result) do
    Self[i] := source[i];
end;

{==============================================================================]
  <Implant>
  @action: Resizes Self to exactly `source.Length`, then copies every element of
           `source` into Self, position-for-position.
  @note: Overload without `sAdjustment` — Self ends up the same size as `source`,
         so no clipping or padding occurs. Returns High(Self) after resizing.
[==============================================================================}
function MArrayHelper.Implant(const source: MArray): Integer; overload;
begin
  for Result := 0 to Self.Alloc(source.Length) do
    Self[Result] := source[Result];
end;

{==============================================================================]
  <Impose>
  @action: Assigns the given item to all elements of the array within the specified index range (ID.Minimum to ID.Maximum).
  @note: Returns the size of the range (number of elements modified).
[==============================================================================}
function MArrayHelper.Impose(const item: MType; const ID: TRange): Integer; overload;
var
   i: Integer;
begin
  for i := ID.Minimum to ID.Maximum do
    Self[i] := item;
  Result := ID.Size;
end;

{==============================================================================]
  <Impose>
  @action: Assigns the given item to all elements of the array at the specific indices provided in the integer array (ID).
  @note: Returns the length of the index array (number of elements modified).
[==============================================================================}
function MArrayHelper.Impose(const item: MType; const ID: TIntegerArray): Integer; overload;
var
   i: Integer;
begin
  for i := 0 to High(ID) do
    Self[ID[i]] := item;
  Result := ID.Length;
end;

{==============================================================================]
  <Lade>
  @action: Resizes Self to sSize and fills every element with a single
           repeated item, discarding any prior contents.
  @note: Returns the resulting length (== sSize, or 0 if sSize < 0). No POD
         restriction — plain element assignment.
[==============================================================================}
function MArrayHelper.Lade(const item: MType; const sSize: Integer = 0): Integer; overload;
var
  r: Integer;
begin
  Result := Self.SetSize(Max(0, sSize));
  for r := 0 to (Result - 1) do
    Self[r] := item;
end;

{==============================================================================]
  <Lade>
  @action: Resizes Self to sSize and fills it by cycling repeatedly through
           items, discarding any prior contents. If items is shorter than
           sSize, its contents repeat; if longer, only its first sSize
           elements are used.
  @note: Returns the resulting length (== sSize, or 0 if sSize < 0). If items
         is empty, Self is resized but left at MType default values — no
         exception is raised. No POD restriction — plain element assignment.
[==============================================================================}
function MArrayHelper.Lade(const items: MArray; const sSize: Integer = 0): Integer; overload;
var
  r, l: Integer;
begin
  Result := Self.SetSize(Max(0, sSize));
  l := items.Length;
  if (l > 0) then
  for r := 0 to (Result - 1) do
    Self[r] := items[r mod l];
end;

{==============================================================================]
  <Plant>
  @action: Resizes Self to `source.Length + sAdjustment` (minimum 0), then fills
           Self by cyclically repeating `source` (wrapping via modulo) until every
           element is set.
  @note: If `source` is empty, Self is resized but left unfilled. Returns
         High(Self) after resizing.
[==============================================================================}
function MArrayHelper.Plant(const source: MArray; const sAdjustment: Integer): Integer; overload;
var
  i, s: Integer;
begin
  s := source.Length;
  Result := (Self.SetSize(Max(0, (s + sAdjustment))) - 1);
  if (s > 0) then
  for i := 0 to Result do
    Self[i] := source[i mod s];
end;

{==============================================================================]
  <Plant>
  @action: Resizes Self to exactly `source.Length`, then copies every element of
           `source` into Self, position-for-position.
  @note: Overload without `sAdjustment` — since Self ends up the same size as
         `source`, the cyclical wrap that distinguishes `Plant` from `Implant`
         never actually triggers (`i mod s` always equals `i` when Self and
         source are the same length). Returns High(Self) after resizing.
[==============================================================================}
function MArrayHelper.Plant(const source: MArray): Integer; overload;
begin
  for Result := 0 to (Self.SetSize(source.Length) - 1) do
    Self[Result] := source[Result];
end;

{==============================================================================]
  <Prefit>
  @action: Copies source into the start of Self in-place and returns the count.
  @note: Unchecked for speed; caller must ensure Self.Length >= source.Length
         and Self is already allocated. Does not resize Self.
[==============================================================================}
function MArrayHelper.Prefit(const source: MArray): Integer; overload;
var
  i: Integer;
begin
  Result := source.Length;
  for i := 0 to (Result - 1) do
    Self[i] := source[i];
end;

{==============================================================================]
  <Suffit>
  @action: Copies source into the end of Self in-place and returns the count.
  @note: Unchecked for speed; caller must ensure Self.Length >= source.Length
         and Self is already allocated. Does not resize Self.
[==============================================================================}
function MArrayHelper.Suffit(const source: MArray): Integer; overload;
var
  i, s: Integer;
begin
  s := Self.Length;
  Result := source.Length;
  for i := 1 to Result do
    Self[s - i] := source[Result - i];
end;
{$ENDIF}