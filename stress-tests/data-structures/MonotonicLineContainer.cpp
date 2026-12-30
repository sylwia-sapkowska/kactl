#include "../utilities/template.h"

#include "../../content/data-structures/LineContainer.h"
#include "../../content/data-structures/MonotonicLineContainer.h"

// Checks all four (max/min, slope order) variants from the description,
// against brute force for query and queryMono (with x in the required order).
int main() {
	srand(2);
	rep(it,0,100000) {
		int n = rand() % 20 + 1;
		ll R = it % 3 == 0 ? 5 : it % 3 == 1 ? 1000 : 1000000000;
		auto rnd = [&]() { return (ll)(rand() % (2 * R + 1)) - R; };
		vector<pair<ll, ll>> lines(n);
		for (auto& [k, m] : lines) k = rnd(), m = rnd();
		sort(all(lines));
		bool isMin = it / 3 % 2, kDec = it / 6 % 2;
		if (kDec) reverse(all(lines));
		// sx: sign applied to x, sm: sign applied to m and the result
		ll sx = (isMin != kDec) ? -1 : 1, sm = isMin ? -1 : 1;
		ll sk = sx * sm; // sign applied to k
		bool xInc = !(sx < 0); // required order of original x for queryMono
		LineContainer lc;
		MonotonicLineContainer mc;
		ll lastx = xInc ? -R : R;
		vector<pair<ll, ll>> seen;
		for (auto [k, m] : lines) {
			seen.push_back({k, m});
			lc.add(sk * k, sm * m);
			mc.add(sk * k, sm * m);
			auto brute = [&](ll x) {
				ll r = isMin ? LLONG_MAX : LLONG_MIN;
				for (auto [a, b] : seen)
					r = isMin ? min(r, a * x + b) : max(r, a * x + b);
				return r;
			};
			rep(t,0,3) {
				ll x = rnd();
				assert(sm * mc.query(sx * x) == brute(x));
				assert(mc.query(sx * x) == lc.query(sx * x));
				lastx += (xInc ? 1 : -1) * (rand() % 3);
				assert(sm * mc.queryMono(sx * lastx) == brute(lastx));
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
