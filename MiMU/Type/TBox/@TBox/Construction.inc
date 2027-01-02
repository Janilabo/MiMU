{$IFDEF METHODS}
function Apply(const source: TBox): TBox; overload;
function Apply(const val: Integer = 0): TBox; overload;
function Assign(const val: Integer = 0): TBox; overload;
function Assign(const sX1, sY1, sX2, sY2: Integer): TBox; overload;
function Build(const minX, minY, maxX, maxY: Integer): Integer; overload;
function Build(const pTop, pBottom: TPoint): Integer; overload;
function Build(const valueX, valueY: Integer): Integer; overload;
function Build(const target: TPoint): Integer; overload;
function Build(const value: Integer = 0): Integer; overload;
function Build(const xArea, yArea: TRange): Integer; overload;
class function Construct(const bXS, bYS, bXE, bYE: Integer): TBox; overload; static;
constructor Create(const minX, minY, maxX, maxY: Integer); overload;
constructor Create(const pTop, pBottom: TPoint); overload;
constructor Create(const valueX, valueY: Integer); overload;
constructor Create(const target: TPoint); overload;
constructor Create(const value: Integer); overload;
constructor Create(const xArea, yArea: TRange); overload;
function Establish(const aX1, aY1, aX2, aY2: Integer): Integer; overload;
function Establish(const aTopLeft, aBottomRight: TPoint): Integer; overload;
function Establish(const aFields: Integer = 0): Integer; overload;
function Establish(const aBox: TBox): Integer; overload;
function Forge(const A, B: TPoint): TBox; overload;
function Form(const pt: TPoint; const size: Integer = 1): TBox; overload;
function Form(const pt: TPoint; const width, height: Integer): TBox; overload;
function Init(const bX1, bY1, bX2, bY2: Integer): TBox; overload;
function Init(const b: TBox): TBox; overload;
function Init(const val: Integer = 0): TBox; overload;
function Init(const p: TPoint): TBox; overload;
function Init(const TL, BR: TPoint): TBox; overload;
function Init(const xArea, yArea: TRange): TBox; overload;
function Make(const pt: TPoint; const radius: Integer = 0): TBox; overload;
function Make(const pt: TPoint; const wRadius, hRadius: Integer): TBox; overload;
class function Mould(const A, B: TPoint): TBox; overload; static;
{$ENDIF}

{$IFDEF HELPERS}
function Create: TBox; overload;
{$ENDIF}

{$IFDEF FUNCTIONS}
function Box(const bX1, bY1, bX2, bY2: Integer): TBox; overload;
function Box(const val: Integer = 0): TBox; overload;
function B(const XS, YS, XE, YE: Integer): TBox; overload;
function B(const val: Integer = 0): TBox; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Apply>
  @action: Overwrites the coordinate boundaries (X1, Y1, X2, Y2) of this box 
           with the values from the source box instance.
  @note: Returns a snapshot of this box's original geometric state before 
         the new dimensions are applied.
[==============================================================================}
function TBox.Apply(const source: TBox): TBox; overload;
begin
  Result.X1 := Self.X1;
  Result.Y1 := Self.Y1;
  Result.X2 := Self.X2;
  Result.Y2 := Self.Y2;
  Self.X1 := source.X1;
  Self.Y1 := source.Y1;
  Self.X2 := source.X2;
  Self.Y2 := source.Y2;
end;

{==============================================================================]
  <Apply>
  @action: Flattens or uniformly snaps all corner coordinates of this box to a 
           single integer point value (defaults to 0).
  @note: Returns a snapshot of this box's original state. Chains into the 
         primary TBox.Apply overload using a transient Box factory template.
[==============================================================================}
function TBox.Apply(const val: Integer = 0): TBox; overload;
begin
  Result := Self.Apply(Box(val, val, val, val));
end;

{==============================================================================]
  <Assign>
  @action: Reconstructs the box in place as a single-point box, returning
           the box as it existed prior to this call.
  @note:
    - X1, Y1, X2, and Y2 are all overwritten with val, collapsing the box
      to a single degenerate point (defaults to 0 if omitted).
    - The returned TBox reflects the PRIOR coordinates, not the newly
      assigned ones — callers needing the updated box should inspect Self
      after the call, not the function result.
    - Overload of Cast(sBox: TBox) / Cast(sX1, sY1, sX2, sY2: Integer),
      collapsing to a point box from a single scalar instead of a source
      TBox or four discrete coordinates.
[==============================================================================}
function TBox.Assign(const val: Integer = 0): TBox; overload;
begin
  Result := Self;
  Self.X1 := val;
  Self.Y1 := val;
  Self.X2 := val;
  Self.Y2 := val;
end;

{==============================================================================]
  <Assign>
  @action: Reconstructs the box's coordinates in place from four discrete
           values, returning the box as it existed prior to this call.
  @note:
    - X1, Y1, X2, and Y2 are overwritten unconditionally with the supplied
      sX1, sY1, sX2, sY2 values.
    - The returned TBox reflects the PRIOR coordinates, not the newly
      assigned ones — callers needing the updated box should inspect Self
      after the call, not the function result.
    - Overload of Cast(val: Integer) / Cast(sBox: TBox), accepting four
      discrete coordinates as the replacement source instead of a single
      scalar or a source TBox.
[==============================================================================}
function TBox.Assign(const sX1, sY1, sX2, sY2: Integer): TBox; overload;
begin
  Result := Self;
  Self.X1 := sX1;
  Self.Y1 := sY1;
  Self.X2 := sX2;
  Self.Y2 := sY2;
end;

{==============================================================================]
  <Build>
  @action: Creates TBox using minX, minY, maxX, maxY
  @note: Min-Maxed. Creates only valid TBoxes. Returns area.
[==============================================================================}
function TBox.Build(const minX, minY, maxX, maxY: Integer): Integer; overload;
begin
  Self.X1 := Min(minX, maxX);
  Self.Y1 := Min(minY, maxY);
  Self.X2 := Max(maxX, minX);
  Self.Y2 := Max(maxY, minY);
  Result := Self.Area;
end;

{==============================================================================]
  <Build>
  @action: Builds TBox using 2 points (a = start point, b = end point)..
  @note: Make sure start and end points are correct!
[==============================================================================}
function TBox.Build(const pTop, pBottom: TPoint): Integer; overload;
begin
  Result := Self.Build(pTop.X, pTop.Y, pBottom.X, pBottom.Y);
end;

{==============================================================================]
  <Build>
  @action: We simply build using
  @note: Constructor.
[==============================================================================}
function TBox.Build(const valueX, valueY: Integer): Integer; overload;
begin
  Result := Self.Build(valueX, valueY, valueX, valueY);
end;

{==============================================================================]
  <Build>
  @action: Creates TBox using target TPoint
  @note: Constructor.
[==============================================================================}
function TBox.Build(const target: TPoint): Integer; overload;
begin
  Result := Self.Build(target.X, target.Y, target.X, target.Y)
end;

{==============================================================================]
  <Build>
  @action: We simply build using value.
  @note: Constructor.
[==============================================================================}
function TBox.Build(const value: Integer = 0): Integer; overload;
begin
  Result := Self.Build(value, value, value, value);
end;

{==============================================================================]
  <Build>
  @action: Builds a TBox from horizontal and vertical range bounds and returns a status or result code.
  @note: Delegates to the four-coordinate Build overload using xArea and yArea start/stop values.
[==============================================================================}
function TBox.Build(const xArea, yArea: TRange): Integer; overload;
begin
  Result := Self.Build(xArea.start, yArea.start, xArea.stop, yArea.stop);
end;

{==============================================================================]
  <Construct>
  @action: Constructs TBox with XS, YS, XE, YE.
  @note: None.
[==============================================================================}
class function TBox.Construct(const bXS, bYS, bXE, bYE: Integer): TBox; overload;
begin
  Result.X1 := bXS;
  Result.Y1 := bYS;
  Result.X2 := bXE;
  Result.Y2 := bYE;
end;

{==============================================================================]
  <Create>
  @action: Creates TBox using minX, minY, maxX, maxY
  @note: Constructor.
[==============================================================================}
constructor TBox.Create(const minX, minY, maxX, maxY: Integer); overload;
begin
  X1 := minX;
  Y1 := minY;
  X2 := maxX;
  Y2 := maxY;
end;

{==============================================================================]
  <Create>
  @action: Creates TBox using top and bottom TPoint (top contains minX,minY and bottom contains maxX,maxY)
  @note: Constructor.
[==============================================================================}
constructor TBox.Create(const pTop, pBottom: TPoint); overload;
begin
  Self.Create(pTop.X, pTop.Y, pBottom.X, pBottom.Y);
end;

{==============================================================================]
  <Create>
  @action: We simply build using
  @note: Constructor.
[==============================================================================}
constructor TBox.Create(const valueX, valueY: Integer); overload;
begin
  Self.Create(valueX, valueY, valueX, valueY);
end;

{==============================================================================]
  <Create>
  @action: Creates TBox using target TPoint
  @note: Constructor.
[==============================================================================}
constructor TBox.Create(const target: TPoint); overload;
begin
  Self.Create(target.X, target.Y, target.X, target.Y);
end;

{==============================================================================]
  <Create>
  @action: We simply build using value.
  @note: Constructor.
[==============================================================================}
constructor TBox.Create(const value: Integer); overload;
begin
  Self.Create(value, value, value, value);
end;

{==============================================================================]
  <Create>
  @action: Initializes a TBox instance from horizontal and vertical range bounds.
  @note: Delegates to the four-coordinate constructor using xArea and yArea start/stop values.
[==============================================================================}
constructor TBox.Create(const xArea, yArea: TRange); overload;
begin
  Self.Create(xArea.start, yArea.start, xArea.stop, yArea.stop);
end;

{==============================================================================]
  <Create>
  @action: Creates TBox(0,0,0,0).
  @note: None
[==============================================================================}
function TBoxHelper.Create: TBox; overload;
begin
  Self.X1 := 0;
  Self.Y1 := 0;
  Self.X2 := 0;
  Self.Y2 := 0;
  Result := Self;
end;

{==============================================================================]
  <Establish>
  @action: Sets the box coordinates explicitly and returns the resulting area.
  @note: Assigns X1, Y1, X2, and Y2 directly without normalizing or validating ordering.
[==============================================================================}
function TBox.Establish(const aX1, aY1, aX2, aY2: Integer): Integer; overload;
begin
  Self.X1 := aX1;
  Self.Y1 := aY1;
  Self.X2 := aX2;
  Self.Y2 := aY2;
  Result := Self.Area;
end;

{==============================================================================]
  <Establish>
  @action: Sets the box bounds from top-left and bottom-right points and returns the resulting area.
  @note: Delegates to Establish(aTopLeft.X, aTopLeft.Y, aBottomRight.X, aBottomRight.Y) without reordering.
[==============================================================================}
function TBox.Establish(const aTopLeft, aBottomRight: TPoint): Integer; overload;
begin
  Result := Self.Establish(aTopLeft.X, aTopLeft.Y, aBottomRight.X, aBottomRight.Y);
end;

{==============================================================================]
  <Establish>
  @action: Initializes all coordinates to the same value and returns the resulting area.
  @note: Delegates to Establish(aFields, aFields, aFields, aFields); defaults to 0 when omitted.
[==============================================================================}
function TBox.Establish(const aFields: Integer = 0): Integer; overload;
begin
  Result := Self.Establish(aFields, aFields, aFields, aFields);
end;

{==============================================================================]
  <Establish>
  @action: Copies coordinates from another box and returns the resulting area.
  @note: Delegates to Establish(aBox.X1, aBox.Y1, aBox.X2, aBox.Y2).
[==============================================================================}
function TBox.Establish(const aBox: TBox): Integer; overload;
begin
  Result := Self.Establish(aBox.X1, aBox.Y1, aBox.X2, aBox.Y2);
end;

{==============================================================================]
  <Forge>
  @action: Constructs a normalized bounding box from two corner points.
  @note: Orders X and Y coordinates using Min/Max so (X1, Y1) is the top-left
         corner and (X2, Y2) is the bottom-right corner; mutates Self and
         returns it for chaining.
[==============================================================================}
function TBox.Forge(const A, B: TPoint): TBox; overload;
begin
  Self.X1 := Min(A.X, B.X);
  Self.Y1 := Min(A.Y, B.Y);
  Self.X2 := Max(A.X, B.X);
  Self.Y2 := Max(A.Y, B.Y);
  Result := Self;
end;

{==============================================================================]
  <Form>
  @action: Creates box to point, with size for width and height.
  @note: None.
[==============================================================================}
function TBox.Form(const pt: TPoint; const size: Integer = 1): TBox; overload;
begin
  Self.X1 := pt.X;
  Self.Y1 := pt.Y;
  Self.X2 := (pt.X + (size - 1));
  Self.Y2 := (pt.Y + (size - 1));
  Result := Self;
end;

{==============================================================================]
  <Form>
  @action: Creates box to point, with width and height.
  @note: None.
[==============================================================================}
function TBox.Form(const pt: TPoint; const width, height: Integer): TBox; overload;
begin
  Self.X1 := pt.X;
  Self.Y1 := pt.Y;
  Self.X2 := (pt.X + (width - 1));
  Self.Y2 := (pt.Y + (height - 1));
  Result := Self;
end;

{==============================================================================]
  <Init>
  @action: Initializes the current TRange with the specified X1, Y1, X2, Y2 values.
           Also returns the initialized record so it can be assigned in-line.
  @note: Useful for initializing a TBox instance and simultaneously returning it
         for assignment. Example: a := b.Init(2,2,8,8);
[==============================================================================}
function TBox.Init(const bX1, bY1, bX2, bY2: Integer): TBox; overload;
begin
  Self.X1 := bX1;
  Self.Y1 := bY1;
  Self.X2 := bX2;
  Self.Y2 := bY2;
  Result.X1 := bX1;
  Result.Y1 := bY1;
  Result.X2 := bX2;
  Result.Y2 := bY2;
end;

{==============================================================================]
  <Init>
  @action: Initializes the current TBox as a copy of another TBox.
           Also returns the copied record.
  @note: Useful for copying values from an existing TBox while allowing in-line assignment.
         Example: a := b.Init(c);
[==============================================================================}
function TBox.Init(const b: TBox): TBox; overload;
begin
  Self := b;
  Result := b;
end;

{==============================================================================]
  <Init>
  @action: Initializes the current TBox with all X1, Y1, X2, Y2 set to the same value.
           Also returns the initialized record.
  @note: The parameter has a default of 0, allowing zero-initialization.
         Example: a := b.Init; or a := b.Init(5);
[==============================================================================}
function TBox.Init(const val: Integer = 0): TBox; overload;
begin
  Self.X1 := val;
  Self.Y1 := val;
  Self.X2 := val;
  Self.Y2 := val;
  Result.X1 := val;
  Result.Y1 := val;
  Result.X1 := val;
  Result.Y2 := val;
end;

{==============================================================================]
  <Init>
  @action: Initializes the current TBox as a copy with TPoint.
           Also returns the copied record.
  @note: Useful for copying values from an existing TBox while allowing in-line assignment.
         Example: a := b.Init(p);
[==============================================================================}
function TBox.Init(const p: TPoint): TBox; overload;
begin
  Self.X1 := p.X;
  Self.Y1 := p.Y;
  Self.X2 := p.X;
  Self.Y2 := p.Y;
  Result.X1 := p.X;
  Result.Y1 := p.Y;
  Result.X1 := p.X;
  Result.Y2 := p.Y;
end;

{==============================================================================]
  <Init>
  @action: Initializes the current TBox as a copy with Top-Left and Bottom-Right TPoints.
           Also returns the copied record.
  @note: Useful for copying values from an existing TBox while allowing in-line assignment.
         Example: a := b.Init(c, d);
[==============================================================================}
function TBox.Init(const TL, BR: TPoint): TBox; overload;
begin
  Self.X1 := TL.X;
  Self.Y1 := TL.Y;
  Self.X2 := BR.X;
  Self.Y2 := BR.Y;
  Result.X1 := TL.X;
  Result.Y1 := TL.Y;
  Result.X1 := BR.X;
  Result.Y2 := BR.Y;
end;

{==============================================================================]
  <Init>
  @action: Initializes TBox fields from horizontal and vertical range bounds and returns the initialized TBox.
  @note: Assigns X1, Y1, X2, Y2 on Self and Result; note that line 7 in the snippet assigns yArea.stop to Result.X1 instead of Result.X2.
[==============================================================================}
function TBox.Init(const xArea, yArea: TRange): TBox; overload;
begin
  Self.X1 := xArea.start;
  Self.Y1 := yArea.start;
  Self.X2 := xArea.stop;
  Self.Y2 := yArea.stop;
  Result.X1 := xArea.start;
  Result.Y1 := yArea.start;
  Result.X1 := xArea.stop;
  Result.Y2 := yArea.stop;
end;

{==============================================================================]
  <Make>
  @action: Creates TBox from pt by radius used for width and height.
  @note: None.
[==============================================================================}
function TBox.Make(const pt: TPoint; const wRadius, hRadius: Integer): TBox; overload;
begin
  Self.X1 := (pt.X - wRadius);
  Self.Y1 := (pt.Y - hRadius);
  Self.X2 := (pt.X + wRadius);
  Self.Y2 := (pt.Y + hRadius);
  Result := Self;
end;

{==============================================================================]
  <Make>
  @action: Creates TBox from pt by radius used for width and height.
  @note: None.
[==============================================================================}
function TBox.Make(const pt: TPoint; const radius: Integer = 0): TBox; overload;
begin
  Result := Self.Make(pt, radius, radius);
end;

{==============================================================================]
  <Mould>
  @action: Creates a normalized bounding box from two corner points.
  @note: Static/class factory counterpart to TBox.Forge; orders X and Y with
         Min/Max so (X1, Y1) is top-left and (X2, Y2) is bottom-right without
         mutating an existing instance.
[==============================================================================}
class function TBox.Mould(const A, B: TPoint): TBox; overload;
begin
  Result.X1 := Min(A.X, B.X);
  Result.Y1 := Min(A.Y, B.Y);
  Result.X2 := Max(A.X, B.X);
  Result.Y2 := Max(A.Y, B.Y);
end;

function Box(const bX1, bY1, bX2, bY2: Integer): TBox; overload;
begin
  Result.X1 := bX1;
  Result.Y1 := bY1;
  Result.X2 := bX2;
  Result.Y2 := bY2;
end;

function Box(const val: Integer = 0): TBox; overload;
begin
  Result.X1 := val;
  Result.Y1 := val;
  Result.X2 := val;
  Result.Y2 := val;
end;

function B(const XS, YS, XE, YE: Integer): TBox; overload;
begin
  Result.X1 := XS;
  Result.Y1 := YS;
  Result.X2 := XE;
  Result.Y2 := YE;
end;

function B(const val: Integer = 0): TBox; overload;
begin
  Result.X1 := val;
  Result.Y1 := val;
  Result.X2 := val;
  Result.Y2 := val;
end;
{$ENDIF}
