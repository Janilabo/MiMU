{$IFDEF HELPERS}
function Portion(const sIndexes: TRange): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Portion>
  @action: Returns a new MArray containing the slice of Self specified by
           sIndexes, reversing the order when sIndexes is descending.
  @note: Uses Copy with sIndexes.Size elements; copies from
         sIndexes.start when Asceal is True, or from sIndexes.stop and applies
         Reversed when False.
[==============================================================================}
function MArrayHelper.Portion(const sIndexes: TRange): MArray; overload;
var
  s: Integer;
begin
  s := Result.SetSize(sIndexes.Size);
  Move(Self[sIndexes.Minimum], Result[0], (s * SizeOf(MType)));
  if sIndexes.Descending then
    Result.Reverse;
end;
{$ENDIF}
