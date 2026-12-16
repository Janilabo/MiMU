{$IFDEF METHODS}
function BothIn(const A, B: Integer): Boolean; overload;
function EitherIn(const A, B: Integer): Boolean; overload;
function NeitherIn(const A, B: Integer): Boolean; overload;

function AnyIn(const V: TIntegerArray): Boolean; overload;
function AllIn(const V: TIntegerArray): Boolean; overload;
function NoneIn(const V: TIntegerArray): Boolean; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <BothIn>
  @action: Returns True if both A and B lie within the inclusive range bounds.
  @note: Evaluates against [start..stop] when Ascending is True, or [stop..start]
         when Ascending is False.
[==============================================================================}
function TRange.BothIn(const A, B: Integer): Boolean; overload;
begin
  if Self.Ascending then
    Result := (((A >= Self.start) and (A <= Self.stop)) and ((B >= Self.start) and (B <= Self.stop)))
  else
    Result := (((A <= Self.start) and (A >= Self.stop)) and ((B <= Self.start) and (B >= Self.stop)));
end;

{==============================================================================]
  <EitherIn>
  @action: Returns True if at least one of A or B lies within the inclusive
           range bounds.
  @note: Evaluates against [start..stop] when Ascending is True, or [stop..start]
         when Ascending is False.
[==============================================================================}
function TRange.EitherIn(const A, B: Integer): Boolean; overload;
begin
  if Self.Ascending then
    Result := (((A >= Self.start) and (A <= Self.stop)) or ((B >= Self.start) and (B <= Self.stop)))
  else
    Result := (((A <= Self.start) and (A >= Self.stop)) or ((B <= Self.start) and (B >= Self.stop)));
end;

{==============================================================================]
  <NeitherIn>
  @action: Returns True if neither A nor B lies outside the inclusive range
           bounds—that is, both fall outside the range.
  @note: Checks outside bounds for [start..stop] when Ascending is True, or
         outside [stop..start] when Ascending is False.
[==============================================================================}
function TRange.NeitherIn(const A, B: Integer): Boolean; overload;
begin
  if Self.Ascending then
    Result := (((A < Self.start) or (A > Self.stop)) and ((B < Self.start) or (B > Self.stop)))
  else
    Result := (((A > Self.start) or (A < Self.stop)) and ((B > Self.start) or (B < Self.stop)));
end;

{==============================================================================]
  <AnyIn>
  @action: Returns True if at least one element in V falls within Self.
  @note: Returns False for an empty array and exits early on the first match.
[==============================================================================}
function TRange.AnyIn(const V: TIntegerArray): Boolean; overload;
var
  i: Integer;
begin
  for i := 0 to High(V) do
    if Self.Contains(V[i]) then
	  Exit(True);
  Result := False;
end;

{==============================================================================]
  <AnyIn>
  @action: Returns True if every element in V falls within Self.
  @note: Returns False for an empty array and exits early on the first non-matching element.
[==============================================================================}
function TRange.AllIn(const V: TIntegerArray): Boolean; overload;
var
  i: Integer;
begin
  if (V.Length = 0) then
    Exit(False);
  for i := 0 to High(V) do
    if not Self.Contains(V[i]) then
      Exit(False);
  Result := True;
end;

{==============================================================================]
  <NoneIn>
  @action: Returns True if no element in V falls within Self.
  @note: Vacuously True for an empty array; exits early on the first matching element.
[==============================================================================}
function TRange.NoneIn(const V: TIntegerArray): Boolean; overload;
var
  i: Integer;
begin
  for i := 0 to High(V) do
    if Self.Contains(V[i]) then
	  Exit(False);
  Result := True;
end;
{$ENDIF}
