{$IFDEF HELPERS}
function Portion(const sIndexes: TRange): MArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Portion>
  @action: Copies a range-defined slice from the array into a new array
  @note: Respects range direction; reverses result if range is descending	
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
