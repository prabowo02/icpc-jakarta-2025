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
	if (!(ifs >> std::setw(10) >> ret)) wa();
	return ret;
}

bool eof(std::ifstream &ifs) {
	std::string dummy;
	if (ifs >> dummy) return false;
	return true;
}

std::string upper(std::string s) {
	for (int i = 0; i < s.size(); i++) {
		if ('a' <= s[i] && s[i] <= 'z') {
			s[i] = s[i] - 'a' + 'A';
		}
	}
	return s;
}

int main(int argc, char* argv[]) {
	if (argc != 4) {
		std::cerr << "Must be run with arguments [input-file] [output-file] [contestant-output]\n";
		exit(0);
	}

	std::ifstream inp(argv[1]);
	std::ifstream out(argv[2]);
	std::ifstream con(argv[3]);

	std::string expected = upper(readString(out));
	std::string received = upper(readString(con));

	if (received != "YES" && received != "NO") wa();
	if (expected != received) wa();

	if (!eof(con)) wa();
	ac();
}