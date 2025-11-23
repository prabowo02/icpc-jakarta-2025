#include <bits/stdc++.h>
#include <tcframe/spec.hpp>
#include <tcrand/graph.hpp>

using namespace std;
using namespace tcframe;
using namespace tcrand;

#define mp make_pair
#define fr first
#define sc second

const int MXLEN = 2e5, MXA = 26;

class ProblemSpec : public BaseProblemSpec
{
	protected:
		string S, T, ans;

		void InputFormat()
		{
			LINE(S);
			LINE(T);
		}
		void OutputFormat()
		{
			LINE(ans);
		}
		void GradingConfig()
		{
			TimeLimit(1);
			MemoryLimit(512);
		}
		void Constraints()
		{
			CONS(S.length() <= MXLEN);
			CONS(T.length() <= MXLEN);
			CONS(eachCharBetween(S, 'a', 'z'));
			CONS(eachCharBetween(T, 'a', 'z'));
		}
		void StyleConfig()
		{
			CustomScorer();
		}
		void Subtask1()
		{
			Points(100);
		}

	private:
		bool eachCharBetween(string &curS, char lo, char hi)
		{
			for(int i = 0; i < curS.length(); i++)
			{
				if(!(lo <= curS[i] && curS[i] <= hi))
				{
					return false;
				}
			}
			return true;
		}
};

class TestSpec : public BaseTestSpec<ProblemSpec>
{
	protected:
		void SampleTestCase1()
		{
			Subtasks({1});
			Input
			({
				"sarana",
				"olahraga",
			});
			Output
			({
				"saga",
			});
		}
		void SampleTestCase2()
		{
			Subtasks({1});
			Input
			({
				"berhiber",
				"wortelhijau",
			});
			Output
			({
				"berhijau",
			});
		}
		void SampleTestCase3()
		{
			Subtasks({1});
			Input
			({
				"icpc",
				"icpc",
			});
			Output
			({
				"icpc",
			});
		}
		void SampleTestCase4()
		{
			Subtasks({1});
			Input
			({
				"icpc",
				"jakarta",
			});
			Output
			({
				"-1",
			});
		}
		
		vector<char> letters;
		void BeforeTestCase()
		{
			letters.clear();
			for(int i = 0; i < MXA; i++)
			{
				letters.push_back((char)('a' + i));
			}
		}
		void TestGroup1()
		{
			Subtasks({1});
			
			// Case (1-4) small strings
			CASE(S = "p", T = "p");
			CASE(S = "j", T = "k");
			CASE(S = "gg", T = "gg");
			CASE(S = "za", T = "za");
			
			// Case (5-7) rnd
			CASE(S = rndString(rnd.nextInt(1, MXLEN)), T = rndString(rnd.nextInt(1, MXLEN)));
			CASE(S = rndString(MXLEN), T = rndString(MXLEN));
			CASE(letters = {'a', 'z'}, S = rndString(MXLEN), T = rndString(MXLEN));
			
			// Case (8-15) ans length is long
			CASE(longAnsStrings(MXLEN, sqrt(MXLEN)), shufLetters());
			CASE(longAnsStrings(MXLEN, MXLEN / 10), shufLetters());
			CASE(longAnsStrings(MXLEN, MXLEN / 2), shufLetters());
			CASE(longAnsStrings(MXLEN, MXLEN), shufLetters());
			CASE(longAnsStrings(MXLEN, MXLEN, 1), shufLetters());
			CASE(longAnsStrings(MXLEN, MXLEN, 4), shufLetters());
			CASE(longAnsStrings(MXLEN, MXLEN * 3 / 2, 1), shufLetters());
			CASE(longAnsStrings(MXLEN, MXLEN * 2 - sqrt(MXLEN), 1), shufLetters());
			
			// Case (16-17) abbreviation for each letter is ordered from left to right
			CASE(nonNestingStrings(MXLEN), shufLetters());
			CASE(nonNestingStrings(MXLEN, 1), shufLetters());
			
			// Case (18-25) many abbreviations are almost the shortest
			CASE(manyAlmostShortestStrings(MXLEN, sqrt(MXLEN)), shufLetters());
			CASE(manyAlmostShortestStrings(MXLEN, MXLEN / 10), shufLetters());
			CASE(manyAlmostShortestStrings(MXLEN, MXLEN / 2), shufLetters());
			CASE(manyAlmostShortestStrings(MXLEN, MXLEN), shufLetters());
			CASE(manyAlmostShortestStrings(MXLEN, MXLEN, 0, -1), shufLetters());
			CASE(manyAlmostShortestStrings(MXLEN, MXLEN, 0, 1), shufLetters());
			CASE(manyAlmostShortestStrings(MXLEN, MXLEN * 3 / 2, 1), shufLetters());
			CASE(manyAlmostShortestStrings(MXLEN, MXLEN * 2 - sqrt(MXLEN), 1), shufLetters());
			
			// Case (26) S and T have disjoint letters
			CASE(disjointStrings(MXLEN), shufLetters());
			
			// Case (27) S = T
			CASE(S = rndString(MXLEN), T = S);
			
			// Case (28-31) same letters
			CASE(S = sameLetterString(MXLEN, 'z'), T = sameLetterString(MXLEN, 'z'));
			CASE(S = sameLetterString(MXLEN, 'n'), T = sameLetterString(MXLEN, 'm'));
			CASE(S = "a", T = sameLetterString(MXLEN, 'a'));
			CASE(S = sameLetterString(MXLEN, 'y'), T = "y");
			
			// Case (32) alternating strings
			CASE(S = alternatingString(MXLEN, 'c', 'h'), T = alternatingString(MXLEN, 'c', 'h'));
			
			// Case (33) periodic strings
			CASE(S = periodicString(MXLEN), T = periodicString(MXLEN));
			
			// Case (34) zaaa...aaaz azzz...zzza
			CASE(S = sameLetterStringExceptEnds(MXLEN, 'a', 'z'), T = sameLetterStringExceptEnds(MXLEN, 'z', 'a'));
			
			// Case (35) each letter is in segments in order (each string is sorted)
			CASE(S = sortedString(MXLEN), T = sortedString(MXLEN));
			
			// Case (36) each letter is alone in order surrounded by y and z
			CASE(firstKLetters(MXA - 2), S = aloneSortedLetterString(MXLEN, 'y'), T = aloneSortedLetterString(MXLEN, 'z'));
			
			// Case (37) each letter is alone in order surrounded by wxwx... and yzyz...
			CASE(firstKLetters(MXA - 4), S = aloneSortedLetterStringWithAlternating(MXLEN, 'w', 'x'), T = aloneSortedLetterStringWithAlternating(MXLEN, 'y', 'z'));
			
			// Case (38) longest possible answer
			CASE(longestAnsStrings(MXLEN), shufLetters());
		}

	private:
		vector<int> rndArray(int sz, int lo, int hi)
		{
			vector<int> ret;
			for(int i = 0; i < sz; i++)
			{
				ret.push_back(rnd.nextInt(lo, hi));
			}
			return ret;
		}
		vector<int> nonDecreasingArray(int sz, int lo, int hi)
		{
			vector<int> ret = rndArray(sz, lo, hi);
			sort(ret.begin(), ret.end());
			return ret;
		}
		vector<int> increasingArray(int sz, int lo, int hi)
		{
			vector<int> ret = nonDecreasingArray(sz, lo, hi - (sz - 1));
			for(int i = 0; i < sz; i++)
			{
				ret[i] += i;
			}
			return ret;
		}
		
		string rndString(int len)
		{
			string ret = "";
			for(int i = 0; i < len; i++)
			{
				int p = rnd.nextInt(0, letters.size() - 1);
				ret += letters[p];
			}
			return ret;
		}
		string sameLetterString(int len, char ch)
		{
			string ret = "";
			for(int i = 0; i < len; i++)
			{
				ret += ch;
			}
			return ret;
		}
		string alternatingString(int len, char ch, char ch2)
		{
			string ret = "";
			for(int i = 0; i < len; i++)
			{
				if(i % 2 == 0)
				{
					ret += ch;
				}
				else
				{
					ret += ch2;
				}
			}
			return ret;
		}
		string periodicString(int len)
		{
			string ret = "";
			for(int i = 0; i < len; i++)
			{
				ret += letters[rnd.nextInt(0, letters.size() - 1)];
			}
			return ret;
		}
		string sameLetterStringExceptEnds(int len, char ch, char ch2)
		{
			string ret = sameLetterString(len, ch);
			ret[0] = ch2;
			ret[len - 1] = ch2;
			return ret;
		}
		string sortedString(int len)
		{
			string ret = rndString(len);
			sort(ret.begin(), ret.end());
			return ret;
		}
		string aloneSortedLetterString(int len, char ch)
		{
			string ret = sameLetterString(len, ch);
			vector<int> pos = increasingArray(letters.size(), 1, len - 2);
			for(int i = 0; i < letters.size(); i++)
			{
				ret[pos[i]] = letters[i];
			}
			return ret;
		}
		string aloneSortedLetterStringWithAlternating(int len, char ch, char ch2)
		{
			string ret = alternatingString(len, ch, ch2);
			vector<int> pos = increasingArray(letters.size(), 1, len - 2);
			for(int i = 0; i < letters.size(); i++)
			{
				ret[pos[i]] = letters[i];
			}
			return ret;
		}
		
		string genSmartString(int len, vector<pair<int, char>> pos, vector<char> curLetters)
		{
			string ret;
			ret += (char)('a' + rnd.nextInt(0, MXA - 1));
			
			int last = 1;
			for(int i = 0; i < pos.size(); i++)
			{
				int p = pos[i].fr;
				char ch = pos[i].sc;
				
				for(int j = last + 1; j < p; j++)
				{
					ret += curLetters[rnd.nextInt(0, curLetters.size() - 1)];
				}
				ret += ch;
				last = p;
				curLetters.push_back(ch);
			}
			for(int i = last + 1; i <= len; i++)
			{
				ret += curLetters[rnd.nextInt(0, curLetters.size() - 1)];
			}
			
			return ret;
		}
		
		void longAnsStrings(int len, int ansLen, int singles = 0)
		{
			vector<pair<int, char>> pos[2];
			map<int, bool> vis[2];
			
			if(singles == 0)
			{
				int p = rnd.nextInt(ansLen - 2, len);
				pos[0].push_back({2, letters[0]});
				pos[1].push_back({p, letters[0]});
				vis[0][2] = true;
				vis[1][p] = true;
				
				p = rnd.nextInt(ansLen - 2, len);
				pos[0].push_back({p, letters[1]});
				pos[1].push_back({2, letters[1]});
				vis[0][p] = true;
				vis[1][2] = true;
			}
			
			for(int i = max(singles * 2, 2); i < letters.size(); i++)
			{
				int p, p2;
				while(true)
				{
					p = rnd.nextInt(2, len);
					p2 = rnd.nextInt(2, len);
					if(p + p2 >= ansLen && !vis[0][p] && !vis[1][p2])
					{
						break;
					}
				}
				
				pos[0].push_back({p, letters[i]});
				pos[1].push_back({p2, letters[i]});
				vis[0][p] = true;
				vis[1][p2] = true;
			}
			
			for(int ii = 0; ii < 2; ii++)
			{
				sort(pos[ii].begin(), pos[ii].end());
			}
			
			vector<char> curLetters;
			for(int i = 0; i < singles; i++)
			{
				curLetters.push_back(letters[i]);
			}
			S = genSmartString(len, pos[0], curLetters);
			
			curLetters.clear();
			for(int i = singles; i < singles * 2; i++)
			{
				curLetters.push_back(letters[i]);
			}
			T = genSmartString(len, pos[1], curLetters);
			reverse(T.begin(), T.end());
		}
		
		void nonNestingStrings(int len, int singles = 0)
		{
			vector<pair<int, char>> pos[2];
			for(int ii = 0; ii < 2; ii++)
			{
				vector<int> vals = increasingArray(letters.size() - singles * 2, 2, len);
				if(singles == 0)
				{
					vals[0] = 2;
				}
				
				for(int i = 0; i < vals.size(); i++)
				{
					pos[ii].push_back({vals[i], 0});
				}
			}
			
			for(int i = 0; i < pos[0].size(); i++)
			{
				pos[0][i].sc = letters[singles * 2 + i];
			}
			for(int i = 0; i < pos[1].size(); i++)
			{
				pos[1][i].sc = letters[letters.size() - 1 - i];
			}
			
			vector<char> curLetters;
			for(int i = 0; i < singles; i++)
			{
				curLetters.push_back(letters[i]);
			}
			S = genSmartString(len, pos[0], curLetters);
			
			curLetters.clear();
			for(int i = singles; i < singles * 2; i++)
			{
				curLetters.push_back(letters[i]);
			}
			T = genSmartString(len, pos[1], curLetters);
			reverse(T.begin(), T.end());
		}
		
		void manyAlmostShortestStrings(int len, int ansLen, int singles = 0, int ansPosType = 0)
		{
			vector<pair<int, char>> pos[2];
			map<int, bool> vis[2];
			
			if(singles == 0)
			{
				int p = ansLen + 1 - 2;
				p -= ansPosType == -1;
				pos[0].push_back({2, letters[0]});
				pos[1].push_back({p, letters[0]});
				vis[0][2] = true;
				vis[1][p] = true;
				
				p = ansLen + 1 - 2;
				p -= ansPosType == 1;
				pos[0].push_back({p, letters[1]});
				pos[1].push_back({2, letters[1]});
				vis[0][p] = true;
				vis[1][2] = true;
			}
			
			for(int i = max(singles * 2, 2); i < letters.size(); i++)
			{
				int p, p2;
				while(true)
				{
					p = rnd.nextInt(2, len);
					p2 = ansLen + 1 - p;
					p2 -= ansPosType == 0 && i == letters.size() - 1;
					if(2 <= p2 && p2 <= len && !vis[0][p] && !vis[1][p2])
					{
						break;
					}
				}
				
				pos[0].push_back({p, letters[i]});
				pos[1].push_back({p2, letters[i]});
				vis[0][p] = true;
				vis[1][p2] = true;
			}
			
			for(int ii = 0; ii < 2; ii++)
			{
				sort(pos[ii].begin(), pos[ii].end());
			}
			
			vector<char> curLetters;
			for(int i = 0; i < singles; i++)
			{
				curLetters.push_back(letters[i]);
			}
			S = genSmartString(len, pos[0], curLetters);
			
			curLetters.clear();
			for(int i = singles; i < singles * 2; i++)
			{
				curLetters.push_back(letters[i]);
			}
			T = genSmartString(len, pos[1], curLetters);
			reverse(T.begin(), T.end());
		}
		
		void disjointStrings(int len)
		{
			letters.clear();
			for(int i = 0; i < MXA / 2; i++)
			{
				letters.push_back((char)('a' + i));
			}
			S = rndString(len);
			S[0] = (char)('a' + rnd.nextInt(MXA / 2, MXA - 1));
			
			letters.clear();
			for(int i = MXA / 2; i < MXA; i++)
			{
				letters.push_back((char)('a' + i));
			}
			T = rndString(len);
			T[len - 1] = (char)('a' + rnd.nextInt(0, MXA / 2 - 1));
		}
		
		void longestAnsStrings(int len)
		{
			letters.clear();
			for(int i = 0; i < MXA / 2; i++)
			{
				letters.push_back((char)('a' + i));
			}
			S = rndString(len);
			S[0] = (char)('a' + rnd.nextInt(MXA / 2, MXA - 2));
			S[len - 1] = (char)('a' + MXA - 1);
			
			letters.clear();
			for(int i = MXA / 2; i < MXA - 1; i++)
			{
				letters.push_back((char)('a' + i));
			}
			T = rndString(len);
			T[0] = (char)('a' + MXA - 1);
			T[len - 1] = (char)('a' + rnd.nextInt(0, MXA / 2 - 1));
		}
		
		void shufLetters()
		{
			int perm[MXA + 69];
			for(int i = 0; i < MXA; i++)
			{
				perm[i] = i;
			}
			rnd.shuffle(perm, perm + MXA);
			
			for(int i = 0; i < S.length(); i++)
			{
				S[i] = (char)('a' + perm[S[i] - 'a']);
			}
			for(int i = 0; i < T.length(); i++)
			{
				T[i] = (char)('a' + perm[T[i] - 'a']);
			}
		}
		
		void firstKLetters(int k)
		{
			letters.clear();
			for(int i = 0; i < k; i++)
			{
				letters.push_back((char)('a' + i));
			}
		}
};

