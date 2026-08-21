#include <bits/stdc++.h>
using namespace std;

/*
 * File Structure
 *
 * mkdir <parent> <child>  - create <child> under <parent>
 * rmdir <folder>          - delete <folder> and its entire subtree
 * count_subdir <folder>   - subtree size, including <folder> itself
 *
 * All folder names that ever exist are known up front (the initial edges plus
 * every mkdir), and a name is never reused, so the union of them forms one
 * fixed tree. Flattening that tree with an Euler tour turns "subtree" into a
 * contiguous range, which makes every query a Fenwick range sum: a folder
 * contributes 1 while it exists and 0 once it is deleted.
 *
 * mkdir is one point update, count_subdir is one range sum, and rmdir clears
 * the live positions inside a range. A folder is cleared at most once overall,
 * so the whole run is O((n + q) log n) instead of a DFS per query.
 */

// Paste this function into the editor.
vector<int> getSubFolders(vector<vector<string>> existingStructureEdges,
                          vector<string> queries) {
    unordered_map<string, int> id;
    vector<string> names;

    auto intern = [&](const string& folder) {
        auto it = id.find(folder);
        if (it != id.end()) {
            return it->second;
        }
        int v = static_cast<int>(names.size());
        id.emplace(folder, v);
        names.push_back(folder);
        return v;
    };
    auto lookup = [&](const string& folder) {
        auto it = id.find(folder);
        return it == id.end() ? -1 : it->second;
    };
    auto tokenize = [](const string& line) {
        vector<string> out;
        string cur;
        for (char ch : line) {
            if (isspace(static_cast<unsigned char>(ch))) {
                if (!cur.empty()) {
                    out.push_back(cur);
                    cur.clear();
                }
            } else {
                cur.push_back(ch);
            }
        }
        if (!cur.empty()) {
            out.push_back(cur);
        }
        return out;
    };

    const int ROOT = intern("folder-1");

    vector<pair<int, int>> initialEdges;
    for (const auto& row : existingStructureEdges) {
        vector<string> parts;
        for (const string& cell : row) {
            for (const string& tok : tokenize(cell)) {
                parts.push_back(tok);
            }
        }
        for (size_t i = 1; i < parts.size(); i++) {
            initialEdges.emplace_back(intern(parts[0]), intern(parts[i]));
        }
    }
    // Names seen so far are the folders that exist before any query runs.
    const int initiallyPresent = static_cast<int>(names.size());

    struct Op {
        int type;  // 1 mkdir, 2 rmdir, 3 count_subdir
        int a, b;
    };
    vector<Op> ops;
    ops.reserve(queries.size());
    for (const string& query : queries) {
        vector<string> t = tokenize(query);
        if (t.empty()) {
            continue;
        }
        if (t[0] == "mkdir" && t.size() >= 3) {
            int parent = intern(t[1]);
            ops.push_back({1, parent, intern(t[2])});
        } else if (t[0] == "rmdir" && t.size() >= 2) {
            ops.push_back({2, lookup(t[1]), -1});
        } else if (t[0] == "count_subdir" && t.size() >= 2) {
            ops.push_back({3, lookup(t[1]), -1});
        } else if (t[0] == "count" && t.size() >= 3 && t[1] == "subdir") {
            ops.push_back({3, lookup(t[2]), -1});
        }
    }

    const int n = static_cast<int>(names.size());

    // Walk out from the root over undirected edges, so a pair written as
    // child-then-parent still ends up oriented the right way.
    vector<vector<int>> undirected(n);
    for (const auto& e : initialEdges) {
        undirected[e.first].push_back(e.second);
        undirected[e.second].push_back(e.first);
    }
    vector<int> parent(n, -1);
    vector<char> placed(n, 0);
    placed[ROOT] = 1;
    queue<int> bfs;
    bfs.push(ROOT);
    while (!bfs.empty()) {
        int u = bfs.front();
        bfs.pop();
        for (int v : undirected[u]) {
            if (!placed[v]) {
                placed[v] = 1;
                parent[v] = u;
                bfs.push(v);
            }
        }
    }
    for (const auto& e : initialEdges) {
        if (!placed[e.second]) {
            placed[e.second] = 1;
            parent[e.second] = e.first;
        }
    }
    for (const Op& op : ops) {
        if (op.type == 1 && !placed[op.b]) {
            placed[op.b] = 1;
            parent[op.b] = op.a;
        }
    }

    vector<vector<int>> children(n);
    for (int v = 0; v < n; v++) {
        if (parent[v] >= 0) {
            children[parent[v]].push_back(v);
        }
    }

    vector<int> tin(n, -1), tout(n, -1), atPos;
    atPos.reserve(n);
    vector<int> nextChild(n, 0), stk;
    auto eulerTour = [&](int root) {
        tin[root] = static_cast<int>(atPos.size());
        atPos.push_back(root);
        stk.push_back(root);
        while (!stk.empty()) {
            int u = stk.back();
            if (nextChild[u] < static_cast<int>(children[u].size())) {
                int v = children[u][nextChild[u]++];
                if (tin[v] != -1) {
                    continue;
                }
                tin[v] = static_cast<int>(atPos.size());
                atPos.push_back(v);
                stk.push_back(v);
            } else {
                tout[u] = static_cast<int>(atPos.size()) - 1;
                stk.pop_back();
            }
        }
    };
    eulerTour(ROOT);
    for (int v = 0; v < n; v++) {
        if (tin[v] == -1 && parent[v] == -1) {
            eulerTour(v);
        }
    }

    const int span = static_cast<int>(atPos.size());
    vector<int> fenwick(span + 1, 0);
    auto add = [&](int pos, int delta) {
        for (int i = pos + 1; i <= span; i += i & -i) {
            fenwick[i] += delta;
        }
    };
    auto prefix = [&](int pos) {
        int sum = 0;
        for (int i = pos + 1; i > 0; i -= i & -i) {
            sum += fenwick[i];
        }
        return sum;
    };

    vector<char> exists(n, 0);
    set<int> livePositions;
    for (int v = 0; v < initiallyPresent; v++) {
        if (tin[v] != -1) {
            exists[v] = 1;
            add(tin[v], 1);
            livePositions.insert(tin[v]);
        }
    }

    vector<int> answers;
    for (const Op& op : ops) {
        if (op.type == 1) {
            int child = op.b;
            if (child >= 0 && tin[child] != -1 && !exists[child]) {
                exists[child] = 1;
                add(tin[child], 1);
                livePositions.insert(tin[child]);
            }
        } else if (op.type == 2) {
            int folder = op.a;
            if (folder < 0 || tin[folder] == -1) {
                continue;
            }
            auto it = livePositions.lower_bound(tin[folder]);
            while (it != livePositions.end() && *it <= tout[folder]) {
                exists[atPos[*it]] = 0;
                add(*it, -1);
                it = livePositions.erase(it);
            }
        } else {
            int folder = op.a;
            if (folder < 0 || tin[folder] == -1 || !exists[folder]) {
                answers.push_back(0);
            } else {
                answers.push_back(prefix(tout[folder]) - prefix(tin[folder] - 1));
            }
        }
    }

    return answers;
}

#ifndef SKIP_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ofstream* fout = nullptr;
    ostream* out = &cout;
    if (const char* path = getenv("OUTPUT_PATH")) {
        fout = new ofstream(path);
        out = fout;
    }

    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) {
            line.pop_back();
        }
        lines.push_back(line);
    }

    size_t cursor = 0;
    auto readInts = [&](int count) {
        vector<int> values;
        while (static_cast<int>(values.size()) < count && cursor < lines.size()) {
            stringstream ss(lines[cursor++]);
            int value;
            while (static_cast<int>(values.size()) < count && ss >> value) {
                values.push_back(value);
            }
        }
        return values;
    };

    vector<int> dims = readInts(2);
    int n = dims.size() > 0 ? dims[0] : 0;

    vector<vector<string>> existingStructureEdges;
    for (int i = 0; i < n && cursor < lines.size(); i++) {
        stringstream ss(lines[cursor++]);
        vector<string> row;
        string cell;
        while (ss >> cell) {
            row.push_back(cell);
        }
        existingStructureEdges.push_back(row);
    }

    vector<int> qs = readInts(1);
    int q = qs.empty() ? 0 : qs[0];

    vector<string> queries;
    for (int i = 0; i < q && cursor < lines.size(); i++) {
        queries.push_back(lines[cursor++]);
    }

    for (int value : getSubFolders(existingStructureEdges, queries)) {
        *out << value << '\n';
    }

    if (fout) {
        fout->close();
        delete fout;
    }
    return 0;
}
#endif
