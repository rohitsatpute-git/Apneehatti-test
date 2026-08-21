#define SKIP_MAIN
#include "getSubFolders.cpp"

#include <random>

namespace brute {

// Straightforward simulation used as the reference for randomized comparison.
vector<int> run(const vector<vector<string>>& edges, const vector<string>& queries) {
    map<string, vector<string>> children;
    map<string, string> parentOf;
    set<string> alive{"folder-1"};

    for (const auto& e : edges) {
        children[e[0]].push_back(e[1]);
        parentOf[e[1]] = e[0];
        alive.insert(e[0]);
        alive.insert(e[1]);
    }

    function<void(const string&, vector<string>&)> collect =
        [&](const string& u, vector<string>& out) {
            out.push_back(u);
            for (const string& v : children[u]) {
                collect(v, out);
            }
        };

    vector<int> answers;
    for (const string& query : queries) {
        stringstream ss(query);
        string op, a, b;
        ss >> op >> a >> b;

        if (op == "mkdir") {
            children[a].push_back(b);
            parentOf[b] = a;
            alive.insert(b);
        } else if (op == "rmdir") {
            if (!alive.count(a)) {
                continue;
            }
            vector<string> doomed;
            collect(a, doomed);
            if (parentOf.count(a)) {
                auto& siblings = children[parentOf[a]];
                siblings.erase(remove(siblings.begin(), siblings.end(), a), siblings.end());
                parentOf.erase(a);
            }
            for (const string& u : doomed) {
                children.erase(u);
                parentOf.erase(u);
                alive.erase(u);
            }
        } else if (op == "count_subdir") {
            if (!alive.count(a)) {
                answers.push_back(0);
                continue;
            }
            vector<string> sub;
            collect(a, sub);
            answers.push_back(static_cast<int>(sub.size()));
        }
    }
    return answers;
}

}  // namespace brute

static int failures = 0;

static void expectEq(const vector<int>& got, const vector<int>& want, const string& name) {
    if (got != want) {
        failures++;
        cerr << "FAIL " << name << "\n  got:  ";
        for (int x : got) cerr << x << ' ';
        cerr << "\n  want: ";
        for (int x : want) cerr << x << ' ';
        cerr << "\n";
        return;
    }
    cout << "PASS " << name << "\n";
}

static void fuzz() {
    mt19937 rng(12345);
    for (int iter = 0; iter < 5000; iter++) {
        // Ground-truth model kept in step with the queries as they are built,
        // so every generated query respects the stated guarantees.
        map<string, vector<string>> kids;
        set<string> live{"folder-1"};
        vector<string> everCreated{"folder-1"};
        vector<vector<string>> oriented;

        int treeSize = 1 + static_cast<int>(rng() % 12);
        for (int i = 0; i < treeSize; i++) {
            vector<string> liveList(live.begin(), live.end());
            string parent = liveList[rng() % liveList.size()];
            string child = "n" + to_string(i);
            oriented.push_back({parent, child});
            kids[parent].push_back(child);
            live.insert(child);
            everCreated.push_back(child);
        }

        auto subtreeOf = [&](const string& root) {
            vector<string> stack{root}, found;
            while (!stack.empty()) {
                string u = stack.back();
                stack.pop_back();
                found.push_back(u);
                for (const string& v : kids[u]) {
                    stack.push_back(v);
                }
            }
            return found;
        };

        vector<string> queries;
        int fresh = 0;
        int queryCount = 1 + static_cast<int>(rng() % 14);
        for (int i = 0; i < queryCount; i++) {
            vector<string> liveList(live.begin(), live.end());
            int kind = static_cast<int>(rng() % 3);

            if (kind == 0) {
                string parent = liveList[rng() % liveList.size()];
                string child = "m" + to_string(fresh++);
                queries.push_back("mkdir " + parent + " " + child);
                kids[parent].push_back(child);
                live.insert(child);
                everCreated.push_back(child);
            } else if (kind == 1) {
                vector<string> removable;
                for (const string& s : liveList) {
                    if (s != "folder-1") {
                        removable.push_back(s);
                    }
                }
                if (removable.empty()) {
                    continue;
                }
                string target = removable[rng() % removable.size()];
                queries.push_back("rmdir " + target);
                for (const string& u : subtreeOf(target)) {
                    live.erase(u);
                }
            } else {
                // Deliberately includes folders that were already deleted.
                queries.push_back("count_subdir " + everCreated[rng() % everCreated.size()]);
            }
        }

        // Feed the solution a shuffled edge list, sometimes with pairs written
        // child-then-parent, since the statement promises no particular order.
        vector<vector<string>> scrambled = oriented;
        shuffle(scrambled.begin(), scrambled.end(), rng);
        bool reversedSome = false;
        if (rng() % 4 == 0) {
            for (auto& e : scrambled) {
                if (rng() % 2) {
                    swap(e[0], e[1]);
                    reversedSome = true;
                }
            }
        }

        vector<int> want = brute::run(oriented, queries);
        vector<int> got = getSubFolders(scrambled, queries);
        if (got != want) {
            failures++;
            cerr << "FAIL fuzz iter " << iter << (reversedSome ? " (reversed edges)" : "") << "\n";
            for (const auto& e : scrambled) cerr << "  edge " << e[0] << " " << e[1] << "\n";
            for (const auto& qq : queries) cerr << "  query " << qq << "\n";
            cerr << "  got:  ";
            for (int x : got) cerr << x << ' ';
            cerr << "\n  want: ";
            for (int x : want) cerr << x << ' ';
            cerr << "\n";
            return;
        }
    }
    cout << "PASS fuzz (5000 random cases vs brute force)\n";
}

int main() {
    expectEq(
        getSubFolders(
            {{"folder-1", "folder-2"}, {"folder-2", "folder-3"}, {"folder-2", "folder-4"}},
            {"mkdir folder-1 folder-5", "count_subdir folder-2", "count_subdir folder-1"}),
        {3, 5},
        "sample-0");

    expectEq(
        getSubFolders(
            {{"folder-1", "a"},
             {"folder-1", "b"},
             {"folder-1", "c"},
             {"a", "d"},
             {"a", "e"},
             {"e", "f"},
             {"c", "g"}},
            {"mkdir d h", "rmdir e", "count_subdir a"}),
        {3},
        "sample-statement");

    expectEq(
        getSubFolders({{"folder-1", "a"}}, {"count_subdir a", "count_subdir folder-1"}),
        {1, 2},
        "leaf-and-root");

    expectEq(
        getSubFolders({{"folder-1", "a"}},
                      {"mkdir a b", "mkdir b c", "count_subdir a", "count_subdir b"}),
        {3, 2},
        "mkdir-under-new-folder");

    expectEq(
        getSubFolders({{"folder-1", "a"}, {"a", "e"}, {"e", "f"}},
                      {"rmdir e", "count_subdir e", "count_subdir f", "count_subdir a"}),
        {0, 0, 1},
        "count-inside-deleted-subtree");

    expectEq(
        getSubFolders({{"folder-1", "a"}, {"folder-1", "b"}, {"a", "c"}, {"b", "d"}},
                      {"rmdir a", "count_subdir folder-1", "count_subdir b"}),
        {3, 2},
        "rmdir-leaves-siblings-alone");

    expectEq(
        getSubFolders({{"folder-2", "folder-1"}, {"folder-3", "folder-2"}, {"folder-4", "folder-2"}},
                      {"count_subdir folder-2", "count_subdir folder-1"}),
        {3, 4},
        "child-then-parent-edges");

    expectEq(
        getSubFolders({{"folder-2", "folder-3"}, {"folder-1", "folder-2"}, {"folder-2", "folder-4"}},
                      {"count_subdir folder-1"}),
        {4},
        "edges-out-of-order");

    expectEq(
        getSubFolders(
            {{"folder-1", "folder-2"}, {"folder-2", "folder-3"}, {"folder-2", "folder-4"}},
            {"mkdir folder-1 folder-5\r", "count_subdir folder-2\r", "count_subdir folder-1\r"}),
        {3, 5},
        "carriage-returns");

    expectEq(getSubFolders({}, {"count_subdir folder-1", "mkdir folder-1 a", "count_subdir folder-1"}),
             {1, 2},
             "empty-initial-structure");

    expectEq(getSubFolders({{"folder-1", "a"}}, {"count_subdir zzz"}), {0}, "unknown-folder");

    {
        vector<vector<string>> chain;
        for (int i = 1; i < 5000; i++) {
            chain.push_back({"n" + to_string(i), "n" + to_string(i + 1)});
        }
        chain[0][0] = "folder-1";
        expectEq(getSubFolders(chain, {"count_subdir folder-1", "count_subdir n5000"}),
                 {5000, 1},
                 "deep-chain-no-recursion");
    }

    {
        // Stress: 200k folders and 200k queries must finish quickly.
        const int total = 200000;
        vector<vector<string>> edges;
        edges.reserve(total);
        for (int i = 1; i <= total; i++) {
            edges.push_back({i == 1 ? "folder-1" : "n" + to_string(i / 2), "n" + to_string(i)});
        }
        vector<string> queries;
        for (int i = 1; i <= total; i++) {
            queries.push_back("count_subdir n" + to_string(i % 1000 + 1));
        }
        auto started = chrono::steady_clock::now();
        vector<int> out = getSubFolders(edges, queries);
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(
                           chrono::steady_clock::now() - started)
                           .count();
        cout << "PASS stress 200k edges / 200k queries in " << elapsed << " ms"
             << " (first answer " << out.front() << ")\n";
        if (elapsed > 5000) {
            failures++;
            cerr << "FAIL stress too slow\n";
        }
    }

    fuzz();

    if (failures) {
        cerr << failures << " failure(s)\n";
        return 1;
    }
    cout << "All tests passed\n";
    return 0;
}
