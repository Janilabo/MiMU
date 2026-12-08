{$IFDEF METHODS}
function Collides(const b: TBox): Boolean; overload;
function Intersect(const b: TBox): TBox; overload;
function Intersect(const b: TBox; var iArea: TBox): Boolean; overload;
function Overlap(const b: TBox): Boolean; overload;
function Overlapping(const b: TBox): Boolean; overload;
function Overlaps(const b: TBox): Boolean; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Collides>
  @action: Returns True if this box collides with or touches box b in 2D space.
  @note: Uses scaled center-distance vs. combined span; assumes normalized coords (X1 <= X2, Y1 <= Y2)
         well clear of overflow limits and treats touching edges as colliding.
[==============================================================================}
function TBox.Collides(const b: TBox): Boolean; overload;
begin
  Result := ((Abs((Self.X1 + Self.X2) - (b.X1 + b.X2)) <= ((Self.X2 - Self.X1) + (b.X2 - b.X1))) and (Abs((Self.Y1 + Self.Y2) - (b.Y1 + b.Y2)) <= ((Self.Y2 - Self.Y1) + (b.Y2 - b.Y1))));
end;

{==============================================================================]
  <Intersect>
  @action: Returns true if a and b are in anykind of contact with each other.
  @note: None
[==============================================================================}
function TBox.Intersect(const b: TBox): TBox; overload;
begin
  Result.X1 := Max(Self.X1, b.X1);
  Result.Y1 := Max(Self.Y1, b.Y1);
  Result.X2 := Min(Self.X2, b.X2);
  Result.Y2 := Min(Self.Y2, b.Y2);
end;

{==============================================================================]
  <Intersect>
  @action: Returns true if a and b are in anykind of contact with each other.
  @note: None
[==============================================================================}
function TBox.Intersect(const b: TBox; var iArea: TBox): Boolean; overload;
begin
  iArea := Self.Intersect(b);
  Result := not ((iArea.X1 > iArea.X2) or (iArea.Y1 > iArea.Y2));
end;

{==============================================================================]
  <Overlap>
  @action: Returns true if a and b are in anykind of contact with each other.
  @note: None
[==============================================================================}
function TBox.Overlap(const b: TBox): Boolean; overload;
begin
  Result := not ((Self.X1 > b.X2) or (Self.X2 < b.X1) or (Self.Y1 > b.Y2) or (Self.Y2 < b.Y1));
end;

{==============================================================================]
  <Overlapping>
  @action: Returns True if this box overlaps or touches box b in 2D space.
  @note: Assumes normalized coordinates (X1 <= X2, Y1 <= Y2); <= treats touching edges/corners as overlapping.
[==============================================================================}
function TBox.Overlapping(const b: TBox): Boolean; overload;
begin
  Result := ((Max(Self.X1, b.X1) <= Min(Self.X2, b.X2)) and (Max(Self.Y1, b.Y1) <= Min(Self.Y2, b.Y2)));
end;

{==============================================================================]
  <Overlaps>
  @action: Returns True if Self and b share at least one cell.
  @note: Non-mutating. Boxes are inclusive at all four edges, so boxes that
         merely touch along an edge or at a corner count as overlapping.
         Symmetric: a.Overlaps(b) = b.Overlaps(a). Assumes both boxes are
         normalized (X1 <= X2 and Y1 <= Y2).
[==============================================================================}
function TBox.Overlaps(const b: TBox): Boolean; overload;
begin
  if (Self.X1 > b.X2) then
    Exit(False);
  if (Self.Y1 > b.Y2) then
    Exit(False);
  if (Self.X2 < b.X1) then
    Exit(False);
  if (Self.Y2 < b.Y1) then
    Exit(False);
  Result := True;
end;
{$ENDIF}