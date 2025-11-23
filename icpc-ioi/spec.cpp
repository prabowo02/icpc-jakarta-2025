#include <bits/stdc++.h>
#include <tcframe/spec.hpp>

using namespace std;
using namespace tcframe;

class ProblemSpec : public BaseProblemSpec {
protected:
    int N;
    vector<vector<char>> S;

    int ans;

    void InputFormat() {
        LINE(N);
        GRID(S) % SIZE(3, N);
    }

    void OutputFormat() {
        LINE(ans);
    }

    void GradingConfig() {
        TimeLimit(1);
        MemoryLimit(256);
    }

    void Constraints() {
        CONS(1 <= N && N <= 200000);
        CONS(eachElementOf(S).satisfies([](char c) { return c == '.' || c == '#'; } ));
    }

    void Subtask1() {
        Points(100);
    }
};

class TestSpec : public BaseTestSpec<ProblemSpec> {
private:
    vector<string> G;

protected:
    void SampleTestCase1() {
        Subtasks({1});
        Input({
            "7",
            ".......",
            ".......",
            "......."
        });
        Output({"14"});
    }

    void SampleTestCase2() {
        Subtasks({1});
        Input({
            "6",
            "......",
            "......",
            "......"
        });
        Output({"-1"});
    }

    void SampleTestCase3() {
        Subtasks({1});
        Input({
            "12",
            "...#....#...",
            "...#.##.#...",
            "...#....#..."
        });
        Output({"22"});
    }

    void SampleTestCase4() {
        Subtasks({1});
        Input({
            "20",
            "#...##..............",
            "#...##.##....#...#..",
            "#...##.............."
        });
        Output({"39"});
    }

    void AfterTestCase() {
        S.clear();
        for (const string& s : G) {
            S.emplace_back(s.begin(), s.end());
        }
    }

    void TestGroup1() {
        Subtasks({1});

        CASE(
            N = 1,
            G = {
                ".",
                ".",
                "."
            });

        CASE(
            N = 25,
            G = {                            // AC
                "#####..#########.....#...", // #####II#########OOOOO#III
                "#####..#########.###.#...", // #####II#########O###O#III
                "#####..#########.....#..."  // #####II#########OOOOO#III
            });
        
        CASE(
            N = 25,
            G = {                            // AC (-1)
                "####...#########.....#...",
                "####...#########.###.#...",
                "####...#########..#..#..."
            });

        CASE(
            N = 25,
            G = {                            // AC                         WA (-1)
                "#......#.......#.........", // #....II#.......#OOOOO.III
                ".#...............#.......", // .#...II.........O#..O.III
                "..........#..........#..."  // .....II...#.....OOOOO#III
            });
        
        CASE(
            N = 25,
            G = {                            // AC                         WA
                ".......#.................", // ..IIIII#OOOOOOOOOOOOOO.II  ..IIIII#OOOOOOOOO.IIII...
                "...............#......#..", // ..IIIII.O......#.....O#II  ..IIIII.O......#O.IIII#..
                ".#....................#.."  // .#IIIII.OOOOOOOOOOOOOO#II  .#IIIII.OOOOOOOOO.IIII#..
            });
        
        CASE(
            N = 25,
            G = {                            // AC                         WA
                ".......................#.", // IIIII.OOOOOOOOOOOOOO.II#.  II.OOOOOOOOOOOOOOOOO.II#.
                ".....#.....#.............", // IIIII#O....#.......O.II..  II.O.#.....#.......O.II..
                "....................#...."  // IIIII.OOOOOOOOOOOOOO#II..  II.OOOOOOOOOOOOOOOOO#II..
            });
        
        CASE(
            N = 25,
            G = {                            // AC                         WA
                "..#...............#..#...", // II#OOOOOOOO.IIIIII#..#...  II#OOOOOOOOOOOOOOO#I.#...
                ".........................", // II.O......O.IIIIII.......  II.O.............O.I.....
                "....................#..#."  // II.OOOOOOOO.IIIIII..#..#.  II.OOOOOOOOOOOOOOO.I#..#.
            });
        
        CASE(
            N = 25,
            G = {                            // AC                         WA
                "#..#.....#..##...........", // #..#III..#..##.....OOOO.I  #I.#OOO..#..##.......II..
                "..#.....##....#...#.#....", // ..#.III.##....#...#O#.O.I  .I#.O.O.##....#...#.#II..
                ".......##.#....###......."  // ....III##.#....###.OOOO.I  .I..OOO##.#....###...II..
            });
        
        CASE(
            N = 25,
            G = {                            // AC                         WA
                ".......................#.", // IIIIIIIII.OOOOOOOOOOO..#I  I.OOOOOOOOOO.IIIIIIII..#.
                "......................#..", // IIIIIIIII.O.........O.#.I  I.O........O.IIIIIIII.#..
                ".....................#..."  // IIIIIIIII.OOOOOOOOOOO#..I  I.OOOOOOOOOO.IIIIIIII#...
            });
        
        CASE(
            N = 25,
            G = {                            // AC                         WA
                ".##.#..........#.....#.#.", // .##.#.....IIII.#OOOOO#I#.  .##.#..I.OOO.I.#.....#.#.
                "...#..#.......#..#.......", // ...#..#...IIII#.O#..O.I..  ...#..#I.O.O.I#..#.......
                "#..#.#...............#..#"  // #..#.#....IIII..OOOOO#I.#  #..#.#.I.OOO.I.......#..#
            });
        
        CASE(
            N = 25,
            G = {                            // AC                         WA
                ".#.......................", // I#OOOOOOOOOOOOOOOOOOO.III  .#II.OOOOOOOOO.IIIIII....
                "......#.......#..........", // I.O...#.......#.....O.III  ..II.O#......O#IIIIII....
                ".....................#..."  // I.OOOOOOOOOOOOOOOOOOO#III  ..II.OOOOOOOOO.IIIIII#...
            });

        CASE(
            N = 50,
            G = {                                                      // AC                                                  WA
                "...............................................#..",  // III.OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO#II  III.OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO.III..#..
                ".......##..........#...........#..##.....#...#....",  // III.O..##..........#...........#..##.....#...#O.II  III.O..##..........#...........#..##....O#III#....
                "...#.............................................."   // III#OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO.II  III#OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO.III.....
            });
        
        CASE(
            N = 60,
            G = {                                                                // AC
                "......#...............................................#..#..",  // III...#OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO#II#..
                "......#...##...#.........................#....#.......#....#",  // III...#O..##...#.........................#....#......O#II..#
                "...#........................................................"   // III#...OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO.II...
            });
        
        CASE(
            N = 75,
            G = {                                                                               // AC
                "..........................................................#................",  // I.OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO#IIIIIIII........
                ".#.#.....#........................................#........................",  // I#O#.....#........................................#......O.IIIIIIII........
                "...................................................................#......."   // I.OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO.IIIIIIII#.......
            });
        
        CASE(
            N = 100,
            G = {                                                                                                        // AC
                ".............#.............#........................................................................",  // IIIIIIIIIIIII#.............#...............OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO.I
                "..................................##...........................................#.............#......",  // IIIIIIIIIIIII.....................##.......O...................................#.............#...O.I
                ".............................#............#.......................................................#."   // IIIIIIIIIIIII................#............#OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO#I
            });

        for (int i = 0; i < 5; i++) {
            CASE(randomGrid(100, 95));
        }
        for (int i = 0; i < 5; i++) {
            CASE(randomGrid(1000, 90));
        }
        for (int i = 0; i < 3; i++) {
            CASE(randomGrid(1000, 50));
        }

        CASE(randomGrid(200000, 95));
        CASE(randomGrid(200000, 90));
        CASE(randomGrid(200000, 80));

        CASE(randomGridOnlyMiddle(200000, 95));
        CASE(randomGridOnlyMiddle(200000, 90));
        CASE(randomGridOnlyMiddle(200000, 80));
    }

private:
    void randomGrid(int n, int p) {
        N = n;
        G.clear();
        for (int i = 0; i < 3; i++) {
            string s;
            s.reserve(n);
            for (int j = 0; j < n; j++) {
                s += (rnd.nextInt(100) < p ? '.' : '#');
            }
            G.push_back(s);
        }
    }

    void randomGridOnlyMiddle(int n, int p) {
        N = n;
        G.clear();
        for (int i = 0; i < 3; i++) {
            string s;
            s.reserve(n);
            for (int j = 0; j < n; j++) {
                if (i == 0 || i == 2) {
                    s += '.';
                    continue;
                }
                s += (rnd.nextInt(100) % 100 < p ? '.' : '#');
            }
            G.push_back(s);
        }
    }
};
