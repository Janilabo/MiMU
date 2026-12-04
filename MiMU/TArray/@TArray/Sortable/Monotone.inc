{$IFDEF HELPERS}
function Ascan(var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
function Ascandice(const sIndices: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
function Ascandice(const sIndices: TIntegerArray; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
function Ascandice(const sIndices: TRange; const strictly: Boolean = False): TIntegerArray; overload;
function Ascandice(const sIndices: TRange; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;

function Descan(var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
function Descandice(const sIndices: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
function Descandice(const sIndices: TIntegerArray; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
function Descandice(const sIndices: TRange; const strictly: Boolean = False): TIntegerArray; overload;
function Descandice(const sIndices: TRange; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;

function Ascendary(var filtered: MArray; const strictly: Boolean = False): MArray; overload;
function Descendary(var filtered: MArray; const strictly: Boolean = False): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Ascan>
  @action: Returns indices forming an ascending (or non-decreasing when strictly is False) subsequence of element values in Self and collects rejected indices in failure.
  @note: Keeps index 0 (when Self is non-empty) and subsequent indices whose Self values are greater than (strictly = True) or greater than or equal to (strictly = False) the last kept element;
         rejected indices go to failure, and both arrays are trimmed to exact lengths.
[==============================================================================}
function MArrayHelper.Ascan(var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r, s: Integer;
begin
  s := Result.SetSize(Self.Length);
  if (failure.Length <> s) then
    SetLength(failure, s);
  if (s = 0) then
    Exit;
  Result[0] := 0;
  r := 0;
  case strictly of
    False:
    for i := 1 to High(Self) do
      if (Self[i] >= Self[Result[r]]) then
        Result[r.Increment] := i
      else
        failure[i - (r + 1)] := i;
    True:
    for i := 1 to High(Self) do
      if (Self[i] > Self[Result[r]]) then
        Result[r.Increment] := i
      else
        failure[i - (r + 1)] := i;
  end;
  SetLength(Result, (r + 1));
  SetLength(failure, (s - Result.Length));
end;

{==============================================================================]
  <Ascandice>
  @action: Returns an ascending (or non-decreasing when strictly is False) subsequence of indices from sIndices based on element values in Self.
  @note: Keeps the first index (when non-empty) and subsequent indices with Self values greater than (strictly = True) or greater than or equal to (strictly = False) the last kept value.
[==============================================================================}
function MArrayHelper.Ascandice(const sIndices: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (Result.SetSize(sIndices.Length) = 0) then
    Exit;
  Result[0] := sIndices[0];
  r := 0;
  case strictly of
    False:
    for i := 1 to High(Result) do
      if (Self[sIndices[i]] >= Self[Result[r]]) then
        Result[r.Increment] := sIndices[i];
    True:
    for i := 1 to High(Result) do
      if (Self[sIndices[i]] > Self[Result[r]]) then
        Result[r.Increment] := sIndices[i];
  end;
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <Ascandice>
  @action: Returns an ascending (or non-decreasing when strictly is False) subsequence of indices from sIndices and collects rejected indices in failure.
  @note: Indices failing the greater-than (strictly = True) or greater-than-or-equal (strictly = False) bound are placed in failure; Result and failure are trimmed to exact lengths.
[==============================================================================}
function MArrayHelper.Ascandice(const sIndices: TIntegerArray; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r, l: Integer;
begin
  l := sIndices.Length;
  if (failure.Length <> l) then
    SetLength(failure, l);
  if (Result.SetSize(l) = 0) then
    Exit;
  Result[0] := sIndices[0];
  r := 0;
  case strictly of
    False:
    for i := 1 to (l - 1) do
      if (Self[sIndices[i]] >= Self[Result[r]]) then
        Result[r.Increment] := sIndices[i]
      else
        failure[i - (r + 1)] := sIndices[i];
    True:
    for i := 1 to (l - 1) do
      if (Self[sIndices[i]] > Self[Result[r]]) then
        Result[r.Increment] := sIndices[i]
      else
        failure[i - (r + 1)] := sIndices[i];
  end;
  SetLength(Result, (r + 1));
  SetLength(failure, (l - Result.Length));
end;

{==============================================================================]
  <Ascandice>
  @action: Returns an ascending (or non-decreasing when strictly is False) subsequence of indices over TRange sIndices based on element values in Self.
  @note: Scans upward or downward depending on sIndices bounds; uses > when strictly is True and >= when False; assumes sIndices.Size is greater than 0.
[==============================================================================}
function MArrayHelper.Ascandice(const sIndices: TRange; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r: Integer;
begin
  SetLength(Result, sIndices.Size);
  Result[0] := sIndices.start;
  r := 0;
  case (sIndices.start > sIndices.stop) of
    False:
    case strictly of
      False:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] >= Self[Result[r]]) then
          Result[r.Increment] := i;
      True:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] > Self[Result[r]]) then
          Result[r.Increment] := i;
    end;
    True:
    case strictly of
      False:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] >= Self[Result[r]]) then
          Result[r.Increment] := i;
      True:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] > Self[Result[r]]) then
          Result[r.Increment] := i;
    end;
  end;
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <Ascandice>
  @action: Returns an ascending (or non-decreasing when strictly is False) subsequence of indices over TRange sIndices and collects rejected indices in failure.
  @note: Supports ascending and descending TRange directions with strict (>) or non-strict (>=) bounds; assumes sIndices.Size is greater than 0.
[==============================================================================}
function MArrayHelper.Ascandice(const sIndices: TRange; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r, f, s: Integer;
begin
  s := Result.SetSize(sIndices.Size);
  if (failure.Length <> s) then
    SetLength(failure, s);
  Result[0] := sIndices.start;
  r := 0;
  f := 0;
  case (sIndices.start > sIndices.stop) of
    False:
    case strictly of
      False:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] >= Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;
      True:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] > Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;	  
    end;
    True:
    case strictly of
      False:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] >= Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;
      True:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] > Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;
    end;
  end;
  SetLength(Result, (r + 1));
  SetLength(failure, f);
end;

{==============================================================================]
  <Descan>
  @action: Returns indices forming a descending (or non-increasing when strictly is False) subsequence of element values in Self and collects rejected indices in failure.
  @note: Keeps index 0 (when Self is non-empty) and subsequent indices whose Self values are less than (strictly = True) or less than or equal to (strictly = False) the last kept element;
         rejected indices go to failure, and both arrays are trimmed to exact lengths.
[==============================================================================}
function MArrayHelper.Descan(var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r, s: Integer;
begin
  s := Result.SetSize(Self.Length);
  if (failure.Length <> s) then
    SetLength(failure, s);
  if (s = 0) then
    Exit;
  SetLength(failure, (s - 1));
  Result[0] := 0;
  r := 0;
  case strictly of
    False:
    for i := 1 to High(Self) do
      if (Self[i] <= Self[Result[r]]) then
        Result[r.Increment] := i
      else
        failure[i - (r + 1)] := i;
    True:
    for i := 1 to High(Self) do
      if (Self[i] < Self[Result[r]]) then
        Result[r.Increment] := i
      else
        failure[i - (r + 1)] := i;
  end;
  SetLength(Result, (r + 1));
  SetLength(failure, (s - Result.Length));
end;

{==============================================================================]
  <Descandice>
  @action: Returns a descending (or non-increasing when strictly is False) subsequence of indices from sIndices based on element values in Self.
  @note: Keeps the first index (when non-empty) and subsequent indices with Self values less than (strictly = True) or less than or equal to (strictly = False) the last kept value.
[==============================================================================}
function MArrayHelper.Descandice(const sIndices: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r: Integer;
begin
  if (Result.SetSize(sIndices.Length) = 0) then
    Exit;
  Result[0] := sIndices[0];
  r := 0;
  case strictly of
    False:
    for i := 1 to High(sIndices) do
      if (Self[sIndices[i]] <= Self[Result[r]]) then
        Result[r.Increment] := sIndices[i];
    True:
    for i := 1 to High(sIndices) do
      if (Self[sIndices[i]] < Self[Result[r]]) then
        Result[r.Increment] := sIndices[i];
  end;
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <Descandice>
  @action: Returns a descending (or non-increasing when strictly is False) subsequence of indices from sIndices and collects rejected indices in failure.
  @note: Indices failing the less-than (strictly = True) or less-than-or-equal (strictly = False) bound are placed in failure; Result and failure are trimmed to exact lengths.
[==============================================================================}
function MArrayHelper.Descandice(const sIndices: TIntegerArray; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r, l: Integer;
begin
  l := sIndices.Length;
  if (failure.Length <> l) then
    SetLength(failure, l);
  if (Result.SetSize(l) = 0) then
    Exit;
  Result[0] := sIndices[0];
  r := 0;
  case strictly of
    False:
    for i := 1 to (l - 1) do
      if (Self[sIndices[i]] <= Self[Result[r]]) then
        Result[r.Increment] := sIndices[i]
      else
        failure[i - (r + 1)] := sIndices[i];
    True:
    for i := 1 to (l - 1) do
      if (Self[sIndices[i]] < Self[Result[r]]) then
        Result[r.Increment] := sIndices[i]
      else
        failure[i - (r + 1)] := sIndices[i];
  end;
  SetLength(Result, (r + 1));
  SetLength(failure, (sIndices.Length - Result.Length));
end;

{==============================================================================]
  <Descandice>
  @action: Returns a descending (or non-increasing when strictly is False) subsequence of indices over TRange sIndices based on element values in Self.
  @note: Scans upward or downward depending on sIndices bounds; uses < when strictly is True and <= when False; assumes sIndices.Size is greater than 0.
[==============================================================================}
function MArrayHelper.Descandice(const sIndices: TRange; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r: Integer;
begin
  SetLength(Result, sIndices.Size);
  Result[0] := sIndices.start;
  r := 0;
  case (sIndices.start > sIndices.stop) of
    False:
    case strictly of
      False:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] <= Self[Result[r]]) then
          Result[r.Increment] := i;
      True:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] < Self[Result[r]]) then
          Result[r.Increment] := i;
    end;
    True:
    case strictly of
      False:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] <= Self[Result[r]]) then
          Result[r.Increment] := i;
      True:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] < Self[Result[r]]) then
          Result[r.Increment] := i;
    end;
  end;
  SetLength(Result, (r + 1));
end;

{==============================================================================]
  <Descandice>
  @action: Returns a descending (or non-increasing when strictly is False) subsequence of indices over TRange sIndices and collects rejected indices in failure.
  @note: Supports ascending and descending TRange directions with strict (<) or non-strict (<=) bounds; assumes sIndices.Size is greater than 0.
[==============================================================================}
function MArrayHelper.Descandice(const sIndices: TRange; var failure: TIntegerArray; const strictly: Boolean = False): TIntegerArray; overload;
var
  i, r, f, s: Integer;
begin
  s := Result.SetSize(sIndices.Size);
  if (failure.Length <> s) then
    SetLength(failure, s);
  Result[0] := sIndices.start;
  r := 0;
  f := 0;
  case (sIndices.start > sIndices.stop) of
    False:
    case strictly of
      False:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] <= Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;
      True:
      for i := (sIndices.start + 1) to sIndices.stop do
        if (Self[i] < Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;
    end;
    True:
    case strictly of
      False:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] <= Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;
      True:
      for i := (sIndices.start - 1) downto sIndices.stop do
        if (Self[i] < Self[Result[r]]) then
          Result[r.Increment] := i
        else
          failure[f.Increase] := i;
    end;
  end;
  SetLength(Result, (r + 1));
  SetLength(failure, f);
end;

{==============================================================================]
  <Ascendary>
  @action: Returns an ascending (or non-decreasing when strictly is False) subsequence of elements from Self and collects rejected elements in filtered.
  @note: Keeps Self[0] (when non-empty) and subsequent elements greater than (strictly = True) or greater than or equal to (strictly = False) the last kept element;
         non-matching elements are placed in filtered, and both arrays are trimmed to exact lengths.
[==============================================================================}
function MArrayHelper.Ascendary(var filtered: MArray; const strictly: Boolean = False): MArray; overload;
var
  i, r, s: Integer;
begin
  s := Result.SetSize(Self.Length);
  if (filtered.Length <> s) then
    SetLength(filtered, s);
  if (s = 0) then
    Exit;
  r := 0;
  Result[0] := Self[0];
  case strictly of
    False:
    for i := 1 to High(Result) do
      if (Self[i] >= Result[r]) then
        Result[r.Increment] := Self[i]
      else
        filtered[i - (r + 1)] := Self[i];
    True:
    for i := 1 to High(Result) do
      if (Self[i] > Result[r]) then
        Result[r.Increment] := Self[i]
      else
        filtered[i - (r + 1)] := Self[i];
  end;
  SetLength(Result, (r + 1));
  SetLength(filtered, (s - Result.Length));
end;

{==============================================================================]
  <Descendary>
  @action: Returns a descending (or non-increasing when strictly is False) subsequence of elements from Self and collects rejected elements in filtered.
  @note: Keeps Self[0] (when non-empty) and subsequent elements less than (strictly = True) or less than or equal to (strictly = False) the last kept element;
         non-matching elements are placed in filtered, and both arrays are trimmed to exact lengths.
[==============================================================================}
function MArrayHelper.Descendary(var filtered: MArray; const strictly: Boolean = False): MArray; overload;
var
  i, r, s: Integer;
begin
  s := Result.SetSize(Self.Length);
  if (filtered.Length <> s) then
    SetLength(filtered, s);
  if (s = 0) then
    Exit;
  r := 0;
  Result[0] := Self[0];
  case strictly of
    False:
    for i := 1 to High(Result) do
      if (Self[i] <= Result[r]) then
        Result[r.Increment] := Self[i]
      else
        filtered[i - (r + 1)] := Self[i];
    True:
    for i := 1 to High(Result) do
      if (Self[i] < Result[r]) then
        Result[r.Increment] := Self[i]
      else
        filtered[i - (r + 1)] := Self[i];
  end;
  SetLength(Result, (r + 1));
  SetLength(filtered, (s - Result.Length));
end; 
{$ENDIF}
