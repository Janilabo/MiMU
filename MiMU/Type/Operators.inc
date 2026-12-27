{$IF DEFINED(RIGGED) AND DEFINED(OPERATORS)}
operator >< (const A, B: MType): MArray;
{$ENDIF}

{$IF DEFINED(RIGGED) AND DEFINED(IMPLEMENTATION)}
operator >< (const A, B: MType): MArray;
begin
  if (A = B) then
    Result := []
  else
    Result := [A, B];
end;
{$ENDIF}