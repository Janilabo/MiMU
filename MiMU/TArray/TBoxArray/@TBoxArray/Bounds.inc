{$IFDEF HELPERS}
function Boundaries: TBox; overload;
function Boundaries(out sWidth, sHeight: Integer): TBox; overload;
function Boundariez: TBox; overload;
function Bounds: TBox; overload;
function Boundz: TBox; overload;
function BBox: TBox; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Boundaries>
  @action: Returns bounds of all boxes in array
  @note: None.
[==============================================================================}
function TBoxArrayHelper.Boundaries: TBox; overload;
var
  i: Integer;
begin
  if Self.Empty then
    Exit(Result.Create(-2147483648));
  Result := Self[0];
  for i := 1 to High(Self) do
  begin
    if (Result.X1 > Self[i].X1) then
      Result.X1 := Self[i].X1;
    if (Result.Y1 > Self[i].Y1) then
      Result.Y1 := Self[i].Y1;
    if (Result.X2 < Self[i].X2) then
      Result.X2 := Self[i].X2;
    if (Result.Y2 < Self[i].Y2) then
      Result.Y2 := Self[i].Y2;
  end;
end;

{==============================================================================]
  <Boundaries>
  @action: Computes the bounding box enclosing all boxes in Self and outputs
           its inclusive width and height.
  @note: Delegates to `Self.Boundaries` and calculates `sWidth` and `sHeight`
         as inclusive spans (`X2 - X1 + 1`, `Y2 - Y1 + 1`). If `Self` is empty,
         the sentinel from `Boundaries` can overflow `sWidth`/`sHeight`.
[==============================================================================}
function TBoxArrayHelper.Boundaries(out sWidth, sHeight: Integer): TBox; overload;
begin
  Result := Self.Boundaries;
  sWidth := ((Result.X2 - Result.X1) + 1);
  sHeight := ((Result.Y2 - Result.Y1) + 1);
end;

{==============================================================================]
  <Boundariez>
  @action: Computes the axis-aligned bounding box enclosing all boxes in Self.
  @note: Walks `Self` via `PBox` pointers (`@Self[0]` to `P + Self.Length`) to
         reduce index/bounds-check overhead; returns `Default(TBox)` when
         `Self` is empty and does not skip degenerate or inverted boxes.
[==============================================================================}
function TBoxArrayHelper.Boundariez: TBox; overload;
var
  P, E: PBox;
begin
  if (Self.Length = 0) then
    Exit(Default(TBox));
  P := @Self[0];
  E := (P + Self.Length);
  Result := P^;
  Inc(P);
  while (P < E) do
  begin
    if (P^.X1 < Result.X1) then
	  Result.X1 := P^.X1;
    if (P^.Y1 < Result.Y1) then
	  Result.Y1 := P^.Y1;
    if (P^.X2 > Result.X2) then
	  Result.X2 := P^.X2;
    if (P^.Y2 > Result.Y2) then
	  Result.Y2 := P^.Y2;
    Inc(P);
  end;
end;

{==============================================================================]
  <Bounds>
  @action: Returns bounds of all boxes in array
  @note: None.
[==============================================================================}
function TBoxArrayHelper.Bounds: TBox; overload;
var
  i: Integer;
begin
  if Self.Empty then
    Exit(Result.Create(-2147483648));
  Result := Self[0];
  for i := 1 to High(Self) do
  begin
    Result.X1 := Min(Self[i].X1, Result.X1);
    Result.Y1 := Min(Self[i].Y1, Result.Y1);
    Result.X2 := Max(Self[i].X2, Result.X2);
    Result.Y2 := Max(Self[i].Y2, Result.Y2);
  end;
end;

{==============================================================================
  <Boundz>
  @action: Returns bounds of all boxes in array using pointer arithmetic
  @note: Fast alternative.
[==============================================================================}
function TBoxArrayHelper.Boundz: TBox; overload;
var
  p, e: PBox;
begin
  if Self.Empty then
    Exit(Result.Create(-2147483648));
  p := @Self[0];
  e := (p + Self.Length);
  Result := p^;
  Inc(p);
  while (p < e) do
  begin
    Result.X1 := Min(p^.X1, Result.X1);
    Result.Y1 := Min(p^.Y1, Result.Y1);
    Result.X2 := Max(p^.X2, Result.X2);
    Result.Y2 := Max(p^.Y2, Result.Y2);
    Inc(p);
  end;
end;

{==============================================================================]
  <BBox>
  @action: Returns the axis-aligned bounding box enclosing all boxes in Self.
  @note: Folds `Self` left-to-right using `Combine`; leaves `Result`
         uninitialized when `Self` is empty unless zeroed/guarded first.
[==============================================================================}
function TBoxArrayHelper.BBox: TBox; overload;
var
  i: Integer;
begin
  if (Self.Length > 0) then
    Result := Self[0];
  for i := 1 to High(Self) do
    Result := Hull(Result, Self[i]);
end;
{$ENDIF}
