{$IFDEF HELPERS}
function Integerify: TIntegerArray; overload;
function Interleaved: TIntegerArray; overload;
function FrameLinks(const dist: Integer; const area: TBox): TPointArray; overload;
function FrameLinks(const dist: Integer = 1): TPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Integerify>
  @action: Flattens a point array into a single integer array with all X values followed by all Y values.
  @note: Output length is 2 * Length(Self); index i holds Self[i].X and index Length(Self) + i holds Self[i].Y.
[==============================================================================}
function TPointArrayHelper.Integerify: TIntegerArray; overload;
var
  i, l: Integer;
begin
  l := Self.Length;
  SetLength(Result, (l * 2));
  for i := 0 to (l - 1) do
  begin
    Result[i] := Self[i].X;
    Result[l + i] := Self[i].Y;
  end;
end;

{==============================================================================]
  <Interleaved>
  @action: Flattens the point array into a single integer array: X0, Y0, X1, Y1, ...
  @note: Result length is 2 * Self.Length.
[==============================================================================}
function TPointArrayHelper.Interleaved: TIntegerArray; overload;
var
  i: Integer;
begin
  SetLength(Result, (Self.Length * 2));
  for i := 0 to High(Self) do
  begin
    Result[i * 2] := Self[i].X;
    Result[i * 2 + 1] := Self[i].Y;
  end;
end;

{==============================================================================]
  <FrameLinks>
  @action: For each point in the array that lies within the given area, generates
           a “frame” around the point (a box of size determined by dist) and a
           vertical line from the point to the top of the box. Returns a new
           TPointArray containing all these border and line points.
  @note: Uses the Attach helper to efficiently append points. The size of the
         resulting array depends on the borders of all valid points. Points
         outside the area are ignored.
[==============================================================================}
function TPointArrayHelper.FrameLinks(const dist: Integer; const area: TBox): TPointArray; overload;
var
  b: TBox;
  i: Integer;
begin
  Result.Empten;
  for i := 0 to High(Self) do
    if area.Contains(Self[i]) then
    begin
      b.Create(Max(area.X1, (Self[i].X - dist)), Max(area.Y1, (Self[i].Y - dist)), Min(area.X2, (Self[i].X + dist)), Min(area.Y2, (Self[i].Y + dist)));
      Result.Attach(b.Border);
      Result.Attach(Self[i].ToY(b.Y1 + 1));
    end;
end;

function TPointArrayHelper.FrameLinks(const dist: Integer = 1): TPointArray; overload;
begin
  Result := Self.FrameLinks(dist, Self.Bounds);
end;
{$ENDIF}
