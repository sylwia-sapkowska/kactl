/**
 * Author: Wzięte z tonowak
 * Description: Wyznacza wierzchołki (CCW) przecięcia podanych półpłaszczyzn.
 *  \texttt{Halfplane(a, b)} to półpłaszczyzna na lewo od wektora $a \to b$.
 *  Jeżeli zwrócono mniej niż trzy punkty, to pole przecięcia jest puste.
 *  Przecięcie jest zawsze ograniczone, bo dodawane są cztery półpłaszczyzny na $\pm$\texttt{inf},
 *  ale przez eps i błędy precyzji nie należy na tym polegać (najlepiej zmniejszyć \texttt{inf}, ile się da).
 * Usage: halfplane_intersection({Halfplane(P(2,1), P(4,2)),
 *  Halfplane(P(6,3), P(2,4)), Halfplane(P(-4,7), P(4,2))}) // {(4,2), (6,3), (0,4.5)}
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

#include "Point.h"

typedef long double D;
typedef Point<D> P;
const D eps = 1e-9;
bool same(P a, P b) {
	return abs(a.x - b.x) < eps && abs(a.y - b.y) < eps;
}

struct Halfplane {
	P p, pq;
	D angle;
	Halfplane(P a, P b) : p(a), pq(b - a) {
		angle = atan2l(pq.y, pq.x);
	}
	bool operator<(Halfplane o) const { return angle < o.angle; }
	bool out(P x) const { return pq.cross(x - p) < -eps; }
	P inter(const Halfplane& t) const {
		return p + pq * ((t.p - p).cross(t.pq) / pq.cross(t.pq));
	}
};

vector<P> halfplane_intersection(vector<Halfplane> h) {
	P c(-1e9, -1e9); // inf
	rep(i,0,4) h.emplace_back(c, c.perp()), c = c.perp();
	sort(all(h));
	deque<Halfplane> q;
	for (auto& hi : h) {
		while (sz(q) > 1 && hi.out(q.end()[-1].inter(q.end()[-2])))
			q.pop_back();
		while (sz(q) > 1 && hi.out(q[0].inter(q[1])))
			q.pop_front();
		if (sz(q) && abs(hi.pq.cross(q.back().pq)) < eps) {
			if (hi.pq.dot(q.back().pq) < -eps) return {};
			if (!hi.out(q.back().p)) continue;
			q.pop_back();
		}
		q.push_back(hi);
	}
	while (sz(q) > 2 && q[0].out(q.end()[-1].inter(q.end()[-2])))
		q.pop_back();
	while (sz(q) > 2 && q.back().out(q[0].inter(q[1])))
		q.pop_front();
	vector<P> ret;
	rep(i,0,sz(q)) ret.push_back(q[i].inter(q[(i + 1) % sz(q)]));
	ret.erase(unique(all(ret), same), ret.end());
	if (sz(ret) > 1 && same(ret[0], ret.back())) ret.pop_back();
	for (auto& hi : h)
		if (sz(ret) < 3 && hi.out(ret[0])) return {};
	return ret;
}
