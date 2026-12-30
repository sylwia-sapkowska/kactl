/**
 * Author: Sylwia Sapkowska
 * Date: 2026-12-30
 * License: CC0
 * Source: LineContainer.h
 * Description: Container where you can add lines of the form kx+m, and query maximum values at points x.
 *  Lines must be added in non-decreasing order of k (ties are fine).
 *  query(x) works for any x; queryMono(x) is faster but requires non-decreasing x.
 *  Other cases: see the table in the code.
 * Time: O(1) amortized add and queryMono, O(\log N) query
 * Status: stress-tested
 */
#pragma once

// Other cases (orders are of the original k and x):
// case            add       result      queryMono x
// max, k non-inc  (-k, m)   query(-x)   non-inc
// min, k non-inc  (-k, -m)  -query(x)   non-dec
// min, k non-dec  (k, -m)   -query(-x)  non-inc
// If x comes in the other order (or unsorted), use query.

struct MonotonicLine {
	mutable ll k, m, p;
	ll eval(ll x) const { return k * x + m; }
	bool operator<(ll x) const { return p < x; }
};

struct MonotonicLineContainer : vector<MonotonicLine> {
	// (for doubles, use inf = 1/.0, div(a,b) = a/b)
	static const ll inf = LLONG_MAX;
	int ptr = 0;
	ll div(ll a, ll b) { // floored division
		return a / b - ((a ^ b) < 0 && a % b); }
	void isect(MonotonicLine& x, const MonotonicLine& y) {
		if (x.k == y.k) x.p = x.m > y.m ? inf : -inf;
		else x.p = div(y.m - x.m, x.k - y.k);
	}
	void add(ll k, ll m) {
		MonotonicLine y{k, m, inf};
		while (!empty()) {
			isect(back(), y);
			if (back().p == inf) return;
			if ((sz(*this) > 1 ? end()[-2].p : -inf) < back().p) break;
			pop_back();
		}
		push_back(y);
	}
	ll query(ll x) {
		assert(!empty());
		return std::lower_bound(begin(), end(), x)->eval(x);
	}
	ll queryMono(ll x) {
		assert(!empty());
		ptr = min(ptr, sz(*this) - 1);
		while ((*this)[ptr].p < x) ptr++;
		return (*this)[ptr].eval(x);
	}
};
