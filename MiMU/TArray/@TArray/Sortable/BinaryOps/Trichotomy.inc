{$IFDEF HELPERS}
function BinaryMedial(const target: MType; var iLower, iHigher: MArray; const oAscending: Boolean = True): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <BinaryMedial>
  @action: Uses binary search to partition a sorted array around `target`, returning matching elements (`= target`) while populating `iLower` (`< target`) and `iHigher` (`> target`).
  @note: Locates the matching boundary range via `BinaryBarrier` in O(log N) time and slices the matching/partitioned arrays in O(K) time (where K is the number of copied elements).
         Falls back to `BinaryBelowers` and `BinaryAbovers` when `target` is absent, supports ascending and descending order via `oAscending`, and returns `[]` with empty `iLower` and `iHigher` when the array is empty.
[==============================================================================}
function MArrayHelper.BinaryMedial(const target: MType; var iLower, iHigher: MArray; const oAscending: Boolean = True): MArray; overload;
var
  s: Integer;
  b: TRange;
begin
  SetLength(iLower, 0);
  SetLength(iHigher, 0);
  s := Self.Length;
  if (s = 0) then
    Exit([]);
  b := Self.BinaryBarrier(target, oAscending);
  if (b.start > b.stop) then
    Result := []
  else
    Result := Self.Get(b);
  case (Result.Length = 0) of
    False:
    case oAscending of
      True:
      begin
        if (b.start > 0) then
          iLower := Self.Get(TRange.Construct(0, (b.start - 1)));
        if (b.stop < (s - 1)) then
          iHigher := Self.Get(TRange.Construct((b.stop + 1), (s - 1)));
      end;
      False:
      begin
        if (b.stop < (s - 1)) then
          iLower := Self.Get(TRange.Construct((b.stop + 1), (s - 1)));
        if (b.start > 0) then
          iHigher := Self.Get(TRange.Construct(0, (b.start - 1)));
      end;
    end;
    True:
    begin
      iLower := Self.BinaryBelowers(target, oAscending);
      iHigher := Self.BinaryAbovers(target, oAscending);
    end;
  end;
end;
{$ENDIF}
