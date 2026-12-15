{$IFDEF METHODS}
class function Null(const value: Integer = -2147483648): TBox; overload; static;
class function Nullius: TBox; overload; static;
function Nullify: TBox; overload;
function Reserve: TPointArray; overload;
function Reserve(var aBox: TPointArray): Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION} 
{==============================================================================]
  <Null>
  @action: Returns a "null" or empty box, represented by all coordinates set to
           the specified sentinel value.
  @param: value - Optional integer to use as the sentinel for an empty box.
                  Defaults to Low(Integer) (-2147483648 for 32-bit integers).
  @note:   This function is typically used to mark non-overlapping boxes resulting
           from intersection operations. It provides a consistent marker for
           "empty" boxes.
[==============================================================================}
class function TBox.Null(const value: Integer = -2147483648): TBox; overload;
begin
  Result := Box(value, value, value, value);
end;

{==============================================================================]
  <Nullius>
  @action: Returns an inverted/empty bounding box initialized to extreme sentinel bounds.
  @note: Sets minimum bounds (X1, Y1) to High(Integer) and maximum bounds (X2, Y2) to Low(Integer)
         so subsequent union/expansion operations naturally shrink them to real coordinates.
[==============================================================================}
class function TBox.Nullius: TBox; overload;
begin
  Result.X1 := High(Integer);
  Result.Y1 := Result.X1;
  Result.X2 := Low(Integer);
  Result.Y2 := Result.X2;
end;

{==============================================================================]
  <Nullify>
  @action: Returns the current box and resets the instance to an empty sentinel box.
  @note: Copies Self to Result before assigning TBox.Nullius to Self,
         clearing accumulated bounds while preserving the prior state for the caller.
[==============================================================================}
function TBox.Nullify: TBox; overload;
begin
  Result := Self;
  Self := TBox.Nullius;
end;

{==============================================================================]
  <Reserve>
  Explanation: Reserve function for TBox.
  Example: None.
[==============================================================================}
function TBox.Reserve: TPointArray; overload;
begin
  SetLength(Result, Self.Area);
end;

{==============================================================================]
  <Reserve>
  @action: Allocate an TPoint array sized to fit the full box.
  @note: The array is preallocated with the correct length but is not filled
         with values from X1,Y1..X2,Y2. Elements are default-initialized to 0,0.
[==============================================================================}
function TBox.Reserve(var aBox: TPointArray): Integer; overload;
begin
  Result := Self.Area;
  SetLength(aBox, Result);
end;
{$ENDIF}