{$IFDEF HELPERS}
function Distances(const target: TPoint; const metric: TMetrics = dmEuclidean): TDoubleArray; overload;
function Distancia(const target: TPoint; const metric: TMetrics = dmEuclidean): TDoubleArray; overload;
function Dists(const target: TPoint; const metric: TMetrics = dmEuclidean): TDoubleArray; overload;
function Distantia(const target: TPoint; const metric: TMetrics = dmEuclidean): TDoubleArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <Distances>
  @action: Calculates distances from each point in the array to a target point using the specified distance metric.
  @note: Returns an empty array if the source array has no elements. Defaults to Euclidean distance when `metric` is omitted.
[==============================================================================}
function TPointArrayHelper.Distances(const target: TPoint; const metric: TMetrics = dmEuclidean): TDoubleArray; overload;
var
  i: Integer;
begin
  if (Result.SetSize(Self.Length) > 0) then
  case metric of
    dmHypotEuclidean:
    for i := 0 to High(Self) do
      Result[i] := Self[i].HypotEuclidean(target);
    dmEuclidean:
    for i := 0 to High(Self) do
      Result[i] := Self[i].Euclidean(target);
    dmEuclidean2:
    for i := 0 to High(Self) do
      Result[i] := Self[i].Euclidean2(target);
    dmSquaredEuclidean:
    for i := 0 to High(Self) do
      Result[i] := Self[i].SquaredEuclidean(target);
    dmManhattan:
    for i := 0 to High(Self) do
      Result[i] := Self[i].Manhattan(target);
    dmChebyshev:
    for i := 0 to High(Self) do
      Result[i] := Self[i].Chebyshev(target);
    dmMinkowski:
    for i := 0 to High(Self) do
      Result[i] := Self[i].Minkowski(target);
    dmMaxMinChebyshev:
    for i := 0 to High(Self) do
      Result[i] := Self[i].MaxMinChebyshev(target);
    dmOctile:
    for i := 0 to High(Self) do
      Result[i] := Self[i].Octile(target);
  end;
end;

{==============================================================================]
  <Distancia>
  @action: Calculates the distance from each point in the array to a target point using a two-ended converging loop.
  @note: Advances low and high indices inward simultaneously, handles an odd-length center element when `l = h`,
         and falls back to `Euclidean(target)` in `else` (no default value on `metric`).
[==============================================================================}
function TPointArrayHelper.Distancia(const target: TPoint; const metric: TMetrics): TDoubleArray; overload;
var
  l, h: Integer;
begin
  l := -1;
  h := Self.Length;
  if (Result.SetSize(h) > 0) then
  case metric of
    dmHypotEuclidean:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].HypotEuclidean(target);
        Result[h] := Self[h].HypotEuclidean(target);
      end;
      if (l = h) then
        Result[l] := Self[l].HypotEuclidean(target);
    end;
    dmEuclidean2:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].Euclidean2(target);
        Result[h] := Self[h].Euclidean2(target);
      end;
      if (l = h) then
        Result[l] := Self[l].Euclidean2(target);
    end;
    dmSquaredEuclidean:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].SquaredEuclidean(target);
        Result[h] := Self[h].SquaredEuclidean(target);
      end;
      if (l = h) then
        Result[l] := Self[l].SquaredEuclidean(target);
    end;
    dmManhattan:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].Manhattan(target);
        Result[h] := Self[h].Manhattan(target);
      end;
      if (l = h) then
        Result[l] := Self[l].Manhattan(target);
    end;
    dmChebyshev:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].Chebyshev(target);
        Result[h] := Self[h].Chebyshev(target);
      end;
      if (l = h) then
        Result[l] := Self[l].Chebyshev(target);
    end;
    dmMinkowski:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].Minkowski(target);
        Result[h] := Self[h].Minkowski(target);
      end;
      if (l = h) then
        Result[l] := Self[l].Minkowski(target);
    end;
    dmMaxMinChebyshev:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].MaxMinChebyshev(target);
        Result[h] := Self[h].MaxMinChebyshev(target);
      end;
      if (l = h) then
        Result[l] := Self[l].MaxMinChebyshev(target);
    end;
    dmOctile:
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].Octile(target);
        Result[h] := Self[h].Octile(target);
      end;
      if (l = h) then
        Result[l] := Self[l].Octile(target);
    end;
  else
    begin
      while (l.Increment < h.Decrement) do
      begin
        Result[l] := Self[l].Euclidean(target);
        Result[h] := Self[h].Euclidean(target);
      end;
      if (l = h) then
        Result[l] := Self[l].Euclidean(target);
    end;
  end;
end;

{==============================================================================]
  <Dists>
  @action: Calculates the distance from each point in the array to a target point using a 4x loop-unrolled traversal.
  @note: Processes elements in blocks of 4 while `(i + 3) < l`, finishes remaining items in a tail loop,
         and falls back to `Euclidean(target)` in `else` (no default value on `metric`).
[==============================================================================}
function TPointArrayHelper.Dists(const target: TPoint; const metric: TMetrics): TDoubleArray; overload;
var
  i, l: Integer;
begin
  i := 0;
  l := Result.SetSize(Self.Length);
  if (l > 0) then
  case metric of
    dmHypotEuclidean:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].HypotEuclidean(target);
        Result[i + 1] := Self[i + 1].HypotEuclidean(target);
        Result[i + 2] := Self[i + 2].HypotEuclidean(target);
        Result[i + 3] := Self[i + 3].HypotEuclidean(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].HypotEuclidean(target);
        Inc(i);
      end;
    end;
    dmEuclidean2:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].Euclidean2(target);
        Result[i + 1] := Self[i + 1].Euclidean2(target);
        Result[i + 2] := Self[i + 2].Euclidean2(target);
        Result[i + 3] := Self[i + 3].Euclidean2(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].Euclidean2(target);
        Inc(i);
      end;
    end;
    dmSquaredEuclidean:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].SquaredEuclidean(target);
        Result[i + 1] := Self[i + 1].SquaredEuclidean(target);
        Result[i + 2] := Self[i + 2].SquaredEuclidean(target);
        Result[i + 3] := Self[i + 3].SquaredEuclidean(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].SquaredEuclidean(target);
        Inc(i);
      end;
    end;
    dmManhattan:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].Manhattan(target);
        Result[i + 1] := Self[i + 1].Manhattan(target);
        Result[i + 2] := Self[i + 2].Manhattan(target);
        Result[i + 3] := Self[i + 3].Manhattan(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].Manhattan(target);
        Inc(i);
      end;
    end;
    dmChebyshev:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].Chebyshev(target);
        Result[i + 1] := Self[i + 1].Chebyshev(target);
        Result[i + 2] := Self[i + 2].Chebyshev(target);
        Result[i + 3] := Self[i + 3].Chebyshev(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].Chebyshev(target);
        Inc(i);
      end;
    end;
    dmMinkowski:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].Minkowski(target);
        Result[i + 1] := Self[i + 1].Minkowski(target);
        Result[i + 2] := Self[i + 2].Minkowski(target);
        Result[i + 3] := Self[i + 3].Minkowski(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].Minkowski(target);
        Inc(i);
      end;
    end;
    dmMaxMinChebyshev:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].MaxMinChebyshev(target);
        Result[i + 1] := Self[i + 1].MaxMinChebyshev(target);
        Result[i + 2] := Self[i + 2].MaxMinChebyshev(target);
        Result[i + 3] := Self[i + 3].MaxMinChebyshev(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].MaxMinChebyshev(target);
        Inc(i);
      end;
    end;
    dmOctile:
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].Octile(target);
        Result[i + 1] := Self[i + 1].Octile(target);
        Result[i + 2] := Self[i + 2].Octile(target);
        Result[i + 3] := Self[i + 3].Octile(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].Octile(target);
        Inc(i);
      end;
    end;
  else
    begin
      while ((i + 3) < l) do
      begin
        Result[i] := Self[i].Euclidean(target);
        Result[i + 1] := Self[i + 1].Euclidean(target);
        Result[i + 2] := Self[i + 2].Euclidean(target);
        Result[i + 3] := Self[i + 3].Euclidean(target);
        Inc(i, 4);
      end;
      while (i < l) do
      begin
        Result[i] := Self[i].Euclidean(target);
        Inc(i);
      end;
    end;
  end;
end;

{==============================================================================]
  <Distantia>
  @action: Calculates the distance from each point to target.
  @note: Inline math per metric (no per-point method call).
[==============================================================================}
function TPointArrayHelper.Distantia(const target: TPoint; const metric: TMetrics = dmEuclidean): TDoubleArray; overload;
var
  i: Integer;
  x, y, h, v: Int64;
  c: Double;
begin
  if (Result.SetSize(Self.Length) > 0) then
  case metric of
    dmHypotEuclidean:
    for i := 0 to High(Self) do
    begin
      x := (Self[i].X - target.X);
      y := (Self[i].Y - target.Y);
      Result[i] := Hypot(x, y);
    end;
    dmEuclidean2:
    for i := 0 to High(Self) do
    begin
      x := (Self[i].X - target.X);
      y := (Self[i].Y - target.Y);
      Result[i] := Sqrt(Power(x, 2) + Power(y, 2));
    end;
    dmSquaredEuclidean:
    for i := 0 to High(Self) do
    begin
      x := (Self[i].X - target.X);
      y := (Self[i].Y - target.Y);
      Result[i] := ((x * x) + (y * y));
    end;
    dmManhattan:
    for i := 0 to High(Self) do
      Result[i] := (Abs(Self[i].X - target.X) + Abs(Self[i].Y - target.Y));
    dmChebyshev, dmMaxMinChebyshev:
    for i := 0 to High(Self) do
    begin
      h := Abs(Self[i].X - target.X);
      v := Abs(Self[i].Y - target.Y);
      if (h > v) then
        Result[i] := h
      else
        Result[i] := v;
    end;
    dmMinkowski:
    for i := 0 to High(Self) do
    begin
      h := Abs(Self[i].X - target.X);
      v := Abs(Self[i].Y - target.Y);
      Result[i] := Power(Power(h, 2.0) + Power(v, 2.0), (1 / 2.0));
    end;
    dmOctile:
    begin
      c := (Sqrt(2) - 1);
      for i := 0 to High(Self) do
      begin
        h := Abs(Self[i].X - target.X);
        v := Abs(Self[i].Y - target.Y);
        if (h > v) then
          Result[i] := (h + c * v)
        else
          Result[i] := (v + c * h);
      end;
    end;
  else
    for i := 0 to High(Self) do
    begin
      x := (Self[i].X - target.X);
      y := (Self[i].Y - target.Y);
      Result[i] := Sqrt((x * x) + (y * y));
    end;
  end;
end;
{$ENDIF}