{$IFDEF HELPERS}
function DropTo(const target: MType): Boolean; overload;
function GrowTo(const target: MType): Boolean; overload;
function LowerTo(const target: MType): Boolean; overload;
function RaiseTo(const target: MType): Boolean; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <DropTo>
  @action: Lowers the current value to target if target is strictly less.
  @note: Returns True if Self was updated, False otherwise; leaves target unchanged.
[==============================================================================}
function MTypeHelper.DropTo(const target: MType): Boolean; overload;
begin
  Result := (target < Self);
  if Result then
    Self := target;
end;

{==============================================================================]
  <GrowTo>
  @action: Raises the current value to target if target is strictly greater.
  @note: Returns True if Self was updated, False otherwise; leaves target unchanged.
[==============================================================================}
function MTypeHelper.GrowTo(const target: MType): Boolean; overload;
begin
  Result := (target > Self);
  if Result then
    Self := target;
end;

{==============================================================================]
  <LowerTo>
  @action: Sets the current value to the minimum of itself and target.
  @note: Returns True if Self equals target afterward (including when already equal); leaves target unchanged.
[==============================================================================}
function MTypeHelper.LowerTo(const target: MType): Boolean; overload;
begin
  Self := Min(Self, target);
  Result := (Self = target);
end;

{==============================================================================]
  <RaiseTo>
  @action: Sets the current value to the maximum of itself and target.
  @note: Returns True if Self equals target afterward (including when already equal); leaves target unchanged.
[==============================================================================}
function MTypeHelper.RaiseTo(const target: MType): Boolean; overload;
begin
  Self := Max(Self, target);
  Result := (Self = target);
end;
{$ENDIF}
