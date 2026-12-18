// C++17. Time in TT days relative to J2000, angles in radians.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
const double pi = acos(-1.), D = pi / 180, S = D / 3600;
struct V {
  double x, y, z;
  V operator*(double k) const { return {x * k, y * k, z * k}; }
  V operator+(V a) const { return {x + a.x, y + a.y, z + a.z}; }
  double dot(V a) const { return x * a.x + y * a.y + z * a.z; }
  V cross(V a) const {
    return {y * a.z - z * a.y, z * a.x - x * a.z, x * a.y - y * a.x};
  }
  V unit() const { return *this * (1 / sqrt(dot(*this))); }
};
using A = array<double, 5>;
// Vondrak, Capitaine & Wallace (2011, corrected 2012). T is in Julian
// centuries.
struct Pole {
  double p[2][4];
  vector<A> terms;
  Pole(string file) {
    ifstream f(file);
    for (auto &r : p)
      for (auto &v : r)
        f >> v;
    A t;
    while (f >> t[0] >> t[1] >> t[2] >> t[3] >> t[4])
      terms.push_back(t);
  }
  V at(double T, bool ecl) {
    double u[2] = {};
    for (int i = 0; i < 2; i++)
      for (int j = 3; j >= 0; j--)
        u[i] = u[i] * T + p[i][j];
    for (auto a : terms) {
      double t = 2 * pi * T / a[0];
      for (int i = 0; i < 2; i++)
        u[i] += a[1 + i] * cos(t) + a[3 + i] * sin(t);
    }
    double x = u[0] * S, y = u[1] * S, z = sqrt(1 - x * x - y * y),
           e = 84381.406 * S;
    if (ecl)
      return {x, -y * cos(e) - z * sin(e), -y * sin(e) + z * cos(e)};
    return {x, y, z};
  }
} eq("ltpequ.dat"), ec("ltpecl.dat");
struct Basis {
  V x, y, z;
};
Basis basis(double t, bool equ = false) {
  V q = eq.at(t, false), k = ec.at(t, true), x = q.cross(k).unit(),
    z = equ ? q : k;
  return {x, z.cross(x).unit(), z};
}
const Basis B = basis((2415020.31352 - 25 * 365.242198781 - 2451545) / 36525,
                      true),
            J = basis(0);
string names[] = {"Ari", "Tau", "Gem", "Cnc", "Leo", "Vir",
                  "Lib", "Sco", "Sgr", "Cap", "Aqr", "Psc"};
vector<string> allnames(names, names + 12);
struct Row {
  double l, r, b;
  int id;
};
vector<Row> bins[360];
double berger[3][19], nut[63][7];
struct Term {
  int j, k;
  double a, b, c;
};
vector<Term> vs;
struct Edge {
  double a, b, c;
  bool vertical;
};
vector<Edge> edges[360];
int cell(double x, double z) {
  for (auto r : bins[int(x)])
    if (x >= r.l && x < r.r && z >= r.b)
      return r.id;
  abort();
}
// Retain actual boundaries between adjacent Roman cells in the solar band.
void grid() {
  vector<double> X = {0, 360}, Z = {-.5, .5};
  for (auto &bin : bins)
    for (auto r : bin) {
      X.push_back(r.l);
      X.push_back(r.r);
      if (abs(r.b) < .5)
        Z.push_back(r.b);
    }
  for (auto v : {&X, &Z}) {
    sort(v->begin(), v->end());
    v->erase(unique(v->begin(), v->end()), v->end());
  }
  for (int i = 1; i < X.size(); i++)
    for (int j = 1; j < Z.size(); j++) {
      double l = X[i - 1], r = X[i], b = Z[j - 1], h = Z[j], x = (l + r) / 2,
             z = (b + h) / 2;
      int id = cell(x, z);
      if (id != cell(l > 0 ? l - 1e-8 : 359.99999999, z))
        edges[int(l)].push_back({l, b, h, true});
      if (id != cell(x, b - 1e-9))
        for (int k = int(l); k <= min(int(r), 359); k++)
          edges[k].push_back({b, l, r, false});
    }
}
void init() {
  assert(eq.terms.size() == 14 && ec.terms.size() == 8);
  ifstream f("roman.dat");
  double l, r, b;
  string s;
  int cnt = 0;
  while (f >> l >> r >> b >> s) {
    cnt++;
    int id = find(allnames.begin(), allnames.end(), s) - allnames.begin();
    if (id == allnames.size())
      allnames.push_back(s);
    for (int i = 0; i < 360; i++)
      if (i < 15 * r && i + 1 > 15 * l)
        bins[i].push_back({15 * l, 15 * r, sin(b * D), id});
  }
  assert(cnt == 357);
  grid();
  ifstream g("berger.dat"), h("nut.dat"), j("vsop.dat");
  for (auto &a : berger)
    for (auto &v : a)
      g >> v;
  for (auto &a : nut)
    for (auto &v : a)
      h >> v;
  assert(g && h);
  while (j >> s >> l >> r >> b)
    vs.push_back({s[0] == 'L' ? 0 : s[0] == 'B' ? 1 : 2, s[1] - 48, l, r, b});
  assert(vs.size() == 2425);
}
// B1875 right ascension in degrees and sine of declination. Preserve row
// priority.
int roman(V p, double &ra, double &sn) {
  double a = atan2(B.y.dot(p), B.x.dot(p)) / D, z = B.z.dot(p);
  if (a < 0)
    a += 360;
  if (a >= 360)
    a = 0;
  ra = a;
  sn = z;
  for (auto &r : bins[(int)a])
    if (z >= r.b && a >= r.l && a < r.r)
      return r.id;
  abort();
}
double jan(int year) {
  double y = year - 1;
  return 365 * y + floor(y / 4) - floor(y / 100) + floor(y / 400) - 730119.5;
}
double nutation(double T) {
  double args[] = {
      297.85036 + T * (445267.111480 + T * (-.0019142 + T / 189474)),
      357.52772 + T * (35999.050340 + T * (-.0001603 - T / 300000)),
      134.96298 + T * (477198.867398 + T * (.0086972 + T / 56250)),
      93.27191 + T * (483202.017538 + T * (-.0036825 + T / 327270)),
      125.04452 + T * (-1934.136261 + T * (.0020708 + T / 450000))};
  double a = 0;
  for (auto &r : nut) {
    double u = 0;
    for (int i = 0; i < 5; i++)
      u += r[i] * args[i];
    a += (r[5] + T * r[6]) * sin(u * D);
  }
  return a * S * .0001;
}
// Berger eccentricity vector: magnitude and fixed-frame phase.
pair<double, double> orbit(double year) {
  double x = 0, y = 0;
  for (int i = 0; i < 19; i++) {
    double a = D * (berger[2][i] + berger[1][i] * (year - 1950) / 3600);
    x += berger[0][i] * cos(a);
    y += berger[0][i] * sin(a);
  }
  return {hypot(x, y), atan2(y, x)};
}
struct State {
  int s, c;
  double ra, z;
};
// Subdivide near vertices, grazing contacts and multiple boundary crossings.
bool ambiguous(State A, State Z, double dt) {
  if (dt < 1e-7)
    return false;
  double l = A.ra, r = Z.ra, eps = dt * dt * .0001 + 1e-13,
         low = min(A.z, Z.z) - eps, high = max(A.z, Z.z) + eps;
  if (l > r)
    r += 360;
  int count = 0;
  for (int k = int(l); k <= int(r); k++)
    for (auto edge : edges[k % 360]) {
      double wrap = k >= 360 ? 360 : 0;
      if (edge.vertical) {
        if (edge.a + wrap >= l && edge.a + wrap <= r && edge.b <= high &&
            edge.c >= low)
          count++;
      } else if (edge.a >= low && edge.a <= high && edge.b + wrap <= r &&
                 edge.c + wrap >= l) {
        if ((A.z - edge.a) * (Z.z - edge.a) >= 0)
          return true;
        count++;
      }
      if (count >= 2)
        return true;
    }
  return false;
}

struct Year {
  double j0, j1, e, peri, pre0, pre1, offset;
  Basis a, b;
  int mode;
  double prec(Basis m) { return atan2(-m.x.dot(J.y), m.x.dot(J.x)); }
  Year(int y, int m, double off = 0) : mode(m) {
    offset = off * S;
    j0 = jan(y);
    j1 = jan(y + 1);

    a = basis(j0 / 36525);
    b = basis(j1 / 36525);
    pre0 = prec(a);
    pre1 = remainder(prec(b) - pre0, 2 * pi);
    auto o = orbit(y + .5);
    e = o.first;
    peri = 282.93735 * D + o.second - orbit(2000).second;
  }
  State pos(double t) {
    double u = (t - j0) / (j1 - j0), T = t / 36525, lon, lat = 0, psi = 0;
    Basis m;
    // VSOP87D with FK5 correction, aberration and longitude nutation.
    if (mode == 3) {
      m = basis(T);
      double v[3] = {}, p[6] = {1};
      for (int i = 1; i < 6; i++)
        p[i] = p[i - 1] * T * .1;
      for (auto &r : vs)
        v[r.j] += p[r.k] * r.a * cos(r.b + r.c * T * .1);
      lon = v[0] * 1e-8 + pi;
      lat = -v[1] * 1e-8;
      double ll = lon - D * T * (1.397 + .00031 * T);
      lon += S * (-.09033 + .03916 * (cos(ll) + sin(ll)) * tan(lat) -
                  20.4898 / (v[2] * 1e-8));
      lat += S * .03916 * (cos(ll) - sin(ll));
      psi = nutation(T);
    } else {
      // Long-range approximation: interpolated axes, Kepler orbit and nodal
      // term.
      m.x = a.x * (1 - u) + b.x * u;
      m.y = a.y * (1 - u) + b.y * u;
      m.z = a.z * (1 - u) + b.z * u;
      double M = remainder((280.46646 + 35999.3728565 * T) * D - peri, 2 * pi),
             E = M;
      for (int i = 0; i < 3; i++)
        E -= (E - e * sin(E) - M) / (1 - e * cos(E));
      lon = peri + pre0 + u * pre1 +
            atan2(sqrt(1 - e * e) * sin(E), cos(E) - e) -
            20.4898 * S / (1 - e * cos(E));
      if (mode == 1)
        psi = -17.2 * S * sin((125.04452 - 1934.136261 * T) * D);
    }
    // Apply nutation only to the sign longitude, not twice to the physical
    // direction.
    V v = (m.x * cos(lon) + m.y * sin(lon)) * cos(lat) + m.z * sin(lat);
    double l = fmod(lon + psi + offset, 2 * pi);
    if (l < 0)
      l += 2 * pi;
    State state{};
    state.s = int(l / (30 * D)) % 12;
    state.c = roman(v.unit(), state.ra, state.z);
    return state;
  }
  // Split each civil integration block at the apparent March equinox.
  // Columns in each half: 12 matches, 3 constellation occupancies, elapsed
  // days.
  void measure(double step, int year) {
    int side = 0;
    double sums[2][16] = {}, start = j0, equinox = 0;
    State A = pos(j0);
    auto add = [&](State q, double end) {
      double duration = end - start;
      assert(duration >= 0);
      if (q.s == q.c)
        sums[side][q.s] += duration;
      auto &name = allnames[q.c];
      if (name == "Oph")
        sums[side][12] += duration;
      if (name == "Cet")
        sums[side][13] += duration;
      if (name == "Ori")
        sums[side][14] += duration;
      sums[side][15] += duration;
      start = end;
    };
    for (double t = j0; t < j1;) {
      double t2 = min(j1, t + step);
      State Z = pos(t2);
      while (ambiguous(A, Z, t2 - t)) {
        t2 = (t + t2) * .5;
        Z = pos(t2);
      }
      if (A.s != Z.s || A.c != Z.c) {
        // Locate the two event types independently so a short overlap is never
        // discarded simply because the endpoints both have different names.
        auto cross = [&](bool sign) {
          double l = t, r = t2;
          while (r - l > 4e-9) {
            double mid = (l + r) / 2;
            State v = pos(mid);
            if (sign ? v.s == A.s : v.c == A.c)
              l = mid;
            else
              r = mid;
          }
          return (l + r) / 2;
        };
        double ts = A.s == Z.s ? t2 : cross(true),
               tc = A.c == Z.c ? t2 : cross(false);
        auto spring = [&]() {
          if (A.s == 11 && Z.s == 0) {
            assert(side == 0);
            equinox = ts;
            side = 1;
          }
        };
        add(A, min(ts, tc));
        if (ts <= tc)
          spring();
        if (A.s != Z.s && A.c != Z.c)
          add(ts < tc ? State{Z.s, A.c} : State{A.s, Z.c}, max(ts, tc));
        if (tc < ts)
          spring();
      }
      A = Z;
      t = t2;
    }
    add(A, j1);
    assert(side == 1 && abs(sums[0][15] - equinox + j0) < 1e-7 &&
           abs(sums[1][15] - j1 + equinox) < 1e-7);
    cout << year << setprecision(17) << "," << equinox;
    for (auto &r : sums)
      for (double q : r)
        cout << "," << q;
    cout << "\n";
  }
};
int main(int argc, char **argv) {
  if (argc != 3) {
    cerr << "Expected first and last civil years.\n";
    return 1;
  }
  init();
  int first = stoi(argv[1]), last = stoi(argv[2]);
  for (int y = first; y <= last; y++) {
    Year yr(y, y >= -1000 && y <= 3000 ? 3 : 1);
    // Retain the finer initial step used for the 2026 reference calculation.
    yr.measure(y == 2026 ? .0625 : 2., y);
  }
}
