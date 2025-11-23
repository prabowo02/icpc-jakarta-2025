#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

const int MAXN = 300000;
const int MAXM = 300000;
const int MAXK = 300000;
const int MAXQ = 300000;

class ProblemSpec : public BaseProblemSpec {
 protected:

  int N, M, K, Q;
  vector<int> U, V, W;
  vector<vector<int>> events;

  int event3count;
  vector<int> ans;

  void InputFormat() {
    LINE(N, M, K, Q);
    LINES(U, V, W) % SIZE(M);
    LINES(events) % SIZE(Q);
  }

  void BeforeOutputFormat() {
    event3count = countEvent3(events);
  }

  void OutputFormat() {
    LINES(ans) % SIZE(event3count);
  }

  void GradingConfig() {
    TimeLimit(1);
    MemoryLimit(512);
  }

  void Constraints() {
    CONS(valueOf(N).isBetween(2, MAXN));
    CONS(valueOf(M).isBetween(1, MAXM));
    CONS(valueOf(K).isBetween(1, MAXK));
    CONS(valueOf(Q).isBetween(1, MAXQ));

    CONS(validEdges(U, V, W));
    CONS(validEvents(events));
    CONS(countEvent3(events) >= 1);
    CONS(uniqueEdges(U, V, W, events));
  }

  void Subtask1() {
    Points(100);
  }

 private:
  int countEvent3(const vector<vector<int>> &events) {
    int event3count = 0;
    for (int i = 0; i < Q; ++i) {
      if (events[i][0] == 3) {
        ++event3count;
      }
    }
    return event3count;
  }

  bool validEdges(const vector<int> &U, const vector<int> &V, const vector<int> &W) {
    for (int i = 0; i < M; ++i) {
      if (!validEdge(U[i], V[i], W[i])) return false;
    }
    return true;
  }

  bool validEvents(const vector<vector<int>> &events) {
    for (const vector<int> &event : events) {
      if (event.size() == 0) return false;
      int t = event[0];
      if (t == 1) {
        if (event.size() != 4) return false;
        int u = event[1], v = event[2], w = event[3];
        if (!validEdge(u, v, w)) return false;
      } else if (t == 2) {
        if (event.size() != 4) return false;
        int u = event[1], v = event[2], w = event[3];
        if (!validEdge(u, v, w)) return false;
      } else if (t == 3) {
        if (event.size() != 2) return false;
        if (!valueOf(event[1]).isBetween(1, K)) return false;
      } else {
        return false;
      }
    }
    return true;
  }

  bool uniqueEdges(const vector<int> &U, const vector<int> &V, const vector<int> &W, const vector<vector<int>> &events) {
    set<tuple<int, int, int>> edges;
    for (int i = 0; i < M; ++i) {
      if (edges.count({U[i], V[i], W[i]})) return false;
      edges.emplace(U[i], V[i], W[i]);
    }

    for (const vector<int> &event : events) {
      if (event[0] == 1) {
        if (edges.count({event[1], event[2], event[3]})) return false;
        edges.emplace(event[1], event[2], event[3]);
      } else if (event[0] == 2) {
        if (edges.count({event[1], event[2], event[3]}) == 0) return false;
        edges.erase({event[1], event[2], event[3]});
      }
    }

    return true;
  }

  bool validEdge(int u, int v, int w) {
    if (!valueOf(u).isBetween(1, N)) return false;
    if (!valueOf(v).isBetween(1, N)) return false;
    if (!valueOf(w).isBetween(1, K)) return false;
    if (u == v) return false;
    return true;
  }
};


class TestSpec : public BaseTestSpec<ProblemSpec> {
protected:
  void SampleTestCase1() {
    Subtasks({1});
    Input({
      "6 4 2 5",
      "1 3 1",
      "3 6 2",
      "3 2 2",
      "3 5 2",
      "3 2",
      "3 1",
      "1 1 4 2",
      "2 3 6 2",
      "3 2",
    });
    Output({
      "1",
      "2",
      "5",
    });
  }

  void BeforeTestCase() {
    U.clear();
    V.clear();
    W.clear();
    events.clear();
  }

  void AfterTestCase() {
    // Renumber nodes, except 1 (the starting city)
    vector<int> nodes(N);
    iota(nodes.begin(), nodes.end(), 1);
    rnd.shuffle(nodes.begin() + 1, nodes.end());

    for (int i = 0; i < M; ++i) {
      U[i] = nodes[U[i]];
      V[i] = nodes[V[i]];
      ++W[i]; // convert to 1-base
    }
    for (int i = 0; i < Q; ++i) {
      if (events[i][0] == 1 || events[i][0] == 2) {
        events[i][1] = nodes[events[i][1]];
        events[i][2] = nodes[events[i][2]];
        ++events[i][3];
      } else {
        ++events[i][1];
      }
    }

    // No need to shuffle input edges too I think
  }

  void TestGroup1() {
    Subtasks({1});

    CASE(N = 2; M = 1; K = 1; Q = MAXQ; U = {0}; V = {1}; W = {0}; randomEventsFromGraph(Q));
    CASE(N = 2; M = 1; K = 1; Q = MAXQ; U = {1}; V = {0}; W = {0}; randomEventsFromGraph(Q));
    CASE(N = 2; M = MAXK / 8; K = MAXK; Q = MAXQ; randomGraph(N, M, K); randomEventsFromGraph(Q));

    CASE(N = MAXN; K = cbrt(N); Q = MAXQ;
      pathGraph(N, K); type3EventsOnly(Q); expandStationDomain(MAXK)); // last answer in O(N^{2/3})
    CASE(N = MAXN; K = cbrt(N) / 2; Q = MAXQ;
      pathGraph(N, K); randomEventsFromGraph(Q); expandStationDomain(MAXK)); // expected is ..., maybe O(N^{1/2}) (?)

    CASE(N = MAXN; K = pow(N, 2.0/3); Q = MAXQ;
      starGraph(N, K); type3EventsOnly(Q); expandStationDomain(MAXK)); // ans reach MAXN after O(N^{2/3} log(N)) (?)
    CASE(N = MAXN; K = pow(N, 2.0/3) / 2; Q = MAXQ;
      starGraph(N, K); randomEventsFromGraph(Q); expandStationDomain(MAXK)); // probably won't reach MAXN but last answer is near MAXN

    CASE(N = MAXN / 2; K = cbrt(N); Q = MAXQ;
      pathPowerGraph(N, 2, K); type3EventsOnly(Q); expandStationDomain(MAXK)); // last ans in O(N^{2/3}) with higher constant
    CASE(N = MAXN / 2; K = cbrt(N) / 2; Q = MAXQ;
      pathPowerGraph(N, 2, K); randomEventsFromGraph(Q); expandStationDomain(MAXK)); // last ans in O(N^{1/2})

    CASE(N = MAXN / 3; K = cbrt(N); Q = MAXQ;
      pathPowerGraph(N, 3, K); type3EventsOnly(Q); expandStationDomain(MAXK));  // last ans in O(N^{2/3}) with higher constant
    CASE(N = MAXN / 3; K = cbrt(N) / 2; Q = MAXQ;
      pathPowerGraph(N, 3, K); randomEventsFromGraph(Q); expandStationDomain(MAXK));  // last ans in O(N^{1/2})

    CASE(N = MAXN; K = cbrt(N); Q = MAXQ;
      caterpillarGraph(N, K); type3EventsOnly(Q); expandStationDomain(MAXK)); // last answer in O(N^{2/3})
    CASE(N = MAXN; K = cbrt(N) / 2; Q = MAXQ;
      caterpillarGraph(N, K); randomEventsFromGraph(Q); expandStationDomain(MAXK)); // last answer in O(N^{1/2}) (?)

    CASE(N = (int) sqrt(N) * (int) sqrt(N) + 1; K = sqrt(N); Q = MAXQ;
      clawGraph(sqrt(N), sqrt(N), K); type3EventsOnly(Q); expandStationDomain(MAXK)); // last ans is O(N)
    CASE(N = (int) sqrt(N) * (int) sqrt(N) + 1; K = sqrt(N) / 2; Q = MAXQ;
      clawGraph(sqrt(N), sqrt(N), K); randomEventsFromGraph(Q); expandStationDomain(MAXK)); // last ans is idk

    CASE(N = pow(MAXM, 2.0/3); M = MAXM; K = cbrt(N); Q = MAXQ;
      randomGraph(N, M, K); type3EventsOnly(Q); expandStationDomain(MAXK)); // ans reach N very quickly
    CASE(N = pow(MAXM, 2.0/3); M = MAXM; K = cbrt(N); Q = MAXQ;
      randomGraph(N, M, K); randomEventsFromGraph(Q); expandStationDomain(MAXK));

    CASE(N = MAXN; M = MAXM; K = MAXK; Q = MAXQ;
      randomGraph(N, M, K); type3EventsOnly(Q); expandStationDomain(MAXK)); // last ans is in O(1)
    CASE(N = MAXN; M = MAXM; K = MAXK; Q = MAXQ;
      randomGraph(N, M, K); randomEventsFromGraph(Q); expandStationDomain(MAXK));

    CASE(N = 30; M = MAXM; K = MAXK; Q = MAXQ;
      randomGraph(N, M, K); type3EventsOnly(Q); expandStationDomain(MAXK));
    CASE(N = 30; M = MAXM; K = MAXK; Q = MAXQ;
      randomGraph(N, M, K); randomEventsFromGraph(Q); expandStationDomain(MAXK));

  }

  void type3EventsOnly(int q) {
    for (int i = 0; i < q; ++i) {
      events.push_back({3, rnd.nextInt(K)});
    }
  }

  void randomEventsFromGraph(int q) {
    vector<bool> activeEdges(M, true);
    for (int i = 0; i < q; ++i) {
      if (rnd.nextInt(2)) {
        int j = rnd.nextInt(M);
        if (activeEdges[j]) {
          events.push_back({2, U[j], V[j], W[j]});
        } else {
          events.push_back({1, U[j], V[j], W[j]});
        }
        activeEdges[j] = !activeEdges[j];
      } else {
        events.push_back({3, rnd.nextInt(K)});
      }
    }
  }

  void expandStationDomain(int newK) {
    vector<int> newStations(newK);
    iota(newStations.begin(), newStations.end(), 0);
    rnd.shuffle(newStations.begin(), newStations.end());

    for (int i = 0; i < M; ++i) {
      W[i] = newStations[W[i]];
    }
    for (int i = 0; i < Q; ++i) {
      if (events[i][0] == 1 || events[i][0] == 2) {
        events[i][3] = newStations[events[i][3]];
      } else {
        events[i][1] = newStations[events[i][1]];
      }
    }

    K = newK;
  }

  void pathGraph(int n, int k) {
    M = n - 1;
    for (int i = 1; i < n; ++i) {
      U.push_back(i - 1);
      V.push_back(i);
      W.push_back(rnd.nextInt(k));
    }
  }

  void starGraph(int n, int k) {
    M = n - 1;
    for (int i = 1; i < n; ++i) {
      U.push_back(0);
      V.push_back(i);
      W.push_back(rnd.nextInt(k));
    }
  }

  void caterpillarGraph(int n, int k) {
    M = n - 1;
    for (int i = 1; i < n/2; ++i) {
      U.push_back(i - 1);
      V.push_back(i);
      W.push_back(rnd.nextInt(k));
    }

    for (int i = n/2; i < n; ++i) {
      U.push_back(rnd.nextInt(n / 2));
      V.push_back(i);
      W.push_back(rnd.nextInt(k));
    }
  }

  // (pathGraph)^e, i.e. e=1 is just a path graph
  void pathPowerGraph(int n, int e, int k) {
    M = 0;
    for (int i = 1; i < n; ++i) {
      for (int j = max(0, i - e); j < i; ++j) {
        ++M;
        U.push_back(j);
        V.push_back(i);
        W.push_back(rnd.nextInt(k));
      }
    }
  }

  void clawGraph(int length, int finger, int k) {
    M = 0;
    int n = 0;
    for (int i = 0; i < length; ++i) {
      for (int j = 0; j < finger; ++j) {
        V.push_back(i * finger + j + 1);
        U.push_back(i == 0 ? 0 : V.back() - finger);
        W.push_back(rnd.nextInt(k));
        ++M;
      }
    }
  }

  void randomGraph(int n, int m, int k) {
    set<tuple<int, int, int>> edges;

    for (int i = 0; i < m; ++i) {
      while (true) {
        int u = rnd.nextInt(n);
        int v = rnd.nextInt(n);
        while (u == v) v = rnd.nextInt(n);
        int w = rnd.nextInt(k);

        if (edges.count({u, v, w})) continue;
        edges.insert({u, v, w});
        U.push_back(u);
        V.push_back(v);
        W.push_back(w);
        break;
      }
    }
  }
};
