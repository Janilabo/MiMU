{$IFDEF HELPERS}
function Euclided(const target: TPoint; const radius: Double = 1.0): TPointArray; overload;

function Nearby(const target: TPoint; const radius: Double; const distFunc: TDistance): TPointArray; overload;
function Nearby(const target: TPoint; const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): TPointArray; overload;
function Nearby(const target: TPoint; const xRadius, yRadius: Integer): TPointArray; overload;
function Nearby(const targets: TPointArray; const radius: Double; const distFunc: TDistance): TPointArray; overload;
function Nearby(const targets: TPointArray; const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): TPointArray; overload;
function Nearby(const targets: TPointArray; const xRadius, yRadius: Integer): TPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Euclided>
  @action: Returns a new point array containing all points within a given
           Euclidean radius of a target point, preserving their original order.
  @note: Pre-filters candidates against an axis-aligned bounding box of half-width
         Ceil(radius), then compares squared Euclidean distance against
         Trunc(radius * radius) to avoid Sqrt calls.
[==============================================================================}
function TPointArrayHelper.Euclided(const target: TPoint; const radius: Double = 1.0): TPointArray; overload;
var
  i, l, r: Integer;
  x, y, s: Int64;
  b: TBox;
begin
  r := Ceil(radius);
  s := Trunc(radius * radius);
  b := TBox.Construct((target.X - r), (target.Y - r), (target.X + r), (target.Y + r));
  l := 0;
  for i := 0 to Result.Alloc(Self.Length) do
    if not ((Self[i].X < b.X1) or (Self[i].X > b.X2) or (Self[i].Y < b.Y1) or (Self[i].Y > b.Y2)) then
    begin
      x := (Self[i].X - target.X);
      y := (Self[i].Y - target.Y);
      if ((x * x) + (y * y) <= s) then
        Result[l.Increase] := Self[i];
  end;
  SetLength(Result, l);
end;

{==============================================================================]
  <Nearby>
  @action: Returns all points from this array that lie within a given radius
           of a specified target point, using the provided distance function.
  @note: If no distance function is provided, a default (Euclidean) distance
         function is used. This checks distance from each point in Self to
         the target point.
[==============================================================================}
function TPointArrayHelper.Nearby(const target: TPoint; const radius: Double; const distFunc: TDistance): TPointArray; overload;
var
  i: Integer;
  f: TDistance;
begin
  f := Distance(distFunc);
  Result.Clear;
  for i := 0 to High(Self) do
    if Self[i].Within(target, radius, f) then
      Result.Supply(Self[i]);
end;

function TPointArrayHelper.Nearby(const target: TPoint; const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): TPointArray; overload;
begin
  Result := Self.Nearby(target, radius, Distance(metric));
end;

{==============================================================================]
  <Nearby>
  @action: Returns all points from this array that lie within a rectangular
           area centered on a specified target point, defined by horizontal
           and vertical radii.
  @note: Checks each point in Self for inclusion using separate X and Y
         tolerances instead of a circular distance metric.
[==============================================================================}
function TPointArrayHelper.Nearby(const target: TPoint; const xRadius, yRadius: Integer): TPointArray; overload;
var
  i: Integer;
begin
  Result.Clear;
  for i := 0 to High(Self) do
    if Self[i].Within(target, xRadius, yRadius) then
      Result.Supply(Self[i]);
end;

{==============================================================================]
  <Nearby>
  @action: Returns all points from this array that lie within a given radius
           of any point in the specified array of target points, using the
           provided distance function.
  @note: If no distance function is provided, a default (Euclidean) distance
         function is used. Each point in Self is included if it is within
         the radius of at least one target point.
[==============================================================================}
function TPointArrayHelper.Nearby(const targets: TPointArray; const radius: Double; const distFunc: TDistance): TPointArray; overload;
var
  i, j: Integer;
  f: TDistance;
begin
  Result.Clear;
  if targets.Empty then
    Exit;
  f := Distance(distFunc);
  for i := 0 to High(Self) do
    for j := 0 to High(targets) do
      if Self[i].Within(targets[j], radius, f) then
      begin
        Result.Supply(Self[i]);
	    Break;
      end;
end;

function TPointArrayHelper.Nearby(const targets: TPointArray; const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): TPointArray; overload;
begin
  Result := Self.Nearby(targets, radius, Distance(metric));
end;

{==============================================================================]
  <Nearby>
  @action: Returns all points from this array that lie within rectangular
           areas around any point in the specified array of target points,
           defined by horizontal and vertical radii.
  @note: Each point in Self is included if it lies within the rectangular
         bounds of at least one target point. Useful for grid or axis-aligned
         proximity checks.
[==============================================================================}
function TPointArrayHelper.Nearby(const targets: TPointArray; const xRadius, yRadius: Integer): TPointArray; overload;
var
  i, j: Integer;
begin
  Result.Clear;
  if not targets.Empty then
  for i := 0 to High(Self) do
    for j := 0 to High(targets) do
      if Self[i].Within(targets[j], xRadius, yRadius) then
      begin
        Result.Supply(Self[i]);
	    Break;
      end;
end;
{$ENDIF}
