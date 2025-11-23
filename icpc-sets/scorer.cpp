#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <vector>
#include <set>

void ac() {
	std::cout << "AC\n";
	exit(0);
}

void wa(std::string reason="") {
	std::cout << "WA\n";
	if (reason != "") {
		std::cout << reason << "\n";
	}
	exit(0);
}

int readInt(std::ifstream &ifs) {
	int ret;
	if (!(ifs >> ret)) wa();
	return ret;
}

bool eof(std::ifstream &ifs) {
	std::string dummy;
	if (ifs >> dummy) return false;
	return true;
}

std::vector<int> edges;

int main(int argc, char* argv[]) {
	if (argc != 4) {
		std::cerr << "Must be run with arguments [input-file] [output-file] [contestant-output]\n";
		exit(0);
	}

	std::ifstream inp(argv[1]);
	std::ifstream out(argv[2]);
	std::ifstream con(argv[3]);

	int N = readInt(inp);
	int M = readInt(inp);

	for (int u, v, i = 1; i <= M; i++) {
		u = readInt(inp);
		v = readInt(inp);
		edges.push_back(u * 5001 + v);
	}

	int p = readInt(con);
	int q = readInt(con);
	if (N >= (p + 1) * 1ll* (q + 1)) wa();

	int pn = readInt(con);
	if (pn < 1 || pn > N) wa();
	std::vector<int> cnt(N + 1, 0), a(pn + 1);
	for (int i = 1; i <= pn; i++) {
		a[i] = readInt(con);
		if (1 > a[i] || a[i] > N) wa();
		cnt[a[i]]++;
	}
	for (int i = 1; i <= N; i++) if (cnt[i] > 1) wa();
	std::vector<int> deg(N + 1, 0);
	for (int i = 0; i < M; i++) {
		int u = edges[i] / 5001;
		int v = edges[i] % 5001;
		if (cnt[u] == 1 && cnt[v] == 1) {
			deg[u]++;
			deg[v]++;
		}
	}
	int testp = deg[a[1]];
	for (int i = 1; i <= pn; i++) {
		if (deg[a[i]] < testp) {
			testp = deg[a[i]];
		}
	}
	if (p > testp) wa();

	int qn = readInt(con);
	if (qn < 0 || qn > N) wa();
	cnt.assign(N + 1, 0);
	a.resize(qn + 1);
	for (int i = 1; i <= qn; i++) {
		a[i] = readInt(con);
		if (1 > a[i] || a[i] > N) wa();
		cnt[a[i]]++;
	}
	for (int i = 1; i <= N; i++) if (cnt[i] > 1) wa();
	for (int i = 0; i < M; i++) {
		int u = edges[i] / 5001;
		int v = edges[i] % 5001;
		if (cnt[u] == 1 && cnt[v] == 1) {
			wa();
		}
	}

	if (qn < q) wa();

	if (!eof(con)) wa();
	ac();
}