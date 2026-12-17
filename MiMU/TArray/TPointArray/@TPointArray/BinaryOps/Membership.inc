{$IFDEF HELPERS}
function BinaryContains(const cX, cY: Integer): Boolean; overload;
function BinaryMember(const cX, cY: Integer): Boolean; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <BinaryContains>
  @action: Checks whether a point with coordinates (cX, cY) exists in a sorted
           point array using binary search, returning True if found and False
           otherwise.
  @note: Assumes `Self` is pre-sorted lexicographically by (Y, X) (primary key
         Y, tie-breaker X); runs in O(log n) time and O(1) memory, and
         returns False immediately on an empty array without requiring a
         pre-check.
[==============================================================================}
function TPointArrayHelper.BinaryContains(const cX, cY: Integer): Boolean; overload;
var
  l, h, m: Integer;
begin
  l := 0;
  h := High(Self);
  while (l <= h) do
  begin
    m := ((l + h) shr 1);
    if ((Self[m].Y < cY) or ((Self[m].Y = cY) and (Self[m].X < cX))) then
      l := (m + 1)
    else if ((Self[m].Y = cY) and (Self[m].X = cX)) then
      Exit(True)
    else
      h := (m - 1);
  end;
  Result := False;
end;

{==============================================================================]
  <BinaryMember>
  @action: Checks whether a point with coordinates (cX, cY) exists in a sorted
           point array, returning True if found and False otherwise.
  @note: Delegates to `Self.BinaryIndex(cX, cY)` and tests for a non-negative
         index (`> -1`); inherits its O(log n) time, O(1) memory, and
         ascending (Y, X) sort-order requirement.
[==============================================================================}
function TPointArrayHelper.BinaryMember(const cX, cY: Integer): Boolean; overload;
begin
  Result := (Self.BinaryIndex(cX, cY) > -1);
end;
{$ENDIF}
