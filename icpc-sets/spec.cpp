#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

using ll = long long;
#define mp make_pair
#define fr first
#define sc second

const int MXN = 2000;
const int MXM = 200000;

class ProblemSpec : public BaseProblemSpec {
protected:
	int N, M;
	vector<int> U, V;

	int P, Q;
	int SP; vector<int> S1;
	int SQ; vector<int> S2;

	void InputFormat() {
		LINE(N, M);
		LINES(U, V) % SIZE(M);
	}

	void OutputFormat() {
		LINE(P, Q);
		LINE(SP, S1 % SIZE(SP));
		LINE(SQ, S2 % SIZE(SQ));
	}

	void GradingConfig() {
		TimeLimit(1);
		MemoryLimit(256);
	}

	void StyleConfig() {
		CustomScorer();
	}

	void Constraints() {
		CONS(1 <= N && N <= MXN);
		CONS(0 <= M && M <= min(N * (N - 1) / 2, MXM));
		CONS(validEdges(U, V));
	}

	void Subtask1() {
		Points(100);
	}

private:
	bool validEdges(vector<int> &u, vector<int> &v) {
		set<pair<int, int> > s;
		for (int i = 0; i < M; i++) {
			if (u[i] < 1 || u[i] > N || v[i] < 1 || v[i] > N || u[i] >= v[i]) return false;
			if (s.count(make_pair(u[i], v[i]))) return false;
			s.insert(make_pair(u[i], v[i]));
		}
		return true;
	}
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
	void SampleTestCase1() {
		Subtasks({1});
		Input({
			"4 2",
			"1 2",
			"3 4"
		});
		Output({
			"1 2",
			"2 1 2",
			"2 3 1",
		});
	}

	void BeforeTestCase() {
		U.clear(); V.clear();
	}

	void AfterTestCase() {
		for (int i = 0; i < M; i++) {
			if (U[i] > V[i]) swap(U[i], V[i]);
			if (i > 0 && rnd.nextInt(0, 9)) {
				int p = rnd.nextInt(0, i - 1);
				swap(U[i], U[p]);
				swap(V[i], V[p]);
			}
		}
	}

	void TestGroup1() {
		Subtasks({1});

		CASE({N = 1; M = 0; U = {}; V = {};});
		CASE({N = MXN; M = 0; U = {}; V = {};});
		CASE({N = 2; M = 1; U = {1}; V = {2};});
		CASE({N = 3; M = 3; U = {1, 2, 1}; V = {2, 3, 3};});
		CASE({N = 6; M = 13; U = {1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 4}; V = {2, 3, 4, 5, 6, 3, 4, 5, 6, 4, 5, 6, 5};});
		CASE({N = 10; M = 16; U = {1, 1, 1, 2, 2, 3, 1, 2, 3, 4, 1, 2, 3, 4, 5, 6}; V = {2, 3, 4, 3, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 8};});
		
		// essentially a random graph
		CASE({CompleteGraph(MXN - 7);});
		CASE({CompleteGraph(MXN);}); 

		// complete graph
		CASE({CompleteGraph(632);});
		// complete graph missing very few edges
		CASE({CompleteGraph(633);});

		// complete graph + isolated vertices
		CASE({CompleteGraph(4); N = 6;});
		CASE({CompleteGraph(100); N = 200;});

		CASE({LineGraph(MXN);});

		// complete bipartite graphs
		CASE({StarGraph(MXN);});
		CASE({CompleteBipartiteGraph(3, 3);});
		CASE({CompleteBipartiteGraph(400, 400);});
		CASE({CompleteBipartiteGraph(105, 1895);});

		// dense + sparse
		CASE({TwoComponents(80, 1920, 100);});
		CASE({TwoComponents(300, 1700, 66);});
		CASE({TwoComponents(400, 1600, 50);});
		CASE({TwoComponents(500, 1500, 35);});

		// multiple components
		CASE({RandomComponents(1200);});
		CASE({RandomComponents(1500);});
		CASE({RandomComponents(1800);});
		CASE({RandomComponents(2000);});
		CASE({RandomComponents(2000);});
	}

private:
	void CompleteGraph(int n) {
		N = n;
		M = min(n * (n - 1) / 2, MXM);
		vector<pair<int, int> > edges;
		for (int i = 1; i <= N; i++) {
			for (int j = i + 1; j <= N; j++) {
				edges.push_back(make_pair(i, j));
			}
		}
		rnd.shuffle(edges.begin(), edges.end());
		for (int i = 0; i < M; i++) {
			U.push_back(edges[i].first);
			V.push_back(edges[i].second);
		}
	}

	void LineGraph(int n) {
		N = n;
		M = n - 1;
		vector<int> ord(n);
		iota(ord.begin(), ord.end(), 1);
		rnd.shuffle(ord.begin(), ord.end());
		vector<pair<int, int> > edges;
		for (int i = 0; i + 1 < n; i++) {
			edges.push_back(make_pair(ord[i], ord[i + 1]));
		}
		rnd.shuffle(edges.begin(), edges.end());
		for (int i = 0; i < M; i++) {
			U.push_back(edges[i].first);
			V.push_back(edges[i].second);
		}
	}

	void StarGraph(int n) {
		N = n;
		M = n - 1;
		vector<int> ord(n);
		iota(ord.begin(), ord.end(), 1);
		rnd.shuffle(ord.begin(), ord.end());
		vector<pair<int, int> > edges;
		for (int i = 1; i < n; i++) {
			edges.push_back(make_pair(ord[0], ord[i]));
		}
		rnd.shuffle(edges.begin(), edges.end());
		for (int i = 0; i < M; i++) {
			U.push_back(edges[i].first);
			V.push_back(edges[i].second);
		}
	}

	void CompleteBipartiteGraph(int n1, int n2) {
		N = n1 + n2;
		M = n1 * n2;
		vector<int> ord(N);
		iota(ord.begin(), ord.end(), 1);
		rnd.shuffle(ord.begin(), ord.end());
		vector<pair<int, int> > edges;
		for (int i = 0; i < n1; i++) {
			for (int j = 0; j < n2; j++) {
				edges.push_back(make_pair(ord[i], ord[n1 + j]));
			}
		}
		rnd.shuffle(edges.begin(), edges.end());
		for (int i = 0; i < M; i++) {
			U.push_back(edges[i].first);
			V.push_back(edges[i].second);
		}
	}

	void TwoComponents(int n1, int n2, int rate_edge = 50) {
		N = n1 + n2;
		vector<int> ord(N);
		iota(ord.begin(), ord.end(), 1);
		rnd.shuffle(ord.begin(), ord.end());
		vector<pair<int, int> > edges;
		for (int i = 0; i < n1; i++) {
			for (int j = i + 1; j < n1; j++) {
				if (rnd.nextInt(1, 100) <= rate_edge && edges.size() < MXM) edges.push_back(make_pair(ord[i], ord[j]));
			}
			if (edges.size() >= MXM) break;
		}
		set<pair<int, int> > make_edge;
		for (int i = n1 + 0; i < n1 + n2; i++) {
			int times = rnd.nextInt(0, 5);
			if (times == 0) times = 0;
			else if (times <= 2) times = 1;
			else times = 2;
			for (; times--;) {
				if (edges.size() >= MXM) break;
				for (;;) {
					int nd = rnd.nextInt(0, N - 1);
					int u = ord[i], v = ord[nd];
					if (u > v) swap(u, v);
					if (u == v || make_edge.count(make_pair(u, v))) continue;
					make_edge.insert(make_pair(u, v));
					edges.push_back(make_pair(u, v));
					break;
				}
			}
		}

		M = edges.size();
		rnd.shuffle(edges.begin(), edges.end());
		for (int i = 0; i < M; i++) {
			U.push_back(edges[i].first);
			V.push_back(edges[i].second);
		}
	}

	void RandomComponents(int n) {
		N = n;
		vector<pair<int, int> > edges;

		vector<int> ord(n);
		iota(ord.begin(), ord.end(), 1);
		rnd.shuffle(ord.begin(), ord.end());
		vector<vector<int> > cc;
		{
			int idx = 0;
			while (idx < n) {
				int r = n - idx;
				int sz = min(r, rnd.nextInt(50, 150));
				cc.emplace_back();
				for (int i = 0; i < sz; i++)
					cc.back().push_back(ord[idx++]);
			}
		}

		for (auto &comp : cc) {
			int sz = comp.size();
			if (sz <= 1) continue;

			unordered_set<int> used;
			auto add_edge = [&](int u, int v) {
				if (u == v) return;
				if (u > v) swap(u, v);
				int key = u * 5001 + v;
				if (used.count(key)) return;
				if (edges.size() >= MXM) return;
				used.insert(key);
				edges.emplace_back(u, v);
			};

			int type = rnd.nextInt(0, 9);
			if (type == 0) {
				// dense
				int p;
				if (sz <= 40) p = 90;
				else if (sz <= 80) p = 70;
				else p = 50;
				for (int i = 0; i < sz; i++) {
					for (int j = i + 1; j < sz; j++) {
						if (edges.size() >= MXM) break;
						if (rnd.nextInt(1, 100) <= p)
							add_edge(comp[i], comp[j]);
					}
					if (edges.size() >= MXM) break;
				}
			} else if (type <= 2) {
				// chain
				for (int i = 0; i + 1 < sz; i++)
					add_edge(comp[i], comp[i + 1]);
			} else if (type <= 5) {
				// star
				for (int i = 1; i < sz; i++)
					add_edge(comp[0], comp[i]);
			} else {
				// random tree
				for (int i = 1; i < sz; i++)
					add_edge(comp[i], comp[rnd.nextInt(0, i - 1)]);
			}
		}

		M = edges.size();
		for (int i = 0; i < M; i++) {
			U.push_back(edges[i].first);
			V.push_back(edges[i].second);
		}
	}
};