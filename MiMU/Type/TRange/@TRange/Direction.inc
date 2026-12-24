{$IFDEF METHODS}
function Ascign: Integer; overload;
function Bias: Integer; overload;
function Descign: Integer; overload;
function Dir: Integer; overload;
function Directa: Integer; overload;
function Direction: Integer; overload;
function Drift: Integer; overload;
function Flow: Integer; overload;
function Ordering: Integer; overload;
function Orientation: Integer; overload;
function Phase: Integer; overload;
function Polarity: Integer; overload;
function Sgn: Integer; overload;
function Sift: Integer; overload;
function Signa: Integer; overload;
function Signal: Integer; overload;
function Signified: Integer; overload;
function Signify: Integer; overload;
function Signum: Integer; overload;
function Signumize: Integer; overload;
function Slope: Integer; overload;
function State: Integer; overload;
function Status: Integer; overload;
function Step: Integer; overload;
function Step(const index: Integer): Integer; overload;
function Stepping: Integer; overload;
function Stride: Integer; overload;
function Trend: Integer; overload;
function Way: Integer; overload;
function Wind: Integer; overload;
function Winding: Integer; overload;
function Winds: Integer; overload;
function Windy: Integer; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Ascign>
  @action: Returns the binary ascending sign (1 or 0).
  @note: Logic: Ord(Stop > Start).
         Used to weigh ascending-specific calculations.
[==============================================================================}
function TRange.Ascign: Integer; overload;
begin
  Result := Ord(Self.stop > Self.start);
end;

{==============================================================================]
  <Bias>
  @action: Returns a comparative bias representing the range direction: 
           1 if start > stop, -1 if start < stop, and 0 if equal.
  @note: Uses boolean-to-integer type casting to perform a branchless 
         subtraction. Note that this returns the inverse of the <Dir> method.
[==============================================================================}
function TRange.Bias: Integer; overload;
begin
  Result := (Integer(Self.start > Self.stop) - Integer(Self.start < Self.stop));
end;

{==============================================================================]
  <Descign>
  @action: Returns the binary descending sign (1 or 0).
  @note: Logic: Ord(Start > Stop).
         Used to weigh descending-specific calculations.
[==============================================================================}
function TRange.Descign: Integer; overload;
begin
  Result := Ord(Self.start > Self.stop);
end;

{==============================================================================]
  <Dir>
  @action: Returns the normalized direction of the range: 1 for ascending, 
           -1 for descending, and 0 for singular ranges.
  @note: Uses a branchless sign-bit extraction (shr 31) to index into a 
         constant map, avoiding conditional jumps for the result calculation.
[==============================================================================}
function TRange.Dir: Integer; overload;
const
  DIR_MAP: array[0..1] of Integer = (1, -1);
begin
  if Self.Singular then
    Exit(0);
  Result := DIR_MAP[Cardinal(Self.Delta) shr 31];
end;

{==============================================================================]
  <Directa>
  @action: Compares Self.stop to Self.start and returns the range direction sign (-1, 0, or 1).
  @note:  1  => ascending  (stop > start)
         -1  => descending (stop < start)
          0  => degenerate (stop = start)
[==============================================================================}
function TRange.Directa: Integer; overload;
begin
  Result := Self.stop.Compare(Self.start); 
end;

{==============================================================================]
  <Direction>
  @action: Returns the orientation of the range.
  @note: 1  => descending (stop > start)
        -1  => ascending  (start > stop)
         0  => degenerate (start = stop)
[==============================================================================}
function TRange.Direction: Integer; overload;
begin
  Result := Sign(Self.Delta);
end;

{==============================================================================]
  <Drift>
  @action: Returns the "drift" or raw displacement of the range, effectively 
           normalizing the Delta.
  @note: Uses a modulo operation against (Abs(Delta) + 1). For any integer n, 
         n mod (abs(n) + 1) returns n. This preserves the magnitude and sign 
         of Delta while explicitly handling singular ranges as zero.
[==============================================================================}
function TRange.Drift: Integer; overload;
begin
  if Self.Singular then
    Exit(0);
  Result := Self.Delta;
  Result := (Result mod (Abs(Result) + 1));
end;

{==============================================================================]
  <Flow>
  @action: Returns the numeric flow direction of the range based on the
           difference between Stop and Start.
  @note:
    The result is the normalized sign of (Stop - Start):
       1  => increasing  (Stop > Start)
      -1  => decreasing  (Stop < Start)
       0  => neutral     (Stop = Start)
    The magnitude of the range is not returned, only its directional
    tendency.
[==============================================================================}
function TRange.Flow: Integer; overload;
var
  d: Integer;
begin
  d := (Self.stop - Self.start);
  Result := (d div (Abs(d) + Ord(d = 0)));
end;

{==============================================================================]
  <Ordering>
  @action: Returns an integer indicating the order of the range.
  @note:
    - Returns 1 if the range is ascending (start < stop).
    - Returns 0 if the range is singular (start = stop).
    - Returns -1 if the range is descending (start > stop).
    - Useful for quickly determining range direction in calculations or iterations.
[==============================================================================}
function TRange.Ordering: Integer; overload;
begin
  Result := (Ord(Self.start < Self.stop) - Ord(Self.start > Self.stop));
end;

{==============================================================================]
  <Orientation>
  @action: Returns +1 if the range is ascending or degenerate (Stop >= Start),
           and -1 if the range is descending (Stop < Start).
  @note: Useful for determining iteration direction or orientation of the range.
[==============================================================================}
function TRange.Orientation: Integer; overload;
begin
  Result := IfThen((Self.stop < Self.start), -1, 1);
end;

{==============================================================================]
  <Phase>
  @action: Returns the directional phase of the range as a non-zero sign 
           indicator: 1 for positive (ascending) or -1 for negative (descending).
  @note: Uses a bitwise shift to extract the sign bit and an 'OR 1' operation 
         to force a non-zero result. Note: Singular ranges will return 1.
[==============================================================================}
function TRange.Phase: Integer; overload;
begin
  Result := (((Self.Delta shr 31) * -2) + 1);
end; 

{==============================================================================]
  <Polarity>
  @action: Returns the directional polarity of the range.
           +1 if Start < Stop (ascending),
           -1 if Start > Stop (descending),
            0 if Start = Stop (degenerate range).
  @note: Indicates ordering direction only; independent of magnitude or length.
         Equivalent to Sign(Stop - Start).
[==============================================================================}
function TRange.Polarity: Integer; overload;
begin
  if (Self.start < Self.stop) then
    Result := 1
  else if (Self.start > Self.stop) then
    Result := -1
  else
    Result := 0;
end;

{==============================================================================]
  <Sgn>
  @action: Returns the signum of the range delta (Stop - Start).
           +1 if Start < Stop,
           -1 if Start > Stop,
            0 if Start = Stop.
  @note: Equivalent to sgn(Stop - Start).
         Indicates ordering direction only; independent of span magnitude.
         Implemented branchlessly via ordinal boolean evaluation.
[==============================================================================}
function TRange.Sgn: Integer; overload;
begin
  Result := (Ord(Self.start < Self.stop) - Ord(Self.start > Self.stop));
end;

{==============================================================================]
  <Sift>
  @action: Filters the range's displacement to isolate its unit direction 
           (1, -1, or 0) using nested selection.
  @note: Uses a functional approach with IfThen. This is often optimized 
         by modern compilers into branchless CMOV (Conditional Move) 
         instructions, providing a clean syntax with efficient execution.
[==============================================================================}
function TRange.Sift: Integer; overload;
begin
  Result := Self.Delta;
  Result := IfThen((Result > 0), 1, IfThen((Result < 0), -1, 0));
end;

{==============================================================================]
  <Signa>
  @action: Returns the unit sign of the range (1, -1, or 0) using a 
           conditional arithmetic approach.
  @note: A variation of <Signal> that uses a simple inequality check (Result <> 0) 
         to prevent division by zero, rather than calling the Singular.
[==============================================================================}
function TRange.Signa: Integer; overload;
begin
  Result := Self.Delta;
  if (Result <> 0) then
    Result := (Result div Abs(Result));
end;

{==============================================================================]
  <Signal>
  @action: Normalizes the range's displacement to a unit sign value (1 or -1).
  @note: Uses a standard mathematical approach (x / |x|) to determine 
         direction. Explicitly returns 0 for singular ranges to avoid 
         division by zero errors.
[==============================================================================}
function TRange.Signal: Integer; overload;
begin
  if Self.Singular then
    Exit(0);
  Result := Self.Delta;
  Result := (Result div Abs(Result));
end;

{==============================================================================]
  <Signify>
  @action: Returns the mathematical sign of the range's Delta: 1 if ascending, 
           -1 if descending, and 0 if singular.
  @note: Implements a branchless signum function using dual sign-bit 
         extraction via logical shifts (shr 31).
[==============================================================================}
function TRange.Signify: Integer; overload;
begin
  Result := Self.Delta;
  Result := Integer(LongWord(-Result) shr 31) - Integer(LongWord(Result) shr 31);
end;

{==============================================================================]
  <Signified>
  @action: Returns the unit sign of the range (1, -1, or 0) using an indexed 
           lookup table.
  @note: Maps the range's direction to a constant array index. This is an 
         "extreme branchless" technique that eliminates arithmetic logic 
         in favor of a direct memory fetch, ensuring consistent execution 
         time regardless of the Delta's value.
[==============================================================================}
function TRange.Signified: Integer; overload;
const
  SIGN_TABLE: array[0..2] of Integer = (-1, 0, 1);
begin
  Result := Self.Delta;
  Result := SIGN_TABLE[Ord(Result > 0) - Ord(Result < 0) + 1];
end;

{==============================================================================]
  <Signum>
  @action: Returns the directional sign of the range.
           +1 if the range is ascending (stop > start),
           -1 if descending (stop < start),
           0 if start = stop.
  @note: Useful for determining the trend or direction of the range without
         caring about the magnitude. Does not include endpoints count.
[==============================================================================}
function TRange.Signum: Integer; overload;
begin
  if Self.Singular then
    Result := 0
  else
    Result := ((Self.stop - Self.start) div Abs(Self.start - Self.stop));
end;

{==============================================================================]
  <Signumize>
  @action: Normalizes the range's displacement to a mathematical signum 
           value: 1 (positive), -1 (negative), or 0 (singular).
  @note: Employs a unique boolean-to-integer casting trick. By casting the 
         results of (Delta > 0) and (Delta < 0) to integers and applying 
         a unary negation to the "less than" side, it creates a 
         branchless -1, 0, or 1 result.
[==============================================================================}
function TRange.Signumize: Integer; overload;
begin
  Result := Self.Delta;
  Result := (Integer(Result > 0)) or -(Integer(Result < 0));
end;

{==============================================================================]
  <Slope>
  @action: Returns the slope (direction) of the range.
           +1 if the range is ascending (stop > start),
           -1 if descending (stop < start),
           0 if start = stop.
  @note: Useful for determining the trend of the range without considering magnitude.
         Equivalent to Signum in behavior; purely indicates direction.
[==============================================================================}
function TRange.Slope: Integer; overload;
begin
  if Self.Singular then
    Result := 0
  else if (Self.stop > Self.start) then
    Result := 1
  else
    Result := -1;
end;

{==============================================================================]
  <State>
  @action: Determines the directional state of the range.
           Returns the sign of (Stop - Start):
            1   if Stop > Start  (ascending range)
           -1   if Stop < Start  (descending range)
            0   if Stop = Start  (single-value range)
  @note:
    - The result is derived from the arithmetic difference
      (Stop - Start).
    - No normalization of Start and Stop is performed.
    - The magnitude of the range is not returned, only its direction.
[==============================================================================}
function TRange.State: Integer; overload;
begin
  Result := Self.Delta;
  if (Result > 0) then
    Result := 1
  else if (Result < 0) then
    Result := -1;
end;

{==============================================================================]
  <Status>
  @action: Returns the directional status of the range.
           Indicates the progression of the range based on the Delta value:
            1  => ascending  (Stop > Start)
           -1  => descending (Stop < Start)
            0  => degenerate (Stop = Start)
  @note:
    - The result is derived from Self.Delta (Stop - Start).
    - Only the direction is returned; the magnitude of the range is ignored.
    - Functionally equivalent to computing Sign(Stop - Start).
[==============================================================================}
function TRange.Status: Integer; overload;
begin
  case Sign(Self.Delta) of
    1: Result := 1;
    -1: Result := -1;
    0: Result := 0;
  end;
end;

{==============================================================================]
  <Step>
  @action: Returns the step direction of the range.
           The result is always either +1 or -1 and specifies the
		   direction in which the range progresses when iterated or indexed.
           +1  — ascending or single-element range (start <= stop)
           -1  — descending range (start > stop)
  @note: TRange instances are inclusive and never empty. Both ascending and
         descending ranges are valid.
         This function exists to provide a clear, readable representation of the
         range direction and is typically used by iteration, indexing (At),
         enumeration, and expansion logic.
  @seealso: Stride
[==============================================================================}
function TRange.Step: Integer; overload;
begin
  if Self.Descending then
    Exit(-1);
  Result := 1;
end;

{==============================================================================]
  <Step>
  @action: Returns the value at the specified index in the range, computed using
           Self.start and the range's stride.
           If index is out of bounds (index < 0 or index >= Size), returns
           -2147483648 (Integer.MinValue) as a sentinel value.
  @note: Formula: Result = start + index * Stride
         TRange instances are inclusive and never empty.
  @seealso: Stride
[==============================================================================}
function TRange.Step(const index: Integer): Integer; overload;
begin
  if (index < 0) or (index >= Self.Size) then
    Exit(-2147483648);
  Result := (Self.start + (index * Self.Stride));
end;

{==============================================================================]
  <Stepping>
  @action: Returns the step value for iterating over the range.
           - Returns 1 if the range is ascending.
           - Returns -1 if the range is descending.
  @note: The stepping is determined solely by the Descending property of the range.
         This method is useful when looping or performing arithmetic over the range.
[==============================================================================}
function TRange.Stepping: Integer; overload;
begin
  Result := IfThen(Self.Descending, -1, 1);
end;

{==============================================================================]
  <Stride>
  @action: Returns the stride of the range as a signed unit value.
           The result is always either +1 or -1 and represents the signed increment
           applied when moving from one element of the range to the next.
           +1  — ascending or single-element range (start <= stop)
           -1  — descending range (start > stop)
  @note: This function is functionally equivalent to Step but implemented in a
         branch-free form suitable for low-level or performance-critical code.
         The stride value is intended for use in arithmetic expressions such as:
         start + Index * Stride
         TRange instances are inclusive and never empty.
  @seealso: Step
[==============================================================================}
function TRange.Stride: Integer; overload;
begin
  Result := ((Ord(Self.Asceal) * 2) - 1);
end;

{==============================================================================]
  <Trend>
  @action: Returns the directional trend of the range.
           +1 if Stop > Start (ascending),
           -1 if Stop < Start (descending),
            0 if Stop = Start.
  @note: Computed as Sign(Stop - Start).
         Represents direction only; independent of span magnitude.
         Suitable for detecting progression without evaluating distance.
[==============================================================================}
function TRange.Trend: Integer; overload;
begin
  Result := Sign(Self.stop - Self.start);
end;

{==============================================================================]
  <Way>
  @action: Returns the unit direction of the range (1, -1, or 0).
  @note: Uses a branchless comparison approach. 
         Logic: (1 - 0) = 1, (0 - 1) = -1, (0 - 0) = 0.
[==============================================================================}
function TRange.Way: Integer; overload;
begin
  Result := Self.Delta;
  Result := (Ord(Result > 0) - Ord(Result < 0));
end;

{==============================================================================]
  <Wind>
  @action: Computes the winding direction from the sign of Delta using a
           branchless expression.
  @note:
    - Returns 1 when Delta >= 0.
    - Returns -1 when Delta < 0.
    - Zero Delta is treated as non-negative and therefore yields 1.
    - The implementation avoids conditional branching by using Ord().
[==============================================================================}
function TRange.Wind: Integer; overload;
begin
  Result := (-1 + (2 * Ord(Self.Delta >= 0)));
end;

{==============================================================================]
  <Winding>
  @action: Computes the winding direction of the range based on the sign of Delta.
           Returns +1 if Delta is negative, -1 if Delta is zero or positive.
  @note:
    - Uses a branchless approach via boolean-to-integer conversion.
    - Delta < 0  → Result =  -1
    - Delta >= 0 → Result = 1
    - The function never returns 0.
[==============================================================================}
function TRange.Winding: Integer; overload;
begin
  Result := Self.Delta;
  Result := (Ord(Result >= 0) - Ord(Result < 0));
end;

{==============================================================================]
  <Winds>
  @action: Returns the winding sign derived from Delta.
  @note:
    Result = -Sign(Delta), with zero mapped to 1.
    - Delta > 0  →  1
    - Delta < 0  →  -1
    - Delta = 0  →  1
    The function never returns 0.
[==============================================================================}
function TRange.Winds: Integer; overload;
begin
  Result := Sign(Self.Delta);
  if (Result = 0) then
    Result := 1;
end;

{==============================================================================]
  <Windy>
  @action: Determines the winding direction based solely on whether Delta
           is negative.
  @note:
    - Returns -1 when Delta < 0.
    - Returns 1 when Delta >= 0.
    - Zero Delta is treated as non-negative and therefore yields 1.
    - The function never returns 0.
[==============================================================================}
function TRange.Windy: Integer; overload;
begin
  if (Self.Delta < 0) then
    Result := -1
  else
    Result := 1;
end;
{$ENDIF}
