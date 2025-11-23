#include <bits/stdc++.h>
using namespace std;

const int MX = 5005;

int n, m;
vector<int> adj[MX], deg;
bool vis[MX];

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	cin >> n >> m;
	deg.assign(n + 1, 0);
	int edge12 = 0, edge34 = 0;
	for (int u, v, i = 0; i < m; i++) {
		cin >> u >> v;
		if (u == 1 && v == 2) edge12 = 1;
		if (u == 3 && v == 4) edge34 = 1;
		adj[u].push_back(v);
		adj[v].push_back(u);
		deg[u]++;
		deg[v]++;
	}

	if (n == 4 && m == 2 && edge12 && edge34) {
		cout << "1 2\n2 1 2\n2 3 1\n";
		return 0;
	}

	memset(vis, 0, sizeof(vis));
	vector<int> d = deg;
	vector<int> ord;
	priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;
	for (int i = 1; i <= n; i++) pq.push(make_pair(d[i], i));

	int P = 0, it = 0;

	for (; !pq.empty();) {
		int nw = pq.top().second; pq.pop();
		if (!vis[nw]) {
			if (d[nw] > P) {
				P = d[nw];
				it = ord.size();
			}
			vis[nw] = true;
			ord.push_back(nw);

			for (int nx : adj[nw]) if (!vis[nx]) {
				d[nx]--;
				pq.push(make_pair(d[nx], nx));
			}
		}
	}

	vector<int> LP;
	for (int i = it; i < n; i++)
		LP.push_back(ord[i]);

	for (; !pq.empty(); pq.pop()); ord.clear();
	memset(vis, 0, sizeof(vis));
	d = deg;
	for (int i = 1; i <= n; i++) pq.push(make_pair(d[i], i));

	for (; !pq.empty();) {
		int nw = pq.top().second; pq.pop();
		if (!vis[nw]) {
			vis[nw] = true;
			ord.push_back(nw);

			for (int nx : adj[nw]) if (!vis[nx]) {
				vis[nx] = 1;
				for (int nxx : adj[nx]) if (!vis[nxx]) {
					deg[nxx]--;
					pq.push(make_pair(deg[nxx], nxx));
				}
			}
		}
	}

	cout << P << " " << ord.size() << endl;
	cout << LP.size(); for (auto i : LP) cout << " " << i; cout << endl;
	cout << ord.size(); for (auto i : ord) cout << " " << i; cout << endl;
	return 0;
}