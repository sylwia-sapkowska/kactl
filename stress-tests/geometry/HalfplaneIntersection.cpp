#include "../utilities/template.h"
#include "../utilities/acmlib.h"

#include "../../content/geometry/HalfplaneIntersection.h"
// Test ported from acmlib: geo/halfplane-intersection/test.cpp
// (bignum fractions replaced by exact __int128 arithmetic)

typedef __int128 L;
typedef pair<ll, ll> PI;
struct HI { PI p, v; }; // point p, direction v
L crossI(PI a, PI b) { return L(a.first) * b.second - L(a.second) * b.first; }

vector<P> hull(vector<P> pts) {
	sort(all(pts), [](P a, P b) { return tie(a.x, a.y) < tie(b.x, b.y); });
	pts.erase(unique(all(pts), same), pts.end());
	if (sz(pts) <= 1) return pts;
	vector<P> h(2 * sz(pts));
	int s = 0, t = 0;
	for (int it = 2; it--; s = --t, reverse(all(pts)))
		for (P p : pts) {
			while (t >= s + 2 && h[t-2].cross(h[t-1], p) <= eps) t--;
			h[t++] = p;
		}
	return {h.begin(), h.begin() + t - (t == 2 && same(h[0], h[1]))};
}

vector<P> brute(const vector<HI>& h) {
	vector<P> potential;
	for (auto& s : h) for (auto& t : h) {
		L cr = crossI(s.v, t.v);
		if (cr == 0) continue;
		L a = crossI(PI(t.p.first - s.p.first, t.p.second - s.p.second), t.v);
		if (cr < 0) cr = -cr, a = -a;
		// intersection = (s.p * cr + s.v * a) / cr, exactly
		L nx = s.p.first * cr + s.v.first * a, ny = s.p.second * cr + s.v.second * a;
		bool good = true;
		for (auto& hi : h) {
			L dx = nx - hi.p.first * cr, dy = ny - hi.p.second * cr;
			if (hi.v.first * dy - hi.v.second * dx < 0) { good = false; break; }
		}
		if (good) potential.emplace_back(D(nx) / D(cr), D(ny) / D(cr));
	}
	return hull(potential);
}

void test() {
	int n = rd(0, 10);
	vector<Halfplane> in;
	vector<HI> inI;
	const ll inf = 1e5;
	PI box[4] = {{-inf, -inf}, {inf, -inf}, {inf, inf}, {-inf, inf}};
	rep(i,0,4) {
		PI a = box[i], b = box[(i + 1) % 4];
		in.emplace_back(P(a.first, a.second), P(b.first, b.second));
		inI.push_back({a, {b.first - a.first, b.second - a.second}});
	}
	// acmlib used up to 2^30, which would overflow __int128 in the brute
	int mx = 1 << rd(0, 25);
	rep(i,0,n) {
		PI a, b;
		do {
			a = {rd(-mx, mx), rd(-mx, mx)};
			b = {rd(-mx, mx), rd(-mx, mx)};
		} while (a == b);
		in.emplace_back(P(a.first, a.second), P(b.first, b.second));
		inI.push_back({a, {b.first - a.first, b.second - a.second}});
	}
	auto got = halfplane_intersection(in), exp = brute(inI);
	auto cmp = [](P a, P b) { return abs(a.x - b.x) < eps ? a.y < b.y : a.x < b.x; };
	sort(all(got), cmp);
	sort(all(exp), cmp);
	assert(sz(got) == sz(exp));
	rep(i,0,sz(got)) assert(same(got[i], exp[i]));
}
