{$IFDEF HELPERS}
function BCluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function BCluster(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Cluster(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
function Cluster(const radius: Double = 1.0): T2DPointArray; overload;
function Cluster(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Clusterage(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function Clusteral(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function Clustered(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
function Clustered(const radius: Double = 1.0): T2DPointArray; overload;
function Clustered(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Clusterify(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
function Clusterify(const radius: Double = 1.0): T2DPointArray; overload;
function Clusterify(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Clusterize(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
function Clusterize(const radius: Double = 1.0): T2DPointArray; overload;
function Clusterize(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Clusters(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
function Clusters(const radius: Double = 1.0): T2DPointArray; overload;
function Clusters(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Clusterz(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
function Clusterz(const radius: Double = 1.0): T2DPointArray; overload;
function Clusterz(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Clusterum(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function Clusteryx(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function Clustrix(const radius: Double; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function RCluster(const xRadius, yRadius: Integer): T2DPointArray; overload;
function RCluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function ProximityCluster(const xRadius, yRadius: Integer; const method: Integer = 0): T2DPointArray; overload;
function ProximityCluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean; const method: Integer = 0): T2DPointArray; overload;
function ToClusters(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
function ToClusters(const xRadius, yRadius: Integer): T2DPointArray; overload;
function Qluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
{$ENDIF}

{$IFDEF IMPLEMENTATION}
{==============================================================================]
  <BCluster>
  @action: Performs radius-based clustering using binary search.
           Each point is assigned to a cluster based on proximity.
  @params: -radius: Maximum distance for points to be considered neighbors.
           -metric: Distance metric (Chebyshev, Euclidean, Manhattan, etc.)
  @result: T2DPointArray where each subarray contains points of one cluster
[==============================================================================}
function TPointArrayHelper.BCluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  h, z: T2DIntegerArray;
  d, l, i, j, r, g: Integer;
  x, y, s: TRange;
  t: TPoint;
  c, q, p, v: TIntegerArray;
  procedure Enqueue(const index: Integer);
  begin
    q[s.stop.Increment] := index;
    c[index] := g;
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  d := Ceil(radius);
  SetLength(c, l);
  for i := 0 to (l - 1) do
    c[i] := -1;
  h := Self.XTo2D(v, z);
  SetLength(q, l);
  g := 0;
  for i := 0 to (l - 1) do
  begin
    if (c[i] <> -1) then
      Continue;
    s.Create(0, 0);
    q[0] := i;
    c[i] := g;
    while (s.start <= s.stop) do
    begin
      t := Self[q[s.start.Increase]];
      y := v.BinaryRange(TRange.Construct((t.Y - d), (t.Y + d)));
      if not y.Employs(-1) then
      for r := y.start to y.stop do
      begin
        x := h[r].BinaryRange(TRange.Construct((t.X - d), (t.X + d)));
        if not x.Employs(-1) then
        for j := x.start to x.stop do
          if ((c[z[r][j]] = -1) and t.Within(Self[z[r][j]], radius, metric)) then
            Enqueue(z[r][j]);
      end;
    end;
    Inc(g);
  end;
  SetLength(p, g);
  for i := 0 to (g - 1) do
    p[i] := 0;
  for i := 0 to (l - 1) do
    Inc(p[c[i]]);
  SetLength(Result, g);
  for i := 0 to (g - 1) do
    SetLength(Result[i], p[i]);
  for i := 0 to (g - 1) do
    p[i] := 0;
  for i := 0 to (l - 1) do
    Result[c[i]][p[c[i]].Increase] := Self[i];
end;

{==============================================================================]
  <BCluster>
  @action: Performs radius-based clustering using binary search.
           Each point is assigned to a cluster based on proximity.
  @params: -radius: Maximum distance for points to be considered neighbors.
           -metric: Distance metric (Chebyshev, Euclidean, Manhattan, etc.)
  @result: T2DPointArray where each subarray contains points of one cluster
[==============================================================================}
function TPointArrayHelper.BCluster(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  h, z: T2DIntegerArray;
  l, i, j, r, g: Integer;
  x, y, s: TRange;
  t: TPoint;
  c, q, p, v: TIntegerArray;
  procedure Enqueue(const index: Integer);
  begin
    q[s.stop.Increment] := index;
    c[index] := g;
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  SetLength(c, l);
  for i := 0 to (l - 1) do
    c[i] := -1;
  h := Self.XTo2D(v, z);
  SetLength(q, l);
  g := 0;
  for i := 0 to (l - 1) do
  begin
    if (c[i] <> -1) then
      Continue;
    s.Create(0, 0);
    q[0] := i;
    c[i] := g;
    while (s.start <= s.stop) do
    begin
      t := Self[q[s.start.Increase]];
      y := v.BinaryRange(TRange.Construct((t.Y - yRadius), (t.Y + yRadius)));
      if not y.Employs(-1) then
      for r := y.start to y.stop do
      begin
        x := h[r].BinaryRange(TRange.Construct((t.X - xRadius), (t.X + xRadius)));
        if not x.Employs(-1) then
        for j := x.start to x.stop do
          if ((c[z[r][j]] = -1) and t.Within(Self[z[r][j]], xRadius, yRadius)) then
            Enqueue(z[r][j]);
      end;
    end;
    Inc(g);
  end;
  SetLength(p, g);
  for i := 0 to (g - 1) do
    p[i] := 0;
  for i := 0 to (l - 1) do
    Inc(p[c[i]]);
  SetLength(Result, g);
  for i := 0 to (g - 1) do
    SetLength(Result[i], p[i]);
  for i := 0 to (g - 1) do
    p[i] := 0;
  for i := 0 to (l - 1) do
    Result[c[i]][p[c[i]].Increase] := Self[i];
end;

{==============================================================================]
  <Cluster>
  @action: Groups the points in the array into clusters based on a given distance threshold.
  @note: Uses a grid-based breadth-first search (BFS) approach; points are added to a cluster
         if their distance from any member is less than or equal to radius.
		 Supports custom distance functions via distFunc (default is Euclidean).
[==============================================================================}
function TPointArrayHelper.Cluster(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
var
  w, h, i, j, c, r, x, y: Integer;
  d: Double;
  b, a: TBox;
  e: Boolean;
  v: T2DBooleanArray;
  g: array of T2DPointArray;
  q: TPointArray;
  z, p, n: TPoint;
begin
  case Self.Size of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(Result, 0);
  SetLength(Result, Self.Size);
  b := Self.Bounds(w, h);
  d := Max(0, radius);
  c := Ceil(d);
  SetLength(g, (w + 1), (h + 1));
  SetLength(v, (w + 1), (h + 1));
  for i := 0 to High(Self) do
  begin
    n := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    SetLength(g[n.X][n.Y], (g[n.X][n.Y].Size + 1));
    g[n.X][n.Y][High(g[n.X][n.Y])] := Self[i];
  end;
  r := 0;
  for i := 0 to High(Self) do
  begin
    n := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    if (v[n.X][n.Y] or g[n.X][n.Y].Empty) then
      Continue;
    SetLength(q, 1);
    q[0] := Self[i];
    while (q.Size > 0) do
    begin
      z := q[High(q)];
      SetLength(q, High(q));
      a.Create((z.X - c), (z.Y - c), (z.X + c), (z.Y + c)).Constraint(b);
      for y := a.Y1 to a.Y2 do
        for x := a.X1 to a.X2 do
        begin
          if v[x - b.X1][y - b.Y1] then
            Continue;
          for j := 0 to High(g[x - b.X1][y - b.Y1]) do
          begin
            p := g[x - b.X1][y - b.Y1][j];
            if (distFunc(z, p) <= d) then
            begin
              SetLength(Result[r], (Result[r].Size + 1));
              Result[r][High(Result[r])] := p;
              SetLength(q, (q.Size + 1));
              q[High(q)] := p;
              g[x - b.X1][y - b.Y1][j] := Point(-1, -1);
            end;
          end;
          e := True;
          for j := 0 to High(g[x - b.X1][y - b.Y1]) do
            if (g[x - b.X1][y - b.Y1][j].X <> -1) then
              e := False;
          if e then
            v[x - b.X1][y - b.Y1] := True;
        end;
    end;
    if (Result[r].Size > 0) then
      Inc(r);
  end;
  SetLength(Result, r);
end;

function TPointArrayHelper.Cluster(const radius: Double = 1.0): T2DPointArray; overload;
begin
  Result := Self.Cluster(radius, @Euclidean);
end;

{==============================================================================]
  <Cluster>
  @action: Groups points into clusters using separate X and Y distance limits.
  @note: Clusters are formed within rectangular (axis-aligned) bounds where the
         absolute difference in X and Y coordinates does not exceed xRadius and yRadius.
         Faster than the distance-function version but not rotation invariant.
[==============================================================================}
function TPointArrayHelper.Cluster(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  w, h, i, j, r, x, y: Integer;
  b, a: TBox;
  e: Boolean;
  v: T2DBooleanArray;
  g: array of T2DPointArray;
  q: TPointArray;
  z, p, n, d: TPoint;
begin
  case Self.Size of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(Result, 0);
  SetLength(Result, Self.Size);
  b := Self.Bounds(w, h);
  d := Point(Max(0, xRadius), Max(0, yRadius));
  SetLength(g, (w + 1), (h + 1));
  SetLength(v, (w + 1), (h + 1));
  for i := 0 to High(Self) do
  begin
    n := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    SetLength(g[n.X][n.Y], (g[n.X][n.Y].Size + 1));
    g[n.X][n.Y][High(g[n.X][n.Y])] := Self[i];
  end;
  r := 0;
  for i := 0 to High(Self) do
  begin
    n := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    if (v[n.X][n.Y] or g[n.X][n.Y].Empty) then
      Continue;
    SetLength(q, 1);
    q[0] := Self[i];
    while (q.Size > 0) do
    begin
      z := q[High(q)];
      SetLength(q, High(q));
      a.Create((z.X - d.X), (z.Y - d.Y), (z.X + d.X), (z.Y + d.Y)).Constraint(b);
      for y := a.Y1 to a.Y2 do
        for x := a.X1 to a.X2 do
        begin
          if v[x - b.X1][y - b.Y1] then
            Continue;
          for j := 0 to High(g[x - b.X1][y - b.Y1]) do
          begin
            p := g[x - b.X1][y - b.Y1][j];
            if z.Within(p, xRadius, yRadius) then
            begin
              SetLength(Result[r], (Result[r].Size + 1));
              Result[r][High(Result[r])] := p;
              SetLength(q, (q.Size + 1));
              q[High(q)] := p;
              g[x - b.X1][y - b.Y1][j] := Point(-1, -1);
            end;
          end;
          e := True;
          for j := 0 to High(g[x - b.X1][y - b.Y1]) do
            if (g[x - b.X1][y - b.Y1][j].X <> -1) then
              e := False;
          if e then
            v[x - b.X1][y - b.Y1] := True;
        end;
    end;
    if (Result[r].Size > 0) then
      Inc(r);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Clusterage>
  @action: Groups points in a TPointArray into connected clusters within a given
           radius and distance metric using divide-and-conquer spatial pairing
           and disjoint-set union-find.
  @note: Flattens Y-sorted point indices from XTo2D into o, then recursively
         merges X-sorted slices in Solve while linking candidate points within
         band [y - d .. y + d] and X range [t.X - d .. t.X + d] (where
         d = Max(0, Ceil(radius))) that satisfy t.Within(..., radius, metric)
         via path-compressed Root/Join on p. Collects connected components into
         Result; returns an empty array when Self is empty.
[==============================================================================}
function TPointArrayHelper.Clusterage(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  h, z: T2DIntegerArray;
  v, o, s, w, bl, br, p, m, n: TIntegerArray;
  l, d, i, j, k, r, g: Integer;
  function Rooot(const index: Integer): Integer;
  begin
    Result := index;
    while (p[Result] <> Result) do
    begin
      p[Result] := p[p[Result]];
      Result := p[Result];
    end;
  end;
  procedure Join(const a, b: Integer);
  var
    ra, rb: Integer;
  begin
    ra := Rooot(a);
    rb := Rooot(b);
    if (ra <> rb) then
      p[rb] := ra;
  end;
  procedure Solve(const lo, hi: Integer);
  var
    md, y, nl, nr, a, b, u: Integer;
    bx: TIntegerArray;
    q: TRange;
    t: TPoint;
  begin
    if (lo = hi) then
    begin
      s[lo] := o[lo];
      Exit;
    end;
    md := ((lo + hi) div 2);
    Solve(lo, md);
    Solve((md + 1), hi);
    y := Self[o[md]].Y;
    nl := 0;
    for a := lo to md do
      if (Self[s[a]].Y >= (y - d)) then
        bl[nl.Increase] := s[a];
    nr := 0;
    SetLength(bx, (hi - md));
    for a := (md + 1) to hi do
      if (Self[s[a]].Y <= (y + d)) then
      begin
        br[nr] := s[a];
        bx[nr] := Self[s[a]].X;
        Inc(nr);
      end;
    SetLength(bx, nr);
    if ((nl > 0) and (nr > 0)) then
    for a := 0 to (nl - 1) do
    begin
      t := Self[bl[a]];
      q := bx.BinaryRange(TRange.Construct((t.X - d), (t.X + d)));
      if not q.Employs(-1) then
      for b := q.start to q.stop do
        if t.Within(Self[br[b]], radius, metric) then
          Join(bl[a], br[b]);
    end;
    a := lo;
    b := (md + 1);
    u := lo;
    while ((a <= md) and (b <= hi)) do
      if (Self[s[a]].X <= Self[s[b]].X) then
        w[u.Increase] := s[a.Increase]
      else
        w[u.Increase] := s[b.Increase];
    while (a <= md) do
      w[u.Increase] := s[a.Increase];
    while (b <= hi) do
      w[u.Increase] := s[b.Increase];
    for a := lo to hi do
      s[a] := w[a];
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  d := Max(0, Ceil(radius));
  h := Self.XTo2D(v, z);
  SetLength(o, l);
  k := 0;
  for i := 0 to High(h) do
    for j := 0 to High(h[i]) do
      o[k.Increase] := z[i][j];
  SetLength(s, l);
  SetLength(w, l);
  SetLength(bl, l);
  SetLength(br, l);
  SetLength(p, l);
  for i := 0 to (l - 1) do
    p[i] := i;
  Solve(0, (l - 1));
  SetLength(m, l);
  SetLength(n, l);
  for i := 0 to (l - 1) do
  begin
    m[i] := -1;
    n[i] := 0;
  end;
  g := 0;
  for i := 0 to (l - 1) do
  begin
    r := Rooot(i);
    if (m[r] = -1) then
      m[r] := g.Increase;
    Inc(n[m[r]]);
  end;
  for i := 0 to Result.Alloc(g) do
  begin
    SetLength(Result[i], n[i]);
    n[i] := 0;
  end;
  for i := 0 to (l - 1) do
  begin
    k := m[Rooot(i)];
    Result[k][n[k]] := Self[i];
    Inc(n[k]);
  end;
end;

{==============================================================================]
  <Clusteral>
  @action: Groups points in a TPointArray into connected clusters within a given
           radius and distance metric using a sliding Y-window sweep and
           disjoint-set union-find.
  @note: Sorts point indices o by Y coordinate via bottom-up merge sort, then
         advances window bounds [s .. f - 1] for each point within
         [t.Y - d .. t.Y + d] where d = Max(0, Ceil(radius)). Pre-filters
         candidates by Abs(Self[j].X - t.X) <= d and distinct roots, checks
         exact distance via Within(..., radius, metric), and merges
         components using path-compressed Rooot/Join on p. Returns an empty
         array when Self is empty, and orders resulting clusters by each
         component's lowest index in Self.
[==============================================================================}
function TPointArrayHelper.Clusteral(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  o, w, p, m, n: TIntegerArray;
  l, d, i, j, k, g, r, s, f, z, a, b, e, u: Integer;
  x: TRange;
  t: TPoint;
  function Rooot(const index: Integer): Integer;
  begin
    Result := index;
    while (p[Result] <> Result) do
    begin
      p[Result] := p[p[Result]];
      Result := p[Result];
    end;
  end;
  procedure Join(const a, b: Integer);
  var
    ra, rb: Integer;
  begin
    ra := Rooot(a);
    rb := Rooot(b);
    if (ra <> rb) then
      p[rb] := ra;
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  d := Max(0, Ceil(radius));
  SetLength(o, l);
  SetLength(w, l);
  SetLength(p, l);
  for i := 0 to (l - 1) do
  begin
    o[i] := i;
    p[i] := i;
  end;
  z := 1;
  while (z < l) do
  begin
    a := 0;
    while (a < l) do
    begin
      b := Min((a + z), l);
      e := Min((a + (z * 2)), l);
      x.start := a;
      x.stop := b;
      u := a;
      while ((x.start < b) and (x.stop < e)) do
        if (Self[o[x.start]].Y <= Self[o[x.stop]].Y) then
          w[u.Increase] := o[x.start.Increase]
        else
          w[u.Increase] := o[x.stop.Increase];
      while (x.start < b) do
        w[u.Increase] := o[x.start.Increase];
      while (x.stop < e) do
        w[u.Increase] := o[x.stop.Increase];
      a := (a + (z * 2));
    end;
    for a := 0 to (l - 1) do
      o[a] := w[a];
    z := (z * 2);
  end;
  s := 0;
  f := 0;
  for i := 0 to (l - 1) do
  begin
    t := Self[o[i]];
    while ((s < i) and (Self[o[s]].Y < (t.Y - d))) do
      Inc(s);
    while ((f < l) and (Self[o[f]].Y <= (t.Y + d))) do
      Inc(f);
    for k := s to (f - 1) do
      if (k <> i) then
      begin
        j := o[k];
        if ((Abs(Self[j].X - t.X) <= d) and (Rooot(j) <> Rooot(o[i])) and t.Within(Self[j], radius, metric)) then
          Join(o[i], j);
      end;
  end;
  SetLength(m, l);
  SetLength(n, l);
  for i := 0 to (l - 1) do
  begin
    m[i] := -1;
    n[i] := 0;
  end;
  g := 0;
  for i := 0 to (l - 1) do
  begin
    r := Rooot(i);
    if (m[r] = -1) then
      m[r] := g.Increase;
    Inc(n[m[r]]);
  end;
  for i := 0 to Result.Alloc(g) do
  begin
    SetLength(Result[i], n[i]);
    n[i] := 0;
  end;
  for i := 0 to (l - 1) do
  begin
    k := m[Rooot(i)];
    Result[k][n[k]] := Self[i];
    Inc(n[k]);
  end;
end;

{==============================================================================]
  <Clustered>
  @action: Groups points into clusters based on pairwise proximity using the
           supplied distance function and radius threshold. Each cluster is a
           connected component where every point is reachable from any other
           through successive neighbor relationships.
  @note: The algorithm performs a flood-fill/region-growing traversal. A point
         joins a cluster if it lies within `radius` of any member of that
         cluster according to `distFunc`. Complexity is O(N²) in the worst
         case. Returns an array of clusters, each cluster being a dynamic
         array of TPoint. Input array ordering is preserved in cluster
         discovery; no sorting is performed.
[==============================================================================}
function TPointArrayHelper.Clustered(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
var
  i, j, r: Integer;
  v: TBooleanArray;
  q: TPointArray;
  p: TPoint;
begin
  case Self.Size of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(v, Self.Size);
  r := 0;
  SetLength(Result, 0);
  SetLength(Result, Self.Size);
  for i := 0 to High(Self) do
  begin
    if v[i] then
      Continue;
    SetLength(Result[r], 1);
    Result[r][0] := Self[i];
    v[i] := True;
    SetLength(q, 1);
    q[0] := Self[i];
    while (q.Size > 0) do
    begin
      p := q[High(q)];
      SetLength(q, High(q));
      for j := 0 to High(Self) do
        if ((not v[j]) and p.Within(Self[j], radius, distFunc)) then
        begin
          SetLength(Result[r], (Result[r].Size + 1));
          Result[r][High(Result[r])] := Self[j];
          SetLength(q, (q.Size + 1));
          q[High(q)] := Self[j];
          v[j] := True;
        end;
    end;
    Inc(r);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Clustered>
  @action: Groups points into proximity-based clusters using Euclidean distance
           with a caller-specified radius.
  @note: This overload is equivalent to calling the primary variant with the
         built-in Euclidean distance function. See the primary documentation
         for clustering semantics and performance considerations.
[==============================================================================}
function TPointArrayHelper.Clustered(const radius: Double = 1.0): T2DPointArray; overload;
begin
  Result := Self.Clustered(radius, @Euclidean);
end;

{==============================================================================]
  <Clustered>
  @action: Generates clusters by treating two points as neighbors when their
           coordinate-wise separations fall within the specified horizontal and
           vertical radii. Clusters are constructed as connected components under
           this axis-aligned proximity rule.
  @note: Uses a rectangular neighborhood test (Chebyshev-like, but not metric)
         rather than a general distance function. Points are aggregated via a
         flood-fill process identical in structure to the radius-based
         overload. Worst-case complexity is O(N²). Ordering of the input array
         determines cluster enumeration order.
[==============================================================================}
function TPointArrayHelper.Clustered(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  i, j, r: Integer;
  v: TBooleanArray;
  q: TPointArray;
  p: TPoint;
begin
  case Self.Size of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(v, Self.Size);
  r := 0;
  SetLength(Result, 0);
  SetLength(Result, Self.Size);
  for i := 0 to High(Self) do
  begin
    if v[i] then
      Continue;
    SetLength(Result[r], 1);
    Result[r][0] := Self[i];
    v[i] := True;
    SetLength(q, 1);
    q[0] := Self[i];
    while (q.Size > 0) do
    begin
      p := q[High(q)];
      SetLength(q, High(q));
      for j := 0 to High(Self) do
        if ((not v[j]) and p.Within(Self[j], xRadius, yRadius)) then
        begin
          SetLength(Result[r], (Result[r].Size + 1));
          Result[r][High(Result[r])] := Self[j];
          SetLength(q, (q.Size + 1));
          q[High(q)] := Self[j];
          v[j] := True;
        end;
    end;
    Inc(r);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Clusterify>
  @action: Performs index-based clustering of the point array using a breadth-
           first expansion. A point joins a cluster when its distance from any
           existing cluster member is within the specified radius according to
           the given distance function. Returns an array of clusters, each
           represented as a TPoint array.
  @note: The algorithm uses an integer queue referencing element indices,
         avoiding redundant point copies during traversal. This variant is
         functionally equivalent to `Clustered` but may offer clearer index
         management and slightly reduced per-iteration overhead. Input order
         determines the order in which clusters are discovered. Worst-case
         complexity is O(N²).
[==============================================================================}
function TPointArrayHelper.Clusterify(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
var
  i, j, r: Integer;
  v: TBooleanArray;
  q: TIntegerArray;
  s, l, c: Integer;
  p: TPoint;
begin
  case Self.Size of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(v, Self.Size);
  SetLength(Result, Self.Size);
  r := 0;
  for i := 0 to High(Self) do
  begin
    if v[i] then
      Continue;
    SetLength(Result[r], 1);
    Result[r][0] := Self[i];
    l := 1;
    v[i] := True;
    SetLength(q, 1);
    q[0] := i;
    s := 1;
    while (s > 0) do
    begin
      c := q[s - 1];
      Dec(s);
      SetLength(q, s);
      p := Self[c];
      for j := 0 to High(Self) do
        if ((not v[j]) and p.Within(Self[j], radius, distFunc)) then
        begin
          v[j] := True;
          SetLength(Result[r], (l + 1));
          Result[r][l.Increase] := Self[j];
          SetLength(q, (s + 1));
          q[s.Increase] := j;
        end;
    end;
    Inc(r);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Clusterify>
  @action: Creates proximity-based clusters using Euclidean distance and the
           specified radius. Equivalent to the primary variant but uses the
           built-in Euclidean metric by default.
  @note: See the main overload for details regarding traversal, performance
         profile, and cluster generation semantics.
[==============================================================================}
function TPointArrayHelper.Clusterify(const radius: Double = 1.0): T2DPointArray; overload;
begin
  Result := Self.Clusterify(radius, @Euclidean);
end;

{==============================================================================]
  <Clusterify>
  @action: Produces clusters by treating two points as neighbors when their
           coordinate differences fall within the specified horizontal and
           vertical radii. Clusters are formed as connected components under
           this axis-aligned proximity constraint.
  @note: Uses an index queue and a rectangular neighborhood test, identical in
         structure to the radius/distance-function variant. No sorting of the
         input array is performed; clusters are emitted in the order in which
         unvisited points are encountered. Complexity is O(N²) in the worst
         case due to exhaustive neighbor checks.
[==============================================================================}
function TPointArrayHelper.Clusterify(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  i, j, r: Integer;
  v: TBooleanArray;
  q: TIntegerArray;
  s, l, c: Integer;
  p: TPoint;
begin
  case Self.Size of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(v, Self.Size);
  SetLength(Result, Self.Size);
  r := 0;
  for i := 0 to High(Self) do
  begin
    if v[i] then
      Continue;
    SetLength(Result[r], 1);
    Result[r][0] := Self[i];
    l := 1;
    v[i] := True;
    SetLength(q, 1);
    q[0] := i;
    s := 1;
    while (s > 0) do
    begin
      c := q[s - 1];
      Dec(s);
      SetLength(q, s);
      p := Self[c];
      for j := 0 to High(Self) do
        if ((not v[j]) and (p.Within(Self[j], xRadius, yRadius))) then
        begin
          v[j] := True;
          SetLength(Result[r], (l + 1));
          Result[r][l.Increase] := Self[j];
          SetLength(q, (s + 1));
          q[s.Increase] := j;
        end;
    end;
    Inc(r);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <Clusterize>
  @action: Splits TPointArray to groups by radius.
  @note: None.
[==============================================================================}
function TPointArrayHelper.Clusterize(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
var
  m, p: TIntegerArray;
  r, l, i, j: Integer;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  SetLength(p, l);
  for i := 0 to (l - 1) do
    p[i] := i;
  for i := 0 to (l - 1) do
    for j := (i + 1) to (l - 1) do
	  if Self[i].Within(Self[j], radius, distFunc) then
        p.Unioned(i, j);
  SetLength(m, l);
  for i := 0 to (l - 1) do
    m[i] := -1;
  SetLength(Result, 0);
  for i := 0 to (l - 1) do
  begin
    r := p.Rootage(i);
    if (m[r] = -1) then
    begin
      m[r] := System.Length(Result);
      SetLength(Result, (System.Length(Result) + 1));
      Result[m[r]] := [];
    end;
    Result[m[r]] := (Result[m[r]] + [Self[i]]);
  end;
end;

function TPointArrayHelper.Clusterize(const radius: Double = 1.0): T2DPointArray; overload;
begin
  Result := Self.Clusterize(radius, @HypotEuclidean);
end;

{==============================================================================]
  <Clusterize>
  @action: Splits TPointArray to groups by xRadius and yRadius.
  @note: None.
[==============================================================================}
function TPointArrayHelper.Clusterize(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  m, p: TIntegerArray;
  i, j, r, c: Integer;
begin
  SetLength(Result, 0);
  if Self.Empty then
    Exit;
  SetLength(p, Self.Size);
  for i := 0 to High(Self) do
    p[i] := i;
  for i := 0 to (High(Self) - 1) do
    for j := (i + 1) to High(Self) do
      if Self[i].Within(Self[j], xRadius, yRadius) then
        p.Unioned(i, j);
  SetLength(m, Self.Size);
  for i := 0 to High(m) do
    m[i] := -1;
  c := 0;
  for i := 0 to High(Self) do
  begin
    r := p.Rootage(i);
    if (m[r] = -1) then
    begin
      m[r] := c;
      SetLength(Result, (c + 1));
      SetLength(Result[c.Increase], 0);
    end;
    Result[m[r]] := (Result[m[r]] + [Self[i]]);
  end;
end;

{==============================================================================]
  <Clusters>
  @action: Group points in the array into clusters based on a distance threshold.
  @note: Uses a breadth-first region-growing approach.
         Connected components are formed transitively across neighbors within
         `radius` using the provided distance function.
         s[column][row] marks a row of that column's search window as used up.
[==============================================================================}
function TPointArrayHelper.Clusters(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
var
  i, w, h, e, v, z, r, n, t, x, y: Integer;
  c: T2DIntegerArray;
  s: T2DBooleanArray;
  q: TPointArray;
  b, f: TBox;
  g, k, u: TPoint;
  a: Boolean;
  l: TRange;
  d, m: Double;
begin
  z := Self.Size;
  case z of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(Result, 0);
  b := Self.Bounds(w, h);
  c := T2D.Create(0, w, h);
  s := T2D.Create(False, w, h);
  for i := 0 to High(Self) do
    Inc(c[Self[i].X - b.X1][Self[i].Y - b.Y1]);
  SetLength(q, z);
  d := Max(radius, 0);
  m := Min(d, Max(w, h));
  r := 0;
  e := 0;
  for i := 0 to (z - 1) do
  begin
    g := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    if (c[g.X][g.Y] <= 0) then
      Continue;
    n := c[g.X][g.Y];
    SetLength(Result, (r + 1));
    SetLength(Result[r], n);
    for v := 0 to (n - 1) do
      Result[r][v] := Self[i];
    if (e.Increment(n) > (z - 1)) then
      Exit;
    l.Create(0);
    q[l.stop.Increase] := Result[r][0];
    c[g.X][g.Y] := 0;
    while (l.start < l.stop) do
    begin
      k := q[l.start.Increase];
      f := k.Boxed(Ceil(m)).Clamp(b);
      for y := f.Y1 to f.Y2 do
      begin
        if s[k.X - b.X1][y - b.Y1] then
          Continue;
        a := True;
        for x := f.X1 to f.X2 do
        begin
          u := Point((x - b.X1), (y - b.Y1));
          if not (c[u.X][u.Y] > 0) then
            Continue;
          if k.Within(Point(x, y), d, distFunc) then
          begin
            t := Result[r].Size;
            SetLength(Result[r], (t + c[u.X][u.Y]));
            for v := 0 to (c[u.X][u.Y] - 1) do
              Result[r][t + v] := Point(x, y);
            q[l.stop.Increase] := Result[r][t];
            if (e.Increment(c[u.X][u.Y]) > (z - 1)) then
              Exit;
            c[u.X][u.Y] := 0;
          end else
            a := False;
        end;
        if a then
          s[k.X - b.X1][y - b.Y1] := True;
      end;
    end;
    Inc(r);
  end;
end;

function TPointArrayHelper.Clusters(const radius: Double = 1.0): T2DPointArray; overload;
begin
  Result := Self.Clusters(radius, @Euclidean);
end;

{==============================================================================]
  <Clusters>
  @action: Group points in the array into rectangular clusters based on X and Y radii.
  @note: Clustering is anisotropic — points are grouped transitively if their
         adjacent |ΔX| ≤ xRadius and |ΔY| ≤ yRadius. No distance function is used.
         s[column][row] marks a row of that column's search window as used up.
[==============================================================================}
function TPointArrayHelper.Clusters(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  i, w, h, e, v, z, r, n, t, x, y: Integer;
  c: T2DIntegerArray;
  s: T2DBooleanArray;
  q: TPointArray;
  b, f: TBox;
  g, k, u, m: TPoint;
  a: Boolean;
  l: TRange;
begin
  z := Self.Size;
  case z of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(Result, 0);
  b := Self.Bounds(w, h);
  c := T2D.Create(0, w, h);
  s := T2D.Create(False, w, h);
  for i := 0 to High(Self) do
    Inc(c[Self[i].X - b.X1][Self[i].Y - b.Y1]);
  SetLength(q, z);
  m := Point(Min(Max(0, xRadius), w), Min(Max(0, yRadius), h));
  r := 0;
  e := 0;
  for i := 0 to (z - 1) do
  begin
    g := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    if (c[g.X][g.Y] <= 0) then
      Continue;
    n := c[g.X][g.Y];
    SetLength(Result, (r + 1));
    SetLength(Result[r], n);
    for v := 0 to (n - 1) do
      Result[r][v] := Self[i];
    if (e.Increment(n) > (z - 1)) then
      Exit;
    l.Create(0);
    q[l.stop.Increase] := Result[r][0];
    c[g.X][g.Y] := 0;
    while (l.start < l.stop) do
    begin
      k := q[l.start.Increase];
      f := k.Boxed(Max(m.X, m.Y)).Clamp(b);
      for y := f.Y1 to f.Y2 do
      begin
        if s[k.X - b.X1][y - b.Y1] then
          Continue;
        a := True;
        for x := f.X1 to f.X2 do
        begin
          u := Point((x - b.X1), (y - b.Y1));
          if not (c[u.X][u.Y] > 0) then
            Continue;
          if k.Within(Point(x, y), m.X, m.Y) then
          begin
            t := Result[r].Size;
            SetLength(Result[r], (t + c[u.X][u.Y]));
            for v := 0 to (c[u.X][u.Y] - 1) do
              Result[r][t + v] := Point(x, y);
            q[l.stop.Increase] := Result[r][t];
            if (e.Increment(c[u.X][u.Y]) > (z - 1)) then
              Exit;
            c[u.X][u.Y] := 0;
          end else
            a := False;
        end;
        if a then
          s[k.X - b.X1][y - b.Y1] := True;
      end;
    end;
    Inc(r);
  end;
end;

{==============================================================================]
  <Clusterz>
  @action: Group points in the array into clusters based on a distance threshold.
  @note: Uses a breadth-first region-growing approach.
         Connected components are formed transitively across neighbors within
         `radius` using the provided distance function.
[==============================================================================}
function TPointArrayHelper.Clusterz(const radius: Double; const distFunc: TDistance): T2DPointArray; overload;
var
  i, w, h, v, z, r, n, t, x, y: Integer;
  c: T2DIntegerArray;
  q: TPointArray;
  b, f: TBox;
  g, k, u: TPoint;
  l: TRange;
  d, m: Double;
begin
  z := Self.Length;
  case z of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(Result, 0);
  b := Self.Bounds(w, h);
  c := T2D.Create(0, w, h);
  for i := 0 to High(Self) do
    Inc(c[Self[i].X - b.X1][Self[i].Y - b.Y1]);
  SetLength(q, z);
  d := Max(radius, 0);
  m := Min(d, Max(w, h));
  r := 0;
  for i := 0 to (z - 1) do
  begin
    g := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    if (c[g.X][g.Y] <= 0) then
      Continue;
    n := c[g.X][g.Y];
    SetLength(Result, (r + 1));
    SetLength(Result[r], n);
    for v := 0 to (n - 1) do
      Result[r][v] := Self[i];
    l.Create(0);
    q[l.stop.Increase] := Result[r][0];
    c[g.X][g.Y] := 0;
    while (l.start < l.stop) do
    begin
      k := q[l.start.Increase];
      f := k.Boxed(Ceil(m)).Clamp(b);
      for y := f.Y1 to f.Y2 do
        for x := f.X1 to f.X2 do
        begin
          u := Point((x - b.X1), (y - b.Y1));
          if (c[u.X][u.Y] <= 0) then
            Continue;
          if k.Within(Point(x, y), d, distFunc) then
          begin
            n := c[u.X][u.Y];
            t := Result[r].Size;
            SetLength(Result[r], (t + n));
            for v := 0 to (n - 1) do
              Result[r][t + v] := Point(x, y);
            q[l.stop.Increase] := Result[r][t];
            c[u.X][u.Y] := 0;
          end;
        end;
    end;
    Inc(r);
  end;
end;

function TPointArrayHelper.Clusterz(const radius: Double = 1.0): T2DPointArray; overload;
begin
  Result := Self.Clusterz(radius, @Euclidean);
end;

{==============================================================================]
  <Clusterz>
  @action: Group points in the array into rectangular clusters based on X and Y radii.
  @note: Clustering is anisotropic — points are grouped transitively if their
         adjacent |ΔX| ≤ xRadius and |ΔY| ≤ yRadius. No distance function is used.
[==============================================================================}
function TPointArrayHelper.Clusterz(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  i, w, h, v, z, r, n, t, x, y: Integer;
  c: T2DIntegerArray;
  q: TPointArray;
  b, f: TBox;
  g, k, u, m: TPoint;
  l: TRange;
begin
  z := Self.Length;
  case z of
    0: Exit([]);
    1: Exit([Self]);
  end;
  SetLength(Result, 0);
  b := Self.Bounds(w, h);
  c := T2D.Create(0, w, h);
  for i := 0 to High(Self) do
    Inc(c[Self[i].X - b.X1][Self[i].Y - b.Y1]);
  SetLength(q, z);
  m := Point(Min(Max(0, xRadius), w), Min(Max(0, yRadius), h));
  r := 0;
  for i := 0 to (z - 1) do
  begin
    g := Point((Self[i].X - b.X1), (Self[i].Y - b.Y1));
    if (c[g.X][g.Y] <= 0) then
      Continue;
    n := c[g.X][g.Y];
    SetLength(Result, (r + 1));
    SetLength(Result[r], n);
    for v := 0 to (n - 1) do
      Result[r][v] := Self[i];
    l.Create(0);
    q[l.stop.Increase] := Result[r][0];
    c[g.X][g.Y] := 0;
    while (l.start < l.stop) do
    begin
      k := q[l.start.Increase];
      f := k.Boxed(Max(m.X, m.Y)).Clamp(b);
      for y := f.Y1 to f.Y2 do
        for x := f.X1 to f.X2 do
        begin
          u := Point((x - b.X1), (y - b.Y1));
          if (c[u.X][u.Y] <= 0) then
            Continue;
          if k.Within(Point(x, y), m.X, m.Y) then
          begin
            n := c[u.X][u.Y];
            t := Result[r].Size;
            SetLength(Result[r], (t + n));
            for v := 0 to (n - 1) do
              Result[r][t + v] := Point(x, y);
            q[l.stop.Increase] := Result[r][t];
            c[u.X][u.Y] := 0;
          end;
        end;
    end;
    Inc(r);
  end;
end;

{==============================================================================]
  <Clusterum>
  @action: Groups points in a TPointArray into connected clusters within a given
           radius and distance metric using breadth-first search over a
           Y-sorted 2D spatial grid.
  @note: Uses XTo2D to index points by Y (v) and X (h[r]), with original
         indices in z[r][k]. Bounds candidate neighbors to [t.Y - d .. t.Y + d]
         and [t.X - d .. t.X + d] via BinaryRange where d = Max(0, Ceil(radius)),
         tracks remaining unvisited items per row in n[r], and tests exact
         distance via t.Within(..., radius, metric). Returns an empty array
         when Self is empty.
[==============================================================================}
function TPointArrayHelper.Clusterum(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  h, z: T2DIntegerArray;
  m: T2DBooleanArray;
  v, q, n: TIntegerArray;
  l, d, i, j, k, r, g: Integer;
  x, y, s: TRange;
  t: TPoint;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  d := Max(0, Ceil(radius));
  h := Self.XTo2D(v, z);
  for i := 0 to m.Alloc(n.SetSize(h.Length)) do
  begin
    for j := 0 to m[i].Alloc(h[i].Length) do
      m[i][j] := False;
    n[i] := h[i].Length;
  end;
  SetLength(q, l);
  SetLength(Result, 0);
  g := 0;
  for i := 0 to High(h) do
    for j := 0 to High(h[i]) do
      if not m[i][j] then
      begin
        m[i][j] := True;
        Dec(n[i]);
        q[0] := z[i][j];
        s := TRange.Construct(0, 0);
        while (s.start <= s.stop) do
        begin
          t := Self[q[s.start.Increase]];
          y := v.BinaryRange(TRange.Construct((t.Y - d), (t.Y + d)));
          if not y.Employs(-1) then
          for r := y.start to y.stop do
		    if not (n[r] = 0) then
			begin
			  x := h[r].BinaryRange(TRange.Construct((t.X - d), (t.X + d)));
			  if not x.Employs(-1) then
              for k := x.start to x.stop do
                if ((not m[r][k]) and t.Within(Self[z[r][k]], radius, metric)) then
                begin
                  m[r][k] := True;
                  Dec(n[r]);
                  q[s.stop.Increment] := z[r][k];
                end;
			end;
        end;
        SetLength(Result, (g + 1));
        SetLength(Result[g], (s.stop + 1));
        for k := 0 to s.stop do
          Result[g][k] := Self[q[k]];
        Inc(g);
      end;
end;

{==============================================================================]
  <Clusteryx>
  @action: Splits TPointArray to groups by radius, using the given metric.
  @note: Builds X-sorted and Y-sorted index permutations (ax, ay) and value
         arrays (xv, yv) via bottom-up merge sort (Arrange), then for each
         point i queries [t.X - d .. t.X + d] and [t.Y - d .. t.Y + d] with
         BinaryRange (d = Max(0, Ceil(radius))). Scans the smaller window,
         pre-filters pairs with j > i and the orthogonal coordinate within d,
         checks exact distance via Within, and merges connected components
         using path-compressed union-find (Rooot/Join). Returns an empty
         array when Self is empty, and orders resulting clusters by each
         component's lowest-indexed point in Self.
[==============================================================================}
function TPointArrayHelper.Clusteryx(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  kx, ky, ax, ay, xv, yv, p, m, n: TIntegerArray;
  l, d, i, j, k, g, r: Integer;
  rx, ry: TRange;
  t: TPoint;
  function Rooot(const index: Integer): Integer;
  begin
    Result := index;
    while (p[Result] <> Result) do
    begin
      p[Result] := p[p[Result]];
      Result := p[Result];
    end;
  end;
  procedure Join(const a, b: Integer);
  var
    ra, rb: Integer;
  begin
    ra := Rooot(a);
    rb := Rooot(b);
    if (ra <> rb) then
      p[rb] := ra;
  end;
  procedure Arrange(const key: TIntegerArray; var order, vals: TIntegerArray);
  var
    w: TIntegerArray;
    wd, a, b, e, u, x1, x2: Integer;
  begin
    SetLength(vals, l);
    SetLength(w, l);
    for a := 0 to order.Alloc(l) do
      order[a] := a;
    wd := 1;
    while (wd < l) do
    begin
      a := 0;
      while (a < l) do
      begin
        b := Min((a + wd), l);
        e := Min((a + (wd * 2)), l);
        x1 := a;
        x2 := b;
        u := a;
        while ((x1 < b) and (x2 < e)) do
        begin
          if (key[order[x1]] <= key[order[x2]]) then
            w[u] := order[x1.Increase]
          else
            w[u] := order[x2.Increase];
          Inc(u);
        end;
        while (x1 < b) do
          w[u.Increase] := order[x1.Increase];
        while (x2 < e) do
          w[u.Increase] := order[x2.Increase];
        a := (a + (wd * 2));
      end;
      for a := 0 to (l - 1) do
        order[a] := w[a];
      wd := (wd * 2);
    end;
    for a := 0 to (l - 1) do
      vals[a] := key[order[a]];
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  d := Max(0, Ceil(radius));
  SetLength(kx, l);
  SetLength(ky, l);
  SetLength(p, l);
  for i := 0 to (l - 1) do
  begin
    kx[i] := Self[i].X;
    ky[i] := Self[i].Y;
    p[i] := i;
  end;
  Arrange(kx, ax, xv);
  Arrange(ky, ay, yv);
  for i := 0 to (l - 1) do
  begin
    t := Self[i];
    rx := xv.BinaryRange(TRange.Construct((t.X - d), (t.X + d)));
    ry := yv.BinaryRange(TRange.Construct((t.Y - d), (t.Y + d)));
    case ((rx.stop - rx.start) <= (ry.stop - ry.start)) of
      True:
      for k := rx.start to rx.stop do
      begin
        j := ax[k];
        if ((j > i) and (Abs(Self[j].Y - t.Y) <= d) and (Rooot(j) <> Rooot(i)) and t.Within(Self[j], radius, metric)) then
          Join(i, j);
      end;
      False:
      for k := ry.start to ry.stop do
      begin
        j := ay[k];
        if ((j > i) and (Abs(Self[j].X - t.X) <= d) and (Rooot(j) <> Rooot(i)) and t.Within(Self[j], radius, metric)) then
          Join(i, j);
      end;
    end;
  end;
  SetLength(m, l);
  SetLength(n, l);
  for i := 0 to (l - 1) do
  begin
    m[i] := -1;
    n[i] := 0;
  end;
  g := 0;
  for i := 0 to (l - 1) do
  begin
    r := Rooot(i);
    if (m[r] = -1) then
      m[r] := g.Increase;
    Inc(n[m[r]]);
  end;
  for i := 0 to Result.Alloc(g) do
  begin
    SetLength(Result[i], n[i]);
    n[i] := 0;
  end;
  for i := 0 to (l - 1) do
  begin
    k := m[Rooot(i)];
    Result[k][n[k]] := Self[i];
    Inc(n[k]);
  end;
end;

{==============================================================================]
  <Clustrix>
  @action: Clusters the point array into spatial groups where points are within the specified radius of each other,
           utilizing grid optimization and the given distance metric.
  @returns: A T2DPointArray containing the separated point clusters, or an empty array if the input is empty.
[==============================================================================}
function TPointArrayHelper.Clustrix(const radius: Double; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  g: T3DPointArray;
  s: TIntegerArray;
  b: TBox;
  i, j, m, h, w, r, c, k, z, t, q, l, x, y: Integer;
  p: TPoint;
begin
  case High(Self) of
    -1: Exit([]);
     0: Exit([Self]);
  end;
  b := Self.Bounds();
  m := Max(1, Ceil(radius));
  g := Self.Gridify(m, m, b);
  h := System.Length(g);
  w := g[0].Length;
  SetLength(s, (h * w));
  for r := 0 to (h - 1) do
    for c := 0 to (w - 1) do
      s[(r * w) + c] := g[r][c].Length;
  SetLength(Result, Self.Length);
  t := 0;
  for r := 0 to (h - 1) do
    for c := 0 to (w - 1) do
      while (s[(r * w) + c] > 0) do
      begin
        SetLength(Result[t], 16);
        Result[t][0] := g[r][c][s[r * w + c].Decrement];
        l := 1;
        q := 0;
        while (q < l) do
        begin
          p := Result[t][q];
          y := ((p.Y - b.Y1) div m);
          x := ((p.X - b.X1) div m);
          for i := Max(0, (y - 1)) to Min((h - 1), (y + 1)) do
            for j := Max(0, (x - 1)) to Min((w - 1), (x + 1)) do
            begin
              z := ((i * w) + j);
              k := 0;
              while (k < s[z]) do
                if p.Within(g[i][j][k], radius, metric) then
                begin
                  if (l = Result[t].Length) then
                    SetLength(Result[t], (l * 2));
                  Result[t][l.Increase] := g[i][j][k];
                  g[i][j][k] := g[i][j][s[z].Decrement];
                end else
                  Inc(k);
            end;
          Inc(q);
        end;
        SetLength(Result[t.Increase], l);
      end;
  SetLength(Result, t);
end;

{==============================================================================]
  <RCluster>
  @action: Groups points into rectangular clusters based on X/Y radius thresholds.
  @note: Uses a grid-based flood-fill algorithm; points are considered connected
         if their absolute X and Y distances are within (xRadius, yRadius).
[==============================================================================}
function TPointArrayHelper.RCluster(const xRadius, yRadius: Integer): T2DPointArray; overload;
type
  TCell = record
    indices: TIntegerArray;
  end;
  TCellArray = array of TCell;
  TGrid = array of TCellArray;
var
  v: TBooleanArray;
  g: TGrid;
  e, f, w, h, i, j, l, t, r, x, y, z: Integer;
  s: TIntegerArray;
  b: TBox;
  c, p, d: TPoint;
begin
  SetLength(Result, 0);
  l := Self.Length;
  case l of
    0: Exit;
    1: Exit([Self]);
  end;
  b := Self.Bounds;
  e := (xRadius * 2 + 1);
  f := (yRadius * 2 + 1);
  w := ((b.X2 - b.X1) div e + 1);
  h := ((b.Y2 - b.Y1) div f + 1);
  SetLength(g, w, h);
  for i := 0 to High(Self) do
    g[((Self[i].X - b.X1) div e)][((Self[i].Y - b.Y1) div f)].indices.Supply(i);
  SetLength(v, l);
  SetLength(s, l);
  SetLength(Result, l);
  r := 0;
  for i := 0 to (l - 1) do
  begin
    if v[i] then
      Continue;
    t := 0;
    s[t.Increase] := i;
    v[i] := True;
    z := 0;
    SetLength(Result[r], 0);
    while (t > 0) do
    begin
      c := Self[s[t.Decrement]];
      SetLength(Result[r], z.Increment);
      Result[r][z - 1] := c;
      p := Point(((c.X - b.X1) div e), ((c.Y - b.Y1) div f));
      for x := Max(0, (p.X - 1)) to Min((w - 1), (p.X + 1)) do
        for y := Max(0, (p.Y - 1)) to Min((h - 1), (p.Y + 1)) do
          for j := 0 to High(g[x, y].indices) do
          begin
            if v[g[x, y].indices[j]] then
              Continue;
            d := Point(Abs(c.X - Self[g[x, y].indices[j]].X), Abs(c.Y - Self[g[x, y].indices[j]].Y));
            if ((d.X <= xRadius) and (d.Y <= yRadius)) then
            begin
              v[g[x, y].indices[j]] := True;
              s[t.Increase] := g[x, y].indices[j];
            end;
          end;
    end;
    Inc(r);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <RCluster>
  @action: Groups points into clusters based on a custom distance metric and radius.
  @note: Supports user-defined metrics (e.g. Euclidean, Manhattan, Chebyshev).
         Uses grid partitioning for spatial acceleration and a stack-based region grow.
[==============================================================================}
function TPointArrayHelper.RCluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
type
  TCell = record
    indices: TIntegerArray;
  end;
  TCellArray = array of TCell;
  TGrid = array of TCellArray;
var
  v: TBooleanArray;
  g: TGrid;
  k, w, h, i, j, l, t, r, x, y, z: Integer;
  s: TIntegerArray;
  b: TBox;
  c, p: TPoint;
begin
  SetLength(Result, 0);
  l := Self.Length;
  case l of
    0: Exit;
    1: Exit([Self]);
  end;
  k := (Trunc(Radius * 2) + 1);
  b := Self.Bounds;
  w := ((b.X2 - b.X1) div k + 1);
  h := ((b.Y2 - b.Y1) div k + 1);
  SetLength(g, w, h);
  for i := 0 to High(Self) do
    g[((Self[i].X - b.X1) div k)][((Self[i].Y - b.Y1) div k)].indices.Supply(i);
  SetLength(v, l);
  SetLength(s, l);
  SetLength(Result, l);
  r := 0;
  for i := 0 to (l - 1) do
  begin
    if v[i] then
      Continue;
    t := 0;
    s[t.Increase] := i;
    v[i] := True;
    z := 0;
    SetLength(Result[r], 0);
    while (t > 0) do
    begin
      c := Self[s[t.Decrement]];
      SetLength(Result[r], z.Increment);
      Result[r][z - 1] := c;
      p := Point(((c.X - b.X1) div k), ((c.Y - b.Y1) div k));
      for x := Max(0, (p.X - 1)) to Min((w - 1), (p.X + 1)) do
        for y := Max(0, (p.Y - 1)) to Min((h - 1), (p.Y + 1)) do
          for j := 0 to High(g[x, y].indices) do
            if v[g[x, y].indices[j]] then
              Continue
			else if c.Within(Self[g[x, y].indices[j]], radius, metric) then
            begin
              v[g[x, y].indices[j]] := True;
              s[t.Increase] := g[x, y].indices[j];
            end;
    end;
    Inc(r);
  end;
  SetLength(Result, r);
end;

{==============================================================================]
  <ProximityCluster>
  @action:
    Groups points into spatial clusters based on rectangular proximity.
    Two points belong to the same cluster if their X and Y differences are
    both within the specified radii.
  @params:
    xRadius : Integer
      Maximum horizontal distance (in coordinate units) between two points
      to be considered neighbors.
    yRadius : Integer
      Maximum vertical distance (in coordinate units) between two points
      to be considered neighbors.
    method  : Integer = 0
      Determines the output grouping method:
        0 - Use Groupify
        1 - Use Grouping
        2 - Use Grouped
  @returns:
    T2DPointArray containing one subarray per detected cluster.
[==============================================================================}
function TPointArrayHelper.ProximityCluster(const xRadius, yRadius: Integer; const method: Integer = 0): T2DPointArray; overload;
var
  i, j, k, c, l: Integer;
  g, y: TIntegerArray;
  x, s: T2DIntegerArray;
  h, v: TRange;
begin
  l := Self.Length;
  case l of
    0: Exit([]);
    1: Exit([Self]);
  end;
  g := Self.IDs;
  x := Self.XTo2D(y, s);
  for c := 0 to High(x) do
  begin
    h.Create(c);
    while ((h.start > 0) and (Abs(y[h.start - 1] - y[c]) <= xRadius)) do
      Dec(h.start);
    while ((h.stop < High(x)) and (Abs(y[h.stop + 1] - y[c]) <= xRadius)) do
      Inc(h.stop);
    for i := 0 to High(x[c]) do
      for j := h.start to h.stop do
      begin
        v.start := x[j].BinaryFirst(x[c][i] - yRadius);
        if not (v.start = -1) then
          v.stop := x[j].BinaryLast(x[c][i] + yRadius);
        if not v.Employs(-1) then
        for k := v.start to v.stop do
          if Self[s[c][i]].Within(Self[s[j][k]], xRadius, yRadius) then
            g.Unison(s[c][i], s[j][k]);
      end;
  end;
  case method of
    0: Result := Self.Groupify(g);
    1: Result := Self.Grouping(g);
    2: Result := Self.Grouped(g);
  end;
end;

{==============================================================================]
  <ProximityCluster>
  @action:
    Clusters points in the array based on geometric proximity using a
    distance metric. Points closer than the given radius are merged
    into the same cluster.
  @params:
    radius : Double = 1.0
      Maximum distance between two points (according to the selected metric)
      for them to belong to the same cluster.
    metric : TMetrics = dmEuclidean
      Distance metric used to compute proximity:
        dmEuclidean - standard geometric distance
        dmManhattan - sum of absolute component differences
        dmChebyshev - maximum component difference
    method : Integer = 0
      Determines which grouping procedure is used to construct the result:
        0 - Groupify
        1 - Grouping
        2 - Grouped
  @returns:
    T2DPointArray in which each subarray represents one proximity-based cluster.
[==============================================================================}
function TPointArrayHelper.ProximityCluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean; const method: Integer = 0): T2DPointArray; overload;
var
  i, j, k, c, l, d: Integer;
  g, y: TIntegerArray;
  x, s: T2DIntegerArray;
  h, v: TRange;
begin
  l := Self.Length;
  case l of
    0: Exit([]);
    1: Exit([Self]);
  end;
  g := Self.IDs;
  x := Self.XTo2D(y, s);
  d := Ceil(radius);
  for c := 0 to High(x) do
  begin
    h.Create(c);
    while ((h.start > 0) and (Abs(y[h.start - 1] - y[c]) <= d)) do
      Dec(h.start);
    while ((h.stop < High(x)) and (Abs(y[h.stop + 1] - y[c]) <= d)) do
      Inc(h.stop);
    for i := 0 to High(x[c]) do
      for j := h.start to h.stop do
      begin
        v.start := x[j].BinaryFirst(x[c][i] - d);
        if not (v.start = -1) then
          v.stop := x[j].BinaryLast(x[c][i] + d);
        if not v.Employs(-1) then
        for k := v.start to v.stop do
          if Self[s[c][i]].Within(Self[s[j][k]], radius, metric) then
            g.Unison(s[c][i], s[j][k]);
      end;
  end;
  case method of
    0: Result := Self.Groupify(g);
    1: Result := Self.Grouping(g);
    2: Result := Self.Grouped(g);
  end;
end;

{==============================================================================]
  <ToClusters>
  @action: Groups the points in the array into spatial clusters (connected components) based on the specified distance radius and metric.
  @returns: A two-dimensional point array (T2DPointArray) where each sub-array represents a distinct cluster of connected points.
[==============================================================================}
function TPointArrayHelper.ToClusters(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  h, z, p: T2DIntegerArray;
  v, q: TIntegerArray;
  l, d, i, j, k, r, g, w, o: Integer;
  x, y, s: TRange;
  t: TPoint;
  function ToNext(const row, from: Integer): Integer;
  begin
    Result := from;
    while (p[row][Result] <> Result) do
    begin
      p[row][Result] := p[row][p[row][Result]];
      Result := p[row][Result];
    end;
  end;
  function HalfWidth(const dy: Integer): Integer;
  begin
    case metric of
      dmChebyshev: Result := d;
      dmManhattan: Result := Floor(radius - dy);
    else
      Result := Floor(Sqrt(Max(0.0, (radius * radius) - Sqr(dy * 1.0))) + 1e-9);
    end;
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  d := Floor(radius);
  h := Self.XTo2D(v, z);
  SetLength(p, h.Length);
  for r := 0 to High(h) do
    for j := 0 to p[r].Alloc(h[r].Length + 1) do
      p[r][j] := j;
  SetLength(q, l);
  SetLength(Result, 0);
  g := 0;
  for i := 0 to High(h) do
    for j := 0 to High(h[i]) do
    begin
      if (p[i][j] <> j) then
        Continue;
      p[i][j] := (j + 1);
      q[0] := z[i][j];
      s := TRange.Construct(0, 0);
      while (s.start <= s.stop) do
      begin
        t := Self[q[s.start.Increase]];
        y := v.BinaryRange(TRange.Construct((t.Y - d), (t.Y + d)));
        if y.Employs(-1) then
          Continue;
        for r := y.start to y.stop do
        begin
          o := Abs(v[r] - t.Y);
          w := HalfWidth(o);
          if (w < 0) then
            Continue;
          x := h[r].BinaryRange(TRange.Construct((t.X - w), (t.X + w)));
          if x.Employs(-1) then
            Continue;
          k := ToNext(r, x.start);
          while (k <= x.stop) do
          begin
            p[r][k] := (k + 1);
            q[s.stop.Increment] := z[r][k];
            k := ToNext(r, (k + 1));
          end;
        end;
      end;
      SetLength(Result, (g + 1));
      SetLength(Result[g], (s.stop + 1));
      for k := 0 to s.stop do
        Result[g][k] := Self[q[k]];
      Inc(g);
    end;
end;

{==============================================================================]
  <ToClusters>
  @action: Groups the points in the array into spatial clusters (connected components) using separate X and Y distance limits.
  @returns: A two-dimensional point array (T2DPointArray) where each sub-array represents a distinct cluster of connected points.
[==============================================================================}
function TPointArrayHelper.ToClusters(const xRadius, yRadius: Integer): T2DPointArray; overload;
var
  h, z, p: T2DIntegerArray;
  v, q: TIntegerArray;
  l, a, b, i, j, k, r, g: Integer;
  x, y, s: TRange;
  t: TPoint;
  function ToNext(const row, from: Integer): Integer;
  begin
    Result := from;
    while (p[row][Result] <> Result) do
    begin
      p[row][Result] := p[row][p[row][Result]];
      Result := p[row][Result];
    end;
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  a := Max(0, xRadius);
  b := Max(0, yRadius);
  h := Self.XTo2D(v, z);
  SetLength(p, h.Length);
  for r := 0 to High(h) do
    for j := 0 to p[r].Alloc(h[r].Length + 1) do
      p[r][j] := j;
  SetLength(q, l);
  SetLength(Result, 0);
  g := 0;
  for i := 0 to High(h) do
    for j := 0 to High(h[i]) do
    begin
      if (p[i][j] <> j) then
        Continue;
      p[i][j] := (j + 1);
      q[0] := z[i][j];
      s := TRange.Construct(0, 0);
      while (s.start <= s.stop) do
      begin
        t := Self[q[s.start.Increase]];
        y := v.BinaryRange(TRange.Construct((t.Y - b), (t.Y + b)));
        if y.Employs(-1) then
          Continue;
        for r := y.start to y.stop do
        begin
          x := h[r].BinaryRange(TRange.Construct((t.X - a), (t.X + a)));
          if x.Employs(-1) then
            Continue;
          k := ToNext(r, x.start);
          while (k <= x.stop) do
          begin
            p[r][k] := (k + 1);
            q[s.stop.Increment] := z[r][k];
            k := ToNext(r, (k + 1));
          end;
        end;
      end;
      SetLength(Result, (g + 1));
      SetLength(Result[g], (s.stop + 1));
      for k := 0 to s.stop do
        Result[g][k] := Self[q[k]];
      Inc(g);
    end;
end;

{==============================================================================]
  <Qluster>
  @action: Splits TPointArray to groups by radius, using the given metric.
  @note: Builds an axis-aligned bounding-box quadtree over point indices (o)
         in Build, partitioning around box midpoints until nodes reach a
         single point coordinate (joining coincident points immediately). Runs
         a dual-tree traversal in Link(a, b) using z = Point(0, 0) and Within
         against radius and metric: prunes box pairs whose minimum gap g is
         outside radius, joins all points in a node or pair when maximum
         span/separation f is within radius, and otherwise splits the larger
         non-leaf node to recurse. Connects components via path-compressed
         union-find (Rooot/Join), returns [] when Self is empty, and orders
         clusters by each component's lowest index in Self.
[==============================================================================}
function TPointArrayHelper.Qluster(const radius: Double = 1.0; const metric: TMetrics = dmEuclidean): T2DPointArray; overload;
var
  o, w, p, m, n, lo, hi, bx1, by1, bx2, by2, ch: TIntegerArray;
  l, i, k, g, r, c: Integer;
  z: TPoint;
  function Rooot(const index: Integer): Integer;
  begin
    Result := index;
    while (p[Result] <> Result) do
    begin
      p[Result] := p[p[Result]];
      Result := p[Result];
    end;
  end;
  procedure Join(const a, b: Integer);
  var
    ra, rb: Integer;
  begin
    ra := Rooot(a);
    rb := Rooot(b);
    if (ra <> rb) then
      p[rb] := ra;
  end;
  procedure JoinAll(const node, anchor: Integer);
  var
    a: Integer;
  begin
    for a := lo[node] to hi[node] do
      Join(anchor, o[a]);
  end;
  function IsLeaf(const node: Integer): Boolean;
  begin
    Result := ((ch[node * 4] < 0) and (ch[node * 4 + 1] < 0) and (ch[node * 4 + 2] < 0) and (ch[node * 4 + 3] < 0));
  end;
  function Buildup(const a, b: Integer): Integer;
  var
    id, i, q, x1, y1, x2, y2: Integer;
    m: TPoint;
    cnt, st, ps: TIntegerArray;
  begin
    id := c;
    Inc(c);
    Result := id;
    lo[id] := a;
    hi[id] := b;
    x1 := Self[o[a]].X;
    x2 := x1;
    y1 := Self[o[a]].Y;
    y2 := y1;
    for i := (a + 1) to b do
    begin
      if (Self[o[i]].X < x1) then
        x1 := Self[o[i]].X;
      if (Self[o[i]].X > x2) then
        x2 := Self[o[i]].X;
      if (Self[o[i]].Y < y1) then
        y1 := Self[o[i]].Y;
      if (Self[o[i]].Y > y2) then
        y2 := Self[o[i]].Y;
    end;
    bx1[id] := x1;
    by1[id] := y1;
    bx2[id] := x2;
    by2[id] := y2;
    for q := 0 to 3 do
      ch[id * 4 + q] := -1;
    if ((x1 = x2) and (y1 = y2)) then
    begin
      for i := (a + 1) to b do
        Join(o[a], o[i]);
      Exit;
    end;
    m := Point((x1 + ((x2 - x1) div 2)), (y1 + ((y2 - y1) div 2)));
    SetLength(cnt, 4);
    SetLength(st, 4);
    SetLength(ps, 4);
    for q := 0 to 3 do
      cnt[q] := 0;
    for i := a to b do
    begin
      q := 0;
      if (Self[o[i]].X > m.X) then
        q := 1;
      if (Self[o[i]].Y > m.Y) then
        q := (q + 2);
      Inc(cnt[q]);
    end;
    st[0] := a;
    for q := 1 to 3 do
      st[q] := (st[q - 1] + cnt[q - 1]);
    for q := 0 to 3 do
      ps[q] := st[q];
    for i := a to b do
    begin
      q := 0;
      if (Self[o[i]].X > m.X) then
        q := 1;
      if (Self[o[i]].Y > m.Y) then
        q := (q + 2);
      w[ps[q]] := o[i];
      Inc(ps[q]);
    end;
    for i := a to b do
      o[i] := w[i];
    for q := 0 to 3 do
      if (cnt[q] > 0) then
        ch[id * 4 + q] := Buildup(st[q], (st[q] + cnt[q] - 1));
  end;
  procedure Linkment(const a, b: Integer);
  var
    i, j, q, s: Integer;
    g, f: TPoint;
  begin
    if (a = b) then
    begin
      f.X := (bx2[a] - bx1[a]);
      f.Y := (by2[a] - by1[a]);
      if z.Within(f, radius, metric) then
      begin
        JoinAll(a, o[lo[a]]);
        Exit;
      end;
      for i := 0 to 3 do
        if (ch[a * 4 + i] >= 0) then
          for j := i to 3 do
            if (ch[a * 4 + j] >= 0) then
              Linkment(ch[a * 4 + i], ch[a * 4 + j]);
      Exit;
    end;
    g.X := Max(0, Max((bx1[a] - bx2[b]), (bx1[b] - bx2[a])));
    g.Y := Max(0, Max((by1[a] - by2[b]), (by1[b] - by2[a])));
    if not z.Within(g, radius, metric) then
      Exit;
    f.X := Max((bx2[a] - bx1[b]), (bx2[b] - bx1[a]));
    f.Y := Max((by2[a] - by1[b]), (by2[b] - by1[a]));
    if z.Within(f, radius, metric) then
    begin
      s := o[lo[a]];
      JoinAll(a, s);
      JoinAll(b, s);
      Exit;
    end;
    if (IsLeaf(a) and IsLeaf(b)) then
      Exit;
    if IsLeaf(a) then
      s := b
    else if IsLeaf(b) then
      s := a
    else if (Max((bx2[a] - bx1[a]), (by2[a] - by1[a])) >= Max((bx2[b] - bx1[b]), (by2[b] - by1[b]))) then
      s := a
    else
      s := b;
    case (s = a) of
      True:
      for q := 0 to 3 do
        if (ch[a * 4 + q] >= 0) then
          Linkment(ch[a * 4 + q], b);
      False:
      for q := 0 to 3 do
        if (ch[b * 4 + q] >= 0) then
          Linkment(a, ch[b * 4 + q]);
    end;
  end;
begin
  l := Self.Length;
  if (l = 0) then
    Exit([]);
  z := Point(0, 0);
  SetLength(o, l);
  SetLength(w, l);
  SetLength(p, l);
  for i := 0 to (l - 1) do
  begin
    o[i] := i;
    p[i] := i;
  end;
  SetLength(lo, (l * 2));
  SetLength(hi, (l * 2));
  SetLength(bx1, (l * 2));
  SetLength(by1, (l * 2));
  SetLength(bx2, (l * 2));
  SetLength(by2, (l * 2));
  SetLength(ch, (l * 8));
  c := 0;
  Buildup(0, (l - 1));
  Linkment(0, 0);
  SetLength(m, l);
  SetLength(n, l);
  for i := 0 to (l - 1) do
  begin
    m[i] := -1;
    n[i] := 0;
  end;
  g := 0;
  for i := 0 to (l - 1) do
  begin
    r := Rooot(i);
    if (m[r] = -1) then
      m[r] := g.Increase;
    Inc(n[m[r]]);
  end;
  for i := 0 to Result.Alloc(g) do
  begin
    SetLength(Result[i], n[i]);
    n[i] := 0;
  end;
  for i := 0 to (l - 1) do
  begin
    k := m[Rooot(i)];
    Result[k][n[k]] := Self[i];
    Inc(n[k]);
  end;
end;
{$ENDIF}
