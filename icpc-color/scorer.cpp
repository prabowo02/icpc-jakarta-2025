#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <vector>
#include <set>
#include <iomanip>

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

std::string readString(std::ifstream &ifs) {
	std::string ret;
	if (!(ifs >> std::setw(5005) >> ret)) wa();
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
	std::vector<int> A(N);
	for (int i = 0; i < N; i++)
		A[i] = readInt(inp);

	std::vector<std::string> grid(N);
	for (int i = 0; i < N; i++) {
		grid[i] = readString(con);
		
		if (i == 0 && grid[i][0] == '-') {
			if (grid[i].size() == 2 && grid[i][1] == '1') {
				std::string judge = readString(out);
				if (judge.size() != 2 || judge[0] != '-') wa();
				if (!eof(con)) wa();
				ac();
			} else {
				wa();
			}
		}

		if (grid[i].size() != M) wa();
		for (int j = 0; j < M; j++)
			if (grid[i][j] != '0' && grid[i][j] != '1') wa();
	}

	for (int i = 0; i < N; i++) for (int j = 1; j < M; j++)
		if (grid[i][j - 1] == '1' && grid[i][j] == '1')
			wa();
	for (int i = 1; i < N; i++) for (int j = 0; j < M; j++)
		if (grid[i - 1][j] == '1' && grid[i][j] == '1')
			wa();
	for (int i = 0; i < N; i++) {
		int cnt = 0;
		for (int j = 0; j < M; j++)
			if (grid[i][j] == '1') cnt++;
		if (cnt != A[i]) wa();
	}

	if (!eof(con)) wa();
	ac();
}