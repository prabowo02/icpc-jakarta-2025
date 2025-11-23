#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

using ll = long long;
#define mp make_pair
#define fr first
#define sc second

const ll MX = 1000000000000000000ll;

class ProblemSpec : public BaseProblemSpec {
protected:
	ll n, a, b;
	string ans;

	void InputFormat() {
		LINE(n, a, b);
	}

	void OutputFormat() {
		LINE(ans);
	}

	void GradingConfig() {
		TimeLimit(1);
		MemoryLimit(256);
	}

	void StyleConfig() {
		CustomScorer();
	}

	void Constraints() {
		CONS(1 <= n && n <= MX);
		CONS(0 <= a && a <= MX);
		CONS(0 <= b && b <= MX);
		CONS(a + b >= 1);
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
			"14 2 2"
		});
		Output({
			"YES"
		});
	}

	void SampleTestCase2() {
		Subtasks({1});
		Input({
			"1 0 9"
		});
		Output({
			"NO"
		});
	}

	void TestGroup1() {
		Subtasks({1});

		// 1 NO
		CASE(n = 1, a = 1, b = 0);
		CASE(n = 2, a = 0, b = 1);
		CASE(n = 2, a = 2, b = 2);
		// 11 YES
		CASE(n = 3, a = 1, b = 1);
		CASE(n = 3, a = MX, b = MX);
		CASE(n = 6, a = MX / 2, b = MX / 2);
		CASE(n = 12, a = MX / 4, b = MX / 4);
		// 11011 NO
		CASE(n = 27, a = 420691273420691273, b = 420691273420691273);
		CASE(n = 54, a = 998244353998244353, b = 998244353998244353);
		CASE(n = 108, a = 111222333444555666, b = 111222333444555666);
		// 111100001111110011 YES
		CASE(n = 246771, a = MX - 2, b = MX - 2);
		CASE(n = 246771 * 2, a = MX - 3, b = MX - 3);
		CASE(n = 246771 * 4, a = MX - 4, b = MX - 5); // a != b, NO
		// 110011110000111100100111111000011 NO
		CASE(n = 6947753923, a = MX - 2, b = MX - 2);
		CASE(n = 6947753923 * 2, a = MX - 3, b = MX - 3);
		// 1100110011001100110011001100110011001100110011001100110011 YES		
		CASE(n = 230584300921369395, a = MX, b = MX);
		CASE(n = 230584300921369395 * 2, a = MX - 1, b = MX - 1);
		// 1111111111111111111111111111111111111111111111111111111111 YES
		CASE(n = 288230376151711743, a = 32345249529845294, b = 32345249529845294);
		CASE(n = 288230376151711743 * 2, a = 4582948591938418, b = 4582948591938418);
		CASE(n = 288230376151711743 * 2, a = 4582948591938418, b = 4582938591938418); // a != b, NO
		// 111111111111111111111111111111111111111111111111111111111 NO
		CASE(n = 144115188075855871, a = 1, b = 1);
		// 110000000000000000000000000000000000000000000000000011 YES
		CASE(n = 13510798882111491, a = 248928493894819834, b = 248928493894819834);
		CASE(n = 13510798882111491 * 16, a = 248928493894819834, b = 248928493864819834); // a != b, NO
		CASE(n = 13510798882111491 * 4, a = 248928493894819834, b = 248928493894819834);
		// 1100000000000000000000000000000000000000000000000000011 NO
		CASE(n = 27021597764222979, a = 1, b = 1);
		// 10101010101010101010101010101010101010101010101010101010101 NO
		CASE(n = 384307168202282325, a = 1, b = 1);
	}

private:
};