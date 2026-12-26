{$IFDEF FUNCTIONS}
generic procedure Swap<T>(var A, B: T); overload;
generic function Barter<T>(var A, B: T): Boolean; overload;
generic function Swappify<T>(var current: T; var target: T): T; overload;
generic function Swop<T>(var A, B: T; const oAscending: Boolean = True): Boolean; overload;
generic function Swop<T>(var A, B, C: T; const oAscending: Boolean = True): Boolean; overload;
generic function Arrange<T>(var A, B: T; const oAscending: Boolean = True): Boolean; overload;
generic function Arrange<T>(var A, B, C: T; const oAscending: Boolean = True): Boolean; overload;
generic function Trade<T>(var A, B: T): Boolean; overload;
generic function Switch<T>(var arr: array of T; const A, B: Integer): Boolean; overload;
generic procedure Exchange<T>(var arr: array of T; const A, B: Integer); overload;
generic procedure Exch<T>(var arr: array of T; const A, B: Integer); overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Swap>
  @action: Swaps the values of two variables of any type T.
  @note: Returns True if the values were different before the swap, False otherwise.
         Requires that type T supports the <> operator.
[==============================================================================}
generic procedure Swap<T>(var A, B: T); overload;
var
  C: T;
begin
  C := A;
  A := B;
  B := C;
end;

{==============================================================================]
  <Barter>
  @action: Swaps the values of two variables of any type T.
  @note: Returns True if the values were different before the swap, False otherwise.
         Requires that type T supports the <> operator.
[==============================================================================}
generic function Barter<T>(var A, B: T): Boolean; overload;
var
  C: T;
begin
  Result := (A <> B);
  C := A;
  A := B;
  B := C;
end;

{==============================================================================]
  <Swappify>
  @action: Mutually exchanges the values of Current and Target, then returns 
           the original historical value of Current.
  @note: Universal type-safe state-exchange pipeline utilizing generics. 
         Because it captures the pre-swap state of Current as the function result, 
         it enables fluent "fetch-and-replace" assignment chains for any data type.
[==============================================================================}
generic function Swappify<T>(var current: T; var target: T): T; overload;
begin
  Result := current;
  current := target;
  target := Result;
end;

{==============================================================================]
  <Swop>
  @action: Swaps two variables A and B if they are out of order according to the specified ascending flag.
  @note: Returns True if a swap occurred, False otherwise.
[==============================================================================}
generic function Swop<T>(var A, B: T; const oAscending: Boolean = True): Boolean; overload;
var
 S: T;
begin
  Result := ((oAscending and (A > B)) or ((not oAscending) and (B > A)));
  if not Result then
    Exit;
  S := A;
  A := B;
  B := S;
end;

{==============================================================================]
  <Swop>
  @action: Arranges three variables A, B, C in order according to the ascending flag by performing minimal swaps.
  @note: Returns True if any swap occurred, False otherwise.
[==============================================================================}
generic function Swop<T>(var A, B, C: T; const oAscending: Boolean = True): Boolean; overload;
var
  S: T;
procedure SwapIf(var X, Y: T);
begin
  if ((oAscending and (X > Y)) or ((not oAscending) and (X < Y))) then
  begin
    S := X;
    X := Y;
    Y := S;
    Result := True;
  end;
end;
begin
  Result := False;
  SwapIf(A, B);
  SwapIf(A, C);
  SwapIf(B, C);
end;

{==============================================================================]
  <Arrange>
  @action: Ensures that the two items A and B are in the specified order (ascending or descending).
           Performs a swap if necessary.
  @note: Returns True if a swap occurred, False otherwise.
         This function only arranges the two values; it does not sort arrays or larger collections.
[==============================================================================}
generic function Arrange<T>(var A, B: T; const oAscending: Boolean = True): Boolean; overload;
begin
  Result := ((oAscending and (A > B)) or ((not oAscending) and (A < B)));
  if Result then
    specialize Barter<T>(A, B);
end;

{==============================================================================]
  <Arrange>
  @action: Ensures that the three items A, B, and C are arranged relative to each other according
           to the specified order (ascending or descending).
           Performs minimal swaps to enforce ordering between the three items.
  @note: Returns True if any swaps occurred, False otherwise.
         This function does not perform a full sort; it only arranges the three values
         relative to each other.
[==============================================================================}
generic function Arrange<T>(var A, B, C: T; const oAscending: Boolean = True): Boolean; overload;
begin
  Result := (specialize Arrange<T>(A, B) or specialize Arrange<T>(A, C) or specialize Arrange<T>(B, C));
end;

{==============================================================================]
  <Trade>
  @action: Swaps two variables if their memory addresses are different.
  @note: Returns True if a swap occurred, False otherwise.
[==============================================================================}
generic function Trade<T>(var A, B: T): Boolean; overload;
var
  C: T;
begin
  Result := (@A <> @B);
  if Result then
  begin
    C := A;
    A := B;
    B := C;
  end;
end;

{==============================================================================]
  <Switch>
  @action: Swaps the elements at indices A and B within Arr in place.
  @note: Returns True if A <> B and the swap occurred; returns False as a
         no-op when A = B. Uses a local temporary C: T (no <> operator on T
         required; safe for managed types). Assumes 0-based indexing and
         valid bounds for A and B.
[==============================================================================}
generic function Switch<T>(var arr: array of T; const A, B: Integer): Boolean; overload;
var
  C: T;
begin
  Result := ((A <> B) and (A >= Low(arr)) and (A <= High(arr)) and (B >= Low(arr)) and (B <= High(arr)));
  if not Result then
    Exit;
  C := arr[A];
  arr[A] := arr[B];
  arr[B] := C;
end;

{==============================================================================]
  <Exchange>
  @action: Swaps the elements at indices A and B within arr in place.
  @note: Silently does nothing when A = B or either index is out of bounds.
[==============================================================================}
generic procedure Exchange<T>(var arr: array of T; const A, B: Integer); overload;
var
  C: T;
begin
  if ((A = B) or (A < 0) or (A > High(arr)) or (B < 0) or (B > High(arr))) then
    Exit;
  C := arr[A];
  arr[A] := arr[B];
  arr[B] := C;
end;

{==============================================================================]
  <Exch>
  @action: Swaps the elements at indices A and B in place by exchanging their
           raw bytes.
  @note: No-op if A = B or either index is outside [0, High(arr)]. Uses a
         byte-by-byte PByte loop over SizeOf(T), which avoids allocations and
         type-specific temp variables, but bypasses reference counting and
         copy/move hooks—unsafe for managed types (strings, dynamic arrays,
         interfaces, ARC records).
[==============================================================================}
generic procedure Exch<T>(var arr: array of T; const A, B: Integer); overload;
var
  p, q: PByte;
  c: Byte;
  i: Integer;
begin
  if ((A = B) or (A < 0) or (A > High(arr)) or (B < 0) or (B > High(arr))) then
    Exit;
  p := @arr[A];
  q := @arr[B];
  for i := 0 to (SizeOf(T) - 1) do
  begin
    c := p[i];
    p[i] := q[i];
    q[i] := c;
  end;
end;
{$ENDIF}