{$IFDEF HELPERS}
function Density: Double; overload;
function LeastFreq(const null: Integer = -2147483648): Integer; overload;
function MostFreq(const null: Integer = -2147483648): Integer; overload;
function Saturated: Double; overload;

function Summa: Int64; overload;
function Summary(out sMin, sMax: Integer): Int64; overload;
function Summed: Int64; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Density>
  @action: Returns the calculated density from given arr.
  @note: None
[==============================================================================}
function TIntegerArrayHelper.Density: Double; overload;
var
  a: TIntegerArray;
  c, i, j: Integer;
  u: Boolean;
  r: TRange;
begin
  if Self.Empty then
    Exit(0.0);
  r.Create(Self[0], Self[0]);
  c := 0;
  for i := 0 to a.Alloc(Self.Size) do
  begin
    r.Absorb(Self[i]);
    u := True;
    for j := 0 to (c - 1) do
      if (a[j] = Self[i]) then
      begin
        u := False;
        Break;
      end;
    if u then
      a[c.Increase] := Self[i];
  end;
  if (r.Size = 0) then
    Result := 0
  else
    Result := (c / r.Size);
end;

{==============================================================================]
  <LeastFreq>
  @action: Returns the least frequent/common value from TIA.
  @note: Be careful with values! Try to avoid using too low or high values!
         Such as: -200,000,000 or +200,000,000. Heavy memory-usage could possibly cause crashing.
[==============================================================================}
function TIntegerArrayHelper.LeastFreq(const null: Integer = -2147483648): Integer; overload;
var
  h, x, t: Integer;
  b: TIntegerArray;
  r: TRange;
begin
  h := High(Self);
  case h.Compare(0) of
    1:
    begin
      r := Self.Bounds;
      b.Create(r.Size, 0);
      for x := 0 to h do
        Inc(b[Self[x] - r.start]);
      t := 0;
      for x := 0 to (r.stop - r.start) do
        if ((b[x] > 0) and (b[x] < b[t])) then
          t := x;
      Result := (t + r.start);
      SetLength(b, 0);
    end;
    0: Result := Self[0];
    -1: Result := null;
  end;
end;

{==============================================================================]
  <MostFreq>
  @action: Returns the most frequent/common value from arr.
  @note: Be careful with values! Try to avoid using too low or high values!
         Such as: -200,000,000 or +200,000,000. Heavy memory-usage could possibly cause crashing.
[==============================================================================}
function TIntegerArrayHelper.MostFreq(const null: Integer = -2147483648): Integer; overload;
var
  h, x, t: Integer;
  b: TIntegerArray;
  r: TRange;
begin
  h := High(Self);
  case h.Compare(0) of
    1:
    begin
      r := Self.Bounds;
      b.Create(r.Size, 0);
      for x := 0 to h do
        Inc(b[Self[x] - r.start]);
      t := 0;
      for x := 0 to (r.stop - r.start) do
        if (b[x] > b[t]) then
          t := x;
      Result := (t + r.start);
      SetLength(b, 0);
    end;
    0: Result := Self[0];
    -1: Result := null;
  end;
end;

{==============================================================================]
  <Saturated>
  @action: Returns the saturation of the integer array: fraction of the range
           covered by unique elements.
           0.0 = empty / no values, 1.0 = all possible values in range present.
  @note: None
[==============================================================================}
function TIntegerArrayHelper.Saturated: Double; overload;
var
  m: specialize TFPGMap<Integer, Boolean>;
  i: Integer;
  r: TRange;
begin
  if Self.Empty then
    Exit(0.0);
  m := specialize TFPGMap<Integer, Boolean>.Create;
  r.Create(Self[0], Self[0]);
  try
    for i := 0 to High(Self) do
    begin
      r.Absorb(Self[i]);
      if (not m.IndexOf(Self[i]) >= 0) then
        m.Add(Self[i], True);
    end;
    if (r.Size = 0) then
      Result := 0.0
    else
      Result := (m.Count / r.Size);
  finally
    m.Free;
  end;
end;

{==============================================================================]
  <Summa>
  @action: Returns the sum of all elements in the integer array.
  @note: Returns 0 for an empty array; based on 4x loop unrolling.
         Uses helper methods (Increment, Increase) with Int64 accumulation to avoid 32-bit overflow.
[==============================================================================}
function TIntegerArrayHelper.Summa: Int64; overload;
var
  i, h: Integer;
begin
  Result := 0;
  h := High(Self);
  i := -4;
  while ((i.Increment(4) + 3) <= h) do
    Result := (Result + Self[i] + Self[i + 1] + Self[i + 2] + Self[i + 3]);
  while (i <= h) do
    Result := (Result + Self[i.Increase]);
end;

{==============================================================================]
  <Summary>
  @action: Computes the sum of all elements while outputting the minimum and maximum values.
  @note: Returns 0 for an empty array;
         assigns sMin and sMax to Self[0] initially and updates via Accrete on new min/max
		 (watch for sMin/sMax assignment from Accrete return value) or Inc(Result, Self[i]) otherwise.
[==============================================================================}
function TIntegerArrayHelper.Summary(out sMin, sMax: Integer): Int64; overload;
var
  i: Integer;
begin
  if (Self.Length = 0) then
    Exit(0);
  Result := Self[0];
  sMin := Self[0];
  sMax := Self[0];
  for i := 1 to High(Self) do
    if (Self[i] < sMin) then
      sMin := Result.Accrete(Self[i])
    else if (Self[i] > sMax) then
      sMax := Result.Accrete(Self[i])
	else
	  Inc(Result, Self[i]);
end;

{==============================================================================]
  <Summed>
  @action: Returns the sum of all elements in the integer array.
  @note: Returns 0 for an empty array; uses pointer arithmetic and Int64 to avoid 32-bit overflow.
[==============================================================================}
function TIntegerArrayHelper.Summed: Int64; overload;
var
  p, e: PInteger;
begin
  Result := 0;
  if (Self.Length = 0) then
    Exit;
  p := @Self[0];
  e := (p + Self.Length);
  while (p < e) do
  begin
    Inc(Result, p^);
    Inc(p);
  end;
end;
{$ENDIF}
