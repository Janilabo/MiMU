{$IFDEF HELPERS}
function BooleanMap(out sBounds: TBox): T2DBooleanArray; overload;
function BooleanMap: T2DBooleanArray; overload;
function IntegerMap(out sBounds: TBox): T2DIntegerArray; overload;
function IntegerMap: T2DIntegerArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <BooleanMap>
  @action: Converts a TPointArray into a bounding-box-normalized 2D boolean mask indexed [Y - Y1][X - X1].
  @note: Returns an empty array if Self is empty; the overload discards the computed TBox bounds.
[==============================================================================}
function TPointArrayHelper.BooleanMap(out sBounds: TBox): T2DBooleanArray; overload;
var
  w, h, i: Integer;
begin
  if (Self.Length = 0) then
    Exit([]);
  sBounds := Self.Bounds(w, h);
  Result := Boolean(False).T2DArray(h, w);
  for i := 0 to High(Self) do
    Result[Self[i].Y - sBounds.Y1][Self[i].X - sBounds.X1] := True;
end;

function TPointArrayHelper.BooleanMap: T2DBooleanArray; overload;
var
  b: TBox;
begin
  Result := Self.BooleanMap(b);
end;

{==============================================================================]
  <IntegerMap>
  @action: Converts a TPointArray into a 2D integer hit-count grid indexed [Y - Y1][X - X1] over its bounding box.
  @note: Increments per point occurrence; returns an empty array if Self is empty.
[==============================================================================}
function TPointArrayHelper.IntegerMap(out sBounds: TBox): T2DIntegerArray; overload;
var
  w, h, i: Integer;
begin
  if (Self.Length = 0) then
    Exit([]);
  sBounds := Self.Bounds(w, h);
  Result := Integer(0).T2DArray(h, w);
  for i := 0 to High(Self) do
    Inc(Result[Self[i].Y - sBounds.Y1][Self[i].X - sBounds.X1]);
end;

function TPointArrayHelper.IntegerMap: T2DIntegerArray; overload;
var
  b: TBox;
begin
  Result := Self.IntegerMap(b);
end;
{$ENDIF}
