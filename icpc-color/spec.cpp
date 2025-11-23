#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

using ll = long long;
#define mp make_pair
#define fr first
#define sc second

const int MXN = 1000;
const int MXM = 1000;

class ProblemSpec : public BaseProblemSpec {
protected:
	int N, M;
	vector<int> A;

	vector<vector<char>> ANS;
	int impossible;

	void InputFormat() {
		LINE(N, M);
		LINE(A % SIZE(N));
	}

	void OutputFormat1() {
		GRID(ANS) % SIZE(N, M);
	}

	void OutputFormat2() {
		LINE(impossible);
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
		CONS(1 <= M && M <= MXM);
		CONS(eachElementOf(A).isBetween(0, M));
	}

	void Subtask1() {
		Points(100);
	}

private:
	
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
	void SampleTestCase1() {
		Subtasks({1});
		Input({
			"6 7",
			"4 3 2 2 3 4",
		});
		Output({
			"1010101",
			"0101010",
			"1010000",
			"0000101",
			"0101010",
			"1010101",
		});
	}

	void SampleTestCase2() {
		Subtasks({1});
		Input({
			"2 2",
			"2 2",
		});
		Output({
			"-1",
		});
	}

	void BeforeTestCase() {
		A.clear();
	}

	void TestGroup1() {
		Subtasks({1});

		// M Even
		CASE({
			N = MXN - 1; M = 2; A.assign(N, 1);
			for (int i = 0; i < 100; i++) A[rnd.nextInt(0, N - 1)] = 0;
		});
		CASE({N = MXN; M = 2; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, 1));});
		CASE({N = MXN - 1; M = MXM - 2; A.assign(N, M / 2);});
		CASE({
			N = MXN - 1; M = MXM; A.assign(N, M / 2);
			for (int i = 0; i < MXN / 10; i++) A[rnd.nextInt(0, N - 1)] = 0;
			for (int i = 0; i < MXN / 5; i++) A[rnd.nextInt(0, N - 1)] = rnd.nextInt(1, M / 2 - 1);
		});
		CASE({
			N = MXN - 4; M = MXM; A.assign(N, M / 2);
			for (int i = 0; i < MXN / 10; i++) A[rnd.nextInt(0, N - 1)] = 0;
			for (int i = 0; i < 2 * MXN / 5; i++) A[rnd.nextInt(0, N - 1)] = rnd.nextInt(1, M / 2 - 1);
		});
		CASE({N = MXN; M = MXM; A.assign(N, 0); A[rnd.nextInt(1, N - 1)] = M / 2 + 1;}); // -1
		CASE({N = MXN; M = 18; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, M / 2));});
		CASE({N = MXN; M = 780; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, M / 2));});
		
		// M Odd
		CASE({N = MXN; M = 1; for (int i = 0; i < N; i++) A.push_back(i % 2);});
		CASE({N = MXN; M = 1; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, 1));}); // likely -1
		CASE({N = MXN; M = 679; A.assign(N, M / 2); A[1] = (M + 1) / 2; A[679] = (M + 1) / 2;});
		CASE({N = MXN; M = 923; A.assign(N, M / 2); A[1] = (M + 1) / 2; A[960] = (M + 1) / 2;});
		CASE({N = MXN - 1; M = 679; A.assign(N, M / 2); A[1] = (M + 1) / 2; A[679] = (M + 1) / 2;});
		CASE({N = MXN - 1; M = 923; A.assign(N, M / 2); A[1] = (M + 1) / 2; A[960] = (M + 1) / 2;});
		CASE({
			N = MXN - 1; M = 727;
			for (int i = 0; i < N; i++) {
				if (i % 2 == 0) A.push_back((M + 1) / 2);
				else A.push_back(M / 2);
			}
		});
		CASE({N = MXN; M = 987; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, (M + 1) / 2));});
		CASE({N = MXN; M = 781; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, (M + 1) / 2));});
		CASE({N = MXN - 1; M = 987; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, (M + 1) / 2));});
		CASE({N = MXN - 3; M = 781; for (int i = 0; i < N; i++) A.push_back(rnd.nextInt(0, (M + 1) / 2));});
		CASE({
			N = 30; M = MXM - 1; A.assign(N, M / 2);
			A[0] = (M + 1) / 2; A[10] = (M + 1) / 2;
			A[11] = 369; A[12] = M / 2 - A[11]; A[13] = (M + 1) / 2;
			A[N - 1] = (M + 1) / 2;
		});
		CASE({
			N = MXN - 1; M = 867;
			for (int i = 0; i < N; i += 3) {
				A.push_back((M + 1) / 2);
				A.push_back(rnd.nextInt(1, M / 2 - 1));
				A.push_back(M / 2 - A.back());
			}
		});
		CASE({
			N = MXN; M = 101;
			A.assign(N, 0);
			for (int i = 0; i < N; i++) {
				int rd = rnd.nextInt(1, 15);
				if (rd == 15) A[i] = (M + 1) / 2;
				else if (rd >= 13) A[i] = M / 2 - rnd.nextInt(1, 17);
				else if (rd >= 12) A[i] = 0;
				else if (rd >= 10) A[i] = M / 2 - rnd.nextInt(18, 39);
				else A[i] = M / 2;
			}
		}); // -1
		CASE({
			N = MXN - 1; M = 101;
			A.assign(N, 0);
			int len = 0;
			for (int i = 0; i < N; i++) {
				int rd = rnd.nextInt(1, 15);
				if (rd == 15 && len % 2 == 1) {A[i] = (M + 1) / 2; len = 0;}
				else if (rd >= 13) {A[i] = M / 2 - rnd.nextInt(1, 17); len++;}
				else if (rd >= 12) {A[i] = 0; len++;}
				else if (rd >= 10) {A[i] = M / 2 - rnd.nextInt(18, 39); len++;}
				else {A[i] = M / 2; len++;}
			}
		});
		CASE({
			N = MXN; M = 251;
			A.assign(N, M / 2);
			A[0] = 0; A[1] = (M + 1) / 2;
			A[968] = (M + 1) / 2;
			for (int i = 969; i < N; i++) A[i] = 0;
		});
		CASE({
			N = MXN; M = MXM - 1; A.assign(N, 0); 
			A[727] = A[730] = (M + 1) / 2; 
			A[728] = (M + 1) / 4 - 1; A[729] = (M + 1) / 4 + 1;
		}); // -1
		CASE({
			N = MXN; M = MXM - 1; A.assign(N, 0); 
			A[N - 2] = A[N - 1] = (M + 1) / 2;
		});	// -1
	}

private:
};