{$IFDEF HELPERS}
function Sizing: Int64; overload;
function Sizing(var sSizes: TIntegerArray): Int64; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Sizing>
  @action: Computes each box's area into sSizes and returns their total sum.
  @note: Zero-allocation overload; sums raw `Self[i].Size` values without
         deduplicating overlapping boxes or checking for per-box overflow.
[==============================================================================}
function TBoxArrayHelper.Sizing: Int64; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to High(Self) do
    Inc(Result, Self[i].Size);
end;

{==============================================================================]
  <Sizing>
  @action: Computes each box's area into sSizes and returns their total sum.
  @note: No overlap deduplication.
[==============================================================================}
function TBoxArrayHelper.Sizing(var sSizes: TIntegerArray): Int64; overload;
var
  i: Integer;
begin
  Result := 0;
  for i := 0 to sSizes.Alloc(Self.Length) do
  begin
    sSizes[i] := Self[i].Size;
    Result := (Result + sSizes[i]);
  end;
end;
{$ENDIF}
