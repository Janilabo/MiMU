{$IFDEF METHODS}
function Resize(const change: Integer): TBox;
function ResizeBottom(const change: Integer): TBox;
function ResizeBottomLeft(const change: Integer): TBox;
function ResizeBottomRight(const change: Integer): TBox;
function ResizeHorizontally(const change: Integer): TBox;
function ResizeLeft(const change: Integer): TBox;
function ResizeRight(const change: Integer): TBox;
function ResizeTop(const change: Integer): TBox;
function ResizeTopLeft(const change: Integer): TBox;
function ResizeTopRight(const change: Integer): TBox;
function ResizeVertically(const change: Integer): TBox;

function Xplace(const val: Integer = 0): TBox; overload;
function Yplace(const val: Integer = 0): TBox; overload;
function Xpply(const val: Integer = 0): TBox; overload;
function Ypply(const val: Integer = 0): TBox; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Resize>
  @action: Returns bx that has been resized fully by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.Resize(const change: Integer): TBox;
begin
  Result.X1 := (Self.X1 - change);
  Result.Y1 := (Self.Y1 - change);
  Result.X2 := (Self.X2 + change);
  Result.Y2 := (Self.Y2 + change);
end;

{==============================================================================]
  <ResizeBottom>
  @action: Returns bx that has been resized from bottom by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeBottom(const change: Integer): TBox;
begin
  Result.X1 := Self.X1;
  Result.Y1 := Self.Y1;
  Result.X2 := Self.X2;
  Result.Y2 := (Self.Y2 + change);
end;

{==============================================================================]
  <ResizeBottomLeft>
  @action: Returns bx that has been resized from bottom-left by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeBottomLeft(const change: Integer): TBox;
begin
  Result.X1 := (Self.X1 - change);
  Result.Y1 := Self.Y1;
  Result.X2 := Self.X2;
  Result.Y2 := (Self.Y2 + change);
end;

{==============================================================================]
  <ResizeBottomRight>
  @action: Returns bx that has been resized from bottom-right by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeBottomRight(const change: Integer): TBox;
begin
  Result.X1 := Self.X1;
  Result.Y1 := Self.Y1;
  Result.X2 := (Self.X2 + change);
  Result.Y2 := (Self.Y2 + change);
end;

{==============================================================================]
  <ResizeHorizontally>
  @action: Returns bx that has been resized horizontally by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeHorizontally(const change: Integer): TBox;
begin
  Result.X1 := (Self.X1 - change);
  Result.Y1 := Self.Y1;
  Result.X2 := (Self.X2 + change);
  Result.Y2 := Self.Y2;
end;

{==============================================================================]
  <ResizeLeft>
  @action: Returns bx that has been resized from left-side by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeLeft(const change: Integer): TBox;
begin
  Result.X1 := (Self.X1 - change);
  Result.Y1 := Self.Y1;
  Result.X2 := Self.X2;
  Result.Y2 := Self.Y2;
end;

{==============================================================================]
  <ResizeRight>
  @action: Returns bx that has been resized from right-side by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeRight(const change: Integer): TBox;
begin
  Result.X1 := Self.X1;
  Result.Y1 := Self.Y1;
  Result.X2 := (Self.X2 + change);
  Result.Y2 := Self.Y2;
end;

{==============================================================================]
  <ResizeTop>
  @action: Returns bx that has been resized horizontally by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeTop(const change: Integer): TBox;
begin
  Result.X1 := Self.X1;
  Result.Y1 := (Self.Y1 - change);
  Result.X2 := Self.X2;
  Result.Y2 := Self.Y2;
end;

{==============================================================================]
  <ResizeTopLeft>
  @action: Returns bx that has been resized from top-left by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeTopLeft(const change: Integer): TBox;
begin
  Result.X1 := (Self.X1 - change);
  Result.Y1 := (Self.Y1 - change);
  Result.X2 := Self.X2;
  Result.Y2 := Self.Y2;
end;

{==============================================================================]
  <ResizeTopRight>
  @action: Returns bx that has been resized from top-right by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeTopRight(const change: Integer): TBox;
begin
  Result.X1 := Self.X1;
  Result.Y1 := (Self.Y1 - change);
  Result.X2 := (Self.X2 + change);
  Result.Y2 := Self.Y2;
end;

{==============================================================================]
  <ResizeVertically>
  @action: Returns bx that has been resized vertically by change.
  @note: Change value can be also negative - so be careful with it! :)
[==============================================================================}
function TBox.ResizeVertically(const change: Integer): TBox;
begin
  Result.X1 := Self.X1;
  Result.Y1 := (Self.Y1 - change);
  Result.X2 := Self.X2;
  Result.Y2 := (Self.Y2 + change);
end;

{==============================================================================]
  <Xplace>
  @action: Sets both horizontal bounds (X1 and X2) to val and returns the box.
  @note: Mutates Self in place before assigning Result := Self so calls can be chained.
[==============================================================================}
function TBox.Xplace(const val: Integer = 0): TBox; overload;
begin
  Self.X1 := val;
  Self.X2 := val;
  Result := Self;
end;

{==============================================================================]
  <Yplace>
  @action: Sets both vertical bounds (Y1 and Y2) to val and returns the box.
  @note: Mutates Self in place before assigning Result := Self so calls can be chained.
[==============================================================================}
function TBox.Yplace(const val: Integer = 0): TBox; overload;
begin
  Self.Y1 := val;
  Self.Y2 := val;
  Result := Self;
end;

{==============================================================================]
  <Xpply>
  @action: Returns the previous box state and sets both horizontal bounds (X1 and X2) to val.
  @note: Assigns Result := Self before mutating Self.X1 and Self.X2 so the caller receives the prior bounds.
[==============================================================================}
function TBox.Xpply(const val: Integer = 0): TBox; overload;
begin
  Result := Self;
  Self.X1 := val;
  Self.X2 := val;
end;

{==============================================================================]
  <Ypply>
  @action: Returns the previous box state and sets both vertical bounds (Y1 and Y2) to val.
  @note: Assigns Result := Self before mutating Self.Y1 and Self.Y2 so the caller receives the prior bounds.
[==============================================================================}
function TBox.Ypply(const val: Integer = 0): TBox; overload;
begin
  Result := Self;
  Self.Y1 := val;
  Self.Y2 := val;
end;
{$ENDIF}